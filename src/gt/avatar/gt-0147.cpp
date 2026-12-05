// Batch gt-0147 (index 146): gt-app functions 0x14025a400..0x14025d800.
//
// Almost every function here is the body of a C++ lambda: either the
// std::function _M_invoke thunk (first parameter = const _Any_data&, the
// lambda's captures are stored inline or behind one pointer) or a lambda
// operator() called directly.  Translated from the disassembly
// (rebuild-asm/text/chunks/14025a400.asm); Hex-Rays dropped most float
// arguments and register-passed values in this range.
//
// Recurring pieces:
//   * "trace string" lambdas append one character to a captured std::string
//     (inline push_back: SSO capacity 15, _M_mutate = 0x140ad25d0) and then
//     forward to an original helper;
//   * the copy of 6 fields into the controller state (+0x28/+0x2c/+0x34c,
//     +0x2f0/+0x2ec/+0x2e8) shared by 0x14025bb70 / bc90 / c340;
//   * a 0x60-byte event object built by 0x140793ae0 / 0x140755220 whose
//     std::vector at +0x40 is freed inline after it was passed to a
//     std::function<void(const Event&)> (+0x40 functor, +0x50 manager,
//     +0x58 invoker of the owning object);
//   * std::logic_error / std::out_of_range / std::invalid_argument thrown with
//     the original strings, typeinfo and destructors.
// The tile array of the world is a std::vector of 0xf8-byte tiles at
// world+0x68 (0xef7bdef7bdef7bdf = 31^-1 mod 2^64), width at world+0x38,
// height at world+0x3c; item metadata is a vector of 0x118-byte records.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>
#include <gt/types_options.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);           // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                    // __cxa_allocate_exception
void sub_140af2410(void* ex);                               // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);            // std::logic_error(const char*)
void sub_140aa5e20(void* self);                             // ~logic_error
void sub_140aa9330(void* self, const char* msg);            // std::out_of_range(const char*)
void sub_140aa9490(void* self);                             // ~out_of_range
void sub_140ac6080(void* self, const char* msg);            // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                             // ~invalid_argument
[[noreturn]] void sub_140b99cb0();                          // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a80(const char* msg);           // std::__throw_out_of_range
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);      // std::__throw_out_of_range_fmt
void sub_140ad25d0(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                   std::uint64_t len2);                     // basic_string::_M_mutate
void* sub_140aec260(void* node);                            // _Rb_tree_increment
void* sub_140aec1b0(void* node);                            // _Rb_tree_decrement
char* getenv(const char*);

// game
std::uint32_t sub_14073eba0(void* obj, std::uint64_t field);
std::uint32_t sub_14073ead0(void* obj, std::uint64_t field);
std::uint32_t sub_14073e870(void* p);  // returns the raw 32-bit value at p (float bits)
std::uint8_t sub_140793b50(std::uint32_t a, void* b, void* c);
std::uint32_t sub_140793280(void* item);
void sub_140793ae0(void* out, float a, float b, float c, float d, std::int32_t e, std::int32_t f);
void sub_140755220(void* out, void* b, std::uint32_t lo, std::uint32_t hi, std::int32_t e);
void sub_140207cf0(void* a, void* b, void* out);
std::uint8_t sub_1407b1a10(void* a, std::uint32_t b, void* c, std::uint32_t d, void* e);
void sub_14019cca0(void* s);
void sub_1402420a0(void* node);
void sub_140241ef0(void* node);
void sub_140241d40(void* node);
std::uint64_t sub_14079bfb0(std::uint32_t a, std::uint32_t b, void* c, std::int32_t d, std::int32_t e);
std::uint64_t sub_1401f2710(void* a, void* b, std::uint32_t c, std::uint32_t d);
std::uint64_t sub_14019d250(void* a, void* b, void* c, void* d, std::int32_t e);
void sub_140305160(const char* fmt, ...);
std::uint8_t sub_1407a01b0(void* a, float x, float y, void* d, std::uint32_t e, std::int32_t f,
                           void* g);
void sub_14079fea0(void* quad, float* rect, void* out_vec, void* fn);
void* sub_140008d50();
std::uint32_t sub_1405ccfa0(std::uint32_t a);
void* sub_14079c0b0(std::uint32_t a, std::uint32_t b, std::uint64_t c, float x, float y);
std::uint64_t sub_1405fe440(void* a, std::uint32_t b, void* c, std::uint32_t d);
float sub_14078c7b0(void* fns);
void sub_140b71360(void* fns);
void sub_140256890();
void sub_1402568d0();
void sub_140256940();
void sub_1401a1ec0(void* a, void* b, void* c, void* d);
std::uint64_t sub_1401a5d80(void* a, void* b, void* c, void* d, void* e);
std::uint64_t sub_1401ab0a0(void* a, void* b, void* c, void* d);
void sub_1401a9770(void* a);
std::uint64_t sub_140213aa0(void* a, void* b, void* c, void* d, void* e);
std::uint64_t sub_14019efd0(void* a, void* b, void* c, float d, float e, void* f, void* g, void* h,
                            std::int32_t i);
std::uint64_t sub_1401b0440(void* a, void* b, void* c, void* d);
std::uint64_t sub_1401a2ae0(void* a, void* b, void* c, void* d, float e, float f, std::int32_t g);
void* sub_140242580(void* tree, void* hint, void* key_tuple);  // map<int,...> emplace_hint (operator[])
void* sub_140242250(void* tree, void* hint, void* key_tuple);  // map<int,...> emplace_hint (operator[])
std::uint64_t sub_1401aefa0(void* a, void* b, void* c, void* d);
std::uint64_t sub_1401ad240(void* a, void* b, void* c, void* d, float e, void* f, void* g);
void sub_1402409e0(void* dest, const void* src, int op);  // std::function manager
std::uint64_t sub_1401d0bb0(void* a, void* b);
void sub_1401cd0c0(void* a, void* b, void* c, void* d, void* e);
void sub_1406db7f0(void* out, void* src);
void sub_1406dc1f0(void* out, void* vec, double x, double y, std::int32_t tx, std::int32_t ty);
std::uint64_t sub_1401bd2c0(void* a, void* b, void* c, void* d, std::int32_t e, void* f, void* g);
std::uint64_t sub_1401abde0(void* a, void* b);
}

namespace gt::avatar {

namespace {

using gt::enet::RawStdFunction;
using gt::enet::RawString;

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}
inline char* P(const void* base, std::uintptr_t off) { return F<char*>(base, off); }
inline char* At(const void* base, std::uintptr_t off) {
    return reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(base) + off);
}
inline float Bits(std::uint32_t v) {
    float f;
    std::memcpy(&f, &v, 4);
    return f;
}
inline std::int32_t Cvtt(float v) { return _mm_cvtt_ss2si(_mm_set_ss(v)); }

constexpr std::uint64_t kInv31 = 0xef7bdef7bdef7bdfull;  // tile stride 0xf8
constexpr std::uint64_t kInv35 = 0xaf8af8af8af8af8bull;  // item stride 0x118

inline std::uint64_t VecCount(const char* begin, const char* end, std::uint64_t inv) {
    return static_cast<std::uint64_t>(
               static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(end) -
                                         reinterpret_cast<std::uintptr_t>(begin)) >>
               3) *
           inv;
}

// Event object of 0x140793ae0 / 0x140755220: std::vector at +0x40.
struct alignas(16) TileEvent {
    std::uint8_t unknown_00[0x40];
    char* vec_begin;  // +0x40
    char* vec_end;    // +0x48
    char* vec_eos;    // +0x50
    std::uint8_t unknown_58[8];
};
static_assert(offsetof(TileEvent, vec_begin) == 0x40);
static_assert(offsetof(TileEvent, vec_eos) == 0x50);
static_assert(sizeof(TileEvent) == 0x60);

inline void EventFree(TileEvent* ev) {
    if (ev->vec_begin != nullptr)
        sub_140af1ff0(ev->vec_begin, static_cast<std::uint64_t>(ev->vec_eos - ev->vec_begin));
}
struct EventGuard {
    TileEvent* ev;
    ~EventGuard() { EventFree(ev); }
};

// std::function<void(const TileEvent&)> stored at owner+0x40 (manager +0x50,
// invoker +0x58).
inline void InvokeEventFn(char* owner, TileEvent* ev) {
    if (F<void*>(owner, 0x50) == nullptr) sub_140b99cb0();
    F<void (*)(void*, void*)>(owner, 0x58)(At(owner, 0x40), ev);
}

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};
[[noreturn]] void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}
[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa9330(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}
[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// Inline std::string::push_back(c).
inline void PushBack(RawString* s, char c) {
    char* d = s->p;
    std::uint64_t n = s->n;
    std::uint64_t cap = (d == s->buf) ? 15 : s->cap;
    if (cap < n + 1) {
        sub_140ad25d0(s, n, 0, nullptr, 1);
        d = s->p;
    }
    d[n] = c;
    s->p[n + 1] = 0;
    s->n = n + 1;
}

// Shared field copy of 0x14025bb70 / bc90 / c340.  ctx: [0] dst, [1] -> src1*, [2] src2.
inline void CopyControllerState(char* ctx) {
    char* src1 = *reinterpret_cast<char**>(P(ctx, 0x8));
    char* dst = P(ctx, 0x0);
    char* src2 = P(ctx, 0x10);
    F<std::uint32_t>(dst, 0x28) = F<std::uint32_t>(src1, 0x4);
    F<std::uint32_t>(dst, 0x2c) = F<std::uint32_t>(src1, 0x8);
    F<std::uint32_t>(dst, 0x34c) = F<std::uint32_t>(src1, 0xa0);
    F<std::uint32_t>(dst, 0x2f0) = F<std::uint32_t>(src2, 0xe0);
    F<std::uint32_t>(dst, 0x2ec) = F<std::uint32_t>(src2, 0x1a4);
    F<std::uint32_t>(dst, 0x2e8) = F<std::uint32_t>(src2, 0x100);
}

// Little-endian u32 assembled from four bytes at +0x111c (unaligned field).
inline std::uint32_t ControllerToken(char* o) {
    char* a = P(o, 0x1470);
    char* d = P(a, 0x1200);
    if (d == nullptr) d = a;
    return static_cast<std::uint32_t>(F<std::uint8_t>(d, 0x111d)) << 8 |
           static_cast<std::uint32_t>(F<std::uint8_t>(d, 0x111e)) << 16 |
           static_cast<std::uint32_t>(F<std::uint8_t>(d, 0x111c)) |
           static_cast<std::uint32_t>(F<std::uint8_t>(d, 0x111f)) << 24;
}

// std::map<int, ...>::lower_bound (signed keys at node+0x20); header at map+0x8.
inline char* LowerBoundI32(char* header, char* root, std::int32_t key) {
    char* y = header;
    char* x = root;
    while (x != nullptr) {
        char* l = P(x, 0x10);
        char* r = P(x, 0x18);
        if (F<std::int32_t>(x, 0x20) < key) {
            x = r;
        } else {
            y = x;
            x = l;
        }
    }
    return y;
}
// map<int,...>::at(key): returns the node or throws "map::at".
inline char* MapAtI32(char* map_header_owner, std::uintptr_t header_off, std::int32_t key) {
    char* header = At(map_header_owner, header_off);
    char* root = P(header, 0x8);
    if (root == nullptr) sub_140b99a80(GB_GP(const char, 0x140bfc8d8));
    char* y = LowerBoundI32(header, root, key);
    if (header == y || key < F<std::int32_t>(y, 0x20)) sub_140b99a80(GB_GP(const char, 0x140bfc8d8));
    return y;
}
// map<unsigned,...>::at(key) at owner+0x18 (header), root +0x20.
inline char* MapAtU32(char* owner, std::uint32_t key) {
    char* header = At(owner, 0x18);
    char* x = P(owner, 0x20);
    if (x == nullptr) sub_140b99a80(GB_GP(const char, 0x140bfc8d8));
    char* y = header;
    while (x != nullptr) {
        char* l = P(x, 0x10);
        char* r = P(x, 0x18);
        if (F<std::uint32_t>(x, 0x20) < key) {
            x = r;
        } else {
            y = x;
            x = l;
        }
    }
    if (y == header || key < F<std::uint32_t>(y, 0x20)) sub_140b99a80(GB_GP(const char, 0x140bfc8d8));
    return y;
}

// Iterate the actor map at o+0x1b18 for the entry whose value (node+0x28)
// holds `who` at +0x12b8; throws "punch selected actor unavailable".
inline char* FindActorNode(char* o, void* who) {
    char* header = At(o, 0x1b18);
    char* n = P(o, 0x1b28);
    if (n == header) ThrowLogicError(GB_GP(const char, 0x140bfc8e0));
    while (who != F<void*>(P(n, 0x28), 0x12b8)) {
        n = static_cast<char*>(sub_140aec260(n));
        if (header == n) ThrowLogicError(GB_GP(const char, 0x140bfc8e0));
    }
    return n;
}

// Shared tail of 0x14025a400 / 0x14025a750.
inline void StoreTick(char** cap) { F<std::uint32_t>(cap[2], 0xe0) = F<std::uint32_t>(cap[0], 0x2f0); }

}  // namespace

// 0x14025a400: tile lambda - classify the foreground item kind and report a
// state change event (kind 5).
void TileKindLambda_a400(void** functor, void* /*unused*/, char* tile) {
    char** cap = static_cast<char**>(*functor);
    char* owner = cap[1];
    char* obj0 = cap[0];
    std::uint32_t v = sub_14073eba0(tile, 0);
    std::int32_t kind;
    switch (v) {
        case 0x4: case 0x3e8: case 0x468: case 0x65e:
            kind = 16; break;
        case 0xa2: case 0x1c6: case 0x5f0: case 0x6aa: case 0x74e: case 0x7c6: case 0x7d8:
        case 0x8b2: case 0x8e4:
            kind = 6; break;
        case 0xc2: case 0x270: case 0x3ea: case 0x6ee:
            kind = 7; break;
        case 0x14a: case 0x2d6: case 0x30a: case 0x386: case 0x5f2: case 0x62a: case 0x668:
        case 0xa08:
            kind = 25; break;
        case 0x20e:
            kind = 24; break;
        case 0x3d2: case 0x540:
            kind = 29; break;
        case 0x4ca:
            kind = 45; break;
        case 0xcd4:
            kind = 70; break;
        default:
            StoreTick(cap);
            return;
    }
    if (static_cast<std::int32_t>(sub_14073eba0(tile, 4)) != kind &&
        sub_140793b50(F<std::uint32_t>(obj0, 0x2f0), At(owner, 0x20), obj0) != 0) {
        std::int32_t f0 = static_cast<std::int32_t>(sub_14073eba0(tile, 0));
        float f54 = static_cast<float>(sub_14073ead0(tile, 0x36));
        float f4 = static_cast<float>(static_cast<std::int32_t>(sub_14073eba0(tile, 4)));
        TileEvent ev;
        sub_140793ae0(&ev, F<float>(obj0, 0x28), F<float>(obj0, 0x2c), f4, f54, 5, f0);
        EventGuard g{&ev};
        InvokeEventFn(owner, &ev);
    }
    StoreTick(cap);
}
GB_HOOK(0x14025a400, gt::avatar::TileKindLambda_a400)

// 0x14025a750: tile lambda - report background change (kind 6) and item
// metadata change (kind 9) for a tile.
void TileItemLambda_a750(void** functor, void* /*unused*/, char* tile) {
    char** cap = static_cast<char**>(*functor);
    char* inner = cap[1];
    char* obj0 = cap[0];
    char* world = P(inner, 0);
    char* items = P(inner, 8);
    std::uint64_t idx = VecCount(P(world, 0x68), tile, kInv31);
    std::uint32_t width = F<std::uint32_t>(world, 0x38);
    if (width == 0) ThrowInvalidArgument(GB_GP(const char, 0x140bfc6d0));
    std::uint32_t i32 = static_cast<std::uint32_t>(idx);
    float fx = static_cast<float>(static_cast<std::uint8_t>(i32 % width)) * 32.0f;
    float fy = static_cast<float>(static_cast<std::uint8_t>(i32 / width)) * 32.0f;
    std::uint16_t expect = static_cast<std::uint16_t>(
        F<std::uint16_t>(tile, 0x1a) + F<std::uint16_t>(tile, 0x14) + *GB_G(std::uint16_t*, 0x140d055c0));
    if (F<std::uint16_t>(tile, 0xf2) != expect) {
        if (sub_140793b50(F<std::uint32_t>(obj0, 0x2f0), At(inner, 0x20), obj0) != 0) {
            float fg = static_cast<float>(static_cast<std::int32_t>(F<std::uint16_t>(tile, 0x14)));
            float f2 = static_cast<float>(static_cast<std::int32_t>(F<std::uint16_t>(tile, 0xf2)));
            TileEvent ev;
            sub_140793ae0(&ev, fx, fy, fg, f2, 6, static_cast<std::uint16_t>(idx));
            EventGuard g{&ev};
            InvokeEventFn(inner, &ev);
        }
    }
    std::uint64_t item = F<std::uint16_t>(tile, 0x14);
    char* ibegin = P(items, 0x8);
    if (item >= VecCount(ibegin, P(items, 0x10), kInv35)) ThrowInvalidArgument(GB_GP(const char, 0x140bfc6f1));
    std::uintptr_t ea = reinterpret_cast<std::uintptr_t>(ibegin) + item * 0x118;
    if (ea == 0) ThrowInvalidArgument(GB_GP(const char, 0x140bfc6f1));
    char* elem = reinterpret_cast<char*>(ea);
    std::uint32_t a = sub_14073eba0(elem, 0xa8);
    if (a != sub_140793280(elem) &&
        sub_140793b50(F<std::uint32_t>(obj0, 0x2f0), At(inner, 0x20), obj0) != 0) {
        std::int32_t s = static_cast<std::int32_t>(sub_140793280(elem));
        float e = static_cast<float>(sub_14073eba0(elem, 0xa8));
        float fg = static_cast<float>(static_cast<std::int32_t>(F<std::uint16_t>(tile, 0x14)));
        TileEvent ev;
        sub_140793ae0(&ev, fx, fy, fg, e, 9, s);
        EventGuard g{&ev};
        InvokeEventFn(inner, &ev);
    }
    StoreTick(cap);
}
GB_HOOK(0x14025a750, gt::avatar::TileItemLambda_a750)

namespace {
// Local aggregate of 0x14025aa80: a std::function followed by three std::maps.
struct MapTriple {
    RawStdFunction fn;                 // +0x00
    std::uint8_t cmp_20[8];
    gt::RbTreeHeader m1;               // +0x28
    std::uint8_t cmp_50[8];
    gt::RbTreeHeader m2;               // +0x58
    std::uint8_t cmp_80[8];
    gt::RbTreeHeader m3;               // +0x88
    std::uint64_t tail_b0;             // +0xb0
};
static_assert(offsetof(MapTriple, m1) == 0x28);
static_assert(offsetof(MapTriple, m2) == 0x58);
static_assert(offsetof(MapTriple, m3) == 0x88);
static_assert(offsetof(MapTriple, tail_b0) == 0xb0);

inline void InitMap(gt::RbTreeHeader* h) {
    h->color = 0;
    h->parent = nullptr;
    h->left = h;
    h->right = h;
    h->node_count = 0;
}
struct MapTripleGuard {
    MapTriple* s;
    ~MapTripleGuard() {
        if (s != nullptr) sub_14019cca0(s);
    }
};
}  // namespace

// 0x14025aa80
std::uint32_t Lambda_aa80(void** functor, void* a2, std::uint32_t* a3, void* a4, std::uint32_t* a5) {
    std::uint32_t v3 = *a3;
    std::uint32_t v5 = *a5;
    MapTriple s;
    s.fn.storage[0] = 0;
    s.fn.storage[1] = 0;
    s.fn.manager = nullptr;
    s.fn.invoker = nullptr;
    InitMap(&s.m1);
    InitMap(&s.m2);
    InitMap(&s.m3);
    s.tail_b0 = 0;
    std::uint8_t r;
    {
        MapTripleGuard g{&s};
        sub_140207cf0(functor[1], functor[0], &s);
        r = sub_1407b1a10(a2, v3, a4, v5, &s);
        g.s = nullptr;
    }
    for (char* n = static_cast<char*>(s.m3.parent); n != nullptr;) {
        sub_1402420a0(P(n, 0x18));
        char* l = P(n, 0x10);
        sub_140af1ff0(n, 0x30);
        n = l;
    }
    for (char* n = static_cast<char*>(s.m2.parent); n != nullptr;) {
        sub_140241ef0(P(n, 0x18));
        char* l = P(n, 0x10);
        sub_140af1ff0(n, 0x30);
        n = l;
    }
    for (char* n = static_cast<char*>(s.m1.parent); n != nullptr;) {
        sub_140241d40(P(n, 0x18));
        char* l = P(n, 0x10);
        sub_140af1ff0(n, 0x38);
        n = l;
    }
    if (s.fn.manager != nullptr) s.fn.manager(&s.fn, &s.fn, 3);
    return r;
}
GB_HOOK(0x14025aa80, gt::avatar::Lambda_aa80)

// 0x14025ac60: world position (pixels) -> tile coordinates, then query.
std::uint64_t Lambda_ac60(void* /*functor*/, std::uint32_t* a2, float* px, float* py) {
    float x = *px;
    if (0.0f > x) return 0;
    float y = *py;
    if (0.0f > y) return 0;
    std::int32_t tx = 0;
    float sx = x * 0.03125f;
    if (!__builtin_isnan(sx)) {
        if (sx >= 2147483648.0f)
            tx = 0x7fffffff;
        else
            tx = Cvtt(sx);
    }
    float sy = y * 0.03125f;
    std::int32_t ty = 0;
    if (!__builtin_isnan(sy)) {
        if (sy >= 2147483648.0f)
            ty = 0x7fffffff;
        else
            ty = Cvtt(sy);
    }
    return sub_14079bfb0(a2[0], a2[1], F<void*>(a2, 8), tx, ty);
}
GB_HOOK(0x14025ac60, gt::avatar::Lambda_ac60)

// 0x14025acf0: does one of the five adventure tile slots of the owner carry
// foreground id *a3?
std::uint32_t AdventureSlotLambda_acf0(void** functor, char** a2, std::int32_t* a3) {
    std::int32_t want = *a3;
    char* owner = *a2;
    if (owner == nullptr) ThrowLogicError(GB_GP(const char, 0x140bfc710));
    char* world = *static_cast<char**>(*functor);
    for (std::uintptr_t off = 0x2f8; off <= 0x308; off += 4) {
        std::int32_t s = F<std::int32_t>(owner, off);
        if (s == -1) {
            if (off == 0x308) return 0;
            continue;
        }
        if (s < 0) ThrowOutOfRange(GB_GP(const char, 0x140bfc737));
        char* tiles = P(world, 0x68);
        std::uint64_t idx = static_cast<std::uint32_t>(s);
        if (idx >= VecCount(tiles, P(world, 0x70), kInv31)) ThrowOutOfRange(GB_GP(const char, 0x140bfc737));
        std::int32_t fg = F<std::uint16_t>(tiles, idx * 0xf8 + 0x14);
        if (off == 0x308) return fg == want ? 1u : 0u;
        if (fg == want) return 1;
    }
    return 0;
}
GB_HOOK(0x14025acf0, gt::avatar::AdventureSlotLambda_acf0)

// 0x14025af40
std::uint64_t Lambda_af40(void** functor) {
    char** cap = static_cast<char**>(*functor);
    char* o = cap[0];
    F<std::uint8_t>(o, 0x2c9) = F<std::uint8_t>(cap[1], 0xb8) != 0;
    F<std::uint32_t>(o, 0x2d4) = F<std::uint32_t>(*reinterpret_cast<char**>(cap[2]), 0xa8);
    return sub_1401f2710(cap[3], o, 1, 1);
}
GB_HOOK(0x14025af40, gt::avatar::Lambda_af40)

// 0x14025af80
std::uint64_t Lambda_af80(void** functor, void* /*a2*/, void* a3, void* a4, void* a5) {
    void* target = functor[1];
    ++*static_cast<std::int32_t*>(functor[0]);
    return sub_14019d250(target, a3, a4, a5, 1);
}
GB_HOOK(0x14025af80, gt::avatar::Lambda_af80)

// 0x14025afb0
std::uint64_t Lambda_afb0(void** functor, void* /*a2*/, void* a3, void* a4, void* a5) {
    void* target = functor[1];
    ++*static_cast<std::int32_t*>(functor[0]);
    return sub_14019d250(target, a3, a4, a5, 0);
}
GB_HOOK(0x14025afb0, gt::avatar::Lambda_afb0)

// 0x14025afe0: log a std::string with "%s".
void LogStringLambda_afe0(void* /*functor*/, const char** str) {
    sub_140305160(GB_GP(const char, 0x140bfc74c), *str);
}
GB_HOOK(0x14025afe0, gt::avatar::LogStringLambda_afe0)

// 0x14025aff0: native floor hit test.
std::uint32_t FloorHitLambda_aff0(void** functor, float* px, float* py, char** out, std::uint32_t* a5,
                                  std::int32_t* a6) {
    char** cap = static_cast<char**>(*functor);
    float x = *px;
    float y = *py;
    std::int32_t special = *a6;
    std::uint32_t user = *a5;
    // (an empty std::string temporary is created and destroyed here; it is
    // never passed anywhere)
    if (F<std::uint8_t>(cap[0], 0x84) != 0) {
        std::uint8_t hit = sub_1407a01b0(cap[0], x, y, out, user, special, cap[1]);
        if (hit != 0) {
            char* list = cap[2];
            char* e = P(list, 0);
            char* eend = P(list, 8);
            if (e == eend) return 1;
            char* world = cap[3];
            char* cur = *out;
            for (;;) {
                if (F<std::int32_t>(e, 0x38) == 1) {
                    char* tiles = P(world, 0x68);
                    std::uint64_t idx =
                        static_cast<std::uint64_t>(static_cast<std::int64_t>(F<std::int32_t>(e, 0x44)) *
                                                   static_cast<std::int64_t>(F<std::uint32_t>(world, 0x38))) +
                        F<std::uint32_t>(e, 0x40);
                    if (idx < VecCount(tiles, P(world, 0x70), kInv31) && cur == tiles + idx * 0xf8) break;
                }
                e += 0xf8;
                if (eend == e) return 1;
            }
            // the current tile is one of the listed ones: search the area
            gt::RawVector<char*> cands{nullptr, nullptr, nullptr};
            *out = nullptr;
            char* quad = At(cap[4], 0x1960);
            {
                RawStdFunction fn;
                fn.storage[0] = 0;
                fn.storage[1] = 0;
                fn.manager = nullptr;
                fn.invoker = nullptr;
                char* so = *reinterpret_cast<char**>(cap[5]);
                float x1 = (Bits(sub_14073e870(At(so, 0xc))) + x) + 32.0f;
                float y1 = (Bits(sub_14073e870(At(so, 0x10))) + y) + 32.0f;
                float rect[4] = {x, y, x1, y1};
                struct VecGuard {
                    gt::RawVector<char*>* v;
                    ~VecGuard() {
                        if (v->begin != nullptr)
                            sub_140af1ff0(v->begin, static_cast<std::uint64_t>(
                                                        reinterpret_cast<char*>(v->end_of_storage) -
                                                        reinterpret_cast<char*>(v->begin)));
                    }
                } vg{&cands};
                {
                    struct FnGuard {
                        RawStdFunction* f;
                        ~FnGuard() {
                            if (f->manager != nullptr) f->manager(f, f, 3);
                        }
                    } fg{&fn};
                    sub_14079fea0(quad, rect, &cands, &fn);
                }
                bool special1 = special == 1;
                for (char** it = cands.begin; it != cands.end; ++it) {
                    char* p = *it;
                    bool listed = false;
                    for (char* le = P(list, 0); le != P(list, 8); le += 0xf8) {
                        if (F<std::int32_t>(le, 0x38) != 1) continue;
                        char* tiles = P(world, 0x68);
                        std::uint64_t idx = static_cast<std::uint64_t>(
                                                static_cast<std::int64_t>(F<std::int32_t>(le, 0x44)) *
                                                static_cast<std::int64_t>(F<std::uint32_t>(world, 0x38))) +
                                            F<std::uint32_t>(le, 0x40);
                        if (idx < VecCount(tiles, P(world, 0x70), kInv31) && p == tiles + idx * 0xf8) {
                            listed = true;
                            break;
                        }
                    }
                    if (listed) continue;
                    if (sub_1407b1a10(p, user, cap[3], 0, cap[6]) == 0) continue;
                    std::int32_t coll = F<std::int32_t>(p, 0xc8);
                    if (coll == 7 && special1) continue;
                    std::uint16_t xy = F<std::uint16_t>(p, 0);
                    float tx = static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint8_t>(xy))) * 32.0f;
                    char* so2 = *reinterpret_cast<char**>(cap[5]);
                    if (!(Bits(sub_14073e870(At(so2, 0xc))) + x > tx)) continue;
                    if (!(tx + 32.0f > x)) continue;
                    float ty = static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint8_t>(xy >> 8))) * 32.0f;
                    if (!(Bits(sub_14073e870(At(so2, 0x10))) + y > ty)) continue;
                    float h = 32.0f;
                    if (coll == 2) h = 1.0f;
                    if (!(ty + h > y)) continue;
                    *out = p;
                    return 1;
                }
            }
        }
    }
    char* c0 = cap[0];
    char* o20;
    if (F<std::uint8_t>(c0, 0x84) != 0) {
        char* list = cap[2];
        o20 = cap[4];
        char* e = P(list, 0);
        char* eend = P(list, 8);
        for (; e != eend; e += 0xf8) {
            if (F<std::int32_t>(e, 0x38) != 1) continue;
            if (F<std::uint64_t>(e, 0) == F<std::uint64_t>(o20, 0x128)) continue;
            double d90 = F<double>(e, 0x90);
            double s = F<double>(e, 0xa0) + d90;
            if (!(s > static_cast<double>(x))) continue;
            char* so = *reinterpret_cast<char**>(cap[5]);
            if (!(static_cast<double>(Bits(sub_14073e870(At(so, 0xc))) + x) > d90)) continue;
            float e8 = Bits(sub_14073e870(At(so, 0x8)));
            float e16 = Bits(sub_14073e870(At(so, 0x10)));
            double d98 = F<double>(e, 0x98);
            double diff = __builtin_fabs(static_cast<double>(e8 + e16) - d98);
            if (!(1.01 >= diff)) continue;
            char* o = cap[7];
            F<std::uint16_t>(o, 0x14) = static_cast<std::uint16_t>(F<std::uint32_t>(e, 0x58));
            F<std::int32_t>(o, 0xc8) = 1;
            F<std::uint8_t>(o, 0xcc) = 1;
            float r[4] = {static_cast<float>(d90), static_cast<float>(d98), static_cast<float>(s),
                          static_cast<float>(d98 + F<double>(e, 0xa8))};
            std::memcpy(At(o, 4), r, 16);
            *out = o;
            return 1;
        }
    } else {
        o20 = cap[4];
    }
    if (F<std::uint8_t>(o20, 0x848) == 0) return 0;
    if (!(F<float>(cap[8], 0xd4) >= 0.0f)) return 0;
    char* app = static_cast<char*>(sub_140008d50());
    std::uint32_t now = sub_1405ccfa0(static_cast<std::uint8_t>(F<std::uint8_t>(app, 0x1e4) ^ 1));
    if (now - GB_G(std::uint32_t, 0x140dee274) <= 999) return 0;
    GB_G(std::uint32_t, 0x140dee274) = now;
    char* q = cap[4];
    char* so = *reinterpret_cast<char**>(cap[5]);
    float yy = Bits(sub_14073e870(At(so, 0x10))) + y;
    char* t = static_cast<char*>(sub_14079c0b0(F<std::uint32_t>(q, 0x1960), F<std::uint32_t>(q, 0x1964),
                                                F<std::uint64_t>(q, 0x1968), x, yy));
    char* q2 = cap[4];
    std::uint32_t map_h = F<std::uint32_t>(q2, 0x1964);
    std::uint32_t map_w = F<std::uint32_t>(q2, 0x1960);
    double vy = static_cast<double>(F<float>(cap[8], 0xd4));
    std::int32_t coll;
    std::uint32_t base, packed, below;
    if (t == nullptr) {
        coll = -1;
        base = 0;
        packed = 0;
        below = 0;
    } else {
        packed = F<std::uint16_t>(t, 0);
        base = F<std::uint8_t>(t, 0xcc);
        coll = F<std::int32_t>(t, 0xc8);
        below = F<std::uint16_t>(t, 0x14);
    }
    char* so3 = *reinterpret_cast<char**>(cap[5]);
    double dh = static_cast<double>(Bits(sub_14073e870(At(so3, 0x10))));
    double dw = static_cast<double>(Bits(sub_14073e870(At(so3, 0xc))));
    sub_140305160(GB_GP(const char, 0x140bfc750), static_cast<double>(x), static_cast<double>(y), dw, dh,
                  static_cast<std::uint32_t>(F<std::uint8_t>(cap[0], 0x84)), user, special, below, coll, base,
                  packed, vy, map_w, map_h);
    return 0;
}
GB_HOOK(0x14025aff0, gt::avatar::FloorHitLambda_aff0)

// 0x14025b840: arcade direction input.
std::uint64_t ArcadeDirectionLambda_b840(void** functor, void** token, std::uint32_t* dir, std::uint32_t* a4,
                                         std::uint32_t* a5) {
    std::uint32_t v5 = *a5;
    std::uint64_t d = *dir;
    std::uint32_t v4 = *a4;
    char* ctl = F<char*>(*reinterpret_cast<char**>(P(*functor, 0x1b40)), 0xf8);
    if (ctl != *token) ThrowLogicError(GB_GP(const char, 0x140bfc454));
    if (static_cast<std::uint32_t>(d) > 3) ThrowOutOfRange(GB_GP(const char, 0x140bfc7c7));
    return sub_1405fe440(At(ctl, d * 12 + 0xa0), v4 != 0, P(ctl, 0xf8), v5 != 0);
}
GB_HOOK(0x14025b840, gt::avatar::ArcadeDirectionLambda_b840)

// 0x14025b930: local parent integrity report.
std::uint64_t LocalParentReportLambda_b930(void** functor, char* report) {
    char** cap = static_cast<char**>(*functor);
    ++*reinterpret_cast<std::int32_t*>(cap[0]);
    if (F<std::uint8_t>(cap[1], 0x848) != 0) {
        if (getenv(GB_GP(const char, 0x140bfc7df)) != nullptr) {
            std::uint32_t reason = sub_14073e870(At(P(report, 0x38), 0x14));
            sub_140305160(GB_GP(const char, 0x140bfc7f8), reason);
        }
    }
    char* fn = cap[2];
    if (F<void*>(fn, 0x30) == nullptr) ThrowLogicError(GB_GP(const char, 0x140bfc828));
    return F<std::uint64_t (*)(void*, void*)>(fn, 0x38)(At(fn, 0x20), report);
}
GB_HOOK(0x14025b930, gt::avatar::LocalParentReportLambda_b930)

namespace {
struct FnQuad {
    RawStdFunction f[4];
};
static_assert(sizeof(FnQuad) == 0x80);
struct FnQuadGuard {
    FnQuad* q;
    ~FnQuadGuard() {
        if (q != nullptr) sub_140b71360(q);
    }
};
inline void InitFn(RawStdFunction* f, std::uintptr_t mgr_va_slot_value, void* inv) {
    f->storage[0] = 0;
    f->storage[1] = 0;
    f->manager = reinterpret_cast<gt::enet::StdFunctionManager>(mgr_va_slot_value);
    f->invoker = inv;
}
}  // namespace

// 0x14025ba20
float Lambda_ba20() {
    FnQuad q;
    InitFn(&q.f[0], reinterpret_cast<std::uintptr_t>(GB_G(void*, 0x140c01568)),
           reinterpret_cast<void*>(&sub_140256890));
    InitFn(&q.f[1], reinterpret_cast<std::uintptr_t>(GB_G(void*, 0x140c01570)),
           reinterpret_cast<void*>(&sub_1402568d0));
    InitFn(&q.f[2], reinterpret_cast<std::uintptr_t>(GB_G(void*, 0x140c01578)), GB_GP(char, 0x14025ba10));
    InitFn(&q.f[3], reinterpret_cast<std::uintptr_t>(GB_G(void*, 0x140c01580)),
           reinterpret_cast<void*>(&sub_140256940));
    float r;
    {
        FnQuadGuard g{&q};
        r = sub_14078c7b0(&q) * 0.5f;
        g.q = nullptr;
    }
    for (int i = 3; i >= 0; --i)
        if (q.f[i].manager != nullptr) q.f[i].manager(&q.f[i], &q.f[i], 3);
    return r;
}
GB_HOOK(0x14025ba20, gt::avatar::Lambda_ba20)

// 0x14025bb70: trace 'F'.
std::uint64_t TraceLambda_bb70(void** functor) {
    char** cap = static_cast<char**>(*functor);
    PushBack(reinterpret_cast<RawString*>(cap[0]), 'F');
    CopyControllerState(cap[1]);
    sub_1401a1ec0(cap[5], cap[2], cap[3], cap[4]);
    return sub_1401a5d80(cap[5], cap[2], cap[3], cap[4], cap[6]);
}
GB_HOOK(0x14025bb70, gt::avatar::TraceLambda_bb70)

// 0x14025bc90: trace 'C' after verifying the fresh controller token.
std::uint64_t TraceLambda_bc90(void** functor, void* /*a2*/, std::uint32_t* token) {
    char** cap = static_cast<char**>(*functor);
    std::uint32_t want = *token;
    char* o = cap[0];
    if (F<void*>(o, 0x12e0) == nullptr) ThrowLogicError(GB_GP(const char, 0x140bfc858));
    if (want != ControllerToken(o) + 0x1500) ThrowLogicError(GB_GP(const char, 0x140bfc858));
    PushBack(reinterpret_cast<RawString*>(cap[1]), 'C');
    CopyControllerState(cap[2]);
    char* fn = cap[3];
    void* arg = cap[4];
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    return F<std::uint64_t (*)(void*, void*)>(fn, 0x18)(fn, arg);
}
GB_HOOK(0x14025bc90, gt::avatar::TraceLambda_bc90)

// 0x14025be50: trace 'C'; advance a timestamp by a scaled delay.
std::uint32_t TraceLambda_be50(void** functor, char* obj) {
    PushBack(static_cast<RawString*>(functor[0]), 'C');
    char* o = static_cast<char*>(functor[1]);
    std::uint32_t limit = F<std::uint32_t>(obj, 0xe0);
    if (F<void*>(o, 0x30) == nullptr) sub_140b99cb0();
    if (F<std::uint32_t (*)(void*)>(o, 0x38)(At(o, 0x20)) < limit) return 0;
    if (F<void*>(o, 0x30) == nullptr) sub_140b99cb0();
    std::uint32_t now = F<std::uint32_t (*)(void*)>(o, 0x38)(At(o, 0x20));
    char* d = P(o, 0x60);
    if (d == nullptr) d = GB_G(char*, 0x140d05260);
    float v = -0.5f * F<float>(d, 0xc);
    v = v + F<float>(d, 0);
    if (!__builtin_isnan(v)) {
        if (v >= 2147483648.0f)
            now += 0x7fffffffu;
        else if (-2147483648.0f >= v)
            now += 0x80000000u;
        else
            now += static_cast<std::uint32_t>(Cvtt(v));
    }
    F<std::uint32_t>(obj, 0xe0) = now;
    return 1;
}
GB_HOOK(0x14025be50, gt::avatar::TraceLambda_be50)

namespace {
// Shared body of 0x14025bf90 / 0x14025c260.
inline char* RefreshViewRect(char* o) {
    char* v = P(o, 0x1940);
    char* app = static_cast<char*>(sub_140008d50());
    F<std::uint32_t>(v, 0xa28) = F<std::uint32_t>(app, 0xe59c);
    if (F<void*>(v, 0x730) == nullptr) sub_140b99cb0();
    char* r = F<char* (*)(void*)>(v, 0x738)(At(v, 0x720));
    std::uint32_t q[4];
    std::memcpy(&q[0], r, 8);
    std::memcpy(&q[2], r + 0x18, 8);
    std::memcpy(At(v, 0xa50), q, 16);
    return v;
}
}  // namespace

// 0x14025bf90: trace 'G'.
char* TraceLambda_bf90(void** functor) {
    PushBack(static_cast<RawString*>(functor[0]), 'G');
    char* v = RefreshViewRect(static_cast<char*>(functor[1]));
    return At(v, 0xa28);
}
GB_HOOK(0x14025bf90, gt::avatar::TraceLambda_bf90)

// 0x14025c080: trace 'R'; report local motion.
void TraceLambda_c080(void** functor, void* /*a2*/, float* a3, float* a4, float* a5, float* a6, std::int32_t* a7,
                      std::int32_t* a8) {
    char** cap = static_cast<char**>(*functor);
    float y = *a4;
    float x = *a3;
    std::int32_t v8 = *a8;
    std::int32_t v7 = *a7;
    float v6 = *a6;
    float v5 = *a5;
    ++*reinterpret_cast<std::int32_t*>(cap[0]);
    PushBack(reinterpret_cast<RawString*>(cap[1]), 'R');
    char* owner = cap[2];
    if (F<void*>(owner, 0x50) == nullptr) ThrowLogicError(GB_GP(const char, 0x140bfc888));
    TileEvent ev;
    sub_140793ae0(&ev, x, y, v5, v6, v7, v8);
    EventGuard g{&ev};
    InvokeEventFn(owner, &ev);
}
GB_HOOK(0x14025c080, gt::avatar::TraceLambda_c080)

// 0x14025c260: trace 'W'.
std::uint32_t TraceLambda_c260(void** functor) {
    PushBack(static_cast<RawString*>(functor[0]), 'W');
    RefreshViewRect(static_cast<char*>(functor[1]));
    return F<std::uint32_t>(functor[1], 0x1960);
}
GB_HOOK(0x14025c260, gt::avatar::TraceLambda_c260)

// 0x14025c340: trace 'H'.
std::uint64_t TraceLambda_c340(void** functor) {
    char** cap = static_cast<char**>(*functor);
    PushBack(reinterpret_cast<RawString*>(cap[0]), 'H');
    CopyControllerState(cap[1]);
    return sub_1401ab0a0(cap[5], cap[2], cap[3], cap[4]);
}
GB_HOOK(0x14025c340, gt::avatar::TraceLambda_c340)

// 0x14025c450: trace 'D'.
std::uint64_t TraceLambda_c450(void** functor) {
    char** cap = static_cast<char**>(*functor);
    PushBack(reinterpret_cast<RawString*>(cap[0]), 'D');
    sub_1401a9770(cap[1]);
    char* o = cap[2];
    if (F<void*>(o, 0x158) == nullptr) return reinterpret_cast<std::uint64_t>(o);
    return F<std::uint64_t (*)(void*, void*)>(o, 0x160)(At(o, 0x148), cap[3]);
}
GB_HOOK(0x14025c450, gt::avatar::TraceLambda_c450)

// 0x14025c520: trace 'P'.
void TraceLambda_c520(void** functor) {
    char** cap = static_cast<char**>(*functor);
    PushBack(reinterpret_cast<RawString*>(cap[0]), 'P');
    sub_1401a9770(cap[1]);
    std::int32_t before = F<std::int32_t>(cap[2], 0x2cc);
    char* fn = cap[3];
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    F<void (*)(void*)>(fn, 0x18)(fn);
    std::int32_t after = F<std::int32_t>(cap[2], 0x2cc);
    if (before != after) F<std::int32_t>(cap[4], 0xfc) = after;
}
GB_HOOK(0x14025c520, gt::avatar::TraceLambda_c520)

// 0x14025c5f0: trace 'E'.
std::uint64_t TraceLambda_c5f0(void** functor) {
    char** cap = static_cast<char**>(*functor);
    PushBack(reinterpret_cast<RawString*>(cap[0]), 'E');
    sub_1401a9770(cap[1]);
    return sub_140213aa0(cap[6], cap[2], cap[3], cap[4], At(cap[5], 0x88));
}
GB_HOOK(0x14025c5f0, gt::avatar::TraceLambda_c5f0)

// 0x14025c6b0: trace 'S'.
std::uint64_t TraceLambda_c6b0(void** functor, void* /*a2*/, float* a3, float* a4, void* a5, void* a6) {
    char** cap = static_cast<char**>(*functor);
    RawString* s = reinterpret_cast<RawString*>(cap[0]);
    float b = *a4;
    float a = *a3;
    PushBack(s, 'S');
    sub_1401a9770(cap[1]);
    return sub_14019efd0(cap[5], cap[2], cap[3], a, b, a5, a6, cap[4], 1);
}
GB_HOOK(0x14025c6b0, gt::avatar::TraceLambda_c6b0)

// 0x14025c7c0: trace 'J'.
std::uint64_t TraceLambda_c7c0(void** functor) {
    char** cap = static_cast<char**>(*functor);
    PushBack(reinterpret_cast<RawString*>(cap[0]), 'J');
    sub_1401a9770(cap[1]);
    return sub_1401b0440(cap[5], cap[2], cap[3], At(cap[4], 0x20));
}
GB_HOOK(0x14025c7c0, gt::avatar::TraceLambda_c7c0)

// 0x14025c880: trace 'M'.
std::uint64_t TraceLambda_c880(void** functor, void* /*a2*/, float* a3, float* a4) {
    char** cap = static_cast<char**>(*functor);
    RawString* s = reinterpret_cast<RawString*>(cap[0]);
    float b = *a4;
    float a = *a3;
    PushBack(s, 'M');
    sub_1401a9770(cap[1]);
    return sub_1401a2ae0(cap[5], cap[2], cap[3], cap[4], a, b, 1);
}
GB_HOOK(0x14025c880, gt::avatar::TraceLambda_c880)

namespace {
// counters[cap1+0x20] (std::map<int, {int,int,int}> at o+0x698), operator[].
inline char* CounterNode(char* o, char* keyobj, bool lt_form) {
    (void)lt_form;
    char* header = At(o, 0x6a0);
    std::int32_t key = F<std::int32_t>(keyobj, 0x20);
    char* y = LowerBoundI32(header, P(o, 0x6a8), key);
    if (header == y || key < F<std::int32_t>(y, 0x20)) {
        void* kp = At(keyobj, 0x20);
        y = static_cast<char*>(sub_140242580(At(o, 0x698), y, &kp));
    }
    return y;
}
}  // namespace

// 0x14025c970
std::int32_t CounterLambda_c970(void** functor, std::int32_t* range) {
    std::int32_t n = *range;
    char* node = CounterNode(static_cast<char*>(functor[0]), static_cast<char*>(functor[1]), false);
    ++F<std::int32_t>(node, 0x24);
    if (n != 0) {
        std::uint64_t* st = GB_G(std::uint64_t*, 0x140d04bc0);
        std::uint64_t v = (*st * 0x5deece66dull + 0xb) & 0xffffffffffffull;
        *st = v;
        n = static_cast<std::int32_t>(static_cast<std::uint32_t>(v >> 17)) % n;
    }
    return n;
}
GB_HOOK(0x14025c970, gt::avatar::CounterLambda_c970)

// 0x14025ca70
void* CounterLambda_ca70(void** functor) {
    char** cap = static_cast<char**>(*functor);
    char* node = CounterNode(cap[0], cap[1], true);
    ++F<std::int32_t>(node, 0x28);
    return cap[2];
}
GB_HOOK(0x14025ca70, gt::avatar::CounterLambda_ca70)

// 0x14025cb10
std::uint64_t CounterLambda_cb10(void** functor, void* a2) {
    char** cap = static_cast<char**>(*functor);
    char* node = CounterNode(cap[0], cap[1], false);
    char* fn = cap[2];
    ++F<std::int32_t>(node, 0x2c);
    if (F<void*>(fn, 0x30) == nullptr) ThrowLogicError(GB_GP(const char, 0x140bfc8b8));
    return F<std::uint64_t (*)(void*, void*)>(fn, 0x38)(At(fn, 0x20), a2);
}
GB_HOOK(0x14025cb10, gt::avatar::CounterLambda_cb10)

// 0x14025cc10
std::uint64_t Lambda_cc10(void** functor, void* a2) {
    char** cap = static_cast<char**>(*functor);
    return sub_1401aefa0(cap[2], cap[0], cap[1], a2);
}
GB_HOOK(0x14025cc10, gt::avatar::Lambda_cc10)

// 0x14025cc30
std::uint64_t Lambda_cc30(void** functor, void* a2, float* a3) {
    char** cap = static_cast<char**>(*functor);
    return sub_1401ad240(cap[4], cap[0], cap[1], cap[2], *a3, cap[3], a2);
}
GB_HOOK(0x14025cc30, gt::avatar::Lambda_cc30)

// 0x14025cc70: can the selected actor be punched.
std::uint32_t PunchActorLambda_cc70(void** self, char* who) {
    char** inner = static_cast<char**>(self[0]);
    char* n = FindActorNode(inner[0], who);
    char* n1 = MapAtI32(inner[1], 0x148, F<std::int32_t>(n, 0x20));
    char* n2 = MapAtI32(static_cast<char*>(self[1]), 0x1b18, F<std::int32_t>(n1, 0x48));
    char* tile = P(who, 0x27c0);
    if (tile == nullptr) tile = At(who, 0x15c0);
    char* actor = P(n2, 0x28);
    if (ControllerToken(actor) != 0) {
        if (F<float>(who, 0xa0) > 0.0f) return 0;
    }
    std::uint32_t c = static_cast<std::uint32_t>(F<std::uint8_t>(P(actor, 0x1488), 0x74)) - 3;
    if (c <= 3) return (6u >> c) & 1;
    return F<std::uint16_t>(tile, 8) != 0x10a4 ? 1u : 0u;
}
GB_HOOK(0x14025cc70, gt::avatar::PunchActorLambda_cc70)

// 0x14025cea0
std::uint32_t RouteLambda_cea0(void* /*functor*/, char** a2, float** a3, void* who) {
    std::int32_t last = 0;
    char* o = *a2;
    float* rect = *a3;
    char* header = At(o, 0x48);
    for (char* n = P(o, 0x58); header != n; n = static_cast<char*>(sub_140aec260(n))) {
        if (who == F<void*>(P(n, 0x28), 0xe0)) last = F<std::int32_t>(n, 0x20);
    }
    RawStdFunction fn;
    fn.storage[0] = reinterpret_cast<std::uint64_t>(o);
    fn.storage[1] = 0;
    fn.manager = reinterpret_cast<gt::enet::StdFunctionManager>(GB_G(void*, 0x140c01588));
    fn.invoker = reinterpret_cast<void*>(GB_GP(char, 0x140240fb0));
    if (rect == nullptr || F<std::uint32_t>(o, 0) == F<std::uint32_t>(o, 8)) {
        sub_1402409e0(&fn, &fn, 3);
        return 0;
    }
    struct FnGuard {
        RawStdFunction* f;
        ~FnGuard() {
            if (f->manager != nullptr) f->manager(f, f, 3);
        }
    } fg{&fn};
    std::uint32_t cur = F<std::uint32_t>(o, 0);
    std::uint32_t id = F<std::uint32_t>(MapAtU32(o, cur), 0x28);
    for (;;) {
        if (static_cast<std::uint32_t>(last) != id) {
            std::uint32_t arg = id;
            if (fn.manager == nullptr) sub_140b99cb0();
            float r[4];
            reinterpret_cast<void (*)(float*, void*, std::uint32_t*)>(fn.invoker)(r, &fn, &arg);
            if (rect[3] > r[0] && r[2] > rect[1] && rect[4] > r[1] && r[3] > rect[2]) return id;
        }
        cur = F<std::uint32_t>(MapAtU32(o, cur), 0x24);
        if (cur == F<std::uint32_t>(o, 8)) break;
    }
    return 0;
}
GB_HOOK(0x14025cea0, gt::avatar::RouteLambda_cea0)

// 0x14025d120
std::uint64_t Lambda_d120(void** functor, void* a2) { return sub_1401d0bb0(*functor, a2); }
GB_HOOK(0x14025d120, gt::avatar::Lambda_d120)

// 0x14025d130: apply a punch-state update to the selected actor.
void PunchStateLambda_d130(void** functor, char* who, void* a3) {
    char** cap = static_cast<char**>(*functor);
    char** inner = reinterpret_cast<char**>(cap[0]);
    char* n = FindActorNode(inner[0], who);
    char* n2 = MapAtI32(inner[1], 0x148, F<std::int32_t>(n, 0x20));
    sub_1401cd0c0(cap[3], cap[1], At(n2, 0x28), cap[2], a3);
    F<std::uint32_t>(n2, 0x308) = F<std::uint32_t>(who, 0x120);
    std::uint32_t vac = F<std::uint32_t>(who, 0xac);
    F<std::uint32_t>(n2, 0x364) = vac;
    std::uint32_t vb0 = F<std::uint32_t>(who, 0xb0);
    F<std::uint32_t>(n2, 0x368) = vb0;
    std::uint32_t va0 = F<std::uint32_t>(who, 0xa0);
    F<std::uint32_t>(n2, 0x374) = va0;
    F<std::uint32_t>(n2, 0x2f4) = F<std::uint32_t>(who, 0xfc);
    if (!(Bits(va0) == 0.2f)) return;
    F<std::uint32_t>(n2, 0x36c) = vac;
    char* o3 = cap[3];
    std::int32_t cnt = F<std::int32_t>(n2, 0x35c);
    F<std::uint32_t>(n2, 0x370) = vb0;
    std::int32_t next = cnt + 1;
    F<std::int32_t>(n2, 0x35c) = next;
    char* header = At(o3, 0x9130);
    std::int32_t key = F<std::int32_t>(n2, 0x48);
    char* y = LowerBoundI32(header, P(o3, 0x9138), key);
    if (y == header || key < F<std::int32_t>(y, 0x20)) {
        void* kp = At(n2, 0x48);
        y = static_cast<char*>(sub_140242250(At(o3, 0x9128), y, &kp));
    }
    F<std::int32_t>(y, 0x24) = next;
}
GB_HOOK(0x14025d130, gt::avatar::PunchStateLambda_d130)

// 0x14025d370: report a tile hit on the selected actor.
void TileHitLambda_d370(void** functor, void* /*a2*/, std::uint16_t* pos, std::int32_t* a4) {
    char** cap = static_cast<char**>(*functor);
    char** inner = reinterpret_cast<char**>(cap[0]);
    char* n = FindActorNode(inner[0], cap[1]);
    std::int32_t v4 = *a4;
    char* n2 = MapAtI32(inner[1], 0x148, F<std::int32_t>(n, 0x20));
    std::uint16_t p = *pos;
    TileEvent ev;
    sub_140755220(&ev, At(n2, 0x28), static_cast<std::uint8_t>(p), static_cast<std::uint8_t>(p >> 8), v4);
    EventGuard g{&ev};
    char* fns = cap[2];
    if (F<void*>(fns, 0x10) == nullptr) sub_140b99cb0();
    void* who = F<void* (*)(void*)>(fns, 0x18)(fns);
    fns = cap[2];
    if (F<void*>(fns, 0x30) == nullptr) sub_140b99cb0();
    F<void (*)(void*, void*, void*)>(fns, 0x38)(At(fns, 0x20), &ev, &who);
}
GB_HOOK(0x14025d370, gt::avatar::TileHitLambda_d370)

// 0x14025d540: pixel position -> collision tile pointer.
char* CollisionTileLambda_d540(void** functor, char** fallback, float* px, float* py) {
    char* res_tile = *fallback;
    float x = *px;
    if (!(3.4028234663852886e+38f >= __builtin_fabsf(x))) return res_tile;
    float y = *py;
    if (!(3.4028234663852886e+38f >= __builtin_fabsf(y))) return res_tile;
    if (0.0f > x) return res_tile;
    if (0.0f > y) return res_tile;
    double dy = static_cast<double>(y);
    double dx = static_cast<double>(x);
    std::int32_t ty = Cvtt(y * 0.03125f);
    std::int32_t tx = Cvtt(0.03125f * x);
    gt::RawVector<char> tmp;
    sub_1406db7f0(&tmp, *static_cast<void**>(functor[0]));
    alignas(16) std::uint8_t res[0x40];
    sub_1406dc1f0(res, &tmp, dx, dy, tx, ty);
    for (char* e = tmp.begin; tmp.end != e; e += 0xf8) {
        RawString* s2 = reinterpret_cast<RawString*>(At(e, 0xc8));
        if (s2->p != s2->buf) sub_140af1ff0(s2->p, s2->cap + 1);
        RawString* s1 = reinterpret_cast<RawString*>(At(e, 0x18));
        if (s1->p != s1->buf) sub_140af1ff0(s1->p, s1->cap + 1);
    }
    if (tmp.begin != nullptr)
        sub_140af1ff0(tmp.begin, static_cast<std::uint64_t>(tmp.end_of_storage - tmp.begin));
    std::int32_t kind = F<std::int32_t>(res, 0);
    if (kind == 1) return nullptr;
    if (kind != 2) return res_tile;
    if ((F<std::uint64_t>(res, 0x10) & 0x8000000080000000ull) != 0) return nullptr;
    char* world = static_cast<char*>(functor[1]);
    std::uint32_t cx = F<std::uint32_t>(res, 0x10);
    std::uint32_t w = F<std::uint32_t>(world, 0x38);
    if (cx >= w) return nullptr;
    std::uint32_t cy = F<std::uint32_t>(res, 0x14);
    if (cy >= F<std::uint32_t>(world, 0x3c)) return nullptr;
    char* tiles = P(world, 0x68);
    std::uint64_t idx = static_cast<std::uint32_t>(w * cy + cx);
    std::uint64_t count = VecCount(tiles, P(world, 0x70), kInv31);
    if (idx >= count) sub_140b99ad0(GB_GP(const char, 0x140bfc530), idx, count);
    return tiles + idx * 0xf8;
}
GB_HOOK(0x14025d540, gt::avatar::CollisionTileLambda_d540)

// 0x14025d720
std::uint64_t Lambda_d720(void** functor, void* a2, void* a3, std::int32_t* a4) {
    char** cap = static_cast<char**>(*functor);
    return sub_1401bd2c0(cap[3], a2, cap[0], a3, *a4, cap[1], cap[2]);
}
GB_HOOK(0x14025d720, gt::avatar::Lambda_d720)

// 0x14025d760
std::uint64_t Lambda_d760(void** functor, void* a2) { return sub_1401abde0(*functor, a2); }
GB_HOOK(0x14025d760, gt::avatar::Lambda_d760)

namespace {
struct NodePair {
    gt::RbNodeBase* first;
    gt::RbNodeBase* second;
};
inline std::int32_t Key(const gt::RbNodeBase* n) {
    return F<std::int32_t>(n, 0x20);
}
inline gt::RbNodeBase* Dec(gt::RbNodeBase* n) { return static_cast<gt::RbNodeBase*>(sub_140aec1b0(n)); }
inline gt::RbNodeBase* Inc(gt::RbNodeBase* n) { return static_cast<gt::RbNodeBase*>(sub_140aec260(n)); }
}  // namespace

// 0x14025d800: std::map<int, ...>::_M_get_insert_hint_unique_pos(pos, key)
// (key passed by value after IPA).  Tree impl: header at +0x8, root +0x10,
// leftmost +0x18, rightmost +0x20, node_count +0x28.
NodePair* GetInsertHintUniquePos_d800(NodePair* result, char* tree, gt::RbNodeBase* pos, std::int32_t k) {
    gt::RbNodeBase* header = reinterpret_cast<gt::RbNodeBase*>(At(tree, 0x8));
    auto unique_pos = [&]() -> NodePair {
        gt::RbNodeBase* x = F<gt::RbNodeBase*>(tree, 0x10);
        gt::RbNodeBase* y = header;
        bool comp = true;
        while (x != nullptr) {
            y = x;
            comp = k < Key(x);
            x = comp ? x->left : x->right;
        }
        gt::RbNodeBase* j = y;
        if (comp) {
            if (j == F<gt::RbNodeBase*>(tree, 0x18)) return NodePair{nullptr, y};
            j = Dec(j);
        }
        if (Key(j) < k) return NodePair{nullptr, y};
        return NodePair{j, nullptr};
    };
    NodePair r;
    if (pos == header) {
        if (F<std::uint64_t>(tree, 0x28) != 0 && Key(F<gt::RbNodeBase*>(tree, 0x20)) < k)
            r = NodePair{nullptr, F<gt::RbNodeBase*>(tree, 0x20)};
        else
            r = unique_pos();
    } else if (k < Key(pos)) {
        gt::RbNodeBase* leftmost = F<gt::RbNodeBase*>(tree, 0x18);
        if (pos == leftmost) {
            r = NodePair{leftmost, leftmost};
        } else {
            gt::RbNodeBase* before = Dec(pos);
            if (Key(before) < k) {
                if (before->right == nullptr)
                    r = NodePair{nullptr, before};
                else
                    r = NodePair{pos, pos};
            } else {
                r = unique_pos();
            }
        }
    } else if (Key(pos) < k) {
        gt::RbNodeBase* rightmost = F<gt::RbNodeBase*>(tree, 0x20);
        if (pos == rightmost) {
            r = NodePair{nullptr, rightmost};
        } else {
            gt::RbNodeBase* after = Inc(pos);
            if (k < Key(after)) {
                if (pos->right == nullptr)
                    r = NodePair{nullptr, pos};
                else
                    r = NodePair{after, after};
            } else {
                r = unique_pos();
            }
        }
    } else {
        r = NodePair{pos, nullptr};
    }
    *result = r;
    return result;
}
GB_HOOK(0x14025d800, gt::avatar::GetInsertHintUniquePos_d800)

}  // namespace gt::avatar
