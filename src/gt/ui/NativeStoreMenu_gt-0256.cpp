// Batch gt-0256 (work/batches.json index 255): 0x140396820..0x14039b1c2,
// menus / HUD / GUI components.  Mostly the native store menu ("Buy"/"Back"
// buttons, gemCost / description / displayName item fields, "OnButtonSelected"
// signals2 slots bound to 0x1403980b0, store_buttons.rttex overlay, scroll
// bounds) plus a few std::function lambda managers/invokers of
// gt::VerifySDKConstructedAvatar (typeinfo at 0x140c366e0 / 0x140c366d0) and
// the App singleton getter.
//
// Translated from the objdump of out/base.exe (chunk 14038f8a0.asm); Hex-Rays
// was used only as a hint (it drops float arguments of 0x14079a370,
// 0x14079a5d0, 0x1408f7xxx and renders the store-button loop badly).
//
// Raw layouts (opaque objects, reached with GB_FIELD):
//   store menu `self`:
//     +0x000 boost weak_ptr to self (px, pn; pn weak count at +0xc)
//     +0x010 std::function<std::string(std::string const&)> resolve path (invoker +0x28)
//     +0x0b0 std::function<void(std::string const&)> error sink (manager +0xc0, invoker +0xc8)
//     +0x0d0 std::function<Opts()> (manager +0xe0, invoker +0xe8), 12-byte result
//     +0x0f0 std::function<bool()> gate (manager +0x100, invoker +0x108)
//     +0x170 root entity   +0x178 / +0x180 alt root / search root   +0x188 text entity
//     +0x190 u64            +0x1a8 u64 bound into button lambdas
//     +0x1bc u8 enabled     +0x1bd u8 dirty   +0x1c0 scroller   +0x1c8 ptr (+8 compared to +0x190)
//     +0x1d8 i32 touch id   +0x1e0 u64 time threshold (s)
//     +0x210.. theme block (+0x210 u8, +0x260 u8, +0x261 u8, +0x26c u32 rgba, +0x270 u32)
//     +0x2a0 u32 tick base  +0x2a4 u32 delay
//     +0x2b8 scroll entity  +0x2c0 list root  +0x2c8 description text entity
//     +0x2d0 std::string selected name
//     +0x310 vector<Entry 0xc0>   +0x3a8 vector<Elem 0x70> pending
//     +0x389 u8  +0x3c0 u8
//   Entry (0xc0, copy-ctor 0x140396bd0, dtor 0x140003fa0): strings +0x00 +0x20
//     +0x40 +0x60 +0x98, u64 +0x80, u32 +0x88 (gemCost), +0x8c u64, +0x94 u32, u32 +0xb8
//   Elem (0x70): i32 +0x00, strings +0x08 +0x28 +0x48, i32 +0x68
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                    // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                            // operator delete(p, n)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                                              // string::_M_dispose
void sub_1400883a0(void* str, const char* src, std::uint64_t len);          // string::_M_construct<true>
void sub_140ad2440(void* dst, const void* src);                             // string::_M_assign
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                                      // string::_M_replace
void sub_140075c40(void* str, const char* s, void* alloc);                  // string(const char*)
void sub_140085a30(void* out, const char* lhs, const void* rhs);            // operator+(const char*, string)
[[noreturn]] void sub_140b99cb0();                                          // __throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);                          // __throw_length_error
std::int64_t sub_140acb700();                                               // clock now (ns)

// original code
char* sub_140008d50();                                     // App singleton
std::uint32_t sub_1400eeb70();                             // GetTick
void* sub_1400eeb20(void* var);                            // Variant::GetEntity
float* sub_140001db0(void* var);                           // Variant::GetVector2
void sub_140088ca0(void* sig, void* var);                  // variant changed signal
void* sub_1405cfad0(void* vars, void* key);                // VariantDB::GetVar
char* sub_1405cff00(void* vars, void* key);                // VariantDB::GetFunction
void sub_140627e00(void* var, const void* str);            // Variant::Set(string)
void* sub_1405e9310(void* ent, void* name);                // GetEntityByNameRecursively
char* sub_1405e98f0(void* ent, void* name);                // GetComponentByName
void sub_1405fa930(void* out_vec2, void* ent);             // size2d
void sub_1405faaa0(void* out_vec2, void* ent);             // pos2d
void sub_1405fac10(void* out_vec2, void* ent);
void sub_1405face0(void* ent, void* vec2);
void sub_1405f5300(void* ent, void* vec2);
void sub_1405f30f0(void* ent, void* text);
std::int32_t sub_1405bf190();
void sub_1405f3ae0(void* ent, int a, int b, int c, int d);
void sub_1405f3f70(void* ent, int a, int b);
void sub_1405ee3e0(void* ent, int a, int b, int c);
void sub_1405f2f00(void* ent);
char* sub_1405d58c0(void* rm, void* name, int flag);
void* sub_1405f0c40(void* parent, const char* name, std::uint64_t len, void* path, float x, float y,
                    int flag);
void* sub_1405f10d0(void* parent, void* name, const char* path, std::uint64_t len, float x, float y);
void sub_1405f4700(void* ent, void* v);
void sub_1405ea280(void* ent, std::uint32_t a, std::uint32_t b);
void sub_1405f5e80(void* ent, void* v);
void sub_1405f5c50(void* ent, void* v, int a, int b);
void sub_1405f2e60(void* ent, int a);
void sub_14079a370(void* out_str, float value);           // money text
void* sub_1405f63c0(void* parent, const char* name, std::uint64_t len, float x, float y, void* text);
void sub_1405ec030(void* ent, void* fn_name, void* var, void* arg_name);
void sub_1400ab140(void* fn, void* dst_fn);               // boost::function assign
void sub_14008b3b0(void* out_conn, void* sig, void* slot); // signal connect
void sub_140001ae0(void* counted);                        // sp_counted_base::weak_release
void sub_1400040b0(void* slot);                           // slot destructor
void sub_140088600(void* slot, void* variant);            // tracked-object push_back
void sub_140088570(void* variant);                        // tracked variant destructor
void sub_1400014a0(void* counted);                        // default sp_counted_base::destroy
void sub_140003fa0(void* entry);                          // Entry destructor
std::uint32_t sub_140396bd0(void* dst, const void* src);  // Entry copy-ctor (this batch)
void sub_140396960(void* ent, const char* path);          // (this batch)
void sub_140396de0(void* self, void* ent);                // (this batch)
void sub_140397cf0(void* self, void* entry, void* ent);   // (this batch)
std::uint32_t sub_1403968a0(void* self);                  // (this batch)
std::uint32_t sub_140398a50(void* self);                  // (this batch)
void sub_1403980b0(void* self, void* var);                // (this batch)
void* sub_14078f390(void* out, void* obj);
std::int32_t rand();
void sub_140695b60(void* out_vec, void* entry, int flag);
char* sub_1403a44c0(void* b, void* e, void* dst);         // uninitialized_copy<Elem>
void sub_1400ab650(void* elem);                           // Elem destructor
void sub_1400826c0(void* vec);                            // vector<Elem> destructor
void sub_140696120(void* out_vec, void* a2, void* entry, void* name, void* opts, void* fn);
void sub_1403a1090(void* vec, void* elem);                // vector<Elem>::push_back
bool sub_14039fea0(void* dst, const void* src, int op);   // std::function manager
void sub_14039ff90();                                     // its invoker
void sub_1408f72a0(void* s, std::int64_t t);
std::uint8_t sub_1408f7f60(void* s, double x, double y, std::int64_t t);
void sub_1408f7c40(void* s, double x, double y, std::int64_t t);
void sub_1408f79a0(void* s, double x, double y, std::int64_t t);
double sub_1408f2a30(void* s);
void sub_1408ed0d0(void* out, void* s);
void sub_1400111d0(void* app);                            // App ctor
void sub_14079a5d0(void* out_layout, int w, int h, float a);
void sub_1405ea620(void* ent, void* name);                // Entity ctor
void sub_140ae6730(void* node, void* head);               // list hook
void* sub_1405f7e30(void* parent, void* name, float x, float y, void* size, void* text);
void sub_1403a5250(void* ent);
void sub_1405f2ba0(std::int32_t* font, float* scale, float a);
void sub_1405f2600(void* ent, std::int32_t font, float scale);
void* sub_1405f7010(void* parent, void* pos, void* size, std::uint32_t color);
void sub_1405e9a20(void* parent, void* child);
void sub_14028bb80(void* ent, std::uint32_t a, std::uint32_t b, void* theme);
void sub_14028b470(void* ent);
char* sub_1405f6de0(void* parent, void* rect, std::uint32_t color);
void sub_1406160c0(void* comp);
void sub_1406026b0(void* comp);
void sub_1405e92c0(void* ent, void* comp);
void sub_1405f47c0(void* ent);
void* sub_1405f7ba0(void* ent, void* name, float x, float y, const char* text, std::uint64_t len);
void* sub_14062d8d0(std::uint32_t font, void* fonts);
void sub_1405c8140(void* out_vec2, void* font, void* text, float scale);
void sub_1405eee10(void* ent, void* v, int a, int b, int c);
void sub_14028c420(void* ent, void* theme, int flag);
}

namespace gt::ui {

namespace {

using gt::enet::RawString;

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

inline void DisposeInline(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Inline dispose on the normal path, out-of-line _M_dispose on unwinding
// (matches the landing pads of the original).
struct StrGuard {
    RawString* s;
    bool armed;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
    void Release() {
        armed = false;
        DisposeInline(s);
    }
};

// String literal stored into the SSO buffer (n <= 15).
inline void SetLocal(RawString* s, const char* lit, std::uint64_t n) {
    s->p = s->buf;
    for (std::uint64_t i = 0; i < n; ++i) s->buf[i] = lit[i];
    s->buf[n] = 0;
    s->n = n;
}

// String literal stored into a freshly created heap buffer (n > 15).
inline void SetHeap(RawString* s, const char* lit, std::uint64_t n) {
    std::uint64_t cap = n;
    s->p = s->buf;
    s->p = sub_140ad2550(s, &cap, 0);
    s->cap = cap;
    std::memcpy(s->p, lit, n);
    std::uint64_t len = cap;
    s->p[len] = 0;
    s->n = len;
}

inline void FireVar(char* var) {
    void* sig = F<void*>(var, 0x40);
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
}

inline std::int32_t CvttSs2Si(float f) { return _mm_cvtt_ss2si(_mm_set_ss(f)); }

// boost::function destructor of a stack temporary (op 2 == destroy).
inline void BoostFnDestroy(std::uint64_t vt, void* storage) {
    if (vt != 0 && (vt & 1) == 0) {
        using Mgr = void (*)(void*, void*, int);
        Mgr m = *reinterpret_cast<Mgr*>(vt & ~1ull);
        if (m != nullptr) m(storage, storage, 2);
    }
}

inline void ElemDestroyInline(char* e) {
    DisposeInline(&F<RawString>(e, 0x48));
    DisposeInline(&F<RawString>(e, 0x28));
    DisposeInline(&F<RawString>(e, 0x08));
}

struct RawVec {
    char* b;
    char* e;
    char* c;
};

// Elem (0x70) move-construct into raw storage, source left empty.
inline void MoveStr(RawString* d, RawString* s) {
    d->p = d->buf;
    if (s->p != s->buf) {
        d->p = s->p;
        d->cap = s->cap;
    } else {
        std::memcpy(d->buf, s->buf, 16);  // SSO bytes (original copies n+1 inline)
    }
    d->n = s->n;
    s->p = s->buf;
    s->buf[0] = 0;
    s->n = 0;
}

constexpr std::uint64_t kElem = 0x70;
constexpr std::uint64_t kEntry = 0xc0;

// Entry init used by the Buy/Back helpers and 0x1403980b0.
inline void EntryInitEmpty(char* it) {
    for (std::uintptr_t off : {0x00u, 0x20u, 0x40u, 0x60u, 0x98u}) {
        RawString* s = &F<RawString>(it, off);
        s->p = s->buf;
        s->n = 0;
        s->buf[0] = 0;
    }
    F<std::uint64_t>(it, 0x80) = 0;
    F<std::uint64_t>(it, 0x88) = 0;
    F<std::uint64_t>(it, 0x90) = 0x1397faaffull;
    F<std::uint32_t>(it, 0xb8) = 1;
}

inline void EntryDestroyInline(char* it) {
    DisposeInline(&F<RawString>(it, 0x98));
    DisposeInline(&F<RawString>(it, 0x60));
    DisposeInline(&F<RawString>(it, 0x40));
    DisposeInline(&F<RawString>(it, 0x20));
    DisposeInline(&F<RawString>(it, 0x00));
}

inline bool NameEquals(const char* entry, const char* name, std::uint64_t len) {
    if (F<std::uint64_t>(entry, 0x8) != len) return false;
    return len == 0 || std::memcmp(F<const char*>(entry, 0), name, len) == 0;
}

}  // namespace

// 0x140396820: returns 0.
std::uint64_t sub_140396820() { return 0; }

// 0x140396830: std::function manager of VerifySDKConstructedAvatar lambda #4.
std::uint64_t sub_140396830(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140c366e0);
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

// 0x140396860: returns the pointer stored at 0x140d050c0.
void* sub_140396860() { return GB_G(void*, 0x140d050c0); }

// 0x140396870: std::function manager of VerifySDKConstructedAvatar lambda #5.
std::uint64_t sub_140396870(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140c366d0);
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

// 0x1403968a0: interaction gate (tick delay, enabled byte, optional predicate).
std::uint32_t sub_1403968a0(void* self) {
    char* app1 = sub_140008d50();
    char* app2 = sub_140008d50();
    std::uint32_t tick;
    if (F<std::uint8_t>(app2, 0x1e4) != 0)
        tick = F<std::uint32_t>(app1, 0x1cc);
    else
        tick = F<std::uint32_t>(app1, 0x1d4);
    if (tick - F<std::uint32_t>(self, 0x2a0) < F<std::uint32_t>(self, 0x2a4)) return 0;
    std::uint8_t en = F<std::uint8_t>(self, 0x1bc);
    if (en == 0 || F<void*>(self, 0x100) == nullptr) return en;
    using Pred = bool (*)(void*);
    return F<Pred>(self, 0x108)(static_cast<char*>(self) + 0xf0);
}

// 0x140396920: std::function invoker forwarding to 0x14078f390(out, captured).
void* sub_140396920(void** functor, void* out) { return sub_14078f390(out, *functor); }

// 0x140396930: std::function<int(unsigned)> invoker: rand() % n (0 -> 0).
std::uint32_t sub_140396930(void* /*functor*/, const std::uint32_t* n) {
    std::uint32_t v = *n;
    if (v == 0) return v;
    std::int32_t r = rand();
    return static_cast<std::uint32_t>(r % static_cast<std::int32_t>(v));
}

// 0x140396960: RectRender component: bmpBorderFileName = path, borderColor.
void sub_140396960_impl(void* ent, const char* path) {
    RawString s;
    SetLocal(&s, "RectRender", 10);
    char* comp;
    {
        StrGuard g{&s, true};
        comp = sub_1405e98f0(ent, &s);
        g.Release();
    }
    char* vars = comp + 0x40;
    RawString key;
    SetHeap(&key, "bmpBorderFileName", 17);
    {
        StrGuard gk{&key, true};
        void* var = sub_1405cfad0(vars, &key);
        RawString t;
        t.p = t.buf;
        std::uint64_t len = std::strlen(path);
        std::uint64_t n = len;
        if (len > 0xf) {
            t.p = sub_140ad2550(&t, &len, 0);
            t.cap = len;
            std::memcpy(t.p, path, n);
        } else if (len == 1) {
            t.buf[0] = path[0];
        } else if (len != 0) {
            std::memcpy(t.buf, path, n);
        }
        t.p[len] = 0;
        t.n = len;
        StrGuard gt{&t, true};
        sub_140627e00(var, &t);
        gt.Release();
        gk.Release();
    }
    SetLocal(&s, "borderColor", 11);
    StrGuard g2{&s, true};
    char* var = static_cast<char*>(sub_1405cfad0(vars, &s));
    void* sig = F<void*>(var, 0x40);
    F<std::int32_t>(var, 0) = 5;
    F<std::uint32_t>(var, 0x10) = 0xccb887ffu;
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
    g2.Release();
}

namespace {
// Copy of a std::string inline construct (len+1 bytes copied, 1 byte when empty).
inline void CopyStrInline(RawString* d, const RawString* s) {
    std::uint64_t len = s->n;
    d->p = d->buf;
    const char* src = s->p;
    if (len > 0xf) {
        d->p = sub_140ad2550(d, &len, 0);
        d->cap = len;
    }
    if (len == 0)
        d->p[0] = src[0];
    else
        std::memcpy(d->p, src, len + 1);
    d->n = len;
}
}  // namespace

// 0x140396bd0: Entry copy constructor.
std::uint32_t sub_140396bd0_impl(char* dst, const char* src) {
    CopyStrInline(&F<RawString>(dst, 0x00), &F<RawString>(src, 0x00));
    StrGuard g0{&F<RawString>(dst, 0x00), true};
    CopyStrInline(&F<RawString>(dst, 0x20), &F<RawString>(src, 0x20));
    StrGuard g1{&F<RawString>(dst, 0x20), true};
    F<char*>(dst, 0x40) = dst + 0x50;
    sub_1400883a0(dst + 0x40, F<const char*>(src, 0x40), F<std::uint64_t>(src, 0x48));
    StrGuard g2{&F<RawString>(dst, 0x40), true};
    F<char*>(dst, 0x60) = dst + 0x70;
    sub_1400883a0(dst + 0x60, F<const char*>(src, 0x60), F<std::uint64_t>(src, 0x68));
    StrGuard g3{&F<RawString>(dst, 0x60), true};
    F<std::uint64_t>(dst, 0x80) = F<std::uint64_t>(src, 0x80);
    F<std::uint64_t>(dst, 0x88) = F<std::uint64_t>(src, 0x88);
    F<std::uint64_t>(dst, 0x90) = F<std::uint64_t>(src, 0x90);
    F<char*>(dst, 0x98) = dst + 0xa8;
    sub_1400883a0(dst + 0x98, F<const char*>(src, 0x98), F<std::uint64_t>(src, 0xa0));
    g3.armed = g2.armed = g1.armed = g0.armed = false;
    std::uint32_t r = F<std::uint32_t>(src, 0xb8);
    F<std::uint32_t>(dst, 0xb8) = r;
    return r;
}

// 0x140396de0: select a store item: rename old overlay, add store_buttons overlay.
void sub_140396de0_impl(char* self, char* ent) {
    void* parent = F<void*>(ent, 0xd0);
    RawString s;
    SetLocal(&s, "SelectedOverlay", 15);
    void* ov = sub_1405e9310(parent, &s);
    if (ov != nullptr) {
        SetLocal(&s, "OldCrap", 7);
        {
            StrGuard g{&s, true};
            sub_140ad2440(static_cast<char*>(ov) + 0x28, &s);
            g.Release();
        }
        std::int32_t t = sub_1405bf190();
        sub_1405f3ae0(ov, 1, 0x190, 0, t);
        sub_1405f3f70(ov, 400, t);
    }
    float size[2], pos[2];
    sub_1405fa930(size, ent);
    float sy = size[1];
    float sx = size[0];
    sub_1405faaa0(pos, ent);
    float py = pos[1];
    float px = pos[0];
    SetHeap(&s, "interface/large/store_buttons.rttex", 35);
    RawString res;
    {
        StrGuard g{&s, true};
        if (F<void*>(self, 0x20) == nullptr) sub_140b99cb0();
        using Inv = void (*)(void*, void*, void*);
        F<Inv>(self, 0x28)(&res, self + 0x10, &s);
        g.Release();
    }
    StrGuard gres{&res, true};
    const float half = GB_G(float, 0x140c36780);
    sy = sy * half;
    sx = sx * half;
    py = py + sy;
    sx = sx + px;
    char* app = sub_140008d50();
    char* surf = sub_1405d58c0(app + 0x810, &res, 0);
    std::int32_t w = F<std::int32_t>(surf, 0x24);
    F<std::int32_t>(surf, 0x74) = w / 256;
    F<std::int32_t>(surf, 0x78) = w / 128;
    F<std::uint64_t>(surf, 0x7c) = 0x4300000043800000ull;
    RawString copy;
    copy.p = copy.buf;
    sub_1400883a0(&copy, res.p, res.n);
    void* sel;
    {
        StrGuard gc{&copy, true};
        SetLocal(&s, "SelectedOverlay", 15);
        StrGuard gs{&s, true};
        sel = sub_1405f0c40(parent, s.p, 15, &copy, sx, py, 1);
        gs.Release();
        gc.Release();
    }
    sub_1405f2f00(sel);
    float v[2];
    sub_1405fac10(v, ent);
    sub_1405face0(sel, v);
    std::int32_t t = sub_1405bf190();
    sub_1405ee3e0(sel, 300, 0, t);
    SetLocal(&s, "description", 11);
    {
        StrGuard g{&s, true};
        char* var = static_cast<char*>(sub_1405cfad0(ent + 0x78, &s));
        char* text = var + 0x20;
        void* e1 = F<void*>(self, 0x2c8);
        if (e1 != nullptr) sub_1405f30f0(e1, text);
        void* e2 = F<void*>(self, 0x188);
        if (e2 != nullptr) sub_1405f30f0(e2, text);
        g.Release();
    }
    gres.Release();
}

// 0x1403972b0: append the selected entry's elements to the pending vector.
void sub_1403972b0(char* self) {
    char* it = F<char*>(self, 0x310);
    char* end = F<char*>(self, 0x318);
    if (it == end) return;
    std::uint64_t len = F<std::uint64_t>(self, 0x2d8);
    const char* name = F<const char*>(self, 0x2d0);
    while (!NameEquals(it, name, len)) {
        it += kEntry;
        if (end == it) return;
    }
    RawVec v;
    sub_140695b60(&v, it, 1);
    char* vb = v.b;
    char* ve = v.e;
    if (vb != ve) {
        try {
            RawVec& dst = F<RawVec>(self, 0x3a8);
            char* fin = dst.e;
            std::uint64_t nbytes = static_cast<std::uint64_t>(ve - vb);
            if (static_cast<std::uint64_t>(dst.c - fin) >= nbytes) {
                sub_1403a44c0(vb, ve, fin);
                dst.e += nbytes;
            } else {
                char* start = dst.b;
                constexpr std::uint64_t kInv7 = 0x6db6db6db6db6db7ull;
                constexpr std::uint64_t kMax = 0x124924924924924ull;
                std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::int64_t>(nbytes) >> 4) * kInv7;
                std::uint64_t size =
                    static_cast<std::uint64_t>(static_cast<std::int64_t>(fin - start) >> 4) * kInv7;
                if (kMax - size < n) sub_140b99a30(GB_GP(const char, 0x140c35fc0));
                std::uint64_t grow = n < size ? size : n;
                std::uint64_t newlen = grow + size;
                std::uint64_t newcap = newlen <= kMax ? newlen : kMax;
                char* ns = nullptr;
                if (newlen != 0) ns = static_cast<char*>(sub_140af2030(newcap * kElem));
                char* nf;
                char* moved = ns;
                try {
                    if (fin == start) {
                        nf = sub_1403a44c0(vb, ve, ns);
                    } else {
                        char* src = start;
                        for (;;) {
                            F<std::int32_t>(moved, 0) = F<std::int32_t>(src, 0);
                            MoveStr(&F<RawString>(moved, 0x08), &F<RawString>(src, 0x08));
                            MoveStr(&F<RawString>(moved, 0x28), &F<RawString>(src, 0x28));
                            MoveStr(&F<RawString>(moved, 0x48), &F<RawString>(src, 0x48));
                            F<std::int32_t>(moved, 0x68) = F<std::int32_t>(src, 0x68);
                            moved += kElem;
                            if (fin == src + kElem) break;
                            src += kElem;
                        }
                        nf = sub_1403a44c0(vb, ve, moved);
                        for (char* p = start; p != fin; p += kElem) ElemDestroyInline(p);
                    }
                } catch (...) {
                    for (char* p = ns; p != moved; p += kElem) sub_1400ab650(p);
                    if (ns != nullptr) sub_140af1ff0(ns, newcap * kElem);
                    throw;
                }
                if (start != nullptr)
                    sub_140af1ff0(start, static_cast<std::uint64_t>(dst.c - start));
                dst.b = ns;
                dst.e = nf;
                dst.c = ns + newcap * kElem;
            }
        } catch (...) {
            sub_1400826c0(&v);
            throw;
        }
        for (char* p = vb; p != ve; p += kElem) ElemDestroyInline(p);
    }
    if (vb != nullptr) sub_140af1ff0(vb, static_cast<std::uint64_t>(v.c - vb));
}

// 0x140397b80: take the pending vector (+0x3a8) into *out; returns 1 when non-empty.
std::uint64_t sub_140397b80(char* self, RawVec* out) {
    RawVec& pend = F<RawVec>(self, 0x3a8);
    char* nb = pend.b;
    char* ne = pend.e;
    if (nb == ne) return 0;
    char* ob = out->b;
    char* oe = out->e;
    out->b = nb;
    out->e = ne;
    char* oc = out->c;
    out->c = pend.c;
    pend.c = nullptr;
    pend.b = nullptr;
    pend.e = nullptr;
    for (char* p = ob; p != oe; p += kElem) ElemDestroyInline(p);
    if (ob != nullptr) sub_140af1ff0(ob, static_cast<std::uint64_t>(oc - ob));
    char* b = pend.b;
    char* e = pend.e;
    if (b != e) {
        for (char* p = b; p != e; p += kElem) ElemDestroyInline(p);
        pend.e = b;
    }
    F<std::uint8_t>(self, 0x1bd) = 0;
    return 1;
}

// 0x140397cf0: activate a store entry: query the actions and apply them.
void sub_140397cf0_impl(char* self, char* entry_arg, char* ent) {
    bool skip_checks = F<void*>(self, 0x178) == nullptr && F<void*>(self, 0x1c0) == nullptr;
    if (!skip_checks) {
        std::uint32_t t = sub_1400eeb70();
        if (t - F<std::uint32_t>(self, 0x2a0) < F<std::uint32_t>(self, 0x2a4)) return;
        if (F<std::uint8_t>(self, 0x1bc) == 0) return;
        if (F<void*>(self, 0x100) != nullptr) {
            using Pred = bool (*)(void*);
            if (!F<Pred>(self, 0x108)(self + 0xf0)) return;
        }
        if (F<char*>(self, 0x3b0) != F<char*>(self, 0x3a8)) return;
    }
    alignas(4) std::uint8_t opts[12] = {};
    if (F<void*>(self, 0xe0) == nullptr) {
        opts[2] = 0;
        F<std::uint16_t>(opts, 0) = 0;
        F<std::int32_t>(opts, 4) = 2;
        opts[8] = 0;
    } else {
        using Inv = void (*)(void*, void*);
        F<Inv>(self, 0xe8)(opts, self + 0xd0);
    }
    gt::enet::RawStdFunction fn;
    fn.storage[0] = 0;
    fn.storage[1] = 0;
    fn.manager = &sub_14039fea0;
    fn.invoker = reinterpret_cast<void*>(&sub_14039ff90);
    char* found = nullptr;
    {
        char* it = F<char*>(self, 0x310);
        char* end = F<char*>(self, 0x318);
        if (it != end) {
            std::uint64_t len = F<std::uint64_t>(self, 0x2d8);
            const char* name = F<const char*>(self, 0x2d0);
            for (; it != end; it += kEntry) {
                if (NameEquals(it, name, len)) {
                    found = it;
                    break;
                }
            }
        }
    }
    RawVec v;
    try {
        sub_140696120(&v, entry_arg, found, self + 0x2d0, opts, &fn);
    } catch (...) {
        if (fn.manager != nullptr) fn.manager(&fn, &fn, 3);
        throw;
    }
    if (fn.manager != nullptr) fn.manager(&fn, &fn, 3);
    char* vb = v.b;
    char* ve = v.e;
    if (ve == vb) {
        if (vb != nullptr) sub_140af1ff0(vb, static_cast<std::uint64_t>(v.c - vb));
        return;
    }
    try {
        char* pending = self + 0x3a8;
        for (char* e = vb; e != ve; e += kElem) {
            if (F<std::int32_t>(e, 0) == 1) {
                if (ent != nullptr) {
                    sub_140396de0(self, ent);
                } else {
                    char* text = entry_arg + 0x60;
                    void* e1 = F<void*>(self, 0x2c8);
                    if (e1 != nullptr) sub_1405f30f0(e1, text);
                    void* e2 = F<void*>(self, 0x188);
                    if (e2 != nullptr) sub_1405f30f0(e2, text);
                }
            } else {
                sub_1403a1090(pending, e);
                if (F<void*>(self, 0x178) != nullptr || F<void*>(self, 0x1c0) != nullptr)
                    F<std::uint8_t>(self, 0x1bd) = 1;
            }
        }
    } catch (...) {
        sub_1400826c0(&v);
        throw;
    }
    for (char* e = vb; e != ve; e += kElem) ElemDestroyInline(e);
    if (vb != nullptr) sub_140af1ff0(vb, static_cast<std::uint64_t>(v.c - vb));
}

// 0x1403980b0: "OnButtonSelected" handler of a store list button.
void sub_1403980b0_impl(char* self, char* var) {
    if (F<void*>(self, 0x170) == nullptr || F<std::uint8_t>(self, 0x3c0) != 0 ||
        F<void*>(self, 0x178) != nullptr)
        return;
    std::uint32_t t = sub_1400eeb70();
    if (t - F<std::uint32_t>(self, 0x2a0) < F<std::uint32_t>(self, 0x2a4)) return;
    char* ent = static_cast<char*>(sub_1400eeb20(var + 0x48));
    if (ent == nullptr) return;
    alignas(16) char it[kEntry];
    EntryInitEmpty(it);
    RawString name;
    name.p = name.buf;
    try {
        sub_1400883a0(&name, F<const char*>(ent, 0x28), F<std::uint64_t>(ent, 0x30));
        try {
            sub_140ad2440(it, &name);
            char* e = F<char*>(self, 0x310);
            char* end = F<char*>(self, 0x318);
            for (; end != e; e += kEntry) {
                if (NameEquals(e, name.p, name.n)) {
                    sub_140ad2440(it, e);
                    sub_140ad2440(it + 0x20, e + 0x20);
                    sub_140ad2440(it + 0x40, e + 0x40);
                    sub_140ad2440(it + 0x60, e + 0x60);
                    F<std::uint64_t>(it, 0x80) = F<std::uint64_t>(e, 0x80);
                    F<std::uint32_t>(it, 0x88) = F<std::uint32_t>(e, 0x88);
                    F<std::uint64_t>(it, 0x8c) = F<std::uint64_t>(e, 0x8c);
                    F<std::uint32_t>(it, 0x94) = F<std::uint32_t>(e, 0x94);
                    sub_140ad2440(it + 0x98, e + 0x98);
                    F<std::uint32_t>(it, 0xb8) = F<std::uint32_t>(e, 0xb8);
                    break;
                }
            }
            sub_140397cf0(self, it, ent);
        } catch (...) {
            sub_140acf650(&name);
            throw;
        }
        sub_140acf650(&name);
    } catch (...) {
        sub_140003fa0(it);
        throw;
    }
    sub_140003fa0(it);
}

// 0x140398400: scroll the list so the entity named `name` is centred.
void sub_140398400(char* self, void* name) {
    void* scroll = F<void*>(self, 0x2b8);
    if (scroll == nullptr) return;
    void* root = F<void*>(self, 0x2c0);
    if (root == nullptr) return;
    void* ent = sub_1405e9310(root, name);
    if (ent == nullptr) return;
    RawString s1, s2;
    SetLocal(&s1, "Scroll", 6);
    float y2, y1;
    {
        StrGuard g1{&s1, true};
        char* comp = sub_1405e98f0(scroll, &s1);
        SetLocal(&s2, "boundsRect", 10);
        StrGuard g2{&s2, true};
        char* var = static_cast<char*>(sub_1405cfad0(comp + 0x40, &s2));
        if (F<std::int32_t>(var, 0) != 0) {
            y2 = F<float>(var, 0x1c);
            y1 = F<float>(var, 0x14);
        } else {
            void* sig = F<void*>(var, 0x40);
            F<std::int32_t>(var, 0) = 8;
            F<std::uint64_t>(var, 0x10) = 0;
            F<std::uint64_t>(var, 0x18) = 0;
            if (sig != nullptr) {
                sub_140088ca0(F<void*>(sig, 8), var);
                y2 = F<float>(var, 0x1c);
                y1 = F<float>(var, 0x14);
            } else {
                y1 = 0.0f;
                y2 = 0.0f;
            }
        }
        g2.Release();
        g1.Release();
    }
    float d = y2 - y1;
    if (!(d > 0.0f)) return;
    float p[2], sz[2], ssz[2];
    sub_1405faaa0(p, ent);
    float py = p[1];
    sub_1405fa930(sz, ent);
    float szy = sz[1];
    sub_1405fa930(ssz, F<void*>(self, 0x2b8));
    void* sc = F<void*>(self, 0x2b8);
    if (sc == nullptr) return;
    const float half = GB_G(float, 0x140c36780);
    float v = szy * half;
    float h = half * ssz[1];
    v = v + py;
    v = v - h;
    v = v / d;
    float r = GB_G(float, 0x140c368c0);  // 1.0f
    if (r > v) r = v > 0.0f ? v : 0.0f;
    float pt[2];
    F<std::uint32_t>(pt, 0) = 0;
    pt[1] = r;
    sub_1405f5300(sc, pt);
}

// 0x140398670: activate list entry number `index` (1-based); returns the enabled byte.
std::uint32_t sub_140398670(char* self, std::uint64_t index) {
    if (F<void*>(self, 0x170) == nullptr) return 0;
    std::uint8_t busy = F<std::uint8_t>(self, 0x3c0);
    if (busy != 0) return 0;
    std::uint32_t t = sub_1400eeb70();
    if (t - F<std::uint32_t>(self, 0x2a0) < F<std::uint32_t>(self, 0x2a4)) return busy;
    std::uint8_t en = F<std::uint8_t>(self, 0x1bc);
    if (en == 0) return en;
    if (F<void*>(self, 0x100) != nullptr) {
        using Pred = bool (*)(void*);
        if (!F<Pred>(self, 0x108)(self + 0xf0)) return busy;
    }
    if (index == 0) return busy;
    char* b = F<char*>(self, 0x310);
    std::uint64_t count = static_cast<std::uint64_t>(static_cast<std::int64_t>(F<char*>(self, 0x318) - b) >> 6) *
                          0xaaaaaaaaaaaaaaabull;
    if (count < index) return busy;
    char* e = b + ((index * 3 - 3) << 6);
    void* root = F<void*>(self, 0x178) != nullptr ? F<void*>(self, 0x180) : F<void*>(self, 0x2c0);
    if (root != nullptr) root = sub_1405e9310(root, e);
    sub_140397cf0(self, e, root);
    return en;
}

namespace {
std::uint32_t BuyBack(char* self, const char* lit, std::uint64_t n) {
    if (F<void*>(self, 0x170) == nullptr) return 0;
    std::uint8_t r = F<std::uint8_t>(self, 0x3c0);
    if (r != 0) return 0;
    std::uint32_t t = sub_1400eeb70();
    if (t - F<std::uint32_t>(self, 0x2a0) < F<std::uint32_t>(self, 0x2a4)) return r;
    r = F<std::uint8_t>(self, 0x1bc);
    if (r == 0) return r;
    if (F<void*>(self, 0x100) != nullptr) {
        using Pred = bool (*)(void*);
        if (!F<Pred>(self, 0x108)(self + 0xf0)) return 0;
    }
    alignas(16) char it[kEntry];
    EntryInitEmpty(it);
    try {
        sub_140acf670(it, 0, 0, lit, n);
        sub_140397cf0(self, it, nullptr);
    } catch (...) {
        sub_140003fa0(it);
        throw;
    }
    EntryDestroyInline(it);
    return r;
}
}  // namespace

// 0x1403987e0: "Buy" action.
std::uint32_t sub_1403987e0(char* self) { return BuyBack(self, GB_GP(const char, 0x140c35fd8), 3); }

// 0x140398a50: "Back" action.
std::uint32_t sub_140398a50_impl(char* self) { return BuyBack(self, GB_GP(const char, 0x140c35fdc), 4); }

// 0x140398cc0: touch/mouse input handler of the store menu.
void sub_140398cc0(char* self, char* var) {
    char* sc = F<char*>(self, 0x1c0);
    if (sc == nullptr) {
        if (F<std::uint8_t>(self, 0x389) != 0) {
            if (F<void*>(self, 0x170) == nullptr) return;
            if (F<std::uint8_t>(self, 0x3c0) != 0) return;
            if (static_cast<std::uint8_t>(sub_1403968a0(self)) == 0) return;
            std::int64_t now = sub_140acb700();
            std::uint64_t secs = static_cast<std::uint64_t>(now / 1000000);
            if (secs < F<std::uint64_t>(self, 0x1e0)) return;
            if (F<std::int32_t>(var, 0) == 0) {
                void* sig = F<void*>(var, 0x40);
                F<std::int32_t>(var, 0) = 1;
                F<std::int32_t>(var, 0x10) = 0;
                if (sig == nullptr) return;
                sub_140088ca0(F<void*>(sig, 8), var);
            }
            if (CvttSs2Si(F<float>(var, 0x10)) != 1) return;
            float* p = sub_140001db0(var + 0x48);
            const std::int32_t* sw = GB_G(std::int32_t*, 0x140d099a0);
            float lim = static_cast<float>(*sw) - GB_G(float, 0x140c36818);
            if (!(p[0] > lim)) return;
            if (!(GB_G(float, 0x140c3681c) > p[1])) return;
            sub_140398a50(self);
            return;
        }
        bool check46 = true;
        if (F<std::int32_t>(var, 0) == 0) {
            void* sig = F<void*>(var, 0x40);
            F<std::int32_t>(var, 0) = 1;
            F<std::int32_t>(var, 0x10) = 0;
            if (sig == nullptr)
                check46 = false;
            else
                sub_140088ca0(F<void*>(sig, 8), var);
        }
        if (check46 && CvttSs2Si(F<float>(var, 0x10)) == 0x2e) return;
        if (F<void*>(self, 0x170) == nullptr) return;
        if (F<std::uint8_t>(self, 0x3c0) != 0) return;
        std::uint32_t t = sub_1400eeb70();
        if (t - F<std::uint32_t>(self, 0x2a0) < F<std::uint32_t>(self, 0x2a4)) return;
        void* target;
        if (F<void*>(self, 0x178) == nullptr) {
            target = F<void*>(self, 0x170);
        } else {
            if (static_cast<std::uint8_t>(sub_1403968a0(self)) == 0) return;
            target = F<void*>(self, 0x178);
            if (target == nullptr) target = F<void*>(self, 0x170);
        }
        RawString arg, fname;
        std::uint8_t alloc1, alloc2;
        sub_140075c40(&arg, GB_GP(const char, 0x140c35fe1), &alloc1);  // "pos2d"
        StrGuard ga{&arg, true};
        sub_140075c40(&fname, GB_GP(const char, 0x140c35fe7), &alloc2);  // "OnInput"
        StrGuard gf{&fname, true};
        sub_1405ec030(target, &fname, var, &arg);
        gf.armed = false;
        sub_140acf650(&fname);
        ga.armed = false;
        sub_140acf650(&arg);
        return;
    }

    bool active = false;
    if (F<void*>(self, 0x170) != nullptr && F<std::uint8_t>(self, 0x3c0) == 0) {
        char* o = F<char*>(self, 0x1c8);
        if (o != nullptr && F<std::uint64_t>(o, 8) == F<std::uint64_t>(self, 0x190)) {
            std::uint8_t ok = static_cast<std::uint8_t>(sub_1403968a0(self));
            sc = F<char*>(self, 0x1c0);
            active = ok != 0;
        }
    }
    if (!active) {
        // Reset: clear the scroller's touch deque and state.
        std::uint64_t q1 = F<std::uint64_t>(sc, 0xb8);
        std::uint64_t q2 = F<std::uint64_t>(sc, 0xc0);
        std::uint64_t fin_node = F<std::uint64_t>(sc, 0xe0);
        F<std::uint64_t>(sc, 0x188) = 0;
        std::uint64_t q3 = F<std::uint64_t>(sc, 0xa8);
        std::uint64_t q4 = F<std::uint64_t>(sc, 0xb0);
        F<std::uint16_t>(sc, 0x1aa) = 0;
        void** stop = reinterpret_cast<void**>(fin_node + 8);
        F<std::uint64_t>(sc, 0x1b0) = 0;
        F<std::uint64_t>(sc, 0x1b8) = 0;
        for (void** n = reinterpret_cast<void**>(q2 + 8); n < stop; ++n) sub_140af1ff0(*n, 0x1f8);
        F<std::uint8_t>(sc, 0x1a9) = 0;
        F<std::uint64_t>(sc, 0xc8) = q3;
        F<std::uint64_t>(sc, 0xd0) = q4;
        F<std::uint64_t>(sc, 0xd8) = q1;
        F<std::uint64_t>(sc, 0xe0) = q2;
        F<std::int32_t>(self, 0x1d8) = -1;
        return;
    }

    std::int32_t type = F<std::int32_t>(var, 0);
    F<std::uint8_t>(sc, 0x1a9) = 1;
    std::int32_t kind;
    float x, y;
    bool check46 = true;
    if (type == 0) {
        void* sig = F<void*>(var, 0x40);
        F<std::int32_t>(var, 0) = 1;
        F<std::int32_t>(var, 0x10) = 0;
        if (sig == nullptr) {
            kind = 0;
            float* p = sub_140001db0(var + 0x48);
            x = p[0];
            y = p[1];
            check46 = false;
        } else {
            sub_140088ca0(F<void*>(sig, 8), var);
        }
    }
    if (check46) {
        kind = CvttSs2Si(F<float>(var, 0x10));
        float* p = sub_140001db0(var + 0x48);
        x = p[0];
        y = p[1];
        if (kind == 0x2e) {
            // Mouse wheel.
            const double dmax = GB_G(double, 0x140c367d0);
            double dx = static_cast<double>(x);
            char* s = F<char*>(self, 0x1c0);
            if (__builtin_fabs(dx) <= dmax) {
                double dy = static_cast<double>(y);
                if (__builtin_fabs(dy) <= dmax) {
                    F<double>(s, 0x158) = dx;
                    F<double>(s, 0x160) = dy;
                }
            }
            float* w = sub_140001db0(var + 0x120);
            double wv = static_cast<double>(-w[0]) / GB_G(double, 0x140c367f0);
            if (!(__builtin_fabs(wv) <= dmax)) return;
            if (F<std::uint8_t>(s, 0x1a9) == 0) return;
            if (F<std::uint8_t>(s, 0x1a8) == 0) return;
            if (GB_G(double, 0x140c367f8) > F<double>(s, 0x138)) return;
            F<std::uint16_t>(s, 0x1aa) = 0;
            F<std::uint64_t>(s, 0x188) = 0;
            F<std::uint64_t>(s, 0x1b0) = 0;
            F<std::uint64_t>(s, 0x1b8) = 0;
            double m = sub_1408f2a30(s);
            double hi = GB_G(double, 0x140c36800);  // 20.0
            double old = F<double>(s, 0x148);
            double c = wv < hi ? wv : hi;
            double lo = GB_G(double, 0x140c36808);  // -20.0
            c = c > lo ? c : lo;
            alignas(16) std::uint8_t buf[0x120];
            sub_1408ed0d0(buf, s);
            double r = c * F<double>(buf, 0x18);
            r = r * GB_G(double, 0x140c36810);  // 0.6
            r = r + old;
            r = r < m ? r : m;
            r = r > 0.0 ? r : 0.0;
            F<double>(s, 0x148) = r;
            return;
        }
    }

    std::uint32_t id;
    std::uint64_t slot_off;
    if (F<std::int32_t>(var, 0x90) == 0) {
        void* sig = F<void*>(var, 0xd0);
        F<std::int32_t>(var, 0x90) = 5;
        F<std::int32_t>(var, 0xa0) = 0;
        if (sig == nullptr) {
            id = 0;
            slot_off = 0;
            goto have_slot;
        }
        sub_140088ca0(F<void*>(sig, 8), var + 0x90);
    }
    id = F<std::uint32_t>(var, 0xa0);
    if (id > 0xb) return;
    slot_off = static_cast<std::uint64_t>(id) * 40;
have_slot : {
    char* app = sub_140008d50();
    char* touch = F<char*>(app, 0x9b8) + slot_off;
    const double dmax = GB_G(double, 0x140c367d0);
    if (kind == 0) {
        if (F<std::int32_t>(self, 0x1d8) >= 0) return;
        if (F<std::uint8_t>(touch, 0) != 0) return;
        char* s = F<char*>(self, 0x1c0);
        std::int64_t now = sub_140acb700();
        double dx = static_cast<double>(x);
        std::int64_t q = now / 1000000;
        sub_1408f72a0(s, q);
        F<std::uint16_t>(s, 0x1aa) = 0;
        F<std::uint64_t>(s, 0x1b0) = 0;
        F<std::uint64_t>(s, 0x1b8) = 0;
        F<std::uint64_t>(s, 0x188) = 0;
        if (!(__builtin_fabs(dx) <= dmax)) return;
        double dy = static_cast<double>(y);
        if (!(__builtin_fabs(dy) <= dmax)) return;
        F<double>(s, 0x158) = dx;
        F<double>(s, 0x160) = dy;
        if (F<std::uint8_t>(s, 0x1a9) == 0) return;
        if (F<std::uint8_t>(s, 0x1a8) == 0) return;
        if (GB_G(double, 0x140c367f8) > F<double>(s, 0x138)) return;
        if (F<std::uint64_t>(s, 0xc8) != F<std::uint64_t>(s, 0xa8)) return;
        if (sub_1408f7f60(s, dx, dy, q) == 0) return;
        F<std::uint32_t>(self, 0x1d8) = id;
        F<std::uint8_t>(touch, 0) = 1;
        F<void*>(touch, 0x18) = F<void*>(self, 0x170);
        return;
    }
    if (kind == 1) {
        if (F<std::uint32_t>(self, 0x1d8) != id) return;
        char* s = F<char*>(self, 0x1c0);
        std::int64_t now = sub_140acb700();
        double dy = static_cast<double>(y);
        double dx = static_cast<double>(x);
        sub_1408f7c40(s, dx, dy, now / 1000000);
        F<std::int32_t>(self, 0x1d8) = -1;
        F<std::uint8_t>(touch, 0) = 1;
        F<void*>(touch, 0x18) = F<void*>(self, 0x170);
        return;
    }
    if (static_cast<std::uint32_t>(kind - 2) > 1) return;
    std::int32_t cur = F<std::int32_t>(self, 0x1d8);
    if (static_cast<std::uint32_t>(cur) == id) {
        char* s = F<char*>(self, 0x1c0);
        std::int64_t now = sub_140acb700();
        double dy = static_cast<double>(y);
        double dx = static_cast<double>(x);
        sub_1408f79a0(s, dx, dy, now / 1000000);
        F<std::uint8_t>(touch, 0) = 1;
        F<void*>(touch, 0x18) = F<void*>(self, 0x170);
        return;
    }
    if (cur >= 0) return;
    double dx = static_cast<double>(x);
    if (!(__builtin_fabs(dx) <= dmax)) return;
    double dy = static_cast<double>(y);
    if (!(__builtin_fabs(dy) <= dmax)) return;
    char* s = F<char*>(self, 0x1c0);
    F<double>(s, 0x158) = dx;
    F<double>(s, 0x160) = dy;
}
}

// 0x140399500: rectangle {x, y, w, h} (doubles) is finite and inside the unit square.
bool sub_140399500(const double* r) {
    const double dmax = GB_G(double, 0x140c367d0);
    double x = r[0];
    if (!(__builtin_fabs(x) <= dmax)) return false;
    double y = r[1];
    if (!(__builtin_fabs(y) <= dmax)) return false;
    double w = r[2];
    if (!(__builtin_fabs(w) <= dmax)) return false;
    double h = r[3];
    if (!(__builtin_fabs(h) <= dmax)) return false;
    if (!(x >= 0.0)) return false;
    if (!(y >= 0.0)) return false;
    const double eps = GB_G(double, 0x140c36820);  // 2^-16
    if (!(w >= eps)) return false;
    if (!(h >= eps)) return false;
    const double one = GB_G(double, 0x140c367f8);
    if (!(one >= w)) return false;
    if (!(one >= h)) return false;
    if (!(one - w >= x)) return false;
    return one - h >= y;
}

namespace {
struct BindObj {  // boost::bind(&lambda, self, +0x1a8, entity, Entry) storage
    alignas(8) std::uint64_t head[3];
    alignas(8) char entry[kEntry];
};
static_assert(sizeof(BindObj) == 0xd8);

inline void ConnectAndRelease(char* fvar, void* slot) {
    struct {
        void* px;
        void* counted;
    } conn;
    sub_14008b3b0(&conn, F<void*>(fvar, 0x18), slot);
    if (conn.counted != nullptr) sub_140001ae0(conn.counted);
}
}  // namespace

// 0x1403995d0: create one store item button (image, description, displayName,
// gemCost, OnButtonSelected slot, gem/token overlay with price text).
void* sub_1403995d0(char* self, void* parent, char* item, float* pos, const float* width,
                    std::uint8_t bind_item) {
    if (F<void*>(self, 0x20) == nullptr) sub_140b99cb0();
    RawString res;
    using Inv = void (*)(void*, void*, void*);
    F<Inv>(self, 0x28)(&res, self + 0x10, item + 0x40);
    StrGuard gres{&res, true};
    char* app = sub_140008d50();
    char* surf = sub_1405d58c0(app + 0x810, &res, 0);
    char* ent = surf;
    if (surf == nullptr) {
        RawString msg;
        sub_140085a30(&msg, GB_GP(const char, 0x140c3603a), &res);  // "Error loading "
        StrGuard gm{&msg, true};
        if (F<void*>(self, 0xc0) == nullptr) sub_140b99cb0();
        using ErrInv = void (*)(void*, void*);
        F<ErrInv>(self, 0xc8)(self + 0xb0, &msg);
        gm.armed = false;
        sub_140acf650(&msg);
        gres.Release();
        return ent;
    }
    std::int32_t w = F<std::int32_t>(surf, 0x24);
    F<std::int32_t>(surf, 0x74) = w / 256;
    F<std::int32_t>(surf, 0x78) = w / 128;
    F<std::uint64_t>(surf, 0x7c) = 0x4300000043800000ull;
    float p1 = pos[1];
    float p0 = pos[0];
    {
        RawString path;
        path.p = path.buf;
        sub_1400883a0(&path, res.p, res.n);
        StrGuard gp{&path, true};
        RawString name;
        name.p = name.buf;
        sub_1400883a0(&name, F<const char*>(item, 0), F<std::uint64_t>(item, 8));
        StrGuard gn{&name, true};
        ent = static_cast<char*>(sub_1405f10d0(parent, &name, path.p, path.n, p0, p1));
        gn.Release();
        gp.Release();
    }
    alignas(16) std::uint64_t zero16[2] = {0, 0};
    sub_1405f4700(ent, zero16);
    sub_1405ea280(ent, F<std::uint32_t>(item, 0x80), F<std::uint32_t>(item, 0x84));

    float x5 = pos[0];
    float y4 = pos[1];
    std::int32_t cost = F<std::int32_t>(item, 0x88);
    float wd = *width;
    if (*GB_G(std::int32_t*, 0x140d099a0) > 1200) {
        const float cap = GB_G(float, 0x140c3682c);  // 1200.0f
        wd = cap < wd ? cap : wd;
    }
    const float five = GB_G(float, 0x140c36828);
    const float half = GB_G(float, 0x140c36780);
    float a = wd - five;
    a = a * half;
    float b = half * a;
    float xx = a + five;
    xx = xx + x5;
    if (xx >= wd) {
        y4 = y4 + b;
        xx = five;
        y4 = y4 + five;
    }
    float x8, x9, x10, x11;
    if (cost != 0) {
        float t = GB_G(float, 0x140c36830) * b;  // 0.08f
        x8 = a - t;
        x9 = b - t;
        x10 = GB_G(float, 0x140c36834) * b;  // 0.2f
        x11 = GB_G(float, 0x140c36838) * x10;  // -0.2f
        x11 = x11 + x9;
    } else {
        x8 = x9 = x10 = x11 = 0.0f;
    }
    pos[0] = xx;
    pos[1] = y4;
    {
        float ab[2] = {a, b};
        sub_1405f5e80(ent, ab);
    }
    char* vars = ent + 0x78;
    std::uint8_t alloc;
    {
        RawString s;
        sub_140075c40(&s, GB_GP(const char, 0x140c36049), &alloc);  // "description"
        StrGuard g{&s, true};
        sub_140627e00(sub_1405cfad0(vars, &s), item + 0x60);
        g.Release();
    }
    {
        RawString s;
        sub_140075c40(&s, GB_GP(const char, 0x140c36055), &alloc);  // "displayName"
        StrGuard g{&s, true};
        sub_140627e00(sub_1405cfad0(vars, &s), item + 0x20);
        g.Release();
    }
    {
        RawString s;
        sub_140075c40(&s, GB_GP(const char, 0x140c36061), &alloc);  // "gemCost"
        StrGuard g{&s, true};
        char* var = static_cast<char*>(sub_1405cfad0(vars, &s));
        F<std::int32_t>(var, 0) = 9;
        F<std::int32_t>(var, 0x10) = F<std::int32_t>(item, 0x88);
        FireVar(var);
        g.Release();
    }
    if (bind_item != 0) {
        std::uint64_t h1 = F<std::uint64_t>(self, 0x1a8);
        RawString s;
        sub_140075c40(&s, GB_GP(const char, 0x140c36069), &alloc);  // "OnButtonSelected"
        StrGuard gs{&s, true};
        char* fvar = sub_1405cff00(vars, &s);
        BindObj b0, b1, b2, b3, b4, b5, b6, b7;
        b0.head[0] = reinterpret_cast<std::uint64_t>(self);
        b0.head[1] = h1;
        b0.head[2] = reinterpret_cast<std::uint64_t>(ent);
        sub_140396bd0(b0.entry, item);
        alignas(16) std::uint64_t slot[4] = {0, 0, 0, 0};
        alignas(16) std::uint64_t fn[4];
        auto copy = [](BindObj& d, BindObj& sb) {
            d.head[0] = sb.head[0];
            d.head[1] = sb.head[1];
            d.head[2] = sb.head[2];
            sub_140396bd0(d.entry, sb.entry);
        };
        copy(b1, b0);
        copy(b2, b1);
        copy(b3, b2);
        fn[0] = 0;
        copy(b4, b3);
        copy(b5, b4);
        copy(b6, b5);
        copy(b7, b6);
        auto* heap = static_cast<BindObj*>(sub_140af2030(0xd8));
        heap->head[0] = b7.head[0];
        heap->head[1] = b7.head[1];
        heap->head[2] = b7.head[2];
        sub_140396bd0(heap->entry, b7.entry);
        fn[1] = reinterpret_cast<std::uint64_t>(heap);
        sub_140003fa0(b7.entry);
        sub_140003fa0(b6.entry);
        sub_140003fa0(b5.entry);
        fn[0] = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x140c366b0));
        sub_140003fa0(b4.entry);
        sub_140003fa0(b3.entry);
        sub_1400ab140(fn, reinterpret_cast<char*>(slot) + 0x18);
        BoostFnDestroy(fn[0], &fn[1]);
        sub_140003fa0(b2.entry);
        sub_140003fa0(b1.entry);
        ConnectAndRelease(fvar, slot);
        sub_1400040b0(slot);
        sub_140003fa0(b0.entry);
        gs.Release();
    } else {
        RawString s;
        sub_140075c40(&s, GB_GP(const char, 0x140c36069), &alloc);  // "OnButtonSelected"
        StrGuard gs{&s, true};
        char* fvar = sub_1405cff00(vars, &s);
        alignas(16) std::uint64_t fn[4];
        fn[2] = 0;
        fn[1] = reinterpret_cast<std::uint64_t>(&sub_1403980b0);
        fn[3] = reinterpret_cast<std::uint64_t>(self);
        fn[0] = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x140c366c0)) | 1;
        alignas(16) std::uint64_t slot[4] = {0, 0, 0, 0};
        sub_1400ab140(fn, reinterpret_cast<char*>(slot) + 0x18);
        BoostFnDestroy(fn[0], &fn[1]);
        std::uint64_t w0 = F<std::uint64_t>(self, 0);
        char* w1 = F<char*>(self, 8);
        if (w1 != nullptr) __atomic_add_fetch(&F<std::int32_t>(w1, 0xc), 1, __ATOMIC_SEQ_CST);
        alignas(16) std::uint64_t variant[3];
        F<std::uint32_t>(variant, 0) = 0;
        variant[1] = w0;
        variant[2] = reinterpret_cast<std::uint64_t>(w1);
        sub_140088600(slot, variant);
        sub_140088570(variant);
        ConnectAndRelease(fvar, slot);
        sub_1400040b0(slot);
        gs.Release();
    }
    std::int32_t c2 = F<std::int32_t>(item, 0x88);
    if (c2 != 0) {
        const char* icon = c2 < 0 ? GB_GP(const char, 0x140c35ff0)   // token_icon_overlay
                                  : GB_GP(const char, 0x140c36018);  // cash_icon_overlay
        std::uint8_t al1, al2;
        RawString sp, sn;
        sub_140075c40(&sp, icon, &al1);
        void* ov;
        {
            StrGuard gp{&sp, true};
            sub_140075c40(&sn, GB_GP(const char, 0x140c3607a), &al2);  // "gemoverlay"
            StrGuard gn{&sn, true};
            ov = sub_1405f0c40(ent, sn.p, sn.n, &sp, x8, x9, 1);
            gn.Release();
            gp.Release();
        }
        float v[2] = {0.0f, x10};
        sub_1405f5c50(ov, v, 1, 0);
        sub_1405f2e60(ov, 7);
        float off = b * GB_G(float, 0x140c36830);
        off = off * GB_G(float, 0x140c3683c);  // 0.25f
        float sz[2];
        sub_1405fa930(sz, ov);
        std::int32_t cc = F<std::int32_t>(item, 0x88);
        off = off + sz[0];
        float tx = x8 - off;
        std::int32_t mag = -cc;
        if (mag < 0) mag = cc;
        RawString money;
        sub_14079a370(&money, static_cast<float>(mag));
        void* label;
        {
            StrGuard gm{&money, true};
            sub_140075c40(&sn, GB_GP(const char, 0x140c36085), &al2);  // "text"
            StrGuard gn{&sn, true};
            label = sub_1405f63c0(ent, sn.p, sn.n, tx, x11, &money);
            gn.Release();
            gm.Release();
        }
        sub_1405f2e60(label, 7);
    }
    gres.Release();
    return ent;
}

// 0x14039a400: App singleton (allocate + construct on first use).
void* sub_14039a400() {
    void** slot = GB_G(void**, 0x140d04b70);
    void* app = *slot;
    if (app != nullptr) return app;
    app = sub_140af2030(0x115f0);
    try {
        sub_1400111d0(app);
    } catch (...) {
        sub_140af1ff0(app, 0x115f0);
        throw;
    }
    *GB_G(void**, 0x140d04b70) = app;
    return app;
}

// 0x14039a470: std::function invoker: tick of the App (flag selects +0x1d4 / +0x1cc).
std::uint32_t sub_14039a470(void* /*functor*/, const std::int32_t* flag) {
    char* app = *GB_G(char**, 0x140d04b70);
    std::int32_t f = *flag;
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        try {
            sub_1400111d0(app);
        } catch (...) {
            sub_140af1ff0(app, 0x115f0);
            throw;
        }
        *GB_G(char**, 0x140d04b70) = app;
    }
    if (f != 0) return F<std::uint32_t>(app, 0x1d4);
    return F<std::uint32_t>(app, 0x1cc);
}

namespace {
// new Entity(name) attached to `parent` (inline AddEntity).
char* NewChildEntity(char* parent, const char* lit) {
    std::uint8_t alloc;
    char* e = static_cast<char*>(sub_140af2030(0xf8));
    RawString s;
    sub_140075c40(&s, lit, &alloc);
    StrGuard gs{&s, true};
    try {
        sub_1405ea620(e, &s);
    } catch (...) {
        gs.armed = false;
        sub_140acf650(&s);
        sub_140af1ff0(e, 0xf8);
        throw;
    }
    F<char*>(e, 0xd0) = parent;
    char* node = static_cast<char*>(sub_140af2030(0x18));
    F<char*>(node, 0x10) = e;
    sub_140ae6730(node, parent + 0x48);
    F<std::uint64_t>(parent, 0x58) += 1;
    gs.Release();
    return e;
}

inline void WeakReleaseInline(char* c) {
    if (c == nullptr) return;
    if (__atomic_sub_fetch(&F<std::int32_t>(c, 0xc), 1, __ATOMIC_SEQ_CST) != 0) return;
    void** vt = F<void**>(c, 0);
    using Fn = void (*)(void*);
    Fn destroy = reinterpret_cast<Fn>(vt[3]);
    if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0))
        reinterpret_cast<Fn>(vt[1])(c);
    else
        destroy(c);
}
}  // namespace

// 0x14039a500: build the store description box and the Buy / Back buttons.
void sub_14039a500(char* self) {
    alignas(16) std::uint8_t lay[0x80];
    const std::int32_t* sh = GB_G(std::int32_t*, 0x140d099b0);
    const std::int32_t* sw = GB_G(std::int32_t*, 0x140d099a0);
    sub_14079a5d0(lay, *sw, *sh, 0.0f);

    char* text_bg = NewChildEntity(F<char*>(self, 0x170), GB_GP(const char, 0x140c3608a));  // "TextBG"
    {
        std::uint8_t a1, a2;
        RawString poopy;
        sub_140075c40(&poopy, GB_GP(const char, 0x140c36091), &a1);  // "Poopy"
        StrGuard gp{&poopy, true};
        std::uint64_t sz = F<std::uint64_t>(lay, 0x28);
        float x = F<float>(lay, 0x20);
        float y = F<float>(lay, 0x24);
        RawString nm;
        sub_140075c40(&nm, GB_GP(const char, 0x140c36097), &a2);  // "DescriptionText"
        StrGuard gn{&nm, true};
        F<void*>(self, 0x2c8) = sub_1405f7e30(text_bg, &nm, x, y, &sz, &poopy);
        gn.Release();
        gp.Release();
    }
    sub_1403a5250(text_bg);
    const float one = GB_G(float, 0x140c368c0);
    std::int32_t font = 0;
    float scale = one;
    std::int32_t fsel = 0;
    float fscale = one;
    if (*sw > 1600) {
        sub_1405f2ba0(&font, &scale, GB_G(float, 0x140c36840));
        fscale = scale;
        fsel = font;
    }
    sub_1405f2600(F<void*>(self, 0x2c8), fsel, fscale);
    char* box;
    {
        std::uint64_t p = F<std::uint64_t>(lay, 0x30);
        std::uint64_t z = F<std::uint64_t>(lay, 0x38);
        box = static_cast<char*>(sub_1405f7010(text_bg, &p, &z, 0x9f7d27d2u));
    }
    sub_140396960(box, GB_GP(const char, 0x140c360a7));  // "game/gui_box_white.rttex"
    sub_1405e9a20(text_bg, box);
    char* theme = self + 0x210;
    {
        RawString s;
        SetLocal(&s, "RectRender", 10);
        StrGuard g{&s, true};
        char* comp = sub_1405e98f0(box, &s);
        g.Release();
        if (comp != nullptr) {
            if (F<std::uint8_t>(self, 0x260) != 0) {
                SetLocal(&s, "color", 5);
                StrGuard gc{&s, true};
                char* var = static_cast<char*>(sub_1405cfad0(box + 0x78, &s));
                std::uint32_t c = F<std::uint32_t>(self, 0x26c);
                F<std::int32_t>(var, 0) = 5;
                c = __builtin_bswap32(c);
                c = (c << 8) | (c >> 24);
                F<std::uint32_t>(var, 0x10) = c;
                FireVar(var);
                gc.Release();
            }
            sub_14028bb80(box, F<std::uint8_t>(self, 0x261), F<std::uint32_t>(self, 0x270), theme);
            sub_14028b470(box);
        }
    }

    char* button_bg = NewChildEntity(F<char*>(self, 0x170), GB_GP(const char, 0x140c360c0));  // "ButtonBG"
    const std::uint8_t flags[2] = {0, 1};
    for (int i = 0; i < 2; ++i) {
        const std::uint8_t back = flags[i];
        float w;
        const char* label;
        std::uint64_t llen;
        char* btn;
        {
            float r[4];
            std::uintptr_t o = back != 0 ? 0x50 : 0x40;
            float y = F<float>(lay, o + 4);
            w = F<float>(lay, o + 8);
            float x = F<float>(lay, o);
            float h = F<float>(lay, o + 0xc);
            r[0] = x;
            r[1] = y;
            r[2] = x + w;
            r[3] = h + y;
            label = back != 0 ? GB_GP(const char, 0x140c35fdc) : GB_GP(const char, 0x140c35fd8);
            llen = back != 0 ? 4 : 3;
            btn = sub_1405f6de0(button_bg, r, 0xccb887ffu);
        }
        {
            RawString s;
            s.p = s.buf;
            for (std::uint32_t k = 0; k < llen; ++k) s.buf[k] = label[k];
            s.p[llen] = 0;
            s.n = llen;
            StrGuard g{&s, true};
            sub_140ad2440(btn + 0x28, &s);
            g.Release();
        }
        sub_140396960(btn, GB_GP(const char, 0x140c360c9));  // "game/gui_box_upwhite.rttex"
        {
            void* c1 = sub_140af2030(0xd8);
            try {
                sub_1406160c0(c1);
            } catch (...) {
                sub_140af1ff0(c1, 0xd8);
                throw;
            }
            sub_1405e92c0(btn, c1);
            void* c2 = sub_140af2030(0x128);
            try {
                sub_1406026b0(c2);
            } catch (...) {
                sub_140af1ff0(c2, 0x128);
                throw;
            }
            sub_1405e92c0(btn, c2);
        }
        sub_1405f47c0(btn);
        if (back != 0) sub_1405f2e60(btn, 4);
        {
            RawString key;
            SetHeap(&key, "OnButtonSelected", 16);
            StrGuard gk{&key, true};
            char* fvar = sub_1405cff00(btn + 0x78, &key);
            alignas(16) std::uint64_t fn[4];
            fn[1] = reinterpret_cast<std::uint64_t>(&sub_1403980b0);
            fn[2] = 0;
            fn[3] = reinterpret_cast<std::uint64_t>(self);
            fn[0] = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x140c366c0)) | 1;
            alignas(16) std::uint64_t slot[4] = {0, 0, 0, 0};
            sub_1400ab140(fn, reinterpret_cast<char*>(slot) + 0x18);
            BoostFnDestroy(fn[0], &fn[1]);
            std::uint64_t w0 = F<std::uint64_t>(self, 0);
            char* w1 = F<char*>(self, 8);
            if (w1 != nullptr) __atomic_add_fetch(&F<std::int32_t>(w1, 0xc), 1, __ATOMIC_SEQ_CST);
            alignas(16) std::uint64_t variant[3];
            F<std::uint32_t>(variant, 0) = 0;
            variant[1] = w0;
            variant[2] = reinterpret_cast<std::uint64_t>(w1);
            sub_140088600(slot, variant);
            sub_140088570(variant);
            struct {
                void* px;
                char* counted;
            } conn;
            sub_14008b3b0(&conn, F<void*>(fvar, 0x18), slot);
            WeakReleaseInline(conn.counted);
            sub_1400040b0(slot);
            gk.Release();
        }
        char* text;
        {
            std::uintptr_t o = back != 0 ? 0x78 : 0x70;
            float tx = F<float>(lay, o);
            float ty = F<float>(lay, o + 4);
            std::uint64_t n = std::strlen(label);
            RawString t1;
            t1.p = t1.buf;
            for (std::uint32_t k = 0; k < static_cast<std::uint32_t>(n); ++k) t1.buf[k] = label[k];
            t1.buf[n] = 0;
            t1.n = n;
            RawString t2;
            t2.p = t2.buf;
            for (std::uint32_t k = 0; k < static_cast<std::uint32_t>(n); ++k) t2.buf[k] = label[k];
            t2.buf[n] = 0;
            t2.n = n;
            StrGuard g1{&t1, true};
            StrGuard g2{&t2, true};
            text = static_cast<char*>(sub_1405f7ba0(btn, &t2, tx, ty, t1.p, n));
            g2.Release();
            g1.Release();
        }
        {
            float avail = w - GB_G(float, 0x140c36844);  // 10.0f
            RawString s;
            SetLocal(&s, "Back", 4);
            StrGuard g{&s, true};
            std::int32_t fidx = 0;
            float fsc = one;
            char* app = sub_140008d50();
            void* f = sub_14062d8d0(static_cast<std::uint32_t>(fidx), app + 0x2c0);
            float tsz[2];
            sub_1405c8140(tsz, f, &s, fsc);
            float sc = avail / tsz[0];
            if (!(one >= sc)) {
                fidx = 1;
                fsc = one;
                app = sub_140008d50();
                f = sub_14062d8d0(static_cast<std::uint32_t>(fidx), app + 0x2c0);
                float tsz2[2];
                sub_1405c8140(tsz2, f, &s, fsc);
                sc = avail / tsz2[0];
            }
            fsc = sc;
            g.Release();
            sub_1405f2f00(text);
            sub_1405f2600(text, fidx, fsc);
        }
        if (back != 0 && F<std::uint8_t>(self, 0x210) == 0) {
            float v[2];
            v[0] = w + w;
            F<std::uint32_t>(v, 4) = 0;
            sub_1405eee10(btn, v, 300, 2, 300);
        }
    }
    sub_14028c420(text_bg, theme, 0);
    sub_14028c420(button_bg, theme, 0);
}

}  // namespace gt::ui

// 0x140396820 not hooked: 3-byte entry, too small to patch.
GB_HOOK(0x140396830, gt::ui::sub_140396830)
GB_HOOK(0x140396860, gt::ui::sub_140396860)
GB_HOOK(0x140396870, gt::ui::sub_140396870)
GB_HOOK(0x1403968a0, gt::ui::sub_1403968a0)
GB_HOOK(0x140396920, gt::ui::sub_140396920)
GB_HOOK(0x140396930, gt::ui::sub_140396930)
GB_HOOK(0x140396960, gt::ui::sub_140396960_impl)
GB_HOOK(0x140396bd0, gt::ui::sub_140396bd0_impl)
GB_HOOK(0x140396de0, gt::ui::sub_140396de0_impl)
GB_HOOK(0x1403972b0, gt::ui::sub_1403972b0)
GB_HOOK(0x140397b80, gt::ui::sub_140397b80)
GB_HOOK(0x140397cf0, gt::ui::sub_140397cf0_impl)
GB_HOOK(0x1403980b0, gt::ui::sub_1403980b0_impl)
GB_HOOK(0x140398400, gt::ui::sub_140398400)
GB_HOOK(0x140398670, gt::ui::sub_140398670)
GB_HOOK(0x1403987e0, gt::ui::sub_1403987e0)
GB_HOOK(0x140398a50, gt::ui::sub_140398a50_impl)
GB_HOOK(0x140398cc0, gt::ui::sub_140398cc0)
GB_HOOK(0x140399500, gt::ui::sub_140399500)
GB_HOOK(0x1403995d0, gt::ui::sub_1403995d0)
GB_HOOK(0x14039a400, gt::ui::sub_14039a400)
GB_HOOK(0x14039a470, gt::ui::sub_14039a470)
GB_HOOK(0x14039a500, gt::ui::sub_14039a500)
