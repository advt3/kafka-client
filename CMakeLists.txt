cmake_minimum_required(VERSION 3.22)
project(kafka_producer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#Check that is the correct path, latest version from 22.09.2023
list(APPEND CMAKE_MODULE_PATH "/usr/local/lib/cmake/RdKafka")

#find_package(LZ4 REQUIRED)

find_package(RdKafka REQUIRED)

include_directories(${LIBRDKAFKA_INCLUDE_DIRS})

add_executable(${PROJECT_NAME} main.cpp KafkaProducer.h)
target_link_libraries(${PROJECT_NAME} PUBLIC RdKafka::rdkafka++)
add_subdirectory(serializer)

enable_testing()
add_subdirectory(tests)
