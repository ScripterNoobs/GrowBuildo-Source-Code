// Batch gt-0328 (work/batches.json index 327): gt-app functions 0x140502250 and
// 0x140502af0, translated from rebuild-asm/text/chunks/1404f78c0.asm
// (cross-checked against out/cache/text.dis); Hex-Rays used as a hint only.
//
// 0x140502250: self-test harness case "ordinary opening store" (strings
//   "opening regression creates the actual native store catalogue",
//   "ordinary opening store mounts real native textured cards",
//   "ordinary store opening preserves the catalogue without dispatching an
//   operation").
// 0x140502af0: bounded frame pump on the app timer that also calls the
//   "OnUpdate" entity function each frame (max 1000 frames, throws
//   "native closing clock advances").
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_327_types.hpp"

using gt::enet::RawStdFunction;
using gt::enet::RawString;
using gt::enet::StdFunctionManager;
using gt::testharness::b327::Fixture1400083d0;
using gt::testharness::b327::RawVec70;
using gt::testharness::b327::Vec2f;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                    // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                            // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                    // __cxa_allocate_exception
void sub_140af2410(void* exc);                                              // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);        // __cxa_throw
void sub_140abd5c0(void* self, const char* what);                           // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* self);                                             // std::runtime_error::~runtime_error
[[noreturn]] void sub_140b99a30(const char* what);                          // std::__throw_length_error
void sub_140acf650(RawString* s);                                           // basic_string::~basic_string
void sub_140ad2260(RawString* s, std::uint64_t n);                          // basic_string::reserve
RawString* sub_140ad2390(RawString* s, const char* src, std::uint64_t n);   // basic_string::_M_append
char* sub_140ad2550(RawString* s, std::uint64_t* cap, std::uint64_t old);   // basic_string::_M_create
RawString* sub_140acf670(RawString* s, std::uint64_t pos, std::uint64_t n1, const char* src,
                         std::uint64_t n2);                                 // basic_string::_M_replace

// original code
char* sub_140008d50();                                                      // app singleton getter
void sub_1400111d0(void* self);                                             // app object constructor (0x115f0 bytes)
void sub_1400083d0(Fixture1400083d0* self);                                 // harness fixture constructor
void sub_1400087d0(Fixture1400083d0* self);                                 // harness fixture destructor
void sub_1400826c0(RawVec70* v);                                            // vector<0x70 records> destructor
void sub_1405d1960(void* self);                                             // timer step
void sub_1405d8400(void* self);                                             // global tick
void sub_1404e9520(std::uint8_t ok, const char* name);                      // harness check report
void* sub_1405e9310(void* entity, const RawString* name);                   // find child entity by name
void sub_1405e9590(void* entity, const RawString* name);                    // call entity function by name
void sub_1402b1b10(void* p);
std::uint8_t sub_14039d4f0(Fixture1400083d0* fx, const RawString* text);
std::uint8_t sub_140397b80(Fixture1400083d0* fx, RawVec70* out);
void sub_14039f4c0(Fixture1400083d0* fx);
void sub_14079a5d0(void* out, std::int32_t w, std::int32_t h, float extra); // HUD layout rectangle (0x80 bytes)
void sub_140501240(void* menu, void* scroll, void* child, Vec2f* delta, RawStdFunction* f2,
                   RawStdFunction* f1, const char* name);
// std::function invokers stored by the case
void sub_140511ed0();
void sub_1405117c0();
void sub_140511c70();
void sub_140517530();
}

namespace gt::testharness {

namespace {

constexpr std::uint64_t kStrMax = 0x7ffffffffffffffeull;

inline const char* AppendErr() { return GB_GP(const char, 0x140c6fd80); }  // "basic_string::append"

inline void StrDispose(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Live std::string on the original's landing pads (calls ~basic_string).
struct StrGuard {
    RawString* s;
    bool armed;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

// std::string(std::move(*src)) as inlined here: SSO copy of ((len + 1) & 63)
// bytes, heap pointer/capacity steal otherwise; src reset to empty.
inline void StrMoveFrom(RawString* dst, RawString* src) {
    dst->p = dst->buf;
    if (src->p != src->buf) {
        dst->p = src->p;
        dst->cap = src->cap;
    } else {
        std::uint32_t cnt = static_cast<std::uint32_t>(src->n + 1) & 0x3f;
        for (std::uint32_t i = 0; i < cnt; ++i) dst->buf[i] = src->buf[i];
    }
    dst->n = src->n;
    src->p = src->buf;
    src->buf[0] = 0;
    src->n = 0;
}

inline void FnDestroy(RawStdFunction* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

struct FnGuard {
    RawStdFunction* f;
    bool armed;
    ~FnGuard() {
        if (armed) FnDestroy(f);
    }
};

struct FixtureGuard {
    Fixture1400083d0* fx;
    bool armed;
    ~FixtureGuard() {
        if (armed) sub_1400087d0(fx);
    }
};

struct VecGuard {
    RawVec70* v;
    bool armed;
    ~VecGuard() {
        if (armed) sub_1400826c0(v);
    }
};

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

struct NewGuard {
    void* p;
    bool armed;
    ~NewGuard() {
        if (armed) sub_140af1ff0(p, 0x115f0);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140abd5c0(exc, msg);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// fn = std::function(stateless functor): swap in {0, 0, manager, invoker} and
// destroy the previous target through its manager.
inline void FnAssign(RawStdFunction* f, StdFunctionManager mgr, void* inv) {
    RawStdFunction tmp;
    tmp.storage[0] = f->storage[0];
    tmp.storage[1] = f->storage[1];
    f->storage[0] = 0;
    f->storage[1] = 0;
    tmp.manager = f->manager;
    tmp.invoker = f->invoker;
    f->manager = mgr;
    f->invoker = inv;
    if (tmp.manager != nullptr) tmp.manager(&tmp, &tmp, 3);
}

}  // namespace

// 0x140502250: "ordinary opening store" harness case.
void sub_140502250() {
    Fixture1400083d0 fx;
    sub_1400083d0(&fx);
    FixtureGuard gfx{&fx, true};

    FnAssign(&fx.fn_10, GB_G(StdFunctionManager, 0x140c71790),   // sub_140511570
             reinterpret_cast<void*>(&sub_140511ed0));
    FnAssign(&fx.fn_b0, GB_G(StdFunctionManager, 0x140c71798),   // sub_1405115a0
             reinterpret_cast<void*>(&sub_1405117c0));

    // s = "set_description_text|Ordinary opening catalogue|\n"
    RawString s;
    s.p = s.buf;
    std::uint64_t cap = 0x31;
    s.p = sub_140ad2550(&s, &cap, 0);
    s.cap = cap;
    std::memcpy(s.p, GB_GP(const char, 0x140c71750), 0x30);
    s.p[0x30] = '\n';
    s.p[cap] = 0;
    s.n = cap;
    StrGuard gs{&s, true};

    // s += "add_button|ordinary_store_" + std::string(1, c)
    //      + "|Small Lock|interface/large/store_buttons.rttex|Ordinary description|1|3|0|\n"
    std::uint8_t c = 0x30;
    do {
        RawString t;
        t.p = t.buf;
        t.buf[0] = 0;
        t.n = 0;
        StrGuard gt{&t, true};
        sub_140ad2260(&t, 1);
        t.p[0] = static_cast<char>(c);
        t.p[1] = 0;
        t.n = 1;
        RawString* r = sub_140acf670(&t, 0, 0, GB_GP(const char, 0x140c70665), 0x1a);
        RawString u;
        StrMoveFrom(&u, r);
        StrGuard gu{&u, true};
        if (u.n + 0x800000000000004dull <= 0x4b) sub_140b99a30(AppendErr());
        r = sub_140ad2390(&u, GB_GP(const char, 0x140c70618), 0x4c);
        RawString v;
        StrMoveFrom(&v, r);
        StrGuard gv{&v, true};
        if (kStrMax - s.n < v.n) sub_140b99a30(AppendErr());
        sub_140ad2390(&s, v.p, v.n);
        StrDispose(&v);
        gv.armed = false;
        StrDispose(&u);
        gu.armed = false;
        StrDispose(&t);
        gt.armed = false;
        ++c;
    } while (c != 0x3a);

    std::uint8_t ok = sub_14039d4f0(&fx, &s);
    if (ok != 0) ok = (fx.vec_end_318 - fx.vec_begin_310) == 0x780;
    sub_1404e9520(ok, GB_GP(const char, 0x140c70680));

    void* ent = fx.entity_178;
    if (ent == nullptr) ent = fx.entity_170;

    RawString t;
    t.p = t.buf;
    StrGuard gt{&t, true};
    std::memcpy(t.buf, "StoreMenu", 10);
    t.n = 9;
    void* menu = sub_1405e9310(ent, &t);
    std::memcpy(t.buf, "scroll", 7);
    t.n = 6;
    void* scroll = sub_1405e9310(ent, &t);
    std::uint64_t cap2 = 0x10;
    t.p = sub_140ad2550(&t, &cap2, 0);
    t.cap = cap2;
    std::memcpy(t.p, GB_GP(const char, 0x140c71780), 0x10);  // "ordinary_store_0"
    t.p[cap2] = 0;
    t.n = cap2;
    void* card = sub_1405e9310(ent, &t);
    sub_1404e9520(card != nullptr, GB_GP(const char, 0x140c706c0));
    StrDispose(&t);
    gt.armed = false;

    alignas(16) std::uint8_t lay[0x80];
    sub_14079a5d0(lay, *GB_G(std::int32_t*, 0x140d099a0), *GB_G(std::int32_t*, 0x140d099b0), 0.0f);

    RawStdFunction f1;
    f1.storage[0] = reinterpret_cast<std::uint64_t>(&fx);
    f1.storage[1] = 0;
    f1.manager = GB_G(StdFunctionManager, 0x140c717a0);  // sub_1405113a0
    f1.invoker = reinterpret_cast<void*>(&sub_140511c70);
    FnGuard gf1{&f1, true};
    RawStdFunction f2;
    f2.storage[0] = reinterpret_cast<std::uint64_t>(&fx);
    f2.storage[1] = 0;
    f2.manager = GB_G(StdFunctionManager, 0x140c717a8);  // sub_140511360
    f2.invoker = reinterpret_cast<void*>(&sub_140517530);
    FnGuard gf2{&f2, true};

    Vec2f a;
    Vec2f b;
    std::memcpy(&a, lay + 0x60, 8);
    std::memcpy(&b, lay + 0x68, 8);
    Vec2f delta;
    delta.x = a.x - b.x;
    delta.y = a.y - b.y;

    RawString w;
    w.p = w.buf;
    std::memcpy(w.buf, "scroll_child", 13);
    w.n = 12;
    StrGuard gw{&w, true};
    void* child = sub_1405e9310(ent, &w);
    sub_140501240(menu, scroll, child, &delta, &f2, &f1, GB_GP(const char, 0x140c706f9));  // "Ordinary StoreMenu"
    StrDispose(&w);
    gw.armed = false;
    gf2.armed = false;
    FnDestroy(&f2);
    gf1.armed = false;
    FnDestroy(&f1);

    RawVec70 vec;
    vec.cap = nullptr;
    vec.begin = nullptr;
    vec.end = nullptr;
    VecGuard gvec{&vec, true};
    std::uint8_t ok3;
    if (fx.entity_170 != nullptr && fx.flag_3c0 == 0)
        ok3 = static_cast<std::uint8_t>(sub_140397b80(&fx, &vec) ^ 1);
    else
        ok3 = 0;
    sub_1404e9520(ok3, GB_GP(const char, 0x140c70710));
    sub_14039f4c0(&fx);
    gvec.armed = false;
    char* end = vec.end;
    for (char* e = vec.begin; end != e; e += 0x70) {
        StrDispose(reinterpret_cast<RawString*>(e + 0x48));
        StrDispose(reinterpret_cast<RawString*>(e + 0x28));
        StrDispose(reinterpret_cast<RawString*>(e + 0x08));
    }
    if (vec.begin != nullptr) sub_140af1ff0(vec.begin, static_cast<std::uint64_t>(vec.cap - vec.begin));

    StrDispose(&s);
    gs.armed = false;
    gfx.armed = false;
    sub_1400087d0(&fx);
}

// 0x140502af0: pumps frames (timer step, global tick, "OnUpdate" on the
// entity at *(self+8)+0x30, then 0x1402b1b10(*(self+8)+0x38)) until the app
// timer (field +0x1cc when +0x1e4 is set, else +0x1d4) advanced by at least
// `frames`; at most 1000 frames, then throws "native closing clock advances".
std::uint32_t sub_140502af0(void* self, std::uint32_t frames) {
    char* first = sub_140008d50();
    char* app = sub_140008d50();
    std::uint32_t base;
    if (app[0x1e4] != 0)
        base = GB_FIELD(std::uint32_t, first, 0x1cc);
    else
        base = GB_FIELD(std::uint32_t, first, 0x1d4);
    char** slot = GB_G(char**, 0x140d04b70);
    std::int32_t left = 1000;
    std::int32_t* ctr = GB_G(std::int32_t*, 0x140d04ee0);
    for (;;) {
        char* a = *slot;
        if (a == nullptr) {
            a = static_cast<char*>(sub_140af2030(0x115f0));
            {
                NewGuard g{a, true};
                sub_1400111d0(a);
                g.armed = false;
            }
            *slot = a;
        }
        std::uint32_t d;
        if (a[0x1e4] != 0)
            d = GB_FIELD(std::uint32_t, a, 0x1cc) - base;
        else
            d = GB_FIELD(std::uint32_t, a, 0x1d4) - base;
        if (d >= frames) return d;
        *ctr += 1;
        if (--left == 0) ThrowRuntimeError(GB_GP(const char, 0x140c70760));
        sub_1405d1960(a + 0x1c0);
        sub_1405d8400(GB_G(void*, 0x140d04a50));
        char* owner = GB_FIELD(char*, self, 0x8);
        RawString name;
        name.p = name.buf;
        std::memcpy(name.buf, "OnUpdate", 8);
        name.buf[8] = 0;
        name.n = 8;
        {
            StrGuard gn{&name, true};
            sub_1405e9590(GB_FIELD(void*, owner, 0x30), &name);
            StrDispose(&name);
            gn.armed = false;
        }
        sub_1402b1b10(GB_FIELD(char*, self, 0x8) + 0x38);
    }
}

}  // namespace gt::testharness

GB_HOOK(0x140502250, gt::testharness::sub_140502250)
GB_HOOK(0x140502af0, gt::testharness::sub_140502af0)
