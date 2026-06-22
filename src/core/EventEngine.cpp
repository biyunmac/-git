#include "include/core/EventEngine.h"
#include <iostream>

namespace core {

EventEngine::EventEngine() : running_(false) {}

EventEngine::~EventEngine() {
    stop();
}

void EventEngine::start() {
    bool expected = false;
    if (!running_.compare_exchange_strong(expected, true)) {
        // already running
        return;
    }
    worker_ = std::thread([this]() { run(); });
}

void EventEngine::stop() {
    bool expected = true;
    if (!running_.compare_exchange_strong(expected, false)) {
        // not running
        return;
    }

    // Wake up the worker so it can exit
    queue_cv_.notify_all();
    if (worker_.joinable()) {
        worker_.join();
    }

    // Optional: clear the queue
    std::lock_guard<std::mutex> lock(queue_mutex_);
    while (!queue_.empty()) queue_.pop();
}

void EventEngine::put(const EventPtr& ev) {
    {
        std::lock_guard<std::mutex> lock(queue_mutex_);
        queue_.push(ev);
    }
    queue_cv_.notify_one();
}

void EventEngine::register_handler(EventType type, EventHandler handler) {
    std::lock_guard<std::mutex> lock(handlers_mutex_);
    handlers_[type].push_back(std::move(handler));
}

void EventEngine::run() {
    while (running_) {
        EventPtr ev;
        {
            std::unique_lock<std::mutex> lock(queue_mutex_);
            queue_cv_.wait(lock, [this]() { return !queue_.empty() || !running_; });
            if (!running_ && queue_.empty()) {
                return;
            }
            if (!queue_.empty()) {
                ev = queue_.front();
                queue_.pop();
            }
        }

        if (!ev) continue;

        // Dispatch to handlers registered for this event type
        std::vector<EventHandler> handlers_copy;
        {
            std::lock_guard<std::mutex> lock(handlers_mutex_);
            auto it = handlers_.find(ev->type());
            if (it != handlers_.end()) handlers_copy = it->second; // copy to avoid holding lock during callbacks
        }

        for (auto& h : handlers_copy) {
            try {
                h(ev);
            } catch (const std::exception& ex) {
                std::cerr << "Event handler threw: " << ex.what() << std::endl;
            } catch (...) {
                std::cerr << "Event handler threw unknown exception" << std::endl;
            }
        }
    }
}

} // namespace core
