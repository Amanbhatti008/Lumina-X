#pragma once
#include "OrderBook.hpp"
#include "LockFreeQueue.hpp"
#include <thread>
#include <atomic>
#include <cstdint>
#include <memory>

namespace lumina {

class MatchingEngine {
public:
    MatchingEngine();
    ~MatchingEngine();

    void start();
    void stop();

    bool submit_order(const Order& order);

private:
    void run();

    common::LockFreeQueue<Order, 1024> order_queue_;
    std::unique_ptr<OrderBook> book_;
    std::thread engine_thread_;
    std::atomic<bool> running_;

    std::atomic<uint64_t> total_orders_{0};
    std::atomic<uint64_t> total_trades_{0};
};

} // namespace lumina

