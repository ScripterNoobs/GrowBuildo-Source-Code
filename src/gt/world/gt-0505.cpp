// Batch gt-0505 (index 504): 0x140876910 .. 0x1408811e8.
//
// Most functions here operate on the client pet-battle / hand-spot storage
// object ("ClientPetBattleStorage", RTTI of the std::function lambdas below).
// The storage keeps its field block either in itself or, when the pointer at
// +0x1200 is non-null, in that redirect block. Fields are read and written one
// byte at a time (unaligned little-endian 32-bit words); every byte store
// re-reads the redirect pointer, exactly like the original. 0x1407ca770 /
// 0x1407ca810 are the bounds-checked out-of-line load/store helpers
// ("Hand-spot field bounds", limit 0x11fc).
//
// Converted here: the small lambdas / std::function managers and invokers,
// the angle/approach helpers and 0x140879bf0. The large functions of the batch
// are listed as skipped in work/manifest/batch_504.json.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// field helpers of the storage (see header comment)
std::uint32_t sub_1407ca770(void* storage, std::uint32_t off);
void sub_1407ca810(void* storage, std::uint32_t off, std::uint32_t bits);
// approach an angle (degrees, wraps at 360) towards target by at most step
void sub_1405c0f30(float* value, float target, float step);
float sub_1407a5d20(std::int32_t divisor, std::uint64_t value);
void sub_140876740(void* storage);
void* sub_14087ec40(void* result, std::int32_t a2, std::uint64_t a3, void* a4, void* a5);

// runtime (original instances)
void* sub_140af2120(std::size_t size);                                      // __cxa_allocate_exception
void sub_140af2410(void* ex);                                               // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140ac6080(void* self, const char* what);                           // std::runtime_error(const char*)
void sub_140ac60b0(void* self, void* what);                                 // std::runtime_error(const std::string&)
void sub_140ac61e0(void* self);                                             // std::runtime_error::~runtime_error
[[noreturn]] void sub_140b99cb0();                                          // std::__throw_bad_function_call
void* sub_140af2030(std::size_t size);                                      // operator new
void sub_140af1ff0(void* p, std::size_t size);                              // operator delete(void*, size_t)
void sub_140075c40(void* str, const char* s, void* alloc);                  // std::string(const char*, const alloc&)
void* sub_140ad0ee0(void* str, const char* s);                              // std::string::append(const char*)
void sub_140ad27c0(void* str, void* from);                                  // std::string(std::string&&)
void sub_140acf650(void* str);                                              // std::string::~string
}

namespace gt::world {
inline namespace detail {

using u8 = std::uint8_t;
using u32 = std::uint32_t;

// storage field block: redirect at +0x1200, else the object itself
inline u8* Fields(u8* s) {
    u8* p = *reinterpret_cast<u8**>(s + 0x1200);
    return p ? p : s;
}

inline u32 LoadBits(u8* s, u32 off) {
    u8* b = Fields(s);
    return static_cast<u32>(b[off]) | (static_cast<u32>(b[static_cast<u32>(off + 1)]) << 8) |
           (static_cast<u32>(b[static_cast<u32>(off + 2)]) << 16) |
           (static_cast<u32>(b[static_cast<u32>(off + 3)]) << 24);
}

inline void StoreBits(u8* s, u32 off, u32 v) {
    Fields(s)[off] = static_cast<u8>(v);
    Fields(s)[static_cast<u32>(off + 1)] = static_cast<u8>(v >> 8);
    Fields(s)[static_cast<u32>(off + 2)] = static_cast<u8>(v >> 16);
    Fields(s)[static_cast<u32>(off + 3)] = static_cast<u8>(v >> 24);
}

inline float F(u32 bits) { return __builtin_bit_cast(float, bits); }
inline u32 B(float f) { return __builtin_bit_cast(u32, f); }
inline float LoadF(u8* s, u32 off) { return F(LoadBits(s, off)); }
inline void StoreF(u8* s, u32 off, float v) { StoreBits(s, off, B(v)); }

inline float MinSS(float a, float b) { return a < b ? a : b; }  // minss a,b
inline float MaxSS(float a, float b) { return a > b ? a : b; }  // maxss a,b

// approach towards target with wrap at 360 (shared by 0x140879760/0x14087dc00)
inline float ApproachAngle(float cur, float target, float maxStep) {
    float d = __builtin_fabsf(target - cur);
    float step = MinSS(d, maxStep);
    if (180.0f > d) {
        if (target > cur)
            cur = cur + step;
        else
            cur = cur - step;
    } else if (cur > target) {
        cur = cur + step;
        while (cur >= 360.0f) cur = cur - 360.0f;
    } else {
        cur = cur - step;
        if (0.0f > cur) cur = cur + 360.0f;
    }
    return cur;
}

// approach target without wrap (0x14087dd50, 0x1408798a0, 0x140879bf0)
inline float ApproachLinear(float cur, float target, float step) {
    if (cur > target) return MaxSS(target, cur - step);
    return MinSS(target, step + cur);
}

struct ExceptionGuard {  // landing pad: __cxa_free_exception, resume
    void* ex;
    ~ExceptionGuard() {
        if (ex) sub_140af2410(ex);
    }
};

struct StringDtor {  // landing pad / normal path: std::string::~string
    void* s;
    ~StringDtor() { sub_140acf650(s); }
};

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* ex = sub_140af2120(16);
    {
        ExceptionGuard g{ex};
        sub_140ac6080(ex, what);
        g.ex = nullptr;
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

// throw std::runtime_error("Original ClientPetBattle::Init " + name + suffix)
[[noreturn]] void ThrowInitUnavailable(const char* name, const char* suffix) {
    void* ex = sub_140af2120(16);
    {
        ExceptionGuard g{ex};
        {
            char alloc;
            alignas(8) u8 s80[32];
            alignas(8) u8 s60[32];
            alignas(8) u8 s40[32];
            sub_140075c40(s80, GB_GP(const char, 0x140cc70c0), &alloc);
            StringDtor d80{s80};
            sub_140ad27c0(s60, sub_140ad0ee0(s80, name));
            StringDtor d60{s60};
            sub_140ad27c0(s40, sub_140ad0ee0(s60, suffix));
            StringDtor d40{s40};
            sub_140ac60b0(ex, s40);
        }
        g.ex = nullptr;
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

}  // namespace detail

// lambda: move the two packed angles at +0xe54/+0xe58 towards the targets
void sub_140877210(u8** self, float targetE54, float targetE58, float dt) {
    u32 tmp = LoadBits(*self, 0xe54);
    float step = LoadF(*self, 0xea8) * dt;
    sub_1405c0f30(reinterpret_cast<float*>(&tmp), targetE54, step);
    StoreBits(*self, 0xe54, tmp);
    tmp = LoadBits(*self, 0xe58);
    step = LoadF(*self, 0xea8) * dt;
    sub_1405c0f30(reinterpret_cast<float*>(&tmp), targetE58, step);
    StoreBits(*self, 0xe58, tmp);
}

// lambda: angle at storage offset `off` approaches target (wrap at 360)
void sub_140879760(u8** self, u32 off, float target, float maxStep) {
    u8* s = *self;
    float cur = LoadF(s, off);
    StoreF(s, off, ApproachAngle(cur, target, maxStep));
}

// lambda: +0xe44 -> +0xe48 and +0xe4c -> +0xe50 at rate(+0xea8) * dt
void sub_1408798a0(u8** self, float dt) {
    u8* s = *self;
    float rate = LoadF(s, 0xea8) * dt;
    float tgt = LoadF(s, 0xe48);
    float cur = LoadF(s, 0xe44);
    StoreF(s, 0xe44, ApproachLinear(cur, tgt, rate));
    s = *self;
    rate = dt * LoadF(s, 0xea8);
    tgt = LoadF(s, 0xe50);
    cur = LoadF(s, 0xe4c);
    StoreF(s, 0xe4c, ApproachLinear(cur, tgt, rate));
}

// lambda: +0xe2c += +0xea8
void sub_140879b10(u8** self) {
    u8* s = *self;
    float v = LoadF(s, 0xe2c) + LoadF(s, 0xea8);
    StoreF(s, 0xe2c, v);
}

void sub_140879bf0(u8* s, u8 flag) {
    if (__builtin_fabsf(F(sub_1407ca770(s, 0xde4))) > 10.0f ||
        __builtin_fabsf(F(sub_1407ca770(s, 0xde8))) > 10.0f) {
        sub_140876740(s);
        return;
    }
    u32 rate = sub_1407ca770(s, 0xea8);
    u32 v = sub_1407ca770(s, 0xe2c);
    sub_1407ca810(s, 0xe2c, B(F(v) + F(rate)));
    Fields(s)[0xe60] = flag == 0 ? 17 : 8;

    float step = F(sub_1407ca770(s, 0xea8)) * 100.0f;
    u32 tmp = sub_1407ca770(s, 0xe58);
    sub_1405c0f30(reinterpret_cast<float*>(&tmp), 0.0f, step);
    sub_1407ca810(s, 0xe58, tmp);

    step = F(sub_1407ca770(s, 0xea8)) * 300.0f;
    float target = flag != 0 ? 270.0f : 290.0f;
    tmp = sub_1407ca770(s, 0xe54);
    sub_1405c0f30(reinterpret_cast<float*>(&tmp), target, step);
    sub_1407ca810(s, 0xe54, tmp);

    float r = F(sub_1407ca770(s, 0xea8));
    float tgt = F(sub_1407ca770(s, 0xe48));
    float cur = F(sub_1407ca770(s, 0xe44));
    sub_1407ca810(s, 0xe44, B(ApproachLinear(cur, tgt, r)));

    r = F(sub_1407ca770(s, 0xea8));
    tgt = F(sub_1407ca770(s, 0xe50));
    cur = F(sub_1407ca770(s, 0xe4c));
    sub_1407ca810(s, 0xe4c, B(ApproachLinear(cur, tgt, r)));

    if (flag != 0) {
        sub_1407ca810(s, 0xe3c, 0);
        float x = F(sub_1407ca770(s, 0xe2c)) * 1000.0f;
        std::uint64_t ms = 0;
        if (x > 0.0f) {
            ms = 0xffffffffu;
            if (!(x >= 4294967296.0f)) ms = static_cast<std::uint64_t>(static_cast<std::int64_t>(x));
        }
        float f = sub_1407a5d20(500, ms);
        sub_1407ca810(s, 0xe40, B(f));
    } else {
        float x = F(sub_1407ca770(s, 0xe2c)) * 1000.0f;
        std::uint64_t ms = 0;
        if (x > 0.0f) {
            ms = 0xffffffffu;
            if (!(x >= 4294967296.0f)) ms = static_cast<std::uint64_t>(static_cast<std::int64_t>(x));
        }
        float f = sub_1407a5d20(400, ms);
        sub_1407ca810(s, 0xe3c, B(f));
        sub_1407ca810(s, 0xe40, 0);
    }
    if (F(sub_1407ca770(s, 0xe2c)) >= 3.0f) {
        sub_1407ca810(s, 0xe2c, 0);
        Fields(s)[0xe24] = 0;
    }
}

// std::function invoker: forwards to 0x14087ec40 with the two captured pointers
void* sub_140880800(void** functor, void* result, std::int32_t* a3, std::uint64_t* a4) {
    return sub_14087ec40(result, *a3, *a4, functor[1], functor[0]);
}

}  // namespace gt::world

namespace gt::audio {
using gt::world::u8;
using gt::world::u32;
using gt::world::Fields;
using gt::world::LoadBits;
using gt::world::LoadF;
using gt::world::StoreF;
using gt::world::B;
using gt::world::ApproachAngle;
using gt::world::ApproachLinear;
using gt::world::ThrowRuntimeError;

// std::function manager, locally stored 16-byte lambda (no destroy op)
bool sub_14087db40(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        dest[0] = GB_GP(void, 0x140cc7c30);  // typeinfo of the lambda
    } else if (op == 1) {
        dest[0] = src;
    } else if (op == 2) {
        dest[0] = src[0];
        dest[1] = src[1];
    }
    return false;
}

// std::function manager, locally stored 8-byte lambda
bool sub_14087db80(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        dest[0] = GB_GP(void, 0x140cc7c00);
    } else if (op == 1) {
        dest[0] = src;
    } else if (op == 2) {
        dest[0] = src[0];
    }
    return false;
}

// std::function manager, locally stored 8-byte lambda (typeinfo via .refptr)
bool sub_14087dbc0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        dest[0] = GB_G(void*, 0x140d07a20);
    } else if (op == 1) {
        dest[0] = src;
    } else if (op == 2) {
        dest[0] = src[0];
    }
    return false;
}

// lambda: angle at `off` approaches target (read through capture 0, write through capture 1)
void sub_14087dc00(u8*** self, u32 off, float target, float maxStep) {
    float cur = LoadF(*self[0], off);
    StoreF(*self[1], off, ApproachAngle(cur, target, maxStep));
}

// lambda: value at `off` approaches target without wrap
void sub_14087dd50(u8*** self, u32 off, float target, float step) {
    float cur = LoadF(*self[0], off);
    StoreF(*self[1], off, ApproachLinear(cur, target, step));
}

// lambda: +0xe68 += dt; when > 0.25 clear byte +0xe24 of capture 2
void sub_14087de20(u8*** self, float dt) {
    float v = dt + LoadF(*self[0], 0xe68);
    StoreF(*self[1], 0xe68, v);
    if (v > 0.25f) Fields(reinterpret_cast<u8*>(self[2]))[0xe24] = 0;
}

// lambda: store angle, then wrap it into [0, 360)
void sub_14087df00(u8*** self, u32 off, float v) {
    StoreF(*self[0], off, v);
    if (v >= 360.0f) {
        do v = v - 360.0f;
        while (v >= 360.0f);
        StoreF(*self[0], off, v);
    } else if (0.0f > v) {
        do v = v + 360.0f;
        while (0.0f > v);
        sub_1407ca810(*self[0], off, B(v));
    }
}

// lambda: the two words at +0xe90/+0xe94 as one 64-bit value
std::uint64_t sub_14087e040(u8*** self) {
    u8* s = *self[0];
    u32 lo = LoadBits(s, 0xe90);
    u32 hi = LoadBits(s, 0xe94);
    return (static_cast<std::uint64_t>(hi) << 32) | lo;
}

// lambda: fill the human-music record with timing data
std::int32_t sub_14087e0c0(u8** self, std::int32_t a2) {
    u8* owner = self[0];
    if (*reinterpret_cast<void**>(owner + 0x140) == nullptr ||
        *reinterpret_cast<void**>(owner + 0x150) == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140cc7040));  // "Dance human music owner unavailable"
    u8* rec = reinterpret_cast<u8* (*)(void*)>(*reinterpret_cast<void**>(owner + 0x148))(owner + 0x130);
    u8* s = *reinterpret_cast<u8**>(self[1]);
    u32 a = LoadBits(s, 0xddc);
    u32 b = LoadBits(s, 0xde0);
    u8* timing = *reinterpret_cast<u8**>(self[0] + 0x150);
    *reinterpret_cast<u32*>(rec + 0x20) = a;
    *reinterpret_cast<u32*>(rec + 0x24) = b;
    *reinterpret_cast<std::int32_t*>(rec + 0x28) = a2;
    if (*reinterpret_cast<void**>(timing + 0x10) == nullptr ||
        *reinterpret_cast<void**>(timing + 0x30) == nullptr ||
        *reinterpret_cast<void**>(timing + 0x50) == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140cc7068));  // "Human music timing owner unavailable"
    reinterpret_cast<void (*)(void*)>(*reinterpret_cast<void**>(timing + 0x18))(timing);
    if (*reinterpret_cast<void**>(timing + 0x30) == nullptr) sub_140b99cb0();
    std::int32_t t =
        reinterpret_cast<std::int32_t (*)(void*)>(*reinterpret_cast<void**>(timing + 0x38))(timing + 0x20);
    if (*reinterpret_cast<void**>(timing + 0x50) == nullptr) sub_140b99cb0();
    std::int32_t r = reinterpret_cast<std::int32_t (*)(void*, std::int32_t*)>(
        *reinterpret_cast<void**>(timing + 0x58))(timing + 0x40, &t);
    r = static_cast<std::int32_t>(static_cast<u32>(r) + 1500u);
    *reinterpret_cast<std::int32_t*>(rec + 0x2c) = r;
    return r;
}

// std::function manager, heap-stored 24-byte lambda
bool sub_14087e240(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        dest[0] = GB_GP(void, 0x140cc7c20);
    } else if (op == 1) {
        dest[0] = src[0];
    } else if (op == 2) {
        std::uint64_t* from = static_cast<std::uint64_t*>(src[0]);
        std::uint64_t* p = static_cast<std::uint64_t*>(sub_140af2030(0x18));
        p[0] = from[0];
        p[1] = from[1];
        p[2] = from[2];
        dest[0] = p;
    } else if (op == 3) {
        if (dest[0] != nullptr) sub_140af1ff0(dest[0], 0x18);
    }
    return false;
}

}  // namespace gt::audio

namespace gt::adventure {
using gt::world::ThrowInitUnavailable;

// ClientPetBattle::Init helper: context pointer must be set
void* sub_14087e9e0(void* context, const char* name) {
    if (context == nullptr)
        ThrowInitUnavailable(name, GB_GP(const char, 0x140cc70e0));  // " context unavailable"
    return context;
}

// ClientPetBattle::Init helper: std::function service must be set (manager at +0x10)
void* sub_14087eb10(void* service, const char* name) {
    if (*reinterpret_cast<void**>(static_cast<std::uint8_t*>(service) + 0x10) == nullptr)
        ThrowInitUnavailable(name, GB_GP(const char, 0x140cc70f5));  // " service unavailable"
    return service;
}

}  // namespace gt::adventure

GB_HOOK(0x140877210, gt::world::sub_140877210)
GB_HOOK(0x140879760, gt::world::sub_140879760)
GB_HOOK(0x1408798a0, gt::world::sub_1408798a0)
GB_HOOK(0x140879b10, gt::world::sub_140879b10)
GB_HOOK(0x140879bf0, gt::world::sub_140879bf0)
GB_HOOK(0x140880800, gt::world::sub_140880800)
GB_HOOK(0x14087db40, gt::audio::sub_14087db40)
GB_HOOK(0x14087db80, gt::audio::sub_14087db80)
GB_HOOK(0x14087dbc0, gt::audio::sub_14087dbc0)
GB_HOOK(0x14087dc00, gt::audio::sub_14087dc00)
GB_HOOK(0x14087dd50, gt::audio::sub_14087dd50)
GB_HOOK(0x14087de20, gt::audio::sub_14087de20)
GB_HOOK(0x14087df00, gt::audio::sub_14087df00)
GB_HOOK(0x14087e040, gt::audio::sub_14087e040)
GB_HOOK(0x14087e0c0, gt::audio::sub_14087e0c0)
GB_HOOK(0x14087e240, gt::audio::sub_14087e240)
GB_HOOK(0x14087e9e0, gt::adventure::sub_14087e9e0)
GB_HOOK(0x14087eb10, gt::adventure::sub_14087eb10)
