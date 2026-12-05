// Batch gt-0329 (work/batches.json index 328): gt-app functions 0x140502cc0 ..
// 0x14050c0b0, translated from rebuild-asm/text/chunks/140502cc0.asm; Hex-Rays
// used as a hint only.
//
// Converted here:
//   0x140502cc0  self-test harness case "ordinary opening" (GenericDialog with
//                ten textbox rows and ten buttons; strings "OrdinaryOpeningFixture",
//                "opening regression starts a dialog with only ordinary server commands")
//   0x140503b30  clear to black, then to grey `level`, draw entity tree + sub-object
//   0x140503bc0  lambda: opens "add_native_outro_<n>" dialog, pumps two frames and
//                checks "normal dialog renders rect text original item image ..."
//   0x140506240  read back the colour at the centre of an entity's rectangle
//   0x1405062c0  read back an 8x10 grid of pixel colours at an entity's position
// The remaining six functions of the batch are large harness cases and are
// listed as skipped in the manifest.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_328_types.hpp"

using gt::enet::RawStdFunction;
using gt::enet::RawString;
using gt::enet::StdFunctionManager;
using gt::testharness::b328::Closure140503bc0;
using gt::testharness::b328::Fixture140005810;
using gt::testharness::b328::Obj29f8f0;
using gt::testharness::b328::RawVecQ;
using gt::testharness::b328::Vec2f;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                    // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                            // operator delete(void*, size_t)
[[noreturn]] void sub_140b99a30(const char* what);                          // std::__throw_length_error
void sub_140acf650(RawString* s);                                           // basic_string::~basic_string
void sub_140ad2260(RawString* s, std::uint64_t n);                          // basic_string::reserve
RawString* sub_140ad2390(RawString* s, const char* src, std::uint64_t n);   // basic_string::_M_append
RawString* sub_140acf670(RawString* s, std::uint64_t pos, std::uint64_t n1, const char* src,
                         std::uint64_t n2);                                 // basic_string::_M_replace
void sub_140075c40(RawString* s, const char* src, void* alloc);             // basic_string(const char*, alloc)
void sub_140077b60(RawString* s, std::uint32_t len, std::uint64_t value);   // to_string digits writer

// original code
char* sub_140008d50();                                                      // app singleton getter
void sub_140005810(Fixture140005810* self);                                 // harness fixture constructor
void sub_140298a90(Fixture140005810* self);                                 // harness fixture destructor
void sub_140297e00(Fixture140005810* self);
std::uint8_t sub_14029f8f0(Fixture140005810* fx, const RawString* text, Obj29f8f0* obj, void* r9,
                           std::int32_t one, void* entity);
std::uint8_t sub_1402acfe0(Fixture140005810* fx, RawString* out);
void sub_140082e60(void* p);
void sub_14007d7e0(void** holder);                                          // entity holder destructor
void sub_1405ea620(void* entity, const RawString* name);                    // entity constructor (0xf8 bytes)
void sub_1405f0550(void* entity);                                           // entity destructor
void* sub_1405e9310(void* entity, const RawString* name);                   // find child entity by name
void sub_1405e9590(void* entity, const RawString* name);                    // call entity function by name
void* sub_1405faaa0(Vec2f* out, void* entity);
void* sub_1405fa930(Vec2f* out, void* entity);
void* sub_1405faf30(Vec2f* out, void* entity, std::uint64_t* arg);
void sub_140501240(void* menu, void* scroll, void* child, Vec2f* delta, RawStdFunction* f2,
                   RawStdFunction* f1, const char* name);
void sub_1404e9520(std::uint8_t ok, const char* name);                      // harness check report
void sub_1405d1960(void* self);                                             // timer step
void sub_1405d8400(void* self);                                             // global tick
void sub_1402b1b10(void* p);
void sub_1404af100();
void sub_1404a7190(void* entity);
std::uint64_t sub_1402b39b0(void* p);
void sub_1405e3160();
std::uint64_t sub_1404b7080(float x, float y);                              // read back pixel colour
std::uint64_t sub_1404f3370(char* owner, RawString* text, void* arg, std::int32_t kind);
void sub_1404f2bb0(char* owner, RawString* text);
void sub_1404f29b0(RawVecQ* out, void* entity, std::uint64_t id);
char* sub_1404ea6d0(std::uint64_t p);
// std::function invokers stored by 0x140502cc0
void sub_1405139b0();
void sub_140511bb0();
}

namespace gt::testharness {

namespace {

constexpr std::uint64_t kStrMax = 0x7ffffffffffffffeull;

inline const char* AppendErr() { return GB_GP(const char, 0x140c6fd80); }  // "basic_string::append"

inline void StrDispose(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

inline void StrInitEmpty(RawString* s) {
    s->p = s->buf;
    s->buf[0] = 0;
    s->n = 0;
}

// std::string(1, c) as inlined here: reserve(1), store c and the terminator.
inline void StrInitChar(RawString* s, char c) {
    StrInitEmpty(s);
    sub_140ad2260(s, 1);
    s->p[0] = c;
    s->p[1] = 0;
    s->n = 1;
}

struct StrGuard {
    RawString* s;
    bool armed;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

// std::string(std::move(*src)): SSO copy of ((len + 1) & 63) bytes.
inline void StrMoveFrom63(RawString* dst, RawString* src) {
    dst->p = dst->buf;
    if (src->p != src->buf) {
        dst->p = src->p;
        dst->cap = src->cap;
    } else {
        std::uint32_t cnt = static_cast<std::uint32_t>(src->n + 1) & 0x3f;
        for (std::uint32_t i = 0; i < cnt; ++i) dst->buf[i] = src->buf[i];
    }
    dst->n = src->n;
    src->n = 0;
    src->buf[0] = 0;
    src->p = src->buf;
}

// std::string(std::move(*src)): SSO copy of (len + 1) bytes (rep movsb).
inline void StrMoveFromRep(RawString* dst, RawString* src) {
    dst->p = dst->buf;
    if (src->p != src->buf) {
        dst->p = src->p;
        dst->cap = src->cap;
    } else {
        std::memcpy(dst->buf, src->buf, static_cast<std::uint32_t>(src->n) + 1u);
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
    Fixture140005810* fx;
    bool armed;
    ~FixtureGuard() {
        if (armed) sub_140298a90(fx);
    }
};

struct HolderGuard {
    void** holder;
    bool armed;
    ~HolderGuard() {
        if (armed) sub_14007d7e0(holder);
    }
};

struct ObjGuard {
    Obj29f8f0* o;
    bool armed;
    ~ObjGuard() {
        if (armed) sub_140082e60(&o->tail_08);
    }
};

struct DeleteGuard {
    void* p;
    std::uint64_t size;
    bool armed;
    ~DeleteGuard() {
        if (armed) sub_140af1ff0(p, size);
    }
};

struct VecGuard {
    RawVecQ* v;
    bool armed;
    ~VecGuard() {
        if (armed && v->begin != nullptr)
            sub_140af1ff0(v->begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) -
                                                              reinterpret_cast<char*>(v->begin)));
    }
};

// std::__detail::__to_chars_len(value, 10)
inline std::uint32_t DecimalLen(std::uint64_t v) {
    std::uint32_t n = 1;
    for (;;) {
        if (v < 10) return n;
        if (v < 100) return n + 1;
        if (v < 1000) return n + 2;
        if (v < 10000) return n + 3;
        v /= 10000u;
        n += 4;
    }
}

}  // namespace

// 0x140502cc0: "ordinary opening" harness case.
void sub_140502cc0() {
    void* entity = sub_140af2030(0xf8);
    alignas(16) Fixture140005810 fx;
    {
        DeleteGuard gdel{entity, 0xf8, true};
        RawString* name = reinterpret_cast<RawString*>(&fx);  // temporary lives in the fixture's slot
        Obj29f8f0 dummy;
        sub_140075c40(name, GB_GP(const char, 0x140c7077e), &dummy);  // "OrdinaryOpeningFixture"
        StrGuard gn{name, true};
        sub_1405ea620(entity, name);
        gdel.armed = false;
        gn.armed = false;
        StrDispose(name);
    }
    void* holder = entity;
    HolderGuard gholder{&holder, true};

    sub_140005810(&fx);
    FixtureGuard gfx{&fx, true};

    Obj29f8f0 obj;
    obj.q_00 = 0;
    obj.tail_08[0] = 0;
    obj.tail_08[1] = 0;
    obj.tail_08[2] = 0;
    obj.tail_08[3] = 0;
    ObjGuard gobj{&obj, true};

    RawString s;
    StrInitEmpty(&s);
    StrGuard gs{&s, true};

    std::uint8_t c = 0x30;
    do {
        // s += "add_textbox|Ordinary opening text row " + string(1, c) + "|left|\n"
        {
            RawString t;
            StrInitEmpty(&t);
            StrGuard gt{&t, true};
            sub_140ad2260(&t, 1);
            t.p[0] = static_cast<char>(c);
            t.p[1] = 0;
            t.n = 1;
            RawString* r = sub_140acf670(&t, 0, 0, GB_GP(const char, 0x140c707d8), 0x26);
            RawString u;
            StrMoveFrom63(&u, r);
            StrGuard gu{&u, true};
            if (u.n + 0x8000000000000008ull <= 6) sub_140b99a30(AppendErr());
            r = sub_140ad2390(&u, GB_GP(const char, 0x140c70795), 7);  // "|left|\n"
            RawString v;
            StrMoveFrom63(&v, r);
            StrGuard gv{&v, true};
            if (kStrMax - s.n < v.n) sub_140b99a30(AppendErr());
            sub_140ad2390(&s, v.p, v.n);
            gv.armed = false;
            StrDispose(&v);
            gu.armed = false;
            StrDispose(&u);
            gt.armed = false;
            StrDispose(&t);
        }
        // s += "add_button|ordinary_" + string(1, c) + "|Ordinary button " + string(1, c)
        //      + "|noflags|0|0|\n"
        {
            RawString cs;
            StrInitChar(&cs, static_cast<char>(c));
            StrGuard gcs{&cs, true};
            RawString t;
            StrInitEmpty(&t);
            StrGuard gt{&t, true};
            sub_140ad2260(&t, 1);
            t.p[0] = static_cast<char>(c);
            t.p[1] = 0;
            t.n = 1;
            RawString* r = sub_140acf670(&t, 0, 0, GB_GP(const char, 0x140c7079d), 0x14);
            RawString u;
            StrMoveFrom63(&u, r);
            StrGuard gu{&u, true};
            if (u.n + 0x8000000000000012ull <= 0x10) sub_140b99a30(AppendErr());
            r = sub_140ad2390(&u, GB_GP(const char, 0x140c707b2), 0x11);  // "|Ordinary button "
            RawString e;
            StrMoveFrom63(&e, r);
            StrGuard ge{&e, true};

            // operator+(string&& e, string&& cs)
            std::uint64_t sum = e.n + cs.n;
            std::uint64_t lcap = (e.p == e.buf) ? 15u : e.cap;
            std::uint64_t rcap = (cs.p == cs.buf) ? 15u : cs.cap;
            RawString a;
            if (sum > lcap && sum <= rcap) {
                r = sub_140acf670(&cs, 0, 0, e.p, e.n);
                StrMoveFromRep(&a, r);
            } else {
                if (kStrMax - e.n < cs.n) sub_140b99a30(AppendErr());
                r = sub_140ad2390(&e, cs.p, cs.n);
                StrMoveFrom63(&a, r);
            }
            StrGuard ga{&a, true};
            if (a.n + 0x800000000000000full <= 0xd) sub_140b99a30(AppendErr());
            r = sub_140ad2390(&a, GB_GP(const char, 0x140c707c4), 0xe);  // "|noflags|0|0|\n"
            RawString w;
            StrMoveFrom63(&w, r);
            StrGuard gw{&w, true};
            if (kStrMax - s.n < w.n) sub_140b99a30(AppendErr());
            sub_140ad2390(&s, w.p, w.n);
            gw.armed = false;
            StrDispose(&w);
            ga.armed = false;
            StrDispose(&a);
            ge.armed = false;
            StrDispose(&e);
            gu.armed = false;
            StrDispose(&u);
            gt.armed = false;
            StrDispose(&t);
            gcs.armed = false;
            StrDispose(&cs);
        }
        ++c;
    } while (c != 0x3a);

    if (s.n + 0x800000000000002dull <= 0x2b) sub_140b99a30(AppendErr());
    sub_140ad2390(&s, GB_GP(const char, 0x140c70800), 0x2c);  // "end_dialog|ordinary_opening_clip|Cancel|OK|\n"
    std::uint8_t ok = sub_14029f8f0(&fx, &s, &obj, nullptr, 1, holder);
    sub_1404e9520(ok, GB_GP(const char, 0x140c70830));

    RawString t;
    RawString u;
    Vec2f pos;
    void* menu;
    void* scroll;
    {
        sub_140075c40(&t, GB_GP(const char, 0x140c70876), &u);  // "GenericDialog"
        StrGuard gt{&t, true};
        menu = sub_1405e9310(holder, &t);
        gt.armed = false;
        StrDispose(&t);
    }
    {
        sub_140075c40(&t, GB_GP(const char, 0x140c70884), &u);  // "scroll"
        StrGuard gt{&t, true};
        scroll = sub_1405e9310(holder, &t);
        gt.armed = false;
        StrDispose(&t);
    }
    {
        sub_140075c40(&u, GB_GP(const char, 0x140c7088b), &pos);  // "_button_ordinary_0"
        StrGuard gu{&u, true};
        if (sub_1405e9310(holder, &u) != nullptr) {
            RawString d;
            sub_140075c40(&t, GB_GP(const char, 0x140c7089e), &d);  // "button_ok"
            StrGuard gt{&t, true};
            void* ok_btn = sub_1405e9310(holder, &t);
            sub_1404e9520(ok_btn != nullptr ? 1 : 0, GB_GP(const char, 0x140c708a8));
            gt.armed = false;
            sub_140acf650(&t);
        } else {
            sub_1404e9520(0, GB_GP(const char, 0x140c708a8));
        }
        gu.armed = false;
        StrDispose(&u);
    }

    sub_1405faaa0(&pos, scroll);

    RawStdFunction f1;  // rsp+0xe0
    f1.storage[0] = reinterpret_cast<std::uint64_t>(&holder);
    f1.storage[1] = reinterpret_cast<std::uint64_t>(&fx);
    f1.manager = GB_G(StdFunctionManager, 0x140c717b8);  // sub_140511320
    f1.invoker = reinterpret_cast<void*>(&sub_1405139b0);
    FnGuard gf1{&f1, true};
    RawStdFunction f2;  // rsp+0x100
    f2.storage[0] = reinterpret_cast<std::uint64_t>(&holder);
    f2.storage[1] = reinterpret_cast<std::uint64_t>(&fx);
    f2.manager = GB_G(StdFunctionManager, 0x140c717c0);  // sub_1405112e0
    f2.invoker = reinterpret_cast<void*>(&sub_140511bb0);
    FnGuard gf2{&f2, true};

    Vec2f delta;
    delta.x = (GB_G(float, 0x140c717b0) + pos.x) + pos.x;  // 10.0f
    delta.y = pos.y + pos.y;

    {
        RawString d;
        sub_140075c40(&t, GB_GP(const char, 0x140c708ec), &d);  // "scroll_child"
        StrGuard gt{&t, true};
        void* child = sub_1405e9310(holder, &t);
        sub_140501240(menu, scroll, child, &delta, &f2, &f1, GB_GP(const char, 0x140c708f9));
        gt.armed = false;
        StrDispose(&t);
    }
    gf2.armed = false;
    FnDestroy(&f2);
    gf1.armed = false;
    FnDestroy(&f1);

    StrInitEmpty(&t);
    {
        StrGuard gt{&t, true};
        std::uint8_t ok3;
        if (fx.ptr_1f8 != nullptr && *fx.ptr_1f8 != 0 && fx.flag_238 == 0)
            ok3 = static_cast<std::uint8_t>(sub_1402acfe0(&fx, &t) ^ 1);
        else
            ok3 = 0;
        sub_1404e9520(ok3, GB_GP(const char, 0x140c70910));
        sub_140297e00(&fx);
        gt.armed = false;
        StrDispose(&t);
    }

    gs.armed = false;
    StrDispose(&s);
    gobj.armed = false;
    sub_140082e60(&obj.tail_08);
    gfx.armed = false;
    sub_140298a90(&fx);
    gholder.armed = false;
    if (holder != nullptr) {
        sub_1405f0550(holder);
        sub_140af1ff0(holder, 0xf8);
    }
}

// 0x140503b30: clear to black, clear to grey `level`, draw the entity tree at
// (*self)+0x30 and the sub-object at (*self)+0x38.
std::uint64_t sub_140503b30(char** self, float level) {
    using DisableFn = void (*)(std::uint32_t);
    using ClearColorFn = void (*)(float, float, float, float);
    using ClearFn = void (*)(std::uint32_t);
    sub_1405e3160();
    GB_G(DisableFn, 0x140df4de8)(0xc11);  // glDisable(GL_SCISSOR_TEST)
    ClearColorFn clear_color = GB_G(ClearColorFn, 0x140df4da8);
    ClearFn clear = GB_G(ClearFn, 0x140df4da0);
    clear_color(0.0f, 0.0f, 0.0f, 1.0f);
    clear(0x4000);
    clear_color(level, level, level, 1.0f);
    clear(0x4000);
    sub_1404a7190(GB_FIELD(void*, *self, 0x30));
    return sub_1402b39b0(*self + 0x38);
}

// 0x140503bc0: lambda opening an "add_native_outro_<n>" dialog.
std::uint64_t sub_140503bc0(Closure140503bc0* cl) {
    char* owner = cl->owner;
    std::uint64_t n = GB_FIELD(std::uint64_t, owner, 0x570) + 1;
    GB_FIELD(std::uint64_t, owner, 0x570) = n;
    std::uint32_t len = DecimalLen(n);

    RawString t;
    StrInitEmpty(&t);
    RawString name;
    {
        StrGuard gt{&t, true};
        sub_140077b60(&t, len, n);
        RawString* r = sub_140acf670(&t, 0, 0, GB_GP(const char, 0x140c70963), 0x11);  // "add_native_outro_"
        StrMoveFromRep(&name, r);
        gt.armed = false;
        StrDispose(&t);
    }
    StrGuard gname{&name, true};

    std::uint64_t* out = cl->out_8;
    *out = sub_1404f3370(cl->owner, &name, cl->arg_10, 0x49);
    owner = cl->owner;
    {
        StrInitEmpty(&t);
        StrGuard gt{&t, true};
        sub_140ad2260(&t, name.n + 0x37);
        if (kStrMax - t.n < name.n) sub_140b99a30(AppendErr());
        sub_140ad2390(&t, name.p, name.n);
        if (t.n + 0x8000000000000038ull <= 0x36) sub_140b99a30(AppendErr());
        sub_140ad2390(&t, GB_GP(const char, 0x140c70978), 0x37);  // "|closing_action|\nend_dialog|lua_9_1|||\n..."
        sub_1404f2bb0(owner, &t);
        gt.armed = false;
        StrDispose(&t);
    }

    char* o2 = cl->owner;
    sub_1405d1960(sub_140008d50() + 0x1c0);
    void* tick = GB_G(void*, 0x140d04a50);
    sub_1405d8400(tick);
    sub_1405d1960(sub_140008d50() + 0x1c0);
    sub_1405d8400(tick);
    {
        t.p = t.buf;
        std::memcpy(t.buf, "OnUpdate", 8);
        t.buf[8] = 0;
        t.n = 8;
        StrGuard gt{&t, true};
        sub_1405e9590(GB_FIELD(void*, o2, 0x30), &t);
        gt.armed = false;
        StrDispose(&t);
    }
    sub_1402b1b10(o2 + 0x38);

    char* o3 = cl->owner;
    sub_1404af100();
    sub_1404a7190(GB_FIELD(void*, o3, 0x30));
    sub_1402b39b0(o3 + 0x38);
    sub_1405e3160();

    RawVecQ vec;
    sub_1404f29b0(&vec, GB_FIELD(void*, cl->owner, 0x30), *cl->out_8);
    std::uint64_t result;
    {
        VecGuard gv{&vec, true};
        std::uint8_t ok = 0;
        if (reinterpret_cast<char*>(vec.end) - reinterpret_cast<char*>(vec.begin) == 8)
            ok = GB_FIELD(std::uint64_t, sub_1404ea6d0(*vec.begin), 0x220) == 5;
        sub_1404e9520(ok, GB_GP(const char, 0x140c709b0));
        gv.armed = false;
    }
    result = *vec.begin;
    sub_140af1ff0(vec.begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(vec.cap) -
                                                         reinterpret_cast<char*>(vec.begin)));
    gname.armed = false;
    StrDispose(&name);
    return result;
}

// 0x140506240: colour at the centre of the entity's rectangle.
std::uint64_t sub_140506240(void* entity) {
    Vec2f size;
    sub_1405fa930(&size, entity);
    const float half = GB_G(float, 0x140c716c4);  // 0.5f
    float hy = size.y * half;
    float hx = half * size.x;
    std::uint64_t zero = 0;
    Vec2f pos;
    sub_1405faf30(&pos, entity, &zero);
    return sub_1404b7080(hx + pos.x, hy + pos.y);
}

// 0x1405062c0: out[row * 10 + col] = colour at (pos + (col, row) + 0.5).
std::uint32_t* sub_1405062c0(std::uint32_t* out, void* entity) {
    std::uint64_t zero = 0;
    Vec2f pos;
    sub_1405faf30(&pos, entity, &zero);
    const float half = GB_G(float, 0x140c716c4);  // 0.5f
    std::uint32_t* row_out = out;
    for (std::int32_t row = 0; row != 8; ++row) {
        float fy = static_cast<float>(row);
        for (std::int64_t col = 0; col != 10; ++col) {
            float x = (static_cast<float>(static_cast<std::int32_t>(col)) + pos.x) + half;
            float y = (pos.y + fy) + half;
            row_out[col] = static_cast<std::uint32_t>(sub_1404b7080(x, y));
        }
        row_out += 10;
    }
    return out;
}

}  // namespace gt::testharness

GB_HOOK(0x140502cc0, gt::testharness::sub_140502cc0)
GB_HOOK(0x140503b30, gt::testharness::sub_140503b30)
GB_HOOK(0x140503bc0, gt::testharness::sub_140503bc0)
GB_HOOK(0x140506240, gt::testharness::sub_140506240)
GB_HOOK(0x1405062c0, gt::testharness::sub_1405062c0)
