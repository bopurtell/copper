# AI-Assisted makefile because I can't be bothered to write a makefile
CXX ?= c++
CXXFLAGS ?= -O2 -Wall -Wextra -Wpedantic -std=c++17

.PHONY: all test clean

# Full target
all: build/copper

# Full target alias
build:
	mkdir -p $@

# Main exec target
build/copper: src/main.cpp src/power_flow.cpp src/power_flow.hpp src/types.hpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) src/main.cpp src/power_flow.cpp $(LDFLAGS) $(LDLIBS) -o $@

# Power flow test target
build/test_power_flow: tests/test_power_flow.cpp src/power_flow.cpp src/power_flow.hpp src/types.hpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -Isrc tests/test_power_flow.cpp src/power_flow.cpp $(LDFLAGS) $(LDLIBS) -o $@

# Macros file test target
build/test_types: tests/test_types.cpp src/types.hpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -Isrc tests/test_types.cpp $(LDFLAGS) $(LDLIBS) -o $@

# Test Suites
test: build/copper build/test_power_flow build/test_types
	./build/test_power_flow
	./build/test_types
	test "$$(./build/copper)" = "line flow bus 1 -> bus 2: 50 MW"

# Cleanup
clean:
	rm -f build/copper build/test_power_flow build/test_types
