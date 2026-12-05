// Batch gt-0327 (work/batches.json index 326): gt-app functions at
// 0x1404f78c0..0x140502250, translated from rebuild-asm/text/chunks/1404f78c0.asm
// (cross-checked against out/cache/text.dis) with the ida-full Hex-Rays output
// as a hint only.
//
// Not converted in this file (left as original code, see manifest): 0x1404f78c0,
// 0x1404faa70, 0x1404fc390, 0x1404ffff0, 0x140501240.
//
// Contents: native GenericDialog / quick-exit verification helpers of the
// self-test harness (strings "native chrome keeps the original SDK dialog
// frame", "native quick exit size and hitbox scale with the viewport ...",
// "normal cancel enters the native closing animation", "closing sends exactly
// one native cancellation reply", ...), the dialog-text builders that
// concatenate "set_dialog_live|1|\n..." / "action|dialog_return\n..." strings,
// a bounded frame wait on the app timer and an RGB max-channel distance.
//
// Every check result is reported through sub_1404e9520(ok, name), every
// failed precondition increments the harness counter (*(int*)[0x140d04ee0])
// and throws std::runtime_error built by the original constructor.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_326_types.hpp"

using gt::enet::RawString;
using gt::dialogs::b326::Vec2f;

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
void sub_140ad2260(RawString* s, std::uint64_t n);                          // basic_string::reserve
RawString* sub_140ad2390(RawString* s, const char* src, std::uint64_t n);   // basic_string::_M_append
char* sub_140ad2550(RawString* s, std::uint64_t* cap, std::uint64_t old);   // basic_string::_M_create
std::uint64_t sub_140a3ac60(const RawString* s, const char* needle, std::uint64_t pos,
                            std::uint64_t n);                               // basic_string::find(const char*, pos, n)
std::uint8_t sub_140089620(const void* a, const RawString* b);              // operator==(string const&, string const&)
std::uint64_t gb_b326_strlen(const char* s) __asm__("strlen");             // CRT import (thunk 0x1409e1260)
int gb_b326_memcmp(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");  // CRT import (thunk 0x1409e1468)

// original code
char* sub_140008d50();                                                      // app singleton getter
void sub_1400111d0(void* self);                                             // app timer object constructor (0x115f0 bytes)
void sub_1405d1960(void* self);                                             // timer step
void sub_1405d8400(void* self);                                             // global tick
void sub_1404e9520(std::uint8_t ok, const char* name);                      // harness check report
void* sub_1405e9310(void* entity, const RawString* name);                   // find child entity by name
void* sub_1405e98f0(void* entity, const RawString* name);                   // find component by name
char* sub_1405cfad0(void* vars, const RawString* name);                     // variant by name
double sub_1406b1be0(double w, double h);                                   // viewport scale
void* sub_1405fa930(Vec2f* out, void* entity);                              // entity size
void* sub_1405faf30(Vec2f* out, void* entity, void** opt);                  // entity screen position
void* sub_1402ade20(Vec2f* out, void* mgr, const RawString* name);          // named element position
void sub_1402b6b50(void* self);
std::uint8_t sub_1402ad230(void* self);
std::uint8_t sub_1402acfe0(void* self, RawString* out);                     // pop next reply
}

namespace gt::dialogs {

namespace {

constexpr std::uint64_t kStrMax = 0x7ffffffffffffffeull;

inline const char* AppendErr() { return GB_GP(const char, 0x140c6fd80); }  // "basic_string::append"

inline void StrInitEmpty(RawString* s) {
    s->buf[0] = 0;
    s->p = s->buf;
    s->n = 0;
}

inline void StrDispose(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Disposes a string temporary on scope exit (normal path and unwinding).
struct StrGuard {
    RawString* s;
    ~StrGuard() { StrDispose(s); }
};

// Inlined _M_check_length for a constant length n (n >= 1), in the exact form
// the original emits: (len + (2^63 - (kStrMax - n + 1) ...)) <= n - 1.
inline void CheckConst(const RawString* s, std::uint64_t n) {
    if (s->n - (kStrMax - n + 1) <= n - 1) sub_140b99a30(AppendErr());
}

// Inlined _M_check_length for a run-time length.
inline void CheckVar(const RawString* s, std::uint64_t n) {
    if (kStrMax - s->n < n) sub_140b99a30(AppendErr());
}

// std::string(std::move(*src)) as inlined by the original (rep movsb of
// (uint32)(len + 1) bytes for the SSO case).
inline void StrMoveFrom(RawString* dst, RawString* src) {
    dst->p = dst->buf;
    if (src->p == src->buf) {
        std::uint32_t cnt = static_cast<std::uint32_t>(src->n + 1);
        for (std::uint32_t i = 0; i < cnt; ++i) dst->buf[i] = src->buf[i];
    } else {
        dst->p = src->p;
        dst->cap = src->cap;
    }
    dst->n = src->n;
    src->p = src->buf;
    src->buf[0] = 0;
    src->n = 0;
}

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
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

inline std::int32_t* HarnessCounter() { return GB_G(std::int32_t*, 0x140d04ee0); }

inline float AbsF(float v) {
    std::uint32_t b;
    std::memcpy(&b, &v, 4);
    b &= 0x7fffffffu;
    std::memcpy(&v, &b, 4);
    return v;
}

struct NewGuard {
    void* p;
    bool armed;
    ~NewGuard() {
        if (armed) sub_140af1ff0(p, 0x115f0);
    }
};

}  // namespace

// 0x1404fa930: steps the app timer until it advanced by at least `frames`
// ticks (field +0x1cc when +0x1e4 is set, else +0x1d4), at most 2000 steps;
// throws "native timer clock advances within bounded frames" otherwise.
std::uint32_t sub_1404fa930(std::uint32_t frames) {
    char* first = sub_140008d50();
    char* app = sub_140008d50();
    std::uint32_t base;
    if (app[0x1e4] != 0)
        base = GB_FIELD(std::uint32_t, first, 0x1cc);
    else
        base = GB_FIELD(std::uint32_t, first, 0x1d4);
    char** slot = GB_G(char**, 0x140d04b70);
    std::int32_t* ctr = HarnessCounter();
    void* tick = GB_G(void*, 0x140d04a50);
    std::int32_t left = 2000;
    char* a = first;  // the first comparison uses the getter result, as the original does
    for (bool reload = false;; reload = true) {
        if (reload) a = *slot;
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
        if (--left == 0) ThrowRuntimeError(GB_GP(const char, 0x140c6ef00));
        sub_1405d1960(a + 0x1c0);
        sub_1405d8400(tick);
    }
}

// 0x1404fe580: max over the three channels of |a[i] - b[i]|.
std::int32_t sub_1404fe580(const std::uint8_t* a, const std::uint8_t* b) {
    std::int32_t d0 = static_cast<std::int32_t>(a[0]) - static_cast<std::int32_t>(b[0]);
    std::int32_t r = -d0;
    if (r < 0) r = d0;
    std::int32_t d1 = static_cast<std::int32_t>(a[1]) - static_cast<std::int32_t>(b[1]);
    std::int32_t n1 = -d1;
    if (n1 >= 0) d1 = n1;
    if (r < d1) r = d1;
    std::int32_t d2 = static_cast<std::int32_t>(a[2]) - static_cast<std::int32_t>(b[2]);
    std::int32_t n2 = -d2;
    if (n2 >= 0) d2 = n2;
    if (r < d2) r = d2;
    return r;
}

// 0x1404fe5d0: "set_dialog_live|1|\n" + a3
//   + "|button_cancel|\nadd_text_input|answer|Answer|Initial|32|\nend_dialog|"
//   + a2 + "|||\n"
RawString* sub_1404fe5d0(RawString* out, const RawString* a2, const RawString* a3) {
    std::uint64_t n3 = a3->n;
    const char* p3 = a3->p;
    RawString t0;
    StrInitEmpty(&t0);
    StrGuard g0{&t0};
    sub_140ad2260(&t0, n3 + 0x13);
    CheckConst(&t0, 0x13);
    sub_140ad2390(&t0, GB_GP(const char, 0x140c6fd95), 0x13);
    CheckVar(&t0, n3);
    sub_140ad2390(&t0, p3, n3);
    CheckConst(&t0, 0x44);
    RawString* r = sub_140ad2390(&t0, GB_GP(const char, 0x140c6fdb0), 0x44);
    RawString t1;
    StrMoveFrom(&t1, r);
    StrGuard g1{&t1};
    CheckVar(&t1, a2->n);
    r = sub_140ad2390(&t1, a2->p, a2->n);
    RawString t2;
    StrMoveFrom(&t2, r);
    StrGuard g2{&t2};
    CheckConst(&t2, 4);
    r = sub_140ad2390(&t2, GB_GP(const char, 0x140c6fdf5), 4);
    StrMoveFrom(out, r);
    return out;
}

// 0x1404fe8c0: "set_dialog_live|1|\n" + a2 + "|\n" + a6 + "end_dialog|" + a3
//   + (with_buttons ? "|Cancel|OK|\n" : "|||\n") + (quick_exit ? "add_quick_exit|\n" : "")
RawString* sub_1404fe8c0(RawString* out, const RawString* a2, const RawString* a3, std::uint8_t quick_exit,
                         std::uint8_t with_buttons, const char* a6) {
    const char* tail = GB_GP(const char, 0x140c6fe0b);     // ""
    const char* buttons = GB_GP(const char, 0x140c6fe0c);  // "|Cancel|OK|\n"
    std::uint64_t n2 = a2->n;
    const char* p2 = a2->p;
    if (quick_exit != 0) tail = GB_GP(const char, 0x140c6fdfa);       // "add_quick_exit|\n"
    if (with_buttons == 0) buttons = GB_GP(const char, 0x140c6fdf5);  // "|||\n"
    RawString t0;
    StrInitEmpty(&t0);
    StrGuard g0{&t0};
    sub_140ad2260(&t0, n2 + 0x13);
    CheckConst(&t0, 0x13);
    sub_140ad2390(&t0, GB_GP(const char, 0x140c6fd95), 0x13);
    CheckVar(&t0, n2);
    sub_140ad2390(&t0, p2, n2);
    CheckConst(&t0, 2);
    RawString* r = sub_140ad2390(&t0, GB_GP(const char, 0x140c6fe19), 2);
    RawString t1;
    StrMoveFrom(&t1, r);
    StrGuard g1{&t1};
    std::uint64_t n6 = gb_b326_strlen(a6);
    CheckVar(&t1, n6);
    r = sub_140ad2390(&t1, a6, n6);
    RawString t2;
    StrMoveFrom(&t2, r);
    StrGuard g2{&t2};
    CheckConst(&t2, 0xb);
    r = sub_140ad2390(&t2, GB_GP(const char, 0x140c6fe1c), 0xb);
    RawString t3;
    StrMoveFrom(&t3, r);
    StrGuard g3{&t3};
    CheckVar(&t3, a3->n);
    r = sub_140ad2390(&t3, a3->p, a3->n);
    RawString t4;
    StrMoveFrom(&t4, r);
    StrGuard g4{&t4};
    std::uint64_t nb = gb_b326_strlen(buttons);
    CheckVar(&t4, nb);
    r = sub_140ad2390(&t4, buttons, nb);
    RawString t5;
    StrMoveFrom(&t5, r);
    StrGuard g5{&t5};
    std::uint64_t nt = gb_b326_strlen(tail);
    CheckVar(&t5, nt);
    r = sub_140ad2390(&t5, tail, nt);
    StrMoveFrom(out, r);
    return out;
}

// 0x1404feea0: returns the "GenericDialog" child of *(self+0x30) and checks it
// has a "RectRender" component ("native chrome keeps the original SDK dialog frame").
void* sub_1404feea0(char* self) {
    RawString s;
    s.p = s.buf;
    std::memcpy(s.buf, "GenericDialog", 14);
    s.n = 13;
    StrGuard g{&s};
    void* dlg = sub_1405e9310(GB_FIELD(void*, self, 0x30), &s);
    std::int32_t* ctr = HarnessCounter();
    if (dlg == nullptr) {
        *ctr += 1;
        ThrowRuntimeError(GB_GP(const char, 0x140c6fe28));
    }
    std::memcpy(s.buf, "RectRender", 11);
    s.n = 10;
    void* rect = sub_1405e98f0(dlg, &s);
    ctr = HarnessCounter();
    *ctr += 1;
    if (rect == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140c6fe28));
    return dlg;
}

// 0x1404fefe0: "native chrome draws the original quick-exit texture": the
// "button_quick_exit" child must have an "OverlayRender" whose "fileName" is
// "interface/cross.rttex".  Returns the button entity.
void* sub_1404fefe0(void* root) {
    RawString s;
    s.p = s.buf;
    std::uint64_t len = 0x11;
    StrGuard g{&s};
    char* d = sub_140ad2550(&s, &len, 0);
    s.p = d;
    s.cap = len;
    std::memcpy(d, GB_GP(const char, 0x140c716b0), 16);  // "button_quick_exi"
    d[16] = 't';
    s.p[len] = 0;
    s.n = len;
    void* button = sub_1405e9310(root, &s);
    StrDispose(&s);
    s.p = s.buf;
    const char* name = GB_GP(const char, 0x140c6fe60);
    if (button == nullptr) {
        sub_1404e9520(0, name);
        return button;
    }
    std::memcpy(s.buf, "OverlayRender", 14);
    s.n = 13;
    void* overlay = sub_1405e98f0(button, &s);
    StrDispose(&s);
    s.p = s.buf;
    if (overlay == nullptr) {
        sub_1404e9520(0, name);
        return button;
    }
    std::memcpy(s.buf, "fileName", 9);
    s.n = 8;
    char* v = sub_1405cfad0(static_cast<char*>(overlay) + 0x40, &s);
    if (GB_FIELD(std::uint64_t, v, 0x28) == 0x15) {
        int c = gb_b326_memcmp(GB_FIELD(void*, v, 0x20), GB_GP(const char, 0x140c6fe94), 0x15);
        if (c == 0)
            sub_1404e9520(1, name);
        else
            sub_1404e9520(0, name);
    } else {
        sub_1404e9520(0, name);
    }
    return button;
}

// 0x1404ff1a0: "native quick exit size and hitbox scale with the viewport ...".
void sub_1404ff1a0(void** self, void* dialog, void* button) {
    float w = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
    float h = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    float scale = static_cast<float>(sub_1406b1be0(static_cast<double>(w), static_cast<double>(h)));
    const float* base = static_cast<const float*>(self[0]);
    float sy = base[1] * scale;
    float sx = scale * base[0];
    Vec2f size_b;
    sub_1405fa930(&size_b, button);
    void* opt0 = nullptr;
    Vec2f pos_d;
    sub_1405faf30(&pos_d, dialog, &opt0);
    float pdx = pos_d.x;
    Vec2f size_d;
    sub_1405fa930(&size_d, dialog);
    float x0 = pdx + size_d.x;
    float ah = h - sy;
    float hy = 0.5f * sy;
    float aw = w - sx;
    float t1 = 0.125f * sy;
    t1 = t1 + pos_d.y;
    t1 = t1 - hy;
    float hx = 0.5f * sx;
    ah = (ah < t1) ? ah : t1;
    ah = (ah > 0.0f) ? ah : 0.0f;
    x0 = x0 - hx;
    float sx6 = sx / 6.0f;
    x0 = x0 - sx6;
    aw = (aw < x0) ? aw : x0;
    aw = (aw > 0.0f) ? aw : 0.0f;
    void* opt1 = nullptr;
    Vec2f pos_b;
    sub_1405faf30(&pos_b, button, &opt1);
    char* mgr = static_cast<char*>(self[1]);
    Vec2f hit;
    {
        RawString s;
        s.p = s.buf;
        std::uint64_t len = 0x11;
        StrGuard g{&s};
        char* d = sub_140ad2550(&s, &len, 0);
        s.p = d;
        s.cap = len;
        d[16] = 't';
        std::memcpy(d, GB_GP(const char, 0x140c716b0), 16);  // "button_quick_exi"
        s.p[len] = 0;
        s.n = len;
        sub_1402ade20(&hit, mgr + 0x38, &s);
    }
    std::uint8_t ok = 0;
    if (0.05f > AbsF(size_b.x - sx) && 0.05f > AbsF(size_b.y - sy) && 0.05f > AbsF(pos_b.x - aw) &&
        0.05f > AbsF(pos_b.y - ah) && 0.05f > AbsF(hit.x - (size_b.x * 0.5f + pos_b.x)))
        ok = 0.05f > AbsF(hit.y - (size_b.y * 0.5f + pos_b.y));
    sub_1404e9520(ok, GB_GP(const char, 0x140c6feb0));
}

// 0x1404ff480: string(a2, a3) + "|" + a4
//   + "|\nadd_label_with_icon|..." (54 bytes at 0x140c6ff10) + a5 + 28 bytes at 0x140c6ff47
RawString* sub_1404ff480(RawString* out, const char* a2, std::uint64_t a3, const RawString* a4,
                         const RawString* a5) {
    RawString t0;
    StrInitEmpty(&t0);
    StrGuard g0{&t0};
    sub_140ad2260(&t0, a3 + 1);
    CheckVar(&t0, a3);
    sub_140ad2390(&t0, a2, a3);
    CheckConst(&t0, 1);
    sub_140ad2390(&t0, GB_GP(const char, 0x140c6ff09), 1);
    CheckVar(&t0, a4->n);
    RawString* r = sub_140ad2390(&t0, a4->p, a4->n);
    RawString t1;
    StrMoveFrom(&t1, r);
    StrGuard g1{&t1};
    CheckConst(&t1, 0x36);
    r = sub_140ad2390(&t1, GB_GP(const char, 0x140c6ff10), 0x36);
    RawString t2;
    StrMoveFrom(&t2, r);
    StrGuard g2{&t2};
    CheckVar(&t2, a5->n);
    r = sub_140ad2390(&t2, a5->p, a5->n);
    RawString t3;
    StrMoveFrom(&t3, r);
    StrGuard g3{&t3};
    CheckConst(&t3, 0x1c);
    r = sub_140ad2390(&t3, GB_GP(const char, 0x140c6ff47), 0x1c);
    StrMoveFrom(out, r);
    return out;
}

// 0x1404ff850: "actual GenericDialog emits exact logical button/issued-token
// syntax/ordinary field reply" and "native image selection consumes one reply".
void sub_1404ff850(char* self, const RawString* button, const RawString* answer, const RawString* dialog_name) {
    RawString expected;
    {
        std::uint64_t n4 = dialog_name->n;
        const char* p4 = dialog_name->p;
        RawString t0;
        StrInitEmpty(&t0);
        StrGuard g0{&t0};
        sub_140ad2260(&t0, n4 + 0x21);
        CheckConst(&t0, 0x21);
        sub_140ad2390(&t0, GB_GP(const char, 0x140c6ff68), 0x21);  // "action|dialog_return\ndialog_name|"
        CheckVar(&t0, n4);
        sub_140ad2390(&t0, p4, n4);
        CheckConst(&t0, 0xf);
        RawString* r = sub_140ad2390(&t0, GB_GP(const char, 0x140c6ff8a), 0xf);  // "\nbuttonClicked|"
        RawString t1;
        StrMoveFrom(&t1, r);
        StrGuard g1{&t1};
        CheckVar(&t1, button->n);
        r = sub_140ad2390(&t1, button->p, button->n);
        RawString t2;
        StrMoveFrom(&t2, r);
        StrGuard g2{&t2};
        CheckConst(&t2, 9);
        r = sub_140ad2390(&t2, GB_GP(const char, 0x140c6ff9a), 9);  // "\n\nanswer|"
        RawString t3;
        StrMoveFrom(&t3, r);
        StrGuard g3{&t3};
        CheckVar(&t3, answer->n);
        r = sub_140ad2390(&t3, answer->p, answer->n);
        RawString t4;
        StrMoveFrom(&t4, r);
        StrGuard g4{&t4};
        CheckConst(&t4, 1);
        r = sub_140ad2390(&t4, GB_GP(const char, 0x140c6ffa4), 1);  // "\n"
        StrMoveFrom(&expected, r);
    }
    StrGuard ge{&expected};
    RawString reply;
    StrInitEmpty(&reply);
    StrGuard gr{&reply};
    char** vec = GB_FIELD(char**, self, 0x550);
    std::uint8_t ok = 0;
    if (vec[1] - vec[0] == 0x20) {
        ok = sub_140089620(vec[0], &expected);
        if (ok != 0) {
            ok = sub_1402acfe0(self + 0x38, &reply);
            if (ok != 0) ok = sub_140089620(&reply, &expected);
        }
    }
    sub_1404e9520(ok, GB_GP(const char, 0x140c6ffa8));
    std::uint8_t ok2;
    void** pending = GB_FIELD(void**, self, 0x230);
    if (pending == nullptr || *pending == nullptr || (ok2 = GB_FIELD(std::uint8_t, self, 0x270)) != 0)
        ok2 = static_cast<std::uint8_t>(sub_1402acfe0(self + 0x38, &reply) ^ 1);
    sub_1404e9520(ok2, GB_GP(const char, 0x140c70008));
}

// 0x1404ffe50: "normal cancel enters the native closing animation" and
// "closing sends exactly one native cancellation reply".
void sub_1404ffe50(char** holder) {
    sub_1402b6b50(*holder + 0x38);
    char* h = *holder;
    void** pending = GB_FIELD(void**, h, 0x230);
    if (pending != nullptr && *pending != nullptr && GB_FIELD(std::uint8_t, h, 0x270) == 0) {
        *HarnessCounter() += 1;
        ThrowRuntimeError(GB_GP(const char, 0x140c70038));
    }
    if (sub_1402ad230(h + 0x38) == 0) {
        *HarnessCounter() += 1;
        ThrowRuntimeError(GB_GP(const char, 0x140c70038));
    }
    RawString s;
    StrInitEmpty(&s);
    StrGuard g{&s};
    char** vec = GB_FIELD(char**, h, 0x550);
    std::int32_t* ctr = HarnessCounter();
    *ctr += 1;
    if (vec[1] - vec[0] != 0x20) {
        *ctr += 1;
        ThrowRuntimeError(GB_GP(const char, 0x140c70088));
    }
    if (sub_1402acfe0(h + 0x38, &s) == 0) {
        ctr = HarnessCounter();
        *ctr += 1;
        ThrowRuntimeError(GB_GP(const char, 0x140c70088));
    }
    std::uint64_t pos = sub_140a3ac60(&s, GB_GP(const char, 0x140c7006a), 0, 0x1d);  // "buttonClicked|button_cancel\n\n"
    ctr = HarnessCounter();
    if (pos + 1 == 0) {
        *ctr += 1;
        ThrowRuntimeError(GB_GP(const char, 0x140c70088));
    }
    *ctr += 1;
}

}  // namespace gt::dialogs

GB_HOOK(0x1404fa930, gt::dialogs::sub_1404fa930)
GB_HOOK(0x1404fe580, gt::dialogs::sub_1404fe580)
GB_HOOK(0x1404fe5d0, gt::dialogs::sub_1404fe5d0)
GB_HOOK(0x1404fe8c0, gt::dialogs::sub_1404fe8c0)
GB_HOOK(0x1404feea0, gt::dialogs::sub_1404feea0)
GB_HOOK(0x1404fefe0, gt::dialogs::sub_1404fefe0)
GB_HOOK(0x1404ff1a0, gt::dialogs::sub_1404ff1a0)
GB_HOOK(0x1404ff480, gt::dialogs::sub_1404ff480)
GB_HOOK(0x1404ff850, gt::dialogs::sub_1404ff850)
GB_HOOK(0x1404ffe50, gt::dialogs::sub_1404ffe50)
