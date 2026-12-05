// Batch gt-0461 (index 460): 0x14079e630 .. 0x1407a267a.
//
// Converted here:
// - 0x14079fea0  WorldTileMap: collect the tiles of a 32-px grid rectangle into a
//                std::vector<Tile*> (throws std::out_of_range
//                "WorldTileMap selected pointer outside owned storage").
// - 0x1407a01b0  WorldTileMap Collide: first tile overlapping the box
//                (x, y, x+w, y+h) that passes 0x1407b1a10.
// - 0x1407a04b0  character-render object cache add/remove (vector at +0x60,
//                cached flag at +0x34).
// - 0x1407a1380  parse "x,y|x,y|..." render animation tokens into a
//                std::vector<std::pair<int,int>> (atoi).
// - 0x1407a2440..0x1407a2560  19 empty callbacks (`ret` + padding).
// - 0x1407a2570  std::function manager of
//                gt::(anon)::pulse(int, gt::ParticleV2Context&)::{lambda()#1}.
// - 0x1407a25b0..0x1407a2670  sized-delete thunks (deleting destructors of
//                trivially destructible 0x58 / 0x168-byte objects).
//
// Translated from rebuild-asm/text/chunks/14079e630.asm, cross-checked with
// the ida-full Hex-Rays output (its `double`/`__int64` return types for the
// delete thunks and void helpers are spurious).  Landing pads (exception
// object release, std::function manager(op 3), vector / string disposal) are
// reproduced with RAII in the original order.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_460_types.hpp"

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140aa9330(void* self, const char* msg);                  // std::out_of_range(const char*)
void sub_140aa9490(void* self);                                   // ~out_of_range
void sub_140ac6080(void* self, const char* msg);                  // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                   // ~invalid_argument
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
void sub_140acf650(void* str);                                    // string::_M_dispose
int atoi(const char* s);                                          // CRT import thunk 0x1409e1640

// original code
void sub_14079fea0(void* map, const float* rect, void* out_vec, void* fn);
std::uint8_t sub_1407b1a10(void* tile, std::uint32_t a2, void* owner, std::int32_t a4, void* a5);
void sub_14025ddb0(void* vec, void* const* value);   // vector<T*>::_M_realloc_append
void sub_1404e9450(void* vec, void* const* value);   // vector<T*>::_M_realloc_append
void sub_1405c1300(void* out_vec, const void* str, const void* delim);  // split -> vector<string>
void sub_1400776c0(void* vec);                       // vector<string>::~vector
}
void* gb_memmove(void* d, const void* s, std::uint64_t n) __asm__("memmove");  // CRT import thunk 0x1409e1478
void* gb_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");    // CRT import thunk 0x1409e1470

namespace gt::world {

using b460::CollideCallbacksRaw;
using b460::StdFunctionRaw;
using b460::StdStringRaw;
using b460::StdVectorRaw;
using b460::TileGridRaw;
using b460::TileRaw;

namespace {

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] __attribute__((noinline)) void ThrowOutOfRange(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa9330(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

[[noreturn]] __attribute__((noinline)) void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// cvttss2si with the original's explicit saturation: NaN -> 0,
// v >= 2^31 -> INT32_MAX, v <= -2^31 -> INT32_MIN.
inline std::int32_t SatI32(float v) {
    if (v != v) return 0;
    if (v >= 2147483648.0f) return 0x7fffffff;
    if (-2147483648.0f >= v) return static_cast<std::int32_t>(0x80000000u);
    return static_cast<std::int32_t>(v);
}

// Local std::vector buffer released with sized delete.
struct VecGuard {
    StdVectorRaw* v;
    bool armed;
    ~VecGuard() {
        if (armed && v->begin != nullptr)
            sub_140af1ff0(v->begin, static_cast<std::uint64_t>(v->cap - v->begin));
    }
};

// Local std::function destroyed through its manager (op 3 = destroy).
struct FnGuard {
    StdFunctionRaw* f;
    ~FnGuard() {
        if (f->manager != nullptr) f->manager(f, f, 3);
    }
};

// Local std::string disposed through the original _M_dispose on unwind.
struct StrGuard {
    StdStringRaw* s;
    bool armed;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

// Local std::vector<std::string> destroyed through the original ~vector on unwind.
struct StrVecGuard {
    StdVectorRaw* v;
    bool armed;
    ~StrVecGuard() {
        if (armed) sub_1400776c0(v);
    }
};

inline void InvokeVoid(StdFunctionRaw* f) {
    reinterpret_cast<void (*)(StdFunctionRaw*)>(f->invoker)(f);
}

inline void* InvokePtr(StdFunctionRaw* f) {
    return reinterpret_cast<void* (*)(StdFunctionRaw*)>(f->invoker)(f);
}

// Inline std::string destruction (heap buffer -> sized delete of capacity + 1).
inline void DisposeInline(StdStringRaw* s) {
    if (s->p != s->local_buf)
        sub_140af1ff0(s->p, *reinterpret_cast<std::uint64_t*>(s->local_buf) + 1);
}

// One-character SSO std::string built in place (16-bit store of char + NUL).
inline void MakeChar(StdStringRaw* s, char c) {
    s->p = s->local_buf;
    *reinterpret_cast<std::uint16_t*>(s->local_buf) = static_cast<std::uint8_t>(c);
    s->length = 1;
}

constexpr const char kSelectedOutside[] = "WorldTileMap selected pointer outside owned storage";
constexpr const char kOwnerUnavailable[] = "Character-render object cache owner unavailable";
constexpr const char kInvalidated[] = "Character-render vector invalidated during cache lookup";

}  // namespace

// 0x14079fea0: rect = {x0, y0, x1, y1} in pixels; tiles are 32 px.
void sub_14079fea0(TileGridRaw* map, const float* rect, StdVectorRaw* out, StdFunctionRaw* fn) {
    std::int64_t x = SatI32(rect[0] * 0.03125f);
    const std::int32_t y_min = SatI32(rect[1] * 0.03125f);
    const std::int32_t y_max32 = SatI32((rect[3] - 1.0f) * 0.03125f);
    const std::int64_t x_max = SatI32((rect[2] - 1.0f) * 0.03125f);
    const std::int64_t y_max = y_max32;
    for (; x <= x_max; ++x) {
        for (std::int64_t y = y_min; y <= y_max; ++y) {
            if (static_cast<std::int32_t>(static_cast<std::uint32_t>(x) | static_cast<std::uint32_t>(y)) < 0)
                continue;
            const std::uint32_t w = map->width;
            if (static_cast<std::int32_t>(w) < 0) continue;
            const bool h_ok = static_cast<std::int32_t>(map->height) >= 0;
            if (!(static_cast<std::int64_t>(w) > x && h_ok)) continue;
            if (y >= static_cast<std::int64_t>(static_cast<std::uint64_t>(map->height))) continue;
            const std::uint64_t idx = static_cast<std::uint64_t>(w) * static_cast<std::uint64_t>(y) +
                                      static_cast<std::uint64_t>(x);
            StdVectorRaw* st = map->storage;
            if (idx > 0x2aaaaaa || st == nullptr) ThrowOutOfRange(kSelectedOutside);
            std::uint8_t* begin = st->begin;
            const std::uint64_t count =
                static_cast<std::uint64_t>(static_cast<std::int64_t>(st->end - begin) >> 3) *
                0xef7bdef7bdef7bdfull;
            if (idx >= count) ThrowOutOfRange(kSelectedOutside);
            void* tile = begin + idx * 0xf8;
            if (tile == nullptr) continue;
            void** e = reinterpret_cast<void**>(out->end);
            if (reinterpret_cast<void**>(out->cap) == e) {
                bool full = true;
                if (fn->manager != nullptr) {
                    InvokeVoid(fn);
                    e = reinterpret_cast<void**>(out->end);
                    full = e == reinterpret_cast<void**>(out->cap);
                }
                if (full) {
                    sub_14025ddb0(out, &tile);
                    continue;
                }
            }
            *e = tile;
            out->end = reinterpret_cast<std::uint8_t*>(e + 1);
        }
    }
}

// 0x1407a01b0
std::int32_t sub_1407a01b0(void* self, float x, float y, void** out, std::uint32_t a5, std::int32_t a6,
                           CollideCallbacksRaw* cb) {
    if (cb->get_world.manager == nullptr) sub_140b99cb0();
    void* world = InvokePtr(&cb->get_world);
    if (cb->get_tile_map.manager == nullptr) sub_140b99cb0();
    TileGridRaw* map = reinterpret_cast<TileGridRaw* (*)(StdFunctionRaw*, void*)>(cb->get_tile_map.invoker)(
        &cb->get_tile_map, world);
    void* value_40 = cb->value_40;
    const float* size = reinterpret_cast<const float*>(static_cast<std::uint8_t*>(self) + 0xc);
    const float right = x + size[0];
    const float bottom = y + size[1];
    float rect[4] = {x, y, right + 32.0f, bottom + 32.0f};

    StdVectorRaw vec{nullptr, nullptr, nullptr};
    StdFunctionRaw fn{{nullptr, nullptr}, nullptr, nullptr};
    VecGuard vg{&vec, true};
    {
        FnGuard fg{&fn};
        sub_14079fea0(map, rect, &vec, &fn);
    }

    std::uint8_t* b = vec.begin;
    std::uint8_t* e = vec.end;
    if (b == e) {
        vg.armed = false;
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(vec.cap - b));
        return 0;
    }
    const bool a6_is_1 = a6 == 1;
    TileRaw* found = nullptr;
    void** it = reinterpret_cast<void**>(b);
    for (;;) {
        void* owner = map->owner_10;
        TileRaw* t = static_cast<TileRaw*>(*it);
        if (owner == nullptr) ThrowInvalidArgument("WorldTileMap Collide world owner unavailable");
        if (sub_1407b1a10(t, a5, owner, 0, value_40) != 0) {
            const std::int32_t kind = t->kind_c8;
            if (!(kind == 7 && a6_is_1)) {
                const std::uint16_t xy = *reinterpret_cast<const std::uint16_t*>(t);
                const float ty = static_cast<float>(static_cast<std::int32_t>(xy >> 8)) * 32.0f;
                float top = 32.0f;
                if (kind == 2) top = 1.0f;
                top = top + ty;
                if (top > y && bottom > ty) {
                    const float tx = static_cast<float>(static_cast<std::int32_t>(xy & 0xff)) * 32.0f;
                    if (right > tx && tx + 32.0f > x) {
                        found = t;
                        break;
                    }
                }
            }
        }
        ++it;
        if (reinterpret_cast<void**>(e) == it) break;
    }
    vg.armed = false;
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(vec.cap - b));
    if (found == nullptr) return 0;
    *out = found;
    return 1;
}

// 0x1407a04b0
void sub_1407a04b0(void* self, void* cb) {
    const std::uint8_t cached = GB_FIELD(std::uint8_t, self, 0x34);
    StdVectorRaw* vec = &GB_FIELD(StdVectorRaw, self, 0x60);
    StdFunctionRaw* f0 = &GB_FIELD(StdFunctionRaw, cb, 0x00);
    StdFunctionRaw* f2 = &GB_FIELD(StdFunctionRaw, cb, 0xb0);
    if (GB_FIELD(std::uint32_t, self, 0x14) > 0x0fffffffu) {
        if (cached != 0) return;
        if (f2->manager == nullptr) ThrowInvalidArgument(kOwnerUnavailable);
        if (f0->manager != nullptr) {
            InvokeVoid(f0);
            if (f2->manager == nullptr) sub_140b99cb0();
        }
        void* r = InvokePtr(f2);
        if (r == nullptr) return;
        void** e = reinterpret_cast<void**>(vec->end);
        if (e == reinterpret_cast<void**>(vec->cap)) {
            sub_1404e9450(vec, &r);
        } else {
            *e = r;
            vec->end = reinterpret_cast<std::uint8_t*>(e + 1);
        }
        GB_FIELD(std::uint8_t, self, 0x34) = 1;
        return;
    }
    if (cached == 0) return;
    void** base = reinterpret_cast<void**>(vec->begin);
    if (base == reinterpret_cast<void**>(vec->end)) return;
    for (std::uint64_t i = 0;;) {
        void* item = base[i];
        if (f2->manager == nullptr) ThrowInvalidArgument(kOwnerUnavailable);
        if (f0->manager != nullptr) {
            InvokeVoid(f0);
            if (f2->manager == nullptr) sub_140b99cb0();
        }
        void* c = InvokePtr(f2);
        if (reinterpret_cast<void**>(vec->begin) != base) ThrowInvalidArgument(kInvalidated);
        std::uint8_t* end = vec->end;
        const std::uint64_t n = static_cast<std::uint64_t>(
            static_cast<std::int64_t>(end - reinterpret_cast<std::uint8_t*>(base)) >> 3);
        if (i >= n) ThrowInvalidArgument(kInvalidated);
        if (item == c) {
            void** p = base + i;
            std::uint8_t* next = reinterpret_cast<std::uint8_t*>(p + 1);
            std::uint8_t* new_end = next;
            if (end != next) {
                const std::int64_t len = end - next;
                if (len > 8) {
                    gb_memmove(p, next, static_cast<std::uint64_t>(len));
                    new_end = vec->end;
                } else {
                    if (len == 8) *p = p[1];
                    new_end = end;
                }
            }
            GB_FIELD(std::uint8_t, self, 0x34) = 0;
            vec->end = new_end - 8;
            return;
        }
        ++i;
        if (i >= n) return;
    }
}

// 0x1407a1380
void sub_1407a1380(StdVectorRaw* out, const StdStringRaw* src) {
    StdStringRaw delim;
    StdVectorRaw parts;
    MakeChar(&delim, '|');
    {
        StrGuard sg{&delim, true};
        sub_1405c1300(&parts, src, &delim);
        sg.armed = false;
    }
    DisposeInline(&delim);

    StrVecGuard pg{&parts, true};
    StdStringRaw* s = reinterpret_cast<StdStringRaw*>(parts.begin);
    StdStringRaw* const s_end = reinterpret_cast<StdStringRaw*>(parts.end);
    for (; s != s_end; ++s) {
        if (s->length == 0) continue;
        StdVectorRaw toks;
        MakeChar(&delim, ',');
        {
            StrGuard sg{&delim, true};
            sub_1405c1300(&toks, s, &delim);
            sg.armed = false;
        }
        DisposeInline(&delim);

        StrVecGuard tg{&toks, true};
        if (static_cast<std::int64_t>(toks.end - toks.begin) <= 0x20)
            ThrowInvalidArgument("Render animation token lacks a second coordinate");
        const std::int32_t a = atoi(reinterpret_cast<StdStringRaw*>(toks.begin)[0].p);
        const std::int32_t b = atoi(reinterpret_cast<StdStringRaw*>(toks.begin)[1].p);

        std::uint8_t* cap = out->cap;
        std::uint8_t* e = out->end;
        if (e != cap) {
            reinterpret_cast<std::int32_t*>(e)[0] = a;
            reinterpret_cast<std::int32_t*>(e)[1] = b;
            out->end = e + 8;
        } else {
            // inlined std::vector<std::pair<int,int>>::_M_realloc_append
            std::uint8_t* old = out->begin;
            const std::int64_t bytes = e - old;
            const std::int64_t n = bytes >> 3;
            if (n == 0x0fffffffffffffffll) sub_140b99a30("vector::_M_realloc_append");
            std::uint64_t grow = 1;
            if (n != 0) grow = static_cast<std::uint64_t>(n);
            std::uint64_t ncap = grow + static_cast<std::uint64_t>(n);
            if (ncap > 0x0fffffffffffffffull) ncap = 0x0fffffffffffffffull;
            const std::uint64_t nbytes = ncap << 3;
            std::uint8_t* np = static_cast<std::uint8_t*>(sub_140af2030(nbytes));
            *reinterpret_cast<std::int32_t*>(np + bytes) = a;
            *reinterpret_cast<std::int32_t*>(np + bytes + 4) = b;
            if (bytes != 0) np = static_cast<std::uint8_t*>(gb_memcpy(np, old, static_cast<std::uint64_t>(bytes)));
            std::uint8_t* ne = np + bytes + 8;
            if (old != nullptr) sub_140af1ff0(old, static_cast<std::uint64_t>(cap - old));
            out->begin = np;
            out->end = ne;
            out->cap = np + nbytes;
        }

        tg.armed = false;
        StdStringRaw* t = reinterpret_cast<StdStringRaw*>(toks.begin);
        StdStringRaw* const t_end = reinterpret_cast<StdStringRaw*>(toks.end);
        for (; t != t_end; ++t) DisposeInline(t);
        if (toks.begin != nullptr)
            sub_140af1ff0(toks.begin, static_cast<std::uint64_t>(toks.cap - toks.begin));
    }

    pg.armed = false;
    StdStringRaw* p = reinterpret_cast<StdStringRaw*>(parts.begin);
    StdStringRaw* const p_end = reinterpret_cast<StdStringRaw*>(parts.end);
    for (; p != p_end; ++p) DisposeInline(p);
    if (parts.begin != nullptr)
        sub_140af1ff0(parts.begin, static_cast<std::uint64_t>(parts.cap - parts.begin));
}


// 0x1407a2440: empty callback (nullsub_132).
void sub_1407a2440() {}

// 0x1407a2450: empty callback (nullsub_136).
void sub_1407a2450() {}

// 0x1407a2460: empty callback (nullsub_140).
void sub_1407a2460() {}

// 0x1407a2470: empty callback (nullsub_144).
void sub_1407a2470() {}

// 0x1407a2480: empty callback (nullsub_149).
void sub_1407a2480() {}

// 0x1407a2490: empty callback (nullsub_153).
void sub_1407a2490() {}

// 0x1407a24a0: empty callback (nullsub_157).
void sub_1407a24a0() {}

// 0x1407a24b0: empty callback (nullsub_162).
void sub_1407a24b0() {}

// 0x1407a24c0: empty callback (nullsub_166).
void sub_1407a24c0() {}

// 0x1407a24d0: empty callback (nullsub_171).
void sub_1407a24d0() {}

// 0x1407a24e0: empty callback (nullsub_175).
void sub_1407a24e0() {}

// 0x1407a24f0: empty callback (nullsub_179).
void sub_1407a24f0() {}

// 0x1407a2500: empty callback (nullsub_183).
void sub_1407a2500() {}

// 0x1407a2510: empty callback (nullsub_187).
void sub_1407a2510() {}

// 0x1407a2520: empty callback (nullsub_190).
void sub_1407a2520() {}

// 0x1407a2530: empty callback (nullsub_193).
void sub_1407a2530() {}

// 0x1407a2540: empty callback (nullsub_197).
void sub_1407a2540() {}

// 0x1407a2550: empty callback (nullsub_201).
void sub_1407a2550() {}

// 0x1407a2560: empty callback (nullsub_205).
void sub_1407a2560() {}

// 0x1407a2570: std::function manager of
// gt::(anonymous namespace)::pulse(int, gt::ParticleV2Context&)::{lambda()#1}
// (locally stored 8-byte functor).  op 0: typeinfo, 1: functor pointer,
// 2: clone, 3: destroy (trivial).
std::uint64_t sub_1407a2570(void** dest, void** src, std::int32_t op) {
    if (op != 0) {
        if (op == 1)
            *dest = src;
        else if (op == 2)
            *dest = *src;
        return 0;
    }
    *dest = GB_GP(void, 0x140cb0858);
    return 0;
}

// Sized-delete thunks: `mov edx,N; jmp operator delete(void*, size_t)`.
void sub_1407a25b0(void* self) { sub_140af1ff0(self, 0x58); }
void sub_1407a25c0(void* self) { sub_140af1ff0(self, 0x58); }
void sub_1407a25d0(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a25e0(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a25f0(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2600(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2610(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2620(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2630(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2640(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2650(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2660(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2670(void* self) { sub_140af1ff0(self, 0x168); }

}  // namespace gt::world

GB_HOOK(0x14079fea0, gt::world::sub_14079fea0)
GB_HOOK(0x1407a01b0, gt::world::sub_1407a01b0)
GB_HOOK(0x1407a04b0, gt::world::sub_1407a04b0)
GB_HOOK(0x1407a1380, gt::world::sub_1407a1380)
// 0x1407a2440..0x1407a2560: not hooked (1-byte entries, next function within 2 bytes).
GB_HOOK(0x1407a2570, gt::world::sub_1407a2570)
GB_HOOK(0x1407a25b0, gt::world::sub_1407a25b0)
GB_HOOK(0x1407a25c0, gt::world::sub_1407a25c0)
GB_HOOK(0x1407a25d0, gt::world::sub_1407a25d0)
GB_HOOK(0x1407a25e0, gt::world::sub_1407a25e0)
GB_HOOK(0x1407a25f0, gt::world::sub_1407a25f0)
GB_HOOK(0x1407a2600, gt::world::sub_1407a2600)
GB_HOOK(0x1407a2610, gt::world::sub_1407a2610)
GB_HOOK(0x1407a2620, gt::world::sub_1407a2620)
GB_HOOK(0x1407a2630, gt::world::sub_1407a2630)
GB_HOOK(0x1407a2640, gt::world::sub_1407a2640)
GB_HOOK(0x1407a2650, gt::world::sub_1407a2650)
GB_HOOK(0x1407a2660, gt::world::sub_1407a2660)
GB_HOOK(0x1407a2670, gt::world::sub_1407a2670)
