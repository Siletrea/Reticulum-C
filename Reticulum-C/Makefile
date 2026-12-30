
DEVKITPRO ?= /opt/devkitpro
DEVKITARM ?= $(DEVKITPRO)/devkitARM
PORTLIBS  ?= $(DEVKITPRO)/portlibs/3ds

CC = $(DEVKITARM)/bin/arm-none-eabi-gcc

CFLAGS = -std=c11 -Wall -Wextra -Werror \
         -march=armv6k -mtune=mpcore \
         -mfloat-abi=hard -mtp=soft \
         -Iinclude -I$(PORTLIBS)/include

SOURCES = \
    src/core/rns_bytes.c \
    src/crypto/rns_sha256.c \
    src/crypto/rns_kdf.c \
    src/protocol/rns_packet.c

TESTS = \
    tests/test_bytes.c \
    tests/test_sha256.c \
    tests/test_kdf.c \
    tests/test_packet.c \
    tests/test_mbedtls.c

OBJECTS = $(patsubst %.c,build/%.o,$(SOURCES) $(TESTS))

all: $(OBJECTS)

build/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

test: all
	@echo "All source and test files compiled successfully."
	@echo "Runtime testing requires a 3DS homebrew test executable."

clean:
	rm -rf build

.PHONY: all test clean
