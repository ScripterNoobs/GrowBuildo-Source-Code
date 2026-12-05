// Batch gt-0452 (index 451): 0x14077a3e0..0x14077bdb4.
//
// 0x14077a3e0  predicate on a std::string: "lua_<1..19 digits>_<1..19 digits>"
//              with both numbers <= INT64_MAX (compared as text).
// 0x14077a580  string list accessor (index or a function-local static empty
//              std::string at 0x140df0ee0, guard 0x140df0ec0, atexit 0x140779f60).
// 0x14077a630  same accessor, returns 5 when the element is "center", else 0.
// 0x14077a730  returns prefix + list[idx] + "``" (by value, hidden result ptr).
// 0x14077aad0  if count < idx: push std::string(cstr) into owner+0x70.
// 0x14077abe0  effect spawner: optional std::function hook, override check
//              (0x1407b9a00), composite effects (types 34/46/48/204/232) that
//              recurse with randomised positions, type whitelist, then pool slot
//              selection (free slot or lowest priority) and 0x140762e10.
//
// Translated from text/chunks/140770830.asm (lines 8468..) and out/cache/text.dis;
// the assembly was authoritative for the argument lists (Hex-Rays lost all
// stack/xmm arguments of the recursive calls) and for the type whitelist.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_451_types.hpp"

using gt::lua_bridge::b451::CountedOwner;
using gt::lua_bridge::b451::PrefixedList;
using gt::lua_bridge::b451::Str;
using gt::lua_bridge::b451::StrListRef;
using gt::world::b451::EffectSpawner;
using gt::world::b451::Function;
using gt::world::b451::PoolSlot;
using gt::world::b451::PoolVector;
using gt::world::b451::Vec2;

extern "C" {
// imports (thunks)
int b451_memcmp(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");
std::uint64_t b451_strlen(const char* s) __asm__("strlen");
void* b451_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");

// runtime
std::uint64_t sub_140a3ad40(const Str* s, char c, std::uint64_t pos);          // string::find(char, size_t)
void sub_140ad2260(Str* s, std::uint64_t n);                                   // string::reserve
Str* sub_140ad2390(Str* s, const char* p, std::uint64_t n);                    // string::_M_append
char* sub_140ad2550(Str* s, std::uint64_t* cap, std::uint64_t old_cap);        // string::_M_create
void sub_140acf650(Str* s);                                                    // string::_M_dispose
[[noreturn]] void sub_140b99a30(const char* what);                             // std::__throw_length_error
void sub_140af1ff0(void* p, std::uint64_t size);                               // operator delete(void*, size_t)
int sub_140af2500(void* guard);                                                // __cxa_guard_acquire
void sub_140af2630(void* guard);                                               // __cxa_guard_release
int sub_140001460(void (*fn)());                                               // atexit wrapper
void* sub_140af2120(std::uint64_t size);                                       // __cxa_allocate_exception
void sub_140af2410(void* ex);                                                  // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void (*dtor)(void*));      // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                               // exception ctor (typeinfo via 0x140d06aa0)
void sub_140ac61e0(void* self);                                                // its destructor
void sub_140aa9330(void* self, const char* msg);                               // exception ctor (typeinfo via 0x140d06a60)
void sub_140aa9490(void* self);                                                // its destructor

// original code
int sub_140158f90(const char* data, std::uint64_t size, std::uint64_t pos,
                  std::uint64_t n, const char* s);                             // compare substr(pos, n) with s
void sub_140779f60();                                                          // static string destructor (atexit)
void sub_14015d8b0(void* container, Str* s);                                   // container append(string&&)
int sub_14077abe0(EffectSpawner* self, int type, float x, float y, float a5, float a6,
                  float a7, int a8, void* rng, void* a10);                     // this function (recursion)
bool sub_1407b9a00(EffectSpawner* self, int type, float x, float y, float a5, float a6,
                   float a7, int a8, void* rng, void* a10, int* result);
void sub_140762e10(PoolSlot* slot, int type, float x, float y, float a5, float a6, float a7,
                   int a8, void* rng, void* a10, void* p90, void* p70, void* p7138,
                   void* v30, void* v20, void* v28);
float sub_14075f560(void* rng, float lo, float hi);                            // random float in range
int sub_14075f4c0(void* rng, int lo, int hi);
int sub_14078e820(int n, Function* fn);
void sub_140075c40(Str* s, const char* cstr, void* alloc);                     // std::string(const char*)
void sub_140792d50(Vec2 pos, Str* name, Function* owner);                      // play positional sound
bool sub_140779c50(void* dst, const void* src, int op);                        // lambda manager
int sub_140779f00(const void* functor);                                        // lambda invoker
}

namespace gt::lua_bridge {

namespace {

constexpr std::uint64_t kGuardVa = 0x140df0ec0;
constexpr std::uint64_t kStaticVa = 0x140df0ee0;

// Function-local static empty std::string shared by 0x14077a580/630/730.
inline void EnsureEmptyStatic() {
    if (GB_G(std::uint8_t, kGuardVa) == 0 && sub_140af2500(GB_GP(void, kGuardVa)) != 0) {
        GB_G(char, 0x140df0ef0) = 0;
        GB_G(char*, 0x140df0ee0) = GB_GP(char, 0x140df0ef0);
        GB_G(std::uint64_t, 0x140df0ee8) = 0;
        sub_140001460(sub_140779f60);
        sub_140af2630(GB_GP(void, kGuardVa));
    }
}

// Landing pad of a local std::string: _M_dispose on unwind only.
struct StrUnwindGuard {
    Str* s;
    ~StrUnwindGuard() {
        if (s) sub_140acf650(s);
    }
};

}  // namespace

bool sub_14077a3e0(const Str* s) {
    std::uint64_t size = s->size;
    if (size - 1 > 0x2a) return false;
    std::uint64_t n = size > 4 ? 4 : size;
    int c = b451_memcmp(s->p, GB_GP(const char, 0x140ca8c8f), n);  // "lua_"
    if ((static_cast<std::uint32_t>(c) | static_cast<std::uint32_t>(n - 4)) != 0) return false;
    std::uint64_t us = sub_140a3ad40(s, '_', 4);
    if (us - 5 > 0x12) return false;
    const char* d = s->p;
    if (static_cast<std::uint8_t>(d[4] - 0x31) > 8) return false;
    const char* q = d + 4;
    do {
        if (static_cast<std::uint8_t>(*q - 0x30) > 9) return false;
        ++q;
    } while (q != d + us);
    std::uint64_t sz;
    if (us == 0x17) {
        sz = s->size;
        if (sub_140158f90(d, sz, 4, 0x13, GB_GP(const char, 0x140ca8c94)) > 0) return false;
    } else {
        sz = s->size;
    }
    std::uint64_t p1 = us + 1;
    std::uint64_t rem = sz - p1;
    if (rem - 1 > 0x12) return false;
    if (static_cast<std::uint8_t>(d[us + 1] - 0x31) > 8) return false;
    if (p1 < sz) {
        const char* r = d + us + 1;
        for (;;) {
            if (static_cast<std::uint8_t>(*r - 0x30) > 9) return false;
            ++r;
            if (d + sz == r) break;
        }
    }
    if (rem != 0x13) return true;
    return sub_140158f90(d, sz, p1, 0x13, GB_GP(const char, 0x140ca8c94)) <= 0;
}

Str* sub_14077a580(const StrListRef* list, std::uint64_t idx) {
    EnsureEmptyStatic();
    Str* r = GB_GP(Str, kStaticVa);
    if (idx < *list->count) return *list->items + idx;
    return r;
}

std::int32_t sub_14077a630(const StrListRef* list, std::uint64_t idx) {
    EnsureEmptyStatic();
    const Str* e;
    if (idx >= *list->count) {
        e = GB_GP(Str, kStaticVa);
        if (GB_G(std::uint64_t, 0x140df0ee8) != 6) return 0;
    } else {
        e = *list->items + idx;
        if (e->size != 6) return 0;
    }
    if (*reinterpret_cast<const std::uint32_t*>(e->p) == 0x746e6563u &&       // "cent"
        *reinterpret_cast<const std::uint16_t*>(e->p + 4) == 0x7265u)          // "er"
        return 5;
    return 0;
}

Str* sub_14077a730(Str* result, const PrefixedList* src, std::uint64_t idx) {
    StrListRef* list = src->list;
    EnsureEmptyStatic();
    const Str* e;
    std::uint64_t esize;
    if (idx >= *list->count) {
        esize = GB_G(std::uint64_t, 0x140df0ee8);
        e = GB_GP(Str, kStaticVa);
    } else {
        e = *list->items + idx;
        esize = e->size;
    }
    const char* edata = e->p;
    const Str* pre = src->prefix;
    std::uint64_t psize = pre->size;
    const char* pdata = pre->p;

    Str tmp;
    tmp.p = tmp.buf;
    tmp.buf[0] = 0;
    tmp.size = 0;
    StrUnwindGuard g{&tmp};
    sub_140ad2260(&tmp, psize + esize);
    if (0x7ffffffffffffffeull - tmp.size < psize) sub_140b99a30(GB_GP(const char, 0x140ca8caf));
    sub_140ad2390(&tmp, pdata, psize);
    if (0x7ffffffffffffffeull - tmp.size < esize) sub_140b99a30(GB_GP(const char, 0x140ca8caf));
    sub_140ad2390(&tmp, edata, esize);
    if (tmp.size + 0x8000000000000003ull <= 1) sub_140b99a30(GB_GP(const char, 0x140ca8caf));
    Str* r = sub_140ad2390(&tmp, GB_GP(const char, 0x140ca8cc4), 2);  // "``"
    g.s = nullptr;

    // inline move construction of *result from *r
    result->p = result->buf;
    std::uint64_t rsize;
    if (r->p != r->buf) {
        result->p = r->p;
        result->cap = r->cap;
        rsize = r->size;
    } else {
        std::uint32_t len = static_cast<std::uint32_t>(r->size + 1);
        if (len != 0) b451_memcpy(result->buf, r->buf, len);
        rsize = r->size;
    }
    result->size = rsize;
    r->p = r->buf;
    r->buf[0] = 0;
    r->size = 0;
    if (tmp.p != tmp.buf) sub_140af1ff0(tmp.p, tmp.cap + 1);
    return result;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x14077a3e0, gt::lua_bridge::sub_14077a3e0)
GB_HOOK(0x14077a580, gt::lua_bridge::sub_14077a580)
GB_HOOK(0x14077a630, gt::lua_bridge::sub_14077a630)
GB_HOOK(0x14077a730, gt::lua_bridge::sub_14077a730)

namespace gt::world {

namespace {

struct StrUnwindGuard {
    Str* s;
    ~StrUnwindGuard() {
        if (s) sub_140acf650(s);
    }
};

// Landing pad around an exception constructor: __cxa_free_exception.
struct ExceptionGuard {
    void* ex;
    ~ExceptionGuard() {
        if (ex) sub_140af2410(ex);
    }
};

[[noreturn]] void ThrowAc6080(const char* msg) {
    void* ex = sub_140af2120(0x10);
    ExceptionGuard g{ex};
    sub_140ac6080(ex, msg);
    g.ex = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), sub_140ac61e0);
}

[[noreturn]] void ThrowAa9330(const char* msg) {
    void* ex = sub_140af2120(0x10);
    ExceptionGuard g{ex};
    sub_140aa9330(ex, msg);
    g.ex = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a60), sub_140aa9490);
}

// Local std::function destroyed with op 3 (__destroy_functor) by its manager.
struct FunctionGuard {
    Function* f;
    ~FunctionGuard() {
        if (f->manager)
            reinterpret_cast<bool (*)(void*, const void*, int)>(f->manager)(f, f, 3);
    }
};

inline bool Bt(std::uint64_t mask, std::uint32_t bit) { return (mask >> (bit & 63)) & 1; }

// Type whitelist (0x14077b020..0x14077b632 / 0x14077bc02..0x14077bca6),
// translated in the original test order.  true -> pool spawn (0x14077adb4),
// false -> "Signed Add dispatch not recovered for this type".
bool IsPooledType(int t) {
    switch (t) {
    case 0x07: case 0x11: case 0x1c: case 0x74: case 0x20: case 0x62: case 0xe7: case 0x52:
    case 0xee: case 0x3a: case 0x3b: case 0x46: case 0x5d: case 0x63: case 0x64: case 0x6b:
    case 0x06: case 0x50: case 0x82: case 0x18: case 0x19: case 0xe9: case 0xec: case 0x41:
    case 0x71: case 0x98: case 0x5f: case 0xea: case 0x66: case 0x4e: case 0xdf: case 0x12:
    case 0x1a: case 0x0e: case 0x21: case 0xa9: case 0xe5: case 0x9a: case 0x91: case 0x85:
    case 0x86: case 0x69: case 0x03: case 0x54: case 0x4d: case 0x15: case 0xc9: case 0xc0:
    case 0x83: case 0xa0: case 0xa1: case 0xaa: case 0xbe: case 0x68:
        return true;
    default:
        break;
    }
    bool skip_to_b275 = false;
    if (static_cast<std::uint32_t>(t - 0x9b) <= 0x1a) {
        if (!Bt(0xfffffffff81cf3fcull, static_cast<std::uint32_t>(t - 0x9b))) return true;
        if (t == 0x9d) return true;
        skip_to_b275 = true;
    }
    if (!skip_to_b275) {
        if (t == 0x0f || t == 0x8f || t == 0xd9) return true;
    }
    // 0x14077b275
    switch (t) {
    case 0x51: case 0x6c: case 0x6a: case 0x89: case 0x8d: case 0x3e: case 0x3d: case 0x81:
        return true;
    default:
        break;
    }
    std::uint32_t lowmask = (static_cast<std::uint32_t>(t) & 0xffffff00u) |
                            (static_cast<std::uint32_t>(t) & 0x7fu);
    if (lowmask == 0x1f) return true;
    if (t == 0x3f || t == 0x67) return true;
    std::uint32_t eax = static_cast<std::uint32_t>(t) & 0xfffffffdu;
    if (eax == 0x90) return true;
    switch (t) {
    case 0x93: case 0xc8: case 0xcf: case 0xe2: case 0xd2: case 0x8a: case 0x9e: case 0xcb:
    case 0xd1: case 0xda: case 0x40: case 0x79: case 0x7b: case 0xa4: case 0x0c: case 0x3c:
    case 0x0a: case 0x7e: case 0x75: case 0xdb: case 0x10: case 0x1e: case 0x78: case 0x8e:
    case 0x59: case 0x73: case 0x80: case 0xca: case 0xed: case 0x70: case 0x57: case 0x6e:
    case 0x47: case 0x8b: case 0x8c: case 0x37: case 0x7a: case 0x5e:
        return true;
    default:
        break;
    }
    std::uint32_t edx = static_cast<std::uint32_t>(t - 0x34);
    bool to_b4a2 = false;
    if (edx <= 0x22) {
        if (!Bt(0xfffffff9ff3ffffcull, edx)) return true;
        to_b4a2 = true;
    }
    if (!to_b4a2) {
        if (t == 0xa3 || t == 0x16) return true;
    }
    // 0x14077b4a2
    switch (t) {
    case 0x58: case 0x23: case 0x39: case 0x08: case 0x14: case 0xce:
        return true;
    default:
        break;
    }
    if (static_cast<std::uint32_t>(t) <= 2) return true;
    if (t == 5) return true;
    if ((static_cast<std::uint32_t>(t) & 0xffffffdfu) == 0x0b) return true;
    switch (t) {
    case 0x7f: case 0x44: case 0x4c: case 0xe0: case 0x6d: case 0x13: case 0x4f: case 0x65:
    case 0x33: case 0x5b: case 0x6f: case 0xc1: case 0xc2: case 0x7c:
        return true;
    default:
        break;
    }
    if (eax == 0xad || eax == 0xb9) return true;
    if ((static_cast<std::uint32_t>(t - 0xbc) & 0xffffffeeu) == 0) return true;
    switch (t) {
    case 0xc4: case 0xc7: case 0xd3: case 0xe6: case 0xae: case 0xc3:
        return true;
    default:
        break;
    }
    std::uint32_t i1b = static_cast<std::uint32_t>(t - 0x1b);
    if (i1b <= 0x2e) {
        if (Bt(0x64000084fc01ull, i1b)) return true;
        goto b60f;
    }
    // 0x14077bc02
    if (t > 0x84) {
        // 0x14077bc88
        std::uint32_t i87 = static_cast<std::uint32_t>(t - 0x87);
        if (i87 > 0x12) goto b60f;
        if (Bt(0x42003ull, i87)) return true;
        goto bc2a;
    }
    if (t <= 0x52) goto b60f;
    if (Bt(0x2041880000281ull, static_cast<std::uint32_t>(t - 0x53))) return true;
    goto bc2a;
b60f: {
        std::uint32_t ia7 = static_cast<std::uint32_t>(t - 0xa7);
        if (ia7 > 0x31) goto bc2a;
        if (Bt(0x26200c10b8001ull, ia7)) return true;
        return false;
    }
bc2a: {
        std::uint32_t idc = static_cast<std::uint32_t>(t - 0xdc);
        if (idc > 0xf) return false;
        if (Bt(0x81a5ull, idc)) return true;
        return false;
    }
}

using SpawnHook = void (*)(void* functor, int* type, float* x, float* y, float* a5, float* a6,
                           float* a7, int* a8);

}  // namespace

std::int32_t sub_14077abe0(EffectSpawner* self, int type, float x, float y, float a5, float a6,
                           float a7, int a8, void* rng, void* a10) {
    if (self->on_spawn_71f8.manager != nullptr) {
        int c_type = type;
        float c_x = x;
        float c_y = y;
        float c_a5 = a5;
        float c_a6 = a6;
        float c_a7 = a7;
        int c_a8 = a8;
        reinterpret_cast<SpawnHook>(self->on_spawn_71f8.invoker)(
            &self->on_spawn_71f8, &c_type, &c_x, &c_y, &c_a5, &c_a6, &c_a7, &c_a8);
    }
    int res = -1;
    bool handled = sub_1407b9a00(self, type, x, y, a5, a6, a7, a8, rng, a10, &res);
    if (handled) return res;

    if (((type - 0x2e) & ~2) == 0) {
        if (type == 0x2e) {
            // 0x14077b668: level-up
            Function* owner = self->audio_owner_28;
            Vec2 pos{x, y};
            if (owner == nullptr || owner->manager == nullptr)
                ThrowAc6080(GB_GP(const char, 0x140ca8ce0));  // "level-up audio owner unavailable"
            reinterpret_cast<void (*)(void*)>(owner->invoker)(owner);
            Function* owner2 = self->audio_owner_28;
            {
                Str name;
                char alloc_tag;
                sub_140075c40(&name, GB_GP(const char, 0x140ca8cc7), &alloc_tag);  // "audio/levelup2.wav"
                StrUnwindGuard g{&name};
                sub_140792d50(pos, &name, owner2);
                g.s = nullptr;
                sub_140acf650(&name);
            }
            const float k = GB_G(float, 0x140caa46c);  // 8.0
            float xlo = x - k;
            float xhi = x + k;
            float ylo = y - k;
            float yhi = k + y;
            for (int i = 16; i != 0; --i) {
                float rx = sub_14075f560(rng, xlo, xhi);
                float ry = sub_14075f560(rng, ylo, yhi);
                float ang = sub_14075f560(rng, 0.0f, GB_G(float, 0x140caa470));  // 360
                sub_14077abe0(self, 0x2f, rx, ry, ang, 0.0f, 0.0f, 0, rng, a10);
            }
            return -1;
        }
        // type 0x30
        const float k = GB_G(float, 0x140caa510);  // 16.0
        float xlo = x - k;
        float xhi = x + k;
        float ylo = y - k;
        float yhi = k + y;
        for (int i = 16; i != 0; --i) {
            float rx = sub_14075f560(rng, xlo, xhi);
            float ry = sub_14075f560(rng, ylo, yhi);
            sub_14077abe0(self, 0x31, rx, ry, 0.0f, 0.0f, 0.0f, 0, rng, a10);
        }
        return -1;
    }

    bool pooled;
    if (type == 0xe8) {
        // 0x14077bb1b
        const float k = GB_G(float, 0x140caa46c);  // 8.0
        float xhi = x + k;
        float xlo = x - k;
        float yhi = y + k;
        float ylo = y - k;
        for (int i = 5; i != 0; --i) {
            float r = sub_14075f560(rng, GB_G(float, 0x140caa478), GB_G(float, 0x140caa474));
            float ang = a5 + r;
            if (0.0f > ang) ang = ang + GB_G(float, 0x140caa470);
            if (ang >= GB_G(float, 0x140caa470)) ang = ang - GB_G(float, 0x140caa470);
            float rx = sub_14075f560(rng, xlo, xhi);
            float ry = sub_14075f560(rng, ylo, yhi);
            sub_14077abe0(self, 0xe9, rx, ry, ang, 0.0f, 0.0f, 0, rng, a10);
        }
        return -1;
    } else if (type == 0xcc) {
        // 0x14077b810
        for (int it = 0; it != 6; ++it) {
            float ra = sub_14075f560(rng, 0.0f, GB_G(float, 0x140caa47c));   // 2.0
            float ang = sub_14075f560(rng, 0.0f, GB_G(float, 0x140caa470));  // 360
            float dx = sub_14075f560(rng, GB_G(float, 0x140caa480), GB_G(float, 0x140caa510));
            float dy = sub_14075f560(rng, GB_G(float, 0x140caa480), GB_G(float, 0x140caa510));
            float scale = ra;
            if (it == 0) scale = GB_G(float, 0x140caa468);  // 0.1
            float count;
            if (*reinterpret_cast<void**>(static_cast<char*>(rng) + 0x50) != nullptr) {
                Function f;
                f.functor[0] = rng;
                f.functor[1] = nullptr;
                f.manager = reinterpret_cast<void*>(&sub_140779c50);
                f.invoker = reinterpret_cast<void*>(&sub_140779f00);
                int n;
                {
                    FunctionGuard g{&f};
                    n = sub_14078e820(3, &f);
                }
                count = static_cast<float>(n + 1);
            } else {
                int n = sub_14075f4c0(rng, 0, 3);
                count = static_cast<float>(n + 1);
            }
            float px = dx + x;
            float py = dy + y;
            sub_14077abe0(self, 0xcd, px, py, ang, scale, count, 0, rng, a10);
            for (int j = 5; j != 0; --j) {
                ang = ang + GB_G(float, 0x140caa484);  // 60
                if (ang >= GB_G(float, 0x140caa470)) ang = ang - GB_G(float, 0x140caa470);
                sub_14077abe0(self, 0xcd, px, py, ang, scale, count, 0, rng, a10);
            }
        }
        pooled = IsPooledType(type);  // continues at 0x14077b020
    } else if (type == 0x22) {
        // 0x14077ba34
        const float k = GB_G(float, 0x140caa46c);  // 8.0
        float xhi = x + k;
        float xlo = x - k;
        float yhi = y + k;
        float ylo = y - k;
        for (int i = 10; i != 0; --i) {
            float r = sub_14075f560(rng, GB_G(float, 0x140caa478), GB_G(float, 0x140caa474));
            float ang = a5 + r;
            if (0.0f > ang) ang = ang + GB_G(float, 0x140caa470);
            if (ang >= GB_G(float, 0x140caa470)) ang = ang - GB_G(float, 0x140caa470);
            float rx = sub_14075f560(rng, xlo, xhi);
            float ry = sub_14075f560(rng, ylo, yhi);
            sub_14077abe0(self, 0x23, rx, ry, ang, 0.0f, 0.0f, 0, rng, a10);
        }
        return -1;
    } else if (((type - 0x2f) & ~2) == 0) {
        pooled = true;
    } else if (type == 9 || type == 4) {
        pooled = true;
    } else {
        pooled = IsPooledType(type);
    }
    if (!pooled)
        ThrowAc6080(GB_GP(const char, 0x140ca8d08));  // "Signed Add dispatch not recovered for this type"

    // 0x14077adb4: pool slot selection
    std::int32_t count = self->pool_count_40;
    if (count <= 0) return -1;
    PoolSlot* slot;
    std::uint32_t sel = 0xffffffffu;
    PoolVector* vec = self->pool_vec_38;
    if (vec != nullptr) {
        PoolSlot* p = vec->begin;
        std::uint64_t n = static_cast<std::uint64_t>(
                              (reinterpret_cast<char*>(vec->end) - reinterpret_cast<char*>(vec->begin)) >> 3) *
                          0x6db6db6db6db6db7ull;
        std::uint32_t best = 9999;
        std::uint32_t cur = 0;
        std::uint64_t i = 0;
        for (;;) {
            if (i >= n)
                ThrowAa9330(GB_GP(const char, 0x140ca8d38));  // "V1 selected pool pointer outside native storage"
            if (p->used == 0) {
                sel = cur;
                goto have_vec;
            }
            if (static_cast<std::uint32_t>(p->priority) < best) {
                sel = cur;
                best = p->priority;
            }
            ++i;
            if (static_cast<std::uint64_t>(static_cast<std::uint32_t>(count)) == i) break;
            ++p;
            cur = static_cast<std::uint32_t>(i);
        }
        if (sel == 0xffffffffu) return -1;
    have_vec: {
            PoolSlot* b = vec->begin;
            std::uint64_t n2 = static_cast<std::uint64_t>(
                                   (reinterpret_cast<char*>(vec->end) - reinterpret_cast<char*>(b)) >> 3) *
                               0x6db6db6db6db6db7ull;
            if (static_cast<std::uint64_t>(sel) >= n2)
                ThrowAa9330(GB_GP(const char, 0x140ca8d38));
            slot = b + sel;
        }
    } else {
        PoolSlot* p = self->pool;
        std::uint32_t best = 9999;
        std::uint32_t i = 0;
        for (;;) {
            if (p->used == 0) {
                sel = i;
                goto have_emb;
            }
            if (static_cast<std::uint32_t>(p->priority) < best) {
                sel = i;
                best = p->priority;
            }
            ++i;
            if (static_cast<std::uint32_t>(count) == i) break;
            ++p;
            if (i == 0x200)
                ThrowAa9330(GB_GP(const char, 0x140ca8d68));  // "V1 embedded pool pointer outside native storage"
        }
        if (sel == 0xffffffffu) return -1;
    have_emb:
        if (static_cast<std::uint64_t>(sel) > 0x1ff) ThrowAa9330(GB_GP(const char, 0x140ca8d68));
        slot = &self->pool[sel];
    }
    sub_140762e10(slot, type, x, y, a5, a6, a7, a8, rng, a10, self->field_90, self->field_70,
                  self->field_7138, self->value_30, self->value_20, self->audio_owner_28);
    return static_cast<std::int32_t>(sel);
}

}  // namespace gt::world

GB_HOOK(0x14077abe0, gt::world::sub_14077abe0)

namespace gt::lua_bridge {

std::int32_t sub_14077aad0(const CountedOwner* a1, std::uint64_t idx, const char* s) {
    if (*a1->count >= idx) return 0;
    void* container = a1->owner + 0x70;
    Str tmp;
    tmp.p = tmp.buf;
    std::uint64_t len = b451_strlen(s);
    std::uint64_t cap = len;
    std::uint64_t n;
    char* d;
    if (len > 0xf) {
        char* np = sub_140ad2550(&tmp, &cap, 0);
        tmp.p = np;
        tmp.cap = cap;
        b451_memcpy(np, s, len);
        n = cap;
        d = tmp.p;
    } else if (len == 1) {
        tmp.buf[0] = s[0];
        n = len;
        d = tmp.buf;
    } else if (len == 0) {
        n = len;
        d = tmp.buf;
    } else {
        b451_memcpy(tmp.buf, s, len);
        n = cap;
        d = tmp.p;
    }
    d[n] = 0;
    tmp.size = n;
    {
        StrUnwindGuard g{&tmp};
        sub_14015d8b0(container, &tmp);
        g.s = nullptr;
    }
    if (tmp.p != tmp.buf) sub_140af1ff0(tmp.p, tmp.cap + 1);
    return 1;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x14077aad0, gt::lua_bridge::sub_14077aad0)
