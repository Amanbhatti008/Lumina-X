#pragma once
#include "Types.hpp"
#include <map>
#include <list>
#include <vector>
#include <functional>
#include <cstdint>
#include <string>

namespace lumina {

struct PriceLevel {
    uint32_t price;
    std::list<Order*> orders;
    uint32_t total_volume;
};

class OrderBook {
public:
    OrderBook(const std::string& symbol);

    void add_order(Order* order, std::function<void(const Trade&)> on_trade);
    void cancel_order(uint64_t order_id);

    const std::map<uint32_t, PriceLevel, std::greater<uint32_t>>& bids() const { return bids_; }
    const std::map<uint32_t, PriceLevel, std::less<uint32_t>>& asks() const { return asks_; }

private:
    std::string symbol_;
    std::map<uint32_t, PriceLevel, std::greater<uint32_t>> bids_; 
    std::map<uint32_t, PriceLevel, std::less<uint32_t>> asks_;    
    std::vector<Order*> stop_orders_;
    uint32_t last_price_ = 0;

    void match(Order* order, std::function<void(const Trade&)> on_trade);
    void check_stops(std::function<void(const Trade&)> on_trade);
};

} // namespace lumina
