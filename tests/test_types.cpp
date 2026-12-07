///////////////////////////////////////////////////////////////////////////////////////////////////////
// "test_types.cpp"
//
// TYPE AND MACRO TESTS
//
// Tests for the repo-wide type aliases and macros.
// 
// Note: AI-Written.
// I cant be bothered to write tests.
///////////////////////////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////////////////////////
// Includes (Local)
///////////////////////////////////////////////////////////////////////////////////////////////////////
#include "types.hpp"

///////////////////////////////////////////////////////////////////////////////////////////////////////
// Includes (STL)
///////////////////////////////////////////////////////////////////////////////////////////////////////
#include <algorithm>
#include <cstdlib>
#include <functional>
#include <type_traits>

///////////////////////////////////////////////////////////////////////////////////////////////////////
// Type Tests
///////////////////////////////////////////////////////////////////////////////////////////////////////
static_assert(std::is_same_v<copper::VI, std::vector<int>>);
static_assert(std::is_same_v<copper::VVI, std::vector<copper::VI>>);
static_assert(std::is_same_v<copper::VVD, std::vector<copper::VD>>);
static_assert(std::is_same_v<copper::VPII, std::vector<std::pair<int, int>>>);
static_assert(std::is_same_v<copper::I8, std::int8_t>);
static_assert(std::is_same_v<copper::U8, std::uint8_t>);
static_assert(std::is_same_v<copper::I16, std::int16_t>);
static_assert(std::is_same_v<copper::U16, std::uint16_t>);
static_assert(std::is_same_v<copper::I32, std::int32_t>);
static_assert(std::is_same_v<copper::U32, std::uint32_t>);
static_assert(sizeof(copper::I64) == 8);
static_assert(sizeof(copper::U64) == 8);
static_assert(sizeof(copper::F32) == 4);
static_assert(sizeof(copper::F64) == 8);
static_assert(std::is_same_v<copper::Size, std::size_t>);

///////////////////////////////////////////////////////////////////////////////////////////////////////
// CUDA Macro Tests
///////////////////////////////////////////////////////////////////////////////////////////////////////
COPPER_HOST_DEVICE constexpr copper::U32 annotated_value(copper::U32 n) {
    return n;
}

COPPER_HOST constexpr copper::U32 host_value(copper::U32 n) {
    return annotated_value(n);
}

COPPER_DEVICE copper::U32 device_value(copper::U32 n) {
    return annotated_value(n);
}

#if defined(__CUDACC__) || defined(__CUDA__)
__global__ void test_device_value(copper::U32* result, copper::U32 n) {
    *result = device_value(n);
}
#endif

///////////////////////////////////////////////////////////////////////////////////////////////////////
// MAIN
///////////////////////////////////////////////////////////////////////////////////////////////////////
int main() {
    if (host_value(33) != 33) {
        return EXIT_FAILURE;
    }

    copper::VI values{3, 1, 2};
    std::sort(ALL(values));
    if (values != copper::VI{1, 2, 3} || SZ(values) != 3) {
        return EXIT_FAILURE;
    }

    std::sort(RALL(values));
    if (values != copper::VI{3, 2, 1}) {
        return EXIT_FAILURE;
    }

    const int array[]{1, 2, 3};
    if (!std::is_sorted(ALL(array)) || SZ(array) != 3 ||
        !std::is_sorted(RALL(array), std::greater<int>{})) {
        return EXIT_FAILURE;
    }

    const copper::VI empty;
    if (SZ(empty) != 0 || !std::is_sorted(ALL(empty))) {
        return EXIT_FAILURE;
    }

    copper::VI indices;
    copper::Size bound_evaluations = 0;
    COPPER_FOR(i, (++bound_evaluations, values.sz())) {
        static_assert(std::is_same_v<decltype(i), copper::Size>);
        indices.PB(static_cast<int>(i));
    }
    if (indices != copper::VI{0, 1, 2} || indices.sz() != SZ(values) ||
        bound_evaluations != 1 || empty.sz() != 0) {
        return EXIT_FAILURE;
    }

    copper::Size count = 0;
    COPPER_FOR(i, indices.sz()) {
        COPPER_FOR(j, i) {
            ++count;
        }
    }
    COPPER_FOR(i, empty.sz()) {
        return EXIT_FAILURE;
    }
    if (count != 3) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
