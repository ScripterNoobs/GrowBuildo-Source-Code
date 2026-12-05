// Batch gt-0516 (index 515): gt-app functions at 0x1408b6420..0x1408bb134
// (world / tiles / rendering).  Translated from out/cache/text.dis and the
// ida-full Hex-Rays output.
//
// Contents:
//   * two background debug-command parsers ("poke", "cellset", "batinit", ...)
//     that read std::vector<std::string> arguments with at() and std::stoul /
//     std::stoi (inlined in the binary as 0x14010df00 = stoul(base 16),
//     0x14010dfa0 = stoul(base 10), 0x140835090 = stoi(base 10));
//   * Background_Wolf::Update / DrawHill / Render (names from the original
//     exception strings);
//   * std::function managers/invokers of small lambdas
//     (gt::PickVisualOnTheFly, GenericAvatarRenderObject::RenderHat, ...);
//   * Relic / Face / Hair / Clothing / Aura render helpers that look up their
//     owners in std::map members of a renderer host and submit draws through
//     0x1407a6a30 / 0x1407a6de0.
//
// Speculatively devirtualised surface calls: where the original compares a
// vtable slot with a known target (0x1404018a0, 0x140401bf0, 0x140401e50) and
// inlines/clones that target, this translation calls the virtual slot with the
// arguments of the non-devirtualised path.  Both paths run the same code.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_515_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);            // std::__throw_out_of_range_fmt
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error(const char*)
void sub_140aa5c90(void* e, void* what);                          // std::logic_error(const std::string&)
void sub_140aa5e20(void* e);                                      // ~logic_error()
void sub_140ac6080(void* e, const char* what);                    // std::runtime_error(const char*)
void sub_140ac61e0(void* e);                                      // ~runtime_error()
void sub_140aa8fb0(void* e, const char* what);                    // std exception ctor (typeinfo .refptr 0x140d06a40)
void sub_140aa9110(void* e);                                      // its destructor
void sub_140acf650(void* str);                                    // std::string::_M_dispose
void* sub_140aec1b0(void* node);                                  // _Rb_tree_decrement
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void sub_140aecde0(bool left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
float atan2f(float y, float x);                                   // CRT import

// application
bool sub_140076850(void* str, const char* s);                     // std::string == const char*
void* sub_140085a30(void* out, const char* s, void* str);         // operator+(const char*, const std::string&)
std::uint32_t sub_14010df00(const char* s);                       // std::stoul(s, nullptr, 16)
std::uint32_t sub_14010dfa0(const char* s);                       // std::stoul(s, nullptr, 10)
std::int32_t sub_140835090(const char* s);                        // std::stoi(s, nullptr, 10)
std::uint32_t sub_1408b1420(void* self);
void sub_1408b1a30(void* self, float v);
float sub_1408aec10(void* self, std::int32_t a, float b);
void sub_1408b4ed0(void* self, std::int32_t a, float b);
void sub_1408acaf0(void* bat, void* owner, float a, float b, float c, std::int32_t d);
float sub_140897420(void* rng, float lo, float hi);
void sub_140861560(void* r, float x, float y, std::uint32_t a4, std::uint32_t a5, std::uint32_t a6,
                   void* a7);
void sub_1408b7d90(void* self, std::uint32_t index, std::uint64_t scale);
std::uint32_t sub_14073e870(const void* p);                       // returns *(u32*)p
std::uint8_t sub_14073eb40(void* rec, std::uint64_t field);       // checked byte read
std::uint32_t sub_14073eba0(void* rec, std::uint64_t field);      // checked u32 read
void sub_1407a6a30(std::uint32_t a1, std::int32_t a2, std::int32_t a3, std::uint64_t pos,
                   std::uint64_t scale, std::int32_t a6, std::uint32_t a7, std::int32_t a8,
                   std::uint64_t a9, std::uint32_t a10, void* camera);
void sub_1407a6de0(std::uint32_t a1, std::int32_t a2, std::uint32_t a3, std::uint64_t pos,
                   std::uint64_t scale, std::int32_t a6, float a7, std::uint64_t a8,
                   std::uint32_t a9, std::uint32_t a10, void* camera);
float sub_1407a5d20(std::int32_t a, std::int32_t b);
std::uint32_t sub_1405c4660(std::uint32_t a, std::uint32_t b);
void sub_14079d940(void* self, void* dst);
void sub_1408592a0(void* self, void* dst);
void sub_14079ce00(void* self, std::uint64_t field, std::uint32_t value);
std::uint64_t sub_14079bf70(void* tile, std::uint32_t coord);
void* sub_14079ca10(float* rect, void* fn, void* a, void* b);
std::uint64_t sub_1407983c0(void* dst, void* src, int op);       // lambda manager (local storage)
std::uint32_t sub_1407983b0(void* functor);                       // lambda invoker
std::uint32_t sub_1407c7fe0(void* self, std::uint32_t index);     // returns float bits
void* sub_1407a9fa0(void* out, void* tree, std::uint32_t key);    // _M_get_insert_unique_pos
void* sub_1408b7740(void* self, void* host);
void* sub_1408b94b0(void* self, void* host);
std::int32_t sub_1408b9570(void* self, void* host);
void* sub_1408b9630(void* self, void* host);
void sub_1408b9710(void* self, float x, float y, std::uint32_t a4, std::uint32_t a5,
                   std::uint32_t a6, std::uint32_t a7, void* host);
void* sub_1408b9a80(void* self, void* host);
void sub_1408ba100(void* self, std::uint64_t* pos, std::uint64_t* scale, std::uint32_t color,
                   std::uint32_t a5, std::uint64_t* a6, std::uint8_t second, void* host);
}

namespace gt::world {

namespace {

template <typename T>
inline T& F(void* base, std::size_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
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
inline std::uint64_t Pack2(float lo, float hi) {
    return static_cast<std::uint64_t>(FBits(lo)) | (static_cast<std::uint64_t>(FBits(hi)) << 32);
}

// Releases an allocated exception if its constructor throws (cleanup pad).
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};
struct StrGuard {
    void* s;
    ~StrGuard() { sub_140acf650(s); }
};

[[noreturn]] void ThrowLogic(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// throw std::logic_error(prefix + str)
[[noreturn]] void ThrowLogicConcat(const char* prefix, B515String* str) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        {
            B515String tmp;
            sub_140085a30(&tmp, prefix, str);
            StrGuard sg{&tmp};
            sub_140aa5c90(e, &tmp);
        }
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowRuntime(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140ac6080(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// "original SDK division-by-zero boundary (period item+0x6c is zero)"
[[noreturn]] void ThrowDivZero() {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa8fb0(e, GB_GP(const char, 0x140ccb110));
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a40), reinterpret_cast<void*>(&sub_140aa9110));
}

// std::vector<std::string>::at(n)
inline B515String* At(B515StrVec* v, std::uint64_t n) {
    std::int64_t bytes = reinterpret_cast<char*>(v->end) - reinterpret_cast<char*>(v->begin);
    if (bytes <= static_cast<std::int64_t>(n * 0x20)) {
        // "vector::_M_range_check: __n (which is %zu) >= this->size() (which is %zu)"
        sub_140b99ad0(GB_GP(const char, 0x140cca3d0), n, static_cast<std::uint64_t>(bytes >> 5));
    }
    return v->begin + n;
}

inline bool Eq(const char* p, const char* lit, std::size_t n) { return std::memcmp(p, lit, n) == 0; }

// std::function call helpers: object at fn, manager at fn+0x10, invoker at fn+0x18
inline bool FnEmpty(char* fn) { return F<void*>(fn, 0x10) == nullptr; }
template <typename Sig>
inline Sig* FnInvoker(char* fn) {
    return reinterpret_cast<Sig*>(F<void*>(fn, 0x18));
}

// std::map<uint32_t, ...>::lower_bound on a tree whose header is at hdr
// (root at hdr+8); node key u32 at +0x20.
inline char* LowerBoundU32(char* hdr, std::uint32_t key) {
    char* x = F<char*>(hdr, 0x8);
    char* y = hdr;
    while (x != nullptr) {
        if (F<std::uint32_t>(x, 0x20) < key) {
            x = F<char*>(x, 0x18);
        } else {
            y = x;
            x = F<char*>(x, 0x10);
        }
    }
    return y;
}
inline char* LowerBoundU64(char* hdr, std::uint64_t key) {
    char* x = F<char*>(hdr, 0x8);
    char* y = hdr;
    while (x != nullptr) {
        if (F<std::uint64_t>(x, 0x20) < key) {
            x = F<char*>(x, 0x18);
        } else {
            y = x;
            x = F<char*>(x, 0x10);
        }
    }
    return y;
}

// map<u32, T*>.at-like lookup: value at node+0x28, throws runtime_error(what)
// when the key or the value is missing.  The header is at host+hdr_off.
inline char* FindOwnerU32(char* host, std::size_t hdr_off, std::uint32_t key, const char* what) {
    char* hdr = host + hdr_off;
    if (F<char*>(hdr, 0x8) != nullptr) {
        char* y = LowerBoundU32(hdr, key);
        if (y != hdr && !(key < F<std::uint32_t>(y, 0x20))) {
            char* v = F<char*>(y, 0x28);
            if (v != nullptr) return v;
        }
    }
    ThrowRuntime(what);
}

// Inlined SSE2 floorf as emitted in the original.
inline float FloorInline(float x) {
    float ax = BitsF(FBits(x) & 0x7fffffffu);
    if (8388608.0f > ax) {
        float t = static_cast<float>(static_cast<std::int32_t>(x));
        float one = !(t <= x) ? 1.0f : 0.0f;  // cmpnless
        t = t - one;
        return BitsF(FBits(t) | (FBits(x) & 0x80000000u));
    }
    return x;
}

// surface virtuals
using BlitFn = void(void* self, std::uint64_t handle, float x, float y, std::uint64_t scale,
                    std::int32_t a5, std::int32_t a6, std::int32_t a7, std::int32_t a8);
using BlitExFn = void(void* self, std::uint64_t handle, float x, float y, std::int32_t a4,
                      std::int32_t a5, std::uint64_t scale, std::int32_t a7, std::uint32_t color,
                      float a9, std::uint64_t a10, std::int32_t a11, std::int32_t a12,
                      std::int32_t a13, std::int32_t a14);
using BlitRotatedAnimFn = void(void* self, std::uint64_t handle, float x, float y,
                               std::int32_t col, std::int32_t row, std::uint64_t scale,
                               std::int32_t a7, std::uint32_t color, float angle,
                               std::uint64_t a10, std::int32_t a11, std::int32_t a12,
                               std::int32_t a13);

}  // namespace

// ---------------------------------------------------------------------------
// 0x1408b6420: background debug command handler ("size"-like no-ops,
// "field_d", "pattern", "pickcolor", "poke <field> <hex>", "cellset").
// self layout: +0x14 u8, +0x3c..+0x94 u32 fields, +0xa8/+0xb0 and
// +0xc0/+0xc8 std::vector<uint32_t>.
std::uint8_t sub_1408b6420(char* self, B515StrVec* args) {
    B515String* a0 = args->begin;
    std::uint64_t n = a0->size;
    if (n == 5) {
        if (Eq(a0->ptr, "ssize", 5)) return 1;
    } else if (n == 7) {
        if (Eq(a0->ptr, "field_d", 7)) {
            F<std::uint8_t>(self, 0x14) = static_cast<std::uint8_t>(sub_140835090(At(args, 1)->ptr));
            return 1;
        }
    } else if (n == 6) {
        if (Eq(a0->ptr, "camera", 6)) return 1;
    } else if (n == 3) {
        if (Eq(a0->ptr, "gfx", 3)) return 1;
    }

    bool r = sub_140076850(a0, GB_GP(const char, 0x140ccab00));  // "pattern"
    if (r) {
        F<std::int32_t>(self, 0x44) = sub_140835090(At(args, 1)->ptr);
        return r;
    }
    r = sub_140076850(a0, GB_GP(const char, 0x140ccab08));  // "pickcolor"
    if (r) {
        F<std::uint32_t>(self, 0x78) = sub_1408b1420(self);
        return r;
    }
    if (sub_140076850(a0, GB_GP(const char, 0x140cca6c4))) {  // "poke"
        B515String* key = At(args, 1);
        std::uint32_t v1 = sub_14010df00(At(args, 2)->ptr);
        std::uint32_t v2 = sub_14010df00(At(args, 2)->ptr);
        static constexpr struct {
            std::uint64_t name_va;
            std::uint16_t off;
        } kFields[] = {
            {0x140ccab12, 0x40},  // regenTimer
            {0x140ccab1d, 0x48},  // patternTimer
            {0x140ccab2a, 0x4c},  // stepTimer
            {0x140ccab34, 0x50},  // stepInterval
            {0x140ccab41, 0x54},  // fadeRate
            {0x140ccab4a, 0x58},  // wobbleX
            {0x140ccab52, 0x5c},  // wobbleY
            {0x140ccab5a, 0x60},  // clockSpeed
            {0x140ccab65, 0x70},  // clock
        };
        for (const auto& f : kFields) {
            r = sub_140076850(key, GB_GP(const char, f.name_va));
            if (r) {
                F<std::uint32_t>(self, f.off) = v2;
                return r;
            }
        }
        r = sub_140076850(key, GB_GP(const char, 0x140ccab6b));  // "paint"
        if (r) {
            F<std::uint8_t>(self, 0x74) = static_cast<std::uint8_t>(v1);
            return r;
        }
        r = sub_140076850(key, GB_GP(const char, 0x140ccab71));  // "color"
        if (r) {
            F<std::uint32_t>(self, 0x78) = v1;
            return r;
        }
        r = sub_140076850(key, GB_GP(const char, 0x140ccab77));  // "step"
        if (r) {
            F<std::uint32_t>(self, 0x7c) = v1;
            return r;
        }
        r = sub_140076850(key, GB_GP(const char, 0x140ccab7c));  // "columns"
        if (r) {
            F<std::uint32_t>(self, 0x3c) = v1;
            return r;
        }
        static constexpr struct {
            std::uint64_t name_va;
            std::uint16_t off;
        } kFields2[] = {
            {0x140ccab84, 0x80},  // bg0
            {0x140ccab88, 0x8c},  // bgT0
            {0x140ccab8d, 0x90},  // bgT1
            {0x140ccab92, 0x94},  // bgT2
            {0x140ccab97, 0x84},  // bg1
            {0x140ccab9b, 0x88},  // bg2
            {0x140ccab9f, 0x64},  // wobbleTX
            {0x140ccaba8, 0x68},  // wobbleTY
            {0x140ccabb1, 0x6c},  // clockSpeedT
        };
        for (const auto& f : kFields2) {
            r = sub_140076850(key, GB_GP(const char, f.name_va));
            if (r) {
                F<std::uint32_t>(self, f.off) = v2;
                return r;
            }
        }
        ThrowLogicConcat(GB_GP(const char, 0x140ccabbd), key);  // "poke: unknown field "
    }

    r = sub_140076850(a0, GB_GP(const char, 0x140ccabd2));  // "cellset"
    if (!r) return r;
    std::uint32_t index = sub_14010dfa0(At(args, 2)->ptr);
    std::uint32_t value = sub_14010df00(At(args, 3)->ptr);
    B515String* which = At(args, 1);
    bool colors = sub_140076850(which, GB_GP(const char, 0x140ccabda));  // "colors"
    if (colors) {
        B515U32Vec& v = F<B515U32Vec>(self, 0xa8);
        if (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(v.end - v.begin)) {
            v.begin[index] = value;
            return colors;
        }
        ThrowLogic(GB_GP(const char, 0x140ccabe1));  // "cellset: index"
    }
    {
        B515U32Vec& v = F<B515U32Vec>(self, 0xc0);
        if (static_cast<std::uint64_t>(index) >= static_cast<std::uint64_t>(v.end - v.begin)) {
            ThrowLogic(GB_GP(const char, 0x140ccabe1));  // "cellset: index"
        }
    }
    std::uint32_t value2 = sub_14010df00(At(args, 3)->ptr);
    F<B515U32Vec>(self, 0xc0).begin[index] = value2;
    return r;
}

// ---------------------------------------------------------------------------
// 0x1408b6b80: background debug command handler with a bat vector
// (+0xd0/+0xd8, 40-byte elements): "ssize", "field_d", "drawcloud",
// "drawfence", "launch", "poke", "batinit", "batset".  Numeric arguments are
// parsed as hexadecimal 32-bit words and passed as float bit patterns.
std::uint8_t sub_1408b6b80(char* self, B515StrVec* args) {
    B515String* a0 = args->begin;
    std::uint64_t n = a0->size;
    if (n == 5) {
        if (Eq(a0->ptr, "ssize", 5)) return 1;
    } else if (n == 7) {
        if (Eq(a0->ptr, "field_d", 7)) {
            F<std::uint8_t>(self, 0x14) = static_cast<std::uint8_t>(sub_140835090(At(args, 1)->ptr));
            return 1;
        }
    } else if (n == 9) {
        if (Eq(a0->ptr, "drawcloud", 9)) {
            float b = BitsF(sub_14010df00(At(args, 2)->ptr));
            (void)sub_14010df00(At(args, 3)->ptr);
            std::int32_t a = sub_140835090(At(args, 1)->ptr);
            sub_1408aec10(self, a, b);
            return 1;
        }
    }

    bool r = sub_140076850(a0, GB_GP(const char, 0x140ccabf0));  // "drawfence"
    if (r) {
        float b = BitsF(sub_14010df00(At(args, 2)->ptr));
        (void)sub_14010df00(At(args, 3)->ptr);
        std::int32_t a = sub_140835090(At(args, 1)->ptr);
        sub_1408b4ed0(self, a, b);
        return r;
    }
    r = sub_140076850(a0, GB_GP(const char, 0x140ccabfa));  // "launch"
    if (r) {
        float v = BitsF(sub_14010df00(At(args, 1)->ptr));
        (void)sub_14010df00(At(args, 2)->ptr);
        sub_1408b1a30(self, v);
        return r;
    }
    if (sub_140076850(a0, GB_GP(const char, 0x140cca6c4))) {  // "poke"
        std::uint32_t v = sub_14010df00(At(args, 2)->ptr);
        B515String* key = args->begin + 1;
        r = sub_140076850(key, GB_GP(const char, 0x140ccac01));  // "off0"
        if (r) {
            F<std::uint32_t>(self, 0xc0) = v;
            return r;
        }
        r = sub_140076850(key, GB_GP(const char, 0x140ccac06));  // "off1"
        if (r) {
            F<std::uint32_t>(self, 0xc4) = v;
            return r;
        }
        r = sub_140076850(key, GB_GP(const char, 0x140ccac0b));  // "off2"
        if (r) {
            F<std::uint32_t>(self, 0xc8) = v;
            return r;
        }
        r = sub_140076850(key, GB_GP(const char, 0x140ccac10));  // "timer"
        if (r) {
            F<std::uint32_t>(self, 0xcc) = v;
            return r;
        }
        ThrowLogicConcat(GB_GP(const char, 0x140ccabbd), args->begin + 1);  // "poke: unknown field "
    }
    r = sub_140076850(a0, GB_GP(const char, 0x140ccac16));  // "batinit"
    if (r) {
        std::uint32_t index = sub_14010dfa0(At(args, 1)->ptr);
        char* bats = F<char*>(self, 0xd0);
        std::uint64_t count = static_cast<std::uint64_t>(F<char*>(self, 0xd8) - bats) / 40;
        if (static_cast<std::uint64_t>(index) >= count) {
            ThrowLogic(GB_GP(const char, 0x140ccac20));  // "batinit: index outside the bat vector"
        }
        char* bat = bats + static_cast<std::uint64_t>(index) * 40;
        std::int32_t d = static_cast<std::int32_t>(sub_14010df00(At(args, 5)->ptr));
        float c = BitsF(sub_14010df00(At(args, 4)->ptr));
        float b = BitsF(sub_14010df00(At(args, 3)->ptr));
        float a = BitsF(sub_14010df00(At(args, 2)->ptr));
        sub_1408acaf0(bat, F<void*>(self, 0x8), a, b, c, d);
        return r;
    }
    r = sub_140076850(a0, GB_GP(const char, 0x140ccac46));  // "batset"
    if (!r) return r;
    std::uint32_t index = sub_14010dfa0(At(args, 1)->ptr);
    char* bats = F<char*>(self, 0xd0);
    std::uint64_t count = static_cast<std::uint64_t>(F<char*>(self, 0xd8) - bats) / 40;
    if (static_cast<std::uint64_t>(index) >= count) {
        ThrowLogic(GB_GP(const char, 0x140ccac50));  // "batset: index outside the bat vector"
    }
    char* bat = bats + static_cast<std::uint64_t>(index) * 40;
    std::uint32_t v = sub_14010df00(At(args, 3)->ptr);
    B515String* key = At(args, 2);
    static constexpr std::uint64_t kNames[] = {
        0x140ccac75,  // x
        0x140ccac77,  // y
        0x140ccac79,  // life
        0x140ccac7e,  // vx
        0x140ccac81,  // vy
        0x140ccac84,  // frame
        0x140ccac8a,  // angle
        0x140ccac90,  // scale
        0x140ccac96,  // goal
    };
    for (std::size_t i = 0; i < sizeof(kNames) / sizeof(kNames[0]); ++i) {
        r = sub_140076850(key, GB_GP(const char, kNames[i]));
        if (r) {
            F<std::uint32_t>(bat, i * 4) = v;
            return r;
        }
    }
    ThrowLogicConcat(GB_GP(const char, 0x140ccac9b), key);  // "batset: unknown field "
}

// ---------------------------------------------------------------------------
// std::function managers of empty/locally stored functors (op 0: type_info,
// 1: functor pointer, 2: copy the 8-byte functor).
// 0x1408b7340: gt::PickVisualOnTheFly(gt::WorldTileData&, bool, gt::PickVisualHost&)::{lambda()#1}
std::uint64_t PickVisualOnTheFlyLambda1_Manager(void** dst, void** src, int op) {
    if (op == 0) {
        *dst = GB_GP(void, 0x140ccb680);
    } else if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        *dst = *src;
    }
    return 0;
}

// 0x1408b7380: gt::GenericAvatarRenderObject::RenderHat(float,float,int,int,unsigned int,
//              gt::AvatarRenderClothingContext&)::{lambda()#1}
std::uint64_t RenderHatLambda1_Manager(void** dst, void** src, int op) {
    if (op == 0) {
        *dst = GB_GP(void, 0x140ccb670);
    } else if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        *dst = *src;
    }
    return 0;
}

// 0x1408b73c0: PickVisualOnTheFly lambda invoker: (*captured)->std::function at +0xa0
std::uint64_t PickVisualOnTheFlyLambda1_Invoke(char** functor) {
    char* host = *functor;
    char* fn = host + 0xa0;
    if (FnEmpty(fn)) sub_140b99cb0();
    return FnInvoker<std::uint64_t(void*)>(fn)(fn);
}

// 0x1408b73f0: lambda invoker: (*captured)->std::function at +0x20 (result
// discarded), then the one at +0x160.
std::uint64_t Lambda_1408b73f0_Invoke(char** functor) {
    char* host = *functor;
    char* fn = host + 0x20;
    if (FnEmpty(fn)) sub_140b99cb0();
    FnInvoker<void(void*)>(fn)(fn);
    host = *functor;
    char* fn2 = host + 0x160;
    if (FnEmpty(fn2)) sub_140b99cb0();
    return FnInvoker<std::uint64_t(void*)>(fn2)(fn2);
}

// ---------------------------------------------------------------------------
// 0x1408b7440: Background_Wolf::Update.  Advances the 200 NightStars (28-byte
// records at +0xb8) and the 24-byte entries of the vector at +0x40.
void Background_Wolf_Update(char* self) {
    void* owner = F<void*>(self, 0x8);
    std::int32_t ms = GB_VCALL(std::int32_t(void*), owner, 0x98)(owner);
    float dt = static_cast<float>(ms) / 1000.0f;
    char* p = F<char*>(self, 0xb8);
    if (!(static_cast<std::int64_t>(F<char*>(self, 0xc0) - p) > 0x15c4)) {
        // "Background_Wolf::Update: the original walks 200 NightStars from the vector begin ..."
        ThrowLogic(GB_GP(const char, 0x140ccaf20));
    }
    char* stop = p + 0x15e0;
    for (; p != stop; p += 0x1c) {
        std::uint32_t kind = F<std::uint32_t>(p, 0);
        if (kind > 7) {
            if (kind == 0xffffffffu) F<float>(p, 0xc) = F<float>(p, 0xc) - dt;
            continue;
        }
        float v = F<float>(p, 0x14) * dt + F<float>(p, 0xc);
        if (v >= 360.0f) {
            F<float>(p, 0xc) = v - 360.0f;
        } else if (0.0f > v) {
            F<std::uint32_t>(p, 0xc) = 0;
        } else {
            F<float>(p, 0xc) = v;
        }
    }

    char* b = F<char*>(self, 0x40);
    char* e = F<char*>(self, 0x48);
    if (e == b) return;
    std::uint64_t i = 0;
    do {
        char* ent = b + i * 24;
        std::uint8_t state = F<std::uint8_t>(ent, 0x15);
        if (state == 2) {
            void* rng = F<void*>(self, 0x8);
            float nx = dt * 5.0f + F<float>(ent, 0x4);
            float ny = dt * -0.25f + F<float>(ent, 0x8);
            F<float>(ent, 0x4) = nx;
            F<float>(ent, 0x8) = ny;
            if (ny <= 0.0f) {
                F<std::uint8_t>(ent, 0x15) = 0;
                F<float>(ent, 0x10) = sub_140897420(rng, 0.0f, 5.0f);
                F<float>(ent, 0x0) = sub_140897420(rng, 0.0f, 1024.0f);
                F<float>(ent, 0x4) = sub_140897420(rng, 256.0f, 1024.0f);
                float t = sub_140897420(rng, 0.5f, 1.0f);
                F<std::uint32_t>(ent, 0x8) = 0;
                F<float>(ent, 0xc) = t;
                F<std::uint8_t>(ent, 0x14) = 512.0f > F<float>(ent, 0x0);
                e = F<char*>(self, 0x48);
                b = F<char*>(self, 0x40);
            }
        } else if (state == 1) {
            float nx = -7.0f * dt + F<float>(ent, 0x4);
            float ny = dt / 3.0f + F<float>(ent, 0x8);
            F<float>(ent, 0x4) = nx;
            F<float>(ent, 0x8) = ny;
            if (ny >= 1.0f) {
                F<std::uint32_t>(ent, 0x8) = 0x3f800000u;
                F<std::uint8_t>(ent, 0x15) = 2;
            }
        } else if (state == 0) {
            float t = F<float>(ent, 0x10) - dt;
            F<float>(ent, 0x10) = t;
            if (t <= 0.0f) {
                F<std::uint8_t>(ent, 0x15) = 1;
                F<float>(ent, 0x10) = 3.0f;
            }
        }
        ++i;
    } while (i < static_cast<std::uint64_t>(e - b) / 24);
}

// 0x1408b7740: aura renderer owner: host map<u32,T*> at +0x88 keyed by self+0x8.
void* sub_1408b7740(char* self, char* host) {
    // "Aura renderer owner unavailable"
    return FindOwnerU32(host, 0x88, F<std::uint32_t>(self, 0x8), GB_GP(const char, 0x140ccaf98));
}

// 0x1408b7810 / 0x1408b7940: copy a uint32 span into a std::vector and pass it
// with id to the std::function at self+0x2330; false when that function is empty.
static std::uint8_t SubmitU32Span(char* self, std::int32_t id, std::uint64_t* span) {
    const std::uint32_t* src = reinterpret_cast<const std::uint32_t*>(span[0]);
    std::uint64_t count = span[1];
    char* fn = self + 0x2330;
    if (FnEmpty(fn)) return 0;
    struct VecGuard {
        B515U32Vec v;
        ~VecGuard() {
            if (v.begin != nullptr) {
                sub_140af1ff0(v.begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(v.cap) -
                                                                  reinterpret_cast<char*>(v.begin)));
            }
        }
    } vec{{nullptr, nullptr, nullptr}};
    if ((count >> 61) != 0) {
        sub_140b99a30(GB_GP(const char, 0x140ccafb8));  // "cannot create std::vector larger than max_size()"
    }
    if (count != 0) {
        std::uint64_t bytes = count << 2;
        std::uint32_t* buf = static_cast<std::uint32_t*>(sub_140af2030(bytes));
        vec.v.begin = buf;
        vec.v.cap = reinterpret_cast<std::uint32_t*>(reinterpret_cast<char*>(buf) + bytes);
        std::memcpy(buf, src, bytes);
        vec.v.end = vec.v.cap;
    } else {
        vec.v.begin = nullptr;
        vec.v.cap = nullptr;
        vec.v.end = nullptr;
    }
    std::int32_t key = id;
    return FnInvoker<std::uint8_t(void*, std::int32_t*, B515U32Vec*)>(fn)(fn, &key, &vec.v);
}
std::uint8_t sub_1408b7810(char* self, std::int32_t id, std::uint64_t* span) {
    return SubmitU32Span(self, id, span);
}
std::uint8_t sub_1408b7940(char* self, std::int32_t id, std::uint64_t* span) {
    return SubmitU32Span(self, id, span);
}

// 0x1408b7a70 / 0x1408b7c00: lambda invokers that offer a 5-word record to the
// hook std::function (id 0x338fe4) and fall back to 0x140861560 when it is
// empty or declines.  Captures (all by reference): [0] ptr->ptr object,
// [1] renderer, [2] ptr->host, [3] float x, [4] float y, [5] u32, [6] pointer.
static void OfferOrDraw(void** cl) {
    char* obj = **reinterpret_cast<char***>(cl[0]);
    char* target = F<char*>(obj, 0x1200);
    if (target == nullptr) target = obj;
    char* r = static_cast<char*>(cl[1]);
    std::uint32_t v44 = F<std::uint32_t>(r, 0x44);
    float x = *static_cast<float*>(cl[3]);
    float y = *static_cast<float*>(cl[4]);
    char* host = *static_cast<char**>(cl[2]);
    std::uint32_t w = F<std::uint16_t>(target, 0x8);
    std::uint32_t z = *static_cast<std::uint32_t*>(cl[5]);
    char* fn = host + 0x2330;
    if (FnEmpty(fn)) {
        sub_140861560(r, x, y, w, v44, z, cl[6]);
        return;
    }
    bool handled;
    {
        struct VecGuard {
            B515U32Vec v;
            ~VecGuard() {
                if (v.begin != nullptr) {
                    sub_140af1ff0(v.begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(v.cap) -
                                                                      reinterpret_cast<char*>(v.begin)));
                }
            }
        } vec{{nullptr, nullptr, nullptr}};
        std::uint32_t* buf = static_cast<std::uint32_t*>(sub_140af2030(0x14));
        std::int32_t key = 0x338fe4;
        vec.v.begin = buf;
        vec.v.cap = buf + 5;
        buf[4] = z;
        vec.v.end = buf + 5;
        buf[0] = FBits(x);
        buf[1] = FBits(y);
        buf[2] = w;
        buf[3] = v44;
        if (FnEmpty(fn)) sub_140b99cb0();
        handled = FnInvoker<std::uint8_t(void*, std::int32_t*, B515U32Vec*)>(fn)(fn, &key, &vec.v) != 0;
    }
    if (handled) return;
    sub_140861560(static_cast<char*>(cl[1]), *static_cast<float*>(cl[3]), *static_cast<float*>(cl[4]),
                  w, v44, *static_cast<std::uint32_t*>(cl[5]), cl[6]);
}
void sub_1408b7a70(void** cl) { OfferOrDraw(cl); }
void sub_1408b7c00(void** cl) { OfferOrDraw(cl); }

// ---------------------------------------------------------------------------
// 0x1408b7d90: Background_Wolf::DrawHill(index 0..2, scale passed as a 4-byte
// struct holding a float).  Tiles the hill surface across the width.
void Background_Wolf_DrawHill(char* self, std::uint32_t index, std::uint64_t scale_arg) {
    if (index > 2) {
        // "Background_Wolf::DrawHill: index outside 0..2 addresses past the 3-surface array; ..."
        ThrowLogic(GB_GP(const char, 0x140ccaff0));
    }
    float sarg = BitsF(static_cast<std::uint32_t>(scale_arg));
    float width = F<float>(self, 0x1c);
    float t = static_cast<float>(static_cast<std::int32_t>(index + 1)) * -0.2f;
    t = t * sarg;
    t = t * F<float>(self, 0x24);
    float s = 0.001953125f * width;
    float step = 512.0f * s;
    std::uint64_t scale = Pack2(s, s);
    float y = F<float>(self, 0x20);
    t = FloorInline(t);
    float x;
    do {
        x = t;
        t = t + step;
    } while (0.0f > t);
    y = y + 2.0f;
    if (x > width) return;
    if (index == 0) {
        y = y + -46.0f * s;
    } else if (index == 1) {
        y = y + 60.0f * s;
    }
    do {
        char* surfaces = F<char*>(self, 0xd0);
        void* surf;
        std::uint64_t handle;
        if (index == 0) {
            surf = F<void*>(surfaces, 0x18);
            handle = F<std::uint64_t>(surfaces, 0x20);
        } else {
            char* pair = (index == 1) ? surfaces + 0x30 : surfaces + 0x48;
            surf = F<void*>(pair, 0x0);
            handle = F<std::uint64_t>(pair, 0x8);
        }
        GB_VCALL(BlitFn, surf, 0x60)(surf, handle, x, y, scale, 4, 0xff, 0, 0);
        x = x + step;
    } while (width >= x);
}

// ---------------------------------------------------------------------------
// 0x1408b8370: Background_Wolf::Render(scale struct*, float fade-in).
void Background_Wolf_Render(char* self, std::uint64_t* scale_arg, float level) {
    float w = F<float>(self, 0x1c);
    float h = F<float>(self, 0x20);
    std::uint64_t bg_scale = Pack2(w * 0.125f, h * 0.015625f);
    alignas(16) std::uint8_t color[16];
    void* owner = F<void*>(self, 0x8);
    GB_VCALL(void*(void*, void*), owner, 0x90)(color, owner);
    owner = F<void*>(self, 0x8);
    GB_VCALL(void(void*, void*, std::uint32_t), owner, 0x80)(owner, color, 0x122c8ff);
    {
        void* surf = F<void*>(self, 0xa0);
        std::uint64_t handle = F<std::uint64_t>(self, 0xa8);
        GB_VCALL(BlitFn, surf, 0x60)(surf, handle, 0.0f, 0.0f, bg_scale, 0, -1, 0, 0);
    }
    if (0.1f >= level) {
        float v = w / 161.0f / 6.0f;
        void* surf = F<void*>(self, 0x58);
        std::uint64_t handle = F<std::uint64_t>(self, 0x60);
        GB_VCALL(BlitExFn, surf, 0x70)(surf, handle, 0.1f * w, 0.1f * h, 0, 0, Pack2(v, v), 0, 0xffffffffu,
                                      0.0f, 0, 0, 0, 0, 0);
        return;
    }
    if (!(static_cast<std::int64_t>(F<char*>(self, 0xc0) - F<char*>(self, 0xb8)) > 0x15c4)) {
        // "Background_Wolf::Render: the original draws 200 NightStars from the vector begin ..."
        ThrowLogic(GB_GP(const char, 0x140ccb058));
    }
    for (std::uint64_t off = 0; off != 0x15e0; off += 0x1c) {
        char* star = F<char*>(self, 0xb8) + off;
        std::int32_t st = F<std::int32_t>(star, 0);
        if (static_cast<std::uint32_t>(st - 1) > 6) continue;
        void* surf = F<void*>(self, 0x70);
        std::uint32_t col = F<std::uint32_t>(star, 0x18);
        std::int32_t row = st >> 2;
        std::int32_t column = st & 3;
        float angle = F<float>(star, 0xc);
        float sc = F<float>(star, 0x10);
        float y = F<float>(star, 0x8);
        float x = F<float>(star, 0x4);
        std::uint64_t handle = F<std::uint64_t>(self, 0x78);
        GB_VCALL(BlitRotatedAnimFn, surf, 0x78)(surf, handle, x, y, column, row, Pack2(sc, sc), 1, col,
                                               angle, 0, 0, 0, 0);
    }
    {
        float v = w / 161.0f * 0.25f;
        void* surf = F<void*>(self, 0x58);
        std::uint64_t handle = F<std::uint64_t>(self, 0x60);
        GB_VCALL(BlitExFn, surf, 0x70)(surf, handle, 0.5f * w, 0.1f * h, 0, 0, Pack2(v, v), 1, 0xffffffffu,
                                      0.0f, 0, 0, 0, 0, 0);
    }
    sub_1408b7d90(self, 0, *scale_arg);
    sub_1408b7d90(self, 1, *scale_arg);
    sub_1408b7d90(self, 2, *scale_arg);

    char* e = F<char*>(self, 0x48);
    char* b = F<char*>(self, 0x40);
    if (e != b) {
        float kx = w * 0.0009765625f;
        float ky = h * 0.0009765625f;
        std::uint64_t i = 0;
        do {
            char* ent = b + i * 24;
            float a = F<float>(ent, 0x8);
            if (a > 0.0f) {
                float sc = F<float>(ent, 0xc) * kx;
                a = a * 255.0f;
                std::int32_t flip = F<std::uint8_t>(ent, 0x14) != 0;
                float py = F<float>(ent, 0x4) * ky;
                float px = F<float>(ent, 0x0) * kx;
                std::uint32_t c = 0x7ffffeffu;
                if (!(a >= 2147483648.0f)) {
                    c = static_cast<std::uint32_t>(static_cast<std::int32_t>(a)) - 0x100u;
                }
                void* surf = F<void*>(self, 0x88);
                std::uint64_t handle = F<std::uint64_t>(self, 0x90);
                GB_VCALL(BlitExFn, surf, 0x70)(surf, handle, px, py, 0, 0, Pack2(sc, sc), 1, c, 0.0f, 0, flip, 0,
                                              0, 0);
                e = F<char*>(self, 0x48);
                b = F<char*>(self, 0x40);
            }
            ++i;
        } while (i < static_cast<std::uint64_t>(e - b) / 24);
    }

    float f = F<float>(self, 0x18) * 255.0f;
    if (f != f) return;
    if (!(f >= 2147483648.0f)) {
        if (-2147483648.0f >= f) return;
        if (static_cast<std::int32_t>(f) <= 0) return;
    }
    alignas(16) std::uint8_t ret[16];
    owner = F<void*>(self, 0x8);
    GB_VCALL(void*(void*, void*), owner, 0x90)(ret, owner);
    float g = 255.0f * F<float>(self, 0x18);
    owner = F<void*>(self, 0x8);
    alignas(16) std::uint8_t copy[16];
    std::memcpy(copy, ret, 16);
    std::uint32_t c;
    if (g != g) {
        c = 0xffffff00u;
    } else if (g >= 2147483648.0f) {
        c = 0x7ffffeffu;
    } else if (-2147483648.0f >= g) {
        c = 0x7fffff00u;
    } else {
        c = static_cast<std::uint32_t>(static_cast<std::int32_t>(g)) - 0x100u;
    }
    GB_VCALL(void(void*, void*, std::uint32_t), owner, 0x80)(owner, copy, c);
    owner = F<void*>(self, 0x8);
    float prev = F<float>(self, 0x18);
    std::int32_t ms = GB_VCALL(std::int32_t(void*), owner, 0x98)(owner);
    F<float>(self, 0x18) = static_cast<float>(ms) / -1000.0f + prev;
}

// ---------------------------------------------------------------------------
// 0x1408b8e60: unsigned a / b; throws when b == 0.
std::uint32_t sub_1408b8e60(std::uint32_t a, std::uint32_t b) {
    if (b == 0) ThrowDivZero();
    return a / b;
}

// 0x1408b8ec0: invoke the std::function at self+0xa0.
std::uint64_t sub_1408b8ec0(char* self) {
    char* fn = self + 0xa0;
    if (FnEmpty(fn)) sub_140b99cb0();
    return FnInvoker<std::uint64_t(void*)>(fn)(fn);
}

// 0x1408b8ef0: invoke the std::function at self+0xc0.
std::uint64_t sub_1408b8ef0(char* self) {
    char* fn = self + 0xc0;
    if (FnEmpty(fn)) sub_140b99cb0();
    return FnInvoker<std::uint64_t(void*)>(fn)(fn);
}

// 0x1408b8f20: invoke the std::function at self+0x40 with (a4 + *a, *b + a5).
std::uint64_t sub_1408b8f20(char* self, const std::int32_t* a, const std::int32_t* b, std::int32_t a4,
                            std::int32_t a5) {
    std::int32_t second = *b + a5;
    std::int32_t first = a4 + *a;
    char* fn = self + 0x40;
    if (FnEmpty(fn)) sub_140b99cb0();
    return FnInvoker<std::uint64_t(void*, std::int32_t*, std::int32_t*)>(fn)(fn, &first, &second);
}

// 0x1408b8f60: (*fn)(key)->+4 == 6
bool sub_1408b8f60(char* fn, std::uint16_t key) {
    std::uint16_t k = key;
    if (FnEmpty(fn)) sub_140b99cb0();
    char* rec = FnInvoker<char*(void*, std::uint16_t*)>(fn)(fn, &k);
    return F<std::int32_t>(rec, 0x4) == 6;
}

// 0x1408b8f90: lambda: (host clock / period) & 1, period = item+0x6c.
// Captures [0] host (std::function at +0x80), [1] item.
std::uint32_t sub_1408b8f90(char** cl) {
    std::uint32_t period = F<std::uint32_t>(cl[1], 0x6c);
    char* fn = cl[0] + 0x80;
    if (FnEmpty(fn)) sub_140b99cb0();
    std::uint32_t clock = FnInvoker<std::uint32_t(void*)>(fn)(fn);
    if (period == 0) ThrowDivZero();
    return (clock / period) & 1;
}

// ---------------------------------------------------------------------------
// 0x1408b9020: relic draw.
void sub_1408b9020(std::uint32_t id, char* item, float x, float y, std::uint32_t color, std::uint32_t a6,
                   char* host) {
    if (FnEmpty(host)) ThrowRuntime(GB_GP(const char, 0x140ccb152));  // "Relic App owner unavailable"
    char* app = FnInvoker<char*(void*)>(host)(host);
    if (F<std::int32_t>(app, 0x8) <= 32) return;
    if (static_cast<std::uint8_t>(color) > 0xe0) {
        char* hdr = host + 0x88;
        char* v = nullptr;
        if (F<char*>(hdr, 0x8) != nullptr) {
            std::uint32_t key = sub_14073e870(item + 0x8);
            char* node = LowerBoundU32(hdr, key);
            if (node != hdr && !(key < F<std::uint32_t>(node, 0x20))) v = F<char*>(node, 0x28);
        }
        if (v == nullptr) ThrowRuntime(GB_GP(const char, 0x140ccb170));  // "Relic renderer tint owner unavailable"
        if (F<std::uint32_t>(v, 0x130) != 0) color = F<std::uint32_t>(v, 0x134);
    }
    std::uint32_t clock;
    if (id == 0x458714 || id == 0x45adc8) {
        clock = 0;
    } else {
        char* fn = host + 0x20;
        if (FnEmpty(fn)) ThrowRuntime(GB_GP(const char, 0x140ccb198));  // "Relic base clock owner unavailable"
        clock = *FnInvoker<std::uint32_t*(void*)>(fn)(fn);
    }
    std::uint64_t pos = Pack2(x, y);
    char* cam = host + 0x100;
    if (FnEmpty(cam) || FnInvoker<void*(void*)>(cam)(cam) == nullptr) {
        ThrowRuntime(GB_GP(const char, 0x140ccb1c0));  // "Relic camera owner unavailable"
    }
    std::uint32_t a = sub_14073e870(item + 0x60);
    std::uint32_t b = sub_14073e870(item + 0x64);
    std::uint64_t c = sub_14073e870(item + 0x68);
    std::uint64_t packed = (c << 32) | b;
    std::int32_t frame;
    std::int32_t mode;
    if (id == 0x458934) {
        frame = static_cast<std::int32_t>((clock / 200) & 1) + 2;
        mode = 2;
    } else if (id > 0x458934) {
        if (id == 0x45adc8) {
            mode = 1;
            frame = 2;
        } else {
            std::int32_t bit = static_cast<std::int32_t>((clock / 300) & 1);
            frame = (bit < 1 ? -1 : 0) & 3;
            mode = bit + 1;
        }
    } else if (id == 0x457a40) {
        frame = static_cast<std::int32_t>((clock / 200) & 1) + 5;
        mode = 0;
    } else {
        frame = static_cast<std::int32_t>((clock / 200) & 1) + 3;
        mode = 2;
        if (id == 0x458714) {
            frame = 1;
        } else {
            mode = 0;
        }
    }
    sub_1407a6a30(a, frame, mode, pos, packed, 2, color, 0, 0, a6, cam);
}

// 0x1408b9380: face draw from the animation frame table (+0xb8, index +0x90).
void sub_1408b9380(char* self, float x, float y, std::uint32_t a4, std::uint32_t a5, char* host) {
    std::uint64_t pos = Pack2(x, y);
    char* cam = host + 0x100;
    if (FnEmpty(cam) || FnInvoker<void*(void*)>(cam)(cam) == nullptr) {
        ThrowRuntime(GB_GP(const char, 0x140ccb1df));  // "Face camera owner unavailable"
    }
    std::uint64_t* frames = F<std::uint64_t*>(self, 0xb8);
    std::uint64_t idx = F<std::uint32_t>(self, 0x90);
    if (idx >= static_cast<std::uint64_t>(F<std::uint64_t*>(self, 0xc0) - frames)) {
        ThrowRuntime(GB_GP(const char, 0x140ccb200));  // "Face animation frame storage unavailable"
    }
    std::uint64_t fr = frames[idx];
    sub_1407a6a30(F<std::uint32_t>(self, 0x60), static_cast<std::int32_t>(fr),
                  static_cast<std::int32_t>(fr >> 32), pos, F<std::uint64_t>(self, 0x64), 2, a4, 0, 0, a5,
                  cam);
}

// 0x1408b94b0: hair renderer owner (host map at +0x88, key self+0x8).
void* sub_1408b94b0(char* self, char* host) {
    // "Hair renderer owner unavailable"
    return FindOwnerU32(host, 0x88, F<std::uint32_t>(self, 0x8), GB_GP(const char, 0x140ccb230));
}

// 0x1408b9570: hair renderer class (host map at +0xd8, key self+0x4) -> +0x38.
std::uint32_t sub_1408b9570(char* self, char* host) {
    // "Hair renderer class owner unavailable"
    char* v = FindOwnerU32(host, 0xd8, F<std::uint32_t>(self, 0x4), GB_GP(const char, 0x140ccb250));
    return F<std::uint32_t>(v, 0x38);
}

// 0x1408b9630: hair metadata pointer: std::function at host+0x2c0, else
// host map at +0x298 (key self+0x14).
void* sub_1408b9630(char* self, char* host) {
    std::uint32_t key = F<std::uint32_t>(self, 0x14);
    char* fn = host + 0x2c0;
    if (!FnEmpty(fn)) {
        std::uint32_t k = key;
        return FnInvoker<void*(void*, std::uint32_t*)>(fn)(fn, &k);
    }
    // "Hair metadata pointer unavailable"
    return FindOwnerU32(host, 0x298, key, GB_GP(const char, 0x140ccb278));
}

// 0x1408b9710: hair draw.
void sub_1408b9710(char* self, float x, float y, std::uint32_t a4, std::uint32_t a5, std::uint32_t a6,
                   std::uint32_t a7, char* host) {
    char* r = static_cast<char*>(sub_1408b94b0(self, host));
    std::uint64_t sc = F<std::uint64_t>(self, 0x64);
    float sx = BitsF(static_cast<std::uint32_t>(sc));
    float sy = BitsF(static_cast<std::uint32_t>(sc >> 32));
    float px = F<float>(r, 0x128) * 0.5f * sx + x;
    float t = 0.5f * F<float>(r, 0x12c) * sy;
    float py = t + (sy * -16.0f + y);
    sub_1407a6a30(F<std::uint32_t>(self, 0x60), static_cast<std::int32_t>(a4), static_cast<std::int32_t>(a5),
                  Pack2(px, py), sc, 2, a6, 0, 0, a7, host + 0x100);
}

// 0x1408b9800: hair render entry.
void sub_1408b9800(char* self, float x, float y, std::uint32_t color, std::uint32_t a5, char* host) {
    if (FnEmpty(host)) ThrowRuntime(GB_GP(const char, 0x140ccb29a));  // "Hair App owner unavailable"
    char* app = FnInvoker<char*(void*)>(host)(host);
    if (F<std::int32_t>(app, 0x8) <= 32) return;
    if (sub_14073e870(self + 0x60) == 0) {
        char* hdr = host + 0x268;
        char* v = nullptr;
        if (F<char*>(hdr, 0x8) != nullptr) {
            std::uint64_t key = reinterpret_cast<std::uint64_t>(self);
            char* node = LowerBoundU64(hdr, key);
            if (node != hdr && !(key < F<std::uint64_t>(node, 0x20))) v = F<char*>(node, 0x28);
        }
        if (v != nullptr) {
            sub_14079d940(v, host + 0x160);
        } else {
            sub_1408592a0(self, host + 0x1a0);
        }
    }
    char* r = static_cast<char*>(sub_1408b94b0(self, host));
    std::uint32_t tint = F<std::uint32_t>(r, 0x124);
    if (tint != 0) color = sub_1405c4660(color, tint);
    std::int32_t cls = sub_1408b9570(self, host);
    char* r2 = static_cast<char*>(sub_1408b94b0(self, host));
    std::uint32_t alpha = static_cast<std::uint8_t>(color);
    std::uint32_t ov = F<std::uint32_t>(r2, 0x130);
    if (cls > 1 && alpha > 0xe0) {
        color = 0xff00ff;
        if (ov != 0) color = F<std::uint32_t>(r2, 0x134);
    } else if (ov != 0 && alpha > 0xe0) {
        color = F<std::uint32_t>(r2, 0x134);
    }
    char* cam = host + 0x100;
    if (FnEmpty(cam) || FnInvoker<void*(void*)>(cam)(cam) == nullptr) {
        ThrowRuntime(GB_GP(const char, 0x140ccb2b5));  // "Hair camera owner unavailable"
    }
    void* meta = sub_1408b9630(self, host);
    std::uint8_t m37 = sub_14073eb40(meta, 0x25);
    std::uint8_t m36 = sub_14073eb40(meta, 0x24);
    sub_1408b9710(self, x, y, m36, m37, color, a5, host);
}

// 0x1408b9a80: clothing renderer owner (host map at +0x88, key self+0x8).
void* sub_1408b9a80(char* self, char* host) {
    // "Clothing renderer owner unavailable"
    return FindOwnerU32(host, 0x88, F<std::uint32_t>(self, 0x8), GB_GP(const char, 0x140ccb2d8));
}

// 0x1408b9b50: clothing camera (std::function at host+0x100).
void* sub_1408b9b50(char* host) {
    char* cam = host + 0x100;
    if (!FnEmpty(cam)) {
        void* c = FnInvoker<void*(void*)>(cam)(cam);
        if (c != nullptr) return c;
    }
    ThrowRuntime(GB_GP(const char, 0x140ccb300));  // "Clothing camera owner unavailable"
}

// _Rb_tree<u32, pair<const u32, T*>>::try_emplace(key, value) on the tree at
// tree (header tree+0x8, root +0x10, leftmost +0x18, rightmost +0x20, count
// +0x28), following libstdc++ _M_emplace_hint_unique with the lower_bound hint.
// Returns the node holding key, or the header when an equal node was reported
// but none exists (never in practice; the caller checks it).
static char* TryEmplaceU32(char* tree, std::uint32_t key, void* value, bool* inserted) {
    char* hdr = tree + 0x8;
    char* pos = LowerBoundU32(hdr, key);
    *inserted = false;
    if (pos != hdr && !(key < F<std::uint32_t>(pos, 0x20))) return pos;
    char* node = static_cast<char*>(sub_140af2030(0x30));
    F<std::uint32_t>(node, 0x20) = key;
    F<void*>(node, 0x28) = value;
    void* first;
    void* second;
    if (pos == hdr) {
        if (F<std::uint64_t>(tree, 0x28) != 0 && F<std::uint32_t>(F<char*>(tree, 0x20), 0x20) < key) {
            first = nullptr;
            second = F<char*>(tree, 0x20);
        } else {
            // _M_get_insert_unique_pos (inlined here in the original)
            char* x = F<char*>(tree, 0x10);
            char* y = hdr;
            bool comp = true;
            while (x != nullptr) {
                y = x;
                comp = key < F<std::uint32_t>(x, 0x20);
                x = comp ? F<char*>(x, 0x10) : F<char*>(x, 0x18);
            }
            char* j = y;
            bool done = false;
            if (comp) {
                if (j == F<char*>(tree, 0x18)) {
                    first = nullptr;
                    second = y;
                    done = true;
                } else {
                    j = static_cast<char*>(sub_140aec1b0(j));
                }
            }
            if (!done) {
                if (F<std::uint32_t>(j, 0x20) < key) {
                    first = nullptr;
                    second = y;
                } else {
                    first = j;
                    second = nullptr;
                }
            }
        }
    } else if (key < F<std::uint32_t>(pos, 0x20)) {
        if (pos == F<char*>(tree, 0x18)) {
            first = pos;
            second = pos;
        } else {
            char* before = static_cast<char*>(sub_140aec1b0(pos));
            if (F<std::uint32_t>(before, 0x20) < key) {
                if (F<void*>(before, 0x18) == nullptr) {
                    first = nullptr;
                    second = before;
                } else {
                    first = pos;
                    second = pos;
                }
            } else {
                B515PosPair res;
                sub_1407a9fa0(&res, tree, key);
                first = res.first;
                second = res.second;
            }
        }
    } else if (F<std::uint32_t>(pos, 0x20) < key) {
        if (pos == F<char*>(tree, 0x20)) {
            first = nullptr;
            second = pos;
        } else {
            char* after = static_cast<char*>(sub_140aec260(pos));
            if (key < F<std::uint32_t>(after, 0x20)) {
                if (F<void*>(pos, 0x18) == nullptr) {
                    first = nullptr;
                    second = pos;
                } else {
                    first = after;
                    second = after;
                }
            } else {
                B515PosPair res;
                sub_1407a9fa0(&res, tree, key);
                first = res.first;
                second = res.second;
            }
        }
    } else {
        first = pos;
        second = nullptr;
    }
    if (second != nullptr) {
        bool left = first != nullptr || second == hdr || key < F<std::uint32_t>(second, 0x20);
        sub_140aecde0(left, node, second, hdr);
        ++F<std::uint64_t>(tree, 0x28);
        *inserted = true;
        return node;
    }
    sub_140af1ff0(node, 0x30);
    return static_cast<char*>(first);
}

// 0x1408b9bd0: clothing surface state update + smoothing submission.
void sub_1408b9bd0(char* self, std::uint32_t value, std::uint8_t flag, char* host) {
    std::uint32_t key = F<std::uint32_t>(self, 0x60);
    char* hdr = host + 0x1a8;
    char* it = LowerBoundU32(hdr, key);
    // "Clothing surface state unavailable"
    const char* kState = GB_GP(const char, 0x140ccb328);
    if (it == hdr || key < F<std::uint32_t>(it, 0x20)) {
        char* fn = host + 0x1d0;
        if (FnEmpty(fn)) ThrowRuntime(kState);
        std::uint32_t k = key;
        void* v = FnInvoker<void*(void*, std::uint32_t*)>(fn)(fn, &k);
        if (v == nullptr) ThrowRuntime(kState);
        bool inserted;
        it = TryEmplaceU32(host + 0x1a0, key, v, &inserted);
        if (!inserted && it == hdr) ThrowRuntime(kState);
    }
    char* p = F<char*>(it, 0x28);
    if (p == nullptr) ThrowRuntime(kState);
    F<std::uint32_t>(p, 0) = value;
    if (F<void*>(p, 0x18) != nullptr) {
        std::uint32_t t = value;
        FnInvoker<void(void*, std::uint32_t*)>(p + 0x8)(p + 0x8, &t);
    }
    char* sub = host + 0x1f0;
    if (FnEmpty(sub)) ThrowRuntime(GB_GP(const char, 0x140ccb350));  // "Clothing smoothing submission unavailable"
    std::uint32_t k = key;
    std::uint8_t b = flag;
    FnInvoker<void(void*, std::uint32_t*, std::uint8_t*)>(sub)(sub, &k, &b);
}

// 0x1408ba100: clothing frame draw (frame table +0xb8/index +0x90, or
// +0xd0/index +0x94 for the second layer).
void sub_1408ba100(char* self, std::uint64_t* pos, std::uint64_t* scale, std::uint32_t color, std::uint32_t a5,
                   std::uint64_t* a6, std::uint8_t second, char* host) {
    char* vec;
    std::size_t idx_off;
    if (second != 0) {
        vec = self + 0xd0;
        idx_off = 0x94;
    } else {
        vec = self + 0xb8;
        idx_off = 0x90;
    }
    std::uint64_t idx = F<std::uint32_t>(self, idx_off);
    std::uint64_t* frames = F<std::uint64_t*>(vec, 0x0);
    if (idx >= static_cast<std::uint64_t>(F<std::uint64_t*>(vec, 0x8) - frames)) {
        ThrowRuntime(GB_GP(const char, 0x140ccb380));  // "Clothing frame storage unavailable"
    }
    std::uint64_t fr = frames[idx];
    sub_1407a6a30(F<std::uint32_t>(self, 0x60), static_cast<std::int32_t>(fr),
                  static_cast<std::int32_t>(fr >> 32), *pos, *scale, 2, color, 0, *a6, a5, host + 0x100);
}

// 0x1408ba210: shirt / clothing draw.  Clothing metadata records are 0x118
// bytes in a vector at (manager()->+0x8)+0x8.
void sub_1408ba210(char* self, float x, float y, std::uint32_t idx, std::uint32_t a5, std::uint32_t a6,
                   std::uint32_t a7, char* host) {
    // "Clothing metadata storage unavailable or invalidated"
    const char* kMeta = GB_GP(const char, 0x140ccb3d8);
    char* mfn = host + 0xb0;
    if (FnEmpty(mfn)) ThrowRuntime(GB_GP(const char, 0x140ccb3a8));  // "Shirt metadata manager owner unavailable"
    char* mgr = F<char*>(FnInvoker<char*(void*)>(mfn)(mfn), 0x8);
    if (mgr == nullptr) ThrowRuntime(kMeta);
    char* begin = F<char*>(mgr, 0x8);
    std::uint64_t index = idx;
    if (index >= static_cast<std::uint64_t>(F<char*>(mgr, 0x10) - begin) / 0x118) ThrowRuntime(kMeta);
    char* rec = begin + index * 0x118;
    std::uint32_t kind = sub_14073eba0(rec, 0x1c);
    std::uint32_t color;
    if (kind == 14) {
        color = a5;
        if (static_cast<std::uint8_t>(color) > 0xe0) {
            char* r = static_cast<char*>(sub_1408b9a80(self, host));
            if (F<std::uint32_t>(r, 0x130) != 0) color = F<std::uint32_t>(r, 0x134);
        }
    } else {
        color = a6;
        if (sub_14073e870(self + 0xa0) & 0x80) color = a5;
        if (static_cast<std::uint8_t>(color) > 0xe0) {
            char* r = static_cast<char*>(sub_1408b9a80(self, host));
            if (F<std::uint32_t>(r, 0x130) != 0) color = F<std::uint32_t>(r, 0x134);
            std::uint32_t t = kind - 20;
            if (t <= 0x13 && static_cast<std::uint8_t>(color) > 0xe0 && ((0xc0085u >> t) & 1) != 0) {
                if (FnEmpty(mfn)) sub_140b99cb0();
                char* mgr2 = F<char*>(FnInvoker<char*(void*)>(mfn)(mfn), 0x8);
                if (mgr2 == nullptr) ThrowRuntime(kMeta);
                char* begin2 = F<char*>(mgr2, 0x8);
                std::uint64_t next = static_cast<std::uint32_t>(idx + 1);
                if (next >= static_cast<std::uint64_t>(F<char*>(mgr2, 0x10) - begin2) / 0x118) ThrowRuntime(kMeta);
                std::uint32_t v = sub_14073eba0(begin2 + next * 0x118, 0x48);
                color = sub_1405c4660(v, a6);
            }
        }
    }
    std::uint64_t pos = Pack2(x, y);
    char* cam = host + 0x100;
    // "Clothing camera owner unavailable"
    const char* kCam = GB_GP(const char, 0x140ccb300);
    if (FnEmpty(cam) || FnInvoker<void*(void*)>(cam)(cam) == nullptr) ThrowRuntime(kCam);
    {
        std::uint64_t zero = 0;
        std::uint64_t sc = sub_14073e870(self + 0x64);
        sc |= static_cast<std::uint64_t>(sub_14073e870(self + 0x68)) << 32;
        std::uint64_t p = pos;
        sub_1408ba100(self, &p, &sc, color, a7, &zero, 0, host);
    }
    if (F<char*>(mgr, 0x8) != begin) ThrowRuntime(kMeta);
    if (index >= static_cast<std::uint64_t>(F<char*>(mgr, 0x10) - begin) / 0x118) ThrowRuntime(kMeta);
    std::uint32_t kind2 = sub_14073eba0(rec, 0x1c);
    if (kind2 == 0x13 || kind2 == 0x2d) {
        if (F<char*>(mgr, 0x8) != begin) ThrowRuntime(kMeta);
        if (index >= static_cast<std::uint64_t>(F<char*>(mgr, 0x10) - begin) / 0x118) ThrowRuntime(kMeta);
        std::int32_t v = static_cast<std::int32_t>(sub_14073eba0(rec, 0x6c));
        std::int32_t s = v / 10 + (v / 13) * 10;
        char* clk = host + 0x20;
        char* act = host + 0x180;
        if (FnEmpty(clk) || FnEmpty(act)) ThrowRuntime(GB_GP(const char, 0x140ccb410));  // "Shirt active timing owner unavailable"
        FnInvoker<void(void*)>(clk)(clk);
        if (FnEmpty(act)) sub_140b99cb0();
        std::int32_t t = FnInvoker<std::int32_t(void*)>(act)(act);
        float f = sub_1407a5d20(v, s + t);
        if (FnEmpty(cam) || FnInvoker<void*(void*)>(cam)(cam) == nullptr) ThrowRuntime(kCam);
        float g = 0.5f * (f + 1.0f) * 255.0f;
        std::uint32_t conv;
        if (g != g) {
            conv = 0;
        } else if (g >= 2147483648.0f) {
            conv = 0x7fffffffu;
        } else if (-2147483648.0f >= g) {
            conv = 0x80000000u;
        } else {
            conv = static_cast<std::uint32_t>(static_cast<std::int32_t>(g));
        }
        std::uint32_t color2 = (color & 0xffffff00u) + conv;
        std::uint64_t zero = 0;
        std::uint64_t sc = sub_14073e870(self + 0x64);
        sc |= static_cast<std::uint64_t>(sub_14073e870(self + 0x68)) << 32;
        std::uint64_t p = pos;
        sub_1408ba100(self, &p, &sc, color2, a7, &zero, 0, host);
        if ((sub_14073e870(self + 0xa0) & 0x10) == 0) return;
    } else {
        if ((sub_14073e870(self + 0xa0) & 0x10) == 0) return;
    }
    if (FnEmpty(cam) || FnInvoker<void*(void*)>(cam)(cam) == nullptr) ThrowRuntime(kCam);
    std::uint64_t zero = 0;
    std::uint32_t c = sub_14073e870(self + 0xa8);
    std::uint64_t sc = sub_14073e870(self + 0x64);
    sc |= static_cast<std::uint64_t>(sub_14073e870(self + 0x68)) << 32;
    std::uint64_t p = pos;
    sub_1408ba100(self, &p, &sc, c, a7, &zero, 1, host);
}

// 0x1408ba8a0: aura draw.
void sub_1408ba8a0(char* self, std::uint8_t flag, std::int32_t color_arg, char* host) {
    char* sheet = self + 0x60;
    if (sub_14073e870(sheet) == 0) {
        char* fn = host + 0x248;
        if (FnEmpty(fn)) ThrowRuntime(GB_GP(const char, 0x140ccb438));  // "Aura sheet manager unavailable"
        std::uint16_t key = 0x139c;
        std::uint8_t b = 0;
        std::uint32_t id = FnInvoker<std::uint32_t(void*, std::uint16_t*, std::uint8_t*)>(fn)(fn, &key, &b);
        sub_14079ce00(self, 0x60, id);
        char* setup = host + 0x288;
        if (FnEmpty(setup)) ThrowRuntime(GB_GP(const char, 0x140ccb458));  // "Aura surface setup unavailable"
        std::uint32_t k = id;
        std::uint32_t w = 0x40;
        std::uint32_t h = 0x40;
        FnInvoker<void(void*, std::uint32_t*, std::uint32_t*, std::uint32_t*)>(setup)(setup, &k, &w, &h);
        sub_14079d940(self, host + 0x208);
    }
    if (FnEmpty(host)) ThrowRuntime(GB_GP(const char, 0x140ccb477));  // "Aura App owner unavailable"
    char* app = FnInvoker<char*(void*)>(host)(host);
    std::int32_t ticks = F<std::int32_t>(app, 0x78);
    char* rend = static_cast<char*>(sub_1408b7740(self, host));
    std::uint32_t avatar_id = F<std::uint32_t>(rend, 0xdc);
    std::uint32_t px = sub_14073e870(self + 0x54);
    std::uint32_t py = sub_14073e870(self + 0x58);
    if (avatar_id != 0) {
        // "Aura avatar owner unavailable"
        char* av = FindOwnerU32(host, 0x168, avatar_id, GB_GP(const char, 0x140ccb492));
        void* found;
        {
            struct FnGuard {
                B515Function fn;
                ~FnGuard() {
                    if (fn.manager != nullptr) fn.manager(&fn, &fn, 3);
                }
            } g{{{av, nullptr}, &sub_1407983c0, reinterpret_cast<void*>(&sub_1407983b0)}};
            float x0 = F<float>(av, 0x28);
            float y0 = F<float>(av, 0x2c);
            alignas(16) float rect[4] = {x0, y0, F<float>(av, 0x30) + x0, F<float>(av, 0x34) + y0};
            found = sub_14079ca10(rect, &g.fn, host + 0x190, host + 0x308);
        }
        if (found != nullptr) {
            char* r2 = static_cast<char*>(sub_1408b7740(self, host));
            bool take = true;
            if (F<std::uint8_t>(r2, 0x139) == 0) {
                if (F<std::uint8_t>(r2, 0x138) != 9) {
                    take = false;
                } else {
                    std::uint16_t k = F<std::uint16_t>(found, 0x14);
                    if (k != 0x4e8 && k != 0x118) take = false;
                }
            }
            if (take) {
                char* hdr = host + 0x1b8;
                std::uint64_t key = reinterpret_cast<std::uint64_t>(found);
                char* node = hdr;
                if (F<char*>(hdr, 0x8) != nullptr) node = LowerBoundU64(hdr, key);
                if (node == hdr || key < F<std::uint64_t>(node, 0x20)) {
                    ThrowRuntime(GB_GP(const char, 0x140ccb4b0));  // "Aura tile coordinate owner unavailable"
                }
                px = static_cast<std::uint32_t>(sub_14079bf70(found, F<std::uint16_t>(node, 0x28)));
            }
        }
    }
    float vx = F<float>(self, 0x40);
    float angle;
    float sx;
    float sy;
    if (flag != 0) {
        float vy = F<float>(self, 0x4c);
        float len = __builtin_sqrtf(vy * vy + vx * vx);
        angle = atan2f(vx / len, vy / len) * 180.0f / 3.1415927f;
        sx = BitsF(sub_14073e870(self + 0x64)) * 1.1f;
        sy = BitsF(sub_14073e870(self + 0x68)) * 1.1f;
    } else {
        float vy = F<float>(self, 0x4c);
        sx = BitsF(sub_14073e870(self + 0x64)) * 1.1f;
        sy = BitsF(sub_14073e870(self + 0x68)) * 1.1f;
        float len = __builtin_sqrtf(vx * vx + vy * vy);
        angle = atan2f(vx / len, vy / len) * 180.0f / 3.1415927f;
    }
    std::int32_t phase = ticks / 160 % 4;
    char* cam = host + 0x100;
    // "Aura camera owner unavailable"
    const char* kCam = GB_GP(const char, 0x140ccb4d7);
    if (FnEmpty(cam) || FnInvoker<void*(void*)>(cam)(cam) == nullptr) ThrowRuntime(kCam);
    std::int32_t color = (color_arg != 0) ? color_arg : -1;
    std::uint64_t scale = Pack2(sx, sy);
    std::uint64_t pos = static_cast<std::uint64_t>(px) | (static_cast<std::uint64_t>(py) << 32);
    sub_1407a6de0(sub_14073e870(sheet), phase, static_cast<std::uint8_t>(flag ^ 1), pos, scale, color, angle, 0,
                  0, 0, cam);
    if (flag != 0) return;
    std::int32_t tenth = ticks / 10;
    std::int32_t e = static_cast<std::int32_t>(static_cast<float>(tenth));
    std::int32_t m = e % 200;
    float fm = static_cast<float>(m);
    float glow;
    if (m > 99) {
        glow = (fm - 100.0f) * -0.0009999997f + 0.95f;
    } else {
        glow = fm * 0.0009999997f + 0.85f;
    }
    if (color_arg != 0) return;
    float fx = BitsF(px);
    float fy = BitsF(py);
    float a = BitsF(sub_14073e870(self + 0x64));
    float b = BitsF(sub_14073e870(self + 0x68));
    float s = (a + b) * 0.5f;
    float gs = glow * s;
    std::uint64_t pos2 = Pack2(s * 2.0f + fx, s * 8.0f + fy);
    if (FnEmpty(cam) || FnInvoker<void*(void*)>(cam)(cam) == nullptr) ThrowRuntime(kCam);
    float rot = static_cast<float>(e % 360);
    sub_1407a6de0(sub_14073e870(sheet), 2, 2, pos2, Pack2(gs, gs), -1, rot, 0, 0, 0, cam);
}

// 0x1408bb0c0: distance between the points at indices i and j (x at i, y at i+4).
float sub_1408bb0c0(void* self, std::uint32_t i, std::uint32_t j) {
    float dx = BitsF(sub_1407c7fe0(self, i));
    dx = dx - BitsF(sub_1407c7fe0(self, j));
    float y0 = BitsF(sub_1407c7fe0(self, i + 4));
    float y1 = BitsF(sub_1407c7fe0(self, j + 4));
    float dy = y0 - y1;
    return __builtin_sqrtf(dy * dy + dx * dx);
}

}  // namespace gt::world

GB_HOOK(0x1408b6420, gt::world::sub_1408b6420)
GB_HOOK(0x1408b6b80, gt::world::sub_1408b6b80)
GB_HOOK(0x1408b7340, gt::world::PickVisualOnTheFlyLambda1_Manager)
GB_HOOK(0x1408b7380, gt::world::RenderHatLambda1_Manager)
GB_HOOK(0x1408b73c0, gt::world::PickVisualOnTheFlyLambda1_Invoke)
GB_HOOK(0x1408b73f0, gt::world::Lambda_1408b73f0_Invoke)
GB_HOOK(0x1408b7440, gt::world::Background_Wolf_Update)
GB_HOOK(0x1408b7740, gt::world::sub_1408b7740)
GB_HOOK(0x1408b7810, gt::world::sub_1408b7810)
GB_HOOK(0x1408b7940, gt::world::sub_1408b7940)
GB_HOOK(0x1408b7a70, gt::world::sub_1408b7a70)
GB_HOOK(0x1408b7c00, gt::world::sub_1408b7c00)
GB_HOOK(0x1408b7d90, gt::world::Background_Wolf_DrawHill)
GB_HOOK(0x1408b8370, gt::world::Background_Wolf_Render)
GB_HOOK(0x1408b8e60, gt::world::sub_1408b8e60)
GB_HOOK(0x1408b8ec0, gt::world::sub_1408b8ec0)
GB_HOOK(0x1408b8ef0, gt::world::sub_1408b8ef0)
GB_HOOK(0x1408b8f20, gt::world::sub_1408b8f20)
GB_HOOK(0x1408b8f60, gt::world::sub_1408b8f60)
GB_HOOK(0x1408b8f90, gt::world::sub_1408b8f90)
GB_HOOK(0x1408b9020, gt::world::sub_1408b9020)
GB_HOOK(0x1408b9380, gt::world::sub_1408b9380)
GB_HOOK(0x1408b94b0, gt::world::sub_1408b94b0)
GB_HOOK(0x1408b9570, gt::world::sub_1408b9570)
GB_HOOK(0x1408b9630, gt::world::sub_1408b9630)
GB_HOOK(0x1408b9710, gt::world::sub_1408b9710)
GB_HOOK(0x1408b9800, gt::world::sub_1408b9800)
GB_HOOK(0x1408b9a80, gt::world::sub_1408b9a80)
GB_HOOK(0x1408b9b50, gt::world::sub_1408b9b50)
GB_HOOK(0x1408b9bd0, gt::world::sub_1408b9bd0)
GB_HOOK(0x1408ba100, gt::world::sub_1408ba100)
GB_HOOK(0x1408ba210, gt::world::sub_1408ba210)
GB_HOOK(0x1408ba8a0, gt::world::sub_1408ba8a0)
GB_HOOK(0x1408bb0c0, gt::world::sub_1408bb0c0)
