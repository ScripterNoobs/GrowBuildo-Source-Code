// Batch gt-0458 (index 457) helpers: std::function raw-layout access and the
// inlined IEEE "add" ladder used by the trampoline / damage code.
//
// libstdc++ std::function<R(Args...)> layout (32 bytes):
//   +0x00  _Any_data storage (16 bytes)
//   +0x10  _M_manager (null when empty)
//   +0x18  _M_invoker R(const _Any_data&, Args&&...)  -- every argument is
//          passed by address
// The objects that hold these functions are opaque here; offsets of the
// std::function members are given at each use (layout: opaque, GB_FIELD).
#pragma once
#include <cstdint>
#include <cstring>

#include <gb/orig.hpp>

namespace gt::b457 {

inline bool FnSet(const void* fn) { return GB_FIELD(void*, fn, 0x10) != nullptr; }

template <class Sig>
inline Sig* FnInv(const void* fn) {
    return reinterpret_cast<Sig*>(GB_FIELD(void*, fn, 0x18));
}

inline float BitsF(std::uint32_t u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

inline std::uint32_t FBits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}

// Inlined deterministic float addition a + b with an explicit special-value
// ladder (seen at 0x140793dc9, 0x1407943c8, 0x140794e48, 0x140794db9):
//   * a signalling NaN operand is returned quieted (a first),
//   * a quiet NaN operand is returned as is (a first, unless b is signalling),
//   * inf + (-inf) gives the positive default NaN 0x7fc00000 (0x140cad7a4),
//   * otherwise the hardware sum a + b.
inline float AddIeee(float a, float b) {
    const std::uint32_t A = FBits(a), B = FBits(b);
    const std::uint32_t E = 0x7f800000u, M = 0x7fffffu, Q = 0x400000u;
    if ((A & 0x7fc00000u) == E) {  // a is inf or a signalling NaN
        if ((A & M) != 0) return BitsF(A | Q);
        if ((B & E) == E) {
            if ((B & M) != 0) {
                if ((B & Q) != 0) return b;
                return BitsF(B | Q);
            }
            if (B != A) return BitsF(0x7fc00000u);
        }
        return a + b;
    }
    if ((B & E) == E) {  // b is inf or NaN
        if ((B & M) != 0) {
            if ((B & Q) == 0) return BitsF(B | Q);
            if ((A & E) == E && (A & M) != 0) return a;
            return b;
        }
        if ((A & E) == E) {
            if ((A & M) != 0) return a;
            if (B != A) return BitsF(0x7fc00000u);
        }
        return a + b;
    }
    if ((A & E) == E && (A & M) != 0) return a;  // a is a quiet NaN
    return a + b;
}

}  // namespace gt::b457
