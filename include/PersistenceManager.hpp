#pragma once
#ifdef __linux__
#include <rocksdb/db.h>
#endif
#include <string>
#include <vector>
#include "Types.hpp"

namespace lumina {

class PersistenceManager {
public:
    PersistenceManager(const std::string& db_path);
    ~PersistenceManager();

    bool save_order(const Order& order);
    bool save_trade(const Trade& trade);
    std::vector<Order> recover_orders();

private:
#ifdef __linux__
    rocksdb::DB* db_;
#else
    void* db_ = nullptr;
#endif
};

} // namespace lumina
