#pragma once

#include "Event.h"
#include <string>

namespace core {

enum class SignalType { LONG, SHORT, EXIT };

class SignalEvent : public Event {
public:
    SignalEvent(std::string symbol, SignalType type, double strength = 1.0)
        : Event(EventType::SIGNAL), symbol_(std::move(symbol)), signal_type_(type), strength_(strength) {}

    const std::string& symbol() const noexcept { return symbol_; }
    SignalType signal_type() const noexcept { return signal_type_; }
    double strength() const noexcept { return strength_; }

private:
    std::string symbol_;
    SignalType signal_type_;
    double strength_;
};

} // namespace core
