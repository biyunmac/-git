#pragma once

#include "Event.h"
#include <string>

namespace core {

class FillEvent : public Event {
public:
    FillEvent(std::string symbol, int quantity, double fill_price, double commission = 0.0, std::string exchange = "")
        : Event(EventType::FILL), symbol_(std::move(symbol)), quantity_(quantity), fill_price_(fill_price), commission_(commission), exchange_(std::move(exchange)) {}

    const std::string& symbol() const noexcept { return symbol_; }
    int quantity() const noexcept { return quantity_; }
    double fill_price() const noexcept { return fill_price_; }
    double commission() const noexcept { return commission_; }
    const std::string& exchange() const noexcept { return exchange_; }

private:
    std::string symbol_;
    int quantity_;
    double fill_price_;
    double commission_;
    std::string exchange_;
};

} // namespace core
