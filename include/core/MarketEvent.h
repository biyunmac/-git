#pragma once

#include "Event.h"
#include <string>
#include <chrono>
#include <unordered_map>

namespace core {

class MarketEvent : public Event {
public:
    // prices: symbol -> price
    using PriceMap = std::unordered_map<std::string, double>;

    MarketEvent() : Event(EventType::MARKET), timestamp(std::chrono::system_clock::now()) {}
    explicit MarketEvent(PriceMap p)
        : Event(EventType::MARKET), prices(std::move(p)), timestamp(std::chrono::system_clock::now()) {}

    const PriceMap& get_prices() const noexcept { return prices; }
    std::chrono::system_clock::time_point get_timestamp() const noexcept { return timestamp; }

private:
    PriceMap prices;
    std::chrono::system_clock::time_point timestamp;
};

} // namespace core
