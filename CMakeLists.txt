cmake_minimum_required(VERSION 3.22)
project(measure_producer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(RdKafka REQUIRED)

include_directories(${LIBRDKAFKA_INCLUDE_DIRS})

add_executable(${PROJECT_NAME} main.cpp KafkaProducer.h)
target_link_libraries(${PROJECT_NAME} PUBLIC RdKafka::rdkafka++)

add_subdirectory(tests)