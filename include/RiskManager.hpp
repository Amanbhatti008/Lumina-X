#pragma once
#include <map>
#include <string>
#include <mutex>

namespace lumina {

class RiskManager {
public:
    static RiskManager& instance() {
        static RiskManager inst;
        return inst;
    }

    bool validate_order(const std::string& user_id, double price, double quantity, double side) {
        std::lock_guard<std::mutex> lock(mtx_);
        
        // 1. Fat Finger Check
        if (quantity > 1000 || price > 1000000) return false;

        // 2. Balance Check
        double required = price * quantity;
        if (balances_[user_id] < required && side == 0) return false; // Simple check for BUY

        return true;
    }

    void update_balance(const std::string& user_id, double delta) {
        std::lock_guard<std::mutex> lock(mtx_);
        balances_[user_id] += delta;
    }

private:
    RiskManager() {
        balances_["user_1"] = 1000000.0;
        balances_["user_2"] = 1000000.0;
        balances_["trader_1"] = 1000000.0;
    }
    std::map<std::string, double> balances_;
    std::mutex mtx_;
};

} // namespace lumina
