#include <iostream>
#include <memory>
#include <librdkafka/rdkafkacpp.h>

int main() {

    std::string brokers = "thinkstation:9094";
    std::string topic = "user-tracker";
    std::string message = "Send a message";

    std::unique_ptr<RdKafka::Conf> conf(RdKafka::Conf::create(RdKafka::Conf::CONF_GLOBAL));
    std::string error_str;
    conf->set("bootstrap.servers", brokers, error_str);

    // Create Kafka producer
    std::unique_ptr<RdKafka::Producer> producer(RdKafka::Producer::create(conf.get(), error_str));
    if (!producer) {
        std::cerr << "Failed to create producer: " << error_str << std::endl;
        return 1;
    }

    // Check connection to Kafka broker
    RdKafka::Metadata *metadata = nullptr;
    RdKafka::ErrorCode err = producer->metadata(true, nullptr, &metadata, 5000);
    delete metadata;
    if (err == RdKafka::ERR_NO_ERROR) {
        std::cout << "Connection to Kafka broker is possible." << std::endl;
    } else {
        std::cerr << "Connection to Kafka broker failed: " << RdKafka::err2str(err) << std::endl;
        return 2;
    }

    // Create Kafka topic handle using unique_ptr
    std::unique_ptr<RdKafka::Topic> topicHandle(RdKafka::Topic::create(producer.get(), topic, conf.get(), error_str));
    if (!topicHandle) {
        std::cerr << "Failed to create topic: " << error_str << std::endl;
        return 3;
    }

    // Produce a message to Kafka
    RdKafka::ErrorCode resp = producer->produce(
            topicHandle.get(), RdKafka::Topic::PARTITION_UA, RdKafka::Producer::RK_MSG_COPY,
            const_cast<char *>(message.c_str()), message.size(), nullptr, nullptr);

    if (resp != RdKafka::ERR_NO_ERROR) {
        std::cerr << "Failed to produce message: " << RdKafka::err2str(resp) << std::endl;
        return 4;
    } else {
        std::cout << "Message produced to Kafka topic!" << std::endl;
    }
    return 0;
}
