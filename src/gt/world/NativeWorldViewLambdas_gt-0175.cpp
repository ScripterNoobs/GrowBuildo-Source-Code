// Batch gt-0175 (index 174): gt-app functions at 0x14026c430..0x14026f311,
// std::function invokers/managers of NativeWorldView lambdas (FishList, weather,
// background, music volume, remote-player smoothing, item labels, ...).
//
// Translated from out/cache/text.dis (objdump of .text) with the ida-full
// Hex-Rays output as a hint; every function was re-checked against the
// assembly (Hex-Rays dropped stack arguments, devirtualisation checks and
// the SIMD details of several of them).
//
// Layout notes (offsets only, no game meaning invented):
//  * std::function (GCC, 0x20 bytes): +0x00 functor storage (16 bytes),
//    +0x10 _M_manager(dst, src, op), +0x18 _M_invoker. op 3 == destroy.
//  * std::_Rb_tree: tree+0x08 header (+0x10 root, +0x18 leftmost,
//    +0x20 rightmost), tree+0x28 node count; node +0x10 left, +0x18 right,
//    +0x20 key.
//  * The map at NativeWorldView-like object R+0x78 (keys u32, nodes of 0x78
//    bytes) stores per-object smoothing state used by 0x14026d8c0:
//    +0x28 i32 id0, +0x2c i32 id1, +0x30/+0x38 position (double),
//    +0x40/+0x48 correction (double), +0x50/+0x58 velocity (double),
//    +0x60 u64 timestamp, +0x68 u64, +0x70 double duration.
//
// 0x14026eff0 is not converted: it contains a typed catch clause (calls a
// logger with the caught object's what()), whose catch type is only known
// through the original LSDA typeinfo (not mapped for new code).
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);                  // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                   // ~logic_error
void sub_140aa9330(void* self, const char* msg);                  // std::out_of_range(const char*)
void sub_140aa9490(void* self);                                   // ~out_of_range
void sub_140abd5c0(void* self, const char* msg);                  // std::runtime_error(const char*)
void sub_140abd840(void* self);                                   // ~runtime_error
void sub_140ac6080(void* self, const char* msg);                  // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                   // ~invalid_argument
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a80(const char* what);                // std::__throw_out_of_range
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);            // std::__throw_out_of_range_fmt
void* sub_140aec1b0(void* node);                                  // _Rb_tree_decrement
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void sub_140aecde0(bool insert_left, void* z, void* p, void* header);  // _Rb_tree_insert_and_rebalance
void sub_140acf650(void* str);                                    // std::string::~basic_string
double sin(double);                                               // CRT import (thunk 0x1409e1568)
int rand(void);                                                   // CRT import (thunk 0x1409e11d0)

// original code
char* sub_140008d50();                                            // app singleton
void* sub_1402c4840(void* sheet, std::uint32_t id, std::uint32_t b);
std::uint64_t sub_14035cbb0(void* owner, void* frame);
char* sub_14035d480(void* owner, std::uint32_t id);
std::uint64_t sub_14024ba80(void* dst, void* src, std::int32_t op);  // std::function manager
void sub_14024ba00();
void sub_140367200();
void sub_140368150();
void sub_14024e2e0();
void sub_14024e2c0();
void sub_140253df0();
char* sub_1401d0bb0(void* a, void* b);
char* sub_140242250(void* tree, void* hint, const std::int32_t** key);  // map emplace_hint
void sub_14080fc00();
void sub_14080fce0();
void sub_1408106c0();
void* sub_1405cfad0(void* db, void* name);                        // VariantDB::GetVar
void sub_140088ca0(void* signal_impl, void* variant);
std::uint64_t sub_1401e0c10(void* a, void* world, void* db, std::uint32_t k);
void* sub_140814440(void* p);
std::uint64_t sub_140793310(void* p, std::uint32_t v);
void* sub_14088c4d0(void* p, std::uint32_t flag, void* q);
std::uint64_t sub_14088c630(void* p, std::uint32_t flag, void* q);
std::uint32_t sub_14073eba0(void* p, std::int32_t what);
float sub_1401912c0(float a, float b);
void sub_1401dbb50(void* r, void* c3, void* c4, void* obj, std::uint32_t z, float* a, float* b,
                   float x, float y, float w);
struct GbPosPair {
    char* first;   // x
    char* second;  // parent
};
GbPosPair* sub_140253a90(GbPosPair* out, void* tree, std::uint32_t key);  // _M_get_insert_unique_pos
void sub_1402c43f0(void* p);
void sub_1401cdf70(void* a, void* b, void* c, void* d);  // returns nothing meaningful
std::uint64_t sub_1401e6910(void* a, std::uint32_t b, std::uint32_t c, std::uint32_t d, std::uint32_t e);
std::uint64_t sub_140191e90(void* a, void* b, void* c, std::uint32_t d);
std::uint32_t sub_1401da490(void* a, void* b, void* c, void* tile, std::uint32_t sel, void* yoff, void* a7,
                            float f8, float f9, float f10);
std::uint32_t sub_1405ccfa0(std::int32_t a);
char* sub_14062d9c0(void* p);
void* sub_14078cfa0(void* out_str, void* item, std::uint32_t count);
float* sub_1405c8140(float* out, void* font, void* str, float scale);
std::uint64_t sub_1405cbd50(void* font, float x, float y, void* str, float scale, std::uint32_t color,
                            void* a7, void* a8);
std::uint64_t sub_1405cae20(void* font, float x, float y, void* str, float scale, std::uint32_t color,
                            void* a7, void* a8);
void sub_1401d8ec0(void* p);
void sub_140385a00(void* p, void* fn);
std::uint64_t sub_1401e84a0(void* a, void* b, void* c, void* d);
std::uint64_t sub_140415020(void* a, void* b, void* c, std::uint32_t d, std::int32_t e);
void sub_1402379d0(void* a, void* b, void* c);
void* sub_1401e5cb0(void* out_vec, void* p);
void sub_1401e2b50(void* a, void* b, void* c, void* d);
void sub_1401c0dc0(void* a, void* b, void* c, void* d, std::uint32_t e);
std::uint64_t sub_140353a20(void* a, void* b, void* c);
void sub_1401ed840(void* a, float x, float y, void* d);  // returns nothing meaningful
void* sub_1401e8960(void* out, std::uint64_t a, void* b, std::uint32_t c, std::uint32_t d, std::uint32_t e,
                    std::uint32_t f);
void sub_140191640(void* dst, const void* src);
void sub_140191790(void* p);
}

namespace gt::world {

namespace {

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

using Manager = std::uint64_t (*)(void* dst, void* src, std::int32_t op);

// Local std::function (GCC layout); destroyed like ~function().
struct FnTemp {
    void* storage[2];  // +0x00
    Manager mgr;       // +0x10
    void* inv;         // +0x18
    ~FnTemp() {
        if (mgr != nullptr) mgr(storage, storage, 3);
    }
};
static_assert(sizeof(FnTemp) == 0x20);

// std::__cxx11::string storage (destroyed by the original out-of-line dtor).
struct StdStr {
    char* p;            // +0x00
    std::uint64_t len;  // +0x08
    union {
        char buf[16];       // +0x10
        std::uint64_t cap;  // +0x10
    };
    ~StdStr() { sub_140acf650(this); }
};
static_assert(sizeof(StdStr) == 0x20);

// Inline-constructed SSO string; destroyed inline (operator delete if heap).
struct LocalStr {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
    ~LocalStr() {
        if (p != buf) sub_140af1ff0(p, cap + 1);
    }
};
static_assert(sizeof(LocalStr) == 0x20);

[[noreturn]] void ThrowLogic(const char* msg) {
    void* e = sub_140af2120(16);
    try {
        sub_140aa5ba0(e, msg);
    } catch (...) {
        sub_140af2410(e);
        throw;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* e = sub_140af2120(16);
    try {
        sub_140aa9330(e, msg);
    } catch (...) {
        sub_140af2410(e);
        throw;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

[[noreturn]] void ThrowRuntime(const char* msg) {
    void* e = sub_140af2120(16);
    try {
        sub_140abd5c0(e, msg);
    } catch (...) {
        sub_140af2410(e);
        throw;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

[[noreturn]] void ThrowInvalidArg(const char* msg) {
    void* e = sub_140af2120(16);
    try {
        sub_140ac6080(e, msg);
    } catch (...) {
        sub_140af2410(e);
        throw;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// The renderer tick shared by several lambdas: stamp the app frame counter,
// call the std::function at +0x720 and keep lanes 0,1 of its first and lanes
// 2,3 of its second 16-byte block at +0xa50 (shufps 0xe4).
inline void RefreshA50(char* o) {
    char* app = sub_140008d50();
    F<std::uint32_t>(o, 0xa28) = F<std::uint32_t>(app, 0xe59c);
    if (F<void*>(o, 0x730) == nullptr) sub_140b99cb0();
    const char* r = F<const char* (*)(void*)>(o, 0x738)(o + 0x720);
    std::uint64_t lo, hi;
    std::memcpy(&lo, r, 8);
    std::memcpy(&hi, r + 0x18, 8);
    F<std::uint64_t>(o, 0xa50) = lo;
    F<std::uint64_t>(o, 0xa58) = hi;
}

// Tree helpers (unsigned 32-bit keys at node +0x20).
inline char* Left(char* n) { return F<char*>(n, 0x10); }
inline char* Right(char* n) { return F<char*>(n, 0x18); }
inline std::uint32_t KeyU(char* n) { return F<std::uint32_t>(n, 0x20); }

inline char* LowerBoundU(char* header, char* x, std::uint32_t k) {
    char* y = header;
    while (x != nullptr) {
        if (KeyU(x) < k) {
            x = Right(x);
        } else {
            y = x;
            x = Left(x);
        }
    }
    return y;
}

// _Rb_tree::_M_get_insert_unique_pos (inlined form), tree = &_M_impl.
GbPosPair InsertUniquePosU(char* tree, std::uint32_t k) {
    char* header = tree + 8;
    char* x = F<char*>(tree, 0x10);
    char* y = header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < KeyU(x);
        x = comp ? Left(x) : Right(x);
    }
    char* j = y;
    if (comp) {
        if (j == F<char*>(tree, 0x18)) return {nullptr, y};
        j = static_cast<char*>(sub_140aec1b0(j));
    }
    if (KeyU(j) < k) return {nullptr, y};
    return {j, nullptr};
}

GbPosPair InsertUniquePosA(char* tree, std::uint32_t k) {
    GbPosPair r;
    sub_140253a90(&r, tree, k);
    return r;
}

// _Rb_tree::_M_get_insert_hint_unique_pos.
template <GbPosPair (*Fallback)(char*, std::uint32_t)>
GbPosPair InsertHintUniquePosU(char* tree, char* pos, std::uint32_t k) {
    char* header = tree + 8;
    if (pos == header) {
        if (F<std::uint64_t>(tree, 0x28) != 0 && KeyU(F<char*>(tree, 0x20)) < k)
            return {nullptr, F<char*>(tree, 0x20)};
        return Fallback(tree, k);
    }
    if (k < KeyU(pos)) {
        if (pos == F<char*>(tree, 0x18)) return {pos, pos};
        char* before = static_cast<char*>(sub_140aec1b0(pos));
        if (KeyU(before) < k) {
            if (Right(before) == nullptr) return {nullptr, before};
            return {pos, pos};
        }
        return Fallback(tree, k);
    }
    if (KeyU(pos) < k) {
        if (pos == F<char*>(tree, 0x20)) return {nullptr, F<char*>(tree, 0x20)};
        char* after = static_cast<char*>(sub_140aec260(pos));
        if (k < KeyU(after)) {
            if (Right(pos) == nullptr) return {nullptr, pos};
            return {after, after};
        }
        return Fallback(tree, k);
    }
    return {pos, nullptr};
}

// Inserts node z (key k) at hint; returns the node holding k (z or existing).
template <GbPosPair (*Fallback)(char*, std::uint32_t)>
char* EmplaceHintU(char* tree, char* hint, char* z, std::uint32_t k, std::uint64_t node_size) {
    char* header = tree + 8;
    GbPosPair r = InsertHintUniquePosU<Fallback>(tree, hint, k);
    if (r.second != nullptr) {
        bool left = r.first != nullptr || r.second == header || k < KeyU(r.second);
        sub_140aecde0(left, z, r.second, header);
        ++F<std::uint64_t>(tree, 0x28);
        return z;
    }
    sub_140af1ff0(z, node_size);
    return r.first;
}

inline double MinSd(double a, double b) { return a < b ? a : b; }  // minsd a, b
inline double MaxSd(double a, double b) { return a > b ? a : b; }  // maxsd a, b

std::uint32_t BgColor(std::uint32_t c, std::uint8_t inv) {
    std::uint32_t g = (c >> 8) & 0xffu;
    std::uint32_t b = (c >> 16) & 0xffu;
    std::uint32_t a = c >> 24;
    if (inv != 0) {
        a ^= 0xffu;
        b ^= 0xffu;
        g ^= 0xffu;
    }
    if (g <= 0x13 && b <= 0x13 && a <= 0x13) {
        if (b != 0) return (g | a) == 0 ? 0x001400ffu : 0x141414ffu;
        if (g != 0 && a == 0) return 0x14ffu;
        return 0x141414ffu;
    }
    return (b << 16) | (g << 8) | (a << 24) | 0xffu;
}

constexpr double kPi = 3.141592653589793;  // 0x140c0a8a8

}  // namespace

// 0x14026c430: FishList lambda: frame lookup on the tile sheet (+0x1958),
// drawn through the owner (+0x1900).
std::uint64_t FishListTileSheet_14026c430(char** fn, const std::uint16_t* id, const std::uint8_t* b) {
    char* self = *fn;
    std::uint32_t vb = *b;
    std::uint32_t vid = *id;
    void* owner = F<void*>(self, 0x1900);
    void* sheet;
    if (owner == nullptr || (sheet = F<void*>(self, 0x1958)) == nullptr)
        ThrowLogic(GB_GP(const char, 0x140c06298));  // "FishList tile sheet owner unavailable"
    void* frame = sub_1402c4840(sheet, vid, vb);
    return sub_14035cbb0(owner, frame);
}

// 0x14026c4c0: frame lookup, returns the u32 at +0x74 (0 when absent).
std::uint32_t FrameField74_14026c4c0(void** fn, const std::uint16_t* id) {
    char* r = static_cast<char*>(sub_1402c4840(*fn, *id, 0));
    if (r == nullptr) return 0;
    return F<std::uint32_t>(r, 0x74);
}

// 0x14026c4f0: FishList surface lambda: invokes the surface's std::function
// (at +0x8) with the int argument.
std::uint64_t FishListSurface_14026c4f0(char** fn, const std::uint32_t* id, const std::uint32_t* v) {
    char* self = *fn;
    std::uint32_t val = *v;
    std::uint32_t vid = *id;
    void* owner = F<void*>(self, 0x1900);
    if (owner == nullptr) ThrowLogic(GB_GP(const char, 0x140c062c0));  // "FishList surface owner unavailable"
    char* f = sub_14035d480(owner, vid);
    std::uint32_t arg = val;
    if (F<void*>(f, 0x18) == nullptr) sub_140b99cb0();
    return F<std::uint64_t (*)(void*, std::uint32_t*)>(f, 0x20)(f + 8, &arg);
}

// 0x14026c580: renderer refresh of self+0x1940, then fills the view block at
// self+0x9b8 and returns its address.
char* ViewBlock_14026c580(char** fn) {
    char* o = F<char*>(*fn, 0x1940);
    RefreshA50(o);
    char* self = *fn;
    float a = F<float>(self, 0x1a80);
    float t = F<float>(self, 0x1aa4);
    F<std::uint64_t>(self, 0x9c8) = 0;
    char* blk = self + 0x9b8;
    float s = F<float>(blk, 0x10e8);
    std::int32_t i1 = *GB_G(std::int32_t*, 0x140d099b0);
    F<float>(blk, 0x0) = s;
    F<float>(blk, 0x4) = t;
    F<float>(blk, 0x8) = a;
    F<float>(blk, 0xc) = a;
    std::int32_t i0 = *GB_G(std::int32_t*, 0x140d099a0);
    float q0 = static_cast<float>(i0) / a;
    float q1 = static_cast<float>(i1) / a;
    F<float>(blk, 0x18) = q0;
    F<float>(blk, 0x1c) = q1;
    return blk;
}

// 0x14026c660: renderer refresh of the captured object; returns capture[1]+0x1960.
char* Refresh_14026c660(char** fn) {
    char* o = fn[0];
    RefreshA50(o);
    return fn[1] + 0x1960;
}

// 0x14026c6c0 / 0x14026c720: renderer refresh of self+0x1940; returns it+0xa28.
char* Refresh_14026c6c0(char** fn) {
    char* o = F<char*>(*fn, 0x1940);
    RefreshA50(o);
    return o + 0xa28;
}
char* Refresh_14026c720(char** fn) {
    char* o = F<char*>(*fn, 0x1940);
    RefreshA50(o);
    return o + 0xa28;
}

// 0x14026c780: FishList sprite lambda: returns (hidden result) a pair of
// std::function, the first cloned from a lambda capturing self, the second
// capturing self+0x1900.
void** FishListSprite_14026c780(void** out, char** fn) {
    char* self = *fn;
    char* owner = F<char*>(self, 0x1900);
    if (owner == nullptr) ThrowLogic(GB_GP(const char, 0x140c062e8));  // "FishList sprite owner unavailable"
    void* src[2] = {self, nullptr};
    out[2] = nullptr;
    out[6] = nullptr;
    out[0] = nullptr;
    out[1] = nullptr;
    out[4] = nullptr;
    out[5] = nullptr;
    void* tmp[2] = {nullptr, nullptr};
    sub_14024ba80(tmp, src, 2);
    out[0] = tmp[0];
    out[1] = tmp[1];
    out[2] = GB_G(void*, 0x140c0a898);  // sub_14024ba80
    out[3] = reinterpret_cast<void*>(&sub_14024ba00);
    out[4] = owner;
    out[5] = nullptr;
    out[6] = GB_G(void*, 0x140c0a8a0);  // sub_140367200
    out[7] = reinterpret_cast<void*>(&sub_140368150);
    return out;
}

// 0x14026c890: sin(2*pi * (a % b) / b) as float.
float Wave_14026c890(void*, const std::uint32_t* period, const std::uint32_t* t) {
    std::uint32_t b = *period;
    std::uint32_t a = *t;
    std::uint32_t rem = a % b;
    float fb = static_cast<float>(static_cast<std::int32_t>(b));
    float fr = static_cast<float>(static_cast<std::int32_t>(rem));
    float q = fr / fb;
    double d = static_cast<double>(q) * kPi;
    d = d + d;
    return static_cast<float>(sin(d));
}

// 0x14026c8d0: forwards to 0x1401d0bb0(capture, a2).
char* Forward_14026c8d0(void** fn, void* a2) { return sub_1401d0bb0(*fn, a2); }

// 0x14026c8e0: map<int, T*> (+0x78 of the 0x1401d0bb0 result) find -> value or 0.
std::uint64_t MapFind_14026c8e0(void** fn, const std::int32_t* key) {
    std::int32_t k = *key;
    char* m = sub_1401d0bb0(*fn, const_cast<std::int32_t*>(key));
    char* x = F<char*>(m, 0x80);
    if (x == nullptr) return 0;
    char* header = m + 0x78;
    char* y = header;
    while (x != nullptr) {
        if (k > F<std::int32_t>(x, 0x20)) {
            x = Right(x);
        } else {
            y = x;
            x = Left(x);
        }
    }
    if (header == y || k < F<std::int32_t>(y, 0x20)) return 0;
    return F<std::uint64_t>(y, 0x28);
}

// 0x14026c960: map<unsigned, T*>::at(+0x1018), then ++map<int, ...>[T->+0x50]
// (+0x1c10, value counter at node+0x24).
std::uint64_t CountRef_14026c960(char** fn, const std::uint32_t* key) {
    char* s = *fn;
    char* x = F<char*>(s, 0x1028);
    if (x != nullptr) {
        std::uint32_t k = *key;
        char* header = s + 0x1020;
        char* y = LowerBoundU(header, x, k);
        if (header != y && !(k < KeyU(y))) {
            char* v = F<char*>(y, 0x28);
            char* header2 = s + 0x1c18;
            char* p = header2;
            char* x2 = F<char*>(s, 0x1c20);
            if (x2 != nullptr) {
                std::int32_t k2 = F<std::int32_t>(v, 0x50);
                while (x2 != nullptr) {
                    if (k2 > F<std::int32_t>(x2, 0x20)) {
                        x2 = Right(x2);
                    } else {
                        p = x2;
                        x2 = Left(x2);
                    }
                }
                if (header2 != p && !(k2 < F<std::int32_t>(p, 0x20))) {
                    ++F<std::uint32_t>(p, 0x24);
                    return static_cast<std::uint32_t>(k2);
                }
            }
            const std::int32_t* kp = &F<std::int32_t>(v, 0x50);
            char* r = sub_140242250(s + 0x1c10, p, &kp);
            ++F<std::uint32_t>(r, 0x24);
            return reinterpret_cast<std::uint64_t>(r);
        }
    }
    sub_140b99a80(GB_GP(const char, 0x140c0630a));  // "map::at"
}

// 0x14026ca70: native particle actor of the object with id arg->+0x50.
std::uint64_t ParticleActor_14026ca70(char** fn, char* obj) {
    char* s = *fn;
    char* x = F<char*>(s, 0x1b20);
    if (x != nullptr) {
        char* header = s + 0x1b18;
        std::int32_t k = F<std::int32_t>(obj, 0x50);
        char* y = header;
        while (x != nullptr) {
            if (F<std::int32_t>(x, 0x20) < k) {
                x = Right(x);
            } else {
                y = x;
                x = Left(x);
            }
        }
        if (header != y && k >= F<std::int32_t>(y, 0x20)) {
            std::uint64_t r = F<std::uint64_t>(F<char*>(y, 0x28), 0x12b8);
            if (r != 0) return r;
        }
    }
    ThrowOutOfRange(GB_GP(const char, 0x140c06318));  // "native particle actor unavailable"
}

// 0x14026cb30: sets an owner word of the forced background (+0x9a8 -> +0xb98);
// the Haze/Pineapple setters (vtable slot 0x50) are devirtualised.
std::uint64_t BgOwnerWord_14026cb30(char** fn, const std::uint32_t* idx, const std::uint32_t* val) {
    char* bg = F<char*>(*fn, 0x9a8);
    if (bg == nullptr) return 0;
    char* o = F<char*>(bg, 0xb98);
    if (o == nullptr) return reinterpret_cast<std::uint64_t>(bg);
    void* vf = F<void*>(F<char*>(o, 0), 0x50);
    std::uint32_t v = *val;
    std::uint32_t i = *idx;
    if (vf == reinterpret_cast<void*>(&sub_14080fc00)) {
        if (i > 0x180) ThrowOutOfRange(GB_GP(const char, 0x140c0633a));  // "Haze owner word"
    } else if (vf == reinterpret_cast<void*>(&sub_14080fce0)) {
        if (i > 0xa0) ThrowOutOfRange(GB_GP(const char, 0x140c0634a));  // "Pineapple owner word"
    } else {
        return reinterpret_cast<std::uint64_t (*)(void*, std::uint32_t, std::uint32_t)>(vf)(o, i, v);
    }
    F<std::uint32_t>(o, 0x10 + static_cast<std::uint64_t>(i)) = v;
    return reinterpret_cast<std::uint64_t>(vf);
}

// 0x14026cc10: weather particle map (+0x970) -> +0x38.
std::uint64_t WeatherParticleMap_14026cc10(char** fn) {
    char* m = F<char*>(*fn, 0x970);
    if (m == nullptr) ThrowRuntime(GB_GP(const char, 0x140c06360));  // "Weather particle map unavailable"
    return F<std::uint64_t>(m, 0x38);
}

// 0x14026cc80: background sheet -> u32 +0x74.
std::uint32_t BgSheetField_14026cc80(void*, char* const* sheet) {
    char* p = *sheet;
    if (p == nullptr) ThrowRuntime(GB_GP(const char, 0x140c06388));  // "original background sheet unavailable"
    return F<std::uint32_t>(p, 0x74);
}

// 0x14026cce0: anchor of an object: the actor's override (+0x104c, when its
// state byte +0x1054 is 6) or obj+0x50 + obj+0x58*0.5 (two floats in rax).
std::uint64_t Anchor_14026cce0(char** fn) {
    char* cap = *fn;
    char* s = F<char*>(cap, 0x10);
    char* obj = *F<char**>(cap, 8);
    char* x = F<char*>(s, 0x1b20);
    if (x != nullptr) {
        char* header = s + 0x1b18;
        std::int32_t k = F<std::int32_t>(obj, 0x48);
        char* y = header;
        while (x != nullptr) {
            if (k > F<std::int32_t>(x, 0x20)) {
                x = Right(x);
            } else {
                y = x;
                x = Left(x);
            }
        }
        if (header != y && k >= F<std::int32_t>(y, 0x20)) {
            char* e = F<char*>(F<char*>(y, 0x28), 0x12b8);
            if (e != nullptr && F<std::uint8_t>(e, 0x1054) == 6) return F<std::uint64_t>(e, 0x104c);
        }
    }
    float r[2];
    r[0] = F<float>(obj, 0x58) * 0.5f + F<float>(obj, 0x50);
    r[1] = F<float>(obj, 0x5c) * 0.5f + F<float>(obj, 0x54);
    std::uint64_t out;
    std::memcpy(&out, r, 8);
    return out;
}

// 0x14026cdb0: instrument renderer check: refresh, then require +0xa2c ==
// 0x6000000; returns 0x600007c.  A temporary std::function (manager
// 0x14024c170 from 0x140c0a8c0, invoker 0x14024e2e0) lives across the refresh.
std::uint32_t InstrumentRenderer_14026cdb0(char** fn) {
    char* o = *fn;
    std::uint32_t v;
    {
        FnTemp tmp{{o, nullptr}, GB_G(Manager, 0x140c0a8c0), reinterpret_cast<void*>(&sub_14024e2e0)};
        RefreshA50(o);
        v = F<std::uint32_t>(o, 0xa2c);
    }
    if (v != 0x6000000u) ThrowLogic(GB_GP(const char, 0x140c063b0));  // "instrument renderer owner unavailable"
    return 0x600007cu;
}

// 0x14026ced0: find the actor whose packed id (u16 +0x111c, u8 +0x111e,
// u8 +0x111f) equals the argument; returns its +0x12b8 -> +0x28.
std::uint32_t RemoteJumpParent_14026ced0(char** fn, const std::uint32_t* id) {
    char* s = *fn;
    std::uint32_t k = *id;
    char* header = s + 0x1b18;
    for (char* n = F<char*>(s, 0x1b28); n != header; n = static_cast<char*>(sub_140aec260(n))) {
        char* e = F<char*>(n, 0x28);
        char* d = F<char*>(e, 0x1470);
        char* q = F<char*>(d, 0x1200);
        if (q == nullptr) q = d;
        std::uint32_t pk = static_cast<std::uint32_t>(F<std::uint16_t>(q, 0x111c)) |
                           (static_cast<std::uint32_t>(F<std::uint8_t>(q, 0x111e)) << 16) |
                           (static_cast<std::uint32_t>(F<std::uint8_t>(q, 0x111f)) << 24);
        if (k == pk) return F<std::uint32_t>(F<char*>(e, 0x12b8), 0x28);
    }
    ThrowOutOfRange(GB_GP(const char, 0x140c063d8));  // "remote jump particle parent unavailable"
}

namespace {
float MusicVolume(char** fn) {
    char* db = F<char*>(*fn, 0x1a10);
    if (db == nullptr) return 0.0f;
    LocalStr s;
    s.p = s.buf;
    std::memcpy(s.buf, "music_vol", 10);
    s.len = 9;
    char* v = static_cast<char*>(sub_1405cfad0(db, &s));
    float r;
    if (F<std::uint32_t>(v, 0) != 0) {
        r = F<float>(v, 0x10);
    } else {
        char* sig = F<char*>(v, 0x40);
        F<std::uint32_t>(v, 0) = 1;
        F<std::uint32_t>(v, 0x10) = 0;
        if (sig != nullptr) {
            sub_140088ca0(F<void*>(sig, 8), v);
            r = F<float>(v, 0x10);
        } else {
            r = 0.0f;
        }
    }
    return r;
}
}  // namespace

// 0x14026cfa0 / 0x14026d090: VariantDB "music_vol" (float, created as 0.0).
float MusicVolume_14026cfa0(char** fn) { return MusicVolume(fn); }
float MusicVolume_14026d090(char** fn) { return MusicVolume(fn); }

// 0x14026d180: WorldRenderer background: needs the item database (capture[2]
// std::function at +0x20) and a live world (capture[1] std::function, +0x18c).
std::uint64_t BgSetup_14026d180(char** fn, const std::uint32_t* arg) {
    char* cap = *fn;
    std::uint32_t k = *arg;
    char* fdb = F<char*>(cap, 0x10);
    void* ctx = F<void*>(cap, 0);
    void* db;
    if (F<void*>(fdb, 0x30) == nullptr || (db = F<void* (*)(void*)>(fdb, 0x38)(fdb + 0x20)) == nullptr)
        ThrowInvalidArg(GB_GP(const char, 0x140c06400));  // "...: item database unavailable"
    char* fw = F<char*>(cap, 8);
    char* w;
    if (F<void*>(fw, 0x10) == nullptr || (w = F<char* (*)(void*)>(fw, 0x18)(fw)) == nullptr ||
        F<std::uint8_t>(w, 0x18c) == 0)
        ThrowInvalidArg(GB_GP(const char, 0x140c06438));  // "...: live world unavailable"
    return sub_1401e0c10(ctx, w, db, k);
}

// 0x14026d250: Background_Pineapple::SetupSpecific path: devirtualised call
// of vtable slot 0x88 (0x1408106c0 inlined).
std::uint64_t BgPineappleSetup_14026d250(void** fn, void*, const std::uint32_t* a3, const std::uint32_t* a4,
                                         const std::uint32_t* a5, const float* a6) {
    std::uint32_t v4 = *a4;
    std::uint32_t v3 = *a3;
    float f6 = *a6;
    std::uint32_t v5 = *a5;
    char* bg = F<char*>(fn[0], 0x9a8);
    if (bg == nullptr) ThrowLogic(GB_GP(const char, 0x140c06470));  // "Background_Pineapple::SetupSpecific: ..."
    char* fdb = static_cast<char*>(fn[1]);
    void* db;
    if (F<void*>(fdb, 0x30) == nullptr || (db = F<void* (*)(void*)>(fdb, 0x38)(fdb + 0x20)) == nullptr)
        ThrowInvalidArg(GB_GP(const char, 0x140c06400));  // "...: item database unavailable"
    F<void*>(bg, 0xac8) = db;
    char* o = static_cast<char*>(sub_140814440(bg + 0xb98));
    void* vf = F<void*>(F<char*>(o, 0), 0x88);
    if (vf != reinterpret_cast<void*>(&sub_1408106c0))
        return reinterpret_cast<std::uint64_t (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t, float)>(vf)(
            o, v3, v4, v5, f6);
    F<std::uint8_t>(o, 0x84) = static_cast<std::uint8_t>(v4);
    F<std::uint8_t>(o, 0x86) = static_cast<std::uint8_t>(v5);
    F<std::uint32_t>(o, 0x80) = v3;
    std::uint32_t flag;
    if (v3 != 0) {
        if (F<void*>(o, 0x210) == nullptr) sub_140b99cb0();
        void* p = F<void* (*)(void*)>(o, 0x218)(o + 0x200);
        std::uint32_t cur = F<std::uint32_t>(o, 0x80);
        if (F<void*>(o, 0x230) != nullptr) {
            std::uint32_t t = cur;
            F<void (*)(void*, std::uint32_t*)>(o, 0x238)(o + 0x220, &t);
        }
        if (sub_140793310(p, cur) != 0) {
            flag = static_cast<std::uint32_t>(~F<std::uint8_t>(o, 0x80)) & 1u;
            goto setup;
        }
    }
    F<std::uint32_t>(o, 0x80) = 2;
    flag = 1;
setup:
    F<std::uint8_t>(o, 0x85) = 0;
    F<std::uint32_t>(o, 0x98) = 0;
    F<float>(o, 0x9c) = f6;
    void* pal = sub_14088c4d0(o + 0x10, flag, o + 0xe0);
    std::uint32_t c1 = sub_14073eba0(pal, 0x48);
    std::uint8_t inv = F<std::uint8_t>(o, 0x86);
    F<std::uint32_t>(o, 0x90) = BgColor(c1, inv);
    std::uint32_t c2 = sub_14073eba0(pal, 0x4c);
    F<std::uint32_t>(o, 0x94) = BgColor(c2, inv);
    return sub_14088c630(o + 0x10, 1, o + 0xe0);
}

// 0x14026d5c0: std::array<T, 512>::at (stride 0x38, base +0x1f10) -> u32.
std::uint32_t ArrayAt_14026d5c0(void** fn, const std::int32_t* idx) {
    std::int64_t i = *idx;
    char* o = static_cast<char*>(*fn);
    if (static_cast<std::uint64_t>(i) > 0x1ff)
        sub_140b99ad0(GB_GP(const char, 0x140c064c8), static_cast<std::uint64_t>(i), static_cast<std::uint64_t>(0x200));
    return F<std::uint32_t>(o, 0x1f10 + static_cast<std::uint64_t>(i) * 0x38);
}

// 0x14026d600: fade alpha of vector element *idx: fades out over 1000 ms
// after +0x18 (flag bit 0 of +0xd), or eases in over 630 ms after +0x14.
// A local std::function (manager 0x14024bf10, invoker 0x140253df0) yields
// the current time.
float FadeAlpha_14026d600(void** fn, const std::uint64_t* idx) {
    FnTemp clock{{nullptr, nullptr}, GB_G(Manager, 0x140c0a8d8), reinterpret_cast<void*>(&sub_140253df0)};
    using Inv = std::uint32_t (*)(void*);
    char** vec = static_cast<char**>(*fn);
    std::uint64_t i = *idx;
    std::uint64_t size = static_cast<std::uint64_t>(static_cast<std::int64_t>(vec[1] - vec[0]) >> 3);
    if (i >= size) sub_140b99ad0(GB_GP(const char, 0x140c06500), i, size);
    char* o = reinterpret_cast<char**>(vec[0])[i];
    std::uint32_t t18 = F<std::uint32_t>(o, 0x18);
    if (t18 != 0) {
        std::uint32_t now;
        if (sub_140008d50()[0x1e4] != 0)
            now = F<std::uint32_t>(sub_140008d50(), 0x1cc);
        else
            now = F<std::uint32_t>(sub_140008d50(), 0x1d4);
        std::uint8_t fl = F<std::uint8_t>(o, 0xd);
        if (t18 + 3000u < now) {
            F<std::uint32_t>(o, 0x18) = 0;
            F<std::uint8_t>(o, 0xd) = static_cast<std::uint8_t>(fl & 0xfeu);
            return 1.0f;
        }
        if ((fl & 1u) == 0) return 0.995f;
        if (clock.mgr == nullptr) sub_140b99cb0();
        std::uint32_t e = reinterpret_cast<Inv>(clock.inv)(clock.storage);
        float x = static_cast<float>(e - F<std::uint32_t>(o, 0x18)) / 1000.0f;
        if (x > 1.0f) return 0.0f;
        return 1.0f - x;
    }
    std::uint32_t t14 = F<std::uint32_t>(o, 0x14);
    if (t14 == 0) return 1.0f;
    float fv = static_cast<float>(t14);
    std::uint32_t bits;
    std::memcpy(&bits, &fv, 4);
    if ((~bits & 0x7f800000u) != 0 || (bits & 0x7fffffu) == 0) {
        float sum = fv + 630.0f;
        std::memcpy(&bits, &sum, 4);
    } else if ((bits & 0x400000u) == 0) {
        bits |= 0x400000u;
    }
    float until;
    std::memcpy(&until, &bits, 4);
    std::uint32_t now;
    if (sub_140008d50()[0x1e4] != 0)
        now = F<std::uint32_t>(sub_140008d50(), 0x1cc);
    else
        now = F<std::uint32_t>(sub_140008d50(), 0x1d4);
    if (static_cast<float>(now) > until) return 1.0f;
    if (clock.mgr == nullptr) sub_140b99cb0();
    std::uint32_t e1 = reinterpret_cast<Inv>(clock.inv)(clock.storage);
    float x0 = static_cast<float>(e1 - F<std::uint32_t>(o, 0x14));
    if (clock.mgr == nullptr) sub_140b99cb0();
    std::uint32_t e2 = reinterpret_cast<Inv>(clock.inv)(clock.storage);
    float x1 = static_cast<float>(e2 - F<std::uint32_t>(o, 0x14));
    return sub_1401912c0(x0 / 630.0f, x1 / 630.0f);
}

// 0x14026d8c0: draws vector element *a9 through 0x1401dbb50 with optional
// position smoothing (per-object state in map<u32, State> at R+0x78, at most
// 0x400 entries), then records the drawn position in map<u32, Vec2f> at
// R+0x92a8 when the object's key is in the map at R+0x9278.
void SmoothedDraw_14026d8c0(char** fn, void*, void*, const float* a4, void*, const float* a6, void*, void*,
                            const std::uint64_t* a9) {
    char* cap = *fn;
    float v147 = *a4;
    float v148 = *a6;
    char** vec = F<char**>(cap, 0);
    std::uint64_t i = *a9;
    std::uint64_t size = static_cast<std::uint64_t>(static_cast<std::int64_t>(vec[1] - vec[0]) >> 3);
    if (i >= size) sub_140b99ad0(GB_GP(const char, 0x140c06500), i, size);
    char* o = reinterpret_cast<char**>(vec[0])[i];
    char* R = F<char*>(cap, 0x10);
    const double px = static_cast<double>(F<float>(o, 4));
    const double py = static_cast<double>(F<float>(o, 8));
    double nx = px, ny = py;  // drawn position (xmm6 pair)
    double ox = px, oy = py;  // object position
    if (*F<std::uint8_t*>(cap, 8) != 0 && F<std::uint64_t>(R, 0xa8) != 0) {
        double d = F<double>(R, 0xd8);
        if (!(0.0 >= d)) {
            const std::int32_t id0 = F<std::uint16_t>(o, 0);
            const std::int32_t id1 = F<std::int32_t>(o, 0x14);
            const std::uint32_t key = F<std::uint32_t>(o, 0x10);
            char* treeA = R + 0x78;
            char* headerA = R + 0x80;
            char* node = nullptr;
            char* root = F<char*>(R, 0x88);
            if (root != nullptr) {
                char* lb = LowerBoundU(headerA, root, key);
                if (headerA != lb && !(key < KeyU(lb))) node = lb;
            }
            bool proceed = true;
            if (node == nullptr) {
                if (F<std::uint64_t>(R, 0xa0) > 0x3ff) {
                    proceed = false;
                } else {
                    char* hint = headerA;
                    if (root != nullptr) hint = LowerBoundU(headerA, root, key);
                    if (hint != headerA && !(key < KeyU(hint))) {
                        node = hint;
                    } else {
                        char* z = static_cast<char*>(sub_140af2030(0x78));
                        F<std::uint32_t>(z, 0x20) = key;
                        F<std::int32_t>(z, 0x28) = id0;
                        F<std::int32_t>(z, 0x2c) = id1;
                        F<double>(z, 0x30) = px;
                        F<double>(z, 0x38) = py;
                        F<std::uint64_t>(z, 0x40) = 0;
                        F<std::uint64_t>(z, 0x48) = 0;
                        F<std::uint64_t>(z, 0x50) = F<std::uint64_t>(R, 0xc8);
                        F<std::uint64_t>(z, 0x58) = F<std::uint64_t>(R, 0xd0);
                        F<std::uint64_t>(z, 0x60) = F<std::uint64_t>(R, 0xb8);
                        F<std::uint64_t>(z, 0x68) = F<std::uint64_t>(R, 0xc0);
                        F<double>(z, 0x70) = d;
                        node = EmplaceHintU<InsertUniquePosA>(treeA, hint, z, key, 0x78);
                        R = F<char*>(cap, 0x10);
                    }
                    d = F<double>(R, 0xd8);
                }
            }
            if (proceed) {
                const std::uint64_t now = F<std::uint64_t>(R, 0xb8);
                const std::uint64_t c0 = F<std::uint64_t>(R, 0xc0);
                double vx = F<double>(R, 0xc8);
                double vy = F<double>(R, 0xd0);
                double basex = px, basey = py;
                double mx = 0.0, my = 0.0;
                double e = 0.0;
                if (F<std::int32_t>(node, 0x28) == id0 && F<std::int32_t>(node, 0x2c) == id1) {
                    const double opx = F<double>(node, 0x30);
                    const double opy = F<double>(node, 0x38);
                    const double ovx = F<double>(node, 0x50);
                    const double ovy = F<double>(node, 0x58);
                    e = static_cast<double>(now - F<std::uint64_t>(node, 0x60));
                    const double omx = F<double>(node, 0x40);
                    const double omy = F<double>(node, 0x48);
                    const double D = F<double>(node, 0x70);
                    if (px == opx && py == opy && vx == ovx && ovy == vy && D == d) {
                        basex = opx;
                        basey = opy;
                        vx = ovx;
                        vy = ovy;
                        d = D;
                        mx = omx;
                        my = omy;
                    } else {
                        const double t = MinSd(D, e) / 1000.0;
                        double s;
                        if (D > 0.0)
                            s = MaxSd(1.0 - e / D, 0.0);
                        else
                            s = 0.0;
                        F<std::uint64_t>(node, 0x60) = now;
                        F<double>(node, 0x30) = px;
                        F<double>(node, 0x38) = py;
                        F<double>(node, 0x50) = vx;
                        F<double>(node, 0x58) = vy;
                        F<double>(node, 0x70) = d;
                        const double ty = (omy * s) + ((ovy * t) + opy);
                        const double A = MaxSd(std::fabs(ovy), std::fabs(ovx));
                        const double B = MaxSd(std::fabs(vy), std::fabs(vx));
                        const double C = MaxSd(B, A);
                        const double lim = MaxSd(((C + C) * d) / 1000.0, 32.0);
                        double dx = (((t * ovx) + opx) + (s * omx)) - px;
                        dx = (std::fabs(dx) <= lim) ? dx : 0.0;
                        F<double>(node, 0x40) = dx;
                        double dy = ty - py;
                        dy = (std::fabs(dy) <= lim) ? dy : 0.0;
                        F<double>(node, 0x48) = dy;
                        mx = dx;
                        my = dy;
                        e = 0.0;
                    }
                } else {
                    F<std::int32_t>(node, 0x28) = id0;
                    F<std::int32_t>(node, 0x2c) = id1;
                    F<std::uint64_t>(node, 0x60) = now;
                    F<std::uint64_t>(node, 0x40) = 0;
                    F<std::uint64_t>(node, 0x48) = 0;
                    F<std::uint64_t>(node, 0x68) = 0;
                    F<std::uint64_t>(node, 0x70) = 0;
                    F<double>(node, 0x30) = px;
                    F<double>(node, 0x38) = py;
                    F<double>(node, 0x50) = vx;
                    F<double>(node, 0x58) = vy;
                    F<double>(node, 0x70) = d;
                }
                F<std::uint64_t>(node, 0x68) = c0;
                const double tt = MinSd(d, e) / 1000.0;
                double ss = 0.0;
                if (d > 0.0) ss = MaxSd(1.0 - e / d, 0.0);
                nx = ((tt * vx) + basex) + (ss * mx);
                ny = ((tt * vy) + basey) + (ss * my);
                ox = static_cast<double>(F<float>(o, 4));
                oy = static_cast<double>(F<float>(o, 8));
            }
        }
    }
    float w = *F<float*>(cap, 0x38);
    float yarg = *F<float*>(cap, 0x30) - static_cast<float>(ny - oy);
    float xarg = *F<float*>(cap, 0x28) - static_cast<float>(nx - ox);
    sub_1401dbb50(R, F<void*>(cap, 0x18), F<void*>(cap, 0x20), o, 0, &v147, &v148, xarg, yarg, w);

    char* R2 = F<char*>(cap, 0x10);
    char* xb = F<char*>(R2, 0x9288);
    if (xb == nullptr) return;
    const std::uint32_t key = F<std::uint32_t>(o, 0x10);
    char* headerB = R2 + 0x9280;
    char* yb = LowerBoundU(headerB, xb, key);
    if (headerB == yb || key < KeyU(yb)) return;
    // std::map<unsigned, Vec2f>::operator[] at R2+0x92a8
    char* treeC = R2 + 0x92a8;
    char* headerC = R2 + 0x92b0;
    char* slot = LowerBoundU(headerC, F<char*>(R2, 0x92b8), key);
    if (slot == headerC || key < KeyU(slot)) {
        char* z = static_cast<char*>(sub_140af2030(0x30));
        F<std::uint32_t>(z, 0x20) = key;
        F<std::uint64_t>(z, 0x24) = 0;
        slot = EmplaceHintU<InsertUniquePosU>(treeC, slot, z, key, 0x30);
    }
    F<float>(slot, 0x24) = static_cast<float>(nx);
    F<float>(slot, 0x28) = static_cast<float>(ny);
}

// 0x14026e840: calls 0x1402c43f0(capture) and returns the global at 0x140dee290.
std::uint64_t Global_14026e840(void** fn) {
    sub_1402c43f0(*fn);
    return GB_G(std::uint64_t, 0x140dee290);
}

// 0x14026e860: std::array<T, 512>::at(*idx) (stride 0x38, +0x1f10), forwarded
// to 0x1401cdf70 with capture[1] and obj+0x1f08.
void ArrayForward_14026e860(void*** fn, const std::int32_t* idx) {
    void** cap = *fn;
    std::int64_t i = *idx;
    char* o = static_cast<char*>(cap[0]);
    void* p = F<void*>(o, 0x1f08);
    if (static_cast<std::uint64_t>(i) > 0x1ff)
        sub_140b99ad0(GB_GP(const char, 0x140c064c8), static_cast<std::uint64_t>(i), static_cast<std::uint64_t>(0x200));
    sub_1401cdf70(o, cap[1], o + 0x1f10 + static_cast<std::uint64_t>(i) * 0x38, p);
}

// 0x14026e8b0: forwards (*a3, *a4, (u8)*a5, (u8)*a6) to 0x1401e6910.
std::uint64_t Forward_14026e8b0(void** fn, void*, const std::uint32_t* a3, const std::uint32_t* a4,
                                const std::uint8_t* a5, const std::uint8_t* a6) {
    std::uint32_t v3 = *a3;
    std::uint32_t v6 = *a6;
    std::uint32_t v4 = *a4;
    std::uint32_t v5 = *a5;
    return sub_1401e6910(*fn, v3, v4, v5, v6);
}

// 0x14026e8e0: forwards to 0x140191e90(capture[1], a2, capture[0], (u8)*a3).
std::uint64_t Forward_14026e8e0(void** fn, void* a2, const std::uint8_t* a3) {
    return sub_140191e90(fn[1], a2, fn[0], *a3);
}

// 0x14026e900: tile draw via 0x1401da490; for eligible tiles also draws the
// item count label (shadow 0x96, then white) with a bobbing offset when no
// explicit offset is given.
std::uint32_t TileWithLabel_14026e900(char** fn, char* tile, const std::uint8_t* a3, char* const* a4,
                                      void* const* a5) {
    char* cap = *fn;
    std::uint32_t sel = *a3;
    char* yoff = *a4;
    char* items = F<char*>(cap, 8);
    float s20 = *F<float*>(cap, 0x20);
    float s18 = *F<float*>(cap, 0x18);
    float s10 = *F<float*>(cap, 0x10);
    std::uint32_t r = sub_1401da490(F<void*>(cap, 0x28), F<void*>(cap, 0), items, tile, sel, yoff, *a5, s10, s18,
                                    s20);
    if (static_cast<std::uint8_t>(sel) == 1 || static_cast<std::uint8_t>(r) == 0 || F<std::uint8_t>(tile, 0xc) <= 1)
        return r;
    if (F<std::uint16_t>(tile, 0) == 0x65a) return r;
    if (sub_14073eba0(F<char*>(items, 8) + static_cast<std::uint64_t>(F<std::uint16_t>(tile, 0)) * 0x118, 4) == 4)
        return r;
    float yb;
    float k8;
    if (yoff != nullptr) {
        yb = *reinterpret_cast<float*>(yoff);
        k8 = 8.0f;
    } else {
        std::uint32_t ms = sub_1405ccfa0(static_cast<std::uint8_t>(sub_140008d50()[0x1e4] ^ 1));
        std::uint32_t id10 = static_cast<std::uint32_t>(F<std::uint16_t>(tile, 0)) * 10u;
        std::uint32_t per = id10 % 600u + 1000u;
        std::uint32_t ph = (ms + id10) % per;
        float q = static_cast<float>(static_cast<std::int32_t>(ph)) / static_cast<float>(static_cast<std::int32_t>(per));
        double dd = static_cast<double>(q) * kPi;
        dd = dd + dd;
        float sv = static_cast<float>(sin(dd));
        yb = (((sv + 1.0f) * 0.5f) * 3.0f) + 8.0f;
        k8 = 8.0f;
    }
    float ys = ((yb + F<float>(tile, 8)) - s18) * s20;
    char* font = sub_14062d9c0(sub_140008d50() + 0x2c0);
    alignas(8) unsigned char str_raw[sizeof(StdStr)];
    void* str = str_raw;
    sub_14078cfa0(str, F<char*>(items, 8) + static_cast<std::uint64_t>(F<std::uint16_t>(tile, 0)) * 0x118,
                  F<std::uint8_t>(tile, 0xc));
    struct StrGuard {
        void* s;
        ~StrGuard() { sub_140acf650(s); }
    } str_guard{str};
    float xb = (k8 + F<float>(tile, 4)) + 7.0f;
    std::uint32_t kind =
        sub_14073eba0(F<char*>(items, 8) + static_cast<std::uint64_t>(F<std::uint16_t>(tile, 0)) * 0x118, 4);
    float add = 0.0f;
    if (kind == 0x40) add = 3.0f;
    xb = xb + add;
    float xs = (xb - s10) * s20;
    float scale = s20 * 0.3f;
    float ix = static_cast<float>(static_cast<std::int32_t>(xs));
    float iy = static_cast<float>(static_cast<std::int32_t>(ys));
    float y1 = iy + 1.0f;
    float x1 = 1.0f + ix;
    float m1[2];
    sub_1405c8140(m1, font, str, scale);
    sub_1405cbd50(font, x1 - m1[0], y1, str, scale, 0x96, nullptr, nullptr);
    float m2[2];
    sub_1405c8140(m2, font, str, scale);
    sub_1405cae20(font, ix - m2[0], iy, str, scale, 0xffffffffu, nullptr, nullptr);
    return r;
}

// 0x14026ec70: when the weather alpha (+0x13fc) > 0.5, posts a heap-stored
// lambda {capture[1], capture[2], self} (manager 0x14024d930 from 0x140c0a918,
// invoker 0x14024e2c0) to the renderer at +0x1940.
void PostWeather_14026ec70(char** fn) {
    char* cap = *fn;
    char* s = F<char*>(cap, 0);
    if (!(F<float>(s, 0x13fc) > 0.5f)) return;
    char* rd = F<char*>(s, 0x1940);
    if (rd == nullptr) return;
    if (F<void*>(s, 0x1900) != nullptr && F<void*>(s, 0x1f08) == nullptr) {
        sub_1401d8ec0(s);
        s = F<char*>(cap, 0);
        rd = F<char*>(s, 0x1940);
    }
    std::uint64_t c8 = F<std::uint64_t>(cap, 8);
    std::uint64_t c10 = F<std::uint64_t>(cap, 0x10);
    std::uint64_t* node = static_cast<std::uint64_t*>(sub_140af2030(0x18));
    node[2] = reinterpret_cast<std::uint64_t>(s);
    node[0] = c8;
    node[1] = c10;
    FnTemp f{{node, nullptr}, GB_G(Manager, 0x140c0a918), reinterpret_cast<void*>(&sub_14024e2c0)};
    sub_140385a00(rd, &f);
}

// 0x14026ed90: forwards to 0x1401e84a0(capture) (remaining registers pass through).
std::uint64_t Forward_14026ed90(void** fn, void* a2, void* a3, void* a4) {
    return sub_1401e84a0(*fn, a2, a3, a4);
}

// 0x14026eda0: draw pass over the objects of 0x1401e5cb0(capture[0]) with
// screen culling (margin 64 * zoom).
std::uint64_t DrawObjects_14026eda0(void*** fn) {
    void** c = *fn;
    sub_140415020(c[2], c[0], c[1], 0, 2);
    sub_1402379d0(c[2], c[0], c[1]);
    struct Vec {
        char** b;
        char** e;
        char** cap;
        ~Vec() {
            if (b != nullptr)
                sub_140af1ff0(b, static_cast<std::uint64_t>(reinterpret_cast<char*>(cap) - reinterpret_cast<char*>(b)));
        }
    } v{nullptr, nullptr, nullptr};
    sub_1401e5cb0(&v, c[0]);
    for (char** it = v.b; it != v.e; ++it) {
        char* ob = *it;
        char* inner = ob + 8;
        if (F<std::uint8_t>(ob, 0x80) != 0) {
            if (sub_140008d50()[0xe04] != 0) continue;
            if (F<std::uint8_t>(ob, 0x80) != 0) sub_1401e2b50(c[2], inner, c[0], c[1]);
        }
        float zoom = *static_cast<float*>(c[4]);
        float x = ((F<float>(ob, 0x38) * 0.5f) + F<float>(ob, 0x30) - *static_cast<float*>(c[3])) * zoom;
        if (!(std::fabs(x) <= 3.4028234663852886e+38f)) continue;
        float y = ((F<float>(ob, 0x34) + F<float>(ob, 0x3c)) - *static_cast<float*>(c[5])) * zoom;
        if (!(std::fabs(y) <= 3.4028234663852886e+38f)) continue;
        float m = zoom * -64.0f;
        if (m > x) continue;
        if (x > static_cast<float>(*static_cast<std::int32_t*>(c[6])) - m) continue;
        if (m > y) continue;
        if (y > static_cast<float>(*static_cast<std::int32_t*>(c[7])) - m) continue;
        sub_1401c0dc0(c[2], c[0], inner, c[1], 0);
    }
    {
        Vec moved = v;
        v.b = nullptr;
    }
    return sub_140415020(c[2], c[0], c[1], 0, 1);
}

// 0x14026efd0: forwards to 0x140353a20(capture[2], capture[0], capture[1]).
std::uint64_t Forward_14026efd0(void*** fn) {
    void** c = *fn;
    return sub_140353a20(c[2], c[0], c[1]);
}

// 0x14026f170: forwards (*a2, *a3) as floats to 0x1401ed840.
void Forward_14026f170(void** fn, const float* a2, const float* a3, void* a4) {
    sub_1401ed840(*fn, *a2, *a3, a4);
}

// 0x14026f190: random int in [*lo, *hi) (lo when equal).
std::int32_t RandRange_14026f190(void*, const std::int32_t* lo, const std::int32_t* hi) {
    std::int32_t h = *hi;
    std::int32_t l = *lo;
    if (h == l) return l;
    std::int32_t r = rand();
    return l + r % (h - l);
}

// 0x14026f1c0: hidden-result forwarder to 0x1401e8960.
void* Forward_14026f1c0(void* out, const std::uint64_t* a2, void* a3, const std::uint32_t* a4,
                        const std::uint32_t* a5, const std::uint8_t* a6, const std::uint8_t* a7) {
    std::uint32_t v4 = *a4;
    std::uint64_t v2 = *a2;
    std::uint32_t v7 = *a7;
    std::uint32_t v6 = *a6;
    std::uint32_t v5 = *a5;
    sub_1401e8960(out, v2, a3, v4, v5, v6, v7);
    return out;
}

// 0x14026f210: std::function _M_manager of the heap-stored (0xa0 bytes)
// NativeWorldView::DrawWithLighting(...)::{lambda(gt::WorldTileData&,int,int,bool,bool)#2}.
std::uint64_t DrawWithLightingLambda2_Manager_14026f210(void** dst, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dst = GB_GP(void, 0x140c0a428);
        return 0;
    }
    if (op == 1) {
        *dst = *src;
    } else if (op == 2) {
        char* s = static_cast<char*>(*src);
        char* p = static_cast<char*>(sub_140af2030(0xa0));
        std::memcpy(p, s, 16);
        try {
            sub_140191640(p + 0x10, s + 0x10);
        } catch (...) {
            sub_140af1ff0(p, 0xa0);
            throw;
        }
        unsigned char tail[0x30];
        std::memcpy(tail, s + 0x70, 0x30);
        *dst = p;
        std::memcpy(p + 0x70, tail, 0x30);
    } else if (op == 3) {
        char* p = static_cast<char*>(*dst);
        if (p != nullptr) {
            sub_140191790(p + 0x10);
            sub_140af1ff0(p, 0xa0);
        }
    }
    return 0;
}

}  // namespace gt::world

GB_HOOK(0x14026c430, gt::world::FishListTileSheet_14026c430)
GB_HOOK(0x14026c4c0, gt::world::FrameField74_14026c4c0)
GB_HOOK(0x14026c4f0, gt::world::FishListSurface_14026c4f0)
GB_HOOK(0x14026c580, gt::world::ViewBlock_14026c580)
GB_HOOK(0x14026c660, gt::world::Refresh_14026c660)
GB_HOOK(0x14026c6c0, gt::world::Refresh_14026c6c0)
GB_HOOK(0x14026c720, gt::world::Refresh_14026c720)
GB_HOOK(0x14026c780, gt::world::FishListSprite_14026c780)
GB_HOOK(0x14026c890, gt::world::Wave_14026c890)
GB_HOOK(0x14026c8d0, gt::world::Forward_14026c8d0)
GB_HOOK(0x14026c8e0, gt::world::MapFind_14026c8e0)
GB_HOOK(0x14026c960, gt::world::CountRef_14026c960)
GB_HOOK(0x14026ca70, gt::world::ParticleActor_14026ca70)
GB_HOOK(0x14026cb30, gt::world::BgOwnerWord_14026cb30)
GB_HOOK(0x14026cc10, gt::world::WeatherParticleMap_14026cc10)
GB_HOOK(0x14026cc80, gt::world::BgSheetField_14026cc80)
GB_HOOK(0x14026cce0, gt::world::Anchor_14026cce0)
GB_HOOK(0x14026cdb0, gt::world::InstrumentRenderer_14026cdb0)
GB_HOOK(0x14026ced0, gt::world::RemoteJumpParent_14026ced0)
GB_HOOK(0x14026cfa0, gt::world::MusicVolume_14026cfa0)
GB_HOOK(0x14026d090, gt::world::MusicVolume_14026d090)
GB_HOOK(0x14026d180, gt::world::BgSetup_14026d180)
GB_HOOK(0x14026d250, gt::world::BgPineappleSetup_14026d250)
GB_HOOK(0x14026d5c0, gt::world::ArrayAt_14026d5c0)
GB_HOOK(0x14026d600, gt::world::FadeAlpha_14026d600)
GB_HOOK(0x14026d8c0, gt::world::SmoothedDraw_14026d8c0)
GB_HOOK(0x14026e840, gt::world::Global_14026e840)
GB_HOOK(0x14026e860, gt::world::ArrayForward_14026e860)
GB_HOOK(0x14026e8b0, gt::world::Forward_14026e8b0)
GB_HOOK(0x14026e8e0, gt::world::Forward_14026e8e0)
GB_HOOK(0x14026e900, gt::world::TileWithLabel_14026e900)
GB_HOOK(0x14026ec70, gt::world::PostWeather_14026ec70)
GB_HOOK(0x14026ed90, gt::world::Forward_14026ed90)
GB_HOOK(0x14026eda0, gt::world::DrawObjects_14026eda0)
GB_HOOK(0x14026efd0, gt::world::Forward_14026efd0)
GB_HOOK(0x14026f170, gt::world::Forward_14026f170)
GB_HOOK(0x14026f190, gt::world::RandRange_14026f190)
GB_HOOK(0x14026f1c0, gt::world::Forward_14026f1c0)
GB_HOOK(0x14026f210, gt::world::DrawWithLightingLambda2_Manager_14026f210)
