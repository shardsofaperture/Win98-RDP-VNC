CC ?= cc
CFLAGS ?= -std=c89 -pedantic -Wall -Wextra -Werror -Iinclude

.PHONY: test clean
test: build/test_core
	./build/test_core

build/test_core: tests/test_core.c src/config.c src/command.c include/win98rdp.h
	mkdir -p build
	$(CC) $(CFLAGS) tests/test_core.c src/config.c src/command.c -o $@

clean:
	rm -rf build tests/test.ini
