// Batch gt-0178 (index 177): gt-app functions at 0x140274140..0x14027491d.
//
// Translated from text/chunks/1402719f0.asm (lines 2436..3025) and the
// ida-full Hex-Rays output.  The range is a run of std::function _M_manager /
// _M_invoke instantiations of small lambdas (first one: typeinfo for
// NativeWorldView::ItemEffect(...)::{lambda(int)#1}):
//   * managers: op 0 __get_type_info, 1 __get_functor_ptr, 2 __clone_functor
//     (8- or 16-byte local functor, or nothing for empty functors); all
//     return 0.  The type_info is a local typeinfo object (lea) or loaded
//     through a .refptr slot (mov).
//   * invokers: captured-pointer getters (optionally + 0x1960 / + 0x1e38),
//     screen-size getters (*[0x140d099a0] / *[0x140d099b0]), two
//     scale/quantize float helpers, a zoom-limit helper using the
//     sub_140008d50() singleton (+0x2c0 table of 0x1a8-byte entries) and
//     constant `1` returns.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140008d50();                // application singleton getter
}

namespace gt::avatar {
namespace {

inline std::uint64_t Manager8(void** d, void** s, int op, void* ti) {
    if (op == 0) {
        *d = ti;
        return 0;
    }
    if (op == 1) {
        *d = s;
    } else if (op == 2) {
        *d = *s;
    }
    return 0;
}

inline std::uint64_t Manager16(void** d, void** s, int op, void* ti) {
    if (op == 0) {
        *d = ti;
        return 0;
    }
    if (op == 1) {
        *d = s;
    } else if (op == 2) {
        std::memcpy(d, s, 16);   // movdqu / movups
    }
    return 0;
}

inline std::uint64_t ManagerEmpty(void** d, void* s, int op, void* ti) {
    if (op == 0) {
        *d = ti;
        return 0;
    }
    if (op == 1) *d = s;
    return 0;
}

}  // namespace

// ---------------------------------------------------------------------------
// Managers

// 0x140274140: 8-byte local functor, typeinfo 0x140c0f878
std::uint64_t Manager_140274140(void** d, void** s, int op) { return Manager8(d, s, op, GB_GP(char, 0x140c0f878)); }

// 0x140274180: empty functor, typeinfo 0x140c0f868
std::uint64_t Manager_140274180(void** d, void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(char, 0x140c0f868)); }

// 0x1402741b0: empty functor, typeinfo 0x140c0f858
std::uint64_t Manager_1402741b0(void** d, void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(char, 0x140c0f858)); }

// 0x1402741f0: 8-byte local functor, typeinfo 0x140c0f848
std::uint64_t Manager_1402741f0(void** d, void** s, int op) { return Manager8(d, s, op, GB_GP(char, 0x140c0f848)); }

// 0x140274230: 8-byte local functor, typeinfo 0x140c0f838
std::uint64_t Manager_140274230(void** d, void** s, int op) { return Manager8(d, s, op, GB_GP(char, 0x140c0f838)); }

// 0x140274270: empty functor, typeinfo 0x140c0f828
std::uint64_t Manager_140274270(void** d, void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(char, 0x140c0f828)); }

// 0x1402742b0: 8-byte local functor, typeinfo 0x140c0f818
std::uint64_t Manager_1402742b0(void** d, void** s, int op) { return Manager8(d, s, op, GB_GP(char, 0x140c0f818)); }

// 0x1402742f0: 8-byte local functor, typeinfo 0x140c0f808
std::uint64_t Manager_1402742f0(void** d, void** s, int op) { return Manager8(d, s, op, GB_GP(char, 0x140c0f808)); }

// 0x140274340: 8-byte local functor, typeinfo 0x140c0f7f8
std::uint64_t Manager_140274340(void** d, void** s, int op) { return Manager8(d, s, op, GB_GP(char, 0x140c0f7f8)); }

// 0x140274390: 8-byte local functor, typeinfo 0x140c0f7e8
std::uint64_t Manager_140274390(void** d, void** s, int op) { return Manager8(d, s, op, GB_GP(char, 0x140c0f7e8)); }

// 0x1402743d0: 8-byte local functor, typeinfo 0x140c0f7d8
std::uint64_t Manager_1402743d0(void** d, void** s, int op) { return Manager8(d, s, op, GB_GP(char, 0x140c0f7d8)); }

// 0x140274410: 16-byte local functor, typeinfo 0x140c0f7c8
std::uint64_t Manager_140274410(void** d, void** s, int op) { return Manager16(d, s, op, GB_GP(char, 0x140c0f7c8)); }

// 0x140274450: 8-byte local functor, typeinfo via .refptr 0x140d06c10
std::uint64_t Manager_140274450(void** d, void** s, int op) { return Manager8(d, s, op, GB_G(void*, 0x140d06c10)); }

// 0x140274490: 8-byte local functor, typeinfo via .refptr 0x140d06c00
std::uint64_t Manager_140274490(void** d, void** s, int op) { return Manager8(d, s, op, GB_G(void*, 0x140d06c00)); }

// 0x1402744e0: 8-byte local functor, typeinfo 0x140c0f7b8
std::uint64_t Manager_1402744e0(void** d, void** s, int op) { return Manager8(d, s, op, GB_GP(char, 0x140c0f7b8)); }

// 0x140274530: 8-byte local functor, typeinfo 0x140c0f7a8
std::uint64_t Manager_140274530(void** d, void** s, int op) { return Manager8(d, s, op, GB_GP(char, 0x140c0f7a8)); }

// 0x140274570: 8-byte local functor, typeinfo 0x140c0f798
std::uint64_t Manager_140274570(void** d, void** s, int op) { return Manager8(d, s, op, GB_GP(char, 0x140c0f798)); }

// 0x1402745b0: 8-byte local functor, typeinfo 0x140c0f788
std::uint64_t Manager_1402745b0(void** d, void** s, int op) { return Manager8(d, s, op, GB_GP(char, 0x140c0f788)); }

// 0x140274620: empty functor, typeinfo 0x140c0f778
std::uint64_t Manager_140274620(void** d, void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(char, 0x140c0f778)); }

// 0x140274680: empty functor, typeinfo 0x140c0f768
std::uint64_t Manager_140274680(void** d, void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(char, 0x140c0f768)); }

// 0x140274790: empty functor, typeinfo via .refptr 0x140d06e20
std::uint64_t Manager_140274790(void** d, void* s, int op) { return ManagerEmpty(d, s, op, GB_G(void*, 0x140d06e20)); }

// 0x1402747d0: empty functor, typeinfo 0x140c0f758
std::uint64_t Manager_1402747d0(void** d, void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(char, 0x140c0f758)); }

// 0x140274810: empty functor, typeinfo 0x140c0f748
std::uint64_t Manager_140274810(void** d, void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(char, 0x140c0f748)); }

// 0x140274850: empty functor, typeinfo 0x140c0f738
std::uint64_t Manager_140274850(void** d, void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(char, 0x140c0f738)); }

// 0x140274880: empty functor, typeinfo 0x140c0f728
std::uint64_t Manager_140274880(void** d, void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(char, 0x140c0f728)); }

// 0x1402748b0: empty functor, typeinfo 0x140c0f718
std::uint64_t Manager_1402748b0(void** d, void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(char, 0x140c0f718)); }

// 0x1402748f0: empty functor, typeinfo 0x140c0f708
std::uint64_t Manager_1402748f0(void** d, void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(char, 0x140c0f708)); }

// ---------------------------------------------------------------------------
// Invokers

// 0x1402741e0 / 0x140274330 / 0x1402744d0: return the captured pointer.
void* Invoke_41e0(void** self) { return *self; }
void* Invoke_4330(void** self) { return *self; }
void* Invoke_44d0(void** self) { return *self; }

// 0x1402742a0: captured pointer + 0x1960.
void* Invoke_42a0(char** self) { return *self + 0x1960; }

// 0x140274380 / 0x140274520: captured pointer + 0x1e38.
void* Invoke_4380(char** self) { return *self + 0x1e38; }
void* Invoke_4520(char** self) { return *self + 0x1e38; }

// 0x1402745f0: (float)(int)((float)**[0x140d099a0] * *v) * [0x140c0f948]
float Invoke_45f0(void* /*self*/, const float* v) {
    float x = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
    x = x * *v;
    std::int32_t i = static_cast<std::int32_t>(x);   // cvttss2si
    return static_cast<float>(i) * GB_G(float, 0x140c0f948);
}

// 0x140274650: (float)(int)((float)**[0x140d099b0] * *v) / [0x140c0f94c]
float Invoke_4650(void* /*self*/, const float* v) {
    float x = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    x = x * *v;
    std::int32_t i = static_cast<std::int32_t>(x);   // cvttss2si
    return static_cast<float>(i) / GB_G(float, 0x140c0f94c);
}

// 0x1402746b0: limit = (float)**[0x140d099b0] /
//   ((float)entry->int16 +0x12 * *b), entry = 0x1a8-byte record `*idx` of the
// table at singleton+0x2c0 (or the optional resolver callback *[0x140d04f50]).
// Returns limit / *c when *c > limit, else *b.
using Resolver = void* (*)(std::uint32_t, void*, std::int32_t, void*);
float Invoke_46b0(void* /*self*/, const std::uint32_t* idx, const float* b, const float* c) {
    float h = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    float cv = *c;
    float bv = *b;
    std::uint32_t n = *idx;
    char* app = static_cast<char*>(sub_140008d50());
    char* base = app + 0x2c0;
    *GB_G(void**, 0x140d04f40) = base;
    *GB_G(std::int32_t*, 0x140d04df0) = 3;
    Resolver cb = *GB_G(Resolver*, 0x140d04f50);
    char* e = nullptr;
    if (cb != nullptr) e = static_cast<char*>(cb(n, base, 3, *GB_G(void**, 0x140d04ea0)));
    if (e == nullptr) {
        e = base + static_cast<std::uint64_t>(n) * 0x1a8;
        if (n >= 3) e = base;
    }
    float d = static_cast<float>(static_cast<std::int32_t>(GB_FIELD(std::int16_t, e, 0x12))) * bv;
    h = h / d;
    if (cv > h) bv = h / cv;
    return bv;
}

// 0x1402747c0 / 0x140274800: screen-size globals.
std::int32_t Invoke_47c0() { return *GB_G(std::int32_t*, 0x140d099a0); }
std::int32_t Invoke_4800() { return *GB_G(std::int32_t*, 0x140d099b0); }

// 0x140274840 / 0x1402748e0: constant true.
std::int32_t Invoke_4840() { return 1; }
std::int32_t Invoke_48e0() { return 1; }

}  // namespace gt::avatar


GB_HOOK(0x140274140, gt::avatar::Manager_140274140)
GB_HOOK(0x140274180, gt::avatar::Manager_140274180)
GB_HOOK(0x1402741b0, gt::avatar::Manager_1402741b0)
GB_HOOK(0x1402741f0, gt::avatar::Manager_1402741f0)
GB_HOOK(0x140274230, gt::avatar::Manager_140274230)
GB_HOOK(0x140274270, gt::avatar::Manager_140274270)
GB_HOOK(0x1402742b0, gt::avatar::Manager_1402742b0)
GB_HOOK(0x1402742f0, gt::avatar::Manager_1402742f0)
GB_HOOK(0x140274340, gt::avatar::Manager_140274340)
GB_HOOK(0x140274390, gt::avatar::Manager_140274390)
GB_HOOK(0x1402743d0, gt::avatar::Manager_1402743d0)
GB_HOOK(0x140274410, gt::avatar::Manager_140274410)
GB_HOOK(0x140274450, gt::avatar::Manager_140274450)
GB_HOOK(0x140274490, gt::avatar::Manager_140274490)
GB_HOOK(0x1402744e0, gt::avatar::Manager_1402744e0)
GB_HOOK(0x140274530, gt::avatar::Manager_140274530)
GB_HOOK(0x140274570, gt::avatar::Manager_140274570)
GB_HOOK(0x1402745b0, gt::avatar::Manager_1402745b0)
GB_HOOK(0x140274620, gt::avatar::Manager_140274620)
GB_HOOK(0x140274680, gt::avatar::Manager_140274680)
GB_HOOK(0x140274790, gt::avatar::Manager_140274790)
GB_HOOK(0x1402747d0, gt::avatar::Manager_1402747d0)
GB_HOOK(0x140274810, gt::avatar::Manager_140274810)
GB_HOOK(0x140274850, gt::avatar::Manager_140274850)
GB_HOOK(0x140274880, gt::avatar::Manager_140274880)
GB_HOOK(0x1402748b0, gt::avatar::Manager_1402748b0)
GB_HOOK(0x1402748f0, gt::avatar::Manager_1402748f0)
GB_HOOK(0x1402741e0, gt::avatar::Invoke_41e0)
GB_HOOK(0x140274330, gt::avatar::Invoke_4330)
GB_HOOK(0x1402744d0, gt::avatar::Invoke_44d0)
GB_HOOK(0x1402742a0, gt::avatar::Invoke_42a0)
GB_HOOK(0x140274380, gt::avatar::Invoke_4380)
GB_HOOK(0x140274520, gt::avatar::Invoke_4520)
GB_HOOK(0x1402745f0, gt::avatar::Invoke_45f0)
GB_HOOK(0x140274650, gt::avatar::Invoke_4650)
GB_HOOK(0x1402746b0, gt::avatar::Invoke_46b0)
GB_HOOK(0x1402747c0, gt::avatar::Invoke_47c0)
GB_HOOK(0x140274800, gt::avatar::Invoke_4800)
GB_HOOK(0x140274840, gt::avatar::Invoke_4840)
GB_HOOK(0x1402748e0, gt::avatar::Invoke_48e0)
