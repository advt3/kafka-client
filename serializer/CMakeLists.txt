cmake_minimum_required(VERSION 3.22)
project(kafka_serializer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Protobuf REQUIRED)

# Generate C++ code from the .proto file
protobuf_generate_cpp(
        PROTO_SRCS
        PROTO_HDRS
        person.proto  # Replace with the actual name of your .proto file
)

# Add the generated files to the project
add_executable(${PROJECT_NAME} main.cpp ${PROTO_SRCS})

# Include the generated header files directory
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_BINARY_DIR})

# Link against the Protobuf library
target_link_libraries(${PROJECT_NAME} ${PROTOBUF_LIBRARIES})