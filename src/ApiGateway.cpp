#include <nlohmann/json.hpp>
#include <httplib.h>
#include <chrono>
#include <mutex>
#include <algorithm>
#include "MatchingEngine.hpp"
#include <iostream>
#include <string>
#include <thread>
#include "RiskManager.hpp"

#ifdef __linux__
#include <librdkafka/rdkafkacpp.h>
#endif

using json = nlohmann::json;

struct RateLimiter {
    int capacity = 100;
    int tokens = 100;
    std::chrono::steady_clock::time_point last_refill = std::chrono::steady_clock::now();
    std::mutex mtx;

    bool allow() {
        std::lock_guard<std::mutex> lock(mtx);
        auto now = std::chrono::steady_clock::now();
        auto diff = std::chrono::duration_cast<std::chrono::seconds>(now - last_refill).count();
        if (diff > 0) {
            tokens = std::min(capacity, tokens + (int)diff * 10);
            last_refill = now;
        }
        if (tokens > 0) {
            tokens--;
            return true;
        }
        return false;
    }
};

int main() {
    httplib::Server svr;
    auto& risk = lumina::RiskManager::instance();

#ifdef __linux__
    std::string brokers = "kafka:9092";
    std::string topic_name = "lumina_orders";
    std::string errstr;

    RdKafka::Conf *conf = RdKafka::Conf::create(RdKafka::Conf::CONF_GLOBAL);
    conf->set("bootstrap.servers", brokers, errstr);

    std::unique_ptr<RdKafka::Producer> producer(RdKafka::Producer::create(conf, errstr));
    if (!producer) {
        std::cerr << "Failed to create producer: " << errstr << std::endl;
        return 1;
    }
#endif

    // Place Order REST
    static RateLimiter limiter;

    svr.Post("/api/order", [&](const httplib::Request& req, httplib::Response& res) {
        if (!limiter.allow()) {
            res.status = 429;
            res.set_content("{\"error\":\"Too Many Requests\"}", "application/json");
            return;
        }
        try {
            auto data = json::parse(req.body);
            std::string user_id = data.value("user_id", "guest");
            double price = data.at("price").get<double>();
            double quantity = data.at("quantity").get<double>();
            int side = data.at("side").get<int>();

            if (!risk.validate_order(user_id, price, quantity, side)) {
                res.status = 403;
                res.set_content("{\"error\":\"Risk Check Failed\"}", "application/json");
                return;
            }

            std::cout << "Order Accepted: " << user_id << " -> " << price << " x " << quantity << std::endl;
            
#ifdef __linux__
            std::string payload = req.body;
            producer->produce(topic_name, RdKafka::Topic::PARTITION_UA, RdKafka::Producer::RK_MSG_COPY,
                              const_cast<char*>(payload.c_str()), payload.size(), NULL, 0, 0, NULL, NULL);
#endif
            res.set_content("{\"status\":\"Accepted\"}", "application/json");
        } catch (...) {
            res.status = 400;
            res.set_content("{\"error\":\"Invalid Request\"}", "application/json");
        }
    });

    // System Health
    svr.Get("/api/health", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("{\"status\":\"operational\"}", "application/json");
    });

    // CORS Middleware & Options Handler
    svr.set_pre_routing_handler([](const auto& req, auto& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");
        if (req.method == "OPTIONS") {
            res.status = 204;
            return httplib::Server::HandlerResponse::Handled;
        }
        return httplib::Server::HandlerResponse::Unhandled;
    });

    std::cout << "Lumina-X Pro Gateway running on port 8080..." << std::endl;
    svr.listen("0.0.0.0", 8080);

    return 0;
}
