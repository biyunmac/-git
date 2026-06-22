#pragma once

#include <memory>

namespace core {

enum class EventType { MARKET, SIGNAL, ORDER, FILL, UNKNOWN };

class Event {
public:
    explicit Event(EventType t = EventType::UNKNOWN) : type_(t) {}
    virtual ~Event() = default;

    EventType type() const noexcept { return type_; }

private:
    EventType type_;
};

using EventPtr = std::shared_ptr<Event>;

} // namespace core
