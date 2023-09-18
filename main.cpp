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
    RdKafka::ErrorCode metadataError = producer->metadata(true, nullptr, &metadata, 5000);
    delete metadata;
    if (metadataError == RdKafka::ERR_NO_ERROR) {
        std::cout << "Connection to Kafka broker is possible." << std::endl;
    } else {
        std::cerr << "Connection to Kafka broker failed: " << RdKafka::err2str(metadataError) << std::endl;
        return 2;
    }

    RdKafka::ErrorCode producerError = producer->produce(
            topic,
            RdKafka::Topic::PARTITION_UA,
            RdKafka::Producer::RK_MSG_COPY,
            const_cast<char *>(message.c_str()), message.size(),
            /* Key */
            NULL, 0,
            /* Timestamp (defaults to current time) */
            0,
            /* Message headers, if any */
            NULL,
            /* Per-message opaque value passed to
             * delivery report */
            NULL
    );

    if (producerError != RdKafka::ERR_NO_ERROR) {
        std::cerr << "Failed to produce message: " << RdKafka::err2str(producerError) << std::endl;
    }else{
        std::cout << "Message Send" << std::endl;
    }

    producer->flush(10 * 1000);

    if (producer->outq_len() > 0)
        std::cerr << "% " << producer->outq_len()
                  << " message(s) were not delivered" << std::endl;

    return 0;
}
