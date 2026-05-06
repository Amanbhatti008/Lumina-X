#include "MatchingEngine.hpp"
#include "PersistenceManager.hpp"
#include <iostream>
#include <immintrin.h>
#include <memory>
#include <cstdint>
#include <string>
#include <vector>
#include <thread>

namespace lumina {

MatchingEngine::MatchingEngine() : running_(false) {
    book_ = std::make_unique<OrderBook>("LMNX");
}

MatchingEngine::~MatchingEngine() {
    stop();
}

void MatchingEngine::start() {
    running_ = true;
    engine_thread_ = std::thread(&MatchingEngine::run, this);
}

void MatchingEngine::stop() {
    running_ = false;
    if (engine_thread_.joinable()) {
        engine_thread_.join();
    }
}

bool MatchingEngine::submit_order(const Order& order) {
    return order_queue_.push(order);
}

void MatchingEngine::run() {
    std::vector<Order> order_pool;
    order_pool.reserve(100000);

    while (running_) {
        auto order_opt = order_queue_.pop();
        if (order_opt) {
            total_orders_++;
            order_pool.push_back(*order_opt);
            Order* pooled_order = &order_pool.back();

            // Persist order to RocksDB
            static PersistenceManager pm("./db/orders");
            pm.save_order(*pooled_order);

            book_->add_order(pooled_order, [this](const Trade& trade) {
                total_trades_++;
                std::cout << "MATCH: Order " << trade.buy_order_id << " matched with " << trade.sell_order_id << " @ " << trade.price << std::endl;
                
                // Persist trade
                static PersistenceManager pm_trades("./db/trades");
                pm_trades.save_trade(trade);
            });
        } else {
            _mm_pause(); 
        }
    }
}

} // namespace lumina
