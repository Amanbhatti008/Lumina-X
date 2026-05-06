#pragma once
#include <immintrin.h>
#include <cstdint>
#include <vector>
#include "Types.hpp"

namespace lumina {
namespace hw {

class HardwareOffload {
public:
    static bool validate_batch_simd(const std::vector<Order>& orders) {
        if (orders.size() < 8) return true;

        for (size_t i = 0; i <= orders.size() - 8; i += 8) {
            __m256i prices = _mm256_set_epi32(
                orders[i+7].price, orders[i+6].price, orders[i+5].price, orders[i+4].price,
                orders[i+3].price, orders[i+2].price, orders[i+1].price, orders[i+0].price
            );
            
            __m256i quantities = _mm256_set_epi32(
                orders[i+7].quantity, orders[i+6].quantity, orders[i+5].quantity, orders[i+4].quantity,
                orders[i+3].quantity, orders[i+2].quantity, orders[i+1].quantity, orders[i+0].quantity
            );

            __m256i zero = _mm256_setzero_si256();
            __m256i price_mask = _mm256_cmpgt_epi32(prices, zero);
            __m256i quant_mask = _mm256_cmpgt_epi32(quantities, zero);
            __m256i final_mask = _mm256_and_si256(price_mask, quant_mask);
            
            int result = _mm256_movemask_epi8(final_mask);
            if (result != 0xFFFFFFFF) {
                return false;
            }
        }
        return true;
    }

    static uint32_t calculate_checksum_hw(const uint8_t* data, size_t len) {
        uint32_t crc = 0xFFFFFFFF;
        for (size_t i = 0; i < len; ++i) {
            crc ^= data[i];
            for (int j = 0; j < 8; ++j) {
                crc = (crc >> 1) ^ (0xEDB88320 & (-(crc & 1)));
            }
        }
        return ~crc;
    }
};

} // namespace hw
} // namespace lumina

