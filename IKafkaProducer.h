//
// Created by Santiago Hurtado on 18.09.23.
//

#ifndef MEASURE_PRODUCER_IKAFKAPRODUCER_H
#define MEASURE_PRODUCER_IKAFKAPRODUCER_H
#include <string>

class IKafkaProducer {
public:
    virtual void sendMessage(const std::string& topic, const std::string& message) = 0;
    virtual ~IKafkaProducer() = default;
};
#endif //MEASURE_PRODUCER_IKAFKAPRODUCER_H
