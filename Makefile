TARGET    := pibridge
BUILD_DIR ?= build/native
SANITIZE  ?= 0
PI_HOST   ?= pibridge
IMAGE     := pibridge-build
PLATFORM  := linux/arm64

SRCS := $(wildcard src/*.c)
OBJS := $(SRCS:src/%.c=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)
BIN  := $(BUILD_DIR)/$(TARGET)

CFLAGS   := -std=gnu17 -Wall -Wextra -Wpedantic -g -O0 -MMD -MP
LDFLAGS  :=
LDLIBS   :=

ifeq ($(SANITIZE),1)
CFLAGS   += -fsanitize=address,undefined -fno-omit-frame-pointer
LDFLAGS  += -fsanitize=address,undefined
endif

.PHONY: all asan image pi dev deploy clean

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR):
	mkdir -p $@

asan:
	$(MAKE) BUILD_DIR=build/asan SANITIZE=1

image:
	docker build --platform $(PLATFORM) -t $(IMAGE) .

pi:
	docker run --rm --platform $(PLATFORM) \
		-v "$(CURDIR)":/src --user "$$(id -u):$$(id -g)" \
		$(IMAGE) make BUILD_DIR=build/pi

dev:
	docker run --rm -it --platform $(PLATFORM) --name pibridge-dev\
		-v "$(CURDIR)":/src --user "$$(id -u):$$(id -g)" \
		$(IMAGE) bash

deploy: pi
		scp build/pi/$(TARGET) $(PI_HOST):

clean:
	rm -rf build

-include $(DEPS)