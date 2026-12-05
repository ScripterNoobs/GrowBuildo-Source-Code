// Batch gt-0126 (index 125, 0x14021f020 .. 0x1402203f0).
//
//   0x14021f020  builds twelve preview avatars ("Skin1".."Skin8", "WalkR",
//                "WalkL", "Rising", "Falling") in a 0x350-byte on-stack avatar
//                record, attaches a per-avatar emitter record in the std::map
//                at +0x1ae0 (key = index), primes the emitters of the WalkR/
//                WalkL (8/9, 7 passes) and Rising/Falling (10/11, 5 passes) entries, then hands each record
//                to sub_140194a20 and sub_1401d1fe0.  Translated from the
//                assembly: the record is written field by field exactly like
//                the inlined constructor, the libstdc++ string temporaries
//                ("`w" + name + "``") are spelled out with the original
//                out-of-line members (_M_replace / _M_append / _M_create), and
//                the landing pads (record dtor 0x1400370c0, string dispose
//                0x140acf650, std::function block dtor 0x140001e00) are kept as
//                unwind-only guards.
//   0x1402203f0  "shader_init": (re)loads the textured, alpha-tested shader at
//                +0x1400 and makes it the active shader, then sets GL depth state.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
std::uint64_t sub_1409e1260(const char* s) __asm__("strlen");               // strlen (CRT import thunk)
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");  // memcpy (CRT import thunk)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // basic_string::_M_create
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                    std::uint64_t len2);                                    // basic_string::_M_replace
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);             // basic_string::_M_append
void sub_140acf650(void* str);                                              // basic_string::_M_dispose
void sub_140af1ff0(void* p, std::uint64_t size);                            // operator delete(void*, size_t)
[[noreturn]] void sub_140b99940(const char* what);                          // std::__throw_logic_error
[[noreturn]] void sub_140b99a30(const char* what);                          // std::__throw_length_error
void sub_1400370c0(void* record);                                           // avatar record destructor
void sub_140001e00(void* fn_block);                                         // ~{3 x std::function}
void* sub_140241720(void* map, void* hint, int** key_tuple);                // map<int,..>::_M_emplace_hint_unique
std::int32_t sub_14075f4c0(void* rng, std::int32_t lo, std::int32_t hi);
float sub_14075f560(void* rng, float lo, float hi);
void sub_14075f7b0(void* emitter, std::int32_t flag, std::uint32_t n);
void sub_14075faf0(void* emitter, float a, float b, std::int32_t flag, std::uint32_t n,
                   std::int32_t z6, void* rng, std::uint64_t z8, std::uint64_t z9, void* fn);
void sub_140194a20(void* self, void* record, float x, float y, float scale, std::uint64_t z6,
                   std::int32_t z7);
void sub_1401d1fe0(void* self, void* record, float a3, std::uint64_t z4, std::uint64_t z5,
                   std::int32_t z6);  // variadic in the original; caller passes exactly these

std::uint64_t sub_1405e1b50(void* shader);  // shader load (al = success)
void sub_1405e3160();
void sub_1405c0d60(const char* fmt, ...);   // log
}

namespace {

using FnManager = std::uint64_t (*)(void* dest, void* src, int op);

struct FnSlot {          // std::function<...> storage (libstdc++)
    void* d0;            // +0x00
    void* d1;            // +0x08
    FnManager manager;   // +0x10
    void* invoker;       // +0x18
};
static_assert(offsetof(FnSlot, manager) == 0x10);
static_assert(sizeof(FnSlot) == 0x20);

struct RawStr {          // std::__cxx11::string layout
    char* p;             // +0x00
    std::uint64_t len;   // +0x08
    union {
        char buf[16];    // +0x10
        std::uint64_t cap;
    };
};
static_assert(offsetof(RawStr, len) == 0x08);
static_assert(offsetof(RawStr, buf) == 0x10);
static_assert(sizeof(RawStr) == 0x20);

template <class T>
inline void Put(unsigned char* b, std::size_t off, T v)
{
    std::memcpy(b + off, &v, sizeof v);
}

// Inlined basic_string move constructor as emitted in the original:
// steal the heap buffer, or copy (len + 1) & 0x3f bytes of the local buffer.
inline void MoveConstruct(RawStr* dst, RawStr* src)
{
    dst->p = dst->buf;
    std::uint64_t len;
    if (src->p != src->buf) {
        dst->p = src->p;
        dst->cap = src->cap;
        len = src->len;
    } else {
        len = src->len;
        std::uint32_t n = static_cast<std::uint32_t>(len + 1) & 0x3f;
        for (std::uint32_t k = 0; k < n; ++k) dst->buf[k] = src->buf[k];
    }
    dst->len = len;
    src->buf[0] = 0;
    src->len = 0;
    src->p = src->buf;
}

// Inlined basic_string move assignment (dst = std::move(src)).
inline void MoveAssign(RawStr* dst, RawStr* src)
{
    char* old = dst->p;
    std::uint64_t n = src->len;
    char* tail;
    if (old == dst->buf) {
        if (src->p != src->buf) {
            dst->p = src->p;
            dst->len = n;
            dst->cap = src->cap;
            src->p = src->buf;
            tail = src->buf;
            *tail = 0;
            return;
        }
    } else if (src->p != src->buf) {
        std::uint64_t old_cap = dst->cap;
        dst->p = src->p;
        dst->len = n;
        dst->cap = src->cap;
        if (old == nullptr) {
            src->p = src->buf;
            tail = src->buf;
        } else {
            src->p = old;
            src->cap = old_cap;
            tail = old;
        }
        *tail = 0;
        return;
    }
    // source is local: copy its characters
    char* d = dst->p;
    for (std::uint64_t k = 0; k < n; ++k) d[k] = src->buf[k];
    d[n] = 0;
    dst->len = n;
    src->p[0] = 0;
}

inline void FreeStr(RawStr* s)
{
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

inline void DestroyFn(FnSlot* s)
{
    FnManager m = s->manager;
    if (m != nullptr) m(s, s, 3);
}

// Unwind-only guards (the normal path destroys these objects inline).
struct RecordUnwind {
    unsigned char* rec;
    bool armed;
    ~RecordUnwind() { if (armed) sub_1400370c0(rec); }
};
struct StrUnwind {
    RawStr* s;
    bool armed;
    ~StrUnwind() { if (armed) sub_140acf650(s); }
};
struct FnUnwind {
    FnSlot* block;  // 3 x std::function
    FnSlot* f0;
    bool armed;
    ~FnUnwind()
    {
        if (armed) {
            sub_140001e00(block);
            DestroyFn(f0);
        }
    }
};

// One emitter-priming pass (the 7x / 5x loops). Returns normally.
inline void PrimeEmitter(unsigned char* node, FnSlot* f0, FnSlot* fb, float a, bool walk)
{
    std::memset(f0, 0, sizeof(FnSlot));
    std::memset(fb, 0, 3 * sizeof(FnSlot));
    FnUnwind g{fb, f0, true};
    float& ttl = GB_FIELD(float, node, 0x70);
    float v = ttl + 0.02f;
    ttl = v;
    if (v > 1.1f) {
        if (walk) {
            if (sub_14075f4c0(fb, 0, 2) != 0) ttl = sub_14075f560(fb, -3.0f, 0.6f);
        } else {
            std::uint64_t* st = GB_G(std::uint64_t*, 0x140d04bc0);  // drand48 state
            std::uint64_t r = *st * 0x5deece66dull + 0xb;
            *st = r & 0xffffffffffffull;
            if ((r & 0x20000) != 0) ttl = sub_14075f560(fb, -3.0f, 0.6f);
        }
    }
    void* em = node + 0x28;
    if (walk) {
        sub_14075f7b0(em, 1, 0x14);
        sub_14075faf0(em, a, 0.0f, 1, 0x14, 0, fb, 0, 0, f0);
    } else {
        sub_14075f7b0(em, 0, 0x14);
        sub_14075faf0(em, 0.0f, a, 0, 0x14, 0, fb, 0, 0, f0);
    }
    g.armed = false;
    DestroyFn(&fb[2]);
    DestroyFn(&fb[1]);
    DestroyFn(&fb[0]);
    DestroyFn(f0);
}

}  // namespace

namespace gt::avatar {

std::uint32_t sub_14021f020(unsigned char* self)
{
    // name tables (.rdata 0x140bf4de8.. and the "us"/"lt"/"fi"/"de" list)
    const char* names[12] = {
        GB_GP(const char, 0x140bf41b8), GB_GP(const char, 0x140bf41be), GB_GP(const char, 0x140bf41c4),
        GB_GP(const char, 0x140bf41ca), GB_GP(const char, 0x140bf41d0), GB_GP(const char, 0x140bf41d6),
        GB_GP(const char, 0x140bf41dc), GB_GP(const char, 0x140bf41e2), GB_GP(const char, 0x140bf41e8),
        GB_GP(const char, 0x140bf41ee), GB_GP(const char, 0x140bf41f4), GB_GP(const char, 0x140bf41fb),
    };
    const char* suffixes[4] = {
        GB_GP(const char, 0x140bf4203), GB_GP(const char, 0x140bf4206),
        GB_GP(const char, 0x140bf4209), GB_GP(const char, 0x140bf420c),
    };
    static constexpr std::uint32_t kColors[8] = {
        0x505c78ffu, 0x647296ffu, 0x788ab4ffu, 0x8295c3ffu,
        0x96ace1ffu, 0xaac3ffffu, 0xb4ceffffu, 0xc8e5ffffu,
    };

    alignas(16) unsigned char rec[0x350];  // on-stack avatar record (rsp+0x220)
    alignas(16) unsigned char emit[0xc0];  // emitter value template (rsp+0x160)
    RawStr x, y, z;                        // string temporaries
    FnSlot f0;                             // rsp+0xe0
    FnSlot fb[3];                          // rsp+0x160

    GB_FIELD(std::uint64_t, self, 0x1aa0) = 0;
    {
        int w = *GB_G(int*, 0x140d099a0);
        int h = *GB_G(int*, 0x140d099b0);
        GB_FIELD(float, self, 0x1aa8) = static_cast<float>(w) * 0.5f;
        GB_FIELD(float, self, 0x1aac) = static_cast<float>(h) * 0.5f;
    }

    int i = 0;  // address escapes (map emplace key tuple)
    std::uint32_t last;
    do {
        // ---- inlined record constructor ----
        RecordUnwind rg{rec, false};
        Put<std::uint16_t>(rec, 0x1c, 0);
        Put<std::uint16_t>(rec, 0x1e, 0);
        Put<std::int32_t>(rec, 0x24, -1);
        Put<std::uint64_t>(rec, 0x28, 0);
        RawStr* s38 = reinterpret_cast<RawStr*>(rec + 0x38);
        RawStr* s58 = reinterpret_cast<RawStr*>(rec + 0x58);
        s38->p = s38->buf;
        s38->buf[0] = 0;
        s38->len = 0;
        s58->p = s58->buf;
        Put<std::uint16_t>(rec, 0x68, 0x7375);  // "us"
        rec[0x6a] = 0;
        s58->len = 2;
        Put<std::uint64_t>(rec, 0x79, 0xffffffffff000000ull);
        Put<std::uint64_t>(rec, 0x81, 0xffffffull);
        rec[0x89] = 0;
        Put<std::uint64_t>(rec, 0x8c, 0);
        Put<std::uint64_t>(rec, 0xc4, 0);
        Put<std::uint16_t>(rec, 0xcc, 0);
        std::memset(rec + 0x0c, 0, 0x10);
        std::memset(rec + 0x94, 0, 0x30);
        Put<void*>(rec, 0x00, GB_G(unsigned char*, 0x140d08290) + 0x10);  // vtable
        std::memset(rec + 0xd0, 0, 0xcc);  // 0xd0 .. 0x19c
        Put<std::uint64_t>(rec, 0x1a0, 0);
        Put<std::uint64_t>(rec, 0x1d8, 0);
        Put<std::uint64_t>(rec, 0x230, 0);
        Put<std::uint64_t>(rec, 0x288, 0);
        Put<std::uint64_t>(rec, 0x2b0, 0);
        Put<std::uint16_t>(rec, 0x2b8, 0);
        rec[0xe2] = 0x51;
        Put<std::uint16_t>(rec, 0xe0, 0xbb64);
        std::memset(rec + 0x1a8, 0, 0x30);
        Put<void*>(rec, 0x1e0, rec + 0x1a8);
        Put<std::uint64_t>(rec, 0x1e8, 0);
        std::memset(rec + 0x1f0, 0, 0x10);
        std::memset(rec + 0x200, 0, 0x30);
        Put<void*>(rec, 0x238, rec + 0x200);
        Put<std::uint64_t>(rec, 0x240, 0);
        std::memset(rec + 0x248, 0, 0x10);
        std::memset(rec + 0x258, 0, 0x30);
        Put<void*>(rec, 0x290, rec + 0x258);
        Put<std::uint64_t>(rec, 0x298, 0);
        std::memset(rec + 0x2a0, 0, 0x10);
        Put<std::uint16_t>(rec, 0x2c8, 0x100);
        Put<std::uint16_t>(rec, 0x2d8, 0);
        Put<std::int64_t>(rec, 0x308, -1);
        Put<std::int64_t>(rec, 0x33c, -1);
        Put<std::uint64_t>(rec, 0x30, 0x41f0000041a00000ull);  // {20.0f, 30.0f}
        Put<std::int32_t>(rec, 0x20, i);
        const char* name = names[i];
        Put<std::uint64_t>(rec, 0x2c0, 0);
        rec[0x2ca] = 0;
        Put<std::uint32_t>(rec, 0x2cc, 0);
        rec[0x2d0] = 0;
        Put<std::uint32_t>(rec, 0x08, kColors[i % 8]);
        Put<std::uint32_t>(rec, 0x2d4, 0);
        rec[0x2da] = 0;
        Put<std::uint64_t>(rec, 0x2dc, 0);
        rec[0x2f4] = 0;
        Put<std::uint32_t>(rec, 0x310, 0);
        Put<std::uint64_t>(rec, 0x314, 0);
        Put<std::uint64_t>(rec, 0x31c, 0);
        Put<std::uint64_t>(rec, 0x324, 0);
        Put<std::uint64_t>(rec, 0x344, 0);
        Put<std::uint32_t>(rec, 0x34c, 0);
        rec[0x78] = 1;
        x.p = x.buf;
        std::memset(rec + 0x2e4, 0, 0x10);
        std::memset(rec + 0x2f8, 0xff, 0x10);
        std::memset(rec + 0x32c, 0, 0x10);
        rg.armed = true;

        // ---- s38 = "`w" + std::string(name) + "``" ----
        if (name == nullptr) sub_140b99940(GB_GP(const char, 0x140bf4210));
        StrUnwind xg{&x, true};
        std::uint64_t len = sub_1409e1260(name);
        std::uint64_t tmp_len = len;
        if (len > 0xf) {
            x.p = sub_140ad2550(&x, &tmp_len, 0);
            x.cap = tmp_len;
            sub_1409e1470(x.p, name, len);
            len = tmp_len;
            x.p[len] = 0;
        } else if (len == 1) {
            x.buf[1] = 0;
            x.buf[0] = name[0];
        } else if (len == 0) {
            x.buf[0] = 0;
        } else {
            sub_1409e1470(x.buf, name, len);
            len = tmp_len;
            x.p[len] = 0;
        }
        x.len = len;
        RawStr* r = static_cast<RawStr*>(sub_140acf670(&x, 0, 0, GB_GP(const char, 0x140bf4242), 2));
        MoveConstruct(&y, r);
        StrUnwind yg{&y, true};
        if (y.len + 0x8000000000000003ull <= 1) sub_140b99a30(GB_GP(const char, 0x140bf3e4b));
        r = static_cast<RawStr*>(sub_140ad2390(&y, GB_GP(const char, 0x140bf4245), 2));
        MoveConstruct(&z, r);
        MoveAssign(s38, &z);
        FreeStr(&z);
        yg.armed = false;
        FreeStr(&y);
        xg.armed = false;
        FreeStr(&x);

        // ---- s58 = suffixes[i % 4] ----
        {
            const char* suf = suffixes[i % 4];
            std::uint64_t sl = sub_1409e1260(suf);
            sub_140acf670(s58, 0, s58->len, suf, sl);
        }

        // ---- position ----
        int key = i;
        rec[0x2c8] = (key == 9);
        float px = static_cast<float>(key % 4);
        px = px + 0.5f;
        px = px * static_cast<float>(*GB_G(int*, 0x140d099a0));
        px = px * 0.25f;
        float py = static_cast<float>(key / 4);
        py = py + 1.0f;
        py = py * static_cast<float>(*GB_G(int*, 0x140d099b0));
        py = py / 3.5f;
        px = px * 0.5f;
        py = py * 0.5f;
        {
            float sx = 0.5f * GB_FIELD(float, rec, 0x30);
            float sy = GB_FIELD(float, rec, 0x34);
            GB_FIELD(float, rec, 0x28) = px - sx;
            GB_FIELD(float, rec, 0x2c) = py - sy;
        }

        // ---- emitters[i] (std::map<int, Emitter> at +0x1ae0) ----
        unsigned char* header = self + 0x1ae8;
        unsigned char* node = header;
        unsigned char* cur = GB_FIELD(unsigned char*, self, 0x1af0);
        bool need_insert = (cur == nullptr);
        if (!need_insert) {
            while (cur != nullptr) {
                unsigned char* left = GB_FIELD(unsigned char*, cur, 0x10);
                unsigned char* right = GB_FIELD(unsigned char*, cur, 0x18);
                if (key > GB_FIELD(std::int32_t, cur, 0x20)) {
                    cur = right;
                } else {
                    node = cur;
                    cur = left;
                }
            }
            need_insert = (header == node) || (key < GB_FIELD(std::int32_t, node, 0x20));
        }
        if (need_insert) {
            int* tup = &i;
            node = static_cast<unsigned char*>(sub_140241720(self + 0x1ae0, node, &tup));
            key = i;
        }
        std::memset(emit, 0, 0xc0);
        Put<std::int32_t>(emit, 0x2c, -1);
        Put<std::uint32_t>(emit, 0x8c, 0x40400000u);  // 3.0f
        Put<float>(emit, 0xac, 1.0f);
        Put<float>(emit, 0xb0, 1.0f);
        Put<float>(emit, 0xb4, 1.0f);
        Put<float>(emit, 0xb8, 1.0f);
        std::memcpy(node + 0x28, emit, 0xbc);

        if (static_cast<std::uint32_t>(key - 8) <= 1) {
            for (int n = 7; n != 0; --n) {
                float a = -250.0f;
                if (key == 8) a = 250.0f;
                PrimeEmitter(node, &f0, fb, a, true);
                key = i;
            }
        }
        if (static_cast<std::uint32_t>(key - 10) <= 1) {
            for (int n = 5; n != 0; --n) {
                float a = 200.0f;
                if (key == 10) a = -450.0f;
                PrimeEmitter(node, &f0, fb, a, false);
                key = i;
            }
        }

        sub_140194a20(self, rec, px, py, 2.0f, 0, 0);
        sub_1401d1fe0(self, rec, 2.0f, 0, 0, 0);

        // ---- inlined record destructor ----
        rg.armed = false;
        {
            void* b = GB_FIELD(void*, rec, 0x298);
            if (b != nullptr)
                sub_140af1ff0(b, GB_FIELD(std::uint64_t, rec, 0x2a8) - reinterpret_cast<std::uint64_t>(b));
            b = GB_FIELD(void*, rec, 0x240);
            if (b != nullptr)
                sub_140af1ff0(b, GB_FIELD(std::uint64_t, rec, 0x250) - reinterpret_cast<std::uint64_t>(b));
            b = GB_FIELD(void*, rec, 0x1e8);
            if (b != nullptr)
                sub_140af1ff0(b, GB_FIELD(std::uint64_t, rec, 0x1f8) - reinterpret_cast<std::uint64_t>(b));
            FreeStr(s58);
            FreeStr(s38);
        }
        last = static_cast<std::uint32_t>(i);
        i = i + 1;
    } while (i <= 11);
    return last;
}

std::uint64_t ShaderInit(unsigned char* self)  // 0x1402203f0 "shader_init"
{
    using GlEnum = void (*)(std::uint32_t);
    using GlBool = void (*)(std::uint8_t);
    unsigned char* shader = self + 0x1400;
    RawStr* vs = reinterpret_cast<RawStr*>(self + 0x1428);
    RawStr* fs = reinterpret_cast<RawStr*>(self + 0x1448);
    if (GB_FIELD(std::int32_t, self, 0x1400) == 0) {
        vs->p[0] = 0;
        char* fp = fs->p;
        vs->len = 0;
        fp[0] = 0;
        fs->len = 0;
        GB_FIELD(std::int32_t, self, 0x18e8) = 0;
        sub_140acf670(vs, 0, vs->len, GB_GP(const char, 0x140bf4248), 0xa0);
        sub_140acf670(fs, 0, fs->len, GB_GP(const char, 0x140bf42f0), 0x90);
        std::uint64_t r = sub_1405e1b50(shader);
        if (static_cast<std::uint8_t>(r) == 0) {
            vs->p[0] = 0;
            char* fp2 = fs->p;
            vs->len = 0;
            fp2[0] = 0;
            fs->len = 0;
            return r;
        }
    }
    sub_1405e3160();
    unsigned char* g = GB_G(unsigned char*, 0x140d04970);
    GB_FIELD(std::uint64_t, self, 0x18f0) = GB_FIELD(std::uint64_t, g, 0x1368);
    if (GB_FIELD(std::int32_t, self, 0x1400) != 0)
        GB_FIELD(unsigned char*, g, 0x1368) = shader;  // SetActiveShader
    else
        sub_1405c0d60(GB_GP(const char, 0x140bf4388));
    GB_G(GlEnum, 0x140df4e08)(0xb71);  // glEnable(GL_DEPTH_TEST)
    GB_G(GlBool, 0x140df4de0)(1);      // glDepthMask(GL_TRUE)
    GB_G(GlEnum, 0x140df4dd8)(0x201);  // glDepthFunc(GL_LESS)
    return 1;
}

}  // namespace gt::avatar

GB_HOOK(0x14021f020, gt::avatar::sub_14021f020)
GB_HOOK(0x1402203f0, gt::avatar::ShaderInit)
