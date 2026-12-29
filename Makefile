IMAGE ?= kafka-client-build
# Outside the source folder, so git status stays clean
BUILD_DIR ?= $(CURDIR)/../$(notdir $(CURDIR))-build
COMPOSE ?= docker compose

# ci has its own broker and build folder, so it never touches the ones you work with
CI_BUILD_DIR = $(CURDIR)/../$(notdir $(CURDIR))-ci-build
CI_VARS = COMPOSE="docker compose -p kafka-client-ci" BUILD_DIR="$(CI_BUILD_DIR)"

# Run a command in the build image as the current user, so no file is owned by root.
# The host network lets it reach the broker on localhost:9094.
IN_IMAGE = docker run --rm --user $(shell id -u):$(shell id -g) --network host \
	-v "$(CURDIR)":/src:ro -v "$(BUILD_DIR)":/build $(IMAGE)

.PHONY: image up down down-volumes build test run ci

image:
	docker build -t $(IMAGE) -f build.dockerfile .

up:
	$(COMPOSE) up -d --wait

down:
	$(COMPOSE) down

build: image
	mkdir -p "$(BUILD_DIR)"
	$(IN_IMAGE) cmake -S /src -B /build
	$(IN_IMAGE) cmake --build /build --parallel $(shell nproc)

test: build up
	$(IN_IMAGE) ctest --test-dir /build --output-on-failure --no-tests=error

run: build up
	$(IN_IMAGE) /build/kafka_producer

# Starts clean, even after a run that was cancelled, and removes the ci broker
# and its data even when a step fails. The failure is kept.
ci:
	$(MAKE) down-volumes $(CI_VARS)
	rm -rf "$(CI_BUILD_DIR)"
	$(MAKE) test run $(CI_VARS); status=$$?; $(MAKE) down-volumes $(CI_VARS); exit $$status

# Also deletes the broker data
down-volumes:
	$(COMPOSE) down --volumes
