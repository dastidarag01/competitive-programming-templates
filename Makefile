CXX ?= clang++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Wshadow -fsanitize=address,undefined -I.
BUILD_DIR := build/tests

TEST_SRCS := $(sort $(wildcard tests/test_*.cpp))
TEST_BINS := $(patsubst tests/%.cpp,$(BUILD_DIR)/%,$(TEST_SRCS))

.PHONY: test clean

test: $(TEST_BINS)
	@for bin in $(TEST_BINS); do \
		echo "Running $$bin..."; \
		./$$bin || exit 1; \
	done
	@echo "Compile-checking standalone templates..."
	$(CXX) $(CXXFLAGS) template/base.cpp -o $(BUILD_DIR)/base_check
	$(CXX) $(CXXFLAGS) -DLOCAL template/base.cpp -o $(BUILD_DIR)/base_local_check
	$(CXX) $(CXXFLAGS) template/stress_tester.cpp -o $(BUILD_DIR)/stress_tester_check
	@echo "All tests and compile checks passed!"

$(BUILD_DIR)/%: tests/%.cpp
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -rf build
