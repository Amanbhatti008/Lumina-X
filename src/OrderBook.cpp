#include "OrderBook.hpp"
#include <iostream>
#include <algorithm>
#include <cstdint>
#include <vector>
#include <string>
#include <chrono>

namespace lumina {

OrderBook::OrderBook(const std::string& symbol) : symbol_(symbol) {}

void OrderBook::add_order(Order* order, std::function<void(const Trade&)> on_trade) {
    match(order, on_trade);
    last_price_ = 0; // Reset or update based on last trade

    if (order->remaining_quantity > 0 && order->type != OrderType::MARKET) {
        if (order->side == Side::BUY) {
            auto& level = bids_[order->price];
            level.price = order->price;
            level.orders.push_back(order);
            level.total_volume += order->remaining_quantity;
        } else {
            auto& level = asks_[order->price];
            level.price = order->price;
            level.orders.push_back(order);
            level.total_volume += order->remaining_quantity;
        }
    }
}

void OrderBook::match(Order* order, std::function<void(const Trade&)> on_trade) {
    if (order->side == Side::BUY) {
        auto it = asks_.begin();
        while (it != asks_.end() && order->remaining_quantity > 0) {
            if (order->type == OrderType::LIMIT && order->price < it->first) break;
            auto& level = it->second;
            auto order_it = level.orders.begin();
            while (order_it != level.orders.end() && order->remaining_quantity > 0) {
                Order* maker_order = *order_it;
                uint32_t match_qty = std::min(order->remaining_quantity, maker_order->remaining_quantity);

                Trade trade{
                    0, // trade_id generated elsewhere
                    order->order_id,
                    maker_order->order_id,
                    maker_order->price,
                    match_qty,
                    static_cast<uint64_t>(std::chrono::high_resolution_clock::now().time_since_epoch().count())
                };

                on_trade(trade);

                order->remaining_quantity -= match_qty;
                maker_order->remaining_quantity -= match_qty;
                level.total_volume -= match_qty;

                if (maker_order->remaining_quantity == 0) {
                    order_it = level.orders.erase(order_it);
                } else {
                    ++order_it;
                }
            }

            if (level.orders.empty()) {
                it = asks_.erase(it);
            } else {
                ++it;
            }
        }
    } else { // SELL Side
        auto it = bids_.begin();
        while (it != bids_.end() && order->remaining_quantity > 0) {
            if (order->type == OrderType::LIMIT && order->price > it->first) break;
            auto& level = it->second;
            auto order_it = level.orders.begin();
            while (order_it != level.orders.end() && order->remaining_quantity > 0) {
                Order* maker_order = *order_it;
                uint32_t match_qty = std::min(order->remaining_quantity, maker_order->remaining_quantity);

                Trade trade{
                    0,
                    maker_order->order_id,
                    order->order_id,
                    maker_order->price,
                    match_qty,
                    static_cast<uint64_t>(std::chrono::high_resolution_clock::now().time_since_epoch().count())
                };

                on_trade(trade);

                order->remaining_quantity -= match_qty;
                maker_order->remaining_quantity -= match_qty;
                level.total_volume -= match_qty;

                if (maker_order->remaining_quantity == 0) {
                    order_it = level.orders.erase(order_it);
                } else {
                    ++order_it;
                }
            }

            if (level.orders.empty()) {
                it = bids_.erase(it);
            } else {
                ++it;
            }
        }
    }
}

void OrderBook::check_stops(std::function<void(const Trade&)> on_trade) {
    auto it = stop_orders_.begin();
    while (it != stop_orders_.end()) {
        Order* order = *it;
        bool trigger = false;
        if (order->side == Side::BUY && last_price_ >= order->price) trigger = true;
        if (order->side == Side::SELL && last_price_ <= order->price) trigger = true;

        if (trigger) {
            order->type = OrderType::MARKET;
            match(order, on_trade);
            it = stop_orders_.erase(it);
        } else {
            ++it;
        }
    }
}

} // namespace lumina
