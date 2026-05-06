#pragma once
#include <cstdint>
#include <string>
#include <chrono>

namespace lumina {

enum class Side : uint8_t {
    BUY = 0,
    SELL = 1
};

enum class OrderType : uint8_t {
    LIMIT = 0,
    MARKET = 1,
    STOP = 2
};

struct Order {
    uint64_t order_id;
    uint32_t price;
    uint32_t quantity;
    uint32_t remaining_quantity;
    Side side;
    OrderType type;
    uint64_t timestamp; // nanoseconds
    char symbol[8];

    // Cache line alignment to prevent false sharing
    alignas(64) uint8_t padding[16]; 
};

struct Trade {
    uint64_t trade_id;
    uint64_t buy_order_id;
    uint64_t sell_order_id;
    uint32_t price;
    uint32_t quantity;
    uint64_t timestamp;
};

// SIMD optimized price calculation helper
struct PriceUpdate {
    uint32_t prices[8]; // For AVX2 processing
};

} // namespace lumina
