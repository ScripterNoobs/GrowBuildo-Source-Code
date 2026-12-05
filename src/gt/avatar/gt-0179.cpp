// Batch gt-0179 (index 178): gt-app functions at 0x140274920..0x14027525b.
//
// Translated from text/chunks/1402719f0.asm (lines 3026..3710) and the
// ida-full Hex-Rays output.  The range is a run of std::function _M_invoke /
// _M_manager instantiations of small lambdas:
//   * managers (op 0 __get_type_info, 1 __get_functor_ptr, 2 __clone_functor,
//     3 __destroy_functor; all return false).  The type_info is either a
//     local typeinfo object (lea) or loaded through a .refptr slot (mov).
//   * invokers: screen-size getters (*[0x140d099a0] / *[0x140d099b0] are the
//     two int globals 0x140dec2b8 / 0x140dec2bc), a rect filler reading
//     floats +0x1aa0/+0x1aa4/+0x1a80 of a captured object, the drand48-style
//     LCG (state at *[0x140d04bc0] == 0x140b9b0d0) with a call counter,
//     atan2 in degrees, vector length, and a 264-byte element index helper.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140008d50();                // application singleton getter (0x115f0 bytes)
float atan2f(float y, float x);       // CRT import thunk 0x1409e14d0
}

namespace gt::avatar {

// ---------------------------------------------------------------------------
// Invokers

// 0x140274920: int lambda returning **[0x140d099a0] (int global 0x140dec2b8).
std::int32_t Invoke_4920() {
    return *GB_G(std::int32_t*, 0x140d099a0);
}

// 0x140274960: singleton = sub_140008d50(); p = singleton + 0x2c0;
// *[0x140d04f40] = p; *[0x140d04df0] = 3; optional callback *[0x140d04f50]
// (0, p, 3, *[0x140d04ea0]) may replace p; stores p into *captured[0].
// Returns captured[1] (left in rax by the original).
using Cb4960 = void* (*)(void*, void*, std::int32_t, void*);
void* Invoke_4960(void** self) {
    char* app = static_cast<char*>(sub_140008d50());
    void** out = static_cast<void**>(self[0]);
    void* p = app + 0x2c0;
    *GB_G(void**, 0x140d04f40) = p;
    *GB_G(std::int32_t*, 0x140d04df0) = 3;
    Cb4960 cb = *GB_G(Cb4960*, 0x140d04f50);
    if (cb != nullptr) {
        void* r = cb(nullptr, p, 3, *GB_G(void**, 0x140d04ea0));
        if (r != nullptr) p = r;
    }
    void* ret = self[1];
    *out = p;
    return ret;
}

// Shared body of 0x140274a50 / 0x140274b20: fills *dst from src floats and
// the two screen-size ints.  Load order follows the original exactly.
static inline char* FillRect(void** cap) {
    char* src = static_cast<char*>(cap[1]);
    char* dst = static_cast<char*>(cap[0]);
    GB_FIELD(float, dst, 0x0) = GB_FIELD(float, src, 0x1aa0);
    GB_FIELD(float, dst, 0x4) = GB_FIELD(float, src, 0x1aa4);
    float s = GB_FIELD(float, src, 0x1a80);
    std::int32_t h = *GB_G(std::int32_t*, 0x140d099b0);
    std::int32_t* wp = GB_G(std::int32_t*, 0x140d099a0);
    GB_FIELD(float, dst, 0x8) = s;
    GB_FIELD(float, dst, 0xc) = s;
    std::int32_t w = *wp;
    GB_FIELD(float, dst, 0x20) = static_cast<float>(w);
    GB_FIELD(float, dst, 0x24) = static_cast<float>(h);
    return dst;
}

// 0x140274a50
void* Invoke_4a50(void** self) {
    return FillRect(self);
}

// 0x140274b20: only when byte +0x18c of *self[0] is set; returns 0 otherwise.
void* Invoke_4b20(void** self) {
    if (GB_FIELD(std::uint8_t, self[0], 0x18c) == 0) return nullptr;
    return FillRect(static_cast<void**>(self[1]));
}

// 0x140274c70: returns the captured pointer.
void* Invoke_4c70(void** self) {
    return self[0];
}

// 0x140274cf0: 1-based index of *b in the array at **(a+8) (element 264 bytes),
// 0 when *b is null.  64-bit sar, then 32-bit multiply by 33^-1 mod 2^32.
std::uint32_t Invoke_4cf0(void* /*functor*/, void* a, void** b) {
    std::uint32_t r = 0;
    char* item = static_cast<char*>(*b);
    if (item != nullptr) {
        char* base = *GB_FIELD(char**, a, 0x8);
        std::int64_t d = static_cast<std::int64_t>(item - base) >> 3;
        r = static_cast<std::uint32_t>(d) * 0xbdef7bdfu + 1u;
    }
    return r;
}

// 0x140274d50: ++*counter; 48-bit LCG step (drand48 constants); returns state>>17.
std::uint64_t Invoke_4d50(std::int32_t** self) {
    std::uint64_t* state = GB_G(std::uint64_t*, 0x140d04bc0);
    *self[0] += 1;
    std::uint64_t v = (*state * 0x5deece66dull + 0xbull) & 0xffffffffffffull;
    *state = v;
    return v >> 17;
}

// 0x140274e10: atan2(a.y-b.y, a.x-b.x) * C1 / C2 (180 / pi) as float.
float Invoke_4e10(void* /*functor*/, const float* a, const float* b) {
    float x = a[0] - b[0];
    float y = a[1] - b[1];
    float r = atan2f(y, x);
    r = r * GB_G(float, 0x140c0f950);
    r = r / GB_G(float, 0x140c0f954);
    return r;
}

// 0x140274e80: length of a 2D vector.
float Invoke_4e80(void* /*functor*/, const float* v) {
    float x = v[0] * v[0];
    float y = v[1] * v[1];
    return __builtin_sqrtf(x + y);
}

// 0x140275220: same LCG step as 0x140274d50, result (low 32 bits) stored to
// +0x18 of the second capture.
std::uint64_t Invoke_5220(void** self) {
    std::uint64_t* state = GB_G(std::uint64_t*, 0x140d04bc0);
    std::int32_t* counter = static_cast<std::int32_t*>(self[0]);
    char* obj = static_cast<char*>(self[1]);
    *counter += 1;
    std::uint64_t v = (*state * 0x5deece66dull + 0xbull) & 0xffffffffffffull;
    *state = v;
    v >>= 17;
    GB_FIELD(std::uint32_t, obj, 0x18) = static_cast<std::uint32_t>(v);
    return v;
}

// ---------------------------------------------------------------------------
// std::function managers (_M_manager) of locally stored lambdas.

#define GB179_MANAGER_COPY8(NAME, TI_EXPR)                              \
    std::uint64_t NAME(void** dst, void** src, std::int32_t op) {       \
        if (op == 0) {                                                  \
            *dst = (TI_EXPR);                                           \
        } else if (op == 1) {                                           \
            *dst = src;                                                 \
        } else if (op == 2) {                                           \
            *dst = *src;                                                \
        }                                                               \
        return 0;                                                       \
    }

#define GB179_MANAGER_COPY16(NAME, TI_EXPR)                             \
    std::uint64_t NAME(void** dst, void** src, std::int32_t op) {       \
        if (op == 0) {                                                  \
            *dst = (TI_EXPR);                                           \
        } else if (op == 1) {                                           \
            *dst = src;                                                 \
        } else if (op == 2) {                                           \
            std::memcpy(dst, src, 16);                                  \
        }                                                               \
        return 0;                                                       \
    }

#define GB179_MANAGER_EMPTY(NAME, TI_EXPR)                              \
    std::uint64_t NAME(void** dst, void* src, std::int32_t op) {        \
        if (op == 0) {                                                  \
            *dst = (TI_EXPR);                                           \
        } else if (op == 1) {                                           \
            *dst = src;                                                 \
        }                                                               \
        return 0;                                                       \
    }

GB179_MANAGER_EMPTY(Manager_4930, GB_GP(void, 0x140c0f708))
GB179_MANAGER_COPY16(Manager_49d0, GB_G(void*, 0x140d06e30))
GB179_MANAGER_COPY8(Manager_4a10, GB_G(void*, 0x140d06e10))
GB179_MANAGER_COPY16(Manager_4ab0, GB_GP(void, 0x140c0f6d8))
GB179_MANAGER_EMPTY(Manager_4af0, GB_GP(void, 0x140c0f6c8))
GB179_MANAGER_COPY16(Manager_4b90, GB_G(void*, 0x140d06e40))
GB179_MANAGER_EMPTY(Manager_4bd0, GB_GP(void, 0x140c0f6b8))
GB179_MANAGER_COPY8(Manager_4c00, GB_GP(void, 0x140c0f698))
GB179_MANAGER_EMPTY(Manager_4c40, GB_GP(void, 0x140c0f688))
GB179_MANAGER_COPY8(Manager_4c80, GB_GP(void, 0x140c0f678))
GB179_MANAGER_EMPTY(Manager_4cc0, GB_G(void*, 0x140d07100))
GB179_MANAGER_EMPTY(Manager_4d20, GB_G(void*, 0x140d070f0))
GB179_MANAGER_COPY8(Manager_4d90, GB_GP(void, 0x140c0f668))
GB179_MANAGER_COPY8(Manager_4dd0, GB_GP(void, 0x140c0f658))
GB179_MANAGER_EMPTY(Manager_4e50, GB_GP(void, 0x140c0f638))
GB179_MANAGER_EMPTY(Manager_4ea0, GB_G(void*, 0x140d07120))
GB179_MANAGER_COPY8(Manager_4ed0, GB_GP(void, 0x140c0f628))
GB179_MANAGER_COPY8(Manager_4f10, GB_G(void*, 0x140d07130))
GB179_MANAGER_EMPTY(Manager_4f50, GB_GP(void, 0x140c0f608))
GB179_MANAGER_COPY8(Manager_4f80, GB_G(void*, 0x140d07110))
GB179_MANAGER_COPY8(Manager_4fc0, GB_GP(void, 0x140c0f5f8))
GB179_MANAGER_COPY8(Manager_5000, GB_GP(void, 0x140c0f5e8))
GB179_MANAGER_COPY8(Manager_5040, GB_GP(void, 0x140c0f5d8))
GB179_MANAGER_COPY16(Manager_5080, GB_G(void*, 0x140d06d90))
GB179_MANAGER_COPY8(Manager_50c0, GB_G(void*, 0x140d06db0))
GB179_MANAGER_COPY8(Manager_5100, GB_G(void*, 0x140d06da0))
GB179_MANAGER_EMPTY(Manager_5140, GB_GP(void, 0x140c0f5b8))
GB179_MANAGER_COPY8(Manager_5170, GB_G(void*, 0x140d06dc0))
GB179_MANAGER_EMPTY(Manager_51b0, GB_GP(void, 0x140c0f4c0))
GB179_MANAGER_COPY16(Manager_51e0, GB_GP(void, 0x140c0f4b0))

}  // namespace gt::avatar

GB_HOOK(0x140274920, gt::avatar::Invoke_4920)
GB_HOOK(0x140274930, gt::avatar::Manager_4930)
GB_HOOK(0x140274960, gt::avatar::Invoke_4960)
GB_HOOK(0x1402749d0, gt::avatar::Manager_49d0)
GB_HOOK(0x140274a10, gt::avatar::Manager_4a10)
GB_HOOK(0x140274a50, gt::avatar::Invoke_4a50)
GB_HOOK(0x140274ab0, gt::avatar::Manager_4ab0)
GB_HOOK(0x140274af0, gt::avatar::Manager_4af0)
GB_HOOK(0x140274b20, gt::avatar::Invoke_4b20)
GB_HOOK(0x140274b90, gt::avatar::Manager_4b90)
GB_HOOK(0x140274bd0, gt::avatar::Manager_4bd0)
GB_HOOK(0x140274c00, gt::avatar::Manager_4c00)
GB_HOOK(0x140274c40, gt::avatar::Manager_4c40)
GB_HOOK(0x140274c70, gt::avatar::Invoke_4c70)
GB_HOOK(0x140274c80, gt::avatar::Manager_4c80)
GB_HOOK(0x140274cc0, gt::avatar::Manager_4cc0)
GB_HOOK(0x140274cf0, gt::avatar::Invoke_4cf0)
GB_HOOK(0x140274d20, gt::avatar::Manager_4d20)
GB_HOOK(0x140274d50, gt::avatar::Invoke_4d50)
GB_HOOK(0x140274d90, gt::avatar::Manager_4d90)
GB_HOOK(0x140274dd0, gt::avatar::Manager_4dd0)
GB_HOOK(0x140274e10, gt::avatar::Invoke_4e10)
GB_HOOK(0x140274e50, gt::avatar::Manager_4e50)
GB_HOOK(0x140274e80, gt::avatar::Invoke_4e80)
GB_HOOK(0x140274ea0, gt::avatar::Manager_4ea0)
GB_HOOK(0x140274ed0, gt::avatar::Manager_4ed0)
GB_HOOK(0x140274f10, gt::avatar::Manager_4f10)
GB_HOOK(0x140274f50, gt::avatar::Manager_4f50)
GB_HOOK(0x140274f80, gt::avatar::Manager_4f80)
GB_HOOK(0x140274fc0, gt::avatar::Manager_4fc0)
GB_HOOK(0x140275000, gt::avatar::Manager_5000)
GB_HOOK(0x140275040, gt::avatar::Manager_5040)
GB_HOOK(0x140275080, gt::avatar::Manager_5080)
GB_HOOK(0x1402750c0, gt::avatar::Manager_50c0)
GB_HOOK(0x140275100, gt::avatar::Manager_5100)
GB_HOOK(0x140275140, gt::avatar::Manager_5140)
GB_HOOK(0x140275170, gt::avatar::Manager_5170)
GB_HOOK(0x1402751b0, gt::avatar::Manager_51b0)
GB_HOOK(0x1402751e0, gt::avatar::Manager_51e0)
GB_HOOK(0x140275220, gt::avatar::Invoke_5220)
