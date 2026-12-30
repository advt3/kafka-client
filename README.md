# Kafka Producer

Apache Kafka, a distributed streaming platform, is a valuable tool for handling data streams. Here you can find a
Kafka producer implemented in C++. It sends one message, `Hello, Kafka!`, to the topic `my-topic`.

The `serializer` folder has a separate protobuf example. It writes a `Person` message to a string, reads it back and
prints it. It does not send anything to Kafka.

The [2023 article](https://advt3.com/posts/implement_kafka_cpp_producer/) goes with this code.

## Getting Started

To get started with the Kafka producer implementation, follow these steps:

- Clone this repository to your local machine:
    ```shell
    git clone https://github.com/advt3/kafka-client.git
    cd kafka-client
    ```

### Build and run with make

This is the shortest way. You need Linux, make and Docker with Compose. Ports 9092 and 9094 must be free.
The first run builds an image with librdkafka, so it takes a while.

```shell
make run     # build, start a broker and send the message
make test    # build, start a broker and run the tests
make down    # stop the broker and keep its data
```

The build output goes to a folder next to the repository, named after it with `-build` added.

`make ci` is what runs on pull requests. It builds, tests and sends one message with its own broker, then removes that
broker and its data. It uses the same ports, so run `make down` first.

```shell
make ci
```

### Build on your machine

#### Prerequisites

- C++17 compiler
- CMake 3.22 or newer
- librdkafka C/C++ library, built and installed with CMake (see `build.dockerfile`). The Ubuntu `librdkafka-dev`
  package has no CMake files, so it is not enough.
  After installing librdkafka, run `sudo ldconfig`, or programs cannot find `librdkafka.so.1`.
- Protobuf compiler and library (on Ubuntu `protobuf-compiler` and `libprotobuf-dev`)
- Internet access, as CMake downloads GoogleTest

#### Build

```shell
cmake -S . -B build
cmake --build build
```

#### Test and run

- Start a local Kafka broker with the docker-compose.yml file
    ```shell
    docker compose up -d --wait
    ```
- Run the tests
    ```shell
    ./build/tests/kafka_producer_test
    ```
- Send the message. The broker address is optional, the default is `localhost:9094`
    ```shell
    ./build/kafka_producer localhost:9094
    ```
- Run the serializer example
    ```shell
    ./build/serializer/kafka_serializer
    ```
- Stop the broker
    ```shell
    docker compose down
    ```

### Docker Build

- Build and run the container. It uses the host network, so it can reach the broker on `localhost:9094`

```shell
docker build -t kafka-client-build -f build.dockerfile .
docker run -it --rm --network host -v "$PWD":/src:ro kafka-client-build
```

- Inside the container, build in the /opt folder to not save the binaries

```shell
cmake -S /src -B build
cmake --build build
```

- With the broker started, run the tests and send the message

```shell
./build/tests/kafka_producer_test
./build/kafka_producer
```

## Known limits

- If a message is still not delivered after the 10 second flush, the producer only prints a warning. The program
  still ends without an error.
- There are no delivery callbacks, so delivery failures reported by the broker are not seen.

## License

This project is licensed under the [MIT License](LICENSE).
