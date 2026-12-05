// Batch gt-0053 (index 52): gt-app functions 0x1400ebb00..0x1400efb8a,
// translated from the original disassembly (out/cache/text.dis,
// rebuild-asm/text/chunks/1400e3f50.asm) with ida-full Hex-Rays as a guide.
//
// Identified pieces:
//   * a parallax "background scene" object (self) with three particle arrays
//     of 24-byte elements {x, y, z, scale, flip, color}:
//       self+0x300 .. +0x4e0  (20 elements, normal mode)
//       self+0x4e0 .. +0x990  (50 elements, alternate mode, self+0x99c != 0)
//     SurfaceAnim at self+0x88 / self+0x110, three tiling Surfaces at
//     self+0x198 (stride 0x78).
//       0x1400ebb00  draw the particles whose scale lies in [lo, hi)
//                    (SurfaceAnim::BlitScaledAnim = 0x1405e01a0)
//       0x1400ebef0  draw the whole background (fill, sun, 3 parallax layers)
//       0x1400ec3e0  std::function invoker -> 0x1400ebef0(*functor, *arg)
//       0x1400ec3f0 / 0x1400ec680 / 0x1400ec910
//                    std::__introsort_loop on particles, comp a.scale < b.scale
//                    (three lambda instances, different __adjust_heap)
//       0x1400ecba0 / 0x1400ecd50 / 0x1400ecec0  std::__insertion_sort, same
//       0x1400eebb0  randomise the 50 alternate particles
//       0x1400eee70  per-frame update (OnUpdate) of the particles and music/sfx
//       0x1400ef470  draw in alternate mode
//   * 0x1400ed050 / 0x1400ed070 / 0x1400ed090 / 0x1400ed0b0: small wrappers of
//     the input event poster 0x1405d3270(kind, x, y, finger).
//   * 0x1400ed0d0 / 0x1400ed9a0: offline self-verification state machines
//     ("Live clothing background placement", "Native clothing emotion") that
//     are part of the original client; translated as-is.
//   * Proton helpers: 0x1400eeb20 Variant::GetEntity, 0x1400eeb70 tick getter,
//     0x1400ef570 destructor of a std::function<> [25] array, 0x1400ef860 /
//     0x1400ef930 / 0x1400efa20 / 0x1400efa60 menu-label helpers.
//
// Layouts are accessed with GB_FIELD (no subsystem header owns this object
// yet); the 24-byte particle element is batch-local.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world::b53 {

// layout: particle element, stride 24 (proven by the 0xaaaaaaaaaaaaaaab / 24
// arithmetic of the sort instances and the +0x18 loops).
struct Particle {
    float x;            // +0x00
    float y;            // +0x04
    float z;            // +0x08 (speed)
    float key;          // +0x0c (scale, sort key)
    std::uint8_t flip;  // +0x10
    std::uint8_t pad_11[3];
    std::uint32_t color;  // +0x14
};
static_assert(sizeof(Particle) == 24, "particle stride");
static_assert(offsetof(Particle, key) == 0x0c, "key");
static_assert(offsetof(Particle, flip) == 0x10, "flip");
static_assert(offsetof(Particle, color) == 0x14, "color");

// libstdc++ __cxx11::basic_string<char> layout (GCC 16)
struct GbString {
    char* p;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(GbString) == 32, "string");

// libstdc++ std::function<> layout
struct StdFunctionRaw {
    void* functor[2];
    bool (*manager)(void*, const void*, int);
    void* invoker;
};
static_assert(offsetof(StdFunctionRaw, manager) == 0x10, "manager");

struct Vec2 {
    float x, y;
};

struct Out1b16c0 {  // written by 0x1401b16c0 (20 bytes)
    std::uint64_t q0;
    std::uint32_t d8;
    std::uint32_t dc;
    std::uint32_t d10;
    std::uint32_t pad14;
};

}  // namespace gt::world::b53

using gt::world::b53::GbString;
using gt::world::b53::Out1b16c0;
using gt::world::b53::Particle;
using gt::world::b53::StdFunctionRaw;
using gt::world::b53::Vec2;

extern "C" {
// Proton SurfaceAnim::BlitScaledAnim(x, y, frameX, frameY, vScale, alignment,
//   rgba, rotation, vRotationPt, flipX, flipY, pBatcher, borderPadding)
void sub_1405e01a0(void* surf, float x, float y, int frameX, int frameY, const float* scale,
                   int alignment, std::uint32_t rgba, float rotation, const float* rotPt, int flipX,
                   int flipY, void* batcher, const float* padding);
// SurfaceAnim blit variant without alignment (same argument order otherwise)
void sub_1405e09b0(void* surf, float x, float y, int frameX, int frameY, const float* scale,
                   std::uint32_t rgba, float rotation, const float* rotPt, int flipX, int flipY,
                   void* batcher, const float* padding);
void sub_1405c51a0(std::uint32_t color, float x, float y, float w, float h);  // DrawFilledRect
void* sub_140008d50();                                                       // GetApp()
float gb_fmodf_call(float, float) __asm__("fmodf");                          // CRT fmodf thunk
void sub_1400ebb00(void* self, float lo, float hi, float xoff);
void sub_1400ebef0(void* self, float t);
void sub_1400ec3f0(Particle* first, Particle* last, std::int64_t depth);
void sub_1400ec680(Particle* first, Particle* last, std::int64_t depth);
void sub_1400ec910(Particle* first, Particle* last, std::int64_t depth);
void sub_1400ecd50(Particle* first, Particle* last);
void sub_1400ecec0(Particle* first, Particle* last);
void sub_1400f7d20(Particle* first, std::int64_t hole, std::int64_t len, Particle* value);
void sub_1400f7ed0(Particle* first, std::int64_t hole, std::int64_t len, Particle* value);
void sub_1400f8080(Particle* first, std::int64_t hole, std::int64_t len, Particle* value);
void* sub_1405d3270(int kind, float x, float y, int finger);
void* sub_1400ed070(float x, float y, int finger);
void* sub_1400ed0b0(void* self, float x, float y);

char* getenv(const char*);
int atoi(const char*);
void* sub_1400786b0(void* map, std::int32_t key);
void sub_1405c0d60(const char* fmt, ...);  // error log
void sub_140305160(const char* fmt, ...);  // log
Vec2* sub_1402ce160(Vec2* out, void* obj);
Vec2* sub_1402cdf80(Vec2* out, void* obj, std::int64_t index);
void sub_140061ac0(void* self, float x, float y);
std::int32_t sub_140744440(void* inv, std::int32_t id);
bool sub_1400385d0(void* inv, void** selfSlot, void* self, std::int32_t id);

[[noreturn]] void sub_140b99a80(const char* what);  // std::__throw_out_of_range
void sub_1402ce540(void* obj);
void sub_1402ce470(void* obj);
Out1b16c0* sub_1401b16c0(Out1b16c0* out, void* obj, std::int32_t key);
void sub_14002d950(void* failClosure, const char* msg);
void sub_140072850(void* self, std::int32_t id);
void sub_140088440(GbString* s, const char* beg, const char* end, int tag);
void sub_14006b830(void* self, GbString* s);
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void sub_140acf650(GbString* s);                  // basic_string::_M_dispose
std::uint32_t sub_14077cc00(void* obj, std::uint32_t id);
void sub_14006c810(void* self);
void sub_14006c8d0(void* self);
void sub_14006c980(void* self);

void sub_140088ca0(void* sig, void* variant);
std::uint32_t sub_1400ea980(void* rng);
float sub_1400eac60(void* closure, const float* lo, const float* hi);
std::uint32_t sub_1400eeb70();
void sub_1405e9590(void* ent, GbString* name);
void sub_140762c50(Particle* e, float x, float w, float h, StdFunctionRaw* fn);
void* sub_14030d300();  // GetAudioManager()
char* sub_140ad2550(GbString* s, std::uint64_t* capacity, std::uint64_t oldCapacity);  // _M_create
void sub_140075c40(GbString* s, const char* str, void* alloc);  // basic_string(const char*, alloc)
Vec2* sub_1405fa930(Vec2* out, void* ent);   // GetSize2DEntity
Vec2* sub_1405faaa0(Vec2* out, void* ent);   // GetPos2DEntity
void* sub_1405cfad0(void* db, GbString* name);  // VariantDB::GetVar
}

namespace gt::world {

namespace {

// ---- small helpers -------------------------------------------------------

inline char* P(void* p) { return static_cast<char*>(p); }

inline bool KeyLess(const Particle& a, const Particle& b) { return a.key < b.key; }

// Dispose a std::string on unwinding only (normal paths free inline exactly
// like the original).
struct StrUnwindGuard {
    GbString* s;
    bool armed;
    ~StrUnwindGuard() {
        if (armed) sub_140acf650(s);
    }
};

inline void StrDisposeInline(GbString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// std::function destructor (manager op 3 = __destroy_functor)
struct FuncGuard {
    StdFunctionRaw* f;
    ~FuncGuard() {
        if (f->manager) f->manager(f, f, 3);
    }
};

// std::map<int32_t, ...> / std::map<uint32_t, ...> lookups. Nodes: left +0x10,
// right +0x18, key +0x20, value +0x24 (or value block from +0x28).
inline char* MapFindI32(char* header, std::int32_t key) {
    char* x = GB_FIELD(char*, header, 0x8);
    char* y = header;
    while (x) {
        if (key > GB_FIELD(std::int32_t, x, 0x20)) {
            x = GB_FIELD(char*, x, 0x18);
        } else {
            y = x;
            x = GB_FIELD(char*, x, 0x10);
        }
    }
    if (y == header || key < GB_FIELD(std::int32_t, y, 0x20)) return nullptr;
    return y;
}

inline char* MapFindU32(char* header, std::uint32_t key) {
    char* x = GB_FIELD(char*, header, 0x8);
    char* y = header;
    while (x) {
        if (GB_FIELD(std::uint32_t, x, 0x20) < key) {
            x = GB_FIELD(char*, x, 0x18);
        } else {
            y = x;
            x = GB_FIELD(char*, x, 0x10);
        }
    }
    if (y == header || GB_FIELD(std::uint32_t, y, 0x20) > key) return nullptr;
    return y;
}

inline std::uint32_t MapValueU32Or0(char* header, std::uint32_t key) {
    char* n = MapFindU32(header, key);
    return n ? GB_FIELD(std::uint32_t, n, 0x24) : 0u;
}

inline bool MapRootNull(char* header) { return GB_FIELD(char*, header, 0x8) == nullptr; }

// std::__unguarded_linear_insert with comp a.key < b.key
inline void UnguardedLinearInsert(Particle* last) {
    Particle val = *last;
    Particle* next = last - 1;
    while (val.key < next->key) {
        *last = *next;
        last = next;
        --next;
    }
    *last = val;
}

// std::__insertion_sort with comp a.key < b.key
inline void InsertionSort(Particle* first, Particle* last) {
    if (first == last) return;
    for (Particle* i = first + 1; i != last; ++i) {
        if (i->key < first->key) {
            Particle val = *i;
            std::int64_t bytes = reinterpret_cast<char*>(i) - reinterpret_cast<char*>(first);
            if (bytes > 24) {
                std::memmove(reinterpret_cast<char*>(i + 1) - bytes, first, static_cast<std::size_t>(bytes));
            } else if (bytes == 24) {
                *(i + 1 - 1) = *first;
            }
            *first = val;
        } else {
            UnguardedLinearInsert(i);
        }
    }
}

using AdjustHeapFn = void (*)(Particle*, std::int64_t, std::int64_t, Particle*);
using IntroFn = void (*)(Particle*, Particle*, std::int64_t);

inline void IterSwap(Particle* a, Particle* b) {
    Particle t = *a;
    *a = *b;
    *b = t;
}

// std::__introsort_loop<Particle*, long long, comp key<key>
inline void IntrosortLoop(Particle* first, Particle* last, std::int64_t depth, IntroFn self,
                          AdjustHeapFn adjust) {
    while (reinterpret_cast<char*>(last) - reinterpret_cast<char*>(first) > 384) {
        std::int64_t len = ((reinterpret_cast<char*>(last) - reinterpret_cast<char*>(first)) >> 3) *
                           static_cast<std::int64_t>(0xaaaaaaaaaaaaaaabull);
        if (depth == 0) {
            // std::__partial_sort(first, last, last) = __heap_select + __sort_heap
            std::int64_t parent = (len >> 1) - 1;
            for (;;) {
                Particle value = first[parent];
                adjust(first, parent, len, &value);
                if (parent == 0) break;
                --parent;
            }
            while (reinterpret_cast<char*>(last) - reinterpret_cast<char*>(first) > 24) {
                --last;
                Particle value = *last;
                *last = *first;
                std::int64_t n = ((reinterpret_cast<char*>(last) - reinterpret_cast<char*>(first)) >> 3) *
                                 static_cast<std::int64_t>(0xaaaaaaaaaaaaaaabull);
                adjust(first, 0, n, &value);
            }
            return;
        }
        --depth;
        // __move_median_to_first(first, first+1, mid, last-1)
        Particle* a = first + 1;
        Particle* b = first + (len >> 1);
        Particle* c = last - 1;
        if (KeyLess(*a, *b)) {
            if (KeyLess(*b, *c))
                IterSwap(first, b);
            else if (KeyLess(*a, *c))
                IterSwap(first, c);
            else
                IterSwap(first, a);
        } else if (KeyLess(*a, *c)) {
            IterSwap(first, a);
        } else if (KeyLess(*b, *c)) {
            IterSwap(first, c);
        } else {
            IterSwap(first, b);
        }
        // __unguarded_partition(first+1, last, first)
        Particle* lo = first + 1;
        Particle* hi = last;
        for (;;) {
            while (KeyLess(*lo, *first)) ++lo;
            --hi;
            while (KeyLess(*first, *hi)) --hi;
            if (!(lo < hi)) break;
            IterSwap(lo, hi);
            ++lo;
        }
        self(lo, last, depth);
        last = lo;
    }
}

}  // namespace

// ---- 0x1400ebb00 -----------------------------------------------------------
// Draw the particles whose scale s satisfies lo <= s < hi with
// SurfaceAnim(self+0x110)::BlitScaledAnim.
void BgDrawParticles(void* self, float lo, float hi, float xoff) {
    char* s = P(self);
    void* surf = s + 0x110;
    if (GB_FIELD(std::uint8_t, s, 0x99c) != 0) {
        float fade = GB_FIELD(float, s, 0x9a0);
        if (!(fade > 0.4f)) return;
        Particle* it = reinterpret_cast<Particle*>(s + 0x4e0);
        Particle* end = reinterpret_cast<Particle*>(s + 0x990);
        if (fade > 0.8f) {
            for (; it != end; ++it) {
                float k = it->key;
                if (!(k >= lo)) continue;
                if (!(hi > k)) continue;
                float scale[2] = {k, k};
                float pad[4] = {0.0f, 0.0f, 0.0f, 0.0f};
                float px = it->x * k - xoff;
                float py = it->y * k - GB_FIELD(float, s, 0x998);
                std::uint32_t color = static_cast<std::uint32_t>(static_cast<std::int64_t>(k * 255.0f)) | 0xffffff00u;
                it->color = color;
                float rot[2] = {px + 0.0f, py + 0.0f};
                sub_1405e01a0(surf, px, py, 0, 0, scale, 0, color, 0.0f, rot, it->flip, 0, nullptr, pad);
            }
        } else {
            for (; it != end; ++it) {
                float k = it->key;
                if (!(k >= lo)) continue;
                if (!(hi > k)) continue;
                float scale[2] = {k, k};
                float pad[4] = {0.0f, 0.0f, 0.0f, 0.0f};
                float px = it->x * k - xoff;
                float py = it->y * k - GB_FIELD(float, s, 0x998);
                std::uint32_t color = it->color;
                float rot[2] = {px + 0.0f, py + 0.0f};
                sub_1405e01a0(surf, px, py, 0, 0, scale, 0, color, 0.0f, rot, it->flip, 0, nullptr, pad);
            }
        }
        return;
    }
    Particle* it = reinterpret_cast<Particle*>(s + 0x300);
    Particle* end = reinterpret_cast<Particle*>(s + 0x4e0);
    for (; it != end; ++it) {
        float k = it->key;
        if (!(k >= lo)) continue;
        if (!(hi > k)) continue;
        float scale[2] = {k, k};
        float pad[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        float px = it->x * k - xoff;
        float py = it->y * k - GB_FIELD(float, s, 0x998);
        std::uint32_t color = static_cast<std::uint32_t>(static_cast<std::int64_t>(k * 255.0f)) | 0xffffff00u;
        it->color = color;
        float rot[2] = {px + 0.0f, py + 0.0f};
        sub_1405e01a0(surf, px, py, 0, 0, scale, 0, color, 0.0f, rot, it->flip, 0, nullptr, pad);
    }
}

// ---- 0x1400ebef0 -----------------------------------------------------------
void BgDraw(void* self, float t) {
    char* s = P(self);
    float w = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
    float h = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    sub_1405c51a0(0xf2d760ffu, 0.0f, 0.0f, w, h);
    if (GB_FIELD(std::uint8_t, s, 0x99c) != 0 && !(GB_FIELD(float, s, 0x9a0) > 0.1f)) return;

    alignas(16) float arr[4] = {0.0f, 0.0f, 0.0f, 0.0f};  // first the padding rect, then the band table
    float sun = (w / 161.0f) / 6.0f;
    float vec[3];  // first the scale, then the band offsets
    vec[0] = sun;
    vec[1] = sun;
    float rot[2] = {0.0f, 0.0f};
    sub_1405e09b0(s + 0x88, 0.7f * w, 0.1f * h, 0, 0, vec, 0xffffffffu, 0.0f, rot, 0, 0, nullptr, arr);

    float tile = 0.001953125f * w;
    float period = 512.0f * tile;
    vec[0] = -46.0f;
    vec[1] = 60.0f;
    vec[2] = 0.0f;
    arr[0] = 0.0f;
    arr[1] = 0.2f;
    arr[2] = 0.4f;
    arr[3] = 0.6f;

    char* layer = s + 0x198;
    for (std::int64_t i = 1; i != 4; ++i, layer += 0x78) {
        sub_1400ebb00(self, arr[i - 1], arr[i], t);
        float x = (static_cast<float>(static_cast<std::int32_t>(i)) * -0.2f) * t;
        x = __builtin_floorf(x);
        float r = __builtin_fmodf(x, period);
        if (__builtin_isnan(r)) {
            gb_fmodf_call(x, period);
            continue;
        }
        if (r > 0.0f) r = r - period;
        if (!(w >= r)) continue;
        float k = tile - 1.0f;
        float base = vec[i - 1] * tile + (2.0f + h);
        do {
            float fw = static_cast<float>(GB_FIELD(std::int32_t, layer, 0x24));
            float fh = static_cast<float>(GB_FIELD(std::int32_t, layer, 0x28));
            float a = r + 0.0f;
            float c = base - fh;
            float b = fw + r;
            float d = fh + c;
            float e = c + 0.0f;
            float top = e - (d - e) * k;
            float right = (b - a) * k + b;
            alignas(16) float dst[4] = {a, top, right, d};
            float src[4] = {0.0f, 0.0f, fw, fh};
            float rp[2] = {r, base};
            GB_VCALL(void(void*, float*, float*, std::uint32_t, float, float*), layer, 0x20)(
                layer, dst, src, 0xffffffffu, 0.0f, rp);
            r = r + period;
        } while (w >= r);
    }
    sub_1400ebb00(self, 0.6f, 1.0f, t);

    float* p = GB_FIELD(std::uint8_t, s, 0x99c) != 0 ? &GB_FIELD(float, s, 0x138c) : &GB_FIELD(float, s, 0x1388);
    std::int64_t c64 = static_cast<std::int64_t>(*p * 255.0f);
    std::uint32_t c = static_cast<std::uint32_t>(c64);
    if (c == 0) return;
    sub_1405c51a0(c | 0xffffff00u, 0.0f, 0.0f, w, h);
    float v = *p;
    void* app = sub_140008d50();
    v = v - static_cast<float>(GB_FIELD(std::int32_t, app, 0x1e8)) / 1000.0f;
    *p = v > 0.0f ? v : 0.0f;  // maxss v, 0
}

// ---- 0x1400ec3e0: std::function invoker ----------------------------------
void BgDrawInvoker(void** functor, void* /*unused*/, const float* t) { sub_1400ebef0(*functor, *t); }

// ---- 0x1400ec3f0 / 0x1400ec680 / 0x1400ec910: __introsort_loop -------------
void ParticleIntrosortA(Particle* first, Particle* last, std::int64_t depth) {
    IntrosortLoop(first, last, depth, &sub_1400ec3f0, &sub_1400f7d20);
}
void ParticleIntrosortB(Particle* first, Particle* last, std::int64_t depth) {
    IntrosortLoop(first, last, depth, &sub_1400ec680, &sub_1400f7ed0);
}
void ParticleIntrosortC(Particle* first, Particle* last, std::int64_t depth) {
    IntrosortLoop(first, last, depth, &sub_1400ec910, &sub_1400f8080);
}

// ---- 0x1400ecba0 / 0x1400ecd50 / 0x1400ecec0: __insertion_sort ------------
void ParticleInsertionSortA(Particle* first, Particle* last) { InsertionSort(first, last); }
void ParticleInsertionSortB(Particle* first, Particle* last) { InsertionSort(first, last); }
void ParticleInsertionSortC(Particle* first, Particle* last) { InsertionSort(first, last); }

// ---- input event wrappers -------------------------------------------------
// 0x1400ed050: kind = 3 - b
void* PostInputEventKind(float x, float y, std::uint8_t b, int finger) {
    return sub_1405d3270(3 - static_cast<int>(b), x, y, finger);
}
// 0x1400ed070
void* PostInputEventMove(float x, float y, int finger) { return sub_1405d3270(2, x, y, finger); }
// 0x1400ed090
void* PostInputEventUpFinger(void* self, float x, float y, std::uint32_t finger) {
    GB_FIELD(std::uint8_t, self, 0x11448 + static_cast<std::uint64_t>(finger)) = 0;
    return sub_1405d3270(1, x, y, static_cast<int>(finger));
}
// 0x1400ed0b0
void* PostInputEventUp(void* self, float x, float y) {
    GB_FIELD(std::uint8_t, self, 0x11448) = 0;
    return sub_1405d3270(1, x, y, 0);
}

// ---- 0x1400ed0d0: live clothing background placement verifier ------------
std::int32_t VerifyClothingBackgroundPlacement(void* selfArg) {
    char* s = P(selfArg);
    void* slot = selfArg;  // [rsp+0x48], its address is handed to 0x1400385d0
    const char* const kFmt = GB_GP(const char, 0x140bd3950);
    if (GB_FIELD(std::int32_t, s, 0xe08) != 6) return 0;
    if (GB_FIELD(std::uint8_t, s, 0xedbc) == 0) return 0;
    if (GB_FIELD(char*, s, 0xed80) == nullptr) return 0;
    if (!MapFindI32(s + 0xed78, GB_FIELD(std::int32_t, s, 0xedb8))) return 0;
    if (GB_FIELD(std::uint64_t, s, 0xc298) == 0) return 0;

    std::uint32_t bg = 988;
    std::uint32_t now = GB_FIELD(std::uint32_t, s, 0x1cc);
    std::int32_t bgArg = 988;
    if (getenv(GB_GP(const char, 0x140bd38d4)) == nullptr) {
        if (getenv(GB_GP(const char, 0x140bd38f8)) != nullptr) {
            std::int32_t v = atoi(getenv(GB_GP(const char, 0x140bd38f8)));
            bgArg = v;
            bg = static_cast<std::uint32_t>(v);
        } else {
            bgArg = 3556;
            bg = 3556;
        }
    }

    std::uint32_t state = GB_FIELD(std::uint32_t, s, 0xd6c);
    if (state == 0) {
        char* r = static_cast<char*>(sub_1400786b0(s + 0xed70, GB_FIELD(std::int32_t, s, 0xedb8)));
        float fx = GB_FIELD(float, r, 0x28) * 0.03125f;
        float fy = 0.03125f * GB_FIELD(float, r, 0x2c);
        std::int32_t tx = static_cast<std::int32_t>(static_cast<std::int64_t>(fx));
        std::int32_t ty = static_cast<std::int32_t>(static_cast<std::int64_t>(fy));
        tx = tx - 2;
        GB_FIELD(std::int32_t, s, 0xd78) = ty;
        std::int32_t rowIdx = ty * GB_FIELD(std::int32_t, s, 0xec68);
        GB_FIELD(std::int32_t, s, 0xd74) = tx;
        std::uint64_t idx = static_cast<std::uint32_t>(rowIdx + tx);
        char* base = GB_FIELD(char*, s, 0xec98);
        std::uint64_t count = static_cast<std::uint64_t>((GB_FIELD(char*, s, 0xeca0) - base) >> 3) *
                              0xef7bdef7bdef7bdfull;
        if (idx >= count || GB_FIELD(std::uint16_t, base + idx * 0xf8, 0x14) != 0 ||
            GB_FIELD(std::uint16_t, base + idx * 0xf8, 0x16) != 0) {
            sub_1405c0d60(kFmt, GB_GP(const char, 0x140bd3920));
            return -1;
        }
        Vec2 pos;
        sub_1402ce160(&pos, s + 0xc038);
        float px = pos.x;
        float py = pos.y;
        sub_140061ac0(s, px, py);
        sub_1400ed070(px, static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)) * 0.35f, 0);
        sub_1400ed0b0(s, px, static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)) * 0.35f);
        GB_FIELD(std::uint64_t, s, 0xd6c) = 1ull | (static_cast<std::uint64_t>(now) << 32);
        return 0;
    }

    std::uint32_t el = now - GB_FIELD(std::uint32_t, s, 0xd70);
    if (el > 0x1f40) {
        sub_1405c0d60(kFmt, GB_GP(const char, 0x140bd3978));
        return -1;
    }
    if (el <= 0xc7) return 0;
    std::uint32_t d78 = GB_FIELD(std::uint32_t, s, 0xd78);
    std::uint32_t d74 = GB_FIELD(std::uint32_t, s, 0xd74);
    char* inv = s + 0xeba8;
    char* row = GB_FIELD(char*, s, 0xec98) +
                static_cast<std::uint64_t>(GB_FIELD(std::uint32_t, s, 0xec68) * d78 + d74) * 0xf8;

    switch (state) {
    case 1: {
        std::uint8_t* end = GB_FIELD(std::uint8_t*, s, 0xebb8);
        std::uint8_t* begin = GB_FIELD(std::uint8_t*, s, 0xebb0);
        std::uint8_t* it = begin;
        while (it != end && *reinterpret_cast<std::uint16_t*>(it) != 0xdec) it += 4;
        if (it == end) {
            sub_1405c0d60(kFmt, GB_GP(const char, 0x140bd39a0));
            return -1;
        }
        Vec2 pos;
        sub_1402cdf80(&pos, s + 0xc038, (it - begin) >> 2);
        float px = pos.x;
        float py = pos.y;
        sub_140061ac0(slot, px, py);
        GB_FIELD(std::uint8_t, slot, 0x11448) = 0;
        sub_1405d3270(1, px, py, 0);
        GB_FIELD(std::uint64_t, s, 0xd6c) = 2ull | (static_cast<std::uint64_t>(now) << 32);
        return 0;
    }
    case 2: {
        if (GB_FIELD(std::int32_t, s, 0xc350) != 0xdec || GB_FIELD(std::int32_t, s, 0xebe8) != 0xdec) {
            sub_1405c0d60(kFmt, GB_GP(const char, 0x140bd39c8));
            return -1;
        }
        float zoom = GB_FIELD(float, s, 0x3ca0);
        float y = static_cast<float>(d78) * 32.0f;
        float x = 32.0f * static_cast<float>(d74);
        y = (y + 16.0f) - GB_FIELD(float, s, 0x3cc4);
        x = (x + 16.0f) - GB_FIELD(float, s, 0x3cc0);
        sub_140061ac0(s, zoom * x, y * zoom);
        GB_FIELD(std::uint32_t, s, 0xd6c) = 3;
        GB_FIELD(std::uint32_t, s, 0xd70) = now;
        return 0;
    }
    case 3: {
        if (GB_FIELD(std::uint16_t, row, 0x14) != 0xdec) return 0;
        if (sub_140744440(inv, 0xdec) != 1) return 0;
        sub_1400ed0b0(s, -100.0f, -100.0f);
        if (!sub_1400385d0(inv, &slot, s, static_cast<std::int32_t>(bg))) {
            sub_1405c0d60(kFmt, GB_GP(const char, 0x140bd39e8));
            return -1;
        }
        GB_FIELD(std::uint32_t, s, 0xd6c) = 4;
        GB_FIELD(std::uint32_t, s, 0xd70) = now;
        return 0;
    }
    case 4: {
        if (bg != GB_FIELD(std::uint32_t, s, 0xc350) || bg != GB_FIELD(std::uint32_t, s, 0xebe8)) {
            sub_1405c0d60(kFmt, GB_GP(const char, 0x140bd3a10));
            return -1;
        }
        float zoom = GB_FIELD(float, s, 0x3ca0);
        float y = static_cast<float>(d78) * 32.0f;
        float x = 32.0f * static_cast<float>(d74);
        y = (y + 16.0f) - GB_FIELD(float, s, 0x3cc4);
        x = (x + 16.0f) - GB_FIELD(float, s, 0x3cc0);
        sub_140061ac0(s, zoom * x, y * zoom);
        GB_FIELD(std::uint32_t, s, 0xd6c) = 5;
        GB_FIELD(std::uint32_t, s, 0xd70) = now;
        return 0;
    }
    case 5: {
        if (bg != GB_FIELD(std::uint16_t, row, 0x16)) return 0;
        std::int32_t ret = sub_140744440(inv, bgArg);
        if (ret != 1) return 0;
        std::uint32_t expect;
        if (bg == 988) {
            std::uint64_t q = GB_FIELD(std::uint64_t, s, 0x2af8);
            std::uint32_t cols = GB_FIELD(std::uint32_t, s, 0x2b00);
            std::uint32_t lo = static_cast<std::uint32_t>(q);
            std::uint32_t hi = static_cast<std::uint32_t>(q >> 32);
            if (lo == 0) return 0;
            if (hi != cols * 2 + 14) {
                sub_1405c0d60(kFmt, GB_GP(const char, 0x140bd3a38));
                return -1;
            }
            sub_140305160(GB_GP(const char, 0x140bd3a80), cols, hi, lo);
            sub_1400ed0b0(s, -100.0f, -100.0f);
            expect = 0;
        } else {
            sub_1400ed0b0(s, -100.0f, -100.0f);
            expect = bg == 3556 ? 14u : 0u;
        }
        if (expect != GB_FIELD(std::uint16_t, row, 0xc2)) {
            sub_1405c0d60(kFmt, GB_GP(const char, 0x140bd3b00));
            return -1;
        }
        if (!sub_1400385d0(inv, &slot, s, 18)) {
            sub_1405c0d60(kFmt, GB_GP(const char, 0x140bd3b44));
            return -1;
        }
        Vec2 pos;
        sub_1402ce160(&pos, s + 0xc038);
        float px = pos.x;
        float py = pos.y;
        sub_140061ac0(slot, px, py);
        sub_1400ed0b0(slot, px, py);
        std::uint32_t cache = GB_FIELD(std::uint16_t, row, 0xc2);
        sub_140305160(GB_GP(const char, 0x140bd3b68), bg, GB_FIELD(std::uint32_t, s, 0xd74),
                      GB_FIELD(std::uint32_t, s, 0xd78), cache);
        GB_FIELD(std::uint32_t, s, 0xd6c) = 6;
        GB_FIELD(std::uint32_t, s, 0xd70) = now;
        return ret;
    }
    default:
        return 0;
    }
}

// ---- 0x1400ed9a0: native clothing emotion timeline verifier ---------------
namespace {
struct EmotionInner {
    void* self;
    void* value;
};
struct EmotionFail {  // lambda closure read by 0x14002d950
    void* self;
    void* value;
    EmotionInner* inner;
    void** selfp;
};
}  // namespace

std::int32_t VerifyClothingEmotion(void* selfArg) {
    char* s = P(selfArg);
    std::uint32_t now = GB_FIELD(std::uint32_t, s, 0x1cc);
    GB_FIELD(std::uint32_t, s, 0xdcc) = now;
    char* node = nullptr;
    if (GB_FIELD(char*, s, 0xed80) != nullptr) node = MapFindI32(s + 0xed78, GB_FIELD(std::int32_t, s, 0xedb8));
    if (!node) sub_140b99a80(GB_GP(const char, 0x140bd3c5c));

    void* self38 = selfArg;
    EmotionInner inner = {selfArg, node + 0x28};
    EmotionFail fail = {selfArg, node + 0x28, &inner, &self38};
    char* m34b8 = s + 0x34b8;
    char* m3e08 = s + 0x3e08;
    char* obj4058 = s + 0x4058;

    std::uint32_t state = GB_FIELD(std::uint32_t, s, 0xaa0);
    if (state == 0) {
        if (GB_FIELD(std::uint8_t, node, 0x2f1) != 0 && GB_FIELD(float, node, 0xf8) == 0.0f) {
            sub_1402ce540(s + 0xc038);
            GB_FIELD(std::uint32_t, s, 0xaa0) = 1;
            GB_FIELD(std::uint32_t, s, 0xaa4) = now;
        }
        return 0;
    }
    std::uint32_t el = now - GB_FIELD(std::uint32_t, s, 0xaa4);
    if (el > 0x2328) {
        sub_14002d950(&fail, GB_GP(const char, 0x140bd3c68));
        return -1;
    }
    Out1b16c0 o;
    switch (state) {
    case 1: {
        if (el <= 0x257) return 0;
        std::uint32_t v8 = 0, v6 = 0, v7 = 0, v4 = 0;
        if (!MapRootNull(m34b8)) {
            v8 = MapValueU32Or0(m34b8, 8);
            v6 = MapValueU32Or0(m34b8, 6);
            v7 = MapValueU32Or0(m34b8, 7);
            v4 = MapValueU32Or0(m34b8, 4);
        }
        GB_FIELD(std::uint32_t, s, 0xab8) = v4;
        GB_FIELD(std::uint32_t, s, 0xaac) = v8;
        GB_FIELD(std::uint32_t, s, 0xab0) = v6;
        GB_FIELD(std::uint32_t, s, 0xab4) = v7;
        sub_140072850(s, 13);
        GbString str;
        str.p = str.buf;
        const char* love = GB_GP(const char, 0x140bd3c88);
        sub_140088440(&str, love, love + 5, 0);
        {
            StrUnwindGuard g{&str, true};
            sub_14006b830(s, &str);
            g.armed = false;
        }
        StrDisposeInline(&str);
        sub_140072850(s, 13);
        GB_FIELD(std::uint32_t, s, 0xaa0) = 2;
        GB_FIELD(std::uint32_t, s, 0xaa4) = now;
        return 0;
    }
    case 2: {
        if (MapRootNull(m3e08)) return 0;
        std::int32_t key = GB_FIELD(std::int32_t, node, 0x48);
        char* n = MapFindI32(m3e08, key);
        if (!n) return 0;
        if (GB_FIELD(std::int32_t, n, 0x24) != 14) return 0;
        sub_1401b16c0(&o, s + 0x2220, key);
        if (o.d10 != 14) return 0;
        if (MapRootNull(m34b8)) return 0;
        char* n6 = MapFindU32(m34b8, 6);
        if (!n6) return 0;
        if (GB_FIELD(std::uint32_t, s, 0xab0) >= GB_FIELD(std::uint32_t, n6, 0x24)) return 0;
        char* n7 = MapFindU32(m34b8, 7);
        if (!n7) return 0;
        if (GB_FIELD(std::uint32_t, s, 0xab4) >= GB_FIELD(std::uint32_t, n7, 0x24)) return 0;
        if (GB_FIELD(std::int32_t, s, 0xb320) != 3) return 0;
        GB_FIELD(std::uint32_t, s, 0xaac) = MapValueU32Or0(m34b8, 8);
        sub_140072850(s, 0x4000004f);
        GB_FIELD(std::uint32_t, s, 0xaa0) = 3;
        GB_FIELD(std::uint32_t, s, 0xaa4) = now;
        return 0;
    }
    case 3: {
        if (el <= 0x95) return 0;
        if (0.0f >= GB_FIELD(float, node, 0xf8)) return 0;
        sub_1401b16c0(&o, s + 0x2220, GB_FIELD(std::int32_t, node, 0x48));
        if (o.d10 != 14) {
            sub_14002d950(&fail, GB_GP(const char, 0x140bd3c90));
            return -1;
        }
        std::uint32_t v = MapRootNull(m34b8) ? 0u : MapValueU32Or0(m34b8, 8);
        if (GB_FIELD(std::uint32_t, s, 0xaac) != v) {
            sub_14002d950(&fail, GB_GP(const char, 0x140bd3c90));
            return -1;
        }
        if (GB_FIELD(std::int32_t, s, 0xdd0) == 0x688) {
            if (sub_14077cc00(obj4058, 0x46) == 0) return 0;
            if (MapRootNull(s + 0x3488)) return 0;
            char* n46 = MapFindU32(s + 0x3488, 0x46);
            if (!n46) return 0;
            if (GB_FIELD(std::uint32_t, n46, 0x24) == 0) return 0;
        }
        sub_14006c810(s);
        GB_FIELD(std::uint32_t, s, 0xaa8) = GB_FIELD(std::uint32_t, node, 0x354);
        sub_140072850(s, 0x20);
        sub_14006c8d0(s);
        GB_FIELD(std::uint32_t, s, 0xaa0) = 4;
        GB_FIELD(std::uint32_t, s, 0xaa4) = now;
        return 0;
    }
    case 4: {
        if (el <= 0x95) return 0;
        if (GB_FIELD(std::uint32_t, s, 0xaa8) >= GB_FIELD(std::uint32_t, node, 0x354)) return 0;
        sub_1401b16c0(&o, s + 0x2220, GB_FIELD(std::int32_t, node, 0x48));
        if (o.d10 != 14) {
            sub_14002d950(&fail, GB_GP(const char, 0x140bd3cc0));
            return -1;
        }
        std::uint32_t v = MapRootNull(m34b8) ? 0u : MapValueU32Or0(m34b8, 8);
        if (GB_FIELD(std::uint32_t, s, 0xaac) != v) {
            sub_14002d950(&fail, GB_GP(const char, 0x140bd3cc0));
            return -1;
        }
        GB_FIELD(std::uint32_t, s, 0xaa0) = 5;
        GB_FIELD(std::uint32_t, s, 0xaa4) = now;
        return 0;
    }
    case 5: {
        std::int32_t key = GB_FIELD(std::int32_t, node, 0x48);
        if (!MapRootNull(m3e08)) {
            char* n = MapFindI32(m3e08, key);
            if (n && GB_FIELD(std::int32_t, n, 0x24) != 0) return 0;
        }
        sub_1401b16c0(&o, s + 0x2220, key);
        if (o.d10 != 0) return 0;
        if (GB_FIELD(std::uint8_t, node, 0x2f1) == 0) return 0;
        if (!(GB_FIELD(float, node, 0xf8) == 0.0f)) return 0;
        if (MapRootNull(m34b8)) return 0;
        char* n8 = MapFindU32(m34b8, 8);
        if (!n8) return 0;
        if (GB_FIELD(std::uint32_t, s, 0xaac) >= GB_FIELD(std::uint32_t, n8, 0x24)) return 0;
        if (sub_14077cc00(obj4058, 6) != 0) return 0;
        std::uint32_t v4 = sub_14077cc00(obj4058, 7);
        if (v4 != 0) return 0;
        sub_140305160(GB_GP(const char, 0x140bd3ce0));
        char* m = P(self38) + 0x34b8;
        if (!MapRootNull(m)) {
            char* n4 = MapFindU32(m, 4);
            if (n4) v4 = GB_FIELD(std::uint32_t, n4, 0x24);
        }
        GB_FIELD(std::uint32_t, s, 0xab8) = v4;
        sub_140072850(s, 13);
        GbString str;
        str.p = str.buf;
        str.buf[0] = ':';
        str.buf[1] = '~';
        str.buf[2] = '(';
        str.buf[3] = '\0';
        str.len = 3;
        {
            StrUnwindGuard g{&str, true};
            sub_14006b830(s, &str);
            g.armed = false;
        }
        StrDisposeInline(&str);
        sub_140072850(s, 13);
        GB_FIELD(std::uint32_t, s, 0xaa0) = 6;
        GB_FIELD(std::uint32_t, s, 0xaa4) = now;
        return 0;
    }
    case 6: {
        if (MapRootNull(m3e08)) return 0;
        std::int32_t key = GB_FIELD(std::int32_t, node, 0x48);
        char* n = MapFindI32(m3e08, key);
        if (!n) return 0;
        if (GB_FIELD(std::int32_t, n, 0x24) != 9) return 0;
        sub_1401b16c0(&o, s + 0x2220, key);
        if (o.d10 != 9) return 0;
        if (MapRootNull(m34b8)) return 0;
        char* n4 = MapFindU32(m34b8, 4);
        if (!n4) return 0;
        if (GB_FIELD(std::uint32_t, s, 0xab8) >= GB_FIELD(std::uint32_t, n4, 0x24)) return 0;
        if (GB_FIELD(std::int32_t, s, 0xb324) == 0) return 0;
        GB_FIELD(std::uint32_t, s, 0xaac) = MapValueU32Or0(m34b8, 8);
        sub_140072850(s, 0x40000050);
        GB_FIELD(std::uint32_t, s, 0xaa0) = 7;
        GB_FIELD(std::uint32_t, s, 0xaa4) = now;
        return 0;
    }
    case 7: {
        if (el <= 0x95) return 0;
        if (GB_FIELD(float, node, 0xf8) >= 0.0f) return 0;
        sub_1401b16c0(&o, s + 0x2220, GB_FIELD(std::int32_t, node, 0x48));
        if (o.d10 != 9) {
            sub_14002d950(&fail, GB_GP(const char, 0x140bd3d70));
            return -1;
        }
        std::uint32_t v = MapRootNull(m34b8) ? 0u : MapValueU32Or0(m34b8, 8);
        if (GB_FIELD(std::uint32_t, s, 0xaac) != v) {
            sub_14002d950(&fail, GB_GP(const char, 0x140bd3d70));
            return -1;
        }
        sub_14006c980(s);
        GB_FIELD(std::uint32_t, s, 0xaa8) = GB_FIELD(std::uint32_t, node, 0x354);
        sub_140072850(s, 0x20);
        sub_14006c8d0(s);
        GB_FIELD(std::uint32_t, s, 0xaa0) = 8;
        GB_FIELD(std::uint32_t, s, 0xaa4) = now;
        return 0;
    }
    case 8: {
        if (el <= 0x95) return 0;
        if (GB_FIELD(std::uint32_t, s, 0xaa8) >= GB_FIELD(std::uint32_t, node, 0x354)) return 0;
        sub_1401b16c0(&o, s + 0x2220, GB_FIELD(std::int32_t, node, 0x48));
        if (o.d10 != 9) {
            sub_14002d950(&fail, GB_GP(const char, 0x140bd3da0));
            return -1;
        }
        std::uint32_t v = MapRootNull(m34b8) ? 0u : MapValueU32Or0(m34b8, 8);
        if (GB_FIELD(std::uint32_t, s, 0xaac) != v) {
            sub_14002d950(&fail, GB_GP(const char, 0x140bd3da0));
            return -1;
        }
        GB_FIELD(std::uint32_t, s, 0xaa0) = 9;
        GB_FIELD(std::uint32_t, s, 0xaa4) = now;
        return 0;
    }
    case 9: {
        std::int32_t key = GB_FIELD(std::int32_t, node, 0x48);
        if (!MapRootNull(m3e08)) {
            char* n = MapFindI32(m3e08, key);
            if (n && GB_FIELD(std::int32_t, n, 0x24) != 0) return 0;
        }
        sub_1401b16c0(&o, s + 0x2220, key);
        if (o.d10 != 0) return 0;
        if (GB_FIELD(std::uint8_t, node, 0x2f1) == 0) return 0;
        if (!(GB_FIELD(float, node, 0xf8) == 0.0f)) return 0;
        if (MapRootNull(m34b8)) return 0;
        char* n8 = MapFindU32(m34b8, 8);
        if (!n8) return 0;
        if (GB_FIELD(std::uint32_t, s, 0xaac) >= GB_FIELD(std::uint32_t, n8, 0x24)) return 0;
        if (sub_14077cc00(obj4058, 4) != 0) return 0;
        if (sub_14077cc00(obj4058, 6) != 0) return 0;
        if (sub_14077cc00(obj4058, 7) != 0) return 0;
        sub_140305160(GB_GP(const char, 0x140bd3dc0));
        sub_1402ce470(s + 0xc038);
        GB_FIELD(std::uint32_t, s, 0xaa0) = 10;
        GB_FIELD(std::uint32_t, s, 0xaa4) = now;
        return 0;
    }
    case 10: {
        if (el <= 0x257) return 0;
        GB_FIELD(std::uint32_t, s, 0xaa0) = 11;
        GB_FIELD(std::uint32_t, s, 0xaa4) = now;
        return 1;
    }
    default:
        return 0;
    }
}

// ---- 0x1400eeb20: Proton Variant::GetEntity() -----------------------------
void* VariantGetEntity(void* v) {
    if (GB_FIELD(std::int32_t, v, 0) != 0) return GB_FIELD(void*, v, 8);
    void* sig = GB_FIELD(void*, v, 0x40);
    GB_FIELD(std::int32_t, v, 0) = 6;
    GB_FIELD(void*, v, 8) = nullptr;
    if (!sig) return sig;
    sub_140088ca0(GB_FIELD(void*, sig, 8), v);
    return GB_FIELD(void*, v, 8);
}

// ---- 0x1400eeb70: game tick (paused / unpaused) ----------------------------
std::uint32_t GetGameTick() {
    void* a = sub_140008d50();
    void* b = sub_140008d50();
    if (GB_FIELD(std::uint8_t, b, 0x1e4) != 0) return GB_FIELD(std::uint32_t, a, 0x1cc);
    return GB_FIELD(std::uint32_t, a, 0x1d4);
}

// ---- 0x1400eebb0: randomise the alternate (50) particles -------------------
void BgInitAltParticles(void* self, std::uint32_t a, std::uint32_t b) {
    char* s = P(self);
    float fa = static_cast<float>(a);
    GB_FIELD(float, s, 0x138c) = 1.0f;
    float fb = static_cast<float>(b);
    GB_FIELD(float, s, 0x990) = fa * 32.0f;
    GB_FIELD(float, s, 0x994) = fb * 32.0f;
    Particle* e = reinterpret_cast<Particle*>(s + 0x4e0);
    Particle* end = reinterpret_cast<Particle*>(s + 0x990);
    do {
        float vy = GB_FIELD(float, s, 0x994);
        float vx = GB_FIELD(float, s, 0x990);
        struct {
            void* self;
            std::uint64_t zero;
        } closure = {self, 0};
        std::uint32_t rnd = sub_1400ea980(s + 0x9a8);
        float lo = 0.0f;
        float hi = 1.0f;
        float scale = 0.1f + (static_cast<float>(rnd) * 2.3283064e-10f) * 0.9f;
        e->key = scale;
        float r0 = sub_1400eac60(&closure, &lo, &hi);
        float rx = vx / scale;
        e->flip = 0.5f > r0;
        lo = 0.0f;
        hi = rx;
        float r1 = sub_1400eac60(&closure, &lo, &hi);
        lo = 0.0f;
        e->x = r1 + 0.0f;
        hi = (vy * 0.5f) / scale;
        float r2 = sub_1400eac60(&closure, &lo, &hi);
        lo = -0.05f;
        e->y = r2;
        hi = -1.0f;
        float r3 = sub_1400eac60(&closure, &lo, &hi);
        e->z = r3;
        std::uint32_t c1 = static_cast<std::uint32_t>(static_cast<std::int64_t>(13.0f * scale));
        std::uint32_t c2 = static_cast<std::uint32_t>(static_cast<std::int64_t>(40.0f * scale));
        std::uint32_t c3 = static_cast<std::uint32_t>(static_cast<std::int64_t>(159.0f * scale));
        std::uint32_t c = (c1 + 0xf2u) << 8;
        c = c + c2 + 0xd7u;
        c <<= 8;
        c += c3;
        c <<= 8;
        c += 0x60ffu;
        e->color = c;
        ++e;
    } while (e != end);
}

// ---- 0x1400eee70: per-frame update ----------------------------------------
namespace {
inline void InitFunc(StdFunctionRaw* f, void* self) {
    f->functor[0] = self;
    f->functor[1] = nullptr;
    f->manager = GB_FNP(bool(void*, const void*, int), 0x1400ead60);
    f->invoker = GB_GP(void, 0x1400eacc0);
}
}  // namespace

void BgUpdate(void* self, bool alt) {
    char* s = P(self);
    {
        GbString name;
        name.p = name.buf;
        std::memcpy(name.buf, "OnUpdate", 8);
        name.buf[8] = '\0';
        name.len = 8;
        StrUnwindGuard g{&name, true};
        sub_1405e9590(GB_FIELD(void*, s, 0x28), &name);
        g.armed = false;
        StrDisposeInline(&name);
    }
    float dt = GB_FIELD(float, sub_140008d50(), 0x1ec);
    Particle* altEnd = reinterpret_cast<Particle*>(s + 0x990);
    Particle* mid = reinterpret_cast<Particle*>(s + 0x4e0);
    if (alt) {
        for (Particle* e = mid; e != altEnd; ++e) {
            float scale = e->key;
            float z = e->z;
            float h = GB_FIELD(float, s, 0x994);
            StdFunctionRaw fn;
            InitFunc(&fn, self);
            FuncGuard fg{&fn};
            float w = GB_FIELD(float, s, 0x990);
            float x = z * dt + e->x;
            e->x = x;
            float left = (0.0f - scale * 197.0f) / scale;
            if (left > x || x > (w * 1.4f + 0.0f) / scale) {
                sub_140762c50(e, 0.0f, w, h, &fn);
                e->x = (w * 1.2f + 0.0f) / e->key;
            }
        }
    }
    std::int32_t* hp = GB_G(std::int32_t*, 0x140d099b0);
    std::int32_t* wp = GB_G(std::int32_t*, 0x140d099a0);
    Particle* first = reinterpret_cast<Particle*>(s + 0x300);
    for (Particle* e = first; e != mid; ++e) {
        float scale = e->key;
        float z = e->z;
        float w = static_cast<float>(*wp);
        std::int32_t hi = *hp;
        StdFunctionRaw fn;
        InitFunc(&fn, self);
        FuncGuard fg{&fn};
        float ofs = GB_FIELD(float, s, 0x1384);
        float x = z * dt + e->x;
        e->x = x;
        float left = (ofs - scale * 197.0f) / scale;
        if (left > x || x > (w * 1.4f + ofs) / scale) {
            sub_140762c50(e, ofs, w, static_cast<float>(hi) * 1.25f, &fn);
            e->x = (w * 1.2f + ofs) / e->key;
        }
    }
    GB_FIELD(float, s, 0x1384) = dt + GB_FIELD(float, s, 0x1384);
    sub_1400ec680(first, mid, 8);
    sub_1400ecd50(first, reinterpret_cast<Particle*>(s + 0x480));
    for (Particle* e = reinterpret_cast<Particle*>(s + 0x480); e != mid; ++e) UnguardedLinearInsert(e);

    std::uint32_t el = sub_1400eeb70() - GB_FIELD(std::uint32_t, s, 0x1370);
    if (GB_FIELD(std::uint8_t, s, 0x137c) != 1 && el > 0xc7) {
        void* audio = sub_14030d300();
        auto play = GB_VCALL(void(void*, GbString*, bool, bool, bool, bool), audio, 0x20);
        GbString str;
        std::uint8_t alloc[8];
        sub_140075c40(&str, GB_GP(const char, 0x140bd3e6c), alloc);
        {
            StrUnwindGuard g{&str, true};
            if (reinterpret_cast<void*>(play) != GB_GP(void, 0x1405c0240)) play(audio, &str, true, true, true, false);
            g.armed = false;
        }
        sub_140acf650(&str);
        GB_FIELD(std::uint8_t, s, 0x137c) = 1;
    }
    std::int32_t n = GB_FIELD(std::int32_t, s, 0x70);
    if (n > 0) {
        std::uint32_t at = 400;
        std::uint64_t i = 0;
        do {
            if (GB_FIELD(std::uint8_t, s, 0x1378 + i) == 0 && el >= at) {
                void* audio = sub_14030d300();
                auto play = GB_VCALL(void(void*, GbString*, bool, bool, bool, bool), audio, 0x20);
                GbString str;
                str.p = str.buf;
                std::uint64_t cap = 0x16;
                char* p = sub_140ad2550(&str, &cap, 0);
                str.p = p;
                str.cap = cap;
                std::memcpy(p, "audio/tile_creat", 16);
                std::memcpy(p + 14, "ated.wav", 8);
                std::uint64_t len = cap;
                str.p[len] = '\0';
                str.len = len;
                {
                    StrUnwindGuard g{&str, true};
                    if (reinterpret_cast<void*>(play) != GB_GP(void, 0x1405c0240))
                        play(audio, &str, false, false, true, false);
                    g.armed = false;
                }
                StrDisposeInline(&str);
                GB_FIELD(std::uint8_t, s, 0x1378 + i) = 1;
                n = GB_FIELD(std::int32_t, s, 0x70);
            }
            ++i;
            at += 300;
        } while (n > static_cast<std::int32_t>(i));
    }
}

// ---- 0x1400ef470: draw in alternate mode ----------------------------------
void BgDrawAlt(void* self, float t, float yoff) {
    char* s = P(self);
    GB_FIELD(std::uint8_t, s, 0x99c) = 1;
    Particle* end = reinterpret_cast<Particle*>(s + 0x990);
    Particle* first = reinterpret_cast<Particle*>(s + 0x4e0);
    GB_FIELD(float, s, 0x998) = yoff;
    sub_1400ec910(first, end, 10);
    sub_1400ecec0(first, reinterpret_cast<Particle*>(s + 0x660));
    for (Particle* e = reinterpret_cast<Particle*>(s + 0x660); e != end; ++e) UnguardedLinearInsert(e);
    sub_1400ebef0(self, t);
    GB_FIELD(std::uint8_t, s, 0x99c) = 0;
    GB_FIELD(std::uint32_t, s, 0x998) = 0;
}

// ---- 0x1400ef570: destroy std::function<> [25] (reverse order) ------------
void FunctionArray25Destroy(void* self) {
    char* s = P(self);
    for (std::int64_t off = 0x300; off >= 0; off -= 0x20) {
        StdFunctionRaw* f = reinterpret_cast<StdFunctionRaw*>(s + off);
        if (f->manager) f->manager(f, f, 3);
    }
}

// ---- 0x1400ef860: centre of a child entity ---------------------------------
Vec2* ChildEntityCenter(Vec2* out, void* obj, std::int32_t idx) {
    if (idx < 0 || !(GB_FIELD(std::int32_t, obj, 0x70) > idx)) {
        GB_FIELD(std::uint64_t, out, 0) = 0xc61c4000c61c4000ull;
        return out;
    }
    std::uint64_t u = static_cast<std::uint32_t>(idx);
    Vec2 size;
    sub_1405fa930(&size, GB_FIELD(void*, obj, 0x30 + u * 8));
    float hx = size.x * 0.5f;
    float hy = size.y * 0.5f;
    Vec2 a;
    sub_1405faaa0(&a, GB_FIELD(void*, obj, 0x30 + u * 8));
    Vec2 b;
    sub_1405faaa0(&b, GB_FIELD(void*, obj, 0x28));
    float rx = (a.x + b.x) - hx;
    float ry = a.y + b.y;
    out->x = rx + hx;
    out->y = ry + hy;
    return out;
}

// ---- "alpha" variant of a child entity (inline Variant::GetFloat) ---------
namespace {
// Builds the SSO string "alpha" and returns VariantDB::GetVar("alpha").
inline void* GetAlphaVariant(void* ent, GbString* str) {
    str->p = str->buf;
    std::memcpy(str->buf, "alpha", 5);
    str->buf[5] = '\0';
    str->len = 5;
    return sub_1405cfad0(P(ent) + 0x78, str);
}
}  // namespace

// ---- 0x1400ef930 ------------------------------------------------------------
float ChildEntityAlpha(void* obj, std::int32_t idx) {
    if (idx < 0 || !(GB_FIELD(std::int32_t, obj, 0x70) > idx)) return 0.0f;
    void* ent = GB_FIELD(void*, obj, 0x30 + static_cast<std::uint64_t>(static_cast<std::uint32_t>(idx)) * 8);
    GbString str;
    float result;
    {
        StrUnwindGuard g{&str, true};
        void* var = GetAlphaVariant(ent, &str);
        if (GB_FIELD(std::int32_t, var, 0) != 0) {
            result = GB_FIELD(float, var, 0x10);
        } else {
            void* sig = GB_FIELD(void*, var, 0x40);
            GB_FIELD(std::int32_t, var, 0) = 1;
            GB_FIELD(float, var, 0x10) = 0.0f;
            if (sig) {
                sub_140088ca0(GB_FIELD(void*, sig, 8), var);
                result = GB_FIELD(float, var, 0x10);
            } else {
                result = 0.0f;
            }
        }
        g.armed = false;
    }
    StrDisposeInline(&str);
    return result;
}

// ---- 0x1400efa20 ------------------------------------------------------------
bool MenuLabelTimerElapsed(void* self) {
    if (GB_FIELD(std::uint8_t, self, 0x137d) == 0) return false;
    std::uint32_t t = sub_1400eeb70();
    return t - GB_FIELD(std::uint32_t, self, 0x1374) > 0x1f3;
}

// ---- 0x1400efa60 ------------------------------------------------------------
bool VerifyMainLabelsAfterReturn(void* self) {
    std::uint32_t t = sub_1400eeb70();
    bool ok = t - GB_FIELD(std::uint32_t, self, 0x1370) > 0x707;
    std::int32_t n = GB_FIELD(std::int32_t, self, 0x70);
    if (n > 0) {
        std::uint64_t i = 0;
        do {
            if (ok) {
                void* ent = GB_FIELD(void*, self, 0x30 + i * 8);
                GbString str;
                {
                    StrUnwindGuard g{&str, true};
                    void* var = GetAlphaVariant(ent, &str);
                    bool have = true;
                    if (GB_FIELD(std::int32_t, var, 0) == 0) {
                        void* sig = GB_FIELD(void*, var, 0x40);
                        GB_FIELD(std::int32_t, var, 0) = 1;
                        GB_FIELD(float, var, 0x10) = 0.0f;
                        if (sig)
                            sub_140088ca0(GB_FIELD(void*, sig, 8), var);
                        else
                            have = false;
                    }
                    if (have)
                        ok = 0.001f > __builtin_fabsf(GB_FIELD(float, var, 0x10) - 1.0f);
                    else
                        ok = false;
                    g.armed = false;
                }
                StrDisposeInline(&str);
                n = GB_FIELD(std::int32_t, self, 0x70);
            }
            ++i;
        } while (n > static_cast<std::int32_t>(i));
    }
    sub_140305160(GB_GP(const char, 0x140bd3e90),
                  ok ? GB_GP(const char, 0x140bd3e80) : GB_GP(const char, 0x140bd3e85));
    return ok;
}

}  // namespace gt::world

GB_HOOK(0x1400ebb00, gt::world::BgDrawParticles)
GB_HOOK(0x1400ebef0, gt::world::BgDraw)
GB_HOOK(0x1400ec3e0, gt::world::BgDrawInvoker)
GB_HOOK(0x1400ec3f0, gt::world::ParticleIntrosortA)
GB_HOOK(0x1400ec680, gt::world::ParticleIntrosortB)
GB_HOOK(0x1400ec910, gt::world::ParticleIntrosortC)
GB_HOOK(0x1400ecba0, gt::world::ParticleInsertionSortA)
GB_HOOK(0x1400ecd50, gt::world::ParticleInsertionSortB)
GB_HOOK(0x1400ecec0, gt::world::ParticleInsertionSortC)
GB_HOOK(0x1400ed050, gt::world::PostInputEventKind)
GB_HOOK(0x1400ed070, gt::world::PostInputEventMove)
GB_HOOK(0x1400ed090, gt::world::PostInputEventUpFinger)
GB_HOOK(0x1400ed0b0, gt::world::PostInputEventUp)
GB_HOOK(0x1400ed0d0, gt::world::VerifyClothingBackgroundPlacement)
GB_HOOK(0x1400ed9a0, gt::world::VerifyClothingEmotion)
GB_HOOK(0x1400eeb20, gt::world::VariantGetEntity)
GB_HOOK(0x1400eeb70, gt::world::GetGameTick)
GB_HOOK(0x1400eebb0, gt::world::BgInitAltParticles)
GB_HOOK(0x1400eee70, gt::world::BgUpdate)
GB_HOOK(0x1400ef470, gt::world::BgDrawAlt)
GB_HOOK(0x1400ef570, gt::world::FunctionArray25Destroy)
GB_HOOK(0x1400ef860, gt::world::ChildEntityCenter)
GB_HOOK(0x1400ef930, gt::world::ChildEntityAlpha)
GB_HOOK(0x1400efa20, gt::world::MenuLabelTimerElapsed)
GB_HOOK(0x1400efa60, gt::world::VerifyMainLabelsAfterReturn)
