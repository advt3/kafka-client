#include <iostream>
#include <librdkafka/rdkafkacpp.h>
int main() {
    std::cout << "Hello, World!" << std::endl;
    // Set up configuration
    RdKafka::Conf *conf = RdKafka::Conf::create(RdKafka::Conf::CONF_GLOBAL);
    return 0;
}
