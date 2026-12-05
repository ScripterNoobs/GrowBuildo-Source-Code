// Batch gt-0467 (index 466): 0x1407b56e0 .. 0x1407bd060.
//
// gt::particle_extra helpers (names from the typeinfo strings returned by the
// std::function managers of this range): the particle "Add composite" kinds
// (27, 37/41, 42/45, 50, 69, 72, 73), the particle-kind to draw-descriptor
// translation, the static ParticleOwnerBinding / AddComposite* lambda
// managers, the static std::function destructors and small helpers.
// Pre-conversion pass: translated from the assembly (out/cache/text.dis),
// cross-checked with Hex-Rays.  Functions not converted are listed in
// work/manifest/batch_466.json with the reason.
//
// Composite owner object (`owner`, passed in rdx/rcx by the callers):
//   +0x00  void*          draw target passed to 0x1407b2ab0
//   +0x08  int32_t*       state word (1 = composing, 2 = done)
//   +0x10  std::function<void()>  "positioned audio/camera owner" hook
//          (manager +0x20, invoker +0x28)
// Particle record (`p`): +0x00 kind, +0x04/+0x08 position, +0x14 f14,
// +0x18 f18, +0x1c f1c (alpha), +0x20 f20, +0x2c i2c.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_466_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* e);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);       // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                    // std::__throw_bad_function_call
void sub_140ac6080(void* e, const char* what);                        // std::runtime_error(const char*)
void sub_140ac61e0(void* e);                                          // ~runtime_error()
void sub_140075c40(void* str, const char* s, void* alloc);            // std::string(const char*, alloc)
void sub_140acf650(void* str);                                        // std::string::_M_dispose
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // std::string::_M_create
void* sub_140aec1b0(void* node);                                      // std::_Rb_tree_decrement
std::uint64_t strlen(const char* s);                                  // import thunk 0x1409e1260
void* memcpy(void* d, const void* s, std::uint64_t n);                // import thunk 0x1409e1470

// game code
float sub_1407b2ec0(std::int32_t range, const char* tag);             // random float for a tag
void sub_1407b3df0(void* owner, const char* tag);                     // throws "<tag> camera owner unavailable"
char* sub_1407b3c90();                                                // static resource-owner services
std::uint64_t sub_1407b2ab0(void* owner, void* target, std::uint32_t a3, std::uint32_t a4, float f5,
                            float f6, float f7, float f8, std::int32_t i9, float f10, std::int32_t i11);
char* sub_1407b3150(const char* tag);                                 // particle detail settings (int at +0)
void sub_1407b3330(void* audio, const char* tag, float x, float y, const char* wav);
float sub_14075f560(void* rng, float lo, float hi);                   // random float in [lo, hi)
float sub_14075f480(std::uint64_t from, std::uint64_t to);            // angle between packed points
void sub_140762e10(void* p, std::uint32_t kind, float a3, float a4, float a5, float a6, float a7,
                   std::int32_t a8, std::uint64_t s0, std::uint64_t s1, std::uint64_t s2,
                   std::uint64_t s3, std::uint64_t s4, std::uint64_t s5, std::uint64_t s6,
                   std::uint64_t s7);                                 // services passed field by field (isra)
float CallCosf(float) __asm__("cosf");                                // import thunk 0x1409e14f0 (asm label: keeps GCC from fusing into sincosf)
float CallSinf(float) __asm__("sinf");                                // import thunk 0x1409e1570
std::int32_t sub_14075f4c0(void* rng, std::int32_t lo, std::int32_t hi);  // random int in [lo, hi)
std::uint32_t sub_1407b24f0(float a, float b);                        // packed three-way float compare
void sub_140aa5ba0(void* e, const char* what);                        // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                          // ~logic_error()
// rcx is not read by 0x1407a6670 (scratch buffer in the caller's frame).
void sub_1407a6670(void* unused, void* target, std::uint32_t type, std::uint32_t mode, std::uint64_t pos,
                   std::uint64_t size, std::int32_t one, std::int32_t color, float rot, std::uint64_t zero,
                   std::uint32_t zero2, std::uint32_t flag, void* hook);
std::uint64_t sub_1407a6de0(void* target, std::uint32_t a2, std::uint32_t a3, std::uint64_t p4,
                            std::uint64_t p5, std::int32_t a6, float a7, std::uint64_t a8,
                            std::int32_t a9, std::int32_t a10, void* a11);
std::uint64_t sub_14077bdc0(void* self, std::uint32_t id, float a3, float a4, float a5, float a6,
                            float a7, std::int32_t a8, void* a9, void* a10, void* a11);
}

namespace gt::world {

using b466::Cvtt;
using b466::SatInt;
using b466::SatMinus256;
using b466::SatMinus256NoUpper;

namespace {

using Manager = void* (*)(void* dst, void* src, int op);
using VoidFn = void (*)(void*);

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// std::string (GCC __cxx11) as laid out in the original's frames.
struct LocalString {
    char* ptr;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};

// Landing pad of a local std::string: _M_dispose on unwind.
struct StringGuard {
    LocalString* s;
    ~StringGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140ac6080(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// Inlined std::function<void()>::operator() on the object at `fn`.
inline void CallVoidFunction(char* fn) {
    if (GB_FIELD(void*, fn, 0x10) == nullptr) sub_140b99cb0();
    GB_FIELD(VoidFn, fn, 0x18)(fn);
}

// owner->hook() (std::function at owner+0x10).
inline void CallOwnerHook(char* owner) { CallVoidFunction(owner + 0x10); }

inline std::uint64_t Draw(char* owner, void* target, std::uint32_t a3, std::uint32_t a4, char* p,
                          float f7, float f8, std::int32_t i9, float f10, std::int32_t i11) {
    return sub_1407b2ab0(owner, target, a3, a4, GB_FIELD(float, p, 0x4), GB_FIELD(float, p, 0x8), f7,
                         f8, i9, f10, i11);
}

}  // namespace

// 0x1407b56e0: adds the composite particle of kind *p through `owner`.
// Returns whether the kind is handled by this composite table.
std::uint8_t AddCompositeKind_7b56e0(char* p, char* owner) {
    const std::uint32_t kind = GB_FIELD(std::uint32_t, p, 0x0);
    switch (kind) {
    case 0x1b: {
        const char* tag = GB_GP(const char, 0x140cb1264);  // "27"
        float r = sub_1407b2ec0(300, tag);
        sub_1407b3df0(owner, tag);
        CallOwnerHook(owner);
        float v = (r + GB_FIELD(float, p, 0x18)) + 1.0f;
        if (v > 2.0f) v = v - 1.0f;
        v = v * 0.5f;
        float f1c = GB_FIELD(float, p, 0x1c);
        Draw(owner, GB_FIELD(void*, owner, 0x0), 2, 2, p, v * f1c, f1c, -1, GB_FIELD(float, p, 0x14), 1);
        return 1;
    }
    case 0x25:
    case 0x29: {
        sub_1407b3df0(owner, GB_GP(const char, 0x140cb1267));  // "37/41"
        *GB_FIELD(std::int32_t*, owner, 0x8) = 1;
        CallOwnerHook(owner);
        std::int32_t a = SatMinus256(255.0f * GB_FIELD(float, p, 0x1c));
        float f18 = GB_FIELD(float, p, 0x18);
        Draw(owner, GB_FIELD(void*, owner, 0x0),
             static_cast<std::uint32_t>(GB_FIELD(std::int32_t, p, 0x2c) + 8), 2, p, f18, f18, a,
             GB_FIELD(float, p, 0x14), 0);
        *GB_FIELD(std::int32_t*, owner, 0x8) = 2;
        return 1;
    }
    case 0x2a:
    case 0x2d: {
        sub_1407b3df0(owner, GB_GP(const char, 0x140cb126d));  // "42/45"
        CallOwnerHook(owner);
        std::int32_t a = SatMinus256(255.0f * GB_FIELD(float, p, 0x1c));
        float f18 = GB_FIELD(float, p, 0x18);
        std::uint32_t mode = (GB_FIELD(std::int32_t, p, 0x0) != 0x2a ? 1u : 0u) * 2 + 12;
        Draw(owner, GB_FIELD(void*, owner, 0x0), mode, 2, p, f18, f18, a, GB_FIELD(float, p, 0x14), 0);
        return 1;
    }
    case 0x32: {
        const char* tag = GB_GP(const char, 0x140cb0efe);  // "50"
        sub_1407b3df0(owner, tag);
        if (GB_FIELD(float, p, 0x18) >= 1.0f) {
            float r1 = sub_1407b2ec0(600, tag);
            float r2 = sub_1407b2ec0(600, tag);
            CallOwnerHook(owner);
            float f10 = sub_1407b2ec0(1000, tag) * 6.0f;
            float c = GB_FIELD(float, p, 0x20);
            c = c < 1.0f ? c : 1.0f;  // minss
            float v = 255.0f * c;
            std::int32_t a = (-2147483648.0f >= v) ? static_cast<std::int32_t>(0x80000000u) : Cvtt(v);
            a = static_cast<std::int32_t>(static_cast<std::uint32_t>(a) - 0x100u);
            float f8 = 1.0f - r2 * 0.07f;
            float f7 = r1 * 0.07f + 1.0f;
            Draw(owner, GB_FIELD(void*, owner, 0x0), 2, 3, p, f7, f8, a, f10, 0);
            return 1;
        }
        CallOwnerHook(owner);
        float f10 = sub_1407b2ec0(1000, tag) * 6.0f;
        float f20 = GB_FIELD(float, p, 0x20);
        float f18 = GB_FIELD(float, p, 0x18);
        std::int32_t a;
        if (1.0f > f20)
            a = SatMinus256NoUpper(f20 * 255.0f);
        else
            a = SatMinus256(255.0f * f18);
        Draw(owner, GB_FIELD(void*, owner, 0x0), 2, 3, p, f18, f18, a, f10, 0);
        return 1;
    }
    case 0x45: {
        char* s = sub_1407b3c90();
        if (GB_FIELD(void*, s, 0x50) == nullptr || GB_FIELD(void*, s, 0x70) == nullptr ||
            GB_FIELD(void*, s, 0x90) == nullptr || GB_FIELD(void*, s, 0xb0) == nullptr ||
            GB_FIELD(void*, s, 0xd0) == nullptr || GB_FIELD(void*, s, 0xf0) == nullptr ||
            GB_FIELD(void*, s, 0x110) == nullptr)
            ThrowRuntimeError(GB_GP(const char, 0x140cb1278));  // "Particle69 resource owners unavailable"
        sub_1407b3df0(owner, GB_GP(const char, 0x140cb1273));  // "69"
        CallVoidFunction(s + 0x40);
        CallVoidFunction(s + 0x60);
        LocalString path;
        char alloc;
        sub_140075c40(&path, GB_GP(const char, 0x140cb12a0), &alloc);  // "interface/flags/game_icons.rttex"
        StringGuard path_guard{&path};
        if (GB_FIELD(void*, s, 0x90) == nullptr) sub_140b99cb0();
        LocalString resolved;
        using StrFn = void* (*)(LocalString* ret, void* functor, LocalString* arg);
        GB_FIELD(StrFn, s, 0x98)(&resolved, s + 0x80, &path);
        StringGuard resolved_guard{&resolved};
        if (GB_FIELD(void*, s, 0xb0) == nullptr) sub_140b99cb0();
        using LoadFn = std::uint64_t (*)(void* functor, LocalString* name);
        std::uint64_t handle = GB_FIELD(LoadFn, s, 0xb8)(s + 0xa0, &resolved);
        std::uint64_t handle_arg = handle;
        std::uint8_t flag = 0;
        if (GB_FIELD(void*, s, 0xd0) == nullptr) sub_140b99cb0();
        using MarkFn = void (*)(void* functor, std::uint64_t* h, std::uint8_t* flag);
        GB_FIELD(MarkFn, s, 0xd8)(s + 0xc0, &handle_arg, &flag);
        if (handle == 0) {
            const char* msg = GB_GP(const char, 0x140cb12c1);  // "Error loading team icons"
            if (GB_FIELD(void*, s, 0x110) == nullptr) sub_140b99cb0();
            using LogFn = void (*)(void* functor, const char** msg);
            GB_FIELD(LogFn, s, 0x118)(s + 0x100, &msg);
        } else {
            std::uint64_t h = handle;
            float f20 = GB_FIELD(float, p, 0x20);
            std::int32_t w = 16;
            std::int32_t hgt = 16;
            if (GB_FIELD(void*, s, 0xf0) == nullptr) sub_140b99cb0();
            using GridFn = void (*)(void* functor, std::uint64_t* h, std::int32_t* w, std::int32_t* hh);
            GB_FIELD(GridFn, s, 0xf8)(s + 0xe0, &h, &w, &hgt);
            float x = f20 + f20;
            CallOwnerHook(owner);
            std::int32_t a = -1;
            if (!(x > 1.0f)) a = SatMinus256NoUpper(x * 255.0f);
            float f1c = GB_FIELD(float, p, 0x1c);
            std::int32_t frame = SatInt(GB_FIELD(float, p, 0x18));
            sub_1407b2ab0(owner, reinterpret_cast<void*>(handle), static_cast<std::uint32_t>(frame), 0,
                          GB_FIELD(float, p, 0x4), GB_FIELD(float, p, 0x8), f1c, f1c, a, 0.0f, 0);
        }
        resolved_guard.s = nullptr;
        sub_140acf650(&resolved);
        path_guard.s = nullptr;
        sub_140acf650(&path);
        return 1;
    }
    case 0x48: {
        sub_1407b3df0(owner, GB_GP(const char, 0x140cb0f43));  // "72"
        *GB_FIELD(std::int32_t*, owner, 0x8) = 1;
        CallOwnerHook(owner);
        float x = GB_FIELD(float, p, 0x20);
        x = x + x;
        std::int32_t a = -1;
        if (!(x > 1.0f)) a = SatMinus256NoUpper(x * 255.0f);
        float f18 = GB_FIELD(float, p, 0x18);
        Draw(owner, GB_FIELD(void*, owner, 0x0), 8, 4, p, f18, f18, a, 0.0f, 0);
        *GB_FIELD(std::int32_t*, owner, 0x8) = 2;
        return 1;
    }
    case 0x49: {
        sub_1407b3df0(owner, GB_GP(const char, 0x140cb0f8d));  // "73"
        *GB_FIELD(std::int32_t*, owner, 0x8) = 1;
        CallOwnerHook(owner);
        float f18 = GB_FIELD(float, p, 0x18);
        Draw(owner, GB_FIELD(void*, owner, 0x0), 8, 4, p, f18, f18, -1, 0.0f, 0);
        *GB_FIELD(std::int32_t*, owner, 0x8) = 2;
        return 1;
    }
    default: {
        std::uint32_t d = kind - 0x1d;
        if (d >= 0x27) return 0;
        return static_cast<std::uint8_t>((0x60000a8ea1ull >> d) & 1);
    }
    }
}

// 0x1407b60e0: move-assigns the std::function at *src into the global
// std::function at *(0x140d04ff0) (swap with a temporary that is destroyed).
void* AssignGlobalFunction_7b60e0(char* src) {
    void* mgr = GB_FIELD(void*, src, 0x10);
    void* inv = GB_FIELD(void*, src, 0x18);
    std::uint64_t s0 = 0, s1 = 0;
    if (mgr != nullptr) {
        s0 = GB_FIELD(std::uint64_t, src, 0x0);
        s1 = GB_FIELD(std::uint64_t, src, 0x8);
        GB_FIELD(void*, src, 0x10) = nullptr;
        GB_FIELD(void*, src, 0x18) = nullptr;
    }
    char* g = GB_G(char*, 0x140d04ff0);
    std::uint64_t tmp[4];
    tmp[0] = GB_FIELD(std::uint64_t, g, 0x0);
    tmp[1] = GB_FIELD(std::uint64_t, g, 0x8);
    tmp[2] = GB_FIELD(std::uint64_t, g, 0x10);
    tmp[3] = GB_FIELD(std::uint64_t, g, 0x18);
    GB_FIELD(std::uint64_t, g, 0x0) = s0;
    GB_FIELD(std::uint64_t, g, 0x8) = s1;
    GB_FIELD(void*, g, 0x10) = mgr;
    GB_FIELD(void*, g, 0x18) = inv;
    Manager old = reinterpret_cast<Manager>(tmp[2]);
    if (old != nullptr) return old(tmp, tmp, 3);
    return g;
}

// 0x1407b6160: initialises the particle record `p` for an emitter kind.
// `svc` is the particle services block (+0x00 rng, +0x38 audio).
std::uint8_t InitParticleKind_7b6160(char* p, std::uint32_t kind, float a3, float a4, float a5, float a6,
                                     float a7, std::int32_t a8, char* svc) {
    if (kind > 0x99) return 0;
    if (kind > 0x71) {
        switch (kind) {
        case 0x72: {
            if (1.0f > a6) {
                GB_FIELD(std::int32_t, p, 0x2c) = 0xff00;
            } else if (2.0f > a6) {
                GB_FIELD(std::int32_t, p, 0x2c) = 0xffff00;
            } else if (3.0f > a6) {
                GB_FIELD(std::int32_t, p, 0x2c) = 0xff0000;
            } else {
                GB_FIELD(std::int32_t, p, 0x2c) = 0;
                sub_1407b3330(GB_FIELD(void*, svc, 0x38), GB_GP(const char, 0x140cb13ae), a3, a4,
                              GB_GP(const char, 0x140cb13ba));  // "Particle114", "audio/magic.wav"
            }
            if (__builtin_fabsf(a5) > 0.1f) {
                float ang = (a5 * 3.14159274101257324f) / 180.0f;
                float c = CallCosf(ang);
                float s = CallSinf(ang);
                GB_FIELD(float, p, 0xc) = c * 10.0f;
                GB_FIELD(float, p, 0x10) = s * 10.0f;
            }
            GB_FIELD(float, p, 0x20) = 2.0f;
            GB_FIELD(std::uint64_t, p, 0x18) = 0x3f8000003dcccccdull;  // 0.1f, 1.0f
            return 1;
        }
        case 0x76: {
            std::uint8_t tmp[0x38];
            __builtin_memcpy(tmp, p, 0x38);
            sub_140762e10(tmp, 0x75, a3, a4, a5, a6, a7, a8, GB_FIELD(std::uint64_t, svc, 0x0),
                          GB_FIELD(std::uint64_t, svc, 0x8), GB_FIELD(std::uint64_t, svc, 0x10),
                          GB_FIELD(std::uint64_t, svc, 0x18), GB_FIELD(std::uint64_t, svc, 0x20),
                          GB_FIELD(std::uint64_t, svc, 0x28), GB_FIELD(std::uint64_t, svc, 0x30),
                          GB_FIELD(std::uint64_t, svc, 0x38));
            std::uint64_t tail;
            __builtin_memcpy(&tail, tmp + 0x2e, 8);
            std::uint32_t k = 0x76;
            __builtin_memcpy(tmp, &k, 4);
            __builtin_memcpy(p, tmp, 0x30);
            __builtin_memcpy(p + 0x2e, &tail, 8);
            return 1;
        }
        case 0x84:
        case 0x94: {
            char* detail = sub_1407b3150(GB_GP(const char, 0x140cb13ca));  // "Particle132/148"
            GB_FIELD(std::uint64_t, p, 0x18) = 0x40c00000ull;  // 6.0f, 0.0f
            GB_FIELD(std::uint32_t, p, 0x20) = 0x40a00000u;    // 5.0f
            std::int32_t v;
            if (GB_FIELD(std::int32_t, detail, 0x0) <= 0x1b)
                v = SatInt(a6);
            else
                __builtin_memcpy(&v, &a6, 4);
            GB_FIELD(std::int32_t, p, 0x30) = v;
            GB_FIELD(std::uint64_t, p, 0xc) = 0;
            return 1;
        }
        case 0x87: {
            GB_FIELD(float, p, 0x20) = 2.0f;
            GB_FIELD(float, p, 0x18) = 1.0f;
            float r = sub_14075f560(GB_FIELD(void*, svc, 0x0), 0.0f, 360.0f);
            GB_FIELD(std::int32_t, p, 0x1c) = 0;
            GB_FIELD(float, p, 0x14) = r;
            float m = sub_14075f560(GB_FIELD(void*, svc, 0x0), 80.0f, 200.0f);
            float ang = (a5 * 3.14159274101257324f) / 180.0f;
            float c = CallCosf(ang);
            float s = CallSinf(ang);
            GB_FIELD(float, p, 0xc) = c * m;
            GB_FIELD(float, p, 0x10) = s * m;
            return 1;
        }
        case 0x99: {
            float bx = a5 * 32.0f + 16.0f;
            float by = a6 * 32.0f + 16.0f;
            float r = sub_14075f480(b466::PackFloats(bx, by), b466::PackFloats(a3, a4));
            GB_FIELD(std::uint64_t, p, 0x1c) = 0x3f8000003f800000ull;  // 1.0f, 1.0f
            float dx = a3 - bx;
            float dy = a4 - by;
            float d = __builtin_sqrtf(dx * dx + dy * dy) * 0.03125f;
            GB_FIELD(float, p, 0x14) = r;
            GB_FIELD(float, p, 0x18) = d;
            return 1;
        }
        default:
            break;
        }
    } else if (kind == 0x53) {
        char* detail = sub_1407b3150(GB_GP(const char, 0x140cb1398));  // "Particle83"
        GB_FIELD(float, p, 0x20) = 2.0f;
        GB_FIELD(std::uint64_t, p, 0x18) = 0x3f8000003c23d70aull;  // 0.01f, 1.0f
        std::int32_t v;
        if (GB_FIELD(std::int32_t, detail, 0x0) <= 0x1b)
            v = SatInt(a6);
        else
            __builtin_memcpy(&v, &a6, 4);
        GB_FIELD(std::int32_t, p, 0x30) = v;
        GB_FIELD(std::uint64_t, p, 0xc) = 0;
        GB_FIELD(std::int32_t, p, 0x2c) = 0;
        return 1;
    } else if (kind == 0x5c) {
        float ang = (a5 * 3.14159274101257324f) / 180.0f;
        float c = CallCosf(ang);
        float s = CallSinf(ang);
        GB_FIELD(float, p, 0x20) = 10.0f;
        GB_FIELD(std::uint64_t, p, 0x18) = 0x3f8000003e800000ull;  // 0.25f, 1.0f
        GB_FIELD(float, p, 0xc) = c * a6;
        GB_FIELD(float, p, 0x10) = s * a6;
        sub_1407b3330(GB_FIELD(void*, svc, 0x38), GB_GP(const char, 0x140cb13a3), a3, a4,
                      GB_GP(const char, 0x140cb0ddc));  // "Particle92", "audio/launch.wav"
        GB_FIELD(float, p, 0x14) = sub_14075f560(GB_FIELD(void*, svc, 0x0), 0.0f, 360.0f);
        return 1;
    }
    std::uint32_t d = kind - 0x5a;
    if (d > 0x3d) return 0;
    return static_cast<std::uint8_t>((0x3800400820000081ull >> d) & 1);
}

// 0x1407b7410: translates a particle record into a 0x28-byte draw descriptor.
// Returns 1 when the kind produced a descriptor, otherwise whether the kind is
// one of the "empty descriptor" kinds (which then get a zeroed descriptor).
std::uint32_t ParticleDescriptor_7b7410(char* p, char* out) {
    const std::uint32_t kind = GB_FIELD(std::uint32_t, p, 0x0);
    switch (kind) {
    case 0x94: {
        float x = 255.0f * GB_FIELD(float, p, 0x1c);
        std::uint64_t pos = GB_FIELD(std::uint64_t, p, 0x4);
        float f18 = GB_FIELD(float, p, 0x18);
        std::int32_t a = SatMinus256(x);
        bool one = GB_FIELD(std::int32_t, p, 0x2c) == 1;
        GB_FIELD(std::int32_t, out, 0x0) = 1;
        GB_FIELD(std::uint64_t, out, 0x4) = pos;
        GB_FIELD(std::int32_t, out, 0x10) = 0;
        GB_FIELD(std::int32_t, out, 0x14) = a;
        GB_FIELD(std::int32_t, out, 0x18) = 8;
        GB_FIELD(std::uint8_t, out, 0x1c) = 1;
        GB_FIELD(std::uint8_t, out, 0x1e) = 1;
        GB_FIELD(std::int32_t, out, 0x20) = 1;
        GB_FIELD(std::uint8_t, out, 0x24) = 0;
        GB_FIELD(float, out, 0xc) = f18;
        GB_FIELD(std::uint8_t, out, 0x1d) = one ? 1 : 0;
        return 1;
    }
    case 0x76:
    case 0x87: {
        float f14 = GB_FIELD(float, p, 0x14);
        float f18 = GB_FIELD(float, p, 0x18);
        float f8 = GB_FIELD(float, p, 0x8);
        float f4 = GB_FIELD(float, p, 0x4);
        GB_FIELD(std::int32_t, out, 0x0) = kind == 0x76 ? 7 : 9;
        GB_FIELD(float, out, 0x4) = f4;
        GB_FIELD(float, out, 0x8) = f8;
        GB_FIELD(float, out, 0xc) = f18;
        GB_FIELD(float, out, 0x10) = f14;
        GB_FIELD(std::uint64_t, out, 0x14) = kind == 0x76 ? 0x6ffffffffull : 0x7ffffffffull;
        GB_FIELD(std::uint16_t, out, 0x1c) = 0;
        GB_FIELD(std::uint8_t, out, 0x1e) = 1;
        GB_FIELD(std::int32_t, out, 0x20) = 1;
        GB_FIELD(std::uint8_t, out, 0x24) = 0;
        return 1;
    }
    case 0x84: {
        float x = 255.0f * GB_FIELD(float, p, 0x1c);
        std::uint64_t pos = GB_FIELD(std::uint64_t, p, 0x4);
        float f18 = GB_FIELD(float, p, 0x18);
        std::int32_t a = SatMinus256(x);
        GB_FIELD(std::int32_t, out, 0x0) = 3;
        GB_FIELD(std::uint64_t, out, 0x4) = pos;
        GB_FIELD(std::int32_t, out, 0x10) = 0;
        GB_FIELD(std::int32_t, out, 0x14) = a;
        GB_FIELD(std::int32_t, out, 0x18) = 7;
        GB_FIELD(std::uint16_t, out, 0x1c) = 1;
        GB_FIELD(std::uint8_t, out, 0x1e) = 1;
        GB_FIELD(std::int32_t, out, 0x20) = 1;
        GB_FIELD(std::uint8_t, out, 0x24) = 0;
        GB_FIELD(float, out, 0xc) = f18;
        return 1;
    }
    case 0x53: {
        std::int32_t mode = GB_FIELD(std::int32_t, p, 0x2c);
        float px = GB_FIELD(float, p, 0x4);
        float py = GB_FIELD(float, p, 0x8);
        std::int32_t type;
        if (mode <= 0) {
            type = (mode == 0 ? 1 : 0) + 13;
        } else {
            float c = mode == 2 ? 10.0f : -10.0f;
            px = c + px;
            py = py - 4.0f;
            type = 13;
        }
        float x = 255.0f * GB_FIELD(float, p, 0x1c);
        float f18 = GB_FIELD(float, p, 0x18);
        std::int32_t a = SatMinus256(x);
        GB_FIELD(std::int32_t, out, 0x0) = type;
        GB_FIELD(std::int32_t, out, 0x10) = 0;
        GB_FIELD(std::int32_t, out, 0x14) = a;
        GB_FIELD(std::int32_t, out, 0x18) = 4;
        GB_FIELD(std::uint8_t, out, 0x1c) = 0;
        GB_FIELD(std::uint8_t, out, 0x1e) = 1;
        GB_FIELD(std::int32_t, out, 0x20) = 1;
        GB_FIELD(std::uint8_t, out, 0x24) = 0;
        GB_FIELD(float, out, 0x4) = px;
        GB_FIELD(float, out, 0x8) = py;
        GB_FIELD(float, out, 0xc) = f18;
        GB_FIELD(std::uint8_t, out, 0x1d) = mode == 2 ? 1 : 0;
        return 1;
    }
    default: {
        std::uint32_t d = kind - 0x5a;
        if (d > 0x3d) return 0;
        std::uint32_t bit = static_cast<std::uint32_t>((0x3800400820000081ull >> d) & 1);
        if (bit != 0) {
            GB_FIELD(std::int32_t, out, 0x0) = 0;
            GB_FIELD(std::uint64_t, out, 0x14) = 0;
            GB_FIELD(std::uint16_t, out, 0x1c) = 0;
            GB_FIELD(std::int32_t, out, 0x20) = 1;
            GB_FIELD(std::uint8_t, out, 0x24) = 0;
            GB_FIELD(std::uint8_t, out, 0x1e) = 0;
            GB_FIELD(std::uint64_t, out, 0x4) = 0;
            GB_FIELD(std::uint64_t, out, 0xc) = 0;
        }
        return bit;
    }
    }
}

// 0x1407b83d0: initialises the particle record `p` for the emitter kinds
// 0xa2..0xd8.  x/y are only forwarded to the sound helper.
std::uint32_t InitParticleKindB_7b83d0(char* p, std::uint32_t kind, float x, float y, float a5, float a6,
                                       char* svc) {
    void* rng = GB_FIELD(void*, svc, 0x0);
    switch (kind) {
    case 0xa2:
    case 0xa8:
    case 0xd6:
    case 0xd7:
        return 1;
    case 0xa7: {
        float ang = (a5 * GB_G(float, 0x140df0f6c)) / 180.0f;
        float c = CallCosf(ang);
        float s = CallSinf(ang);
        float px = c * 60.0f;
        float py = s * 60.0f;
        GB_FIELD(float, p, 0x1c) = a6;
        GB_FIELD(float, p, 0x20) = 1.0f;
        GB_FIELD(float, p, 0xc) = px;
        GB_FIELD(float, p, 0x10) = py;
        if (((sub_1407b24f0(a6, 1.0f) >> 8) & 0xff) != 0) {
            GB_FIELD(float, p, 0xc) = px * 4.0f;
            GB_FIELD(float, p, 0x10) = py * 4.0f;
        }
        return 1;
    }
    case 0xb6: {
        float ang = (a5 * GB_G(float, 0x140df0f6c)) / 180.0f;
        float c = CallCosf(ang);
        float m = a6 + a6;
        float s = CallSinf(ang);
        GB_FIELD(std::uint64_t, p, 0x1c) = 0x3f00000000000000ull;  // 0.0f, 0.5f
        GB_FIELD(float, p, 0xc) = c * m;
        GB_FIELD(float, p, 0x10) = s * m;
        return 1;
    }
    case 0xb7: {
        std::uint32_t c1 = static_cast<std::uint32_t>(sub_14075f4c0(rng, 0, 0x80));
        std::uint32_t c2 = static_cast<std::uint32_t>(sub_14075f4c0(rng, 0xc8, 0xff));
        std::uint32_t c3 = static_cast<std::uint32_t>(sub_14075f4c0(rng, 0, 0x80));
        std::uint32_t c4 = static_cast<std::uint32_t>(sub_14075f4c0(rng, 0xdc, 0x100));
        GB_FIELD(std::uint32_t, p, 0x30) = (c2 << 16) + (c1 << 8) + c4 + (c3 << 24);
        GB_FIELD(float, p, 0x18) = sub_14075f560(rng, 2.0f, 3.0f);
        GB_FIELD(float, p, 0x20) = 1.0f;
        float r;
        float ang_deg = a5;
        if (((sub_1407b24f0(a6, 1.0f) >> 8) & 0xff) != 0) {
            r = sub_14075f560(rng, 10.0f, 100.0f);
        } else {
            r = sub_14075f560(rng, 10.0f, 100.0f);
            float d = sub_14075f560(rng, -20.0f, 20.0f);
            ang_deg = (d + ang_deg) + 180.0f;
            std::uint32_t cmp = sub_1407b24f0(ang_deg, 360.0f);
            if (static_cast<std::uint8_t>(cmp >> 24) == static_cast<std::uint8_t>(cmp))
                ang_deg = ang_deg - 360.0f;
            if (static_cast<std::uint8_t>(sub_1407b24f0(ang_deg, 0.0f)) != 0) ang_deg = 360.0f + ang_deg;
        }
        float ang = (ang_deg * GB_G(float, 0x140df0f6c)) / 180.0f;
        float c = CallCosf(ang);
        float s = CallSinf(ang);
        GB_FIELD(float, p, 0xc) = c * r;
        GB_FIELD(float, p, 0x10) = s * r;
        return 1;
    }
    case 0xb8: {
        float r = sub_14075f560(rng, 0.0f, 360.0f);
        float ang = (a5 * GB_G(float, 0x140df0f68)) / 180.0f;
        GB_FIELD(float, p, 0x14) = r;
        float c = CallCosf(ang);
        float m = a6 * 4.0f;
        float s = CallSinf(ang);
        GB_FIELD(std::int32_t, p, 0x2c) = 0;
        GB_FIELD(float, p, 0x20) = 0.25f;
        GB_FIELD(float, p, 0x18) = 1.0f;
        GB_FIELD(float, p, 0xc) = c * m;
        GB_FIELD(float, p, 0x10) = s * m;
        return 1;
    }
    case 0xba: {
        float ang = (a5 * GB_G(float, 0x140df0f6c)) / 180.0f;
        float c = CallCosf(ang);
        float m = a6 + a6;
        float s = CallSinf(ang);
        GB_FIELD(float, p, 0x20) = 0.5f;
        GB_FIELD(std::uint64_t, p, 0x18) = 0x3c23d70a3c23d70aull;  // 0.01f, 0.01f
        GB_FIELD(float, p, 0xc) = c * m;
        GB_FIELD(float, p, 0x10) = s * m;
        GB_FIELD(float, p, 0x14) = sub_14075f560(rng, 0.0f, 360.0f);
        return 1;
    }
    case 0xbf:
    case 0xd0: {
        const char* tag = kind == 0xbf ? GB_GP(const char, 0x140cb1690)   // "Particle191"
                                       : GB_GP(const char, 0x140cb169c);  // "Particle208"
        sub_1407b3330(GB_FIELD(void*, svc, 0x38), tag, x, y,
                      GB_GP(const char, 0x140cb16a8));  // "audio/mlaunch.wav"
        float f18 = GB_FIELD(float, p, 0x18);
        GB_FIELD(std::uint32_t, p, 0x20) = 0x41f00000u;  // 30.0f
        float ang = (a5 * GB_G(float, 0x140df0f6c)) / 180.0f;
        float v = f18 / 0.2f;
        float c = CallCosf(ang);
        float m = 0.25f * v;
        float s = CallSinf(ang);
        GB_FIELD(std::int32_t, p, 0x1c) = 0;
        GB_FIELD(float, p, 0x18) = v;
        float px = c * m;
        GB_FIELD(float, p, 0xc) = px;
        GB_FIELD(float, p, 0x10) = s * m;
        if (static_cast<std::uint8_t>(sub_1407b24f0(px, 0.0f)) != 0) GB_FIELD(std::int32_t, p, 0x2c) = 1;
        return 1;
    }
    case 0xc6:
        GB_FIELD(float, p, 0x20) = 2.0f;
        GB_FIELD(std::uint64_t, p, 0x18) = 0x3f80000000000000ull;  // 0.0f, 1.0f
        sub_1407b3330(GB_FIELD(void*, svc, 0x38), GB_GP(const char, 0x140cb16ba), x, y,
                      GB_GP(const char, 0x140cb16c6));  // "Particle198", "audio/choir.wav"
        return 1;
    case 0xd5: {
        float r = sub_14075f560(rng, -20.0f, 20.0f);
        GB_FIELD(float, p, 0x14) = r + a5;
        float m = sub_14075f560(rng, 100.0f, 300.0f);
        float ang = (GB_FIELD(float, p, 0x14) * GB_G(float, 0x140df0f6c)) / 180.0f;
        float c = CallCosf(ang);
        float s = CallSinf(ang);
        GB_FIELD(std::uint32_t, p, 0x1c) = 0x3dcccccdu;  // 0.1f
        GB_FIELD(float, p, 0xc) = c * m;
        GB_FIELD(float, p, 0x10) = s * m;
        std::int32_t k = sub_14075f4c0(rng, 0, 3);
        GB_FIELD(std::int32_t, p, 0x2c) = k;
        std::uint32_t color;
        if (k == 1) {
            std::uint32_t a = static_cast<std::uint32_t>(sub_14075f4c0(rng, 0, 0x100));
            std::uint32_t b = static_cast<std::uint32_t>(sub_14075f4c0(rng, 0, 0x100));
            color = ((b << 24) + (a << 8) + 0xff0000u) | 0xffu;
        } else if (k == 0) {
            std::uint32_t a = static_cast<std::uint32_t>(sub_14075f4c0(rng, 0, 0x100));
            std::uint32_t b = static_cast<std::uint32_t>(sub_14075f4c0(rng, 0, 0x100));
            color = ((b << 24) + ((a << 16) | 0xff00u)) | 0xffu;
        } else {
            std::uint32_t a = static_cast<std::uint32_t>(sub_14075f4c0(rng, 0, 0x100));
            std::uint32_t b = static_cast<std::uint32_t>(sub_14075f4c0(rng, 0, 0x100));
            color = (b << 16) + (a << 8) - 0xffff01u;
        }
        GB_FIELD(std::uint32_t, p, 0x2c) = color;
        GB_FIELD(float, p, 0x20) = 3.0f;
        return 1;
    }
    case 0xd8: {
        GB_FIELD(std::uint32_t, p, 0x20) = 0x3ecccccdu;  // 0.4f
        GB_FIELD(std::uint32_t, p, 0x10) = 0xc1f00000u;  // -30.0f
        float v = sub_14075f560(rng, -20.0f, 20.0f);
        GB_FIELD(float, p, 0x18) = 1.0f;
        GB_FIELD(float, p, 0xc) = v;
        return 1;
    }
    default:
        return 0;
    }
}

// 0x1407b8af0: plain-image draw descriptor for the emitter kinds 0xa2..0xd8
// (the record kinds produced by 0x1407b83d0).  Sets *handled = 1 first.
// Returns 0 when a descriptor was written, 1 for the "hidden" kinds (zeroed
// descriptor, *handled = 0), 2 when nothing is drawn; other kinds throw
// std::logic_error("RenderC plainImage: type not owned").
std::uint32_t PlainImageDescriptor_7b8af0(char* p, char* out, std::uint8_t* handled) {
    const std::uint32_t kind = GB_FIELD(std::uint32_t, p, 0x0);
    *handled = 1;
    auto tail = [out](std::uint64_t v14) {
        GB_FIELD(std::uint64_t, out, 0x14) = v14;
        GB_FIELD(std::uint16_t, out, 0x1c) = 0;
        GB_FIELD(std::uint8_t, out, 0x1e) = 1;
        GB_FIELD(std::int32_t, out, 0x20) = 1;
        GB_FIELD(std::uint8_t, out, 0x24) = 0;
    };
    switch (kind) {
    case 0xd5: {
        std::uint32_t cmp = sub_1407b24f0(GB_FIELD(float, p, 0x18), 0.0f);
        if ((cmp & 0xff0000u) == 0) return 2;
        if ((cmp & 0xff00u) != 0) return 2;
    }
        [[fallthrough]];
    case 0xa2:
    case 0xa8:
    case 0xb6:
    case 0xd6:
    case 0xd7:
        *handled = 0;
        GB_FIELD(std::int32_t, out, 0x0) = 0;
        GB_FIELD(std::uint64_t, out, 0x14) = 0;
        GB_FIELD(std::uint16_t, out, 0x1c) = 0;
        GB_FIELD(std::int32_t, out, 0x20) = 1;
        GB_FIELD(std::uint8_t, out, 0x24) = 0;
        GB_FIELD(std::uint8_t, out, 0x1e) = 0;
        GB_FIELD(std::uint64_t, out, 0x4) = 0;
        GB_FIELD(std::uint64_t, out, 0xc) = 0;
        return 1;
    case 0xa7: {
        float f4 = GB_FIELD(float, p, 0x4);
        float f8 = GB_FIELD(float, p, 0x8);
        float f14 = GB_FIELD(float, p, 0x14);
        float f20 = GB_FIELD(float, p, 0x20);
        float x = f20 * 255.0f;
        std::uint32_t color;
        if (x != x || 0.0f >= x)
            color = 0;
        else if (x >= 4294967296.0f)
            color = 0xffffffffu;
        else
            color = static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(x)));
        float f1c = GB_FIELD(float, p, 0x1c);
        if (!(f1c != f1c || 0.0f >= f1c)) {
            if (f1c >= 4294967296.0f)
                color = 0xffffffffu;
            else
                color |= static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(f1c)));
        }
        GB_FIELD(std::int32_t, out, 0x0) = 10;
        GB_FIELD(std::uint32_t, out, 0x14) = color;
        GB_FIELD(std::int32_t, out, 0x18) = 9;
        GB_FIELD(std::uint8_t, out, 0x1e) = 1;
        GB_FIELD(std::int32_t, out, 0x20) = 1;
        GB_FIELD(std::uint8_t, out, 0x24) = 0;
        GB_FIELD(std::uint16_t, out, 0x1c) = 0;
        GB_FIELD(float, out, 0x4) = f4;
        GB_FIELD(float, out, 0x8) = f8;
        GB_FIELD(float, out, 0xc) = f20;
        GB_FIELD(float, out, 0x10) = f14;
        return 0;
    }
    case 0xb7: {
        std::uint64_t pos = GB_FIELD(std::uint64_t, p, 0x4);
        float f18 = GB_FIELD(float, p, 0x18);
        std::int32_t color = GB_FIELD(std::int32_t, p, 0x30);
        GB_FIELD(std::int32_t, out, 0x0) = 2;
        GB_FIELD(std::uint64_t, out, 0x4) = pos;
        GB_FIELD(std::int32_t, out, 0x14) = color;
        GB_FIELD(std::int32_t, out, 0x10) = 0;
        GB_FIELD(std::int32_t, out, 0x18) = 10;
        GB_FIELD(std::uint16_t, out, 0x1c) = 1;
        GB_FIELD(std::uint8_t, out, 0x1e) = 1;
        GB_FIELD(std::int32_t, out, 0x20) = 1;
        GB_FIELD(std::uint8_t, out, 0x24) = 0;
        GB_FIELD(float, out, 0xc) = f18;
        return 0;
    }
    case 0xb8: {
        float f14 = GB_FIELD(float, p, 0x14);
        float f18 = GB_FIELD(float, p, 0x18);
        float f8 = GB_FIELD(float, p, 0x8);
        float f4 = GB_FIELD(float, p, 0x4);
        GB_FIELD(std::int32_t, out, 0x0) = 3;
        GB_FIELD(float, out, 0x4) = f4;
        GB_FIELD(float, out, 0x8) = f8;
        GB_FIELD(float, out, 0xc) = f18;
        GB_FIELD(float, out, 0x10) = f14;
        tail(0xaffffffffull);
        return 0;
    }
    case 0xba: {
        float py = GB_FIELD(float, p, 0x8) - GB_FIELD(float, p, 0x18);
        float px = GB_FIELD(float, p, 0x4);
        float f1c = GB_FIELD(float, p, 0x1c);
        GB_FIELD(std::int32_t, out, 0x0) = 4;
        GB_FIELD(std::int32_t, out, 0x10) = 0;
        GB_FIELD(float, out, 0x4) = px;
        GB_FIELD(float, out, 0x8) = py;
        GB_FIELD(float, out, 0xc) = f1c;
        tail(0xaffffffffull);
        return 0;
    }
    case 0xbf: {
        std::int32_t mode = GB_FIELD(std::int32_t, p, 0x2c);
        std::uint64_t pos = GB_FIELD(std::uint64_t, p, 0x4);
        float f14 = GB_FIELD(float, p, 0x14);
        if (mode == 2) {
            std::int32_t a = SatMinus256(255.0f * GB_FIELD(float, p, 0x18));
            GB_FIELD(std::int32_t, out, 0x14) = a;
            GB_FIELD(std::int32_t, out, 0x0) = 6;
            GB_FIELD(std::uint64_t, out, 0x4) = pos;
            GB_FIELD(float, out, 0xc) = 1.0f;
            GB_FIELD(std::int32_t, out, 0x18) = 10;
            GB_FIELD(std::uint16_t, out, 0x1c) = 0;
            GB_FIELD(std::uint8_t, out, 0x1e) = 1;
            GB_FIELD(std::int32_t, out, 0x20) = 1;
            GB_FIELD(std::uint8_t, out, 0x24) = 1;
            GB_FIELD(float, out, 0x10) = f14;
            return 0;
        }
        GB_FIELD(std::int32_t, out, 0x0) = 5;
        GB_FIELD(std::uint64_t, out, 0x14) = 0xaffffffffull;
        GB_FIELD(std::uint8_t, out, 0x24) = mode != 0 ? 1 : 0;
        GB_FIELD(std::uint64_t, out, 0x4) = pos;
        GB_FIELD(float, out, 0xc) = 1.0f;
        GB_FIELD(std::uint16_t, out, 0x1c) = 0;
        GB_FIELD(std::uint8_t, out, 0x1e) = 1;
        GB_FIELD(std::int32_t, out, 0x20) = 1;
        GB_FIELD(float, out, 0x10) = f14;
        return 0;
    }
    case 0xc6: {
        float x = 255.0f * GB_FIELD(float, p, 0x1c);
        std::uint64_t pos = GB_FIELD(std::uint64_t, p, 0x4);
        float f18 = GB_FIELD(float, p, 0x18);
        std::int32_t a = SatMinus256(x);
        GB_FIELD(std::int32_t, out, 0x14) = a;
        GB_FIELD(std::int32_t, out, 0x0) = 4;
        GB_FIELD(std::uint64_t, out, 0x4) = pos;
        GB_FIELD(std::int32_t, out, 0x10) = 0;
        GB_FIELD(std::int32_t, out, 0x18) = 7;
        GB_FIELD(std::uint16_t, out, 0x1c) = 1;
        GB_FIELD(std::uint8_t, out, 0x1e) = 1;
        GB_FIELD(std::int32_t, out, 0x20) = 1;
        GB_FIELD(std::uint8_t, out, 0x24) = 0;
        GB_FIELD(float, out, 0xc) = f18;
        return 0;
    }
    case 0xd0: {
        if (GB_FIELD(std::int32_t, p, 0x2c) != 2) return 2;
        float x = 255.0f * GB_FIELD(float, p, 0x18);
        std::uint64_t pos = GB_FIELD(std::uint64_t, p, 0x4);
        float f14 = GB_FIELD(float, p, 0x14);
        std::int32_t a = SatMinus256(x);
        GB_FIELD(std::int32_t, out, 0x14) = a;
        GB_FIELD(std::int32_t, out, 0x0) = 3;
        GB_FIELD(std::uint64_t, out, 0x4) = pos;
        GB_FIELD(float, out, 0xc) = 1.0f;
        GB_FIELD(std::int32_t, out, 0x18) = 0xb;
        GB_FIELD(std::uint16_t, out, 0x1c) = 0;
        GB_FIELD(std::uint8_t, out, 0x1e) = 1;
        GB_FIELD(std::int32_t, out, 0x20) = 1;
        GB_FIELD(std::uint8_t, out, 0x24) = 1;
        GB_FIELD(float, out, 0x10) = f14;
        return 0;
    }
    case 0xd4: {
        float f18 = GB_FIELD(float, p, 0x18);
        float t = 90.0f + GB_FIELD(float, p, 0x14);
        float f8 = GB_FIELD(float, p, 0x8);
        float x = f18 * 255.0f;
        float f4 = GB_FIELD(float, p, 0x4);
        std::int32_t a = SatMinus256(x);
        GB_FIELD(std::int32_t, out, 0x14) = a;
        GB_FIELD(std::uint16_t, out, 0x1c) = 0;
        GB_FIELD(std::int32_t, out, 0x0) = 0;
        GB_FIELD(std::int32_t, out, 0x18) = 2;
        GB_FIELD(std::uint8_t, out, 0x1e) = 1;
        GB_FIELD(std::int32_t, out, 0x20) = 1;
        GB_FIELD(std::uint8_t, out, 0x24) = 0;
        GB_FIELD(float, out, 0x4) = f4;
        GB_FIELD(float, out, 0x8) = f8;
        GB_FIELD(float, out, 0xc) = f18;
        GB_FIELD(float, out, 0x10) = t;
        return 0;
    }
    case 0xd8: {
        std::uint64_t pos = GB_FIELD(std::uint64_t, p, 0x4);
        float f18 = GB_FIELD(float, p, 0x18);
        GB_FIELD(std::int32_t, out, 0x0) = 2;
        GB_FIELD(std::int32_t, out, 0x10) = 0;
        GB_FIELD(std::uint64_t, out, 0x4) = pos;
        GB_FIELD(float, out, 0xc) = f18;
        tail(0x8ffffffffull);
        return 0;
    }
    default:
        ThrowLogicError(GB_GP(const char, 0x140cb17b8));  // "RenderC plainImage: type not owned"
    }
}

// 0x1407b90a0: draws an extra-particle record (kinds 0xa2..0xd8) through
// the composite owner: builds the plain-image request inline (same table as
// 0x1407b8af0) and passes it to 0x1407a6670, or for the timed kinds 208/213
// draws a two-frame sprite selected by the owner's timing function
// (owner+0x130, std::function<unsigned()>).
std::uint32_t DrawExtraParticle_7b90a0(char* p, char* owner) {
    std::uint32_t idx = GB_FIELD(std::uint32_t, p, 0x0) - 0xa2;
    if (idx > 0x36) return 0;
    std::uint32_t result = static_cast<std::uint32_t>((0x7c401021700061ull >> idx) & 1);
    if (result == 0) return 0;
    // Request fields (registers r8d, r9d, xmm2, xmm0, xmm1, r10d, r11b, edi).
    std::uint32_t type = 0;
    std::uint32_t mode = 0;
    std::uint64_t pos = 0;
    float size = 0.0f;
    float rot = 0.0f;
    std::int32_t color = -1;
    std::uint8_t flag = 0;
    std::uint32_t done = 0;
    const std::uint32_t kind = idx + 0xa2;
    switch (kind) {
    case 0xa2:
    case 0xa8:
    case 0xb6:
    case 0xd6:
    case 0xd7:
        return result;
    case 0xa7: {
        float f20 = GB_FIELD(float, p, 0x20);
        float x = 255.0f * f20;
        pos = GB_FIELD(std::uint64_t, p, 0x4);
        rot = GB_FIELD(float, p, 0x14);
        std::uint32_t c;
        if (x != x || 0.0f >= x)
            c = 0;
        else if (x >= 4294967296.0f)
            c = 0xffffffffu;
        else
            c = static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(x)));
        float f1c = GB_FIELD(float, p, 0x1c);
        if (!(f1c != f1c || 0.0f >= f1c)) {
            if (f1c >= 4294967296.0f)
                c = 0xffffffffu;
            else
                c |= static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(f1c)));
        }
        color = static_cast<std::int32_t>(c);
        size = f20;
        type = 10;
        mode = 9;
        break;
    }
    case 0xb7:
        pos = GB_FIELD(std::uint64_t, p, 0x4);
        color = GB_FIELD(std::int32_t, p, 0x30);
        mode = 10;
        size = GB_FIELD(float, p, 0x18);
        type = 2;
        *GB_FIELD(std::int32_t*, owner, 0x8) = 1;
        done = result;
        break;
    case 0xb8:
        pos = GB_FIELD(std::uint64_t, p, 0x4);
        size = GB_FIELD(float, p, 0x18);
        rot = GB_FIELD(float, p, 0x14);
        mode = 10;
        type = 3;
        break;
    case 0xba: {
        float py = GB_FIELD(float, p, 0x8) - GB_FIELD(float, p, 0x18);
        float px = GB_FIELD(float, p, 0x4);
        pos = b466::PackFloats(px, py);
        size = GB_FIELD(float, p, 0x1c);
        mode = 10;
        type = 4;
        break;
    }
    case 0xbf: {
        std::int32_t m = GB_FIELD(std::int32_t, p, 0x2c);
        pos = GB_FIELD(std::uint64_t, p, 0x4);
        rot = GB_FIELD(float, p, 0x14);
        if (m == 2) {
            color = SatMinus256(255.0f * GB_FIELD(float, p, 0x18));
            flag = static_cast<std::uint8_t>(result);
            mode = 10;
            size = 1.0f;
            type = 6;
        } else {
            size = 1.0f;
            mode = 10;
            flag = m != 0 ? 1 : 0;
            type = 5;
        }
        break;
    }
    case 0xc6: {
        float x = 255.0f * GB_FIELD(float, p, 0x1c);
        pos = GB_FIELD(std::uint64_t, p, 0x4);
        size = GB_FIELD(float, p, 0x18);
        color = SatMinus256(x);
        mode = 7;
        type = 4;
        *GB_FIELD(std::int32_t*, owner, 0x8) = 1;
        done = result;
        break;
    }
    case 0xd0:
        if (GB_FIELD(std::int32_t, p, 0x2c) == 2) {
            float x = 255.0f * GB_FIELD(float, p, 0x18);
            pos = GB_FIELD(std::uint64_t, p, 0x4);
            rot = GB_FIELD(float, p, 0x14);
            color = SatMinus256(x);
            flag = static_cast<std::uint8_t>(result);
            mode = 11;
            size = 1.0f;
            type = 3;
            break;
        }
        goto timed;
    case 0xd4: {
        float f18 = GB_FIELD(float, p, 0x18);
        float x = 255.0f * f18;
        rot = 90.0f + GB_FIELD(float, p, 0x14);
        pos = GB_FIELD(std::uint64_t, p, 0x4);
        color = SatMinus256(x);
        mode = 2;
        type = 0;
        size = f18;
        break;
    }
    case 0xd5: {
        std::uint32_t cmp = sub_1407b24f0(GB_FIELD(float, p, 0x18), 0.0f);
        if ((cmp & 0xff0000u) == 0 || (cmp & 0xff00u) != 0) goto timed;
        return cmp >> 16;
    }
    case 0xd8:
        pos = GB_FIELD(std::uint64_t, p, 0x4);
        size = GB_FIELD(float, p, 0x18);
        mode = 8;
        type = 2;
        break;
    default:
        ThrowLogicError(GB_GP(const char, 0x140cb17b8));  // unreachable (bitset): "RenderC plainImage: type not owned"
    }
    {
        if (GB_FIELD(void*, owner, 0x20) == nullptr)
            ThrowRuntimeError(GB_GP(const char, 0x140cb18b8));  // "extra particle camera owner unavailable"
        GB_FIELD(VoidFn, owner, 0x28)(owner + 0x10);
        std::uint8_t unused_out[0x48];
        sub_1407a6670(unused_out, GB_FIELD(void*, owner, 0x0), type, mode, pos, b466::PackFloats(size, size), 1,
                      color, rot, 0, 0, flag, owner + 0x10);
        if (static_cast<std::uint8_t>(done) != 0) {
            *GB_FIELD(std::int32_t*, owner, 0x8) = 2;
            result = done;
        }
        return result;
    }
timed : {
    if (GB_FIELD(void*, owner, 0x20) == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140cb18b8));  // "extra particle camera owner unavailable"
    if (GB_FIELD(void*, owner, 0x140) == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140cb18e0));  // "Particle208/213 active timing owner unavailable"
    GB_FIELD(VoidFn, owner, 0x28)(owner + 0x10);
    if (GB_FIELD(void*, owner, 0x140) == nullptr) sub_140b99cb0();
    using TimeFn = std::uint32_t (*)(void*);
    std::uint32_t t = GB_FIELD(TimeFn, owner, 0x148)(owner + 0x130);
    void* target = GB_FIELD(void*, owner, 0x0);
    float f14 = GB_FIELD(float, p, 0x14);
    std::int32_t m = GB_FIELD(std::int32_t, p, 0x2c);
    std::uint64_t ppos = GB_FIELD(std::uint64_t, p, 0x4);
    if (GB_FIELD(std::uint32_t, p, 0x0) == 0xd0) {
        std::uint32_t frame = ((t / 50u) & 1u) + 1u;
        sub_1407a6de0(target, frame, 0xb, ppos, 0x3f8000003f800000ull, -1, f14, 0, 0, m != 0 ? 1 : 0,
                      owner + 0x10);
    } else {
        float f1c = GB_FIELD(float, p, 0x1c);
        std::int32_t alt = static_cast<std::int32_t>(((t / 300u) & 1u) ^ 1u);
        sub_1407a6de0(target, 6, 0xb, ppos, b466::PackFloats(f1c, f1c), m, f14, 0, alt, 0, owner + 0x10);
    }
    return result;
}
}

// 0x1407b9930: std::_Rb_tree<uint64_t,...>::_M_get_insert_unique_pos(key)
// (node key at +0x20); returns the pair through the hidden result pointer.
void** GetInsertUniquePos_7b9930(void** out, char* tree, std::uint64_t key) {
    char* x = GB_FIELD(char*, tree, 0x10);
    char* y;
    char* j;
    std::uint64_t jkey;
    if (x != nullptr) {
        bool lt;
        for (;;) {
            jkey = GB_FIELD(std::uint64_t, x, 0x20);
            lt = key < jkey;
            char* next = lt ? GB_FIELD(char*, x, 0x10) : GB_FIELD(char*, x, 0x18);
            if (next == nullptr) break;
            x = next;
        }
        y = x;
        j = x;
        if (!lt) goto compare;
    } else {
        x = tree + 0x8;
    }
    // here x is the insertion parent y
    y = x;
    if (y == GB_FIELD(char*, tree, 0x18)) {
        out[1] = y;
        out[0] = nullptr;
        return out;
    }
    j = static_cast<char*>(sub_140aec1b0(y));
    jkey = GB_FIELD(std::uint64_t, j, 0x20);
compare:
    if (jkey < key) {
        out[1] = y;
        out[0] = nullptr;
    } else {
        out[1] = nullptr;
        out[0] = j;
    }
    return out;
}

// 0x1407bb630: tries the std::function at **self (bool(unsigned, float x5,
// int)); falls back to 0x14077bdc0 (result stored in *self[1]).
std::uint64_t TryAdd_7bb630(void** self, std::uint32_t id, float a3, float a4, float a5, float a6,
                            float a7) {
    char* fn = *static_cast<char**>(self[0]);
    if (fn != nullptr && GB_FIELD(void*, fn, 0x10) != nullptr) {
        std::uint32_t p_id = id;
        float p3 = a3, p4 = a4, p5 = a5, p6 = a6, p7 = a7;
        std::int32_t p8 = 0;
        using Inv = std::uint64_t (*)(void*, std::uint32_t*, float*, float*, float*, float*, float*,
                                      std::int32_t*);
        std::uint64_t r = GB_FIELD(Inv, fn, 0x18)(fn, &p_id, &p3, &p4, &p5, &p6, &p7, &p8);
        if (static_cast<std::uint8_t>(r) != 0) return r;
    }
    std::uint64_t* dst = static_cast<std::uint64_t*>(self[1]);
    std::uint64_t r = sub_14077bdc0(self[2], id, a3, a4, a5, a6, a7, 0, self[3], self[4],
                                    *static_cast<void**>(self[5]));
    *dst = r;
    return r;
}

// 0x1407bb790: calls the std::function<void(float, float, std::string)> at
// `fn` with (x, y, std::string(name)).  Throws when it is empty:
// "ParticleSystem::Add composite requires positioned audio owner".
void AddCompositeNamed_7bb790(char* fn, float x, float y, const char* name) {
    if (GB_FIELD(void*, fn, 0x10) == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140cb1cf0));
    LocalString s;
    s.ptr = s.buf;
    std::uint64_t len = strlen(name);
    std::uint64_t cap = len;
    char* d;
    if (len > 0xf) {
        s.ptr = sub_140ad2550(&s, &cap, 0);
        s.cap = cap;
        memcpy(s.ptr, name, len);
        len = cap;
        d = s.ptr;
    } else if (len == 1) {
        s.buf[0] = name[0];
        d = s.buf;
    } else if (len == 0) {
        d = s.buf;
    } else {
        memcpy(s.buf, name, len);
        len = cap;
        d = s.ptr;
    }
    d[len] = 0;
    s.len = len;
    float px = x;
    float py = y;
    {
        StringGuard g{&s};
        if (GB_FIELD(void*, fn, 0x10) == nullptr) sub_140b99cb0();
        using Inv = void (*)(void*, float*, float*, LocalString*);
        GB_FIELD(Inv, fn, 0x18)(fn, &px, &py, &s);
        g.s = nullptr;
    }
    if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.cap + 1);
}

// 0x1407bcb20 / 0x1407bcb50: atexit destructors of two static std::function
// objects (addresses read from 0x140d09470 / 0x140d09480).
void* DestroyStaticFunction_7bcb20() {
    char* fn = GB_G(char*, 0x140d09470);
    Manager m = GB_FIELD(Manager, fn, 0x10);
    if (m != nullptr) return m(fn, fn, 3);
    return reinterpret_cast<void*>(m);
}

void* DestroyStaticFunction_7bcb50() {
    char* fn = GB_G(char*, 0x140d09480);
    Manager m = GB_FIELD(Manager, fn, 0x10);
    if (m != nullptr) return m(fn, fn, 3);
    return reinterpret_cast<void*>(m);
}

namespace {
// _M_manager of an empty (stateless, locally stored) lambda:
// op 0 = __get_type_info, 1 = __get_functor_ptr, 2 = __clone_functor.
inline std::uint32_t EmptyLambdaManager(void** dst, void** src, std::int32_t op, const void* ti) {
    if (op == 0) {
        *dst = const_cast<void*>(ti);
    } else if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        *dst = *src;
    }
    return 0;
}
}  // namespace

// AddCompositeSigned(...)::{lambda()#1}::operator()::{lambda()#1}
std::uint32_t AddCompositeSignedLambda_Manager(void** d, void** s, std::int32_t op) {
    return EmptyLambdaManager(d, s, op, GB_GP(char, 0x140cb3780));
}
// AddCompositeLegacy(...)::{lambda()#1}::operator()::{lambda()#1}
std::uint32_t AddCompositeLegacyLambda_Manager(void** d, void** s, std::int32_t op) {
    return EmptyLambdaManager(d, s, op, GB_GP(char, 0x140cb3770));
}
// ParticleOwnerBinding::ParticleOwnerBinding(...)::{lambda()#1}
std::uint32_t OwnerBindingVoid1_Manager(void** d, void** s, std::int32_t op) {
    return EmptyLambdaManager(d, s, op, GB_GP(char, 0x140cb3750));
}
// ...::{lambda(float)#1}
std::uint32_t OwnerBindingFloat1_Manager(void** d, void** s, std::int32_t op) {
    return EmptyLambdaManager(d, s, op, GB_GP(char, 0x140cb3740));
}
// ...::{lambda()#2}
std::uint32_t OwnerBindingVoid2_Manager(void** d, void** s, std::int32_t op) {
    return EmptyLambdaManager(d, s, op, GB_GP(char, 0x140cb3730));
}
// ...::{lambda()#3}
std::uint32_t OwnerBindingVoid3_Manager(void** d, void** s, std::int32_t op) {
    return EmptyLambdaManager(d, s, op, GB_GP(char, 0x140cb3720));
}
// ...::{lambda(std::string const&)#1}
std::uint32_t OwnerBindingString1_Manager(void** d, void** s, std::int32_t op) {
    return EmptyLambdaManager(d, s, op, GB_GP(char, 0x140cb3710));
}
// ...::{lambda(std::string const&)#2}
std::uint32_t OwnerBindingString2_Manager(void** d, void** s, std::int32_t op) {
    return EmptyLambdaManager(d, s, op, GB_GP(char, 0x140cb3700));
}
// ...::{lambda(unsigned long long, bool)#1}
std::uint32_t OwnerBindingU64Bool1_Manager(void** d, void** s, std::int32_t op) {
    return EmptyLambdaManager(d, s, op, GB_GP(char, 0x140cb36f0));
}
// ...::{lambda(unsigned long long, int, int)#1}
std::uint32_t OwnerBindingU64IntInt1_Manager(void** d, void** s, std::int32_t op) {
    return EmptyLambdaManager(d, s, op, GB_GP(char, 0x140cb36e0));
}
// ...::{lambda(char const*)#1}
std::uint32_t OwnerBindingCStr1_Manager(void** d, void** s, std::int32_t op) {
    return EmptyLambdaManager(d, s, op, GB_GP(char, 0x140cb36d0));
}
// ...::{lambda()#4}
std::uint32_t OwnerBindingVoid4_Manager(void** d, void** s, std::int32_t op) {
    return EmptyLambdaManager(d, s, op, GB_GP(char, 0x140cb36c0));
}
// ...::{lambda(gt::WorldTileData&, int, gt::WorldData&, bool)#1}
std::uint32_t OwnerBindingTile1_Manager(void** d, void** s, std::int32_t op) {
    return EmptyLambdaManager(d, s, op, GB_GP(char, 0x140cb3760));
}

// 0x1407bcec0: returns the counter at +0x1a8 and post-increments it.
std::uint32_t NextCounter_7bcec0(char* self) {
    std::uint32_t v = GB_FIELD(std::uint32_t, self, 0x1a8);
    GB_FIELD(std::uint32_t, self, 0x1a8) = v + 1;
    return v;
}

// 0x1407bced0 / 0x1407bcf70: single `ret` stubs - not convertible (entry too
// small to patch, see manifest).

// 0x1407bcee0: random number: the std::function<uint64_t()> at +0x128 when
// set, otherwise the drand48-style LCG at *(0x140d04bc0) (bits 17..47).
std::uint64_t NextRandom_7bcee0(char* self) {
    if (GB_FIELD(void*, self, 0x138) != nullptr) {
        using Fn = std::uint64_t (*)(void*);
        return GB_FIELD(Fn, self, 0x140)(self + 0x128);
    }
    std::uint64_t* state = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t v = (*state * 0x5deece66dull + 0xb) & 0xffffffffffffull;
    *state = v;
    return v >> 17;
}

// 0x1407bcf30: address of the field at +0x148 when it is non-null, else null.
char* FieldIfSet_7bcf30(char* self) {
    char* v = GB_FIELD(char*, self, 0x148);
    return v != nullptr ? self + 0x148 : v;
}

// 0x1407bcf50: length of a packed (x, y) float pair passed by value.
float PackedVectorLength_7bcf50(void* /*unused*/, std::uint64_t packed) {
    std::uint32_t ux = static_cast<std::uint32_t>(packed);
    std::uint32_t uy = static_cast<std::uint32_t>(packed >> 32);
    float x, y;
    __builtin_memcpy(&x, &ux, 4);
    __builtin_memcpy(&y, &uy, 4);
    return __builtin_sqrtf(x * x + y * y);
}

// 0x1407bcf80: lambda manager, typeinfo pointer read from 0x140d07880.
std::uint32_t RefTypeinfoLambda_Manager(void** d, void** s, std::int32_t op) {
    return EmptyLambdaManager(d, s, op, GB_G(void*, 0x140d07880));
}
// 0x1407bcfc0: gt::OptionsSkinColors(SkinColorServices const&)::{lambda(unsigned)#1}
std::uint32_t OptionsSkinColorsLambda_Manager(void** d, void** s, std::int32_t op) {
    return EmptyLambdaManager(d, s, op, GB_GP(char, 0x140cb36b0));
}

// 0x1407bd000 / 0x1407bd030: invoke the std::function at (*self)+0x40.
// 0x1407bd060: invoke the std::function at (*self)+0x08.  (Tail calls; the
// result register is the callee's.)
std::uint64_t InvokeAt40_7bd000(char** self) {
    char* o = *self;
    if (GB_FIELD(void*, o, 0x50) == nullptr) sub_140b99cb0();
    using Fn = std::uint64_t (*)(void*);
    return GB_FIELD(Fn, o, 0x58)(o + 0x40);
}
std::uint64_t InvokeAt40_7bd030(char** self) {
    char* o = *self;
    if (GB_FIELD(void*, o, 0x50) == nullptr) sub_140b99cb0();
    using Fn = std::uint64_t (*)(void*);
    return GB_FIELD(Fn, o, 0x58)(o + 0x40);
}
std::uint64_t InvokeAt08_7bd060(char** self) {
    char* o = *self;
    if (GB_FIELD(void*, o, 0x18) == nullptr) sub_140b99cb0();
    using Fn = std::uint64_t (*)(void*);
    return GB_FIELD(Fn, o, 0x20)(o + 0x8);
}

}  // namespace gt::world

GB_HOOK(0x1407b56e0, gt::world::AddCompositeKind_7b56e0)
GB_HOOK(0x1407b60e0, gt::world::AssignGlobalFunction_7b60e0)
GB_HOOK(0x1407b6160, gt::world::InitParticleKind_7b6160)
GB_HOOK(0x1407b7410, gt::world::ParticleDescriptor_7b7410)
GB_HOOK(0x1407b83d0, gt::world::InitParticleKindB_7b83d0)
GB_HOOK(0x1407b8af0, gt::world::PlainImageDescriptor_7b8af0)
GB_HOOK(0x1407b90a0, gt::world::DrawExtraParticle_7b90a0)
GB_HOOK(0x1407b9930, gt::world::GetInsertUniquePos_7b9930)
GB_HOOK(0x1407bb630, gt::world::TryAdd_7bb630)
GB_HOOK(0x1407bb790, gt::world::AddCompositeNamed_7bb790)
GB_HOOK(0x1407bcb20, gt::world::DestroyStaticFunction_7bcb20)
GB_HOOK(0x1407bcb50, gt::world::DestroyStaticFunction_7bcb50)
GB_HOOK(0x1407bcb80, gt::world::AddCompositeSignedLambda_Manager)
GB_HOOK(0x1407bcbc0, gt::world::AddCompositeLegacyLambda_Manager)
GB_HOOK(0x1407bcc00, gt::world::OwnerBindingVoid1_Manager)
GB_HOOK(0x1407bcc40, gt::world::OwnerBindingFloat1_Manager)
GB_HOOK(0x1407bcc80, gt::world::OwnerBindingVoid2_Manager)
GB_HOOK(0x1407bccc0, gt::world::OwnerBindingVoid3_Manager)
GB_HOOK(0x1407bcd00, gt::world::OwnerBindingString1_Manager)
GB_HOOK(0x1407bcd40, gt::world::OwnerBindingString2_Manager)
GB_HOOK(0x1407bcd80, gt::world::OwnerBindingU64Bool1_Manager)
GB_HOOK(0x1407bcdc0, gt::world::OwnerBindingU64IntInt1_Manager)
GB_HOOK(0x1407bce00, gt::world::OwnerBindingCStr1_Manager)
GB_HOOK(0x1407bce40, gt::world::OwnerBindingVoid4_Manager)
GB_HOOK(0x1407bce80, gt::world::OwnerBindingTile1_Manager)
GB_HOOK(0x1407bcec0, gt::world::NextCounter_7bcec0)
GB_HOOK(0x1407bcee0, gt::world::NextRandom_7bcee0)
GB_HOOK(0x1407bcf30, gt::world::FieldIfSet_7bcf30)
GB_HOOK(0x1407bcf50, gt::world::PackedVectorLength_7bcf50)
GB_HOOK(0x1407bcf80, gt::world::RefTypeinfoLambda_Manager)
GB_HOOK(0x1407bcfc0, gt::world::OptionsSkinColorsLambda_Manager)
GB_HOOK(0x1407bd000, gt::world::InvokeAt40_7bd000)
GB_HOOK(0x1407bd030, gt::world::InvokeAt40_7bd030)
GB_HOOK(0x1407bd060, gt::world::InvokeAt08_7bd060)
