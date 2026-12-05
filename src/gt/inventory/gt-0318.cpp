// Batch gt-0318 (index 317): 0x1404c13a0 .. 0x1404cbd89.
//
// Native verification-harness helpers around the crafting flow and the touch
// input state ("crafting flow still waits for release", "crafting flow action
// uses the actual native release and reply path", "crafting transition clock
// advances within a bounded native frame count"):
//   * synthetic touch down/up through the touch slot table at App+0x9b8
//     (12 slots of 0x28 bytes, index > 11 maps to slot 11) and the entity
//     function "OnInput" with VariantList(float, vec2 "pos2d", uint32 2),
//   * synthetic touch messages (0x310-byte Proton message objects owned by a
//     boost::shared_ptr) posted to the message manager at *0x140d04a50,
//   * the frame pump (App+0x1c0 update, message manager update, 0x1402b1b10),
//   * the screenshot loop calling 0x1404c0260.
//
// Translated from rebuild-asm/text/chunks/1404c13a0.asm, cross-checked with
// Hex-Rays.  Constants from .rdata are read at their original addresses.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_317_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                               // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                       // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                               // __cxa_allocate_exception
void sub_140af2410(void* exc);                                         // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);   // __cxa_throw
void sub_140abd5c0(void* exc, const char* what);                       // std::runtime_error(const char*)
void sub_140abd840(void* exc);                                         // ~runtime_error()
void sub_140acf650(void* str);                                         // string::_M_dispose
void sub_140ad2260(void* str, std::uint64_t n);                        // string::reserve
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);        // string::_M_append
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                                 // string::_M_replace
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old); // string::_M_create
void sub_140ad2440(void* dst, const void* src);                        // string::_M_assign
std::uint64_t sub_140a3ac60(void* str, const char* s, std::uint64_t pos,
                            std::uint64_t n);                          // string::find(const char*, pos, n)
[[noreturn]] void sub_140b99a30(const char* what);                     // std::__throw_length_error
void sub_1400057b0(void* counted);                                     // sp_counted_base::release
void sub_140001a90(void* counted);                                     // sp_counted_base::release (shared_ptr dtor)

// OpenGL imports (IAT slots 0x140df4de8 / 0x140df4da8 / 0x140df4da0)
__declspec(dllimport) void __stdcall glDisable(unsigned int cap);
__declspec(dllimport) void __stdcall glClearColor(float r, float g, float b, float a);
__declspec(dllimport) void __stdcall glClear(unsigned int mask);

// game code
void* sub_140008d50();                                                 // GetApp
void sub_1400111d0(void* app);                                         // App constructor
void sub_140088ca0(void* sig_impl, void* variant);                     // Variant on-changed signal
void sub_140622750(void* variant);                                     // Variant destructor
void sub_1405ec030(void* ent, void* fn_name, void* vlist, void* arg_name);
void sub_1405d1960(void* p);                                           // App+0x1c0 update
void sub_1405d8400(void* mgr);                                         // message manager update
void sub_1405d2820(void* mgr, void* msg);                              // message manager: add message
void sub_1402b1b10(void* p);
void sub_1405e9590(void* ent, void* fn_name);                          // call entity function (no args)
void sub_1405e3160();
void sub_1402b39b0(void* p);
void sub_1404c0260(const char* name);
void sub_1404c0a20(std::uint8_t ok, const char* what);                 // throws runtime_error(what) if !ok
void sub_1402ade20(void* out_vec2, void* ctx, void* name);
std::uint8_t sub_1402acfe0(void* ctx, void* p);
void sub_1404c4a40(void* ent, const std::uint64_t* pos, std::uint8_t down);
void sub_1404c5080(void* p, const std::uint32_t* pos, std::int32_t v);
void sub_1404c5410(void* p, const std::uint32_t* pos, std::int32_t v);
std::uint32_t sub_1404c5b60(void* ent, void* p, std::uint32_t frames);
}

namespace gt::inventory {

namespace {

using gt::b317::RawString;
using gt::b317::Variant;

template <typename T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

constexpr std::uint64_t kMaxSize = 0x7ffffffffffffffeull;  // basic_string::max_size()

inline void StrInit(RawString* s) {
    s->p = s->buf;
    s->n = 0;
    s->buf[0] = 0;
}

inline void StrFree(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

struct StrGuard {
    RawString* s;
    ~StrGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

// Inline basic_string move constructor from the rvalue returned by an
// out-of-line append/replace (dst uninitialized), as emitted.
inline void StrMoveFrom(RawString* dst, RawString* r) {
    dst->p = dst->buf;
    if (r->p == r->buf) {
        std::memcpy(dst->buf, r->buf, r->n + 1);
    } else {
        dst->p = r->p;
        dst->cap = r->cap;
    }
    dst->n = r->n;
    r->p = r->buf;
    r->buf[0] = 0;
    r->n = 0;
}

// Lazily constructed application singleton (*0x140d04b70 is the slot address).
inline std::uint8_t* GetAppInline() {
    std::uint8_t*& slot = *GB_G(std::uint8_t**, 0x140d04b70);
    std::uint8_t* app = slot;
    if (app == nullptr) {
        app = static_cast<std::uint8_t*>(sub_140af2030(0x115f0));
        struct NewGuard {
            void* p;
            ~NewGuard() {
                if (p != nullptr) sub_140af1ff0(p, 0x115f0);
            }
        } g{app};
        sub_1400111d0(app);
        g.p = nullptr;
        slot = app;
    }
    return app;
}

// One touch slot of the table at App+0x9b8 (0x28 bytes; index > 11 -> slot 11).
inline char* TouchSlot(char* table, std::int32_t idx) {
    return idx <= 11 ? table + static_cast<std::int64_t>(idx) * 0x28 : table + 0x1b8;
}

inline void ResetTouchSlot(char* s, std::uint32_t minus_one) {
    F<std::uint8_t>(s, 0x2) = 0;
    F<std::uint16_t>(s, 0x0) = 0;
    F<std::uint32_t>(s, 0x4) = minus_one;
    F<std::uint32_t>(s, 0x8) = minus_one;
    F<std::uint32_t>(s, 0xc) = minus_one;
    F<std::uint32_t>(s, 0x10) = minus_one;
    F<std::uint64_t>(s, 0x18) = 0;
    F<std::uint64_t>(s, 0x20) = 0;
}

inline void VariantInit(Variant* v) {
    v->type = 0;
    StrInit(&v->str);
    v->sig_on_changed = nullptr;
}

// Inline Variant::operator=(const Variant&) on a freshly constructed target.
inline void VariantAssign(Variant* dst, const Variant* src) {
    dst->type = src->type;
    dst->value_8 = src->value_8;
    std::memcpy(dst->value_10, src->value_10, 16);
    sub_140ad2440(&dst->str, &src->str);
    if (dst->sig_on_changed != nullptr)
        sub_140088ca0(F<void*>(dst->sig_on_changed, 0x8), dst);
}

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* e = sub_140af2120(0x10);
    struct ExcGuard {
        void* e;
        ~ExcGuard() {
            if (e != nullptr) sub_140af2410(e);
        }
    } g{e};
    sub_140abd5c0(e, what);
    g.e = nullptr;
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// Body shared by 0x1404c5080 and 0x1404c5410 (they differ only in the qword
// at +0x10 of the new message object): build a 0x310-byte touch message
// owned by a boost::shared_ptr, post it, then pump six frames.
void PostTouchMessageAndPump(void* self, const std::uint32_t* pos, std::int32_t v,
                             std::uint64_t value_10) {
    const std::uint32_t y = pos[1];
    const std::uint32_t x = pos[0];
    char* m = static_cast<char*>(sub_140af2030(0x310));
    F<std::uint64_t>(m, 0x0) = 0;
    F<std::uint64_t>(m, 0x8) = 0;
    // boost::shared_ptr(p): try { new sp_counted_impl_p } catch (...) { delete p; throw; }
    // (the original ends the catch first, then destroys/frees the object).
    struct MsgCleanup {
        char* m;
        ~MsgCleanup() {
            if (m != nullptr) {
                void* c = F<void*>(m, 0x8);
                if (c != nullptr) sub_140001a90(c);
                sub_140af1ff0(m, 0x310);
            }
        }
    } cleanup{m};
    void* cnt;
    try {
        cnt = sub_140af2030(0x18);
    } catch (...) {
        throw;
    }
    cleanup.m = nullptr;
    F<void*>(m, 0x8) = cnt;
    F<std::uint64_t>(cnt, 0x8) = 0x100000001ull;
    F<std::uint64_t>(cnt, 0x10) = 0;
    F<std::uint64_t>(m, 0x10) = value_10;
    F<char*>(cnt, 0x0) = GB_G(char*, 0x140d08500) + 0x10;  // sp_counted_impl vtable
    // Variants at +0x30 + k*0x48 (k = 0..8): string SSO pointers.
    for (std::uint64_t k = 0; k < 9; ++k) {
        char* var = m + 0x30 + k * 0x48;
        F<char*>(var, 0x20) = var + 0x30;
    }
    F<std::int32_t>(m, 0x18) = 1;
    for (std::uint64_t k = 0; k < 9; ++k) {
        char* var = m + 0x30 + k * 0x48;
        F<std::uint8_t>(var, 0x30) = 0;
        F<std::uint64_t>(var, 0x28) = 0;
        F<std::uint64_t>(var, 0x40) = 0;
        if (k != 0) F<std::int32_t>(var, 0x0) = 0;
    }
    F<char*>(m, 0x2c8) = m + 0x2d8;
    F<std::int32_t>(m, 0x24) = v;
    F<std::uint8_t>(m, 0x2d8) = 0;
    F<std::uint64_t>(m, 0x2d0) = 0;
    F<char*>(m, 0x2e8) = m + 0x2f8;
    F<std::uint8_t>(m, 0x2f8) = 0;
    F<std::uint64_t>(m, 0x2f0) = 0;
    F<std::uint64_t>(m, 0x2c) = 0;
    F<std::uint64_t>(m, 0x308) = 0;
    F<std::uint64_t>(m, 0x2b8) = 0;
    F<std::uint64_t>(m, 0x2c0) = 0;
    F<std::uint32_t>(m, 0x1c) = x;
    F<std::uint32_t>(m, 0x20) = y;
    void* app = sub_140008d50();
    void* mgr = GB_G(void*, 0x140d04a50);
    F<std::uint32_t>(m, 0x2c) = F<std::uint32_t>(app, 0x1cc);
    sub_1405d2820(mgr, m);
    std::int32_t n = 6;
    do {
        std::uint8_t* a = GetAppInline();
        sub_1405d1960(a + 0x1c0);
        sub_1405d8400(mgr);
        sub_1402b1b10(self);
    } while (--n != 0);
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1404c4980: release the three boost shared counts at +0x28, +0x18, +0x8.
void ReleaseThreeCounts(void** self) {
    if (self[5] != nullptr) sub_1400057b0(self[5]);
    if (self[3] != nullptr) sub_1400057b0(self[3]);
    if (self[1] != nullptr) sub_1400057b0(self[1]);
}

// 0x1404c49c0: destructor: string at +0x60, std::function at +0x40, then the
// shared counts at +0x38, +0x28, +0x18, +0x8.
void DestroyHarnessRecord(char* self) {
    RawString* s = reinterpret_cast<RawString*>(self + 0x60);
    StrFree(s);
    using Manager = bool (*)(void*, const void*, int);
    Manager mgr = F<Manager>(self, 0x50);
    if (mgr != nullptr) mgr(self + 0x40, self + 0x40, 3);
    if (F<void*>(self, 0x38) != nullptr) sub_1400057b0(F<void*>(self, 0x38));
    if (F<void*>(self, 0x28) != nullptr) sub_1400057b0(F<void*>(self, 0x28));
    if (F<void*>(self, 0x18) != nullptr) sub_1400057b0(F<void*>(self, 0x18));
    if (F<void*>(self, 0x8) != nullptr) sub_1400057b0(F<void*>(self, 0x8));
}

// 0x1404c4a40: synthetic touch on slot 2 of the touch table and call of the
// entity function "OnInput" with VariantList(float, vec2 pos, uint32 2) and
// argument name "pos2d", then pump three frames.
void InjectTouch(void* ent, const std::uint64_t* pos, std::uint8_t down) {
    char* slots = F<char*>(sub_140008d50(), 0x9b8);
    std::uint32_t y_bits;
    std::uint32_t f_bits;
    if (down != 0) {
        const std::uint64_t old = F<std::uint64_t>(slots, 0x54);
        F<std::uint16_t>(slots, 0x50) = 0;
        F<std::uint64_t>(slots, 0x68) = 0;
        F<std::uint64_t>(slots, 0x70) = 0;
        F<std::uint64_t>(slots, 0x5c) = old;
        F<std::uint32_t>(slots, 0x54) = reinterpret_cast<const std::uint32_t*>(pos)[0];
        y_bits = reinterpret_cast<const std::uint32_t*>(pos)[1];
        f_bits = 0;
    } else {
        const std::uint32_t m1 = GB_G(const std::uint32_t, 0x140c6a4d8);  // -1.0f
        f_bits = GB_G(const std::uint32_t, 0x140c6a4dc);                  // 1.0f
        F<std::uint64_t>(slots, 0x5c) = 0xbf800000bf800000ull;
        F<std::uint32_t>(slots, 0x54) = m1;
        y_bits = m1;
    }
    F<std::uint8_t>(slots, 0x52) = down;
    F<std::uint32_t>(slots, 0x58) = y_bits;

    // Temporaries Variant(float), Variant(vec2), Variant(uint32 2).
    Variant t0, t1, t2;
    VariantInit(&t0);
    VariantInit(&t1);
    VariantInit(&t2);
    t0.type = 1;
    std::memcpy(t0.value_10, &f_bits, 4);
    t1.type = 3;
    std::memcpy(t1.value_10, pos, 8);
    t2.type = 5;
    const std::uint32_t two = 2;
    std::memcpy(t2.value_10, &two, 4);
    struct TempsGuard {
        Variant* t[3];
        bool on;
        ~TempsGuard() {
            if (on) {
                sub_140622750(t[2]);
                sub_140622750(t[1]);
                sub_140622750(t[0]);
            }
        }
    } tg{{&t0, &t1, &t2}, true};

    Variant list[8];
    for (Variant& v : list) VariantInit(&v);
    struct ListGuard {
        Variant* l;
        ~ListGuard() {
            Variant* p = l + 8;
            do {
                --p;
                sub_140622750(p);
            } while (p != l);
        }
    } lg{list};
    VariantAssign(&list[0], &t0);
    VariantAssign(&list[1], &t1);
    VariantAssign(&list[2], &t2);
    tg.on = false;
    sub_140622750(&t2);
    sub_140622750(&t1);
    sub_140622750(&t0);

    RawString arg;  // "pos2d"
    arg.p = arg.buf;
    std::memcpy(arg.buf, "pos2d", 6);
    arg.n = 5;
    StrGuard ga{&arg};
    RawString fn;  // "OnInput"
    fn.p = fn.buf;
    std::memcpy(fn.buf, "OnInput", 8);
    fn.n = 7;
    StrGuard gf{&fn};
    sub_1405ec030(ent, &fn, list, &arg);
    gf.s = nullptr;
    StrFree(&fn);
    ga.s = nullptr;
    StrFree(&arg);

    void* mgr = GB_G(void*, 0x140d04a50);
    std::int32_t n = 3;
    do {
        void* app = sub_140008d50();
        sub_1405d1960(static_cast<char*>(app) + 0x1c0);
        sub_1405d8400(mgr);
    } while (--n != 0);
    // lg destroys the eight list Variants (last to first).
}

// 0x1404c5030: touch down then touch up at the same position.
void TapAt(void* ent, const std::uint64_t* pos) {
    std::uint64_t p = *pos;
    sub_1404c4a40(ent, &p, 1);
    p = *pos;
    sub_1404c4a40(ent, &p, 0);
}

// 0x1404c5080: post a touch message (+0x10 = 1) and pump six frames.
void PostTouchMessageA(void* self, const std::uint32_t* pos, std::int32_t v) {
    PostTouchMessageAndPump(self, pos, v, 1);
}

// 0x1404c5410: post a touch message (+0x10 = 0) and pump six frames.
void PostTouchMessageB(void* self, const std::uint32_t* pos, std::int32_t v) {
    PostTouchMessageAndPump(self, pos, v, 0);
}

// 0x1404c57a0: crafting flow action check: resolve the screen position of the
// named control, press/release it, and verify that the reply log contains
// "buttonClicked|<button>\n".
void CraftingFlowPressButton(void** ctx, const char* name, const char* button) {
    void* c0 = ctx[0];
    RawString s;
    s.p = s.buf;
    std::uint64_t len = std::strlen(name);
    std::uint64_t cap = len;
    if (len > 0xf) {
        s.p = sub_140ad2550(&s, &cap, 0);
        s.cap = cap;
        std::memcpy(s.p, name, len);
    } else if (len == 1) {
        s.buf[0] = *name;
    } else if (len != 0) {
        std::memcpy(s.p, name, len);
    }
    s.p[cap] = 0;
    s.n = cap;
    std::uint64_t vec;
    {
        StrGuard g{&s};
        sub_1402ade20(&vec, c0, &s);
        g.s = nullptr;
    }
    StrFree(&s);

    std::uint64_t pos = vec;
    sub_1404c5410(ctx[0], reinterpret_cast<const std::uint32_t*>(&pos), 0);
    char* c = static_cast<char*>(ctx[0]);
    std::uint8_t ok;
    void** p1f8 = F<void**>(c, 0x1f8);
    if (p1f8 != nullptr && *p1f8 != nullptr && F<std::uint8_t>(c, 0x238) == 0)
        ok = sub_1402acfe0(c, ctx[1]) ^ 1;
    else
        ok = 0;
    sub_1404c0a20(ok, GB_GP(const char, 0x140c68858));
    pos = vec;
    sub_1404c5080(ctx[0], reinterpret_cast<const std::uint32_t*>(&pos), 0);
    const std::uint8_t released = sub_1402acfe0(ctx[0], ctx[1]);
    if (released == 0) {
        sub_1404c0a20(0, GB_GP(const char, 0x140c68880));
        return;
    }
    void* log = ctx[1];
    s.p = s.buf;
    std::memcpy(s.buf, "buttonClicked|", 15);
    s.n = 14;
    StrGuard gs{&s};
    const std::uint64_t blen = std::strlen(button);
    if (blen > 0x7ffffffffffffff0ull) sub_140b99a30(GB_GP(const char, 0x140c683c4));
    RawString t1;
    StrMoveFrom(&t1, static_cast<RawString*>(sub_140ad2390(&s, button, blen)));
    StrGuard g1{&t1};
    if (t1.n == kMaxSize) sub_140b99a30(GB_GP(const char, 0x140c683c4));
    RawString t2;
    StrMoveFrom(&t2, static_cast<RawString*>(sub_140ad2390(&t1, GB_GP(const char, 0x140c6887e), 1)));
    StrGuard g2{&t2};
    if (sub_140a3ac60(log, t2.p, 0, t2.n) + 1 == 0)
        sub_1404c0a20(0, GB_GP(const char, 0x140c68880));
    else
        sub_1404c0a20(1, GB_GP(const char, 0x140c68880));
    g2.s = nullptr;
    StrFree(&t2);
    g1.s = nullptr;
    StrFree(&t1);
    gs.s = nullptr;
    StrFree(&s);
}

// 0x1404c5b60: pump frames (calling the entity function "OnUpdate" each
// frame) until the App clock advanced by `frames`; at most 99 frames, then
// throw runtime_error.  Returns the elapsed clock value.
std::uint32_t PumpUntilClockAdvanced(void* ent, void* p, std::uint32_t frames) {
    std::uint8_t* app = static_cast<std::uint8_t*>(sub_140008d50());
    std::uint32_t start;
    if (F<std::uint8_t>(sub_140008d50(), 0x1e4) != 0)
        start = F<std::uint32_t>(app, 0x1cc);
    else
        start = F<std::uint32_t>(app, 0x1d4);
    std::int32_t left = 100;
    for (;;) {
        app = GetAppInline();
        std::uint32_t d;
        if (F<std::uint8_t>(app, 0x1e4) != 0)
            d = F<std::uint32_t>(app, 0x1cc) - start;
        else
            d = F<std::uint32_t>(app, 0x1d4) - start;
        if (d >= frames) return d;
        if (--left == 0) ThrowRuntimeError(GB_GP(const char, 0x140c688c8));
        sub_1405d1960(app + 0x1c0);
        sub_1405d8400(GB_G(void*, 0x140d04a50));
        RawString fn;
        fn.p = fn.buf;
        std::memcpy(fn.buf, "OnUpdate", 9);
        fn.n = 8;
        {
            StrGuard g{&fn};
            sub_1405e9590(ent, &fn);
            g.s = nullptr;
        }
        StrFree(&fn);
        sub_1402b1b10(p);
    }
}

// 0x1404c5d10: seven frames: clear the screen, render, and save a capture
// named <prefix><sep><digit>; between captures pump 40 clock units.
void CaptureSequence(void** ctx, const RawString* prefix) {
    const float r = GB_G(const float, 0x140c6a4e8);
    const float a = GB_G(const float, 0x140c6a4dc);
    const float b = GB_G(const float, 0x140c6a4e0);
    const float g = GB_G(const float, 0x140c6a4e4);
    std::int32_t i = 0;
    for (;;) {
        sub_1405e3160();
        glDisable(0xc11);
        glClearColor(r, g, b, a);
        glClear(0x4000);
        sub_1402b39b0(ctx[1]);

        RawString s1;  // digit
        StrInit(&s1);
        StrGuard g1{&s1};
        sub_140ad2260(&s1, 1);
        s1.p[0] = static_cast<char>(i + 0x30);
        s1.p[1] = 0;
        s1.n = 1;

        const std::uint64_t plen = prefix->n;
        const char* pp = prefix->p;
        RawString s2;  // prefix + sep
        StrInit(&s2);
        StrGuard g2{&s2};
        sub_140ad2260(&s2, plen + 1);
        if (kMaxSize - s2.n < plen) sub_140b99a30(GB_GP(const char, 0x140c683c4));
        sub_140ad2390(&s2, pp, plen);
        if (s2.n == kMaxSize) sub_140b99a30(GB_GP(const char, 0x140c683c4));
        sub_140ad2390(&s2, GB_GP(const char, 0x140c6890f), 1);

        // operator+(string&&, string&&)
        const std::uint64_t size = s2.n + s1.n;
        bool insert;
        if (s2.p == s2.buf)
            insert = size > 0xf && s1.p != s1.buf && s1.cap >= size;
        else
            insert = s2.cap < size && s1.p != s1.buf && s1.cap >= size;
        RawString* res;
        if (insert) {
            res = static_cast<RawString*>(sub_140acf670(&s1, 0, 0, s2.p, s2.n));
        } else {
            if (kMaxSize - s2.n < s1.n) sub_140b99a30(GB_GP(const char, 0x140c683c4));
            res = static_cast<RawString*>(sub_140ad2390(&s2, s1.p, s1.n));
        }
        RawString t;
        StrMoveFrom(&t, res);
        StrGuard gt{&t};
        sub_1404c0260(t.p);
        gt.s = nullptr;
        StrFree(&t);
        g2.s = nullptr;
        StrFree(&s2);
        g1.s = nullptr;
        StrFree(&s1);
        if (++i == 7) return;
        sub_1404c5b60(*static_cast<void**>(ctx[0]), ctx[1], 0x28);
    }
}

// 0x1404c60b0: reset touch slots 0 and 2.
void ResetTouchSlots02() {
    const std::int32_t ids[2] = {0, 2};
    std::uint8_t* app = GetAppInline();
    const std::uint32_t m1 = GB_G(const std::uint32_t, 0x140c6a4d8);  // -1.0f
    for (std::int32_t id : ids) ResetTouchSlot(TouchSlot(F<char*>(app, 0x9b8), id), m1);
}

}  // namespace gt::inventory

GB_HOOK(0x1404c4980, gt::inventory::ReleaseThreeCounts)
GB_HOOK(0x1404c49c0, gt::inventory::DestroyHarnessRecord)
GB_HOOK(0x1404c4a40, gt::inventory::InjectTouch)
GB_HOOK(0x1404c5030, gt::inventory::TapAt)
GB_HOOK(0x1404c5080, gt::inventory::PostTouchMessageA)
GB_HOOK(0x1404c5410, gt::inventory::PostTouchMessageB)
GB_HOOK(0x1404c57a0, gt::inventory::CraftingFlowPressButton)
GB_HOOK(0x1404c5b60, gt::inventory::PumpUntilClockAdvanced)
GB_HOOK(0x1404c5d10, gt::inventory::CaptureSequence)
GB_HOOK(0x1404c60b0, gt::inventory::ResetTouchSlots02)
