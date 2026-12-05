// Batch gt-0325 (index 324): 0x1404ec6b0 .. 0x1404f6e9c.
//
// Lua dialog image / image-button native verification harness helpers:
// GPU pixel check ("Lua dialog image pixel %.1f,%.1f expected ..."),
// "LuaDialogComponent:<id>" lookup, GenericDialog image-row driver steps,
// image-button centre / buttonStyle checks, "test.native_texture" register
// helpers, a callback-set copy constructor and the render-clear step.
//
// Translated from rebuild-asm/text/chunks/1404ec6b0.asm (Hex-Rays dropped the
// xmm arguments of sub_1404eb590 / sub_1404ebb50 and the r8 argument of the
// to_string helper; the assembly is followed).  std::string / std::function
// objects are handled on their raw layout with the ORIGINAL out-of-line
// members, exactly as the binary does.  Landing pads are reproduced with
// guard objects in the original destruction order.
//
// Not converted here (see manifest): 0x1404ec6b0, 0x1404f3a10, 0x1404f45d0,
// 0x1404f52f0 (very large harness bodies, deferred to an asm-level pass).

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_324_types.hpp"

using gt::testharness::b324::FnSlot;
using gt::testharness::b324::HarnessCallbackSet;
using gt::testharness::b324::ImageDialogFixture;
using gt::testharness::b324::RawStr;
using gt::testharness::b324::Vec2f;
using gt::testharness::b324::VecRaw;

extern "C" {
// runtime (bound to the original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                       // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                               // __cxa_allocate_exception
void sub_140af2410(void* exc);                                         // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);   // __cxa_throw
void sub_140abd5c0(void* self, const char* what);                      // std::runtime_error(const char*)
void sub_140abd840(void* self);                                        // ~runtime_error
void sub_140acf650(void* str);                                         // string::_M_dispose
void sub_140ad2260(RawStr* s, std::uint64_t n);                        // string::reserve
void sub_140ad2390(RawStr* s, const char* p, std::uint64_t n);         // string::_M_append
char* sub_140ad2550(RawStr* s, std::uint64_t* cap, std::uint64_t old); // string::_M_create
RawStr* sub_140acf670(RawStr* s, std::uint64_t pos, std::uint64_t len1,
                      const char* p, std::uint64_t len2);              // string::_M_replace
[[noreturn]] void sub_140b99a30(const char* what);                     // std::__throw_length_error
void sub_140075c40(RawStr* s, const char* p, void* alloc);             // string(const char*, const alloc&)
void sub_140077b60(RawStr* s, std::uint64_t len, std::uint64_t value); // to_string body (resize + digits)
void sub_1400057b0(void* ctrl);                                        // _Sp_counted_base::_M_release

// game code
std::uint64_t sub_1404b7080(float x, float y);
void sub_140305160(const char* fmt, ...);
std::uint64_t sub_1404f27e0(float x, float y, int r, int g, int b);
void sub_1405faf30(Vec2f* out, void* obj, const Vec2f* in);
void sub_1405fa930(Vec2f* out, void* obj);
void sub_1405ea100(void* obj, VecRaw* out, RawStr* name);
void sub_140297e00(void* driver);
std::uint8_t sub_14029f8f0(void* driver, void* arg, void* input, int a4, int a5, void* gui);
void* sub_140008d50();
void sub_1405d1960(void* p);
void sub_1405d8400(void* p);
void sub_1405e9590(void* gui, RawStr* name);
std::uint64_t sub_1402b1b10(void* driver);
std::uint8_t sub_1402acfe0(void* driver, RawStr* out);
void sub_1402ade20(Vec2f* out, void* driver, RawStr* name);
void sub_1404e9520(int ok, const char* what);
void* sub_1405e9310(void* gui, RawStr* name);
void* sub_1405e98f0(void* entity, RawStr* name);
std::uint8_t* sub_1405cfad0(void* vars, RawStr* name);
void sub_140088ca0(void* sig, void* var);
void sub_1404ea8e0();
std::uint64_t sub_1404eb590(void* gui, float x, float y, int mode);
std::uint64_t sub_1404ebb50(void* gui, float x, float y, int mode);
std::uint64_t sub_1406b8f00(void* reg, RawStr* name, std::uint64_t a3, std::uint64_t a4, std::uint64_t a5);
std::uint64_t sub_1405e3160();
void sub_1404a7190(void* gui);
void sub_1402b39b0(void* driver);
}

namespace gt::testharness {

namespace {

struct StrGuard {
    RawStr* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

inline void StrInitEmpty(RawStr* s) {
    s->buf[0] = 0;
    s->p = s->buf;
    s->n = 0;
}

inline void StrDispose(RawStr* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// SSO literal of 8 characters, as the binary stores it (one qword + NUL).
inline void StrInit8(RawStr* s, const char (&lit)[9]) {
    s->p = s->buf;
    std::memcpy(s->buf, lit, 8);
    s->buf[8] = 0;
    s->n = 8;
}

inline std::int32_t* CounterPtr() { return GB_G(std::int32_t*, 0x140d04ee0); }

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc};
        sub_140abd5c0(exc, what);
        g.e = nullptr;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// Builds "_button_" + name into s (string reserve/append with the inlined
// length checks, throwing length_error("basic_string::append")).
inline void BuildButtonName(RawStr* s, const char* p, std::uint64_t n) {
    sub_140ad2260(s, n + 8);
    if (s->n + 0x8000000000000009ull <= 7) sub_140b99a30(GB_GP(const char, 0x140c6e2f7));
    sub_140ad2390(s, GB_GP(const char, 0x140c6e30c), 8);  // "_button_"
    if (0x7ffffffffffffffeull - s->n < n) sub_140b99a30(GB_GP(const char, 0x140c6e2f7));
    sub_140ad2390(s, p, n);
}

// The "pump twice" step used by the harness (frame pump of the app object).
inline void PumpTwice(void* refptr) {
    sub_1405d1960(static_cast<char*>(sub_140008d50()) + 0x1c0);
    sub_1405d8400(refptr);
    sub_1405d1960(static_cast<char*>(sub_140008d50()) + 0x1c0);
    sub_1405d8400(refptr);
}

}  // namespace

// 0x1404f27e0: compare the GPU pixel at (x, y) with an expected RGB (+-2).
std::uint64_t CheckDialogImagePixel(float x, float y, int r, int g, int b) {
    std::uint64_t px = sub_1404b7080(x, y);
    std::uint32_t e = static_cast<std::uint32_t>(px);
    std::uint32_t pr = e & 0xff;
    std::uint32_t pg = (e >> 8) & 0xff;
    std::uint32_t pb = (e >> 16) & 0xff;
    std::int32_t d = static_cast<std::int32_t>(pr) - r;
    if (d < 0) d = -d;
    if (d <= 2) {
        d = static_cast<std::int32_t>(pg) - g;
        if (d < 0) d = -d;
        if (d <= 2) {
            d = static_cast<std::int32_t>(pb) - b;
            if (d < 0) d = -d;
            if (d <= 2) {
                ++GB_G(std::int32_t, 0x140defd20);
                return px;
            }
        }
    }
    std::uint32_t pa = e >> 24;
    sub_140305160(GB_GP(const char, 0x140c6dce0), static_cast<double>(x), static_cast<double>(y), r, g, b,
                  pr, pg, pb, pa);  // "Lua dialog image pixel %.1f,%.1f expected %d,%d,%d got %u,%u,%u,%u"
    ++GB_G(std::int32_t, 0x140defd20);
    ThrowRuntimeError(GB_GP(const char, 0x140c6dd28));  // "actual dialog image GPU pixel mismatch"
}

// 0x1404f2920: pixel check at 0.33/0.1 of the image rect (expects 64,192,255).
std::uint64_t CheckDialogImageCenterPixel(void**** cap) {
    Vec2f size;
    size.x = 0.0f;
    size.y = 0.0f;
    Vec2f pos;
    sub_1405faf30(&pos, ***cap, &size);
    sub_1405fa930(&size, ***cap);
    float y = 0.1f * size.y;
    float x = 0.33f * size.x;
    y = y + pos.y;
    x = x + pos.x;
    return sub_1404f27e0(x, y, 0x40, 0xc0, 0xff);
}

// 0x1404f29b0: returns (by hidden pointer) the vector produced for
// "LuaDialogComponent:" + to_string(id).
VecRaw* FindLuaDialogComponent(VecRaw* out, void* obj, std::uint64_t id) {
    out->cap = nullptr;
    out->begin = nullptr;
    out->end = nullptr;
    struct VecGuard {
        VecRaw* v;
        bool armed;
        ~VecGuard() {
            if (armed && v->begin != nullptr) sub_140af1ff0(v->begin, static_cast<std::uint64_t>(v->cap - v->begin));
        }
    } vg{out, true};

    std::uint32_t len;
    if (id <= 9) {
        len = 1;
    } else {
        std::uint64_t v = id;
        std::uint32_t k = 1;
        for (;;) {
            if (v <= 0x63) {
                len = k + 1;
                break;
            }
            if (v <= 0x3e7) {
                len = k + 2;
                break;
            }
            if (v <= 0x270f) {
                len = k + 3;
                break;
            }
            k += 4;
            if (v <= 0x1869f) {
                len = k;
                break;
            }
            v = v / 10000;
        }
    }
    RawStr s;
    StrInitEmpty(&s);
    sub_140077b60(&s, len, id);
    StrGuard gs{&s};
    RawStr* r = sub_140acf670(&s, 0, 0, GB_GP(const char, 0x140c6e2a0), 0x13);  // "LuaDialogComponent:"

    RawStr t;  // std::move(*r)
    t.p = t.buf;
    std::uint64_t rlen;
    if (r->p != r->buf) {
        t.p = r->p;
        t.cap = r->cap;
        rlen = r->n;
    } else {
        rlen = r->n;
        std::uint32_t cnt = static_cast<std::uint32_t>(rlen + 1) & 0x3f;
        for (std::uint32_t i = 0; i < cnt; ++i) t.buf[i] = r->buf[i];
    }
    r->p = r->buf;
    r->buf[0] = 0;
    r->n = 0;
    t.n = rlen;
    StrGuard gt{&t};
    sub_1405ea100(obj, out, &t);
    gt.armed = false;
    StrDispose(&t);
    gs.armed = false;
    StrDispose(&s);
    vg.armed = false;
    return out;
}

// 0x1404f2bb0: start the GenericDialog image rows driver; throws when the
// rows are not placed among ordinary controls.
std::int32_t* StartGenericDialogImageRows(ImageDialogFixture* self, void* arg) {
    sub_140297e00(self->driver_38);
    VecRaw* v = self->replies_550;
    std::uint8_t* b = v->begin;
    std::uint8_t* e = v->end;
    if (b != e) {
        for (std::uint8_t* it = b; it != e; it += 0x20) {
            RawStr* s = reinterpret_cast<RawStr*>(it);
            if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
        }
        v->end = b;
    }
    std::uint8_t ok = sub_14029f8f0(self->driver_38, arg, self->input_528, 0, 0, self->gui_30);
    std::int32_t* counter = CounterPtr();
    ++*counter;
    if (ok == 0)
        ThrowRuntimeError(GB_GP(const char, 0x140c6e2b8));  // "actual GenericDialog starts image rows among ordinary controls"
    return counter;
}

// 0x1404f2cb0: pump twice, send "OnUpdate" to the GUI, step the driver.
std::uint64_t PumpAndUpdate(ImageDialogFixture* self) {
    void* refptr = nullptr;
    sub_1405d1960(static_cast<char*>(sub_140008d50()) + 0x1c0);
    refptr = GB_G(void*, 0x140d04a50);
    sub_1405d8400(refptr);
    sub_1405d1960(static_cast<char*>(sub_140008d50()) + 0x1c0);
    sub_1405d8400(refptr);
    RawStr s;
    StrInit8(&s, "OnUpdate");
    {
        StrGuard g{&s};
        sub_1405e9590(self->gui_30, &s);
        g.armed = false;
    }
    StrDispose(&s);
    return sub_1402b1b10(self->driver_38);
}

// 0x1404f2d70: throws runtime_error(what) if the dialog has already replied
// or a reply is pending.
void ExpectNoDialogReply(ImageDialogFixture* self, const char* what) {
    VecRaw* v = self->replies_550;
    RawStr s;
    StrInitEmpty(&s);
    StrGuard g{&s};
    if (v->begin != v->end) {
        ++*CounterPtr();
        ThrowRuntimeError(what);
    }
    if (sub_1402acfe0(self->driver_38, &s) != 0) {
        ++*CounterPtr();
        ThrowRuntimeError(what);
    }
    ++*CounterPtr();
    g.armed = false;
    StrDispose(&s);
}

// 0x1404f2e60: image button native centre + press-and-release style checks,
// then press it.
std::uint64_t CheckAndPressImageButton(ImageDialogFixture* self, const RawStr* name) {
    Vec2f c;
    {
        RawStr s;
        StrInitEmpty(&s);
        StrGuard g{&s};
        BuildButtonName(&s, name->p, name->n);
        sub_1402ade20(&c, self->driver_38, &s);
        g.armed = false;
        StrDispose(&s);
    }
    float x = c.x;
    if (!(3.4028234663852886e+38f >= std::fabs(x))) {
        sub_1404e9520(0, GB_GP(const char, 0x140c6e318));  // "server logical image button has actual native center"
    } else {
        int ok = 0;
        if (x > 0.0f) ok = c.y > 0.0f;
        sub_1404e9520(ok, GB_GP(const char, 0x140c6e318));
    }
    void* gui = self->gui_30;
    void* w;
    {
        std::uint64_t n = name->n;
        RawStr s;
        s.p = s.buf;
        const char* p = name->p;
        s.buf[0] = 0;
        s.n = 0;
        StrGuard g{&s};
        BuildButtonName(&s, p, n);
        w = sub_1405e9310(gui, &s);
        g.armed = false;
        StrDispose(&s);
    }
    if (w == nullptr) {
        sub_1404e9520(0, GB_GP(const char, 0x140c6e350));  // "image button uses real SDK press-and-release selection style"
    } else {
        RawStr s30;
        StrInit8(&s30, "Button2D");
        StrGuard g30{&s30};
        if (sub_1405e98f0(w, &s30) == nullptr) {
            sub_1404e9520(0, GB_GP(const char, 0x140c6e350));
        } else {
            char a1, a2;
            RawStr s50;
            sub_140075c40(&s50, GB_GP(const char, 0x140c6e38d), &a1);  // "Button2D"
            StrGuard g50{&s50};
            void* w2 = sub_1405e98f0(w, &s50);
            RawStr s70;
            sub_140075c40(&s70, GB_GP(const char, 0x140c6e396), &a2);  // "buttonStyle"
            StrGuard g70{&s70};
            std::uint8_t* var = sub_1405cfad0(static_cast<char*>(w2) + 0x40, &s70);
            bool check_style = true;
            if (*reinterpret_cast<std::int32_t*>(var) == 0) {
                *reinterpret_cast<std::int32_t*>(var) = 5;
                *reinterpret_cast<std::int32_t*>(var + 0x10) = 0;
                void* sig = *reinterpret_cast<void**>(var + 0x40);
                if (sig == nullptr) {
                    check_style = false;
                } else {
                    sub_140088ca0(*reinterpret_cast<void**>(static_cast<char*>(sig) + 8), var);
                }
            }
            if (check_style && *reinterpret_cast<std::int32_t*>(var + 0x10) == 2)
                sub_1404e9520(1, GB_GP(const char, 0x140c6e350));
            else
                sub_1404e9520(0, GB_GP(const char, 0x140c6e350));
            g70.armed = false;
            StrDispose(&s70);
            g50.armed = false;
            StrDispose(&s50);
        }
        g30.armed = false;
        StrDispose(&s30);
    }
    sub_1404ea8e0();
    sub_1404ea8e0();
    return sub_1404eb590(self->gui_30, x, c.y, 0);
}

// 0x1404f3260: release the named image button at its native centre.
std::uint64_t ReleaseImageButton(ImageDialogFixture* self, const RawStr* name) {
    std::uint64_t n = name->n;
    const char* p = name->p;
    Vec2f c;
    RawStr s;
    s.buf[0] = 0;
    s.p = s.buf;
    s.n = 0;
    {
        StrGuard g{&s};
        BuildButtonName(&s, p, n);
        sub_1402ade20(&c, self->driver_38, &s);
        g.armed = false;
    }
    StrDispose(&s);
    return sub_1404ebb50(self->gui_30, c.x, c.y, 0);
}

namespace {

inline void StrInitNativeTexture(RawStr* s) {
    std::uint64_t len = 0x13;
    s->p = s->buf;
    char* d = sub_140ad2550(s, &len, 0);
    s->p = d;
    s->cap = len;
    std::memcpy(d, "test.native_texture", 0x13);
    s->p[len] = 0;
    s->n = len;
}

}  // namespace

// 0x1404f3370: register "test.native_texture" (explicit mode).
std::uint64_t RegisterNativeTexture(void* self, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4) {
    void* reg = *reinterpret_cast<void**>(static_cast<char*>(self) + 0x20);
    RawStr s;
    StrInitNativeTexture(&s);
    std::uint64_t r;
    {
        StrGuard g{&s};
        r = sub_1406b8f00(reg, &s, a4, a2, a3);
        g.armed = false;
    }
    StrDispose(&s);
    return r;
}

// 0x1404f3440: register "test.native_texture" with mode 0x11.
std::uint64_t RegisterNativeTexture11(void* self, std::uint64_t a2, std::uint64_t a3) {
    void* reg = *reinterpret_cast<void**>(static_cast<char*>(self) + 0x20);
    RawStr s;
    StrInitNativeTexture(&s);
    std::uint64_t r;
    {
        StrGuard g{&s};
        r = sub_1406b8f00(reg, &s, 0x11, a2, a3);
        g.armed = false;
    }
    StrDispose(&s);
    return r;
}

namespace {

// "OnUpdate", driver step, then the reply check used twice by 0x1404f3510.
inline void UpdateAndCheckNoReply(ImageDialogFixture* self, void* refptr, const char* what) {
    PumpTwice(refptr);
    RawStr s;
    StrInit8(&s, "OnUpdate");
    {
        StrGuard g{&s};
        sub_1405e9590(self->gui_30, &s);
        g.armed = false;
    }
    StrDispose(&s);
    sub_1402b1b10(self->driver_38);
    VecRaw* v = self->replies_550;
    StrInitEmpty(&s);
    StrGuard g{&s};
    if (v->end != v->begin) {
        sub_1404e9520(0, what);
    } else {
        std::uint8_t r = sub_1402acfe0(self->driver_38, &s);
        sub_1404e9520(static_cast<std::uint8_t>(r ^ 1), what);
    }
    g.armed = false;
    StrDispose(&s);
}

}  // namespace

// 0x1404f3510: hidden-hit regression: press and release an ineligible image
// and check that no reply is produced.
void CheckIneligibleImageNoReply(ImageDialogFixture* self, void* entity, const Vec2f* pos, const char* what) {
    sub_1404e9520(entity != nullptr, GB_GP(const char, 0x140c6e3a8));  // "hidden-hit regression retains actual image button entity"
    sub_1405d1960(static_cast<char*>(sub_140008d50()) + 0x1c0);
    void* refptr = GB_G(void*, 0x140d04a50);
    sub_1405d8400(refptr);
    sub_1405d1960(static_cast<char*>(sub_140008d50()) + 0x1c0);
    sub_1405d8400(refptr);
    sub_1404eb590(self->gui_30, pos->x, pos->y, 2);
    char* app = static_cast<char*>(sub_140008d50());
    int ok = 1;
    char* t = *reinterpret_cast<char**>(app + 0x9b8);
    if (*reinterpret_cast<std::uint8_t*>(t + 0x50) != 0) ok = *reinterpret_cast<void**>(t + 0x68) != entity;
    sub_1404e9520(ok, what);
    UpdateAndCheckNoReply(self, refptr, GB_GP(const char, 0x140c6e3e8));  // "...after a fresh nonzero-finger press"
    sub_1404ebb50(self->gui_30, pos->x, pos->y, 2);
    UpdateAndCheckNoReply(self, refptr, GB_GP(const char, 0x140c6e430));  // "...after fresh finger release"
}

// 0x1404f37d0: copy constructor of the harness callback set
// (shared_ptr, two qwords, four std::function, one qword).
std::uint64_t CopyHarnessCallbackSet(HarnessCallbackSet* dst, const HarnessCallbackSet* src) {
    dst->sp_ptr = src->sp_ptr;
    dst->sp_ctrl = src->sp_ctrl;
    std::uint8_t* ctrl = src->sp_ctrl;
    if (ctrl != nullptr) {
        if (__atomic_fetch_add(reinterpret_cast<std::int32_t*>(ctrl + 8), 1, __ATOMIC_ACQ_REL) == 0x7fffffff)
            __builtin_trap();  // ud2 (use count overflow)
    }
    dst->value_10 = src->value_10;
    dst->value_18 = src->value_18;

    struct Unwind {
        HarnessCallbackSet* d;
        int stage;  // index of the std::function being cloned, -1 when done
        ~Unwind() {
            if (stage < 0) return;
            for (int i = stage; i >= 0; --i) {
                FnSlot* f = &d->fn[i];
                if (f->manager != nullptr) f->manager(f, f, 3);
            }
            if (d->sp_ctrl != nullptr) sub_1400057b0(d->sp_ctrl);
        }
    } uw{dst, 0};

    for (int i = 0; i < 4; ++i) {
        uw.stage = i;
        FnSlot* f = &dst->fn[i];
        const FnSlot* sf = &src->fn[i];
        gt::testharness::b324::FnManager m = sf->manager;
        f->manager = nullptr;
        f->invoker = nullptr;
        std::memset(f->storage, 0, sizeof f->storage);
        if (m != nullptr) {
            m(f, sf, 2);
            f->manager = sf->manager;
            f->invoker = sf->invoker;
        }
    }
    uw.stage = -1;
    std::uint64_t v = src->value_a0;
    dst->value_a0 = v;
    return v;
}

using GlEnumFn = void (*)(std::uint32_t);
using GlClearColorFn = void (*)(float, float, float, float);

// 0x1404f4570: clear to opaque black and render one GUI frame.
std::uint64_t ClearAndRenderFrame(ImageDialogFixture* self) {
    sub_1405e3160();
    GB_G(GlEnumFn, 0x140df4de8)(0xc11);                  // glDisable(GL_SCISSOR_TEST)
    GB_G(GlClearColorFn, 0x140df4da8)(0.0f, 0.0f, 0.0f, 1.0f);  // glClearColor
    GB_G(GlEnumFn, 0x140df4da0)(0x4000);                 // glClear(GL_COLOR_BUFFER_BIT)
    sub_1404a7190(self->gui_30);
    sub_1402b39b0(self->driver_38);
    return sub_1405e3160();
}

}  // namespace gt::testharness

GB_HOOK(0x1404f27e0, gt::testharness::CheckDialogImagePixel)
GB_HOOK(0x1404f2920, gt::testharness::CheckDialogImageCenterPixel)
GB_HOOK(0x1404f29b0, gt::testharness::FindLuaDialogComponent)
GB_HOOK(0x1404f2bb0, gt::testharness::StartGenericDialogImageRows)
GB_HOOK(0x1404f2cb0, gt::testharness::PumpAndUpdate)
GB_HOOK(0x1404f2d70, gt::testharness::ExpectNoDialogReply)
GB_HOOK(0x1404f2e60, gt::testharness::CheckAndPressImageButton)
GB_HOOK(0x1404f3260, gt::testharness::ReleaseImageButton)
GB_HOOK(0x1404f3370, gt::testharness::RegisterNativeTexture)
GB_HOOK(0x1404f3440, gt::testharness::RegisterNativeTexture11)
GB_HOOK(0x1404f3510, gt::testharness::CheckIneligibleImageNoReply)
GB_HOOK(0x1404f37d0, gt::testharness::CopyHarnessCallbackSet)
GB_HOOK(0x1404f4570, gt::testharness::ClearAndRenderFrame)
