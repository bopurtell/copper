///////////////////////////////////////////////////////////////////////////////////////////////////////
// University of Florida
// Author: Bohdan Purtel
// "types.hpp"
//
// MACROS - C++, Repo-Wide
// 
// Series of macros that I use across my normal C/C++ coding (namely from competitive programming).
///////////////////////////////////////////////////////////////////////////////////////////////////////
#pragma once

///////////////////////////////////////////////////////////////////////////////////////////////////////
// Includes (STL)
///////////////////////////////////////////////////////////////////////////////////////////////////////
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

///////////////////////////////////////////////////////////////////////////////////////////////////////
// CUDA Macros
///////////////////////////////////////////////////////////////////////////////////////////////////////
#if defined(__CUDACC__) || defined(__CUDA__)
  #define COPPER_HOST __host__
  #define COPPER_DEVICE __device__
  #define COPPER_HOST_DEVICE __host__ __device__
#else
  #define COPPER_HOST
  #define COPPER_DEVICE
  #define COPPER_HOST_DEVICE
#endif

///////////////////////////////////////////////////////////////////////////////////////////////////////
// Type Macros
///////////////////////////////////////////////////////////////////////////////////////////////////////

namespace copper {
  using LL    = long long;
  using ULL   = unsigned long long;
  using I8    = std::int8_t;
  using U8    = std::uint8_t;
  using I16   = std::int16_t;
  using U16   = std::uint16_t;
  using I32   = std::int32_t;
  using U32   = std::uint32_t;
  using I64   = std::int64_t;
  using U64   = std::uint64_t;
  using F32   = float;
  using F64   = double;
  using Size  = std::size_t;

  static_assert(sizeof(F32) == 4 && sizeof(F64) == 8);

  using VI    = std::vector<int>;
  using VLL   = std::vector<LL>;
  using VD    = std::vector<double>;
  using VS    = std::vector<std::string>;
  using VB    = std::vector<bool>;

  using VVI   = std::vector<VI>;
  using VVLL  = std::vector<VLL>;
  using VVD   = std::vector<VD>;

  using PII   = std::pair<int, int>;
  using PLL   = std::pair<LL, LL>;
  using VPII  = std::vector<PII>;
  using VPLL  = std::vector<PLL>;
} // namespace copper

///////////////////////////////////////////////////////////////////////////////////////////////////////
// Algs
///////////////////////////////////////////////////////////////////////////////////////////////////////
// ALL and RALL expand to iterator pairs for STL algorithms. Pass a named
// container (or array), since the argument is evaluated twice.
#define ALL(container) ::std::begin((container)), ::std::end((container))
#define RALL(container) ::std::rbegin((container)), ::std::rend((container))
#define SZ(container) ::std::size((container))

// Member shorthands: container.PB(value) and container.sz().
#define PB push_back
#define sz size

// Loop over [0, bound), evaluating the nonnegative bound once.
// The index must be an identifier; avoid copper_loop_end_<index> in the bound and body.
#define COPPER_FOR(index, bound) \
    for (::copper::Size copper_loop_end_##index = (bound), index = 0; \
         index < copper_loop_end_##index; ++index)
