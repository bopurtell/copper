///////////////////////////////////////////////////////////////////////////////////////////////////////
// "test_power_flow.cpp"
//
// POWER FLOW TESTS
//
// Tests for the power flow library.
// 
// Note: AI-Written.
// I cant be bothered to write tests.
///////////////////////////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////////////////////////
// Includes (Local)
///////////////////////////////////////////////////////////////////////////////////////////////////////
#include "power_flow.hpp"

///////////////////////////////////////////////////////////////////////////////////////////////////////
// Includes (STL)
///////////////////////////////////////////////////////////////////////////////////////////////////////
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

///////////////////////////////////////////////////////////////////////////////////////////////////////
// Test Helpers
///////////////////////////////////////////////////////////////////////////////////////////////////////

namespace {

void expect_flows(const std::vector<double>& actual,
                  const std::vector<double>& expected) {
    if (actual.size() != expected.size()) {
        std::cerr << "Unexpected number of line flows\n";
        std::exit(EXIT_FAILURE);
    }

    for (std::size_t line = 0; line < expected.size(); ++line) {
        if (!(std::abs(actual[line] - expected[line]) <= 1e-12)) {
            std::cerr << "Line " << line << ": expected " << expected[line]
                      << ", got " << actual[line] << '\n';
            std::exit(EXIT_FAILURE);
        }
    }
}

} // namespace

///////////////////////////////////////////////////////////////////////////////////////////////////////
// MAIN
///////////////////////////////////////////////////////////////////////////////////////////////////////
int main() {
    const std::vector<std::vector<double>> two_bus{{1.0, 0.0}};
    expect_flows(copper::power_flow(two_bus, {50.0, -50.0}), {50.0});
    expect_flows(copper::power_flow(two_bus, {-50.0, 50.0}), {-50.0});

    // Equal-reactance three-bus triangle, reference bus 3, with lines
    // oriented 1 -> 2, 1 -> 3, and 2 -> 3 respectively.
    const std::vector<std::vector<double>> three_bus{
        {1.0 / 3.0, -1.0 / 3.0, 0.0},
        {2.0 / 3.0, 1.0 / 3.0, 0.0},
        {1.0 / 3.0, 2.0 / 3.0, 0.0},
    };
    expect_flows(copper::power_flow(three_bus, {60.0, -15.0, -45.0}),
                 {25.0, 35.0, 10.0});

    try {
        copper::power_flow({{1.0}}, {50.0, -50.0});
        std::cerr << "Expected a dimension mismatch error\n";
        return EXIT_FAILURE;
    } catch (const std::invalid_argument&) {
    }

    std::cout << "Power flow tests passed\n";
}
