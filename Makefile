IMAGE ?= kafka-client-build
# Outside the source folder, so git status stays clean
BUILD_DIR ?= $(CURDIR)/../$(notdir $(CURDIR))-build

# Run a command in the build image as the current user, so no file is owned by root.
# The host network lets it reach the broker on localhost:9094.
IN_IMAGE = docker run --rm --user $(shell id -u):$(shell id -g) --network host \
	-v "$(CURDIR)":/src:ro -v "$(BUILD_DIR)":/build $(IMAGE)

.PHONY: image up down build test run ci

image:
	docker build -t $(IMAGE) -f build.dockerfile .

up:
	docker compose up -d --wait

down:
	docker compose down

build: image
	mkdir -p "$(BUILD_DIR)"
	$(IN_IMAGE) cmake -S /src -B /build
	$(IN_IMAGE) cmake --build /build --parallel $(shell nproc)

test: build up
	$(IN_IMAGE) ctest --test-dir /build --output-on-failure --no-tests=error

run: build up
	$(IN_IMAGE) /build/kafka_producer

# The broker is taken down even when a step fails, and the failure is kept
ci:
	$(MAKE) test run; status=$$?; $(MAKE) down; exit $$status
