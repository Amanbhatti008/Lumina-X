#include "MatchingEngine.hpp"
#include <iostream>
#include <string>
#include <thread>

#ifdef __linux__
#include <librdkafka/rdkafkacpp.h>
#endif

int main(int argc, char** argv) {
    std::string symbol = (argc > 1) ? argv[1] : "LMNX";
    std::string topic_name = "lumina_orders_" + symbol;

    std::cout << "Lumina-X Engine [" << symbol << "] starting..." << std::endl;
    
    lumina::MatchingEngine engine;
    engine.start();

#ifdef __linux__
    std::string brokers = "kafka:9092";
    std::string group_id = "engine_group_" + symbol;
    std::string errstr;

    RdKafka::Conf *conf = RdKafka::Conf::create(RdKafka::Conf::CONF_GLOBAL);
    conf->set("bootstrap.servers", brokers, errstr);
    conf->set("group.id", group_id, errstr);
    conf->set("auto.offset.reset", "earliest", errstr);

    std::unique_ptr<RdKafka::KafkaConsumer> consumer(RdKafka::KafkaConsumer::create(conf, errstr));
    if (!consumer) {
        std::cerr << "Failed to create consumer: " << errstr << std::endl;
        return 1;
    }

    std::vector<std::string> topics = {topic_name};
    consumer->subscribe(topics);

    std::cout << "Subscribed to " << topic_name << std::endl;

    while (true) {
        std::unique_ptr<RdKafka::Message> msg(consumer->consume(1000));
        if (msg->err() == RdKafka::ERR_NO_ERROR) {
            // Processing logic here
            // engine.submit_order(...);
        }
    }
#else
    std::cout << "Running in Windows Demo Mode (Simulating " << symbol << ")..." << std::endl;
    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
#endif

    return 0;
}
