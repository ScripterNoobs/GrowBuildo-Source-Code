// batch_466_types.hpp - helpers for batch gt-0467 (index 466).
// No new shared struct layouts: the objects of this batch are accessed by
// observed offset (GB_FIELD) and documented in src_pending/gt/world/gt-0467.cpp.
#pragma once
#include <cstdint>
#include <xmmintrin.h>

namespace gt::world::b466 {

// cvttss2si (truncate, 0x80000000 for NaN/out of range) - exact SSE result.
inline std::int32_t Cvtt(float v) { return _mm_cvttss_si32(_mm_set_ss(v)); }

// Pattern used throughout gt::particle_extra:
//   NaN -> 0xffffff00, v >= 2^31 -> 0x7ffffeff, -2^31 >= v -> 0x7fffff00,
//   otherwise (int)v - 0x100 (wrapping).
inline std::int32_t SatMinus256(float v) {
    if (v != v) return static_cast<std::int32_t>(0xffffff00u);
    if (v >= 2147483648.0f) return 0x7ffffeff;
    if (-2147483648.0f >= v) return 0x7fffff00;
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(Cvtt(v)) - 0x100u);
}

// Same without the upper bound check (callers proved v <= 255).
inline std::int32_t SatMinus256NoUpper(float v) {
    if (v != v) return static_cast<std::int32_t>(0xffffff00u);
    if (-2147483648.0f >= v) return 0x7fffff00;
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(Cvtt(v)) - 0x100u);
}

// NaN -> 0, v >= 2^31 -> INT_MAX, -2^31 >= v -> INT_MIN, else (int)v.
inline std::int32_t SatInt(float v) {
    if (v != v) return 0;
    if (v >= 2147483648.0f) return 0x7fffffff;
    if (-2147483648.0f >= v) return static_cast<std::int32_t>(0x80000000u);
    return Cvtt(v);
}

inline std::uint64_t PackFloats(float a, float b) {
    std::uint32_t ua, ub;
    __builtin_memcpy(&ua, &a, 4);
    __builtin_memcpy(&ub, &b, 4);
    return static_cast<std::uint64_t>(ua) | (static_cast<std::uint64_t>(ub) << 32);
}

}  // namespace gt::world::b466
