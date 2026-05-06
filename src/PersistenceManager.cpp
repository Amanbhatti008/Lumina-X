#include "PersistenceManager.hpp"
#include <iostream>

namespace lumina {

PersistenceManager::PersistenceManager(const std::string& db_path) {
#ifdef __linux__
    rocksdb::Options options;
    options.create_if_missing = true;
    rocksdb::Status status = rocksdb::DB::Open(options, db_path, &db_);
    if (!status.ok()) {
        std::cerr << "RocksDB Open failed: " << status.ToString() << std::endl;
        db_ = nullptr;
    }
#else
    (void)db_path;
    db_ = nullptr;
#endif
}

PersistenceManager::~PersistenceManager() {
#ifdef __linux__
    if (db_) delete db_;
#endif
}

bool PersistenceManager::save_order(const Order& order) {
#ifdef __linux__
    if (!db_) return false;
    std::string key = "order_" + std::to_string(order.order_id);
    std::string value(reinterpret_cast<const char*>(&order), sizeof(Order));
    rocksdb::Status status = db_->Put(rocksdb::WriteOptions(), key, value);
    return status.ok();
#else
    (void)order;
    return true; // Simulate success on Windows
#endif
}

bool PersistenceManager::save_trade(const Trade& trade) {
#ifdef __linux__
    if (!db_) return false;
    std::string key = "trade_" + std::to_string(trade.trade_id);
    std::string value(reinterpret_cast<const char*>(&trade), sizeof(Trade));
    rocksdb::Status status = db_->Put(rocksdb::WriteOptions(), key, value);
    return status.ok();
#else
    (void)trade;
    return true; // Simulate success on Windows
#endif
}

std::vector<Order> PersistenceManager::recover_orders() {
    std::vector<Order> orders;
#ifdef __linux__
    if (!db_) return orders;

    rocksdb::Iterator* it = db_->NewIterator(rocksdb::ReadOptions());
    for (it->Seek("order_"); it->Valid() && it->key().starts_with("order_"); it->Next()) {
        if (it->value().size() == sizeof(Order)) {
            orders.push_back(*reinterpret_cast<const Order*>(it->value().data()));
        }
    }
    delete it;
#endif
    return orders;
}

} // namespace lumina
