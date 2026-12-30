
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -Iinclude

CORE = src/core/rns_bytes.c
TEST = tests/test_bytes.c

all: test_bytes

test_bytes: $(CORE) $(TEST)
	$(CC) $(CFLAGS) $(CORE) $(TEST) -o test_bytes

test: test_bytes
	./test_bytes

clean:
	rm -f test_bytes

.PHONY: all test clean
