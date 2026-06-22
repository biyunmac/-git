#pragma once

#include "Event.h"
#include <string>

namespace core {

enum class Side { BUY, SELL };
enum class OrderType { MARKET, LIMIT };

class OrderEvent : public Event {
public:
    OrderEvent(std::string symbol, int quantity, Side side, OrderType type = OrderType::MARKET, double price = 0.0)
        : Event(EventType::ORDER), symbol_(std::move(symbol)), quantity_(quantity), side_(side), order_type_(type), price_(price) {}

    const std::string& symbol() const noexcept { return symbol_; }
    int quantity() const noexcept { return quantity_; }
    Side side() const noexcept { return side_; }
    OrderType order_type() const noexcept { return order_type_; }
    double price() const noexcept { return price_; }

private:
    std::string symbol_;
    int quantity_;
    Side side_;
    OrderType order_type_;
    double price_;
};

} // namespace core
