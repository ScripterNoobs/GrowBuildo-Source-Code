// Batch gt-0077 (work/batches.json index 76): gt-app functions
// 0x140151ff0..0x14015c99b (chat/console log view, HUD helpers, fixture
// test-harness helpers).
// Translated from the original disassembly (out/cache/text.dis,
// rebuild-asm/text/chunks/140151ff0.asm) with the ida-full Hex-Rays output
// as a guide.
//
// Chat/console object ("self" below): VariantDB* +0xa30, log entity +0xa40,
// scroll entities +0xa80/+0xa88, text entity +0xa90, +0xaa0 visible flag,
// +0xaa4 float, +0xaa9 dirty flag, +0xaac int, std::deque<std::string> of
// chat lines at +0xae8 (_M_start +0xae8.., _M_finish +0xb08.., node map
// +0xb20).
// Proton Variant (0x48 bytes): type +0, m_pVoid +8, m_var +0x10, std::string
// +0x20, onChanged signal pointer +0x40.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using i64 = std::int64_t;
using u64 = std::uint64_t;

#define F(T, P, OFF) GB_FIELD(T, P, OFF)

struct RawString {  // std::__cxx11::string
    char* ptr;
    u64 len;
    union {
        u64 cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20);

struct Vec2 {
    float x, y;
};
static_assert(sizeof(Vec2) == 8);

using FnMgr = void (*)(void*, void*, int);

struct RawFunction {  // std::function<...>
    u64 storage[2];
    FnMgr manager;   // +0x10
    void* invoker;   // +0x18
};
static_assert(sizeof(RawFunction) == 0x20);

struct VariantRaw {  // proton Variant
    i32 type;          // +0x00
    u8 unknown_4[4];
    void* pvoid;       // +0x08
    u8 data[16];       // +0x10
    RawString str;     // +0x20
    void* sig;         // +0x40
};
static_assert(offsetof(VariantRaw, data) == 0x10);
static_assert(offsetof(VariantRaw, str) == 0x20);
static_assert(offsetof(VariantRaw, sig) == 0x40);
static_assert(sizeof(VariantRaw) == 0x48);

}  // namespace

extern "C" {
// runtime
void* sub_140af2030(u64 size);                                   // operator new
void sub_140af1ff0(void* p, u64 size);                           // operator delete(void*, size_t)
void sub_140acf650(void* str);                                   // string::_M_dispose
char* sub_140ad2550(void* str, u64* cap, u64 old);               // string::_M_create
void sub_140ad2260(void* str, u64 n);                            // string::reserve
RawString* sub_140acf670(void* str, u64 pos, u64 n1, const char* s, u64 n2);  // _M_replace
u64 sub_140a3ac60(const void* str, const char* s, u64 pos, u64 n);  // string::find
[[noreturn]] void sub_140b99a30(const char* what);               // __throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);           // __throw_out_of_range_fmt
[[noreturn]] void sub_140b99cb0();                               // __throw_bad_function_call
// app / engine
char* sub_140008d50();                                           // GetApp()
void sub_140088ca0(void* slots, void* variant);                  // Variant onChanged(variant)
char* sub_1405cfad0(void* db, void* name);                       // VariantDB::GetVar
char* sub_1405cf700(void* db, void* key, void* variant);         // GetVarWithDefault
void sub_140622750(void* variant);                               // Variant::~Variant
char* sub_1405e9310(void* parent, void* name);                   // GetEntityByName
void sub_1405fa930(Vec2* out, void* entity);                     // GetSize2D
void sub_1405faaa0(Vec2* out, void* entity);                     // GetPos2D
void sub_1405eea60(void* entity, void* var_name, Vec2* target, u32 ms, u32 a5, u32 a6);
void sub_14012ad30(void* self, void* line);                      // add chat line
void sub_14073e980(void* out_vec, void* packet);                 // serialize packet
void sub_14013ac10(void* self, void* data);                      // send packet data
void* sub_14016d9a0(void* vec, u32 byte);                        // vector<u8> append (realloc)
void sub_140b70e10(void* fns);                                   // ~ 4 x std::function
float sub_1401730e0(void* fn, float* arg);                       // lambda invoker (float)
}

namespace {

// Inlined ~std::string (normal path).
inline void DisposeInline(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

// Landing pad of a local std::string: _M_dispose on unwind.
struct StrGuard {
    RawString* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

// Landing pad that frees a std::vector buffer (begin, end, cap at +0/+8/+0x10).
struct VecGuard {
    u64* v;
    bool armed = true;
    ~VecGuard() {
        if (armed && v[0] != 0)
            sub_140af1ff0(reinterpret_cast<void*>(v[0]), v[2] - v[0]);
    }
};

// Landing pad of a local Variant.
struct VarGuard {
    void* v;
    bool armed = true;
    ~VarGuard() {
        if (armed) sub_140622750(v);
    }
};

// std::string(lit) for a literal of known length n (inlined construct).
inline void InitLit(RawString* s, const char* lit, u64 n) {
    s->ptr = s->buf;
    if (n > 15) {
        u64 c = n;
        s->ptr = sub_140ad2550(s, &c, 0);
        s->cap = c;
        std::memcpy(s->ptr, lit, n);
        s->ptr[c] = 0;
        s->len = c;
        return;
    }
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->len = n;
}

// std::string copy construction (inlined): copies len + 1 bytes.
inline void CopyConstruct(RawString* d, const char* src, u64 n) {
    d->ptr = d->buf;
    u64 c = n;
    if (n > 15) {
        d->ptr = sub_140ad2550(d, &c, 0);
        d->cap = c;
    }
    if (c == 0) {
        d->ptr[0] = src[0];
    } else if (c + 1 != 0) {
        std::memcpy(d->ptr, src, c + 1);
    } else {
        d->len = ~0ull;
        return;
    }
    d->len = c;
}

// string(std::move(*src)) into an unconstructed local (inlined move ctor).
inline void MoveConstruct(RawString* d, RawString* src) {
    d->ptr = d->buf;
    if (src->ptr == src->buf) {
        u32 n = static_cast<u32>(static_cast<u8>(src->len + 1) & 0x3f);
        for (u32 i = 0; i < n; ++i) d->buf[i] = src->buf[i];
    } else {
        d->ptr = src->ptr;
        d->cap = src->cap;
    }
    d->len = src->len;
    src->ptr = src->buf;
    src->buf[0] = 0;
    src->len = 0;
}

// Variant onChanged
inline void VarChanged(char* var) {
    char* sig = F(char*, var, 0x40);
    if (sig != nullptr) sub_140088ca0(F(void*, sig, 8), var);
}

// Screen height (int) behind the .refptr at 0x140d099b0.
inline i32 ScreenH() { return *GB_G(i32*, 0x140d099b0); }

inline void CallMgr(RawFunction* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

}  // namespace

namespace gt::ui {

// ---------------------------------------------------------------------------
// 0x140152d80: show/hide the console text entity with a pos2d animation.
void ChatSetVisible(char* self, u8 show) {
    if (F(u8, self, 0xaa0) == show) return;
    if (F(void*, self, 0xa90) == nullptr) return;
    F(u8, self, 0xaa0) = show;
    F(u8, self, 0xaa9) = 1;
    i32 v;
    if (F(u8, sub_140008d50(), 0x1e4) != 0)
        v = F(i32, sub_140008d50(), 0x1cc);
    else
        v = F(i32, sub_140008d50(), 0x1d4);
    F(i32, self, 0xaac) = v;
    void* ent = F(void*, self, 0xa90);
    float y;
    if (show != 0) {
        float t;
        if (F(void*, self, 0xa40) != nullptr && ent != nullptr) {
            Vec2 p;
            sub_1405faaa0(&p, ent);
            t = p.y;
            ent = F(void*, self, 0xa90);
        } else {
            t = 0.0f;
        }
        F(float, self, 0xaa4) = t;
        y = 0.0f;
    } else {
        y = F(float, self, 0xaa4);
        float h = static_cast<float>(ScreenH());
        if (y > h + 150.0f) {
            y = 0.2f * h;
            F(float, self, 0xaa4) = y;
        }
    }
    Vec2 cur;
    sub_1405faaa0(&cur, ent);
    void* e2 = F(void*, self, 0xa90);
    RawString name;
    name.ptr = name.buf;
    std::memcpy(name.buf, "pos2d", 6);
    name.len = 5;
    Vec2 target{cur.x, y};
    {
        StrGuard g{&name};
        sub_1405eea60(e2, &name, &target, 500, 1, 0);
        g.armed = false;
    }
    DisposeInline(&name);
}

// 0x140152f50: does any chat line contain the given text.
bool ChatHasLineContaining(char* self, RawString* text) {
    auto size_of = [self]() -> u64 {
        u64 node_last = F(u64, self, 0xb20);
        u64 nodes = static_cast<u64>(static_cast<i64>(node_last - F(u64, self, 0xb00)) >> 3) +
                    (node_last == 0 ? 1 : 0) - 1;
        return (nodes << 4) +
               static_cast<u64>(static_cast<i64>(F(u64, self, 0xb08) - F(u64, self, 0xb10)) >> 5) +
               static_cast<u64>(static_cast<i64>(F(u64, self, 0xaf8) - F(u64, self, 0xae8)) >> 5);
    };
    if (size_of() == 0) return false;
    u64 idx_signed = 0;
    u64 i = 0;
    u32 idx32 = 0;
    for (;;) {
        char* cur = F(char*, self, 0xae8);
        i64 off = static_cast<i64>(static_cast<u64>(idx32)) +
                  (static_cast<i64>(cur - F(char*, self, 0xaf0)) >> 5);
        char* elem;
        if (off >= 0 && off <= 15) {
            elem = cur + (idx_signed << 5);
        } else {
            i64 node = off >= 0 ? (off >> 4) : static_cast<i64>(~(~static_cast<u64>(off) >> 4));
            elem = F(char*, F(char*, self, 0xb00), node * 8) + ((off - (node << 4)) << 5);
        }
        RawString copy;
        CopyConstruct(&copy, F(char*, elem, 0), F(u64, elem, 8));
        u64 pos = sub_140a3ac60(&copy, F(const char*, text, 0), 0, F(u64, text, 8));
        DisposeInline(&copy);
        if (pos != ~0ull) return true;
        ++i;
        u64 n = size_of();
        if (i >= n) return false;
        idx_signed = static_cast<u64>(static_cast<i64>(static_cast<i32>(i)));
        idx32 = static_cast<u32>(i);
        if (idx_signed >= n)
            sub_140b99ad0(GB_GP(const char, 0x140bde620), idx_signed, n);
    }
}

// 0x1401531a0: test harness - add 100 "Fixture chat line N" lines.
void ChatAddFixtureLines(void* self) {
    for (i32 i = 0; i != 100; ++i) {
        RawString num;
        num.ptr = num.buf;
        num.buf[0] = 0;
        num.len = 0;
        u64 n;
        {
            StrGuard g{&num};
            if (i <= 9) {
                sub_140ad2260(&num, 1);
                num.ptr[0] = static_cast<char>(i + 0x30);
                num.ptr[1] = 0;
                n = 1;
            } else {
                sub_140ad2260(&num, 2);
                num.ptr[0] = static_cast<char>('0' + i / 10);
                num.ptr[1] = static_cast<char>('0' + i % 10);
                num.ptr[2] = 0;
                n = 2;
            }
            num.len = n;
            RawString* r = sub_140acf670(&num, 0, 0, GB_GP(const char, 0x140bde668), 0x12);
            RawString line;
            MoveConstruct(&line, r);
            {
                StrGuard g2{&line};
                sub_14012ad30(self, &line);
                g2.armed = false;
            }
            DisposeInline(&line);
            g.armed = false;
        }
        DisposeInline(&num);
    }
}

// 0x140153450: Scrollbar entity's progress2d value.
float ScrollbarGetProgress(void* parent) {
    if (parent == nullptr) return 0.0f;
    RawString name;
    name.ptr = name.buf;
    std::memcpy(name.buf, "Scrollbar", 10);
    name.len = 9;
    StrGuard g{&name};
    char* ent = sub_1405e9310(parent, &name);
    if (ent == nullptr) {
        g.armed = false;
        return 0.0f;
    }
    std::memcpy(name.buf, "progress2d", 11);
    name.len = 10;
    char* var = sub_1405cfad0(ent + 0x78, &name);
    float r;
    if (F(i32, var, 0) == 0) {
        char* sig = F(char*, var, 0x40);
        F(i32, var, 0) = 3;
        F(u64, var, 0x10) = 0;
        if (sig == nullptr) {
            r = 0.0f;
            g.armed = false;
            DisposeInline(&name);
            return r;
        }
        sub_140088ca0(F(void*, sig, 8), var);
    }
    r = F(float, var, 0x14);
    g.armed = false;
    DisposeInline(&name);
    return r;
}

// 0x140153570: centre point of the scrollbar thumb (hidden result pointer).
Vec2* ChatScrollThumbCenter(Vec2* out, char* self) {
    void* thumb = F(void*, self, 0xa88);
    if (thumb != nullptr && F(void*, self, 0xa80) != nullptr) {
        Vec2 sz, p1, p2;
        sub_1405fa930(&sz, thumb);
        float hx = sz.x * 0.5f;
        float hy = sz.y * 0.5f;
        sub_1405faaa0(&p1, F(void*, self, 0xa88));
        sub_1405faaa0(&p2, F(void*, self, 0xa80));
        float sx = p1.x + p2.x;
        float sy = p1.y + p2.y;
        out->x = sx + hx;
        out->y = sy + hy;
        return out;
    }
    out->x = -1.0f;
    out->y = -1.0f;
    return out;
}

// 0x140153620: is the scrollbar thumb at (or above) the top.
bool ChatScrollAtTop(char* self) {
    void* bar = F(void*, self, 0xa80);
    if (bar == nullptr) return false;
    char* thumb = F(char*, self, 0xa88);
    if (thumb == nullptr || bar != F(void*, thumb, 0xd0)) return false;
    Vec2 a, b, s;
    sub_1405faaa0(&a, bar);
    float y = a.y;
    sub_1405faaa0(&b, F(void*, self, 0xa88));
    y = y + b.y;
    sub_1405fa930(&s, F(void*, self, 0xa88));
    y = y + s.y;
    return 0.0f >= y;
}

// 0x1401536d0: y of the console text entity.
float ChatTextY(char* self) {
    if (F(void*, self, 0xa40) == nullptr) return 0.0f;
    void* e = F(void*, self, 0xa90);
    if (e == nullptr) return 0.0f;
    Vec2 p;
    sub_1405faaa0(&p, e);
    return p.y;
}

// 0x140153710: font scale from a set of std::function lambdas.
float ChatComputeTextScale() {
    struct Frame {
        RawFunction f[9];
    } fr;
    std::memset(&fr, 0, sizeof fr);
    fr.f[0].manager = GB_FNP(void(void*, void*, int), 0x140173000);
    fr.f[0].invoker = GB_GP(void, 0x140172ff0);
    fr.f[1].manager = GB_FNP(void(void*, void*, int), 0x140173040);
    fr.f[1].invoker = GB_GP(void, 0x140173030);
    fr.f[2].manager = GB_FNP(void(void*, void*, int), 0x140173080);
    fr.f[2].invoker = GB_GP(void, 0x140173070);
    fr.f[3].manager = GB_FNP(void(void*, void*, int), 0x1401730b0);
    fr.f[3].invoker = GB_GP(void, 0x1401767a0);
    fr.f[4].manager = GB_FNP(void(void*, void*, int), 0x1401731a0);
    fr.f[4].invoker = GB_GP(void, 0x1401730e0);
    fr.f[5].manager = GB_FNP(void(void*, void*, int), 0x1401731d0);
    fr.f[5].invoker = GB_GP(void, 0x1401767b0);
    fr.f[6].storage[0] = reinterpret_cast<u64>(&fr.f[0]);
    fr.f[6].manager = GB_FNP(void(void*, void*, int), 0x140173200);
    fr.f[6].invoker = GB_GP(void, 0x1401767f0);
    fr.f[7].manager = GB_FNP(void(void*, void*, int), 0x140173250);
    fr.f[7].invoker = GB_GP(void, 0x140173240);
    fr.f[8].manager = GB_FNP(void(void*, void*, int), 0x140173290);
    fr.f[8].invoker = GB_GP(void, 0x140173280);

    struct Guard {
        Frame* fr;
        bool armed = true;
        ~Guard() {
            if (!armed) return;
            for (int k = 8; k >= 4; --k) CallMgr(&fr->f[k]);
            sub_140b70e10(&fr->f[0]);
        }
    } g{&fr};

    using IntInv = i32 (*)(void*);
    using FloatInv = float (*)(void*, float*);
    float arg = 20.0f;
    float scale = sub_1401730e0(&fr.f[4], &arg);
    if (fr.f[5].manager == nullptr) sub_140b99cb0();
    if (reinterpret_cast<IntInv>(fr.f[5].invoker)(&fr.f[5]) == 1) {
        arg = 30.0f;
        if (fr.f[4].manager == nullptr) sub_140b99cb0();
        scale = reinterpret_cast<FloatInv>(fr.f[4].invoker)(&fr.f[4], &arg);
    }
    if (fr.f[6].manager == nullptr) sub_140b99cb0();
    if (reinterpret_cast<IntInv>(fr.f[6].invoker)(&fr.f[6]) != 0) scale = 1.25f;
    if (fr.f[7].manager == nullptr) sub_140b99cb0();
    if (reinterpret_cast<IntInv>(fr.f[7].invoker)(&fr.f[7]) == 0) {
        if (fr.f[8].manager == nullptr) sub_140b99cb0();
        if (reinterpret_cast<IntInv>(fr.f[8].invoker)(&fr.f[8]) > 2300) scale = 1.6f;
    }
    if (fr.f[7].manager == nullptr) sub_140b99cb0();
    if (reinterpret_cast<IntInv>(fr.f[7].invoker)(&fr.f[7]) == 0) {
        if (fr.f[8].manager == nullptr) sub_140b99cb0();
        if (reinterpret_cast<IntInv>(fr.f[8].invoker)(&fr.f[8]) > 3600) scale = 2.0f;
    }
    g.armed = false;
    for (int k = 8; k >= 0; --k) CallMgr(&fr.f[k]);
    return scale;
}

// 0x140156730: std::vector<u8>::push_back(value).
void* VecU8PushBack(char* vec, u8 v) {
    u8* p = F(u8*, vec, 8);
    if (p == F(u8*, vec, 0x10)) return sub_14016d9a0(vec, v);
    *p = v;
    F(u64, vec, 8) += 1;
    return p;
}

// 0x140157e50: std::vector<u8>::push_back(0).
void* VecU8PushZero(char* vec) {
    u8* p = F(u8*, vec, 8);
    if (p == F(u8*, vec, 0x10)) return sub_14016d9a0(vec, 0);
    *p = 0;
    F(u64, vec, 8) += 1;
    return p;
}

// 0x140158850: send a type-0x11 game packet with byte 3 = value.
void SendPacket11(char* self, u8 value) {
    u8 saved = F(u8, self, 0x32a6);
    F(u8, self, 0x32a6) = 1;
    struct Pkt {
        u8 raw[0x38];
        void* self_ptr;   // +0x38
        u64 extra[3];     // +0x40 vector
    } pkt;
    std::memset(pkt.raw, 0, sizeof pkt.raw);
    pkt.raw[3] = value;
    pkt.raw[0] = 0x11;
    u16 w = 0x4348;
    std::memcpy(pkt.raw + 0x1a, &w, 2);
    std::memcpy(pkt.raw + 0x1e, &w, 2);
    pkt.self_ptr = &pkt;
    pkt.extra[0] = pkt.extra[1] = pkt.extra[2] = 0;
    VecGuard ge{pkt.extra};
    u64 out[3];
    sub_14073e980(out, &pkt);
    {
        VecGuard go{out};
        sub_14013ac10(self, out);
        go.armed = false;
    }
    if (out[0] != 0) sub_140af1ff0(reinterpret_cast<void*>(out[0]), out[2] - out[0]);
    F(u8, self, 0x32a6) = saved;
    ge.armed = false;
    if (pkt.extra[0] != 0)
        sub_140af1ff0(reinterpret_cast<void*>(pkt.extra[0]), pkt.extra[2] - pkt.extra[0]);
}

// 0x140158f00: std::vector<char>(n) value-initialised (.isra).
void VecCharConstruct(u64* v, i64 n) {
    if (n < 0) sub_140b99a30(GB_GP(const char, 0x140bded60));
    if (n == 0) {
        v[0] = 0;
        v[2] = 0;
        v[1] = 0;
        return;
    }
    char* p = static_cast<char*>(sub_140af2030(static_cast<u64>(n)));
    char* end = p + n;
    v[0] = reinterpret_cast<u64>(p);
    v[2] = reinterpret_cast<u64>(end);
    p[0] = 0;
    if (n - 1 != 0) {
        std::memset(p + 1, 0, static_cast<u64>(n - 1));
        v[1] = reinterpret_cast<u64>(end);
    } else {
        v[1] = reinterpret_cast<u64>(p + 1);
    }
}

// 0x140158f90: std::string::compare(pos, n, const char*) (.isra: data, size).
i32 StringCompare(const char* data, u64 size, u64 pos, u64 n, const char* s) {
    if (size < pos)
        sub_140b99ad0(GB_GP(const char, 0x140bdeda8), GB_GP(const char, 0x140bded91), pos, size);
    u64 rlen = size - pos;
    if (rlen > n) rlen = n;
    u64 osize = std::strlen(s);
    u64 len = osize;
    if (rlen <= osize) len = rlen;
    if (len != 0) {
        i32 r = std::memcmp(data + pos, s, len);
        if (r != 0) return r;
    }
    i64 d = static_cast<i64>(rlen - osize);
    if (d > 0x7fffffff) return 0x7fffffff;
    if (d >= -0x80000000LL) return static_cast<i32>(d);
    return static_cast<i32>(0x80000000u);
}

// 0x140159020: std::function::operator=(const function&).
RawFunction* FunctionAssign(RawFunction* self, RawFunction* other) {
    RawFunction tmp;
    tmp.storage[0] = tmp.storage[1] = 0;
    tmp.manager = nullptr;
    tmp.invoker = nullptr;
    FnMgr mgr = other->manager;
    FnMgr nm = nullptr;
    void* ni = nullptr;
    if (mgr != nullptr) {
        mgr(&tmp, other, 2);
        nm = other->manager;
        ni = other->invoker;
    }
    RawFunction old = *self;
    self->storage[0] = tmp.storage[0];
    self->storage[1] = tmp.storage[1];
    self->manager = nm;
    self->invoker = ni;
    tmp = old;
    if (tmp.manager != nullptr) tmp.manager(&tmp, &tmp, 3);
    return self;
}

// 0x1401596b0: store the text entity y into "defaultLogHeight".
void ChatSaveDefaultLogHeight(char* self) {
    float h = static_cast<float>(ScreenH()) * 0.2f;
    void* db = F(void*, self, 0xa30);
    VariantRaw def;
    def.str.buf[0] = 0;
    def.str.len = 0;
    def.str.ptr = def.str.buf;
    def.sig = nullptr;
    def.type = 1;
    std::memcpy(def.data, &h, 4);
    RawString key;
    {
        VarGuard vg{&def};
        InitLit(&key, "defaultLogHeight", 16);
        StrGuard kg{&key};
        char* var = sub_1405cf700(db, &key, &def);
        Vec2 p;
        sub_1405faaa0(&p, F(void*, self, 0xa90));
        F(i32, var, 0) = 1;
        F(float, var, 0x10) = p.y;
        VarChanged(var);
        kg.armed = false;
        DisposeInline(&key);
        vg.armed = false;
    }
    sub_140622750(&def);
}

}  // namespace gt::ui

GB_HOOK(0x140152d80, gt::ui::ChatSetVisible)
GB_HOOK(0x140152f50, gt::ui::ChatHasLineContaining)
GB_HOOK(0x1401531a0, gt::ui::ChatAddFixtureLines)
GB_HOOK(0x140153450, gt::ui::ScrollbarGetProgress)
GB_HOOK(0x140153570, gt::ui::ChatScrollThumbCenter)
GB_HOOK(0x140153620, gt::ui::ChatScrollAtTop)
GB_HOOK(0x1401536d0, gt::ui::ChatTextY)
GB_HOOK(0x140153710, gt::ui::ChatComputeTextScale)
GB_HOOK(0x140156730, gt::ui::VecU8PushBack)
GB_HOOK(0x140157e50, gt::ui::VecU8PushZero)
GB_HOOK(0x140158850, gt::ui::SendPacket11)
GB_HOOK(0x140158f00, gt::ui::VecCharConstruct)
GB_HOOK(0x140158f90, gt::ui::StringCompare)
GB_HOOK(0x140159020, gt::ui::FunctionAssign)
GB_HOOK(0x1401596b0, gt::ui::ChatSaveDefaultLogHeight)

// ===========================================================================
extern "C" {
void sub_1405fab70(void* entity, Vec2* v);                       // SetPos2D
void sub_1405faa00(void* entity, Vec2* v);                       // SetSize2D
void sub_1401704c0(void* p, float y);
void sub_140075c40(void* str, const char* s, void* alloc);       // string(const char*, alloc)
void sub_14015d8b0(void* vec, void* str);                        // vector<string>::push_back
void sub_1400776c0(void* vec);                                   // ~vector<string>
void sub_140153bf0(void* self, float y);
}

namespace {

struct StrVecGuard {
    u64* v;
    bool armed = true;
    ~StrVecGuard() {
        if (armed) sub_1400776c0(v);
    }
};

inline i32 ScreenW() { return *GB_G(i32*, 0x140d099a0); }

// push_back(std::string(lit)) through the out-of-line constructor; the
// temporary is released with an inlined (dispose == false) or a called
// _M_dispose.
inline void PushCStr(u64* vec, const char* lit, bool call_dispose) {
    RawString s;
    char alloc;
    sub_140075c40(&s, lit, &alloc);
    {
        StrGuard g{&s};
        sub_14015d8b0(vec, &s);
        g.armed = false;
    }
    if (call_dispose)
        sub_140acf650(&s);
    else
        DisposeInline(&s);
}

}  // namespace

namespace gt::ui {

// 0x140153bf0: lay out the console log rectangles for log height y.
void ChatLayout(char* self, float y) {
    if (F(void*, self, 0xa40) == nullptr) return;
    void* ent = F(void*, self, 0xa90);
    if (ent == nullptr) return;
    if (F(void*, self, 0xa80) == nullptr) return;
    if (F(void*, self, 0xa88) == nullptr) return;
    float lim = static_cast<float>(ScreenH()) * 0.6f;
    float a = (y < lim) ? y : lim;
    float v = (a > 0.0f) ? a : 0.0f;
    Vec2 cur;
    sub_1405faaa0(&cur, ent);
    float cur_y = cur.y;
    Vec2 np{static_cast<float>(ScreenW()) * 0.5f, v};
    sub_1405fab70(F(void*, self, 0xa90), &np);
    if (F(u8, self, 0x11bc) != 0) {
        if (!(cur_y == v)) sub_1401704c0(F(void*, self, 0x678), v);
    }
    float r[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    u64 vec[3] = {0, 0, 0};
    float x7 = v;
    float off = F(float, self, 0x32a8);
    {
        StrVecGuard vg{vec};
        if (off > 0.0f) {
            x7 = v - off;
            r[0] = x7;
            PushCStr(vec, GB_GP(const char, 0x140bde67b), true);   // "PConsoleInputBG"
        }
        float c = 21.0f;
        r[1] = (c > x7) ? c : x7;
        PushCStr(vec, GB_GP(const char, 0x140bde68b), false);      // "SLogRectBG"
        x7 = x7 - r[1];
        r[2] = x7;
        PushCStr(vec, GB_GP(const char, 0x140bde696), false);      // "PLogRectBG"
        {
            RawString s;
            s.ptr = s.buf;
            std::memcpy(s.buf, "VConsoleLog", 12);
            s.len = 11;
            r[3] = r[1] - 20.0f;
            {
                StrGuard g{&s};
                sub_14015d8b0(vec, &s);
                g.armed = false;
            }
            DisposeInline(&s);
        }
        r[4] = v;
        r[6] = 0.0f;
        r[7] = v + 0.0f;
        Vec2 t{F(float, self, 0x32ac), r[1]};
        sub_1405faa00(F(void*, self, 0xa80), &t);
        t.x = 0.0f;
        t.y = r[2];
        sub_1405fab70(F(void*, self, 0xa80), &t);
        t.x = F(float, self, 0x32ac) - 28.0f;
        t.y = r[3];
        sub_1405faa00(F(void*, self, 0xa88), &t);
        vg.armed = false;
    }
    char* b = reinterpret_cast<char*>(vec[0]);
    char* e = reinterpret_cast<char*>(vec[1]);
    for (char* p = b; p != e; p += 0x20) DisposeInline(reinterpret_cast<RawString*>(p));
    if (b != nullptr) sub_140af1ff0(b, vec[2] - vec[0]);
}

// 0x140153fd0: apply a stored log height (Vector2 variant at +0x48).
void ChatApplyLogHeight(char* self, char* obj) {
    char* var = obj + 0x48;
    float val;
    if (F(i32, var, 0) == 0) {
        char* sig = F(char*, obj, 0x88);
        F(i32, var, 0) = 3;
        F(u64, obj, 0x58) = 0;
        val = 0.0f;
        if (sig != nullptr) {
            sub_140088ca0(F(void*, sig, 8), var);
            val = F(float, obj, 0x5c);
        }
    } else {
        val = F(float, obj, 0x5c);
    }
    void* ent = F(void*, self, 0xa90);
    if (ent == nullptr) return;
    float h = static_cast<float>(ScreenH());
    float add = 0.0f;
    if (F(void*, self, 0xa40) != nullptr) {
        Vec2 p;
        sub_1405faaa0(&p, ent);
        add = p.y;
    }
    float x = val + add;
    float lim = h * 0.6f;
    float xc = !(x < 0.0f) ? x : 0.0f;
    float y = (lim < xc) ? lim : xc;
    sub_140153bf0(self, y);
}

}  // namespace gt::ui

GB_HOOK(0x140153bf0, gt::ui::ChatLayout)
GB_HOOK(0x140153fd0, gt::ui::ChatApplyLogHeight)

// ===========================================================================
extern "C" {
float sub_1405c47e0(float v);                                    // iPhoneMapY
float sub_1405c4810(float v);                                    // iPhoneMapX
char* sub_1405e98f0(void* entity, void* name);                   // GetComponentByName
void sub_140305160(const char* fmt, ...);                        // diagnostic log
}

namespace {

// Inlined Variant::GetUINT32(): unset -> uint32(0) + onChanged; returns value.
inline u32 VarU32(char* var) {
    if (F(i32, var, 0) == 0) {
        F(i32, var, 0) = 5;
        F(u32, var, 0x10) = 0;
        VarChanged(var);
    }
    return F(u32, var, 0x10);
}

}  // namespace

namespace gt::ui {

// 0x1401540f0: verify the recovered Connect dialog layout (test harness).
bool ConnectLayoutCheck(char* self) {
    void* root = F(void*, self, 0xa38);
    if (root == nullptr || F(void*, self, 0xa40) == nullptr) return false;
    i32 sh = ScreenH();
    float sw = static_cast<float>(ScreenW());
    u8 f_root = 0;
    u32 f_cancel = 0;
    u32 f_style = 0;
    u8 f_log = 0;
    {
        Vec2 s;
        sub_1405fa930(&s, root);
        if (sw == s.x && static_cast<float>(sh) == s.y) {
            float wy = sub_1405c47e0(630.0f);
            float wx = sub_1405c4810(100.0f);
            Vec2 p;
            sub_1405faaa0(&p, F(void*, self, 0xa78));
            if (!(wx == p.x) || !(wy == p.y)) {
                f_root = 1;
            } else {
                void* cancel = F(void*, self, 0xa78);
                RawString a, b;
                char al;
                sub_140075c40(&a, GB_GP(const char, 0x140bde6ab), &al);  // "Button2D"
                bool style_zero;
                {
                    StrGuard ga{&a};
                    char* comp = sub_1405e98f0(cancel, &a);
                    sub_140075c40(&b, GB_GP(const char, 0x140bde6b4), &al);  // "buttonStyle"
                    StrGuard gb{&b};
                    char* var = sub_1405cfad0(comp + 0x40, &b);
                    style_zero = VarU32(var) == 0;
                    gb.armed = false;
                    ga.armed = false;
                }
                sub_140acf650(&b);
                sub_140acf650(&a);
                f_cancel = 1;
                f_root = 1;
                if (!style_zero) {
                    f_style = 0;
                } else {
                    f_style = 1;
                    Vec2 q;
                    sub_1405faaa0(&q, F(void*, self, 0xa88));
                    if (q.x == 10.0f) f_log = (q.y == 10.0f) ? 1 : 0;
                }
            }
        }
    }
    // RectRender component of the log background
    RawString name;
    name.ptr = name.buf;
    std::memcpy(name.buf, "RectRender", 11);
    name.len = 10;
    char* rr;
    {
        StrGuard g{&name};
        rr = sub_1405e98f0(F(void*, self, 0xa80), &name);
        g.armed = false;
    }
    DisposeInline(&name);

    char al;
    RawString a;  // +0xf0 slot
    if (f_log != 0) {
        sub_140075c40(&a, GB_GP(const char, 0x140bde6c0), &al);  // "borderColor"
        bool pass = false;
        {
            StrGuard ga{&a};
            char* var = sub_1405cfad0(rr + 0x40, &a);
            bool ok = false;
            if (F(i32, var, 0) == 0) {
                F(i32, var, 0) = 5;
                F(u32, var, 0x10) = 0;
                char* sig = F(char*, var, 0x40);
                if (sig != nullptr) {
                    sub_140088ca0(F(void*, sig, 8), var);
                    ok = true;
                }
            } else {
                ok = true;
            }
            if (ok && F(u32, var, 0x10) == 0xccb887ffu) {
                void* bg = F(void*, self, 0xa80);
                RawString b;
                sub_140075c40(&b, GB_GP(const char, 0x140bde6cc), &al);  // "color"
                {
                    StrGuard gb{&b};
                    char* v2 = sub_1405cfad0(static_cast<char*>(bg) + 0x78, &b);
                    bool ok2 = false;
                    if (F(i32, v2, 0) == 0) {
                        F(i32, v2, 0) = 5;
                        F(u32, v2, 0x10) = 0;
                        char* sig = F(char*, v2, 0x40);
                        if (sig != nullptr) {
                            sub_140088ca0(F(void*, sig, 8), v2);
                            ok2 = true;
                        }
                    } else {
                        ok2 = true;
                    }
                    pass = ok2 && F(u32, v2, 0x10) == 0x9f7d27a0u;
                    gb.armed = false;
                }
                sub_140acf650(&b);
            }
            ga.armed = false;
        }
        sub_140acf650(&a);
        if (pass) {
            sub_140305160(GB_GP(const char, 0x140bde788), ScreenW(), ScreenH(),
                          GB_GP(const char, 0x140bde6a1));
            return true;
        }
    }
    // failure: detail log
    {
        void* bg = F(void*, self, 0xa80);
        sub_140075c40(&a, GB_GP(const char, 0x140bde6cc), &al);  // "color"
        StrGuard ga{&a};
        u32 color = VarU32(sub_1405cfad0(static_cast<char*>(bg) + 0x78, &a));
        RawString b;
        sub_140075c40(&b, GB_GP(const char, 0x140bde6c0), &al);  // "borderColor"
        StrGuard gb{&b};
        u32 border = VarU32(sub_1405cfad0(rr + 0x40, &b));
        Vec2 t;
        sub_1405faaa0(&t, F(void*, self, 0xa88));
        double log_y = static_cast<double>(t.y);
        sub_1405faaa0(&t, F(void*, self, 0xa88));
        double log_x = static_cast<double>(t.x);
        double want_y = static_cast<double>(sub_1405c47e0(630.0f));
        double want_x = static_cast<double>(sub_1405c4810(100.0f));
        sub_1405faaa0(&t, F(void*, self, 0xa78));
        double cancel_y = static_cast<double>(t.y);
        sub_1405faaa0(&t, F(void*, self, 0xa78));
        double cancel_x = static_cast<double>(t.x);
        double scr_h = static_cast<double>(static_cast<float>(ScreenH()));
        double scr_w = static_cast<double>(static_cast<float>(ScreenW()));
        sub_1405fa930(&t, F(void*, self, 0xa38));
        double root_y = static_cast<double>(t.y);
        sub_1405fa930(&t, F(void*, self, 0xa38));
        double root_x = static_cast<double>(t.x);
        sub_140305160(GB_GP(const char, 0x140bde6d8), static_cast<u32>(f_root), f_cancel,
                      f_style, static_cast<u32>(f_log), 0u, root_x, root_y, scr_w, scr_h,
                      cancel_x, cancel_y, want_x, want_y, log_x, log_y, border, color);
        gb.armed = false;
        ga.armed = false;
        DisposeInline(&b);
        DisposeInline(&a);
    }
    sub_140305160(GB_GP(const char, 0x140bde788), ScreenW(), ScreenH(),
                  GB_GP(const char, 0x140bde6a6));  // "FAIL"
    return false;
}

}  // namespace gt::ui

GB_HOOK(0x1401540f0, gt::ui::ConnectLayoutCheck)

// ===========================================================================
// Inlined std::ostringstream (GCC __cxx11) on the stack, built exactly like
// the original: vtables come from the original image via its .refptr slots.
extern "C" {
void sub_140ae79c0(void* ios);                                   // ios_base::ios_base
void sub_140ae7a60(void* ios);                                   // ios_base::~ios_base
void sub_140ae89c0(void* ios, void* sb);                         // basic_ios::init
void sub_140ace190(void* loc);                                   // locale::locale
void sub_140ace280(void* loc);                                   // locale::~locale
void sub_140ae3bf0(void* oss);                                   // ~basic_ostringstream
void* sub_140aeb180(void* os, const char* s, i64 n);             // __ostream_insert
void* sub_140a8cca0(void* os, i32 v);                            // ostream << int
void* sub_140a8db10(void* os, u32 v);                            // ostream << unsigned
void* sub_140a8c550(void* os, double v);                         // ostream << double
void* sub_140a8b4b0(void* os, char c);                           // ostream::put
void sub_140ad2440(void* dst, const void* src);                  // string::_M_assign
}

namespace {

struct OSS {  // std::__cxx11::ostringstream, 0x180 bytes
    u64 os_vptr;        // +0x00
    u64 sb_vptr;        // +0x08
    u64 sb_ptrs[6];     // +0x10 eback gptr egptr pbase pptr epptr
    u64 sb_locale;      // +0x40
    u32 sb_mode;        // +0x48
    u32 pad_4c;
    RawString sb_str;   // +0x50
    u64 ios[0x110 / 8]; // +0x70 basic_ios<char>
};
static_assert(offsetof(OSS, sb_locale) == 0x40);
static_assert(offsetof(OSS, sb_str) == 0x50);
static_assert(offsetof(OSS, ios) == 0x70);
static_assert(sizeof(OSS) == 0x180);

struct OssVt {
    u64 oss;   // ostringstream vtable
    u64 sbuf;  // streambuf vtable + 0x10
    u64 r12;   // VTT[1]
    u64 r13;   // VTT[2]
};

inline OssVt OssConstruct(OSS* s) {
    OssVt v;
    v.oss = *GB_G(u64*, 0x140d08cf0);
    v.sbuf = *GB_G(u64*, 0x140d08f30) + 0x10;
    char* ios = reinterpret_cast<char*>(s->ios);
    sub_140ae79c0(ios);
    std::memset(ios + 0xe8, 0, 0x20);
    F(u64, ios, 0) = *GB_G(u64*, 0x140d092a0) + 0x10;
    F(u16, ios, 0xe0) = 0;
    F(u64, ios, 0xd8) = 0;
    u64* vtt = *GB_G(u64**, 0x140d07dd0);
    v.r12 = vtt[1];
    v.r13 = vtt[2];
    s->os_vptr = v.r12;
    F(u64, s, F(i64, v.r12, -0x18)) = v.r13;
    sub_140ae89c0(ios, nullptr);
    s->os_vptr = v.oss + 0x18;
    s->sb_vptr = v.sbuf;
    F(u64, ios, 0) = v.oss + 0x40;
    for (int i = 0; i < 6; ++i) s->sb_ptrs[i] = 0;
    sub_140ace190(&s->sb_locale);
    u64 strbuf_vt = *GB_G(u64*, 0x140d08cc0);
    s->sb_mode = 0x10;
    s->sb_str.ptr = s->sb_str.buf;
    s->sb_vptr = strbuf_vt + 0x10;
    s->sb_str.buf[0] = 0;
    s->sb_str.len = 0;
    sub_140ae89c0(ios, &s->sb_vptr);
    return v;
}

// os << char (inlined operator<<(ostream&, char)).
inline void OssPutChar(OSS* s, char c) {
    char tmp = c;
    i64 vb = F(i64, s->os_vptr, -0x18);
    if (F(u64, s, vb + 0x10) != 0)
        sub_140aeb180(s, &tmp, 1);
    else
        sub_140a8b4b0(s, c);
}

// s.str() into an unconstructed std::string (inlined).
inline void OssStr(OSS* s, RawString* out) {
    out->buf[0] = 0;
    out->ptr = out->buf;
    out->len = 0;
    u64 pptr = s->sb_ptrs[4];
    if (pptr != 0) {
        u64 eg = s->sb_ptrs[2];
        u64 hi = pptr;
        if (eg >= pptr) hi = eg;
        if (eg == 0) hi = pptr;
        u64 pbase = s->sb_ptrs[3];
        sub_140acf670(out, 0, 0, reinterpret_cast<const char*>(pbase), hi - pbase);
    } else {
        sub_140ad2440(out, &s->sb_str);
    }
}

inline void OssDestroy(OSS* s, const OssVt& v) {
    char* ios = reinterpret_cast<char*>(s->ios);
    s->os_vptr = v.oss + 0x18;
    F(u64, ios, 0) = v.oss + 0x40;
    DisposeInline(&s->sb_str);
    s->sb_vptr = *GB_G(u64*, 0x140d08f30) + 0x10;
    sub_140ace280(&s->sb_locale);
    s->os_vptr = v.r12;
    F(u64, s, F(i64, v.r12, -0x18)) = v.r13;
    F(u64, ios, 0) = *GB_G(u64*, 0x140d092a0) + 0x10;
    sub_140ae7a60(ios);
}

struct OssGuard {
    OSS* s;
    bool armed = true;
    ~OssGuard() {
        if (armed) sub_140ae3bf0(s);
    }
};

}  // namespace

namespace gt::ui {

// 0x1401549b0: JSON status line of the Connect / login screen (test harness).
RawString* ConnectStatusJson(RawString* out, char* self) {
    OSS s;
    OssVt vt = OssConstruct(&s);
    {
        OssGuard g{&s};
        sub_140aeb180(&s, GB_GP(const char, 0x140bde7ab), 0xe);  // {"elapsed_ms":
        i32 now;
        if (F(u8, sub_140008d50(), 0x1e4) != 0)
            now = F(i32, sub_140008d50(), 0x1cc);
        else
            now = F(i32, sub_140008d50(), 0x1d4);
        void* o = sub_140a8cca0(&s, now - F(i32, self, 0x1530));
        sub_140aeb180(o, GB_GP(const char, 0x140bde7ba), 9);
        o = sub_140a8db10(o, F(u32, self, 0xa28));
        sub_140aeb180(o, GB_GP(const char, 0x140bde7c4), 0xd);
        o = sub_140a8cca0(o, F(i32, self, 0x1544));
        sub_140aeb180(o, GB_GP(const char, 0x140bde7d2), 0xf);
        o = sub_140a8cca0(o, F(i32, self, 0x1548));
        sub_140aeb180(o, GB_GP(const char, 0x140bde7e2), 0x12);
        o = sub_140a8cca0(o, F(i32, self, 0x155c));
        sub_140aeb180(o, GB_GP(const char, 0x140bde7f5), 0xf);
        o = sub_140a8cca0(o, F(i32, self, 0x154c));
        sub_140aeb180(o, GB_GP(const char, 0x140bde805), 0x16);
        o = sub_140a8cca0(o, F(i32, self, 0x1554));
        sub_140aeb180(o, GB_GP(const char, 0x140bde81c), 0x14);
        sub_140a8cca0(o, F(i32, self, 0x1558));
        if (F(void*, self, 0xa38) != nullptr) {
            sub_140aeb180(&s, GB_GP(const char, 0x140bde831), 0xa);
            Vec2 p;
            sub_1405faaa0(&p, F(void*, self, 0xa38));
            o = sub_140a8c550(&s, static_cast<double>(p.x));
            sub_140aeb180(o, GB_GP(const char, 0x140bde83c), 0xc);
            sub_1405faaa0(&p, F(void*, self, 0xa78));
            o = sub_140a8c550(o, static_cast<double>(p.x));
            sub_140aeb180(o, GB_GP(const char, 0x140bde849), 0xc);
            sub_1405faaa0(&p, F(void*, self, 0xa78));
            sub_140a8c550(o, static_cast<double>(p.y));
        }
        if (F(void*, self, 0xa40) != nullptr) {
            sub_140aeb180(&s, GB_GP(const char, 0x140bde856), 0xd);
            o = sub_140a8c550(&s, static_cast<double>(F(float, self, 0x32ac)));
            sub_140aeb180(o, GB_GP(const char, 0x140bde864), 0xe);
            Vec2 p;
            sub_1405fa930(&p, F(void*, self, 0xa80));
            o = sub_140a8c550(o, static_cast<double>(p.y));
            sub_140aeb180(o, GB_GP(const char, 0x140bde873), 0xa);
            sub_1405faaa0(&p, F(void*, self, 0xa90));
            o = sub_140a8c550(o, static_cast<double>(p.y));
            sub_140aeb180(o, GB_GP(const char, 0x140bde87e), 0xf);
            sub_140a8c550(o, static_cast<double>(F(float, self, 0x32b0)));
        }
        OssPutChar(&s, '}');
        {
            StrGuard go{out};
            OssStr(&s, out);
            go.armed = false;
        }
        g.armed = false;
    }
    OssDestroy(&s, vt);
    return out;
}

}  // namespace gt::ui

GB_HOOK(0x1401549b0, gt::ui::ConnectStatusJson)

// ===========================================================================
extern "C" {
[[noreturn]] void sub_140b71110();                               // throw logic_error(null string)
void sub_140616650(void* url);                                   // open URL / launch
void sub_14015a1d0(void* self);
void sub_140134a70(void* p, u32 v);
void* sub_140af2120(u64 size);                                   // __cxa_allocate_exception
void sub_140af2410(void* exc);                                   // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
void sub_140abd5c0(void* exc, const char* what);                 // runtime_error(const char*)
void sub_14009c050(void* vec, const void* first, const void* last);   // vector<u8>(first, last)
void sub_14016d2e0(void* vec, u64 n);                            // vector<u8> append n zeros
void sub_1400883a0(void* str, const char* s, u64 n);           // string _M_construct(s, n)
void sub_14016d420(void* vec, void* pos, const void* first, const void* last);  // insert range
}

namespace {

// throw std::runtime_error(what) exactly like the original sequence.
[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        struct ExcGuard {
            void* e;
            bool armed = true;
            ~ExcGuard() {
                if (armed) sub_140af2410(e);
            }
        } g{e};
        sub_140abd5c0(e, what);
        g.armed = false;
    }
    sub_140af2760(e, *GB_G(void**, 0x140d06a80), GB_GP(void, 0x140abd840));
}

// libstdc++ basic_string::operator=(basic_string&&) with a dying source.
inline void MoveAssign(RawString* d, RawString* s) {
    if (d->ptr == d->buf) {
        if (s->ptr != s->buf) {
            d->ptr = s->ptr;
            d->len = s->len;
            d->cap = s->cap;
            s->ptr = s->buf;
            s->ptr[0] = 0;
            return;
        }
    } else if (s->ptr != s->buf) {
        char* old = d->ptr;
        u64 old_cap = d->cap;
        d->ptr = s->ptr;
        d->len = s->len;
        d->cap = s->cap;
        if (old != nullptr) {
            s->ptr = old;
            s->cap = old_cap;
        } else {
            s->ptr = s->buf;
        }
        s->ptr[0] = 0;
        return;
    }
    u64 n = s->len;
    if (n != 0) {
        if (n == 1)
            d->ptr[0] = s->buf[0];
        else
            std::memcpy(d->ptr, s->buf, n);
        n = s->len;
    }
    d->ptr[n] = 0;
    d->len = n;
    s->ptr[0] = 0;
}

}  // namespace

namespace gt::ui {

// 0x140158c50: std::string(const char* s, size_t n) constructor (.isra).
void StringConstructN(RawString* self, const char* s, u64 n) {
    char* p = self->buf;
    self->ptr = p;
    if (s == nullptr && n != 0) sub_140b71110();
    u64 c = n;
    if (n > 15) {
        p = sub_140ad2550(self, &c, 0);
        self->ptr = p;
        self->cap = c;
    } else if (n == 1) {
        self->buf[0] = s[0];
        p[1] = 0;
        self->len = 1;
        return;
    } else if (n == 0) {
        p[0] = 0;
        self->len = 0;
        return;
    }
    std::memcpy(p, s, n);
    self->ptr[c] = 0;
    self->len = c;
}

// 0x140156570: std::vector<u8>::resize(n).
void VecU8Resize(u64* v, u64 n) {
    char* begin = reinterpret_cast<char*>(v[0]);
    char* end = reinterpret_cast<char*>(v[1]);
    u64 size = static_cast<u64>(end - begin);
    if (size >= n) {
        if (n < size && begin + n != end) v[1] = reinterpret_cast<u64>(begin + n);
        return;
    }
    char* cap_end = reinterpret_cast<char*>(v[2]);
    u64 extra = n - size;
    if (static_cast<u64>(cap_end - end) >= extra) {
        end[0] = 0;
        char* p = end + 1;
        if (extra - 1 != 0) {
            std::memset(p, 0, extra - 1);
            p = end + extra;
        }
        v[1] = reinterpret_cast<u64>(p);
        return;
    }
    if (0x7fffffffffffffffull - size < extra) sub_140b99a30(GB_GP(const char, 0x140bdebe0));
    u64 grow = (size >= extra) ? size : extra;
    u64 len = grow + size;
    u64 cap = 0x7fffffffffffffffull;
    if (len <= cap) cap = len;
    char* nb = static_cast<char*>(sub_140af2030(cap));
    nb[size] = 0;
    if (extra - 1 != 0) std::memset(nb + size + 1, 0, extra - 1);
    if (size != 0) std::memcpy(nb, begin, size);
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<u64>(cap_end - begin));
    v[0] = reinterpret_cast<u64>(nb);
    v[1] = reinterpret_cast<u64>(nb + n);
    v[2] = reinterpret_cast<u64>(nb + cap);
}

// 0x140158d20: operator+(const char* s, n, std::string&& rhs) (.isra).
RawString* StringPrependMove(RawString* out, const char* s, u64 n, RawString* rhs) {
    RawString* r = sub_140acf670(rhs, 0, 0, s, n);
    out->ptr = out->buf;
    if (r->ptr != r->buf) {
        out->ptr = r->ptr;
        out->cap = r->cap;
    } else {
        u32 cnt = static_cast<u32>(r->len + 1);
        std::memcpy(out->buf, r->buf, cnt);
    }
    out->len = r->len;
    r->ptr = r->buf;
    r->buf[0] = 0;
    r->len = 0;
    return out;
}

// 0x14015a800: Connect dialog button handler (entity variant at +0x48).
void ConnectButtonClicked(char* self, char* vlist) {
    char* var = vlist + 0x48;
    if (F(i32, var, 0) == 0) {
        F(i32, var, 0) = 6;
        F(u64, vlist, 0x50) = 0;
        char* sig = F(char*, vlist, 0x88);
        if (sig == nullptr) return;
        sub_140088ca0(F(void*, sig, 8), var);
    }
    char* ent = F(char*, vlist, 0x50);
    if (ent == nullptr) return;
    RawString name;
    name.ptr = name.buf;
    sub_1400883a0(&name, F(char*, ent, 0x28), F(u64, ent, 0x30));
    if (name.len == 6 && std::memcmp(name.ptr, "Cancel", 6) == 0) {
        DisposeInline(&name);
        sub_14015a1d0(self);
        return;
    }
    DisposeInline(&name);
    if (F(u8, self, 0x3248) == 0) {
        name.ptr = name.buf;
        sub_1400883a0(&name, F(char*, ent, 0x28), F(u64, ent, 0x30));
        {
            StrGuard g{&name};
            sub_140616650(&name);
            g.armed = false;
        }
        DisposeInline(&name);
        return;
    }
    F(i32, self, 0x3250) += 1;
    name.ptr = name.buf;
    sub_1400883a0(&name, F(char*, ent, 0x28), F(u64, ent, 0x30));
    MoveAssign(reinterpret_cast<RawString*>(self + 0x3258), &name);
    DisposeInline(&name);
}

// 0x140158960: test lambda - verify the retained OnReconnect message.
void CheckReconnectMessage(void** closure, u8 v) {
    sub_140134a70(closure[0], v);
    char* game = *static_cast<char**>(closure[1]);
    char* lists = *GB_G(char**, 0x140d04a50);
    u64 key = F(u64, game, 0x9a8);
    i32 count = 0;
    for (int li = 0; li < 2; ++li) {
        char* head = lists + (li == 0 ? 8 : 0x20);
        for (char* node = F(char*, head, 0); node != head; node = F(char*, node, 0)) {
            char* msg = F(char*, node, 0x10);
            if (F(u64, msg, 0x2c0) != key) continue;
            if (F(u64, msg, 0x2d0) != 0xb) ThrowRuntimeError(GB_GP(const char, 0x140bdecd0));
            char* nm = F(char*, msg, 0x2c8);
            if (F(u64, nm, 0) != 0x6e6e6f6365526e4full || F(u32, nm, 7) != 0x7463656eu)
                ThrowRuntimeError(GB_GP(const char, 0x140bdecd0));
            ++count;
            if (F(i32, msg, 0x14) != F(i32, game, 0x9c0))
                ThrowRuntimeError(GB_GP(const char, 0x140bdecd0));
            if (F(i32, msg, 0x2c) - F(i32, game, 0x9bc) != F(i32, game, 0x9c4))
                ThrowRuntimeError(GB_GP(const char, 0x140bdecd0));
            if (F(i32, msg, 0x78) != 0 || F(i32, msg, 0xc0) != 0 || F(i32, msg, 0x108) != 0 ||
                F(i32, msg, 0x150) != 0 || F(i32, msg, 0x198) != 0 || F(i32, msg, 0x1e0) != 0)
                ThrowRuntimeError(GB_GP(const char, 0x140bded00));
        }
    }
    if (count != 1) ThrowRuntimeError(GB_GP(const char, 0x140bded28));
}

}  // namespace gt::ui

namespace gt::ui {

// 0x140158530: send an "OnSetCurrentWeather" call-function packet.
void SendSetCurrentWeather(void* self, u32 weather) {
    struct Pkt {
        u8 raw[0x38];
        void* self_ptr;   // +0x38
        u64 vec[3];       // +0x40 extended data vector<u8>
    } pkt;
    std::memset(pkt.raw, 0, sizeof pkt.raw);
    pkt.raw[0] = 1;
    i32 m1 = -1;
    std::memcpy(pkt.raw + 4, &m1, 4);
    std::memcpy(pkt.raw + 0x14, &m1, 4);
    pkt.self_ptr = &pkt;
    pkt.vec[0] = pkt.vec[1] = pkt.vec[2] = 0;
    VecGuard gv{pkt.vec};
    const u8* hdr = GB_GP(const u8, 0x140bdf7a8);
    sub_14009c050(pkt.vec, hdr, hdr + 3);
    RawString fn;
    fn.ptr = fn.buf;
    {
        u64 c = 0x13;
        fn.ptr = sub_140ad2550(&fn, &c, 0);
        fn.cap = c;
        std::memcpy(fn.ptr, "OnSetCurrentWeather", 19);
        fn.ptr[c] = 0;
        fn.len = c;
    }
    {
        StrGuard gs{&fn};
        u64 len = fn.len;
        u64 off = pkt.vec[1] - pkt.vec[0];
        sub_14016d2e0(pkt.vec, 4);
        u8* b = reinterpret_cast<u8*>(pkt.vec[0]);
        b[off] = static_cast<u8>(len);
        b[off + 1] = static_cast<u8>(len >> 8);
        b[off + 2] = static_cast<u8>(len >> 16);
        b[off + 3] = static_cast<u8>(len >> 24);
        sub_14016d420(pkt.vec, reinterpret_cast<void*>(pkt.vec[1]), fn.ptr, fn.ptr + fn.len);
        u64 endp;
        if (pkt.vec[1] == pkt.vec[2]) {
            sub_14016d9a0(pkt.vec, 1);
        } else {
            *reinterpret_cast<u8*>(pkt.vec[1]) = 1;
            pkt.vec[1] += 1;
        }
        if (pkt.vec[2] == pkt.vec[1]) {
            sub_14016d9a0(pkt.vec, 5);
            endp = pkt.vec[1];
        } else {
            *reinterpret_cast<u8*>(pkt.vec[1]) = 5;
            endp = pkt.vec[1] + 1;
            pkt.vec[1] = endp;
        }
        u64 off2 = endp - pkt.vec[0];
        sub_14016d2e0(pkt.vec, 4);
        b = reinterpret_cast<u8*>(pkt.vec[0]);
        b[off2] = static_cast<u8>(weather);
        b[off2 + 1] = 0;
        b[off2 + 2] = static_cast<u8>(weather >> 16);
        b[off2 + 3] = 0;
        F(u32, pkt.self_ptr, 0xc) = 8;
        F(u32, pkt.self_ptr, 0x34) = static_cast<u32>(pkt.vec[1] - pkt.vec[0]);
        u64 out[3];
        sub_14073e980(out, &pkt);
        {
            VecGuard go{out};
            sub_14013ac10(self, out);
            go.armed = false;
        }
        if (out[0] != 0) sub_140af1ff0(reinterpret_cast<void*>(out[0]), out[2] - out[0]);
        gs.armed = false;
    }
    DisposeInline(&fn);
    gv.armed = false;
    if (pkt.vec[0] != 0)
        sub_140af1ff0(reinterpret_cast<void*>(pkt.vec[0]), pkt.vec[2] - pkt.vec[0]);
}

}  // namespace gt::ui

GB_HOOK(0x140158c50, gt::ui::StringConstructN)
GB_HOOK(0x140156570, gt::ui::VecU8Resize)
GB_HOOK(0x140158d20, gt::ui::StringPrependMove)
GB_HOOK(0x14015a800, gt::ui::ConnectButtonClicked)
GB_HOOK(0x140158960, gt::ui::CheckReconnectMessage)
GB_HOOK(0x140158530, gt::ui::SendSetCurrentWeather)

// ===========================================================================
extern "C" {
void sub_14073e880(void* p, u32 v);                              // *p = v
}

namespace {

// vector<u8>::push_back (inlined) with the out-of-line realloc path.
inline void PushU8(u64* vec, u8 b) {
    u8* e = reinterpret_cast<u8*>(vec[1]);
    if (e == reinterpret_cast<u8*>(vec[2])) {
        sub_14016d9a0(vec, b);
    } else {
        *e = b;
        vec[1] = reinterpret_cast<u64>(e + 1);
    }
}

}  // namespace

namespace gt::ui {

// 0x140156130: send "OnAddNotification"(a, b, c, int) to the local client.
void SendAddNotification(void* self, RawString* a, RawString* b, RawString* c, u32 n) {
    struct Pkt {
        u8 raw[0x38];
        void* self_ptr;   // +0x38
        u64 vec[3];       // +0x40
    } pkt;
    std::memset(pkt.raw, 0, sizeof pkt.raw);
    pkt.self_ptr = &pkt;
    pkt.vec[0] = pkt.vec[1] = pkt.vec[2] = 0;
    pkt.raw[0] = 1;
    VecGuard gv{pkt.vec};
    sub_14073e880(pkt.raw + 4, 0xffffffffu);
    sub_14073e880(static_cast<char*>(pkt.self_ptr) + 0x14, 0xffffffffu);
    RawString s[4];
    {
        u8 hdr = 5;
        sub_14009c050(pkt.vec, &hdr, &hdr + 1);
    }
    s[0].ptr = s[0].buf;
    {
        u64 cnt = 0x11;
        s[0].ptr = sub_140ad2550(&s[0], &cnt, 0);
        s[0].cap = cnt;
        std::memcpy(s[0].ptr, "OnAddNotification", 17);
        s[0].ptr[cnt] = 0;
        s[0].len = cnt;
    }
    int built = 1;
    struct ArrGuard {
        RawString* s;
        int* n;
        bool armed = true;
        ~ArrGuard() {
            if (!armed) return;
            for (int i = *n - 1; i >= 0; --i) sub_140acf650(&s[i]);
        }
    } ga{s, &built};
    s[1].ptr = s[1].buf;
    sub_1400883a0(&s[1], a->ptr, a->len);
    built = 2;
    s[2].ptr = s[2].buf;
    sub_1400883a0(&s[2], b->ptr, b->len);
    built = 3;
    s[3].ptr = s[3].buf;
    sub_1400883a0(&s[3], c->ptr, c->len);
    built = 4;
    for (u32 i = 0; i != 4; ++i) {
        PushU8(pkt.vec, static_cast<u8>(i));
        PushU8(pkt.vec, 2);
        u64 len = s[i].len;
        u64 off = pkt.vec[1] - pkt.vec[0];
        sub_14016d2e0(pkt.vec, 4);
        F(u32, pkt.vec[0], off) = static_cast<u32>(len);
        sub_14016d420(pkt.vec, reinterpret_cast<void*>(pkt.vec[1]), s[i].ptr, s[i].ptr + s[i].len);
    }
    ga.armed = false;
    for (int i = 3; i >= 0; --i) DisposeInline(&s[i]);
    PushU8(pkt.vec, 4);
    PushU8(pkt.vec, 5);
    u64 off = pkt.vec[1] - pkt.vec[0];
    sub_14016d2e0(pkt.vec, 4);
    sub_14073e880(reinterpret_cast<char*>(pkt.vec[0]) + off, n);
    F(u32, pkt.self_ptr, 0xc) = 8;
    F(u32, pkt.self_ptr, 0x34) = static_cast<u32>(pkt.vec[1] - pkt.vec[0]);
    u64 out[3];
    sub_14073e980(out, &pkt);
    {
        VecGuard go{out};
        sub_14013ac10(self, out);
        go.armed = false;
    }
    if (out[0] != 0) sub_140af1ff0(reinterpret_cast<void*>(out[0]), out[2] - out[0]);
    gv.armed = false;
    if (pkt.vec[0] != 0)
        sub_140af1ff0(reinterpret_cast<void*>(pkt.vec[0]), pkt.vec[2] - pkt.vec[0]);
}

}  // namespace gt::ui

GB_HOOK(0x140156130, gt::ui::SendAddNotification)

// ===========================================================================
extern "C" {
void sub_1400057b0(void* pi);                                    // sp_counted_base::release
void sub_1405ec030(void* entity, void* fn_name, void* var, void* var_name);  // run entity function
}

namespace gt::ui {

namespace {
// ae1 block: entity->CallFunction("OnInput", var, "pos2d").
inline void CallOnInputPos2d(void* ent, char* var) {
    RawString s1, s2;
    char al;
    sub_140075c40(&s1, GB_GP(const char, 0x140bde5dd), &al);  // "pos2d"
    StrGuard g1{&s1};
    sub_140075c40(&s2, GB_GP(const char, 0x140bdeddf), &al);  // "OnInput"
    StrGuard g2{&s2};
    sub_1405ec030(ent, &s2, var, &s1);
    g2.armed = false;
    g1.armed = false;
    sub_140acf650(&s2);
    sub_140acf650(&s1);
}
}  // namespace

// 0x140159810: forward touch/drag input (Variant with float event type) to
// the console / chat entities.
void ChatForwardInput(char* self, char* var) {
    char* pi = nullptr;
    struct PiGuard {
        char** pi;
        bool armed = true;
        ~PiGuard() {
            if (armed && *pi != nullptr) sub_1400057b0(*pi);
        }
    } pg{&pi};
    char* holder = F(char*, self, 0x890);
    bool main_path;
    if (holder != nullptr) {
        char* obj = F(char*, holder, 0);
        pi = F(char*, obj, 0x140);
        char* dp = F(char*, obj, 0x138);
        if (pi != nullptr) {
            i32 old = __atomic_fetch_add(reinterpret_cast<i32*>(pi + 8), 1, __ATOMIC_SEQ_CST);
            if (old == 0x7fffffff) __builtin_trap();
        }
        if (F(u8, self, 0x3178) != 0) {
            char* x = (dp != nullptr) ? F(char*, dp, 0) : nullptr;
            char* y = (dp != nullptr) ? F(char*, x, 0) : nullptr;
            if (dp != nullptr && y != nullptr && F(u8, y, 0x98) != 0)
                main_path = false;
            else
                main_path = F(u8, self, 0xaa0) == 0;
        } else {
            main_path = F(u8, self, 0xaa0) == 0;
        }
    } else {
        main_path = F(u8, self, 0xaa0) == 0;
    }
    if (main_path) {
        if (F(i32, var, 0) == 0) {
            F(i32, var, 0) = 1;
            F(u32, var, 0x10) = 0;
            VarChanged(var);
        }
        i32 ev = static_cast<i32>(F(float, var, 0x10));
        enum { DONE, BAC, ABC, B5D } next = DONE;
        if (ev == 1) {
            F(u8, self, 0x32a4) = 0;
            if (F(void*, self, 0xa38) == nullptr) {
                if (F(u8, self, 0x3178) != 0 && F(u8, self, 0x32a2) == 0) next = BAC;
            } else if (F(u8, self, 0x32a2) == 0) {
                char* log = F(char*, self, 0xa40);
                if (log != nullptr && F(u8, self, 0xaa8) == 0) CallOnInputPos2d(log, var);
                next = B5D;
            }
        } else if (F(void*, self, 0xa38) != nullptr || F(u8, self, 0x3178) != 0) {
            if (F(u8, self, 0x32a2) == 0) {
                if (ev == 2) {
                    if (F(u8, self, 0x32a4) != 0 &&
                        F(u8, F(char*, sub_140008d50(), 0x9b8), 2) != 0)
                        next = BAC;
                } else if (ev == 0) {
                    next = ABC;
                } else {
                    next = BAC;
                }
            }
        }
        if (next == ABC) {
            F(u8, self, 0x32a4) = 1;
            char* log = F(char*, self, 0xa40);
            if (log != nullptr && F(u8, self, 0xaa8) == 0) CallOnInputPos2d(log, var);
            next = B5D;
        } else if (next == BAC) {
            char* log = F(char*, self, 0xa40);
            if (log != nullptr && F(u8, self, 0xaa8) != 1 && ev != 0x2e) CallOnInputPos2d(log, var);
            next = B5D;
        }
        if (next == B5D) {
            void* root = F(void*, self, 0xa38);
            if (root != nullptr && F(u8, self, 0x3178) == 0) CallOnInputPos2d(root, var);
        }
    }
    pg.armed = false;
    if (pi != nullptr) sub_1400057b0(pi);
}

}  // namespace gt::ui

GB_HOOK(0x140159810, gt::ui::ChatForwardInput)

// ===========================================================================
namespace {

inline void VarInitEmpty(VariantRaw* v) {
    v->str.ptr = v->str.buf;
    v->str.buf[0] = 0;
    v->str.len = 0;
    v->sig = nullptr;
}

// Variant copy into a freshly constructed Variant (inlined operator=).
inline void VarCopyInto(VariantRaw* d, const VariantRaw* s) {
    d->type = s->type;
    d->pvoid = s->pvoid;
    std::memcpy(d->data, s->data, 16);
    sub_140ad2440(&d->str, &s->str);
    if (d->sig != nullptr) sub_140088ca0(F(void*, d->sig, 8), d);
}

}  // namespace

namespace gt::ui {

// 0x1401590d0: when the log becomes visible, send OnInput(pos2d) to the log
// entity for every active touch (VariantList(1.0f, (-10000,-10000), i)).
// Note: the original copies uninitialised stack bytes into the unused parts
// of the temporaries (pvoid, upper data); they are zeroed here.
void ChatReplayTouches(char* self, u8 show) {
    if (F(u8, self, 0xaa8) == show) return;
    F(u8, self, 0xaa8) = show;
    if (show == 0) return;
    if (F(void*, self, 0xa40) == nullptr) return;
    u64 off = 0;
    for (i32 i = 0; i != 12; ++i, off += 0x28) {
        if (F(u8, F(char*, sub_140008d50(), 0x9b8), off + 2) == 0) continue;
        VariantRaw t[3];
        std::memset(t, 0, sizeof t);
        VariantRaw vl[6];
        for (int k = 0; k < 3; ++k) VarInitEmpty(&t[k]);
        t[0].type = 1;
        {
            float one = 1.0f;
            std::memcpy(t[0].data, &one, 4);
        }
        t[1].type = 3;
        {
            u64 v = 0xc61c4000c61c4000ull;
            std::memcpy(t[1].data, &v, 8);
        }
        t[2].type = 5;
        std::memcpy(t[2].data, &i, 4);
        for (int k = 1; k < 6; ++k) {
            VarInitEmpty(&vl[k]);
            vl[k].type = 0;
        }
        VarInitEmpty(&vl[0]);
        vl[0].type = 1;
        {
            struct ListGuard {
                VariantRaw* vl;
                VariantRaw* t;
                bool armed = true;
                ~ListGuard() {
                    if (!armed) return;
                    for (int k = 5; k >= 0; --k) sub_140622750(&vl[k]);
                    sub_140622750(&t[2]);
                    sub_140622750(&t[1]);
                    sub_140622750(&t[0]);
                }
            } lg{vl, t};
            vl[0].pvoid = t[0].pvoid;
            std::memcpy(vl[0].data, t[0].data, 16);
            sub_140ad2440(&vl[0].str, &t[0].str);
            if (vl[0].sig != nullptr) sub_140088ca0(F(void*, vl[0].sig, 8), &vl[0]);
            VarCopyInto(&vl[1], &t[1]);
            VarCopyInto(&vl[2], &t[2]);
            lg.armed = false;
        }
        sub_140622750(&t[2]);
        sub_140622750(&t[1]);
        sub_140622750(&t[0]);
        {
            struct ListGuard2 {
                VariantRaw* vl;
                bool armed = true;
                ~ListGuard2() {
                    if (!armed) return;
                    for (int k = 5; k >= 0; --k) sub_140622750(&vl[k]);
                }
            } lg2{vl};
            RawString vn, fn;
            vn.ptr = vn.buf;
            std::memcpy(vn.buf, "pos2d", 6);
            vn.len = 5;
            fn.ptr = fn.buf;
            std::memcpy(fn.buf, "OnInput", 8);
            fn.len = 7;
            {
                StrGuard g1{&vn};
                StrGuard g2{&fn};
                sub_1405ec030(F(void*, self, 0xa40), &fn, vl, &vn);
                g2.armed = false;
                g1.armed = false;
            }
            DisposeInline(&fn);
            DisposeInline(&vn);
            lg2.armed = false;
        }
        for (int k = 5; k >= 0; --k) sub_140622750(&vl[k]);
    }
}

}  // namespace gt::ui

GB_HOOK(0x1401590d0, gt::ui::ChatReplayTouches)

// ===========================================================================
extern "C" {
void sub_140136e20(void* self);
void* sub_140156730(void* vec, u32 b);                           // vector<u8>::push_back
}

namespace {

// Saturating float -> int32 conversion with NaN -> 0 (as in the original).
inline i32 SatF2I(float x) {
    if (x != x) return 0;
    if (x >= 2147483648.0f) return 0x7fffffff;
    if (-2147483648.0f >= x) return static_cast<i32>(0x80000000u);
    return static_cast<i32>(x);
}

}  // namespace

namespace gt::ui {

// 0x140157e70: send "OnSetBux" to the local client and compare with the
// resulting state at +0xff0.. (test harness / fixture).
bool SendSetBuxAndCheck(char* self, i32 bux, u8 b3, i32 flag4, float f5, float f6, u32 mask,
                        u8 a8, u8 a9) {
    struct Pkt {
        u8 raw[0x38];
        void* self_ptr;
        u64 vec[3];
    } pkt;
    std::memset(pkt.raw, 0, sizeof pkt.raw);
    pkt.self_ptr = &pkt;
    pkt.vec[0] = pkt.vec[1] = pkt.vec[2] = 0;
    pkt.raw[0] = 1;
    u32 low = mask & 1;
    VecGuard gv{pkt.vec};
    sub_14073e880(pkt.raw + 4, 0xffffffffu);
    sub_14073e880(static_cast<char*>(pkt.self_ptr) + 0x14, static_cast<u32>(a9) - 1);
    u8 hdr[3];
    {
        u32 c = 5 - low;
        u32 b12 = ((mask >> 1) & 1) + ((mask >> 2) & 1);
        c = c - b12 - ((mask >> 3) & 1);
        hdr[0] = static_cast<u8>(c);
        hdr[1] = 0;
        hdr[2] = 2;
    }
    sub_14009c050(pkt.vec, hdr, hdr + 3);
    RawString fn;
    fn.ptr = fn.buf;
    std::memcpy(fn.buf, "OnSetBux", 9);
    fn.len = 8;
    bool result;
    {
        StrGuard gs{&fn};
        u64 off = pkt.vec[1] - pkt.vec[0];
        sub_14016d2e0(pkt.vec, 4);
        sub_14073e880(reinterpret_cast<char*>(pkt.vec[0]) + off, 8);
        sub_14016d420(pkt.vec, reinterpret_cast<void*>(pkt.vec[1]), fn.ptr, fn.ptr + fn.len);
        if (low == 0) {
            PushU8(pkt.vec, 1);
            u8 t = (a8 == 0) ? 9 : 5;
            PushU8(pkt.vec, t);
            off = pkt.vec[1] - pkt.vec[0];
            sub_14016d2e0(pkt.vec, 4);
            F(i32, pkt.vec[0], off) = bux;
            PushU8(pkt.vec, 2);
            PushU8(pkt.vec, t);
            off = pkt.vec[1] - pkt.vec[0];
            sub_14016d2e0(pkt.vec, 4);
            u8* p = reinterpret_cast<u8*>(pkt.vec[0]) + off;
            p[0] = b3;
            p[1] = 0;
            p[2] = 0;
            p[3] = 0;
            PushU8(pkt.vec, 3);
            PushU8(pkt.vec, t);
            float fv[3];
            fv[0] = f5;
            fv[1] = f6;
            off = pkt.vec[1] - pkt.vec[0];
            sub_14016d2e0(pkt.vec, 4);
            F(i32, pkt.vec[0], off) = flag4;
            sub_140156730(pkt.vec, 4);
            sub_140156730(pkt.vec, 4);
            fv[2] = 0.0f;
            for (int k = 0; k < 2; ++k) {
                u32 bits;
                std::memcpy(&bits, &fv[k], 4);
                u64 o = pkt.vec[1] - pkt.vec[0];
                sub_14016d2e0(pkt.vec, 4);
                F(u32, pkt.vec[0], o) = bits;
            }
        }
        F(u32, pkt.self_ptr, 0xc) = 8;
        F(u32, pkt.self_ptr, 0x34) = static_cast<u32>(pkt.vec[1] - pkt.vec[0]);
        u8 saved = F(u8, self, 0x32a6);
        F(u8, self, 0x32a6) = 1;
        u64 out[3];
        sub_14073e980(out, &pkt);
        {
            VecGuard go{out};
            sub_14013ac10(self, out);
            go.armed = false;
        }
        if (out[0] != 0) sub_140af1ff0(reinterpret_cast<void*>(out[0]), out[2] - out[0]);
        if (a9 != 0) sub_140136e20(self);
        F(u8, self, 0x32a6) = saved;

        result = false;
        if (low != 0) {
            if ((F(u64, self, 0xff0) & 0xffffffffffull) == 0 && F(u8, self, 0xff5) == 0)
                result = (0 == F(i32, self, 0xff8));
        } else if (F(i32, self, 0xff0) == bux) {
            u8 s4 = F(u8, self, 0xff4);
            bool ok = (flag4 != 0) ? (s4 == 1) : (s4 == 0);
            if (ok) {
                u8 s5 = F(u8, self, 0xff5);
                bool nonzero;
                if (f6 != f6)
                    nonzero = false;
                else if (f6 >= 2147483648.0f || -2147483648.0f >= f6)
                    nonzero = true;
                else
                    nonzero = static_cast<i32>(f6) != 0;
                if (nonzero ? (s5 == 1) : (s5 == 0)) {
                    i32 want = F(i32, self, 0xff8);
                    result = SatF2I(f5) == want;
                }
            }
        }
        gs.armed = false;
    }
    DisposeInline(&fn);
    gv.armed = false;
    if (pkt.vec[0] != 0)
        sub_140af1ff0(reinterpret_cast<void*>(pkt.vec[0]), pkt.vec[2] - pkt.vec[0]);
    return result;
}

}  // namespace gt::ui

GB_HOOK(0x140157e70, gt::ui::SendSetBuxAndCheck)

// ===========================================================================
extern "C" {
void sub_140757530(void* p);
void sub_140089660(void* p);
void sub_140006e40(void* p);
void sub_1405f0550(void* entity);                                // Entity::~Entity
void sub_1405e3610(void* p);
void sub_140133b40(void* self);
void sub_140ace5a0(void* thr);                                   // std::thread::join
[[noreturn]] void sub_140b99eb0(int err);                        // __throw_system_error
int pthread_mutex_lock(void* m);                                 // import
int pthread_mutex_unlock(void* m);                               // import
}

namespace {

// Reset of a mutex-protected worker request block {int +0x28; string +0x30;
// string +0x50; int +0x70; u64 generation +0x78} (inlined assignment of a
// value-initialised request).
inline void ResetWorkerRequest(char* w) {
    __atomic_exchange_n(reinterpret_cast<u8*>(w + 0x80), static_cast<u8>(1), __ATOMIC_SEQ_CST);
    if (F(u64, w, 0x88) != 0) sub_140ace5a0(w + 0x88);
    int e = pthread_mutex_lock(w + 0x20);
    if (e != 0) sub_140b99eb0(e);
    u64 gen = F(u64, w, 0x78);
    struct {
        i32 a;
        RawString s1;
        RawString s2;
        i32 b;
    } tmp;
    tmp.a = 0;
    tmp.s1.ptr = tmp.s1.buf;
    tmp.s1.len = 0;
    tmp.s1.cap = 0;
    tmp.s1.buf[8] = 0;
    tmp.s2.ptr = tmp.s2.buf;
    tmp.s2.len = 0;
    std::memset(tmp.s2.buf, 0, 16);
    tmp.b = 0;
    F(i32, w, 0x28) = tmp.a;
    MoveAssign(reinterpret_cast<RawString*>(w + 0x30), &tmp.s1);
    MoveAssign(reinterpret_cast<RawString*>(w + 0x50), &tmp.s2);
    F(i32, w, 0x70) = tmp.b;
    DisposeInline(&tmp.s2);
    DisposeInline(&tmp.s1);
    F(u64, w, 0x78) = gen + 1;
    pthread_mutex_unlock(w + 0x20);
}

// Reset of the mutex-protected result block at self+0x1440.
inline void ResetWorkerQueue(char* q) {
    __atomic_exchange_n(reinterpret_cast<u8*>(q + 0x38), static_cast<u8>(1), __ATOMIC_SEQ_CST);
    if (F(u64, q, 0x40) != 0) sub_140ace5a0(q + 0x40);
    int err = pthread_mutex_lock(q);
    if (err != 0) sub_140b99eb0(err);
    char* old = F(char*, q, 0x10);
    F(u8, q, 8) = 0;
    if (old != nullptr) sub_140af1ff0(old, static_cast<u64>(F(char*, q, 0x30) - old));
    std::memset(q + 0x10, 0, 0x28);
    pthread_mutex_unlock(q);
}

}  // namespace

namespace gt::ui {

// 0x140159c30: tear down the Connect / login dialog and reset its state.
i32 ConnectDialogReset(char* self) {
    sub_140757530(self + 0x1030);
    sub_140089660(F(void*, self, 0x1c8));
    sub_140006e40(self + 0x3400);
    char* e = F(char*, self, 0xa38);
    F(char*, self, 0xa38) = nullptr;
    if (e != nullptr) {
        sub_1405f0550(e);
        sub_140af1ff0(e, 0xf8);
    }
    e = F(char*, self, 0xa40);
    F(u8, self, 0xaa0) = 0;
    F(char*, self, 0xa40) = nullptr;
    if (e != nullptr) {
        sub_1405f0550(e);
        sub_140af1ff0(e, 0xf8);
    }
    F(u32, self, 0x32a8) = 0;
    std::memset(self + 0xa80, 0, 0x20);
    ResetWorkerRequest(F(char*, self, 0x13a8));
    sub_1405e3610(self + 0xb40);
    sub_1405e3610(self + 0xd40);
    ResetWorkerRequest(F(char*, self, 0x13b0));
    ResetWorkerQueue(F(char*, self, 0x1440));
    sub_140133b40(self);
    F(u8, self, 0x317a) = 0;
    F(u16, self, 0x3178) = 0;
    F(u32, self, 0xa28) = 0;
    F(u8, self, 0x32a6) = 0;
    return 0;
}

}  // namespace gt::ui

GB_HOOK(0x140159c30, gt::ui::ConnectDialogReset)

// ===========================================================================
extern "C" {
u32 sub_1401240c0();                                             // tick count (ms)
void sub_1405f1340(void* entity);
void sub_1405ed760(void* entity, u32 a2);
}

namespace gt::ui {

// 0x14015a1d0: "Cancel" on the Connect dialog - abort the logon.
void ConnectCancel(char* self) {
    if (F(void*, self, 0xa38) == nullptr && F(u8, self, 0x3178) == 0) return;
    if (F(u8, self, 0x32a2) != 0) return;
    {
        RawString s;
        char al;
        sub_140075c40(&s, GB_GP(const char, 0x140bdede7), &al);  // "Canceled logon."
        {
            StrGuard g{&s};
            sub_14012ad30(self, &s);
            g.armed = false;
        }
        DisposeInline(&s);
    }
    ResetWorkerRequest(F(char*, self, 0x13a8));
    sub_1405e3610(self + 0xb40);
    sub_1405e3610(self + 0xd40);
    ResetWorkerRequest(F(char*, self, 0x13b0));
    ResetWorkerQueue(F(char*, self, 0x1440));
    sub_140133b40(self);
    F(u8, self, 0x32a4) = 0;
    F(u8, self, 0x32a2) = 1;
    u32 t = sub_1401240c0();
    F(u8, self, 0x32a6) = 0;
    F(u32, self, 0x1534) = t;
    F(u32, self, 0xa28) = 0;
    sub_1405f1340(F(void*, self, 0xa38));
    sub_1405ed760(F(void*, self, 0xa38), 0);
    char* e = F(char*, self, 0xa40);
    F(u8, self, 0xaa0) = 0;
    F(char*, self, 0xa40) = nullptr;
    if (e != nullptr) {
        sub_1405f0550(e);
        sub_140af1ff0(e, 0xf8);
    }
    F(u32, self, 0x32a8) = 0;
    F(u8, self, 0x32a3) = 1;
    std::memset(self + 0xa80, 0, 0x20);
    char* touch = F(char*, sub_140008d50(), 0x9b8);
    F(u64, touch, 0x18) = 0;
    F(u8, touch, 0) = 0;
    touch = F(char*, sub_140008d50(), 0x9b8);
    F(u8, touch, 1) = 0;
    F(u64, touch, 0x20) = 0;
}

}  // namespace gt::ui

GB_HOOK(0x14015a1d0, gt::ui::ConnectCancel)

// ===========================================================================
extern "C" {
void sub_1405c0d60(const char* fmt, ...);                        // LogMsg
void sub_1405d1510(RawString* out, void* console);               // console text
void sub_1405c3a10(RawString* out, RawString* in);               // strip colour codes
bool sub_140089620(RawString* a, RawString* b);                  // string ==
void sub_14017e210(u64* it, i64 n);                              // deque iterator += n
}

namespace {

inline u64 ChatDequeSize(char* self) {
    u64 node_last = F(u64, self, 0xb20);
    u64 nodes = static_cast<u64>(static_cast<i64>(node_last - F(u64, self, 0xb00)) >> 3) +
                (node_last == 0 ? 1 : 0) - 1;
    return (nodes << 4) +
           static_cast<u64>(static_cast<i64>(F(u64, self, 0xb08) - F(u64, self, 0xb10)) >> 5) +
           static_cast<u64>(static_cast<i64>(F(u64, self, 0xaf8) - F(u64, self, 0xae8)) >> 5);
}

// Copy of chat line [idx] through a start-iterator copy, then colour-stripped.
inline void ChatRowStripped(char* self, u32 idx, RawString* out) {
    u64 it[4];
    it[0] = F(u64, self, 0xae8);
    it[1] = F(u64, self, 0xaf0);
    it[2] = F(u64, self, 0xaf8);
    it[3] = F(u64, self, 0xb00);
    sub_14017e210(it, static_cast<i64>(static_cast<u64>(idx)));
    RawString* src = reinterpret_cast<RawString*>(it[0]);
    RawString tmp;
    tmp.ptr = tmp.buf;
    sub_1400883a0(&tmp, src->ptr, src->len);
    {
        StrGuard g{&tmp};
        sub_1405c3a10(out, &tmp);
        g.armed = false;
    }
    sub_140acf650(&tmp);
}

// row == strip(string(lit)) using the out-of-line comparison.
inline bool RowEqualsStripped(RawString* row, const char* lit) {
    RawString a, b;
    char al;
    sub_140075c40(&a, lit, &al);
    StrGuard ga{&a};
    sub_1405c3a10(&b, &a);
    StrGuard gb{&b};
    bool r = sub_140089620(row, &b);
    gb.armed = false;
    ga.armed = false;
    sub_140acf650(&b);
    sub_140acf650(&a);
    return r;
}

}  // namespace

namespace gt::ui {

// 0x140154fe0: offline-discovery fixture check - two failures with the
// original error/retry rows and no ENet/login.
i32 CheckUnavailableDiscovery(char* self) {
    u32 retries = F(u32, self, 0x1544) | F(u32, self, 0x1548);
    if (retries != 0) {
        sub_1405c0d60(GB_GP(const char, 0x140bde8e8));
        return -1;
    }
    if (F(u32, self, 0x1558) <= 1 || F(u32, self, 0x1554) <= 2) return 0;
    if (sub_1401240c0() - F(u32, self, 0x1530) <= 0x1f3) return 0;
    RawString all;
    sub_1405d1510(&all, self + 0xab0);
    i32 ret = -1;
    {
        StrGuard gall{&all};
        const char* err;
        u64 errn;
        i32 kind = F(i32, self, 0x3290);
        bool ok = true;
        if (kind == 1) {
            err = GB_GP(const char, 0x140bde8b8);
            errn = 0x2e;
        } else if (kind == 2) {
            err = GB_GP(const char, 0x140bde890);
            errn = 0x22;
        } else {
            ok = false;
        }
        if (ok) ok = sub_140a3ac60(&all, err, 0, errn) != ~0ull;
        if (ok) ok = sub_140a3ac60(&all, GB_GP(const char, 0x140bde918), 0, 0x30) != ~0ull;
        if (ok) ok = sub_140a3ac60(&all, GB_GP(const char, 0x140bde949), 0, 0x1d) != ~0ull;
        if (!ok) {
            sub_1405c0d60(GB_GP(const char, 0x140bde968));
        } else if (ChatDequeSize(self) == 0) {
            sub_1405c0d60(GB_GP(const char, 0x140bdea20));
        } else {
            u64 next = 1;
            u32 idx = 0;
            for (;;) {
                RawString row;
                ChatRowStripped(self, idx, &row);
                StrGuard grow{&row};
                if (row.len == 0) {
                    sub_1405c0d60(GB_GP(const char, 0x140bde9b0));
                    grow.armed = false;
                    sub_140acf650(&row);
                    break;  // -1
                }
                bool is_err;
                {
                    RawString c0, a0;
                    char al;
                    sub_140075c40(&c0, GB_GP(const char, 0x140bde8b8), &al);
                    StrGuard g0{&c0};
                    sub_1405c3a10(&a0, &c0);
                    StrGuard g1{&a0};
                    if (row.len == a0.len &&
                        (row.len == 0 || std::memcmp(row.ptr, a0.ptr, row.len) == 0)) {
                        is_err = true;
                    } else {
                        RawString d0, e0;
                        sub_140075c40(&d0, GB_GP(const char, 0x140bde890), &al);
                        StrGuard g2{&d0};
                        sub_1405c3a10(&e0, &d0);
                        StrGuard g3{&e0};
                        is_err = sub_140089620(&row, &e0);
                        g3.armed = false;
                        g2.armed = false;
                        sub_140acf650(&e0);
                        sub_140acf650(&d0);
                    }
                    g1.armed = false;
                    g0.armed = false;
                    sub_140acf650(&a0);
                    sub_140acf650(&c0);
                }
                if (is_err) {
                    u64 n = ChatDequeSize(self);
                    if (n != next) {
                        u64 sidx = static_cast<u64>(static_cast<i64>(static_cast<i32>(next)));
                        if (sidx >= n) sub_140b99ad0(GB_GP(const char, 0x140bde620), sidx, n);
                        RawString nx;
                        ChatRowStripped(self, static_cast<u32>(next), &nx);
                        StrGuard gnx{&nx};
                        bool good = RowEqualsStripped(&nx, GB_GP(const char, 0x140bde949)) ||
                                    RowEqualsStripped(&nx, GB_GP(const char, 0x140bde918));
                        if (!good) {
                            sub_1405c0d60(GB_GP(const char, 0x140bde9e0));
                            gnx.armed = false;
                            sub_140acf650(&nx);
                            grow.armed = false;
                            sub_140acf650(&row);
                            break;  // -1
                        }
                        ++retries;
                        gnx.armed = false;
                        sub_140acf650(&nx);
                    }
                }
                grow.armed = false;
                sub_140acf650(&row);
                u64 n = ChatDequeSize(self);
                if (next >= n) {
                    if (retries <= 1) {
                        sub_1405c0d60(GB_GP(const char, 0x140bdea20));
                    } else {
                        sub_140305160(GB_GP(const char, 0x140bdea48));
                        ret = 1;
                    }
                    break;
                }
                u64 sidx = static_cast<u64>(static_cast<i64>(static_cast<i32>(next)));
                idx = static_cast<u32>(next);
                ++next;
                if (sidx >= n) sub_140b99ad0(GB_GP(const char, 0x140bde620), sidx, n);
            }
        }
        gall.armed = false;
    }
    sub_140acf650(&all);
    return ret;
}

}  // namespace gt::ui

GB_HOOK(0x140154fe0, gt::ui::CheckUnavailableDiscovery)

// ===========================================================================
extern "C" {
void sub_1400f8fa0(u32 kind, Vec2* pos);                         // inject touch (begin/end)
void sub_1400fed50(Vec2* pos);                                   // inject touch move
void sub_1400fecc0(Vec2* pos);                                   // inject touch release
u32 sub_1405f3040(void* entity);                                 // alignment of entity
void sub_1405c0e40(Vec2* out, Vec2* in, u32 align);              // alignment offset
}

namespace {

// Inlined Variant::GetFloat() on a freshly fetched variable: returns false
// when the variable was unset and has no onChanged signal (value 0).
inline bool VarFloatOrMissing(char* var, float* out) {
    if (F(i32, var, 0) == 0) {
        F(i32, var, 0) = 1;
        F(u32, var, 0x10) = 0;
        char* sig = F(char*, var, 0x40);
        if (sig == nullptr) return false;
        sub_140088ca0(F(void*, sig, 8), var);
    }
    *out = F(float, var, 0x10);
    return true;
}

// alpha == want (ordered) on the "alpha" variable of the cancel button.
inline bool CancelAlphaIs(char* self, float want) {
    char* btn = F(char*, self, 0xa78);
    RawString s;
    char al;
    sub_140075c40(&s, GB_GP(const char, 0x140bdeb41), &al);  // "alpha"
    bool ok;
    float v = 0.0f;
    {
        StrGuard g{&s};
        char* var = sub_1405cfad0(btn + 0x78, &s);
        ok = VarFloatOrMissing(var, &v);
        g.armed = false;
    }
    sub_140acf650(&s);
    return ok && v == want;
}

inline i32 InputCheckFail(const char* what) {
    sub_1405c0d60(GB_GP(const char, 0x140bdeae6), what);  // "Connect input check: %s"
    return -1;
}

}  // namespace

namespace gt::ui {

// 0x1401556d0: Connect dialog input fixture (console drag / persistence /
// cancel button dim/activation/cleanup), one step per call.
i32 ConnectInputCheckStep(char* self) {
    bool skip_wait = false;
    if (F(i32, self, 0x1540) == 0) {
        if (sub_1401240c0() - F(u32, self, 0x1530) <= 0x257) return 0;
        if (F(i32, self, 0x1540) == 0) {
            if (ChatDequeSize(self) != 1) {
                sub_1405c0d60(GB_GP(const char, 0x140bdeaa8));
                return -1;
            }
            RawString c0, s0;
            char al;
            sub_140075c40(&c0, GB_GP(const char, 0x140bde949), &al);
            bool eq;
            {
                StrGuard g0{&c0};
                sub_1405c3a10(&s0, &c0);
                StrGuard g1{&s0};
                if (ChatDequeSize(self) == 0)
                    sub_140b99ad0(GB_GP(const char, 0x140bde620), 0ull, 0ull);
                RawString row;
                ChatRowStripped(self, 0, &row);
                StrGuard g2{&row};
                eq = sub_140089620(&row, &s0);
                g2.armed = false;
                g1.armed = false;
                g0.armed = false;
                sub_140acf650(&row);
            }
            sub_140acf650(&s0);
            sub_140acf650(&c0);
            if (!eq) {
                sub_1405c0d60(GB_GP(const char, 0x140bdeaa8));
                return -1;
            }
            skip_wait = F(i32, self, 0x1540) == 0;
        }
    }
    if (!skip_wait) {
        if (sub_1401240c0() - F(u32, self, 0x153c) <= 0x63) return 0;
    }
    F(u32, self, 0x153c) = sub_1401240c0();
    i32 st = F(i32, self, 0x1540);
    if (st <= 5) {
        Vec2 sz;
        sub_1405fa930(&sz, F(void*, self, 0xa90));
        float hx = sz.x * 0.5f;
        float hy = sz.y * 0.5f;
        u32 al = sub_1405f3040(F(void*, self, 0xa90));
        Vec2 sz2, off, pos;
        sub_1405fa930(&sz2, F(void*, self, 0xa90));
        sub_1405c0e40(&off, &sz2, al);
        sub_1405faaa0(&pos, F(void*, self, 0xa90));
        st = F(i32, self, 0x1540);
        Vec2 v{(pos.x - off.x) + hx, (pos.y - off.y) + hy};
        Vec2 a;
        if (st == 0) {
            Vec2 w{v.x + 0.0f, v.y + 60.0f};
            sub_1405faaa0(&a, F(void*, self, 0xa90));
            F(float, self, 0x32b4) = a.y;
            a = w;
            sub_1400f8fa0(3, &a);
            st = F(i32, self, 0x1540);
        }
        if (st == 1) {
            sub_1405faaa0(&a, F(void*, self, 0xa90));
            if (!(a.y == F(float, self, 0x32b4)))
                return InputCheckFail(GB_GP(const char, 0x140bdead4));  // idle console drag
            a = v;
            sub_1400fed50(&a);
            st = F(i32, self, 0x1540);
        }
        if (st == 2) {
            a = Vec2{v.x + 0.0f, v.y + 60.0f};
            sub_1400f8fa0(2, &a);
            st = F(i32, self, 0x1540);
        }
        if (st == 3) {
            float lim = static_cast<float>(ScreenH()) * 0.6f;
            float y = 60.0f + F(float, self, 0x32b4);
            float t = (lim < y) ? lim : y;
            F(float, self, 0x32b4) = t;
            sub_1405faaa0(&a, F(void*, self, 0xa90));
            float d = __builtin_fabsf(a.y - F(float, self, 0x32b4));
            if (d > 0.1f) return InputCheckFail(GB_GP(const char, 0x140bdeafe));  // held drag
            a = v;
            sub_1400fecc0(&a);
            st = F(i32, self, 0x1540);
        }
        if (st == 4) {
            void* db = F(void*, self, 0xa30);
            RawString s;
            char alc;
            sub_140075c40(&s, GB_GP(const char, 0x140bde5c0), &alc);  // "defaultLogHeight"
            float h;
            {
                StrGuard g{&s};
                char* var = sub_1405cfad0(db, &s);
                if (!VarFloatOrMissing(var, &h)) h = 0.0f;
                g.armed = false;
            }
            float cur = F(float, self, 0x32b4);
            sub_140acf650(&s);
            if (!(cur == h))
                return InputCheckFail(GB_GP(const char, 0x140bdeb10));  // height persistence
            a = Vec2{v.x + 0.0f, v.y + 60.0f};
            sub_1400f8fa0(3, &a);
            st = F(i32, self, 0x1540);
        }
        if (st == 5) {
            sub_1405faaa0(&a, F(void*, self, 0xa90));
            if (!(a.y == F(float, self, 0x32b4)))
                return InputCheckFail(GB_GP(const char, 0x140bdeb2b));  // released console drag
            st = F(i32, self, 0x1540);
        }
        F(i32, self, 0x1540) = st + 1;
        return 0;
    }
    if (st > 12) {
        if (F(void*, self, 0xa38) == nullptr) {
            sub_140305160(GB_GP(const char, 0x140bdeb80));
            return 1;
        }
        return 0;
    }
    Vec2 sz, pos;
    sub_1405fa930(&sz, F(void*, self, 0xa78));
    float hx = sz.x * 0.5f;
    float hy = sz.y * 0.5f;
    sub_1405faaa0(&pos, F(void*, self, 0xa78));
    st = F(i32, self, 0x1540);
    Vec2 v{hx + pos.x, hy + pos.y};
    Vec2 a;
    if (st == 6) {
        a = v;
        sub_1400f8fa0(3, &a);
        st = F(i32, self, 0x1540);
    }
    if (st == 7) {
        if (!CancelAlphaIs(self, 1.0f)) return InputCheckFail(GB_GP(const char, 0x140bdeb47));
        a = v;
        sub_1400fed50(&a);
        st = F(i32, self, 0x1540);
    }
    if (st == 8) {
        if (F(u8, self, 0x32a2) != 0 || !CancelAlphaIs(self, 0.5f))
            return InputCheckFail(GB_GP(const char, 0x140bdeb50));  // press activation
        u64 far = 0xc61c4000c61c4000ull;
        std::memcpy(&a, &far, 8);
        sub_1400f8fa0(2, &a);
        st = F(i32, self, 0x1540);
    }
    if (st == 9) {
        u64 far = 0xc61c4000c61c4000ull;
        std::memcpy(&a, &far, 8);
        sub_1400fecc0(&a);
        st = F(i32, self, 0x1540);
    }
    if (st == 10) {
        if (F(u8, self, 0x32a2) != 0 || !CancelAlphaIs(self, 1.0f))
            return InputCheckFail(GB_GP(const char, 0x140bdeb61));  // release-out
        a = v;
        sub_1400fed50(&a);
        st = F(i32, self, 0x1540);
    }
    if (st == 11) {
        a = v;
        sub_1400fecc0(&a);
        st = F(i32, self, 0x1540);
    }
    if (st == 12) {
        if (F(u8, self, 0x32a2) == 0 || F(void*, self, 0xa40) != nullptr)
            return InputCheckFail(GB_GP(const char, 0x140bdeb6d));  // Cancel cleanup
    }
    F(i32, self, 0x1540) = st + 1;
    return 0;
}

}  // namespace gt::ui

GB_HOOK(0x1401556d0, gt::ui::ConnectInputCheckStep)

// ===========================================================================
namespace gt::ui {

// 0x140156750: send "OnFactionDataChanged"(u32 a[0..2], string, u32 a[3]) to
// the local client (net id in the packet header).
// The original inlines vector<u8>::_M_realloc_append for several of the byte
// pushes; PushU8 uses the out-of-line instance of the same routine.
void SendFactionDataChanged(void* self, u32 net_id, const u32* vals, RawString* text) {
    struct Pkt {
        u8 raw[0x38];
        void* self_ptr;
        u64 vec[3];
    } pkt;
    std::memset(pkt.raw, 0, sizeof pkt.raw);
    pkt.self_ptr = &pkt;
    pkt.vec[0] = pkt.vec[1] = pkt.vec[2] = 0;
    pkt.raw[0] = 1;
    VecGuard gv{pkt.vec};
    sub_14073e880(pkt.raw + 4, net_id);
    sub_14073e880(static_cast<char*>(pkt.self_ptr) + 0x14, 0);
    const u8* hdr = GB_GP(const u8, 0x140bdf7ab);
    sub_14009c050(pkt.vec, hdr, hdr + 3);
    {
        RawString fn;
        fn.ptr = fn.buf;
        u64 c = 0x14;
        fn.ptr = sub_140ad2550(&fn, &c, 0);
        fn.cap = c;
        std::memcpy(fn.ptr, "OnFactionDataChanged", 20);
        fn.ptr[c] = 0;
        fn.len = c;
        {
            StrGuard gs{&fn};
            u64 n = c;
            PushU8(pkt.vec, static_cast<u8>(n));
            PushU8(pkt.vec, static_cast<u8>(n >> 8));
            PushU8(pkt.vec, static_cast<u8>(n >> 16));
            PushU8(pkt.vec, static_cast<u8>(n >> 24));
            sub_14016d420(pkt.vec, reinterpret_cast<void*>(pkt.vec[1]), fn.ptr, fn.ptr + fn.len);
            gs.armed = false;
        }
        DisposeInline(&fn);
    }
    for (u32 i = 0; i != 5; ++i) {
        for (;;) {
            PushU8(pkt.vec, static_cast<u8>(i + 1));
            if (i != 3) {
                PushU8(pkt.vec, 9);
                break;
            }
            PushU8(pkt.vec, 2);
            u64 len = text->len;
            PushU8(pkt.vec, static_cast<u8>(len));
            PushU8(pkt.vec, static_cast<u8>(static_cast<u32>(len) >> 8));
            PushU8(pkt.vec, static_cast<u8>(static_cast<u32>(len) >> 16));
            PushU8(pkt.vec, static_cast<u8>(static_cast<u32>(len) >> 24));
            sub_14016d420(pkt.vec, reinterpret_cast<void*>(pkt.vec[1]), text->ptr,
                          text->ptr + text->len);
            i = 4;
        }
        u32 k = (i <= 3) ? i : 3;
        u32 v = vals[k];
        PushU8(pkt.vec, static_cast<u8>(v));
        PushU8(pkt.vec, static_cast<u8>(v >> 8));
        PushU8(pkt.vec, static_cast<u8>(v >> 16));
        PushU8(pkt.vec, static_cast<u8>(v >> 24));
    }
    F(u32, pkt.self_ptr, 0xc) = 8;
    F(u32, pkt.self_ptr, 0x34) = static_cast<u32>(pkt.vec[1] - pkt.vec[0]);
    u64 out[3];
    sub_14073e980(out, &pkt);
    {
        VecGuard go{out};
        sub_14013ac10(self, out);
        go.armed = false;
    }
    if (out[0] != 0) sub_140af1ff0(reinterpret_cast<void*>(out[0]), out[2] - out[0]);
    gv.armed = false;
    if (pkt.vec[0] != 0)
        sub_140af1ff0(reinterpret_cast<void*>(pkt.vec[0]), pkt.vec[2] - pkt.vec[0]);
}

}  // namespace gt::ui

GB_HOOK(0x140156750, gt::ui::SendFactionDataChanged)
