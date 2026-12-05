// Batch gt-0460 (index 459): 0x14079c0b0 .. 0x14079e630.
// World tile lookups by pixel position (OnFishing, GetTileWeAreOver,
// "standing tile" probes), the specialized render-object initializers
// (bounds-checked 32-bit field writes into a 0xb4-byte native view, renderer
// resource/surface std::function services, robe cloth setup) and a
// std::map<int, std::shared_ptr<T>> registry insert.
// Translated from the assembly (out/cache/text.dis, rebuild-asm chunk
// 140793350.asm), cross-checked with Hex-Rays.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_459_types.hpp"

using gt::batch459::IntSpMap;
using gt::batch459::IntSpMapNode;
using gt::batch459::IntSpRegistry;
using gt::batch459::RawSharedPtr;
using gt::batch459::RawVecU64;
using gt::batch459::Rect4f;
using gt::batch459::SpCounted;
using gt::enet::RawStdFunction;
using gt::enet::RawString;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* exc);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);    // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                      // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);                      // std::__throw_length_error
void* sub_140af2030(std::uint64_t size);                                // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
void sub_140075c40(void* str, const char* s, void* alloc);              // string(const char*, const allocator&)
void sub_140acf650(void* str);                                          // string::_M_dispose()
void sub_140ac6080(void* exc, const char* what);                        // invalid_argument(const char*)
void sub_140ac61e0(void* exc);                                          // ~invalid_argument()
void sub_140aa5ba0(void* exc, const char* what);                        // logic_error(const char*)
void sub_140aa5e20(void* exc);                                          // ~logic_error()
void sub_140aa9330(void* exc, const char* what);                        // std exception ctor (typeinfo 0x140d06a60)
void sub_140aa9490(void* exc);                                          // its destructor
std::uint64_t gb459_strlen(const char* s) __asm__("strlen");             // strlen import (0x1409e1260)
void* gb459_memcpy(void* dst, const void* src, std::uint64_t n) __asm__("memcpy");  // memcpy import (0x1409e1470)
float gb459_floorf(float v) __asm__("floorf");                         // floorf import (0x1409e1508)
IntSpMapNode* sub_140aec1b0(IntSpMapNode* n);                           // _Rb_tree_decrement
IntSpMapNode* sub_140aec260(IntSpMapNode* n);                           // _Rb_tree_increment
void sub_140aecde0(bool left, IntSpMapNode* node, IntSpMapNode* parent, IntSpMapNode* header);  // _Rb_tree_insert_and_rebalance
void sub_140077ce0(SpCounted* c);                                       // _Sp_counted_base::_M_release_last_use_cold

// game code
float sub_1401911b0(float a, float b);  // NaN-propagating add
std::uint32_t sub_1407ca770(void* self, std::uint32_t off);
std::uint64_t sub_1407ca810(void* self, std::uint32_t off, std::uint32_t bits);
std::uint8_t* sub_14079bfb0(std::uint64_t a, std::uint64_t b, std::uint64_t c, std::uint64_t tx, std::uint64_t ty);
std::uint8_t* sub_14079c0b0(std::uint64_t a, std::uint64_t b, std::uint64_t c, float x, float y);
Rect4f* sub_1407e3b80(Rect4f* out, void* src);
std::uint8_t* sub_140798690(void* any_data);
std::uint8_t* sub_14079ca10(Rect4f* rect, RawStdFunction* fn_id, RawStdFunction* fn_map, RawStdFunction* fn_world);
bool sub_1407b1a10(void* tile, std::int32_t id, void* world, std::int32_t zero, RawStdFunction* fn_world);
std::uint32_t sub_14079ce00(std::uint8_t* view, std::uint64_t off, std::uint32_t v);
std::uint64_t sub_14079ce80(std::uint8_t* view, std::uint8_t* fns, RawString* path, std::uint32_t off,
                            std::int32_t a5, std::int32_t a6);
RawString* sub_1407926c0(RawString* out, void* a, void* b);
std::uint32_t sub_14073e870(const void* p);
std::uint32_t sub_14073ead0(void* elem, std::uint32_t field);
void sub_140798ac0(void* dst, void* pair);
void sub_14079d290(std::uint8_t* view, std::uint8_t* fns);
void sub_14079d430(std::uint8_t* view, std::uint8_t* fns);
void sub_14079d940(std::uint8_t* view, std::uint8_t* fns);
std::uint8_t* sub_140798720(std::uint8_t* fns);
void sub_140798780(std::uint8_t* fns, std::uint32_t id, std::int32_t a, std::int32_t b);
void sub_140798810(std::uint8_t* fns, std::uint32_t v);
IntSpMapNode* sub_14079e130(IntSpMap* tree, IntSpMapNode* hint, std::int32_t** key_tuple);
void sub_140799010(RawSharedPtr** vec, const RawSharedPtr* v);  // vector<shared_ptr>::_M_realloc_append
}

namespace gt::world {

namespace {

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140ac6080(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140aa5ba0(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowViewRange(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140aa9330(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

inline void RequireCallable(const RawStdFunction* f) {
    if (f->manager == nullptr) sub_140b99cb0();
}

template <class R, class... A>
inline R Invoke(RawStdFunction* f, A... a) {
    return reinterpret_cast<R (*)(RawStdFunction*, A...)>(f->invoker)(f, a...);
}

inline RawStdFunction* Fn(std::uint8_t* base, std::uint32_t off) {
    return reinterpret_cast<RawStdFunction*>(base + off);
}

inline std::uint32_t Bits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}

inline float FromBits(std::uint32_t u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

inline bool IsNanBits(std::uint32_t u) { return (~u & 0x7f800000u) == 0 && (u & 0x7fffffu) != 0; }

inline float Quiet(std::uint32_t u) { return (u & 0x400000u) != 0 ? FromBits(u) : FromBits(u | 0x400000u); }

// The data mirror pointer at +0x1200, otherwise the object itself.
inline std::uint8_t* Mirror(std::uint8_t* o) {
    std::uint8_t* p = GB_FIELD(std::uint8_t*, o, 0x1200);
    return p != nullptr ? p : o;
}

// Pixel coordinate -> tile coordinate: v * (1/32), NaN -> 0, >= 2^31 -> INT_MAX,
// otherwise cvttss2si (the caller already rejected negative values).
inline std::uint32_t PixelToTile(float v) {
    const float t = v * GB_G(float, 0x140caf7c0);
    std::uint32_t r = 0;
    if (!(t != t)) {
        r = 0x7fffffffu;
        if (t < GB_G(float, 0x140caf794)) r = static_cast<std::uint32_t>(static_cast<std::int32_t>(t));
    }
    return r;
}

// cvttps2dq lane: out-of-range / NaN gives 0x80000000.
inline std::int32_t TruncToInt(float f) {
    if (f >= -2147483648.0f && f < 2147483648.0f) return static_cast<std::int32_t>(f);
    return static_cast<std::int32_t>(0x80000000u);
}

// (field(offA) + field(offB)) * 0.5 with NaN handling as in 0x14079c120.
float FishingHalf(std::uint8_t* self, std::uint32_t off_a, std::uint32_t off_b) {
    const std::uint32_t a = sub_1407ca770(self, off_a);
    const std::uint32_t b = sub_1407ca770(self, off_b);
    const float t = sub_1401911b0(FromBits(b), FromBits(a));
    if (IsNanBits(Bits(t))) return sub_1401911b0(t, GB_G(float, 0x140caf6e4));
    const float m = GB_G(float, 0x140caf6e4) * t;
    if (m != m) return FromBits(GB_G(std::uint32_t, 0x140caf7c4));
    return m;
}

struct LocalFunction {
    RawStdFunction f;
    ~LocalFunction() {
        if (f.manager != nullptr) f.manager(&f, &f, 3);
    }
};

struct StrGuard {
    RawString* s;
    bool live;
    ~StrGuard() {
        if (live) sub_140acf650(s);
    }
    void Dispose() {
        live = false;
        if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
    }
};

// Inlined std::string(const char*) construction (strlen, _M_create for
// lengths > 15, memcpy / single-char store).
void BuildString(RawString* s, const char* src) {
    s->p = s->buf;
    std::uint64_t len = gb459_strlen(src);
    char* p;
    if (len > 0xf) {
        const std::uint64_t n = len;
        p = sub_140ad2550(s, &len, 0);
        s->p = p;
        s->cap = len;
        gb459_memcpy(p, src, n);
    } else if (len == 1) {
        s->buf[0] = src[0];
        p = s->buf;
    } else {
        p = s->buf;
        if (len != 0) gb459_memcpy(p, src, len);
    }
    p[len] = 0;
    s->n = len;
}

// Inlined std::vector<uint64_t>::push_back (_M_realloc_append path).
void PushBackU64(RawVecU64* v, std::uint64_t value) {
    if (v->end != v->cap) {
        *v->end = value;
        v->end = v->end + 1;
        return;
    }
    std::uint64_t* old = v->begin;
    const std::uint64_t bytes = reinterpret_cast<std::uint64_t>(v->cap) - reinterpret_cast<std::uint64_t>(old);
    const std::uint64_t size = static_cast<std::uint64_t>(static_cast<std::int64_t>(bytes) >> 3);
    if (size == 0x0fffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140cad8eb));
    std::uint64_t len = size + (size != 0 ? size : 1);
    if (len > 0x0fffffffffffffffull) len = 0x0fffffffffffffffull;
    const std::uint64_t new_bytes = len * 8;
    std::uint8_t* nb = static_cast<std::uint8_t*>(sub_140af2030(new_bytes));
    *reinterpret_cast<std::uint64_t*>(nb + bytes) = value;
    if (bytes != 0) nb = static_cast<std::uint8_t*>(gb459_memcpy(nb, old, bytes));
    std::uint64_t* new_end = reinterpret_cast<std::uint64_t*>(nb + bytes + 8);
    if (old != nullptr) sub_140af1ff0(old, bytes);
    v->begin = reinterpret_cast<std::uint64_t*>(nb);
    v->end = new_end;
    v->cap = reinterpret_cast<std::uint64_t*>(nb + new_bytes);
}

inline void SpAddRef(SpCounted* c) {
    if (__atomic_fetch_add(&c->use_count, 1, __ATOMIC_ACQ_REL) == 0x7fffffff) __builtin_trap();
}

}  // namespace

// 0x14079c0b0: tile at a pixel position (negative coordinates -> null).
std::uint8_t* TileAtPixel(std::uint64_t a, std::uint64_t b, std::uint64_t c, float x, float y) {
    if (0.0f > x || 0.0f > y) return nullptr;
    const std::uint32_t tx = PixelToTile(x);
    const std::uint32_t ty = PixelToTile(y);
    return ::sub_14079bfb0(a, b, c, tx, ty);
}

// 0x14079c120: OnFishing - fishing state setup from the tile under the bobber.
std::uint64_t OnFishing(std::uint8_t* self, std::uint8_t active, std::int32_t depth, std::int32_t a4,
                        std::uint8_t* fns) {
    if (active == 0) {
        std::uint8_t* d = Mirror(self);
        if (d[0xe24] == 0x11) d[0xe24] = 0;
        return reinterpret_cast<std::uint64_t>(d);
    }
    RawStdFunction* map_fn = Fn(fns, 0);
    if (map_fn->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cadd20));

    bool hit;
    {
        const float x = FishingHalf(self, 0xdf4, 0xdec);
        const float y = FishingHalf(self, 0xdf8, 0xdf0);
        RequireCallable(map_fn);
        const std::uint8_t* key = Invoke<const std::uint8_t*>(map_fn);
        const std::uint8_t* t = ::sub_14079c0b0(*reinterpret_cast<const std::uint32_t*>(key),
                                                *reinterpret_cast<const std::uint32_t*>(key + 4),
                                                *reinterpret_cast<const std::uint64_t*>(key + 8), x, y);
        if (t == nullptr) {
            hit = false;
        } else {
            const float x2 = FishingHalf(self, 0xdf4, 0xdec);
            const float y2 = FishingHalf(self, 0xdf8, 0xdf0);
            RequireCallable(map_fn);
            const std::uint8_t* key2 = Invoke<const std::uint8_t*>(map_fn);
            const std::uint8_t* t2 = ::sub_14079c0b0(*reinterpret_cast<const std::uint32_t*>(key2),
                                                     *reinterpret_cast<const std::uint32_t*>(key2 + 4),
                                                     *reinterpret_cast<const std::uint64_t*>(key2 + 8), x2, y2);
            if (t2 == nullptr) ThrowLogicError(GB_GP(const char, 0x140cadd48));
            hit = static_cast<std::int32_t>(t2[0]) > depth;
        }
    }

    Mirror(self)[0xe10] = static_cast<std::uint8_t>(hit);

    const std::uint32_t v = sub_1407ca770(self, 0xddc);
    const float b = IsNanBits(v) ? Quiet(v) : FromBits(v) - GB_G(float, 0x140caf7cc);
    const float a = hit ? GB_G(float, 0x140caf7c8) : 0.0f;
    const float s1 = sub_1401911b0(a, b);
    const std::uint32_t w = sub_1407ca770(self, 0xdfc);
    const float s2 = sub_1401911b0(FromBits(w), s1);
    sub_1407ca810(self, 0xe98, Bits(s2));

    const std::uint32_t e00 = sub_1407ca770(self, 0xe00);
    const std::uint32_t de0 = sub_1407ca770(self, 0xde0);
    const float c = IsNanBits(de0) ? Quiet(de0) : FromBits(de0) - GB_G(float, 0x140caf768);
    const float s3 = sub_1401911b0(c, FromBits(e00));
    sub_1407ca810(self, 0xe9c, Bits(s3));

    const std::uint32_t id = sub_1407ca770(self, 0x111c);
    if (id != 0) {
        RawStdFunction* actor_fn = Fn(fns, 0x20);
        if (actor_fn->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cadd88));
        std::uint32_t k = id;
        std::uint8_t* actor = Invoke<std::uint8_t*>(actor_fn, &k);
        actor[0x85] = static_cast<std::uint8_t>(hit);
    }

    sub_1407ca810(self, 0xedc, Bits(static_cast<float>(depth)));
    sub_1407ca810(self, 0xee0, Bits(static_cast<float>(a4)));
    Mirror(self)[0xe24] = 0x11;
    Mirror(self)[0xe61] = 0;
    sub_1407ca810(self, 0xe58, 0x43070000u);
    sub_1407ca810(self, 0xe48, 0x3f800000u);
    sub_1407ca810(self, 0xe50, 0x3f800000u);
    return sub_1407ca810(self, 0xe2c, 0);
}

// 0x14079c6f0: tile at the centre of an object's rectangle (from 0x1407e3b80
// when +0x8 is set, otherwise x/y/w/h at +0x28..+0x34 of the object at +0x0).
std::uint8_t* TileAtObjectCentre(void** self, void** functor) {
    LocalFunction lf;
    lf.f.storage[1] = 0;
    lf.f.manager = GB_G(gt::enet::StdFunctionManager, 0x140caf7d0);
    lf.f.invoker = reinterpret_cast<void*>(&::sub_140798690);
    void* rect_src = self[1];
    if (rect_src != nullptr) {
        lf.f.storage[0] = reinterpret_cast<std::uint64_t>(*functor);
        Rect4f r;
        ::sub_1407e3b80(&r, rect_src);
        const std::uint8_t* key = ::sub_140798690(&lf.f);
        const float y = (r.y1 - r.y0) * GB_G(float, 0x140caf6e4) + r.y0;
        const float x = (r.x1 - r.x0) * GB_G(float, 0x140caf6e4) + r.x0;
        return ::sub_14079c0b0(*reinterpret_cast<const std::uint32_t*>(key),
                               *reinterpret_cast<const std::uint32_t*>(key + 4),
                               *reinterpret_cast<const std::uint64_t*>(key + 8), x, y);
    }
    lf.f.storage[0] = reinterpret_cast<std::uint64_t>(*functor);
    const std::uint8_t* obj = static_cast<const std::uint8_t*>(self[0]);
    const float ox = GB_FIELD(float, obj, 0x28);
    const float oy = GB_FIELD(float, obj, 0x2c);
    const float right = ox + GB_FIELD(float, obj, 0x30);
    const float bottom = oy + GB_FIELD(float, obj, 0x34);
    const std::uint8_t* key = ::sub_140798690(&lf.f);
    const float y = (bottom - oy) * GB_G(float, 0x140caf6e4) + oy;
    const float x = (right - ox) * GB_G(float, 0x140caf6e4) + ox;
    return ::sub_14079c0b0(*reinterpret_cast<const std::uint32_t*>(key),
                           *reinterpret_cast<const std::uint32_t*>(key + 4),
                           *reinterpret_cast<const std::uint64_t*>(key + 8), x, y);
}

// 0x14079c8e0: GetTileWeAreOver - tile at the centre of (x, y, w, h).
std::uint8_t* GetTileWeAreOver(float x, float y, float w, float h, RawStdFunction* map_fn) {
    const float right = w + x;
    if (map_fn->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140caddb0));
    const std::uint8_t* key = Invoke<const std::uint8_t*>(map_fn);
    const float cx = (right - x) * GB_G(float, 0x140caf6e4) + x;
    if (0.0f > cx) return nullptr;
    const float bottom = h + y;
    const float cy = (bottom - y) * GB_G(float, 0x140caf6e4) + y;
    if (0.0f > cy) return nullptr;
    const std::uint32_t tx = PixelToTile(cx);
    const std::uint32_t ty = PixelToTile(cy);
    return ::sub_14079bfb0(*reinterpret_cast<const std::uint32_t*>(key),
                           *reinterpret_cast<const std::uint32_t*>(key + 4),
                           *reinterpret_cast<const std::uint64_t*>(key + 8), tx, ty);
}

// 0x14079ca10: standing tile - probes the tiles under the left edge, centre
// and right edge of the rectangle's bottom row (y1 + 1) and returns the
// centre tile, or the first edge tile accepted by 0x1407b1a10.
std::uint8_t* StandingTile(Rect4f* rect, RawStdFunction* id_fn, RawStdFunction* map_fn, RawStdFunction* world_fn) {
    if (map_fn->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140caddd8));
    const float one = GB_G(float, 0x140caf6d0);
    std::uint8_t* left;
    {
        const std::uint8_t* key = Invoke<const std::uint8_t*>(map_fn);
        const float y = (rect->y1 - rect->y0) + one + rect->y0;
        const float x = 0.0f + rect->x0;
        left = ::sub_14079c0b0(*reinterpret_cast<const std::uint32_t*>(key),
                               *reinterpret_cast<const std::uint32_t*>(key + 4),
                               *reinterpret_cast<const std::uint64_t*>(key + 8), x, y);
    }
    std::uint8_t* centre;
    {
        RequireCallable(map_fn);
        const std::uint8_t* key = Invoke<const std::uint8_t*>(map_fn);
        const float y = (rect->y1 - rect->y0) + one + rect->y0;
        const float x = (rect->x1 - rect->x0) * GB_G(float, 0x140caf6e4) + rect->x0;
        centre = ::sub_14079c0b0(*reinterpret_cast<const std::uint32_t*>(key),
                                 *reinterpret_cast<const std::uint32_t*>(key + 4),
                                 *reinterpret_cast<const std::uint64_t*>(key + 8), x, y);
    }
    std::uint8_t* right;
    {
        RequireCallable(map_fn);
        const std::uint8_t* key = Invoke<const std::uint8_t*>(map_fn);
        const float y = (rect->y1 - rect->y0) + one + rect->y0;
        const float x = (rect->x1 - rect->x0) - one + rect->x0;
        right = ::sub_14079c0b0(*reinterpret_cast<const std::uint32_t*>(key),
                                *reinterpret_cast<const std::uint32_t*>(key + 4),
                                *reinterpret_cast<const std::uint64_t*>(key + 8), x, y);
    }

    auto accepts = [&](std::uint8_t* tile) -> bool {
        RequireCallable(id_fn);
        const std::int32_t id = Invoke<std::int32_t>(id_fn);
        if (world_fn->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cade00));
        std::uint8_t* logic = Invoke<std::uint8_t*>(world_fn);
        void* world = GB_FIELD(void*, logic, 0x8);
        if (world == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cade28));
        return ::sub_1407b1a10(tile, id, world, 0, world_fn);
    };

    if (centre != nullptr && accepts(centre)) return centre;
    if (left != nullptr && accepts(left)) return left;
    if (right != nullptr && accepts(right)) centre = right;
    return centre;
}

// 0x14079cd50: standing tile of an object (rectangle from 0x1407e3b80, id
// functor bound to the object, invoker 0x1407988a0).
std::uint8_t* StandingTileOf(void* obj, RawStdFunction* map_fn, RawStdFunction* world_fn) {
    LocalFunction lf;
    lf.f.storage[0] = reinterpret_cast<std::uint64_t>(obj);
    lf.f.storage[1] = 0;
    lf.f.manager = GB_G(gt::enet::StdFunctionManager, 0x140caf7d8);
    lf.f.invoker = GB_GP(void, 0x1407988a0);
    Rect4f r;
    ::sub_1407e3b80(&r, obj);
    return ::sub_14079ca10(&r, &lf.f, map_fn, world_fn);
}

// 0x14079ce00: little-endian 32-bit write into a render-object native view
// (offsets 0..0xb0 inclusive).
std::uint32_t ViewWrite32(std::uint8_t* view, std::uint64_t off, std::uint32_t v) {
    if (off > 0xb0) ThrowViewRange(GB_GP(const char, 0x140cade50));
    view[off] = static_cast<std::uint8_t>(v);
    view[off + 1] = static_cast<std::uint8_t>(v >> 8);
    view[off + 2] = static_cast<std::uint8_t>(v >> 16);
    view[off + 3] = static_cast<std::uint8_t>(v >> 24);
    return v >> 24;
}

// 0x14079ce80: load a renderer resource (path) into view field `off`, then
// set up its surface (a5, a6) and smoothing.
std::uint64_t LoadSpecializedResource(std::uint8_t* view, std::uint8_t* fns, void* path, std::uint32_t off,
                                      std::int32_t a5, std::int32_t a6) {
    RawStdFunction* res_fn = Fn(fns, 0x20);
    if (res_fn->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cade78));
    RawStdFunction* loader = Invoke<RawStdFunction*>(res_fn);
    RawStdFunction* app_fn = Fn(fns, 0);
    if (app_fn->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cad858));
    std::uint8_t* app = Invoke<std::uint8_t*>(app_fn);
    if (loader->manager == nullptr || GB_FIELD(std::uint64_t, app, 0x68) == 0)
        ThrowInvalidArgument(GB_GP(const char, 0x140cadea8));
    RawString s;
    ::sub_1407926c0(&s, path, app + 0x10);
    {
        StrGuard g{&s, true};
        std::uint8_t flag = 0;
        RequireCallable(loader);
        const std::uint32_t handle = Invoke<std::uint32_t>(loader, &s, &flag);
        ::sub_14079ce00(view, off, handle);
        g.Dispose();
    }
    const std::uint32_t h1 = ::sub_14073e870(view + off);
    RawStdFunction* surf_fn = Fn(fns, 0x80);
    if (surf_fn->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cad888));
    std::uint32_t t28 = h1;
    std::int32_t t2c = a5;
    std::int32_t t30 = a6;
    Invoke<void>(surf_fn, &t28, &t2c, &t30);
    const std::uint32_t h2 = ::sub_14073e870(view + off);
    RawStdFunction* smooth_fn = Fn(fns, 0xa0);
    if (smooth_fn->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cad8b8));
    std::uint32_t hv = h2;
    std::uint8_t f2 = 0;
    return Invoke<std::uint64_t>(smooth_fn, &hv, &f2);
}

// 0x14079d0a0: render-object view header + optional texture load.
std::uint64_t InitViewWithTexture(std::uint8_t* view, std::uint8_t* fns, std::uint16_t kind, const char* path,
                                  std::uint8_t b10, std::uint8_t wide) {
    *reinterpret_cast<std::uint16_t*>(view) = kind;
    *reinterpret_cast<std::uint16_t*>(view + 2) = 0x51;
    RawStdFunction* pre_fn = Fn(fns, 0xe0);
    if (pre_fn->manager != nullptr) Invoke<void>(pre_fn, view);
    if (wide != 0) GB_FIELD(std::uint64_t, view, 0x78) = 0x3c23d70a00000000ull;
    RawStdFunction* app_fn = Fn(fns, 0);
    if (app_fn->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cad858));
    std::uint8_t* app = Invoke<std::uint8_t*>(app_fn);
    if (GB_FIELD(std::int32_t, app, 0x8) <= 0x20) return reinterpret_cast<std::uint64_t>(app);
    RawString s;
    {
        StrGuard g{&s, true};
        BuildString(&s, path);
        ::sub_14079ce80(view, fns, &s, 0x60, 0x20, 0x20);
        g.Dispose();
    }
    view[0x13] = 0;
    view[0x10] = b10;
    *reinterpret_cast<std::uint16_t*>(view + 0x11) = 0x14;
    return 0x14;
}

// 0x14079d290: generic render object - sheet lookup and metadata frame.
void InitGenericRenderObject(std::uint8_t* view, std::uint8_t* fns) {
    RawStdFunction* sheet_fn = Fn(fns, 0);
    if (sheet_fn->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cadee0));
    std::uint16_t item = static_cast<std::uint16_t>(GB_FIELD(std::int32_t, view, 0x10));
    std::uint8_t flag = 0;
    GB_FIELD(std::uint32_t, view, 0x60) = Invoke<std::uint32_t>(sheet_fn, &item, &flag);
    if ((view[0xa0] & 1) != 0) return;
    RawStdFunction* meta_fn = Fn(fns, 0x20);
    if (meta_fn->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cadf10));
    std::uint8_t* meta = Invoke<std::uint8_t*>(meta_fn);
    if (meta == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cadf48));
    const std::int32_t idx = GB_FIELD(std::int32_t, view, 0x10);
    if (idx < 0) return;
    const std::uint64_t begin = GB_FIELD(std::uint64_t, meta, 0x8);
    const std::uint64_t end = GB_FIELD(std::uint64_t, meta, 0x10);
    const std::uint64_t count =
        static_cast<std::uint64_t>(static_cast<std::int64_t>(end - begin) >> 3) * 0xaf8af8af8af8af8bull;
    if (static_cast<std::uint64_t>(static_cast<std::int64_t>(idx)) >= count) return;
    const std::uint64_t elem = begin + static_cast<std::uint64_t>(static_cast<std::int64_t>(idx)) * 0x118;
    if (elem == 0) return;
    const std::uint32_t r = ::sub_14073ead0(reinterpret_cast<void*>(elem), 0x24);
    const float fx = gb459_floorf(static_cast<float>(static_cast<std::int32_t>(r & 0xff)) + GB_G(float, 0x140caf6e4));
    const float fy = gb459_floorf(static_cast<float>(static_cast<std::int32_t>(r >> 8)) + GB_G(float, 0x140caf6e4));
    std::int32_t pair[2] = {TruncToInt(fx), TruncToInt(fy)};
    ::sub_140798ac0(view + 0xb8, pair);
}

// 0x14079d430: generic render object with a four-frame animation list.
void InitAnimatedRenderObject(std::uint8_t* view, std::uint8_t* fns) {
    ::sub_14079d290(view, fns + 0x40);
    GB_FIELD(std::uint32_t, view, 0xa0) |= 1;
    std::uint64_t first = 0x200000000ull;
    ::sub_140798ac0(view + 0x110, &first);
    RawVecU64* frames = reinterpret_cast<RawVecU64*>(view + 0x140);
    PushBackU64(frames, 0x200000001ull);
    PushBackU64(frames, 0x200000002ull);
    PushBackU64(frames, 0x200000003ull);
    PushBackU64(frames, 0x200000004ull);
    std::uint64_t last = 0x200000004ull;
    ::sub_140798ac0(view + 0x128, &last);
    GB_FIELD(std::uint32_t, view, 0xac) = 100;
}

// 0x14079d940: specialized renderer initializer, dispatched on the item value
// stored at view+0x0.
void InitSpecializedRenderer(std::uint8_t* view, std::uint8_t* fns) {
    const std::uint32_t kind = ::sub_14073e870(view);
    auto app_ok = [&]() -> bool { return GB_FIELD(std::int32_t, ::sub_140798720(fns), 0x8) > 0x20; };
    switch (kind) {
        case 0x51cfd8:
        case 0x51d194:
        case 0x51c904:
        case 0x51cc60:
        case 0x51ce1c:
            return;
        case 0x51d10c:
        case 0x51d084:
            if (!app_ok()) return;
            ::sub_14079ce00(view, 0xc, 4);
            ::sub_14079ce00(view, 0x10, 0xece);
            return;
        case 0x51c994: {
            ::sub_14079ce00(view, 0x10, 0x13e0);
            ::sub_14079ce00(view, 0xc, 1);
            ::sub_14079ce00(view, 0x6c, 0x808080e1u);
            view[0x70] = 0;
            ::sub_14079ce00(view, 0x74, 7);
            RawString s;
            std::uint8_t alloc;
            ::sub_140075c40(&s, GB_GP(const char, 0x140cadfad), &alloc);
            {
                StrGuard g{&s, true};
                ::sub_14079ce80(view, fns, &s, 0x78, 8, 0xa);
                g.live = false;
            }
            ::sub_140acf650(&s);
            ::sub_14079ce00(view, 0x7c, 0);
            ::sub_14079ce00(view, 0x80, 0);
            return;
        }
        case 0x51cb50:
        case 0x51cbd8:
            if (!app_ok()) return;
            ::sub_14079ce00(view, 0xc, 8);
            ::sub_14079ce00(view, 0x10, 0xca4);
            return;
        case 0x51d490:
        case 0x51d3fc: {
            if (!app_ok()) return;
            const std::uint32_t item = ::sub_14073e870(view + 0x10);
            RawStdFunction* sheet_fn = Fn(fns, 0x40);
            if (sheet_fn->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cadf80));
            std::uint16_t k = static_cast<std::uint16_t>(item);
            std::uint8_t flag = 0;
            const std::uint32_t tex = Invoke<std::uint32_t>(sheet_fn, &k, &flag);
            ::sub_14079ce00(view, 0x60, tex);
            if (tex == 0) return;
            ::sub_140798780(fns, tex, 0x20, 0x20);
            ::sub_140798810(fns, ::sub_14073e870(view + 0x60));
            return;
        }
        case 0x51ca28:
            ::sub_14079ce00(view, 0xc, 8);
            ::sub_14079ce00(view, 0x10, 0x1450);
            return;
        case 0x51d240:
            ::sub_14079d290(view, fns + 0x40);
            return;
        case 0x51d524:
            view[0x70] = 0;
            return;
        case 0x51cd94:
        case 0x51cd0c:
            if (!app_ok()) return;
            ::sub_14079ce00(view, 0xc, 8);
            ::sub_14079ce00(view, 0x10, 0x136);
            return;
        case 0x51cec8:
        case 0x51cf50:
            if (!app_ok()) return;
            ::sub_14079ce00(view, 0xc, 5);
            ::sub_14079ce00(view, 0x10, 0x12aa);
            return;
        case 0x51d5b8:
            ::sub_14079d430(view, fns);
            return;
        case 0x51cabc:
            ::sub_14079ce00(view, 0xc, 6);
            ::sub_14079ce00(view, 0x10, 0x139c);
            return;
        case 0x51d2d4:
            ::sub_14079ce00(view, 0x10, 0x1456);
            ::sub_14079ce00(view, 0xc, 6);
            ::sub_14079ce00(view, 0x74, 0);
            return;
        default:
            ThrowInvalidArgument(GB_GP(const char, 0x140cadfc8));
    }
}

// 0x14079de10: render-object view header + sheet texture, then the
// specialized initializer.
void InitViewFromSheet(std::uint8_t* view, std::uint8_t* fns, std::uint16_t kind, std::uint16_t item,
                       std::int32_t smooth, std::uint8_t need_app) {
    *reinterpret_cast<std::uint16_t*>(view) = kind;
    *reinterpret_cast<std::uint16_t*>(view + 2) = 0x51;
    RawStdFunction* pre_fn = Fn(fns, 0xe0);
    if (pre_fn->manager != nullptr) Invoke<void>(pre_fn, view);
    if (need_app != 0) {
        RawStdFunction* app_fn = Fn(fns, 0);
        if (app_fn->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cad858));
        std::uint8_t* app = Invoke<std::uint8_t*>(app_fn);
        if (GB_FIELD(std::int32_t, app, 0x8) <= 0x20) return;
    }
    RawStdFunction* sheet_fn = Fn(fns, 0x40);
    if (sheet_fn->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cadf80));
    std::uint16_t k = item;
    std::uint8_t flag = 0;
    const std::uint32_t tex = Invoke<std::uint32_t>(sheet_fn, &k, &flag);
    GB_FIELD(std::uint32_t, view, 0x60) = tex;
    if (tex != 0) {
        RawStdFunction* surf_fn = Fn(fns, 0x80);
        if (surf_fn->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cad888));
        std::uint32_t t24 = tex;
        std::int32_t t28 = smooth;
        std::int32_t t2c = smooth;
        Invoke<void>(surf_fn, &t24, &t28, &t2c);
    }
    ::sub_14079d940(view, fns);
}

// 0x14079df80: render-object view header + texture path, then the
// specialized initializer.
void InitViewFromPath(std::uint8_t* view, std::uint8_t* fns, std::uint16_t kind, const char* path) {
    *reinterpret_cast<std::uint16_t*>(view) = kind;
    *reinterpret_cast<std::uint16_t*>(view + 2) = 0x51;
    RawStdFunction* pre_fn = Fn(fns, 0xe0);
    if (pre_fn->manager != nullptr) Invoke<void>(pre_fn, view);
    RawStdFunction* app_fn = Fn(fns, 0);
    if (app_fn->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cad858));
    std::uint8_t* app = Invoke<std::uint8_t*>(app_fn);
    if (GB_FIELD(std::int32_t, app, 0x8) <= 0x20) return;
    RawString s;
    {
        StrGuard g{&s, true};
        BuildString(&s, path);
        ::sub_14079ce80(view, fns, &s, 0x60, 0x20, 0x20);
        g.Dispose();
    }
    ::sub_14079d940(view, fns);
}

// 0x14079e130: std::map<int, std::shared_ptr<T>>::_M_emplace_hint_unique
// (piecewise_construct, forward_as_tuple(key), tuple<>()).
IntSpMapNode* MapEmplaceHint(IntSpMap* tree, IntSpMapNode* hint, std::int32_t** key_tuple) {
    IntSpMapNode* node = static_cast<IntSpMapNode*>(sub_140af2030(0x38));
    const std::int32_t k = **key_tuple;
    node->value.ptr = nullptr;
    node->value.count = nullptr;
    node->key = k;
    IntSpMapNode* header = reinterpret_cast<IntSpMapNode*>(&tree->header_color);

    IntSpMapNode* pos_first = nullptr;   // existing node / left-insert marker
    IntSpMapNode* pos_second = nullptr;  // parent for insertion

    auto unique_pos = [&]() {
        IntSpMapNode* x = tree->root;
        IntSpMapNode* y = header;
        bool comp = true;
        while (x != nullptr) {
            y = x;
            comp = k < x->key;
            x = comp ? x->left : x->right;
        }
        IntSpMapNode* j = y;
        if (comp) {
            if (j == tree->leftmost) {
                pos_first = nullptr;
                pos_second = y;
                return;
            }
            j = sub_140aec1b0(j);
        }
        if (j->key < k) {
            pos_first = nullptr;
            pos_second = y;
            return;
        }
        pos_first = j;
        pos_second = nullptr;
    };

    if (hint == header) {
        if (tree->count != 0 && tree->rightmost->key < k) {
            pos_first = nullptr;
            pos_second = tree->rightmost;
        } else {
            unique_pos();
        }
    } else if (k < hint->key) {
        if (hint == tree->leftmost) {
            pos_first = tree->leftmost;
            pos_second = tree->leftmost;
        } else {
            IntSpMapNode* before = sub_140aec1b0(hint);
            if (before->key < k) {
                if (before->right == nullptr) {
                    pos_first = nullptr;
                    pos_second = before;
                } else {
                    pos_first = hint;
                    pos_second = hint;
                }
            } else {
                unique_pos();
            }
        }
    } else if (hint->key < k) {
        if (hint == tree->rightmost) {
            pos_first = nullptr;
            pos_second = tree->rightmost;
        } else {
            IntSpMapNode* after = sub_140aec260(hint);
            if (k < after->key) {
                if (hint->right == nullptr) {
                    pos_first = nullptr;
                    pos_second = hint;
                } else {
                    pos_first = after;
                    pos_second = after;
                }
            } else {
                unique_pos();
            }
        }
    } else {
        pos_first = hint;
        pos_second = nullptr;
    }

    if (pos_second != nullptr) {
        const bool insert_left = pos_first != nullptr || pos_second == header || k < pos_second->key;
        sub_140aecde0(insert_left, node, pos_second, header);
        tree->count = tree->count + 1;
        return node;
    }
    sub_140af1ff0(node, 0x38);
    return pos_first;
}

// 0x14079e460: registry[key] = sp, and sp appended to the registry's list.
void RegistryAdd(IntSpRegistry** owner, std::int32_t key, RawSharedPtr* sp) {
    IntSpRegistry* reg = *owner;
    if (reg->end == reg->cap) {
        ::sub_140799010(&reg->begin, sp);
    } else {
        RawSharedPtr* slot = reg->end;
        slot->ptr = sp->ptr;
        slot->count = sp->count;
        if (sp->count != nullptr) SpAddRef(sp->count);
        reg->end = reg->end + 1;
    }
    IntSpMap* tree = &(*owner)->map;
    IntSpMapNode* header = reinterpret_cast<IntSpMapNode*>(&tree->header_color);
    IntSpMapNode* x = tree->root;
    IntSpMapNode* y = header;
    while (x != nullptr) {
        if (x->key < key) {
            x = x->right;
        } else {
            y = x;
            x = x->left;
        }
    }
    if (y == header || key < y->key) {
        std::int32_t* kp = &key;
        y = ::sub_14079e130(tree, y, &kp);
    }
    y->value.ptr = sp->ptr;
    SpCounted* nc = sp->count;
    SpCounted* oc = y->value.count;
    if (nc == oc) return;
    if (nc != nullptr) {
        SpAddRef(nc);
        oc = y->value.count;
    }
    if (oc != nullptr) {
        if (GB_FIELD(std::uint64_t, oc, 0x8) == 0x100000001ull) {
            GB_FIELD(std::uint64_t, oc, 0x8) = 0;
            GB_VCALL(void(SpCounted*), oc, 0x10)(oc);
            GB_VCALL(void(SpCounted*), oc, 0x18)(oc);
        } else if (__atomic_sub_fetch(&oc->use_count, 1, __ATOMIC_ACQ_REL) == 0) {
            sub_140077ce0(oc);
        }
    }
    y->value.count = nc;
}

}  // namespace gt::world

GB_HOOK(0x14079c0b0, gt::world::TileAtPixel)
GB_HOOK(0x14079c120, gt::world::OnFishing)
GB_HOOK(0x14079c6f0, gt::world::TileAtObjectCentre)
GB_HOOK(0x14079c8e0, gt::world::GetTileWeAreOver)
GB_HOOK(0x14079ca10, gt::world::StandingTile)
GB_HOOK(0x14079cd50, gt::world::StandingTileOf)
GB_HOOK(0x14079ce00, gt::world::ViewWrite32)
GB_HOOK(0x14079ce80, gt::world::LoadSpecializedResource)
GB_HOOK(0x14079d0a0, gt::world::InitViewWithTexture)
GB_HOOK(0x14079d290, gt::world::InitGenericRenderObject)
GB_HOOK(0x14079d430, gt::world::InitAnimatedRenderObject)
GB_HOOK(0x14079d940, gt::world::InitSpecializedRenderer)
GB_HOOK(0x14079de10, gt::world::InitViewFromSheet)
GB_HOOK(0x14079df80, gt::world::InitViewFromPath)
GB_HOOK(0x14079e130, gt::world::MapEmplaceHint)
GB_HOOK(0x14079e460, gt::world::RegistryAdd)
