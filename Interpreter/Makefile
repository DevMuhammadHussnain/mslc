CC = clang
CFLAGS = -std=c99 -Wall -Wextra -Wpedantic
INCLUDES = -Icompiler/include
LIBS = -lm

SOURCES = compiler/src/lexer.c \
          compiler/src/ast.c \
          compiler/src/parser.c \
          compiler/src/environment.c \
          compiler/src/interpreter.c

TESTS = $(wildcard compiler/tests/module*_test.c)

.PHONY: all build mlsc test clean install

all: mlsc

build:
	mkdir -p build

mlsc: build
	$(CC) $(CFLAGS) $(INCLUDES) $(SOURCES) compiler/src/main.c -o build/mlsc $(LIBS)
	@echo "MLSC compiler built successfully: build/mlsc"

test: build
	@passed=0; failed=0; \
	for source in $(TESTS); do \
		name=$$(basename "$$source" .c); \
		executable="build/$$name"; \
		echo "========== $$name =========="; \
		if ! $(CC) $(CFLAGS) $(INCLUDES) $(SOURCES) "$$source" -o "$$executable" $(LIBS); then \
			echo "BUILD FAILED: $$name"; \
			failed=$$((failed + 1)); \
			continue; \
		fi; \
		if "$$executable"; then \
			echo "PASS: $$name"; \
			passed=$$((passed + 1)); \
		else \
			echo "FAIL: $$name"; \
			failed=$$((failed + 1)); \
		fi; \
	done; \
	echo ""; \
	echo "========== REGRESSION SUMMARY =========="; \
	echo "Passed: $$passed"; \
	echo "Failed: $$failed"; \
	test "$$failed" -eq 0

install: mlsc
	mkdir -p "$(HOME)/.local/bin"
	ln -sf "$(CURDIR)/build/mlsc" "$(HOME)/.local/bin/mlsc"
	@echo "MLSC installed in $(HOME)/.local/bin"

clean:
	rm -f build/module*_test build/mlsc
