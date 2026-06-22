#pragma once

#include "Event.h"
#include <functional>
#include <memory>
#include <unordered_map>
#include <vector>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <atomic>

namespace core {

using EventHandler = std::function<void(const EventPtr&)>;

class EventEngine {
public:
    EventEngine();
    ~EventEngine();

    // Start the internal dispatch thread. Safe to call multiple times.
    void start();

    // Stop the engine and join the thread. Blocks until stopped.
    void stop();

    // Put an event into the queue to be dispatched.
    void put(const EventPtr& ev);

    // Register a handler for a specific event type. Handlers will be called in registration order.
    void register_handler(EventType type, EventHandler handler);

private:
    void run();

    std::queue<EventPtr> queue_;
    std::mutex queue_mutex_;
    std::condition_variable queue_cv_;

    std::unordered_map<EventType, std::vector<EventHandler>> handlers_;
    std::mutex handlers_mutex_;

    std::thread worker_;
    std::atomic<bool> running_;
};

} // namespace core
