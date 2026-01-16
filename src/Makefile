CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -g
TEST_FLAGS = $(CFLAGS) --coverage

CHECK_INC = $(shell find /opt/homebrew/include /usr/local/include /usr/include 2>/dev/null -name "check.h" | head -1 | xargs dirname 2>/dev/null)
CHECK_LIB = $(shell find /opt/homebrew/lib /usr/local/lib /usr/lib 2>/dev/null -name "libcheck*" | head -1 | xargs dirname 2>/dev/null)

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    LDFLAGS = -lcheck -lm -lpthread
else
    LDFLAGS = -lcheck -lm -lpthread -lrt -lsubunit
endif

SOURCES = s21_arithmetic.c s21_comparison.c s21_converters.c s21_roundings.c
OBJECTS = $(SOURCES:.c=.o)
LIBRARY = s21_decimal.a
TEST_SRC = ../tests/tests.c
TEST_EXEC = ../tests/test_decimal
GCOV_DIR = gcov_report

.PHONY: all clean test s21_decimal.a gcov_report

all: s21_decimal.a

%.o: %.c
	$(CC) $(CFLAGS) -I. -c $< -o $@

s21_decimal.a: $(OBJECTS)
	ar rcs $(LIBRARY) $(OBJECTS)
	ranlib $(LIBRARY)

test: $(LIBRARY)
	@if [ ! -f $(TEST_SRC) ]; then \
		echo "Error: $(TEST_SRC) not found"; exit 1; \
	fi
	@if [ -z "$(CHECK_INC)" ]; then \
		echo "Error: Check library not found. Install: brew install check"; exit 1; \
	fi
	$(CC) $(TEST_FLAGS) -I$(CHECK_INC) -I. $(TEST_SRC) -L. -L$(CHECK_LIB) $(LIBRARY) $(LDFLAGS) -o $(TEST_EXEC)
	@$(TEST_EXEC)

gcov_report: clean
	@mkdir -p $(GCOV_DIR)
	@$(MAKE) CFLAGS="$(CFLAGS) --coverage" s21_decimal.a
	@$(MAKE) test
	@if command -v lcov >/dev/null 2>&1 && command -v genhtml >/dev/null 2>&1; then \
		lcov -c -d . -o $(GCOV_DIR)/coverage.info --ignore-errors empty 2>/dev/null || true; \
		lcov -r $(GCOV_DIR)/coverage.info '/usr/include/*' '*/tests/*' -o $(GCOV_DIR)/coverage.info 2>/dev/null || true; \
		genhtml $(GCOV_DIR)/coverage.info -o $(GCOV_DIR) 2>/dev/null || true; \
		if [ -f "$(GCOV_DIR)/index.html" ]; then \
			echo "HTML report: $(GCOV_DIR)/index.html"; \
		else \
			echo "Warning: index.html not created, using alternative method..."; \
			gcov *.c; \
			mv *.gcov $(GCOV_DIR)/ 2>/dev/null || true; \
		fi; \
	else \
		echo "Error: lcov and genhtml not found. Install: brew install lcov"; \
		exit 1; \
	fi

clean:
	rm -rf $(OBJECTS) $(LIBRARY) $(TEST_EXEC) $(GCOV_DIR)
	find . -name "*.o" -o -name "*.gcda" -o -name "*.gcno" -o -name "*.gcov" | xargs rm -f 2>/dev/null || true
	rm -rf ../tests/*.gcda ../tests/*.gcno ../tests/*.gcov ../tests/*.dSYM