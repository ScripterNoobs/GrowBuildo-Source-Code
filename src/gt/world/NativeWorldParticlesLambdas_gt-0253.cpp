// Batch gt-0253 (world / tiles / rendering): std::function managers and
// invokers of the Runtime::Initialize / VerifySDK* / NativeWorldParticles
// lambdas, two unrolled std::_Rb_tree::_M_erase instances and a few
// std::string push_back helpers.
// Translated from text/chunks/1403838b0.asm (lines 7302..8930); Hex-Rays was
// used only as a hint (several bodies had wrong arguments / JUMPOUTs).
//
// Notation: "rt" is the runtime object captured by value (first qword of the
// lambda's _Any_data).  A std::function lives in 0x20 bytes:
//   +0x00 _Any_data[16], +0x10 manager, +0x18 invoker.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* ex);                                         // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);      // __cxa_throw
int sub_140af2500(void* guard);                                       // __cxa_guard_acquire
void sub_140af2630(void* guard);                                      // __cxa_guard_release
void sub_140aa9330(void* self, const char* what);                     // std::out_of_range(const char*)
void sub_140aa9490(void* self);                                       // ~out_of_range
void sub_140aa5ba0(void* self, const char* what);                     // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                       // ~logic_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99cb0();                                    // std::__throw_bad_function_call
void sub_140ad2440(void* dst, const void* src);                       // string::_M_assign
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140ad25d0(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                   std::uint64_t len2);                               // string::_M_mutate
void sub_140acf650(void* str);                                        // string::_M_dispose
void* memcpy(void* dst, const void* src, std::size_t n);

// game
void* sub_140008d50();                                                // GetApp()
void* sub_14030d300();                                                // singleton accessor
void* sub_1407926c0(void* out, void* a, void* b);
std::uint64_t sub_1405c3b10();
void sub_1405c79c0(void* font, void* out, std::uint64_t a, std::uint32_t b, float c);
std::uint64_t sub_1405cbd50(void* font, float a, float b, void* c, float d, std::int32_t e,
                            std::uint64_t f, std::uint64_t g);
std::uint64_t sub_1405d4b90(void* p, std::uint8_t flag);
std::uint64_t sub_140305160(const char* name, void* value);
std::uint32_t sub_14035cbb0(void* obj, std::uint64_t key);
char* sub_14035d420(void* obj, std::uint64_t key);
char* sub_140243b20(void* tree, void* hint, void* key_tuple);         // map<u32,int>::_M_emplace_hint_unique
void sub_1402393d0(void* dst, const void* src);                       // std::function copy ctor
std::uint64_t sub_1403838b0(void* a, void* b);
void sub_1402c43f0(void* p);
void sub_1405c4ed0(std::uint32_t a, float b, float c, float d, float e, float f);
void sub_140088ca0(void* sig, void* variant);                         // Variant onChanged emit
}

namespace gt::world {
namespace {

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}
inline char* At(void* p, std::uintptr_t off) { return static_cast<char*>(p) + off; }

using Manager = std::uint64_t (*)(void*, void*, std::int32_t);

struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20);

struct StrGuard {
    RawString* s;
    ~StrGuard() { sub_140acf650(s); }
};

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa9330(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// Native particle text font table lookup shared by 0x14038cf10 / 0x14038d120.
inline void* ParticleTextFont(std::uint32_t index) {
    char* base = static_cast<char*>(sub_140008d50()) + 0x2c0;
    *GB_G(void**, 0x140d04f40) = base;
    *GB_G(std::int32_t*, 0x140d04df0) = 3;
    using Resolver = void* (*)(std::uint32_t, void*, std::int32_t, void*);
    Resolver fn = *GB_G(Resolver*, 0x140d04f50);
    void* font = nullptr;
    if (fn != nullptr) font = fn(index, base, 3, *GB_G(void**, 0x140d04ea0));
    if (font == nullptr) font = base + static_cast<std::uint64_t>(index) * 0x1a8;
    return font;
}

// Inlined std::string::push_back(c).
inline RawString* PushBack(RawString* s, char c) {
    std::uint64_t len = s->len;
    std::uint64_t cap = (s->ptr == s->buf) ? 15 : s->cap;
    std::uint64_t n = len + 1;
    if (cap < n) sub_140ad25d0(s, len, 0, nullptr, 1);
    s->ptr[len] = c;
    s->ptr[len + 1] = 0;
    s->len = n;
    return s;
}

}  // namespace

// 0x14038c150: manager, Runtime::Initialize()::lambda(unsigned int)#2 (local, 8 bytes).
std::uint64_t FunctionManager_14038c150(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c35898);
        return 0;
    }
    if (op == 1) *dest = src;
    else if (op == 2) *dest = *src;
    return 0;
}

// 0x14038c190: invoker, Runtime::Initialize lambda: counter++ then drand48-style LCG step.
std::uint64_t RuntimeRandom_14038c190(void** data) {
    std::uint64_t* state = GB_G(std::uint64_t*, 0x140d04bc0);
    F<std::int32_t>(*data, 0x7c) += 1;
    std::uint64_t v = (0x5deece66dull * *state + 0xb) & 0xffffffffffffull;
    *state = v;
    return v >> 17;
}

// 0x14038c1d0: manager, Runtime::Initialize()::lambda()#1.
std::uint64_t FunctionManager_14038c1d0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c35888);
        return 0;
    }
    if (op == 1) *dest = src;
    else if (op == 2) *dest = *src;
    return 0;
}

// 0x14038c210: invoker returning the captured qword.
std::uint64_t CapturedValue_14038c210(void** data) { return reinterpret_cast<std::uint64_t>(*data); }

// 0x14038c220: manager, gt::VerifySDKConstructedAvatar()::lambda()#3 (empty functor).
std::uint64_t FunctionManager_14038c220(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c357d0);
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

// 0x14038c250: manager, gt::VerifySDKConstructedAvatar()::lambda()#2.
std::uint64_t FunctionManager_14038c250(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c357e0);
        return 0;
    }
    if (op == 1) *dest = src;
    else if (op == 2) *dest = *src;
    return 0;
}

// 0x14038c290: invoker (unsigned, float): stores the float at rt+0xcd8 and
// forwards to the singleton's vtable slot 0xa0 unless it is the default nullsub.
void Invoker_14038c290(void** data, std::uint32_t* a, float* b) {
    float v = *b;
    std::uint32_t id = *a;
    F<float>(*data, 0xcd8) = v;
    void* obj = sub_14030d300();
    using Fn = void (*)(void*, std::uint32_t, float);
    Fn fn = GB_VCALL(void(void*, std::uint32_t, float), obj, 0xa0);
    if (fn != GB_FNP(void(void*, std::uint32_t, float), 0x14018f810)) fn(obj, id, v);
}

// 0x14038c2f0 / 0x14038c300: sized delete of a 0xa8-byte object.
void Delete_a8_14038c2f0(void* p) { sub_140af1ff0(p, 0xa8); }
void Delete_a8_14038c300(void* p) { sub_140af1ff0(p, 0xa8); }

// 0x14038c310: std::_Rb_tree<K, pair<const K, std::function<...>>>::_M_erase
// (node 0x48, std::function at +0x28).  The binary unrolls the recursion.
void RbTreeEraseFunctions_14038c310(void* x) {
    while (x != nullptr) {
        RbTreeEraseFunctions_14038c310(F<void*>(x, 0x18));
        Manager m = F<Manager>(x, 0x38);
        void* left = F<void*>(x, 0x10);
        if (m != nullptr) m(At(x, 0x28), At(x, 0x28), 3);
        sub_140af1ff0(x, 0x48);
        x = left;
    }
}

// 0x14038c5f0: std::_Rb_tree<K, pair<const K, std::string*>>::_M_erase
// (node 0x30, owning std::string* at +0x28).
void RbTreeEraseStrings_14038c5f0(void* x) {
    while (x != nullptr) {
        RbTreeEraseStrings_14038c5f0(F<void*>(x, 0x18));
        RawString* s = F<RawString*>(x, 0x28);
        void* left = F<void*>(x, 0x10);
        if (s != nullptr) {
            if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
            sub_140af1ff0(s, 0x20);
        }
        sub_140af1ff0(x, 0x30);
        x = left;
    }
}

// 0x14038c990: invoker, std::array<T*, 20>::at(index).
void* ArrayAt20_14038c990(void*** data, std::uint32_t* index) {
    std::uint64_t i = *index;
    void** arr = *data;
    if (i > 0x13) sub_140b99ad0(GB_GP(const char, 0x140c33920), i, 0x14ull);
    return arr[i];
}

// 0x14038c9c0: invoker: rt+0xd08 = flag, rt+0xd40 = 0, rt+0xd04 = arg+0x140.
void* Invoker_14038c9c0(void** data, void* obj, std::uint8_t* flag) {
    char* rt = static_cast<char*>(*data);
    F<std::uint8_t>(rt, 0xd08) = *flag;
    std::int32_t v = F<std::int32_t>(obj, 0x140);
    F<std::uint64_t>(rt, 0xd40) = 0;
    F<std::int32_t>(rt, 0xd04) = v;
    return rt;
}

// 0x14038c9f0: invoker (const std::string&, int, int, int, int).
std::uint32_t Invoker_14038c9f0(void** data, RawString* str, std::int32_t* a3, std::int32_t* a4,
                                std::int32_t* a5, std::int32_t* a6) {
    std::int32_t v4 = *a4;
    std::int32_t v3 = *a3;
    std::int32_t v6 = *a6;
    char* rt = static_cast<char*>(*data);
    std::int32_t v5 = *a5;
    F<std::int32_t>(rt, 0xcd0) += 1;
    sub_140ad2440(rt + 0xce0, str);
    void* obj = sub_14030d300();
    using Fn = std::int32_t (*)(void*, RawString*, std::int32_t, std::int32_t, std::int32_t,
                                std::int32_t);
    Fn fn = GB_VCALL(std::int32_t(void*, RawString*, std::int32_t, std::int32_t, std::int32_t,
                                  std::int32_t),
                     obj, 0x20);

    // Inlined std::string copy constructor (copies len + 1 bytes).
    RawString local;
    local.ptr = local.buf;
    std::uint64_t len = str->len;
    const char* src = str->ptr;
    char* dst = local.buf;
    if (len > 15) {
        dst = sub_140ad2550(&local, &len, 0);
        local.ptr = dst;
        local.cap = len;
    }
    if (len != 0) {
        memcpy(dst, src, len + 1);
    } else {
        *dst = *src;
    }
    local.len = len;
    StrGuard g{&local};

    std::int32_t r = 0;
    if (fn != GB_FNP(std::int32_t(void*, RawString*, std::int32_t, std::int32_t, std::int32_t,
                                  std::int32_t),
                     0x1405c0240)) {
        r = fn(obj, &local, v3 != 0, v4 != 0, v5 != 0, v6 != 0);
    }
    F<std::int32_t>(*data, 0xcd4) = r;
    g.s = nullptr;
    if (local.ptr != local.buf) {
        sub_140af1ff0(local.ptr, local.cap + 1);
        return static_cast<std::uint32_t>(F<std::int32_t>(*data, 0xcd4));
    }
    return static_cast<std::uint32_t>(r);
}

// 0x14038cba0: invoker (unsigned, float) -> rt std::function at +0xab0.
std::uint64_t Invoker_14038cba0(void** data, std::uint32_t* a, float* b) {
    float v = *b;
    std::uint32_t id = *a;
    char* rt = static_cast<char*>(*data);
    F<float>(rt, 0xcd8) = v;
    std::uint32_t arg_id = id;
    float arg_v = v;
    if (F<void*>(rt, 0xac0) == nullptr) sub_140b99cb0();
    using Inv = std::uint64_t (*)(void*, std::uint32_t*, float*);
    return F<Inv>(rt, 0xac8)(rt + 0xab0, &arg_id, &arg_v);
}

// 0x14038cbf0: invoker: rt std::function<float(std::string)> at +0x740 called with "sfx_vol".
float SfxVolume_14038cbf0(void** data) {
    char* rt = static_cast<char*>(*data);
    RawString s;
    s.ptr = s.buf;
    std::memcpy(s.buf, "sfx_vol", 8);
    s.len = 7;
    StrGuard g{&s};
    if (F<void*>(rt, 0x750) == nullptr) sub_140b99cb0();
    using Inv = float (*)(void*, RawString*);
    float r = F<Inv>(rt, 0x758)(rt + 0x740, &s);
    g.s = nullptr;
    if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.cap + 1);
    return r;
}

// 0x14038cc90: invoker: calls rt std::function at +0x720, returns rt+0xbf8.
char* Invoker_14038cc90(void** data) {
    char* rt = static_cast<char*>(*data);
    if (F<void*>(rt, 0x730) == nullptr) sub_140b99cb0();
    using Inv = void* (*)(void*);
    F<Inv>(rt, 0x738)(rt + 0x720);
    return static_cast<char*>(*data) + 0xbf8;
}

// 0x14038ccd0: invoker: std::function at offset 0 of *(rt+0x708), called (arg, false).
std::uint32_t Invoker_14038ccd0(void** data, void* arg) {
    char* fnobj = F<char*>(*data, 0x708);
    std::uint8_t flag = 0;
    if (F<void*>(fnobj, 0x10) == nullptr) sub_140b99cb0();
    using Inv = std::uint32_t (*)(void*, void*, std::uint8_t*);
    return F<Inv>(fnobj, 0x18)(fnobj, arg, &flag);
}

// 0x14038cd10: invoker: rt+0xa28 = App+0xe59c, rt+0xa50 = 4 floats from the
// rt std::function at +0x720 (elements 0, 1, 6, 7: shufps 0xe4); returns rt+0xa28.
char* Invoker_14038cd10(void** data) {
    char* rt = static_cast<char*>(*data);
    F<std::int32_t>(rt, 0xa28) = F<std::int32_t>(sub_140008d50(), 0xe59c);
    if (F<void*>(rt, 0x730) == nullptr) sub_140b99cb0();
    using Inv = std::uint32_t* (*)(void*);
    std::uint32_t* v = F<Inv>(rt, 0x738)(rt + 0x720);
    std::uint32_t q[4] = {v[0], v[1], v[6], v[7]};
    std::memcpy(rt + 0xa50, q, 16);
    return rt + 0xa28;
}

// 0x14038cd70: invoker forwarding a pointer-sized argument to the captured std::function*.
std::uint64_t Invoker_14038cd70(void** data, void* arg) {
    char* fnobj = static_cast<char*>(*data);
    void* local = arg;
    if (F<void*>(fnobj, 0x10) == nullptr) sub_140b99cb0();
    using Inv = std::uint64_t (*)(void*, void**);
    return F<Inv>(fnobj, 0x18)(fnobj, &local);
}

// 0x14038cda0: invoker returning a struct: sub_1407926c0(out, a4, a3 + 0x10).
void* Invoker_14038cda0(void* out, void* data, char* a3, void* a4) {
    (void)data;
    sub_1407926c0(out, a4, a3 + 0x10);
    return out;
}

// 0x14038cdc0: invoker returning a struct; refreshes fields of *(rt+0x708) first.
void* Invoker_14038cdc0(void* out, void** data, void* arg) {
    char* obj = F<char*>(*data, 0x708);
    F<std::int32_t>(obj, 0x1a8) = F<std::int32_t>(sub_140008d50(), 0x1cc);
    F<std::uint8_t>(obj, 0x146) = F<std::uint8_t>(sub_140008d50(), 0xe570);
    F<std::int32_t>(obj, 0x138) = F<std::int32_t>(sub_140008d50(), 0xe598);
    F<std::uint8_t>(obj, 0x145) = F<std::uint8_t>(sub_14030d300(), 0x90);
    sub_1407926c0(out, arg, obj + 0x140);
    return out;
}

// 0x14038ce40: manager, gt::VerifySDKAvatarSetup()::lambda(VariantList*)#1 (heap, 24 bytes).
std::uint64_t FunctionManager_14038ce40(void** dest, void** src, std::int32_t op) {
    switch (op) {
    case 0:
        *dest = GB_GP(void, 0x140c35950);
        return 0;
    case 1:
        *dest = *src;
        break;
    case 2: {
        void* from = *src;
        void* p = sub_140af2030(0x18);
        std::memcpy(p, from, 0x18);
        *dest = p;
        break;
    }
    case 3:
        if (*dest != nullptr) sub_140af1ff0(*dest, 0x18);
        break;
    default:
        break;
    }
    return 0;
}

// 0x14038ced0: invoker: large screen check.
bool Invoker_14038ced0() {
    if (*GB_G(std::int32_t*, 0x140d099a0) > 0x3ff)
        return static_cast<std::int32_t>(sub_1405c3b10()) <= 0x111;
    if (*GB_G(std::int32_t*, 0x140d099b0) > 0x3ff)
        return static_cast<std::int32_t>(sub_1405c3b10()) <= 0x111;
    return false;
}

struct Vec2f {
    float x, y;
};
static_assert(sizeof(Vec2f) == 8);

// 0x14038cf10: invoker (font index, text, float) -> measured size (x1-x0, y1-y0).
Vec2f Invoker_14038cf10(void** data, std::uint32_t* index, void* text, float* scale) {
    std::uint32_t i = *index;
    float s = *scale;
    F<std::int32_t>(*data, 0xda4) += 1;
    if (i > 2) ThrowOutOfRange(GB_GP(const char, 0x140c33958));
    void* font = ParticleTextFont(i);
    float r[4];
    sub_1405c79c0(font, r, F<std::uint64_t>(text, 0), F<std::uint32_t>(text, 8), s);
    Vec2f out;
    out.x = r[2] - r[0];
    out.y = r[3] - r[1];
    return out;
}

// 0x14038d020: invoker: game icon sheet cell size (map<u32, Sheet*> at *(rt+0x708)+0x388).
std::int32_t Invoker_14038d020(void** data, std::uint64_t* id, std::int32_t* cols,
                               std::int32_t* rows) {
    std::uint64_t key64 = *id;
    if (key64 != 0) {
        char* owner = F<char*>(*data, 0x708);
        char* x = F<char*>(owner, 0x390);
        if (x != nullptr) {
            std::uint32_t key = static_cast<std::uint32_t>(key64);
            char* header = owner + 0x388;
            char* y = header;
            while (x != nullptr) {
                if (F<std::uint32_t>(x, 0x20) < key) {
                    x = F<char*>(x, 0x18);
                } else {
                    y = x;
                    x = F<char*>(x, 0x10);
                }
            }
            if (y != header && !(key < F<std::uint32_t>(y, 0x20))) {
                std::int32_t r = *rows;
                std::int32_t c = *cols;
                char* sheet = F<char*>(y, 0x28);
                if (sheet != nullptr) {
                    std::int32_t total = F<std::int32_t>(sheet, 0x24);
                    float fv[2] = {static_cast<float>(c), static_cast<float>(r)};
                    std::memcpy(sheet + 0x7c, fv, 8);
                    F<std::int32_t>(sheet, 0x74) = total / c;
                    std::int32_t q = total / r;
                    F<std::int32_t>(sheet, 0x78) = q;
                    return q;
                }
            }
        }
    }
    ThrowOutOfRange(GB_GP(const char, 0x140c33988));
}

// 0x14038d120: invoker: draw particle text with font index.
std::uint64_t Invoker_14038d120(void** data, std::uint32_t* index, float* a3, float* a4, void* a5,
                                float* a6, std::int32_t* a7) {
    std::uint32_t i = *index;
    float x = *a3;
    float y = *a4;
    std::int32_t v7 = *a7;
    float v6 = *a6;
    F<std::int32_t>(*data, 0xda0) += 1;
    if (i > 2) ThrowOutOfRange(GB_GP(const char, 0x140c33958));
    void* font = ParticleTextFont(i);
    return sub_1405cbd50(font, x, y, a5, v6, v7, 0, 0);
}

// 0x14038d280: invoker (float) -> rt std::function at +0x6c8.
std::uint64_t Invoker_14038d280(void** data, float* v) {
    char* rt = static_cast<char*>(*data);
    float local = *v;
    if (F<void*>(rt, 0x6d8) == nullptr) ThrowLogicError(GB_GP(const char, 0x140c339b8));
    using Inv = std::uint64_t (*)(void*, float*);
    return F<Inv>(rt, 0x6e0)(rt + 0x6c8, &local);
}

// 0x14038d300: invoker () -> rt std::function at +0x6e8 (tail call).
std::uint64_t Invoker_14038d300(void** data) {
    char* rt = static_cast<char*>(*data);
    if (F<void*>(rt, 0x6f8) == nullptr) ThrowLogicError(GB_GP(const char, 0x140c339f8));
    using Inv = std::uint64_t (*)(void*);
    return F<Inv>(rt, 0x700)(rt + 0x6e8);
}

// 0x14038d370: invoker (id, bool): looks the id up in map<u32, T*> at
// *(rt+0x708)+0x388 and forwards the entry (or null) to sub_1405d4b90.
std::uint64_t Invoker_14038d370(void** data, std::uint64_t* id, std::uint8_t* flag) {
    std::uint64_t key64 = *id;
    if (key64 == 0) return key64;
    std::uint32_t key = static_cast<std::uint32_t>(key64);
    std::uint8_t f = *flag;
    char* owner = F<char*>(*data, 0x708);
    char* x = F<char*>(owner, 0x390);
    void* value = nullptr;
    if (x != nullptr) {
        char* header = owner + 0x388;
        char* y = header;
        while (x != nullptr) {
            if (F<std::uint32_t>(x, 0x20) < key) {
                x = F<char*>(x, 0x18);
            } else {
                y = x;
                x = F<char*>(x, 0x10);
            }
        }
        if (y != header && !(key < F<std::uint32_t>(y, 0x20))) value = F<void*>(y, 0x28);
    }
    return sub_1405d4b90(value, f);
}

// 0x14038d400: invoker: sub_140305160(<name at 0x140c33a67>, *arg).
std::uint64_t Invoker_14038d400(void* data, void** arg) {
    (void)data;
    return sub_140305160(GB_GP(const char, 0x140c33a67), *arg);
}

// 0x14038d410: invoker (const Event&): bookkeeping on the runtime, optional
// observer at rt+0xd48, then forwards a copy to the captured std::function.
std::uint64_t Invoker_14038d410(void*** data, const std::uint64_t* ev) {
    void** cap = *data;  // [0] rt, [1..4] std::function
    std::uint64_t local[8];
    std::memcpy(local, ev, 64);
    std::uint64_t key = local[0];
    if ((key >> 32) != 0) {
        key = sub_14035cbb0(F<void*>(cap[0], 0x708), key);
        local[0] = key;
    }
    char* rt = static_cast<char*>(cap[0]);
    char* x = F<char*>(rt, 0xd78);
    char* found = nullptr;
    if (x != nullptr) {
        char* header = rt + 0xd70;
        char* y = header;
        while (x != nullptr) {
            if (F<std::uint64_t>(x, 0x20) < key) {
                x = F<char*>(x, 0x18);
            } else {
                y = x;
                x = F<char*>(x, 0x10);
            }
        }
        if (y != header && !(key < F<std::uint64_t>(y, 0x20))) found = y;
    }
    if (F<std::uint8_t>(rt, 0xd08) == 0) {
        if (found != nullptr) {
            char* p = sub_14035d420(F<void*>(rt, 0x708), key);
            F<std::int32_t>(p, 0x34) = *F<std::int32_t*>(F<char*>(found, 0x28), 8);
        }
    } else if (reinterpret_cast<std::uint8_t*>(local)[0x24] != 0) {
        char* root = F<char*>(rt, 0xd20);
        F<std::int32_t>(rt, 0xd00) += 1;
        char* header = rt + 0xd18;
        char* y = header;
        bool hit = false;
        if (root != nullptr) {
            std::uint32_t k = F<std::uint32_t>(rt, 0xd04);
            char* n = root;
            while (n != nullptr) {
                if (F<std::uint32_t>(n, 0x20) < k) {
                    n = F<char*>(n, 0x18);
                } else {
                    y = n;
                    n = F<char*>(n, 0x10);
                }
            }
            if (y != header && !(k < F<std::uint32_t>(y, 0x20))) hit = true;
        }
        if (!hit) {
            void* key_ref = rt + 0xd04;
            y = sub_140243b20(rt + 0xd10, y, &key_ref);
            rt = static_cast<char*>(cap[0]);
        }
        F<std::int32_t>(y, 0x24) += 1;
    }
    {
        void* arg = F<void*>(rt, 0xd40);
        if (arg != nullptr && F<void*>(rt, 0xd58) != nullptr) {
            using Obs = void (*)(void*, void*, std::uint64_t*);
            F<Obs>(rt, 0xd60)(rt + 0xd48, arg, local);
        }
    }
    if (cap[3] == nullptr) sub_140b99cb0();
    using Inv = std::uint64_t (*)(void*, std::uint64_t*);
    return reinterpret_cast<Inv>(cap[4])(cap + 1, local);
}

// 0x14038d610: manager, NativeWorldParticles::Camera()::lambda(gt::WorldCameraImage const&)#1
// (heap functor 0x28: qword + captured std::function).
std::uint64_t FunctionManager_14038d610(void** dest, void** src, std::int32_t op) {
    switch (op) {
    case 0:
        *dest = GB_GP(void, 0x140c35d08);
        return 0;
    case 1:
        *dest = *src;
        break;
    case 2: {
        void** from = static_cast<void**>(*src);
        void** p = static_cast<void**>(sub_140af2030(0x28));
        p[0] = from[0];
        struct NewGuard {
            void* p;
            ~NewGuard() {
                if (p != nullptr) sub_140af1ff0(p, 0x28);
            }
        } g{p};
        sub_1402393d0(p + 1, from + 1);
        g.p = nullptr;
        *dest = p;
        break;
    }
    case 3: {
        char* p = static_cast<char*>(*dest);
        if (p != nullptr) {
            Manager m = F<Manager>(p, 0x18);
            if (m != nullptr) m(p + 8, p + 8, 3);
            sub_140af1ff0(p, 0x28);
        }
        break;
    }
    default:
        break;
    }
    return 0;
}

// 0x14038d6f0: invoker forwarding (*capture, *arg) to sub_1403838b0.
std::uint64_t Invoker_14038d6f0(void** data, void** arg) { return sub_1403838b0(*data, *arg); }

// 0x14038d700: invoker: sub_1402c43f0(rt+0x718) then return the global at *0x140d04a10.
std::uint64_t Invoker_14038d700(void** data) {
    sub_1402c43f0(F<void*>(*data, 0x718));
    return *GB_G(std::uint64_t*, 0x140d04a10);
}

// 0x14038d730: invoker forwarding six dereferenced arguments to sub_1405c4ed0.
void Invoker_14038d730(void* data, std::uint32_t* a2, float* a3, float* a4, float* a5, float* a6,
                       float* a7) {
    (void)data;
    sub_1405c4ed0(*a2, *a3, *a4, *a5, *a6, *a7);
}

// 0x14038d770: invoker: Variant (stride 72) at index -> vector3 component (type 4 default).
float VariantVec3Component_14038d770(char** data, std::int32_t* index, std::int32_t* comp) {
    char* base = *data;
    std::int32_t c = *comp;
    std::int64_t off = static_cast<std::int64_t>(*index) * 72;
    char* v = base + off;
    if (F<std::int32_t>(v, 0) == 0) {
        void* sig = F<void*>(v, 0x40);
        F<std::int32_t>(v, 0) = 4;
        F<std::uint64_t>(v, 0x10) = 0;
        F<std::int32_t>(v, 0x18) = 0;
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
    }
    char* p = base + off + 0x10;
    if (c != 0) p = (c != 1) ? p + 8 : p + 4;
    return *reinterpret_cast<float*>(p);
}

// 0x14038d800: invoker: Variant (stride 72) at index -> uint32 (type 5 default);
// the value offset comes from a guarded function-local static (= 0x10).
std::uint32_t VariantUint_14038d800(char** data, std::int32_t* index) {
    char* v = *data + static_cast<std::int64_t>(*index) * 72;
    if (F<std::int32_t>(v, 0) == 0) {
        void* sig = F<void*>(v, 0x40);
        F<std::int32_t>(v, 0) = 5;
        F<std::int32_t>(v, 0x10) = 0;
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
    }
    std::uint8_t* guard = GB_GP(std::uint8_t, 0x140deeab8);
    if (*guard == 0 && sub_140af2500(guard) != 0) {
        GB_G(std::int64_t, 0x140deeab0) = 0x10;
        sub_140af2630(guard);
    }
    return F<std::uint32_t>(v, GB_G(std::int64_t, 0x140deeab0));
}

// 0x14038d8a0: invoker: captured std::string*->push_back(c).
RawString* StringPushBack_14038d8a0(RawString** data, char* c) {
    RawString* s = *data;
    std::uint64_t len = s->len;
    std::uint64_t cap = (s->ptr == s->buf) ? 15 : s->cap;
    std::uint64_t n = len + 1;
    char ch = *c;
    if (cap < n) sub_140ad25d0(s, len, 0, nullptr, 1);
    s->ptr[len] = ch;
    s->ptr[len + 1] = 0;
    s->len = n;
    return s;
}

// 0x14038d930: invoker: requires id 0x20000230 ("avatar renderer"), appends 'I'.
RawString* AvatarRendererTag_14038d930(RawString** data, std::int32_t* id) {
    RawString* s = *data;
    if (*id != 0x20000230) ThrowLogicError(GB_GP(const char, 0x140c33a6a));
    return PushBack(s, 'I');
}

}  // namespace gt::world

GB_HOOK(0x14038c150, gt::world::FunctionManager_14038c150)
GB_HOOK(0x14038c190, gt::world::RuntimeRandom_14038c190)
GB_HOOK(0x14038c1d0, gt::world::FunctionManager_14038c1d0)
GB_HOOK(0x14038c210, gt::world::CapturedValue_14038c210)
GB_HOOK(0x14038c220, gt::world::FunctionManager_14038c220)
GB_HOOK(0x14038c250, gt::world::FunctionManager_14038c250)
GB_HOOK(0x14038c290, gt::world::Invoker_14038c290)
GB_HOOK(0x14038c2f0, gt::world::Delete_a8_14038c2f0)
GB_HOOK(0x14038c300, gt::world::Delete_a8_14038c300)
GB_HOOK(0x14038c310, gt::world::RbTreeEraseFunctions_14038c310)
GB_HOOK(0x14038c5f0, gt::world::RbTreeEraseStrings_14038c5f0)
GB_HOOK(0x14038c990, gt::world::ArrayAt20_14038c990)
GB_HOOK(0x14038c9c0, gt::world::Invoker_14038c9c0)
GB_HOOK(0x14038c9f0, gt::world::Invoker_14038c9f0)
GB_HOOK(0x14038cba0, gt::world::Invoker_14038cba0)
GB_HOOK(0x14038cbf0, gt::world::SfxVolume_14038cbf0)
GB_HOOK(0x14038cc90, gt::world::Invoker_14038cc90)
GB_HOOK(0x14038ccd0, gt::world::Invoker_14038ccd0)
GB_HOOK(0x14038cd10, gt::world::Invoker_14038cd10)
GB_HOOK(0x14038cd70, gt::world::Invoker_14038cd70)
GB_HOOK(0x14038cda0, gt::world::Invoker_14038cda0)
GB_HOOK(0x14038cdc0, gt::world::Invoker_14038cdc0)
GB_HOOK(0x14038ce40, gt::world::FunctionManager_14038ce40)
GB_HOOK(0x14038ced0, gt::world::Invoker_14038ced0)
GB_HOOK(0x14038cf10, gt::world::Invoker_14038cf10)
GB_HOOK(0x14038d020, gt::world::Invoker_14038d020)
GB_HOOK(0x14038d120, gt::world::Invoker_14038d120)
GB_HOOK(0x14038d280, gt::world::Invoker_14038d280)
GB_HOOK(0x14038d300, gt::world::Invoker_14038d300)
GB_HOOK(0x14038d370, gt::world::Invoker_14038d370)
GB_HOOK(0x14038d400, gt::world::Invoker_14038d400)
GB_HOOK(0x14038d410, gt::world::Invoker_14038d410)
GB_HOOK(0x14038d610, gt::world::FunctionManager_14038d610)
GB_HOOK(0x14038d6f0, gt::world::Invoker_14038d6f0)
GB_HOOK(0x14038d700, gt::world::Invoker_14038d700)
GB_HOOK(0x14038d730, gt::world::Invoker_14038d730)
GB_HOOK(0x14038d770, gt::world::VariantVec3Component_14038d770)
GB_HOOK(0x14038d800, gt::world::VariantUint_14038d800)
GB_HOOK(0x14038d8a0, gt::world::StringPushBack_14038d8a0)
GB_HOOK(0x14038d930, gt::world::AvatarRendererTag_14038d930)
