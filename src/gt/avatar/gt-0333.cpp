// Batch gt-0333 (index 332): gt-app functions at 0x14051f130 .. 0x140527f40.
//
// Pre-conversion pass. Translated from rebuild-asm/text/chunks/14051f130.asm
// (asm_line 6369 .. 7078), out/cache/text.dis and the ida-full Hex-Rays output.
//
// Content: three accessors of the application singleton (*[0x140d04b70],
// 0x115f0 bytes, ctor sub_1400111d0, getter sub_140008d50) and the
// std::function _M_manager / _M_invoke bodies of lambdas from
//   NativeWorldView::VerifyLuaPlatformEffectsNative()               (typeinfo 0x140c78ee8..0x140c78f48, 0x140bdcb80)
//   gt::(anonymous)::DrawPortrait(NativeAvatarResources&, ...)      (typeinfo 0x140c78dc0..0x140c78e30)
//   gt::ClientLuaAvatarDrawScope::ClientLuaAvatarDrawScope(...)     (typeinfo 0x140c78db0)
//   gt::ClientLuaCostumeDrawNative::ClientLuaCostumeDrawNative(...) (typeinfo 0x140c78da0)
// Typeinfo names were read from the typeinfo objects (name pointer at +8).
//
// The two large functions 0x14051f130 (21909 B) and 0x1405246d0 (12103 B) are
// deferred (see manifest).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_332_types.hpp"

using gt::avatar::b332::AnyData;
using gt::avatar::b332::ForwardFunctor;
using gt::avatar::b332::StdFunction;
using gt::avatar::b332::TileInfo6;

extern "C" {
void* sub_140af2030(std::uint64_t size);          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void sub_1400111d0(void* app);                    // application ctor
std::uint8_t* sub_140008d50();                    // application singleton getter
}

namespace gt::avatar {

namespace {

struct AppDeleteGuard {
    void* p;
    ~AppDeleteGuard() {
        if (p != nullptr) sub_140af1ff0(p, 0x115f0);
    }
};

// Shared body of 0x140527620 / 0x1405276b0 / 0x140527740.
inline std::uint32_t AppSelectValue() {
    std::uint8_t* app = GB_G(std::uint8_t*, 0x140d04b70);
    if (app == nullptr) {
        app = static_cast<std::uint8_t*>(sub_140af2030(0x115f0));
        {
            AppDeleteGuard g{app};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        GB_G(std::uint8_t*, 0x140d04b70) = app;
    }
    if (app[0x1e4] != 0) {
        std::uint8_t* a = sub_140008d50();
        return *reinterpret_cast<std::uint32_t*>(a + 0x1cc);
    }
    std::uint8_t* a = sub_140008d50();
    return *reinterpret_cast<std::uint32_t*>(a + 0x1d4);
}

// _M_manager of an empty lambda stored locally: op 0 -> typeinfo,
// op 1 -> pointer to the source storage, other ops do nothing.
inline bool ManagerEmpty(AnyData* dest, const AnyData* src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        dest->w0 = tinfo;
        return false;
    }
    if (op == 1) dest->w0 = const_cast<AnyData*>(src);
    return false;
}

// _M_manager of an 8-byte locally stored lambda (op 2 copies one qword).
inline bool Manager8(AnyData* dest, const AnyData* src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        dest->w0 = tinfo;
        return false;
    }
    if (op == 1) {
        dest->w0 = const_cast<AnyData*>(src);
    } else if (op == 2) {
        dest->w0 = src->w0;
    }
    return false;
}

// _M_manager of a 16-byte locally stored lambda (op 2 copies both qwords).
inline bool Manager16(AnyData* dest, const AnyData* src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        dest->w0 = tinfo;
        return false;
    }
    if (op == 1) {
        dest->w0 = const_cast<AnyData*>(src);
    } else if (op == 2) {
        *dest = *src;
    }
    return false;
}

}  // namespace

std::uint32_t sub_140527620() { return AppSelectValue(); }
std::uint32_t sub_1405276b0() { return AppSelectValue(); }
std::uint32_t sub_140527740() { return AppSelectValue(); }

// NativeWorldView::VerifyLuaPlatformEffectsNative() lambdas
bool sub_140527800(AnyData* d, const AnyData* s, std::int32_t op) {
    return ManagerEmpty(d, s, op, GB_GP(void, 0x140c78f48));
}
bool sub_140527830(AnyData* d, const AnyData* s, std::int32_t op) {
    return Manager16(d, s, op, GB_GP(void, 0x140c78f38));
}
bool sub_140527870(AnyData* d, const AnyData* s, std::int32_t op) {
    return Manager8(d, s, op, GB_GP(void, 0x140c78f28));
}
bool sub_1405278b0(AnyData* d, const AnyData* s, std::int32_t op) {
    return ManagerEmpty(d, s, op, GB_GP(void, 0x140c78f18));
}

// Invoker: the captured object holds a std::map<int, ...> (header +0x148,
// root +0x150); returns whether the key is present (lower_bound + compare).
bool sub_1405278e0(const AnyData* fn, const std::int32_t* key_p) {
    std::uint8_t* obj = static_cast<std::uint8_t*>(fn->w0);
    std::uint8_t* node = *reinterpret_cast<std::uint8_t**>(obj + 0x150);
    if (node == nullptr) return false;
    std::uint8_t* header = obj + 0x148;
    std::int32_t key = *key_p;
    std::uint8_t* best = header;
    while (node != nullptr) {
        std::uint8_t* left = *reinterpret_cast<std::uint8_t**>(node + 0x10);
        std::uint8_t* right = *reinterpret_cast<std::uint8_t**>(node + 0x18);
        if (key > *reinterpret_cast<std::int32_t*>(node + 0x20)) {
            node = right;
        } else {
            best = node;
            node = left;
        }
    }
    if (header == best) return false;
    return key >= *reinterpret_cast<std::int32_t*>(best + 0x20);
}

bool sub_140527960(AnyData* d, const AnyData* s, std::int32_t op) {
    return Manager8(d, s, op, GB_GP(void, 0x140c78f08));
}

// Invoker: *(int*)cap0 == *(int*)(cap1 + 0x188).
bool sub_1405279a0(const AnyData* fn) {
    return *static_cast<const std::int32_t*>(fn->w0) ==
           *reinterpret_cast<const std::int32_t*>(static_cast<const std::uint8_t*>(fn->w1) + 0x188);
}

bool sub_1405279c0(AnyData* d, const AnyData* s, std::int32_t op) {
    return Manager16(d, s, op, GB_GP(void, 0x140c78ef8));
}
bool sub_140527a00(AnyData* d, const AnyData* s, std::int32_t op) {
    return ManagerEmpty(d, s, op, GB_GP(void, 0x140c78ee8));
}

// Invoker returning a 6-byte record through the hidden result pointer
// (entry index cap1 + 0x100, stride 0xf8, array at *(cap0 + 0x68)).
TileInfo6* sub_140527a30(TileInfo6* result, const AnyData* fn) {
    std::uint8_t* base = static_cast<std::uint8_t*>(fn->w0);
    std::uint32_t idx = *static_cast<const std::uint32_t*>(fn->w1) + 0x100u;
    std::uint8_t* e = *reinterpret_cast<std::uint8_t**>(base + 0x68) +
                      static_cast<std::uint64_t>(idx) * 0xf8u;
    result->value_0 = *reinterpret_cast<std::uint32_t*>(e + 0x14);
    std::uint16_t w = *reinterpret_cast<std::uint16_t*>(e + 0x1a);
    std::uint8_t b = e[0xc0];
    result->byte_4 = static_cast<std::uint8_t>(w);
    result->byte_5 = b;
    return result;
}

bool sub_140527a70(AnyData* d, const AnyData* s, std::int32_t op) {
    // typeinfo pointer loaded from the data slot 0x140d07d50 (-> typeinfo 0x140bdcb80)
    return Manager16(d, s, op, GB_G(void*, 0x140d07d50));
}
bool sub_140527ab0(AnyData* d, const AnyData* s, std::int32_t op) {
    return Manager16(d, s, op, GB_GP(void, 0x140c78ea8));
}
bool sub_140527af0(AnyData* d, const AnyData* s, std::int32_t op) {
    return Manager8(d, s, op, GB_GP(void, 0x140c78e98));
}
bool sub_140527b30(AnyData* d, const AnyData* s, std::int32_t op) {
    return Manager8(d, s, op, GB_GP(void, 0x140c78e88));
}

// Invoker returning the first captured qword.
void* sub_140527b70(const AnyData* fn) { return fn->w0; }

// DrawPortrait lambdas
bool sub_140527b80(AnyData* d, const AnyData* s, std::int32_t op) {
    return ManagerEmpty(d, s, op, GB_GP(void, 0x140c78e00));
}
std::uint32_t sub_140527bb0(const AnyData* /*fn*/, const std::uint16_t* const* arg) {
    return **arg;
}
void* sub_140527bc0(const AnyData* fn) { return fn->w0; }
bool sub_140527bd0(AnyData* d, const AnyData* s, std::int32_t op) {
    return ManagerEmpty(d, s, op, GB_GP(void, 0x140c78e20));
}
// pxor xmm0,xmm0; ret
float sub_140527c00() { return 0.0f; }
void* sub_140527c10(const AnyData* fn) { return fn->w0; }
bool sub_140527c20(AnyData* d, const AnyData* s, std::int32_t op) {
    return Manager8(d, s, op, GB_GP(void, 0x140c78e30));
}
bool sub_140527c60(AnyData* d, const AnyData* s, std::int32_t op) {
    return Manager8(d, s, op, GB_GP(void, 0x140c78e10));
}
bool sub_140527ca0(AnyData* d, const AnyData* s, std::int32_t op) {
    return Manager8(d, s, op, GB_GP(void, 0x140c78df0));
}
bool sub_140527ce0(AnyData* d, const AnyData* s, std::int32_t op) {
    return Manager8(d, s, op, GB_GP(void, 0x140c78de0));
}
bool sub_140527d20(AnyData* d, const AnyData* s, std::int32_t op) {
    return Manager8(d, s, op, GB_GP(void, 0x140c78dd0));
}
bool sub_140527d60(AnyData* d, const AnyData* s, std::int32_t op) {
    return Manager8(d, s, op, GB_GP(void, 0x140c78dc0));
}
// ClientLuaAvatarDrawScope ctor lambda
bool sub_140527da0(AnyData* d, const AnyData* s, std::int32_t op) {
    return Manager8(d, s, op, GB_GP(void, 0x140c78db0));
}
// Invoker: movzx byte [cap0]; xor 1.
std::uint32_t sub_140527de0(const AnyData* fn) {
    return static_cast<std::uint32_t>(*static_cast<const std::uint8_t*>(fn->w0)) ^ 1u;
}
// ClientLuaCostumeDrawNative ctor lambda
bool sub_140527df0(AnyData* d, const AnyData* s, std::int32_t op) {
    return Manager8(d, s, op, GB_GP(void, 0x140c78da0));
}

// Invoker of a heap-stored forwarding lambda: calls the wrapped
// std::function (7 args: int, 5 floats, int) only if it is non-empty (no
// bad_function_call path), then bumps a counter for ids 0x22 / 0x23.
void sub_140527e30(const AnyData* fn, const std::int32_t* id_p, const float* a, const float* b,
                   const float* c, const float* d, const float* e, const std::int32_t* f) {
    ForwardFunctor* self = static_cast<ForwardFunctor*>(fn->w0);
    std::int32_t id = *id_p;
    StdFunction* target = self->target;
    if (target->manager != nullptr) {
        float vb = *b;
        float va = *a;
        std::int32_t vid = id;
        float ve = *e;
        std::int32_t vf = *f;
        float vd = *d;
        float vc = *c;
        using Inv = void (*)(StdFunction*, std::int32_t*, float*, float*, float*, float*, float*,
                             std::int32_t*);
        reinterpret_cast<Inv>(target->invoker)(target, &vid, &va, &vb, &vc, &vd, &ve, &vf);
    }
    if (id == 0x22) {
        ++*self->counter_22;
    } else if (id == 0x23) {
        ++*self->counter_23;
    }
}

// Empty invokers (single ret). Not hooked: --check cannot patch a 1-byte entry
// with only 2 bytes before the next function.
void sub_140527f10() {}
void sub_140527f20() {}

// Deleters: operator delete(p, 0x18) (tail jump).
void sub_140527f30(void* p) { sub_140af1ff0(p, 0x18); }
void sub_140527f40(void* p) { sub_140af1ff0(p, 0x18); }

}  // namespace gt::avatar

GB_HOOK(0x140527620, gt::avatar::sub_140527620)
GB_HOOK(0x1405276b0, gt::avatar::sub_1405276b0)
GB_HOOK(0x140527740, gt::avatar::sub_140527740)
GB_HOOK(0x140527800, gt::avatar::sub_140527800)
GB_HOOK(0x140527830, gt::avatar::sub_140527830)
GB_HOOK(0x140527870, gt::avatar::sub_140527870)
GB_HOOK(0x1405278b0, gt::avatar::sub_1405278b0)
GB_HOOK(0x1405278e0, gt::avatar::sub_1405278e0)
GB_HOOK(0x140527960, gt::avatar::sub_140527960)
GB_HOOK(0x1405279a0, gt::avatar::sub_1405279a0)
GB_HOOK(0x1405279c0, gt::avatar::sub_1405279c0)
GB_HOOK(0x140527a00, gt::avatar::sub_140527a00)
GB_HOOK(0x140527a30, gt::avatar::sub_140527a30)
GB_HOOK(0x140527a70, gt::avatar::sub_140527a70)
GB_HOOK(0x140527ab0, gt::avatar::sub_140527ab0)
GB_HOOK(0x140527af0, gt::avatar::sub_140527af0)
GB_HOOK(0x140527b30, gt::avatar::sub_140527b30)
GB_HOOK(0x140527b70, gt::avatar::sub_140527b70)
GB_HOOK(0x140527b80, gt::avatar::sub_140527b80)
GB_HOOK(0x140527bb0, gt::avatar::sub_140527bb0)
GB_HOOK(0x140527bc0, gt::avatar::sub_140527bc0)
GB_HOOK(0x140527bd0, gt::avatar::sub_140527bd0)
GB_HOOK(0x140527c00, gt::avatar::sub_140527c00)
GB_HOOK(0x140527c10, gt::avatar::sub_140527c10)
GB_HOOK(0x140527c20, gt::avatar::sub_140527c20)
GB_HOOK(0x140527c60, gt::avatar::sub_140527c60)
GB_HOOK(0x140527ca0, gt::avatar::sub_140527ca0)
GB_HOOK(0x140527ce0, gt::avatar::sub_140527ce0)
GB_HOOK(0x140527d20, gt::avatar::sub_140527d20)
GB_HOOK(0x140527d60, gt::avatar::sub_140527d60)
GB_HOOK(0x140527da0, gt::avatar::sub_140527da0)
GB_HOOK(0x140527de0, gt::avatar::sub_140527de0)
GB_HOOK(0x140527df0, gt::avatar::sub_140527df0)
GB_HOOK(0x140527e30, gt::avatar::sub_140527e30)
GB_HOOK(0x140527f30, gt::avatar::sub_140527f30)
GB_HOOK(0x140527f40, gt::avatar::sub_140527f40)
