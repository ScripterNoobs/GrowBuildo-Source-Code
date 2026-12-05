// pr-0169 (batch 168): std::function<> support code for small functors
// stored in place (libstdc++ _Function_base::_Base_manager<F>::_M_manager and
// _Function_handler<...>::_M_invoke instances), 0x14026a2a0..0x14026ad1d,
// plus an lrand48-style generator (0x14026ac00).
//
// _M_manager(_Any_data& dest, const _Any_data& src, _Manager_operation op):
//   op 0 -> dest = &typeid(F);  op 1 -> dest = &src;
//   op 2 -> copy the functor (8 or 16 bytes; nothing for empty functors);
//   op 3 -> nothing.  Always returns false (xor eax,eax).
// Typeinfo objects are referenced by address (lea .rdata) or loaded from a
// .refptr slot (mov [rip]) exactly as the original does.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace proton {
namespace {

inline std::uint64_t ManagerEmpty(void** dest, void* src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

inline std::uint64_t Manager8(void** dest, void* src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
        return 0;
    }
    if (op == 2) *reinterpret_cast<std::uint64_t*>(dest) = *static_cast<const std::uint64_t*>(src);
    return 0;
}

inline std::uint64_t Manager16(void** dest, void* src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
        return 0;
    }
    if (op == 2) {
        std::uint8_t tmp[16];
        std::memcpy(tmp, src, 16);
        std::memcpy(dest, tmp, 16);
    }
    return 0;
}

// Clamp + truncate used by the coordinate invokers:
//   NaN -> 0; x >= [0x140c0a884] -> that; [0x140c0a888] >= x -> that;
//   else (float)(int)x  (cvttss2si / cvtsi2ss).
inline float ClampTrunc(float x) {
    if (x != x) return 0.0f;
    float hi = GB_G(const float, 0x140c0a884);
    if (x >= hi) return hi;
    float lo = GB_G(const float, 0x140c0a888);
    if (lo >= x) return lo;
    return static_cast<float>(static_cast<std::int32_t>(x));
}

}  // namespace

#define PR169_MGR(NAME, KIND, TI_EXPR)                                  \
    std::uint64_t NAME(void** dest, void* src, int op) {                \
        return KIND(dest, src, op, TI_EXPR);                            \
    }
#define PR169_TI(VA) const_cast<void*>(static_cast<const void*>(GB_GP(const std::uint8_t, VA)))
#define PR169_REF(VA) GB_G(void*, VA)

PR169_MGR(sub_14026a2a0, ManagerEmpty, PR169_TI(0x140c0a438))
PR169_MGR(sub_14026a2d0, Manager16, PR169_TI(0x140c0a418))
PR169_MGR(sub_14026a320, Manager8, PR169_TI(0x140c0a3f8))
PR169_MGR(sub_14026a4c0, Manager8, PR169_TI(0x140c0a3e8))
PR169_MGR(sub_14026a580, Manager8, PR169_TI(0x140c0a3d8))
PR169_MGR(sub_14026a5c0, ManagerEmpty, PR169_TI(0x140c0a3c8))
PR169_MGR(sub_14026a5f0, Manager8, PR169_TI(0x140c0a3b8))
PR169_MGR(sub_14026a630, ManagerEmpty, PR169_TI(0x140c0a3a8))
PR169_MGR(sub_14026a660, ManagerEmpty, PR169_TI(0x140c0a398))
PR169_MGR(sub_14026a690, Manager16, PR169_REF(0x140d06e50))
PR169_MGR(sub_14026a7b0, Manager8, PR169_TI(0x140c0a378))
PR169_MGR(sub_14026a800, Manager8, PR169_TI(0x140c0a368))
PR169_MGR(sub_14026a870, Manager8, PR169_REF(0x140d06e80))
PR169_MGR(sub_14026a910, ManagerEmpty, PR169_TI(0x140c0a358))
PR169_MGR(sub_14026a940, Manager8, PR169_REF(0x140d06ea0))
PR169_MGR(sub_14026a9a0, Manager16, PR169_TI(0x140c0a348))
PR169_MGR(sub_14026a9f0, Manager8, PR169_TI(0x140c0a338))
PR169_MGR(sub_14026aa30, Manager8, PR169_REF(0x140d06e90))
PR169_MGR(sub_14026aa70, ManagerEmpty, PR169_TI(0x140c0a328))
PR169_MGR(sub_14026aaa0, ManagerEmpty, PR169_TI(0x140c0a308))
PR169_MGR(sub_14026aad0, Manager8, PR169_REF(0x140d06eb0))
PR169_MGR(sub_14026ab10, ManagerEmpty, PR169_TI(0x140c0a2f8))
PR169_MGR(sub_14026ab50, ManagerEmpty, PR169_REF(0x140d06bb0))
PR169_MGR(sub_14026ab80, Manager16, PR169_TI(0x140c0a2e8))
PR169_MGR(sub_14026abc0, Manager8, PR169_TI(0x140c0a2d8))
PR169_MGR(sub_14026ac30, ManagerEmpty, PR169_TI(0x140c0a2c8))
PR169_MGR(sub_14026ac60, Manager8, PR169_TI(0x140c0a2b8))
PR169_MGR(sub_14026aca0, Manager8, PR169_REF(0x140d06cf0))
PR169_MGR(sub_14026ace0, Manager8, PR169_TI(0x140c0a2a8))

#undef PR169_MGR
#undef PR169_TI
#undef PR169_REF

// ---- _M_invoke instances ------------------------------------------------

// 0x14026a310: p = captured pointer; returns u32 at p + 0x38.
std::uint32_t sub_14026a310(void** functor) {
    const char* p = static_cast<const char*>(functor[0]);
    return *reinterpret_cast<const std::uint32_t*>(p + 0x38);
}

namespace {
// Shared prologue of 0x14026a360 / 0x14026a500 (camera-like object):
//   +0x9c8 (u64) = 0;  +0x9b8..+0x9c7 = {f[0x1aa0], f[0x1aa4], s0, s0};
//   +0x9d0 = (float)*screenX / s0;  +0x9d4 = (float)*screenY / s0
// where s0 = float at +0x1a80 and screenX/screenY are ints reached through
// the .refptr slots 0x140d099a0 / 0x140d099b0.
inline void UpdateViewScale(char* obj, float f5, float f6, float s0) {
    *reinterpret_cast<std::uint64_t*>(obj + 0x9c8) = 0;
    float* v = reinterpret_cast<float*>(obj + 0x9b8);
    v[0] = f5;
    v[1] = f6;
    v[2] = s0;
    v[3] = s0;
    std::int32_t ix = *GB_G(const std::int32_t*, 0x140d099a0);
    std::int32_t iy = *GB_G(const std::int32_t*, 0x140d099b0);
    float* d = reinterpret_cast<float*>(obj + 0x9d0);
    float qx = static_cast<float>(ix) / s0;
    float qy = static_cast<float>(iy) / s0;
    d[0] = qx;
    d[1] = qy;
}
}  // namespace

// 0x14026a360: (in x, in y, out x, out y) world->screen-ish transform.
void sub_14026a360(void** functor, const float* inX, const float* inY, float* outX, float* outY) {
    char* obj = static_cast<char*>(functor[0]);
    float ax = *inX;
    float f5 = *reinterpret_cast<const float*>(obj + 0x1aa0);
    float f6 = *reinterpret_cast<const float*>(obj + 0x1aa4);
    float s0 = *reinterpret_cast<const float*>(obj + 0x1a80);
    float ay = *inY;
    UpdateViewScale(obj, f5, f6, s0);
    float x = ((ax - f5) + 0.0f) * s0;
    float y = ((ay - f6) + 0.0f) * s0;
    float rx = ClampTrunc(x);
    float ry = ClampTrunc(y);
    *outX = rx;
    *outY = ry;
}

// 0x14026a500: only the view-scale update of 0x14026a360.
void sub_14026a500(void** functor) {
    char* obj = static_cast<char*>(functor[0]);
    float f6 = *reinterpret_cast<const float*>(obj + 0x1aa4);
    float s0 = *reinterpret_cast<const float*>(obj + 0x1a80);
    float f5 = *reinterpret_cast<const float*>(obj + 0x1aa0);
    UpdateViewScale(obj, f5, f6, s0);
}

// 0x14026a6d0: p = captured float block;
//   x = ((*inX - p[0]) + p[4]) * p[2];  y = ((*inY - p[1]) + p[5]) * p[3];
//   outputs clamped/truncated.
void sub_14026a6d0(void** functor, const float* inX, const float* inY, float* outX, float* outY) {
    const float* p = static_cast<const float*>(functor[0]);
    float x = ((*inX - p[0]) + p[4]) * p[2];
    float y = ((*inY - p[1]) + p[5]) * p[3];
    float rx = ClampTrunc(x);
    float ry = ClampTrunc(y);
    *outX = rx;
    *outY = ry;
}

// 0x14026a7f0: returns u64 at captured pointer + 8.
std::uint64_t sub_14026a7f0(void** functor) {
    const char* p = static_cast<const char*>(functor[0]);
    return *reinterpret_cast<const std::uint64_t*>(p + 8);
}

// 0x14026a840: e = *(char**)(captured + 0x68) + *idx * 0xf8 (64-bit index);
//   returns e[0x1c] == 3 (branch structure on e[0xa0] kept).
bool sub_14026a840(void** functor, const std::int64_t* idx) {
    const char* owner = static_cast<const char*>(functor[0]);
    const char* e = *reinterpret_cast<const char* const*>(owner + 0x68) + *idx * 0xf8;
    std::uint8_t kind = static_cast<std::uint8_t>(e[0x1c]);
    if (e[0xa0] == 0 && kind == 0) return false;
    return kind == 3;
}

// 0x14026a8b0: membership test of a u16 id.
bool sub_14026a8b0(void* /*functor*/, const std::uint16_t* id) {
    std::uint32_t v = *id;
    if (v == 0xf2 || v == 0x704 || v == 0x968 || v == 0xb86) return true;
    return v == 0x114c || v == 0x12c2 || v == 0x148c;
}

// 0x14026a980: functor {T** a; char* b;}: returns *a != b + 0x148.
bool sub_14026a980(void** functor) {
    char** a = static_cast<char**>(functor[0]);
    char* b = static_cast<char*>(functor[1]);
    return *a != b + 0x148;
}

// 0x14026a9e0: returns u32 at (**captured) + 0x4c.
std::uint32_t sub_14026a9e0(void** functor) {
    const char* p = *static_cast<const char* const*>(functor[0]);
    return *reinterpret_cast<const std::uint32_t*>(p + 0x4c);
}

// 0x14026ab40: returns the u16 argument (movzwl).
std::uint32_t sub_14026ab40(void* /*functor*/, const std::uint16_t* v) { return *v; }

// 0x14026ac00: lrand48-style step on the 48-bit state reached through the
// .refptr slot 0x140d04bc0: s = (s * 0x5deece66d + 0xb) & 0xffffffffffff;
// returns s >> 17.
std::uint64_t sub_14026ac00() {
    std::uint64_t* s = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t v = (*s * 0x5deece66dull + 0xbull) & 0xffffffffffffull;
    *s = v;
    return v >> 17;
}

}  // namespace proton

#define PR169_HOOK(VA) GB_HOOK(0x##VA, proton::sub_##VA)
PR169_HOOK(14026a2a0)
PR169_HOOK(14026a2d0)
PR169_HOOK(14026a310)
PR169_HOOK(14026a320)
PR169_HOOK(14026a360)
PR169_HOOK(14026a4c0)
PR169_HOOK(14026a500)
PR169_HOOK(14026a580)
PR169_HOOK(14026a5c0)
PR169_HOOK(14026a5f0)
PR169_HOOK(14026a630)
PR169_HOOK(14026a660)
PR169_HOOK(14026a690)
PR169_HOOK(14026a6d0)
PR169_HOOK(14026a7b0)
PR169_HOOK(14026a7f0)
PR169_HOOK(14026a800)
PR169_HOOK(14026a840)
PR169_HOOK(14026a870)
PR169_HOOK(14026a8b0)
PR169_HOOK(14026a910)
PR169_HOOK(14026a940)
PR169_HOOK(14026a980)
PR169_HOOK(14026a9a0)
PR169_HOOK(14026a9e0)
PR169_HOOK(14026a9f0)
PR169_HOOK(14026aa30)
PR169_HOOK(14026aa70)
PR169_HOOK(14026aaa0)
PR169_HOOK(14026aad0)
PR169_HOOK(14026ab10)
PR169_HOOK(14026ab40)
PR169_HOOK(14026ab50)
PR169_HOOK(14026ab80)
PR169_HOOK(14026abc0)
PR169_HOOK(14026ac00)
PR169_HOOK(14026ac30)
PR169_HOOK(14026ac60)
PR169_HOOK(14026aca0)
PR169_HOOK(14026ace0)
#undef PR169_HOOK
