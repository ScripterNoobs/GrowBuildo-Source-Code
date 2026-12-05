// Batch gt-0345 (index 344): 0x140563ec0 .. 0x14056ce57.
//
// LUA_BOSS self-test / verification diagnostics of the App (typeinfo names
// "App::ConfigureLuaBossVerification(...)::{lambda...}"): boss phase and
// focus-request logging, the "windup"/"active"/"lobby"/"idle" stage lambdas,
// retired-handle checks, the boss HUD input diagnostics ("LUA_BOSS_HUD_DIAG",
// events input_start/input_end/input_move/touch_after_sdk/target_removed/
// console_start/console_end/console_move_delta/selected), the dialog-accept
// logger, boost::function managers of the lambdas, utf8 exception what()
// strings and a few small destructors.
//
// Translated from rebuild-asm/text/chunks/140563ec0.asm (addresses checked in
// out/cache/text.dis), cross-checked with the ida-full Hex-Rays output, which
// drops most variadic logger arguments and mis-renders the HUD diagnostics.
// Diagnostic state is the block whose address is stored at 0x140d04a90.
//
// Not converted in this pass (see manifest): 0x140563ec0, 0x140566ac0,
// 0x140567d80, 0x140569fc0, 0x14056b690, 0x14056be90; they are called through
// their original entries.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_344_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                           // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                   // __cxa_allocate_exception
void sub_140af2410(void* exc);                                             // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);       // __cxa_throw
void sub_140abd5c0(void* exc, const char* what);                           // runtime_error(const char*)
void sub_140abd840(void* exc);                                             // ~runtime_error()
std::uint8_t sub_140a847f0(const void* a, const void* b);                  // type_info::operator==
void sub_140075c40(void* str, const char* s, void* alloc);                 // string(const char*, alloc)
void sub_140acf650(void* str);                                             // string::_M_dispose
std::uint64_t sub_140a3ac60(const void* s, const char* n, std::uint64_t pos, std::uint64_t len);  // string::find
std::uint64_t sub_140a3aa60(const void* s, const char* n, std::uint64_t pos, std::uint64_t len);  // string::find_first_not_of
void sub_140ad2440(void* dst, const void* src);                            // string::_M_assign
std::uint8_t sub_140076850(const void* s, const char* c);                  // operator==(const string&, const char*)
std::uint8_t sub_140089620(const void* a, const void* b);                  // operator==(const string&, const string&)
void* sub_140087fa0(void* out, const char* p, std::uint64_t n, const char* suffix);  // string(p, n) + suffix
void sub_140ae9920(void* self);                                            // base destructor
void* SDL_GetKeyboardFocus();                                              // SDL2 import thunk 0x1409c3a30

// game code
void sub_140305160(const char* fmt, ...);                                  // self-test logger
void* sub_140008d50();                                                     // GetApp()
std::uint8_t sub_1403050c0();
void sub_14006c750(void* obj, std::uint32_t key);                          // key up
void sub_140073d70(void* obj, std::uint32_t key);                          // key down
void sub_14006c8d0(void* obj);
void sub_140072850(void* obj, std::uint32_t v);
void sub_1400022a0(void* p);
void sub_140184b70(void* obj, void* str);
std::uint8_t sub_140563ec0(void* a, void* b);
void sub_14055d1c0(void* str);
std::uint64_t sub_14055cc60(void* set, void* str);
std::uint32_t sub_140567d80(void* closure);
std::uint64_t sub_140566ac0(void* text);
std::uint32_t sub_140569fc0(void* closure, void* a, void* b);
std::uint32_t sub_14056b230(void* closure);
std::uint32_t sub_1405697e0(void* closure);
void sub_140561e90(void* str);
void* sub_140558640(void* out, const char* p, std::uint64_t n);
int sub_1405bf190();
std::uint8_t sub_1402ad230(void* p);
void sub_140088ca0(void* target, void* state);
void sub_14056c580(void* closure, const char* event, float x, float y, std::uint32_t finger);
}

namespace gt::testharness {

namespace {

using gt::b344::DiagState;
using gt::b344::RawString;

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard eg{exc, true};
        sub_140abd5c0(exc, what);
        eg.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// Disposes a constructed string on scope exit (explicit dispose call in the
// original, or its exception landing pad).
struct StrGuard {
    RawString* s;
    ~StrGuard() { sub_140acf650(s); }
};

// Landing-pad-only dispose; the normal path disposes inline.
struct StrPad {
    RawString* s;
    bool armed;
    ~StrPad() {
        if (armed) sub_140acf650(s);
    }
};

inline bool InlineDispose(RawString* s) {
    if (s->ptr != s->buf) {
        sub_140af1ff0(s->ptr, s->cap + 1);
        return true;
    }
    return false;
}

inline void SetSso(RawString* s, const char* text, std::uint64_t n) {
    s->ptr = s->buf;
    std::memcpy(s->buf, text, n);
    s->buf[n] = 0;
    s->len = n;
}

// LUA_BOSS_FOCUS_REQUEST (inlined in 0x140566600 and 0x140569960).
inline void FocusRequest(void** fr) {
    if (*static_cast<std::uint8_t*>(fr[0]) == 0) return;
    if (SDL_GetKeyboardFocus() != nullptr) return;
    std::uint8_t* g = DiagState();
    std::uint64_t now = *static_cast<std::uint64_t*>(fr[1]);
    if (now - GB_FIELD(std::uint64_t, g, 0x318) <= 0x3e7) return;
    GB_FIELD(std::uint64_t, g, 0x318) = now;
    std::uint8_t accepted = sub_1403050c0();
    std::uint64_t turn = *static_cast<std::uint64_t*>(fr[1]) / 2500;
    sub_140305160(GB_GP(const char, 0x140c806b0), GB_FIELD(char*, g, 0x10), GB_FIELD(char*, g, 0x50),
                  GB_FIELD(std::uint32_t, g, 0x398), turn, static_cast<std::uint32_t>(accepted));
}

// Releases the held key (state +0x40c), as inlined in several lambdas.
inline void ReleaseHeldKey(std::uint8_t* g, void** keyobj) {
    std::uint32_t held = GB_FIELD(std::uint32_t, g, 0x40c);
    if (held != 0) {
        sub_14006c750(*keyobj, held);
        GB_FIELD(std::uint32_t, g, 0x40c) = 0;
    }
}

// HUD touch sub-state (stride 0x48): state +0x00, value +0x10, listener +0x40.
inline void HudBeginPair(std::uint8_t* sub, float& x, float& y) {
    if (GB_FIELD(std::int32_t, sub, 0x00) == 0) {
        void* h = GB_FIELD(void*, sub, 0x40);
        GB_FIELD(std::int32_t, sub, 0x00) = 3;
        GB_FIELD(std::uint64_t, sub, 0x10) = 0;
        if (h != nullptr) {
            sub_140088ca0(GB_FIELD(void*, h, 0x8), sub);
            x = GB_FIELD(float, sub, 0x10);
            y = GB_FIELD(float, sub, 0x14);
        } else {
            x = 0.0f;
            y = 0.0f;
        }
    } else {
        x = GB_FIELD(float, sub, 0x10);
        y = GB_FIELD(float, sub, 0x14);
    }
}

inline std::uint32_t HudBeginFinger(std::uint8_t* sub) {
    if (GB_FIELD(std::int32_t, sub, 0x00) == 0) {
        void* h = GB_FIELD(void*, sub, 0x40);
        GB_FIELD(std::int32_t, sub, 0x00) = 5;
        GB_FIELD(std::uint32_t, sub, 0x10) = 0;
        if (h == nullptr) return 0;
        sub_140088ca0(GB_FIELD(void*, h, 0x8), sub);
    }
    return GB_FIELD(std::uint32_t, sub, 0x10);
}

inline void HudDiagCounted(void** a1, const char* event, float x, float y, std::uint32_t finger) {
    std::uint8_t* st = static_cast<std::uint8_t*>(a1[0]);
    if (st == nullptr) return;
    std::uint32_t n = GB_FIELD(std::uint32_t, st, 0x58);
    GB_FIELD(std::uint32_t, st, 0x58) = n + 1;
    if (n > 0x17) return;
    ::sub_14056c580(a1, event, x, y, finger);
}

}  // namespace

// 0x1405663c0: LUA_BOSS_PHASE logger (phase change).
void sub_1405663c0(const std::uint64_t* now, std::uint32_t phase) {
    std::uint8_t* g = DiagState();
    std::uint64_t t = *now;
    const char* stage = GB_FIELD(char*, g, 0x50);
    GB_FIELD(std::uint32_t, g, 0x3b4) = 0;
    GB_FIELD(std::uint64_t, g, 0x2f0) = t;
    GB_FIELD(std::uint64_t, g, 0x2f8) = t;
    GB_FIELD(std::uint32_t, g, 0x398) = phase;
    sub_140305160(GB_GP(const char, 0x140c80c60), GB_FIELD(char*, g, 0x10), stage, phase);
}

// 0x140566400: release held key and record the current view/scope/handles.
void sub_140566400(void** c) {
    std::uint8_t* g = DiagState();
    ReleaseHeldKey(g, static_cast<void**>(c[0]));
    GB_FIELD(std::uint64_t, g, 0x328) = GB_FIELD(std::uint32_t, c[1], 0x10e30);
    GB_FIELD(std::uint64_t, g, 0x330) = GB_FIELD(std::uint64_t, c[2], 0xd78);
    GB_FIELD(std::uint64_t, g, 0x338) = GB_FIELD(std::uint64_t, g, 0x340);
    GB_FIELD(std::uint64_t, g, 0x358) = GB_FIELD(std::uint64_t, g, 0x360);
}

// 0x140566480: dungeon-demo trigger lambda.
std::uint32_t sub_140566480(void** c) {
    std::uint32_t r = GB_FIELD(std::uint8_t, c[0], 0x49);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    r = GB_FIELD(std::uint8_t, c[1], 0xf);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    r = *static_cast<std::uint8_t*>(c[2]);
    if (static_cast<std::uint8_t>(r) != 0) return r;
    if (*static_cast<std::uint8_t*>(c[3]) != 0) {
        std::uint8_t* g = DiagState();
        if (GB_FIELD(std::uint8_t, g, 0x7) != 0) return r;
        sub_1400022a0(static_cast<std::uint8_t*>(c[4]) + 0xdc00);
        g = DiagState();
        GB_FIELD(std::uint8_t, g, 0x7) = 1;
        GB_FIELD(std::uint64_t, g, 0x2f8) = *static_cast<std::uint64_t*>(c[5]);
        return 0;
    }
    std::uint8_t* o = static_cast<std::uint8_t*>(c[4]);
    if (GB_FIELD(std::int32_t, o, 0xe08) != 5) return 0;
    if (GB_FIELD(std::uint64_t, o, 0x110a8) == 0) return 0;
    if (GB_FIELD(std::uint8_t, o, 0x1125c) != 0) return 0;
    std::uint64_t now = *static_cast<std::uint64_t*>(c[5]);
    std::uint8_t* g = DiagState();
    if (now - GB_FIELD(std::uint64_t, g, 0x2f8) <= 0x2bc) return 0;
    if (now - GB_FIELD(std::uint64_t, g, 0x310) <= 0xbb8) return 0;
    {
        RawString s;
        char alloc;
        sub_140075c40(&s, GB_GP(const char, 0x140c80c89), &alloc);  // "DUNGEONDEMO"
        StrGuard sg{&s};
        sub_140184b70(o + 0x11020, &s);
    }
    g = DiagState();
    GB_FIELD(std::uint64_t, g, 0x310) = *static_cast<std::uint64_t*>(c[5]);
    return 0;
}

// 0x140566600: boss focus/walk lambda (holds SDLK_RIGHT/SDLK_LEFT toward the
// boss, then retries 0x140563ec0).
void sub_140566600(void** c, std::uint8_t ordinary) {
    if (*static_cast<std::uint8_t*>(c[0]) == 0) FocusRequest(static_cast<void**>(c[1]));
    std::uint8_t* g = DiagState();
    std::uint8_t* boss;
    std::uint8_t* pl;
    if (*static_cast<std::uint8_t*>(c[2]) == 0) goto release;
    boss = static_cast<std::uint8_t*>(c[3]);
    if (GB_FIELD(std::uint64_t, boss, 0xba0) == 0) goto release;
    if (*static_cast<std::uint8_t*>(c[0]) == 0) goto release;
    pl = *static_cast<std::uint8_t**>(c[4]);
    if (GB_FIELD(std::uint8_t, pl, 0x2f1) == 0) goto release;
    if (GB_FIELD(std::uint8_t, pl, 0x31c) != 0) goto release;
    {
        float x1 = static_cast<float>(GB_FIELD(double, boss, 0x5f0));
        float offset;
        const char* stage = GB_FIELD(const char*, boss, 0xdd0);
        if (GB_FIELD(std::uint64_t, boss, 0xdd8) == 6 &&
            *reinterpret_cast<const std::uint32_t*>(stage) == 0x646e6977u &&   // "wind"
            *reinterpret_cast<const std::uint16_t*>(stage + 4) == 0x7075u) {   // "up"
            offset = 130.0f;
            ordinary = 0;
        } else if (ordinary != 0) {
            offset = 42.0f;
        } else {
            offset = 210.0f;
        }
        void** keyobj = static_cast<void**>(c[5]);
        float d = (x1 - offset) - GB_FIELD(float, pl, 0x50);
        std::uint32_t held = GB_FIELD(std::uint32_t, g, 0x40c);
        if (d > 7.0f) {
            if (held != 0x4000004fu) {
                if (held != 0) sub_14006c750(*keyobj, held);
                GB_FIELD(std::uint32_t, g, 0x40c) = 0x4000004fu;
                sub_140073d70(*keyobj, 0x4000004fu);
            }
        } else if (-7.0f > d) {
            if (held != 0x40000050u) {
                if (held != 0) sub_14006c750(*keyobj, held);
                GB_FIELD(std::uint32_t, g, 0x40c) = 0x40000050u;
                sub_140073d70(*keyobj, 0x40000050u);
            }
        } else if (held != 0) {
            sub_14006c750(*keyobj, held);
            GB_FIELD(std::uint32_t, g, 0x40c) = 0;
        }
        if (ordinary == 0) return;
        float dist = __builtin_fabsf(x1 - GB_FIELD(float, *static_cast<std::uint8_t**>(c[4]), 0x50));
        if (!(68.0f >= dist)) return;
        if (*static_cast<std::uint64_t*>(c[6]) - GB_FIELD(std::uint64_t, g, 0x308) <= 0x226) return;
        ReleaseHeldKey(g, static_cast<void**>(c[5]));
        if (sub_140563ec0(c[7], static_cast<std::uint8_t*>(c[3]) + 0xa98) != 0)
            GB_FIELD(std::uint64_t, g, 0x308) = *static_cast<std::uint64_t*>(c[6]);
        return;
    }
release:
    ReleaseHeldKey(g, static_cast<void**>(c[5]));
}

// 0x1405669d0: "stage-ready" phase lambda (LUA_BOSS_PHASE phase=90).
void sub_1405669d0(void** c) {
    std::uint8_t* g = DiagState();
    GB_FIELD(std::uint32_t, g, 0x410) = *static_cast<std::uint32_t*>(c[0]);
    std::uint8_t* o = static_cast<std::uint8_t*>(c[1]);
    std::uint64_t q = GB_FIELD(std::uint64_t, o, 0xd8c);
    std::uint32_t e = GB_FIELD(std::uint32_t, o, 0xd88);
    RawString s;
    SetSso(&s, "stage-ready", 11);
    GB_FIELD(std::uint32_t, g, 0x400) = e;
    GB_FIELD(std::uint64_t, g, 0x3f8) = q;
    {
        StrPad pad{&s, true};
        sub_14055d1c0(&s);
        pad.armed = false;
    }
    InlineDispose(&s);
    std::uint64_t t = **static_cast<std::uint64_t**>(c[2]);
    GB_FIELD(std::uint32_t, g, 0x398) = 0x5a;
    GB_FIELD(std::uint32_t, g, 0x3b4) = 0;
    GB_FIELD(std::uint64_t, g, 0x2f0) = t;
    GB_FIELD(std::uint64_t, g, 0x2f8) = t;
    sub_140305160(GB_GP(const char, 0x140c80c60), GB_FIELD(char*, g, 0x10), GB_FIELD(char*, g, 0x50), 0x5au);
}

// 0x1405697e0: retired boss view/scope/widget/HUD/sprite handle checks.
std::uint32_t sub_1405697e0(void** c) {
    std::uint32_t r = sub_140567d80(c[0]);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    std::uint8_t* g = DiagState();
    if (GB_FIELD(std::uint64_t, g, 0x328) == static_cast<std::uint64_t>(GB_FIELD(std::uint32_t, c[1], 0x10e30)))
        ThrowRuntimeError(GB_GP(const char, 0x140c80fd0));
    std::uint8_t* v = static_cast<std::uint8_t*>(c[2]);
    if (GB_FIELD(std::uint64_t, v, 0xd78) == GB_FIELD(std::uint64_t, g, 0x330))
        ThrowRuntimeError(GB_GP(const char, 0x140c80fd0));
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, v, 0xd48);
        std::uint8_t* end = GB_FIELD(std::uint8_t*, v, 0xd50);
        if (p != end) {
            std::uint64_t lim = GB_FIELD(std::uint64_t, g, 0x338);
            do {
                if (lim >= *reinterpret_cast<std::uint64_t*>(p)) ThrowRuntimeError(GB_GP(const char, 0x140c80fef));
                p += 0x198;
            } while (p != end);
        }
    }
    {
        std::uint8_t* p = GB_FIELD(std::uint8_t*, v, 0xd60);
        std::uint8_t* end = GB_FIELD(std::uint8_t*, v, 0xd68);
        if (p != end) {
            std::uint64_t lim = GB_FIELD(std::uint64_t, g, 0x338);
            do {
                if (lim >= *reinterpret_cast<std::uint64_t*>(p)) ThrowRuntimeError(GB_GP(const char, 0x140c81010));
                p += 0x108;
            } while (p != end);
        }
    }
    std::uint64_t sprite = GB_FIELD(std::uint64_t, v, 0xba0);
    if (sprite != 0 && GB_FIELD(std::uint64_t, g, 0x358) >= sprite)
        ThrowRuntimeError(GB_GP(const char, 0x140c81038));
    return r;
}

// 0x140569960: boss focus/selection lambda.
std::uint64_t sub_140569960(void** c, void* name) {
    if (*static_cast<std::uint8_t*>(c[0]) == 0 || *static_cast<std::uint8_t*>(c[1]) == 0) return 0;
    if (static_cast<std::uint8_t>(sub_140567d80(c[2])) == 0) return 0;
    if (*static_cast<std::uint8_t*>(c[3]) == 0) {
        FocusRequest(static_cast<void**>(c[4]));
        return 0;
    }
    std::uint8_t* g = DiagState();
    std::uint8_t* pl;
    if (GB_FIELD(std::int32_t, g, 0x3b4) == 0) {
        if (*static_cast<std::uint8_t*>(c[5]) == 0) return 0;
        sub_140072850(c[6], 0x20);
        g = DiagState();
        GB_FIELD(std::uint16_t, g, 0x5) = 1;
        GB_FIELD(std::int32_t, g, 0x3b4) = 1;
        GB_FIELD(std::uint64_t, g, 0x2f8) = *static_cast<std::uint64_t*>(c[7]);
        return 0;
    }
    pl = *static_cast<std::uint8_t**>(c[8]);
    if (GB_FIELD(std::uint8_t, pl, 0x2f1) == 0) {
        std::uint8_t sel = GB_FIELD(std::uint8_t, g, 0x5);
        GB_FIELD(std::uint8_t, g, 0x6) = 1;
        if (sel == 0) return 0;
        if (*static_cast<std::uint64_t*>(c[7]) - GB_FIELD(std::uint64_t, g, 0x2f8) <= 0x78) {
            pl = *static_cast<std::uint8_t**>(c[8]);
            if (GB_FIELD(std::uint8_t, pl, 0x2f1) == 0) return 0;
            goto check;
        }
        goto deselect;
    }
    if (GB_FIELD(std::uint8_t, g, 0x5) != 0) {
        if (*static_cast<std::uint64_t*>(c[7]) - GB_FIELD(std::uint64_t, g, 0x2f8) > 0x78) goto deselect;
        goto after;
    }
    if (GB_FIELD(std::uint8_t, g, 0x6) == 0) return 0;
    goto check;
deselect:
    sub_14006c8d0(c[6]);
    g = DiagState();
    GB_FIELD(std::uint8_t, g, 0x5) = 0;
after:
    if (GB_FIELD(std::uint8_t, g, 0x6) == 0) return 0;
    pl = *static_cast<std::uint8_t**>(c[8]);
    if (GB_FIELD(std::uint8_t, pl, 0x2f1) == 0) return 0;
check:
    if (!(GB_FIELD(float, pl, 0xf8) == 0.0f)) return 0;
    if (!(GB_FIELD(float, pl, 0xfc) == 0.0f)) return 0;
    if (*static_cast<std::uint64_t*>(c[7]) - GB_FIELD(std::uint64_t, g, 0x2f8) <= 0x707) return 0;
    sub_14055d1c0(name);
    return sub_14055cc60(DiagState() + 0x30, name);
}

// 0x140569bf0: "active" stage visual lambda (windup/tier2/art + "-visual").
std::uint32_t sub_140569bf0(void** c, const RawString* name) {
    std::uint32_t r = *static_cast<std::uint8_t*>(c[0]);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    std::uint8_t* v = static_cast<std::uint8_t*>(c[1]);
    if (GB_FIELD(std::uint64_t, v, 0xdb8) != 6) return 0;
    const char* stage = GB_FIELD(const char*, v, 0xdb0);
    if (*reinterpret_cast<const std::uint32_t*>(stage) != 0x69746361u) return 0;      // "acti"
    if (*reinterpret_cast<const std::uint16_t*>(stage + 4) != 0x6576u) return 0;      // "ve"
    if (GB_FIELD(std::uint64_t, v, 0xba0) == 0) return 0;
    if (GB_FIELD(std::uint64_t, v, 0x4c8) == 0) return 0;
    r = sub_140567d80(c[2]);
    if (static_cast<std::uint8_t>(r) == 0) return r;

    const char* windup = GB_GP(const char, 0x140c80c95);
    std::uint8_t* g = DiagState();
    double base = GB_FIELD(double, g, 0x420);
    v = static_cast<std::uint8_t*>(c[1]);
    if (base == 0.0) {
        base = GB_FIELD(double, v, 0xc30);
        GB_FIELD(double, g, 0x420) = base;
    }
    std::uint8_t moved = GB_FIELD(std::uint8_t, DiagState(), 0x430);
    if (moved == 0) moved = __builtin_fabs(GB_FIELD(double, v, 0xc30) - base) >= 3.0;
    g = DiagState();
    std::uint8_t wound = GB_FIELD(std::uint8_t, g, 0x431);
    GB_FIELD(std::uint8_t, g, 0x430) = moved;
    if (wound == 0) {
        if (sub_140076850(v + 0xdd0, windup) != 0 && GB_FIELD(std::uint64_t, v, 0x660) != 0)
            wound = GB_FIELD(std::uint64_t, v, 0x7f8) != 0;
    }
    g = DiagState();
    GB_FIELD(std::uint8_t, g, 0x431) = wound;
    std::uint8_t tier = GB_FIELD(std::uint8_t, g, 0x432);
    if (tier == 0) tier = GB_FIELD(std::int32_t, v, 0xd94) == 2;
    GB_FIELD(std::uint8_t, DiagState(), 0x432) = tier;

    RawString s;
    char alloc;
    if (sub_140076850(v + 0xdd0, windup) != 0 && GB_FIELD(std::uint64_t, v, 0x660) != 0 &&
        GB_FIELD(std::uint64_t, v, 0x7f8) != 0) {
        sub_140075c40(&s, windup, &alloc);
        StrGuard sg{&s};
        sub_140561e90(&s);
    }
    v = static_cast<std::uint8_t*>(c[1]);
    if (GB_FIELD(std::int32_t, v, 0xd94) == 2) {
        sub_140075c40(&s, GB_GP(const char, 0x140c8105a), &alloc);  // "tier2"
        StrGuard sg{&s};
        sub_140561e90(&s);
    }
    {
        sub_140075c40(&s, GB_GP(const char, 0x140c81060), &alloc);  // "art"
        StrGuard sg{&s};
        sub_140561e90(&s);
    }
    g = DiagState();
    if (GB_FIELD(std::uint8_t, g, 0x430) != 0 && GB_FIELD(std::uint8_t, g, 0x431) != 0) {
        sub_140087fa0(&s, name->ptr, name->len, GB_GP(const char, 0x140c81064));  // + "-visual"
        StrGuard sg{&s};
        sub_14055d1c0(&s);
    }
    std::uint8_t res;
    {
        sub_140087fa0(&s, name->ptr, name->len, GB_GP(const char, 0x140c81064));
        StrGuard sg{&s};
        res = static_cast<std::uint8_t>(sub_14055cc60(DiagState() + 0x30, &s));
        if (res != 0) {
            res = GB_FIELD(std::uint8_t, DiagState(), 0x430);
            if (res != 0) res = GB_FIELD(std::uint8_t, DiagState(), 0x431);
        }
    }
    return res;
}

// 0x14056b230: "lobby" boss-enter lambda.
std::uint32_t sub_14056b230(void** c) {
    std::uint32_t r = *static_cast<std::uint8_t*>(c[0]);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    std::uint8_t* v = static_cast<std::uint8_t*>(c[1]);
    if (GB_FIELD(std::uint64_t, v, 0xdb8) != 5) return 0;
    const char* stage = GB_FIELD(const char*, v, 0xdb0);
    if (*reinterpret_cast<const std::uint32_t*>(stage) != 0x62626f6cu) return 0;   // "lobb"
    if (static_cast<std::uint8_t>(stage[4]) != 0x79) return 0;                     // "y"
    std::uint8_t* g = DiagState();
    if (*static_cast<std::uint64_t*>(c[2]) - GB_FIELD(std::uint64_t, g, 0x2f8) <= 0x4af) return 0;
    if (GB_FIELD(std::uint32_t, g, 0x404) > 3)
        ThrowRuntimeError(GB_GP(const char, 0x140c81250));
    RawString kind;
    RawString action;
    SetSso(&kind, "boss", 4);
    SetSso(&action, "enter", 5);
    {
        StrPad p1{&kind, true};
        StrPad p2{&action, true};
        r = sub_140569fc0(c[3], &action, &kind);
        p2.armed = false;
        p1.armed = false;
    }
    if (InlineDispose(&action)) r = static_cast<std::uint8_t>(r);
    if (InlineDispose(&kind)) r = static_cast<std::uint8_t>(r);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    void** k = static_cast<void**>(c[4]);
    std::uint32_t held = GB_FIELD(std::uint32_t, g, 0x40c);
    GB_FIELD(std::uint32_t, g, 0x404) += 1;
    if (held != 0) {
        sub_14006c750(*static_cast<void**>(k[0]), held);
        r = static_cast<std::uint8_t>(r);
        GB_FIELD(std::uint32_t, g, 0x40c) = 0;
    }
    GB_FIELD(std::uint64_t, g, 0x328) = GB_FIELD(std::uint32_t, k[1], 0x10e30);
    GB_FIELD(std::uint64_t, g, 0x330) = GB_FIELD(std::uint64_t, k[2], 0xd78);
    GB_FIELD(std::uint64_t, g, 0x338) = GB_FIELD(std::uint64_t, g, 0x340);
    GB_FIELD(std::uint64_t, g, 0x358) = GB_FIELD(std::uint64_t, g, 0x360);
    return r;
}

// 0x14056b430: "idle" boss-entered lambda (LUA_BOSS_ENTERED).
std::uint32_t sub_14056b430(void** c, const char* segment) {
    if (*static_cast<std::uint8_t*>(c[0]) != 0) {
        ::sub_14056b230(c[1]);
        return 0;
    }
    std::uint32_t r = *static_cast<std::uint8_t*>(c[2]);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    std::uint8_t* v = static_cast<std::uint8_t*>(c[3]);
    if (GB_FIELD(std::uint64_t, v, 0xd80) == 0) return 0;
    if (GB_FIELD(std::uint64_t, v, 0xdb8) != 4) return 0;
    if (*GB_FIELD(const std::uint32_t*, v, 0xdb0) != 0x656c6469u) return 0;  // "idle"
    r = ::sub_1405697e0(c[4]);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    v = static_cast<std::uint8_t*>(c[3]);
    if (GB_FIELD(std::uint64_t, v, 0xd50) - GB_FIELD(std::uint64_t, v, 0xd48) != 0x4c8) return 0;
    const char* reused = GB_GP(const char, 0x140c81308);
    std::uint8_t* w = static_cast<std::uint8_t*>(c[5]);
    std::uint64_t len = GB_FIELD(std::uint64_t, w, 0x50);
    if (len == 0 || len > 0x18) ThrowRuntimeError(reused);
    std::uint8_t res = static_cast<std::uint8_t>(r);
    if (sub_140a3aa60(w + 0x48, GB_GP(const char, 0x140c81280), 0, 0x24) != ~std::uint64_t{0})
        ThrowRuntimeError(reused);
    void* world = static_cast<std::uint8_t*>(c[5]) + 0x48;
    if (sub_140089620(world, DiagState() + 0xd0) != 0) ThrowRuntimeError(reused);
    std::uint8_t* g = DiagState();
    std::uint64_t run = GB_FIELD(std::uint64_t, g, 0x320);
    if (run != 0 && run != GB_FIELD(std::uint64_t, c[3], 0xd80)) ThrowRuntimeError(reused);
    sub_140ad2440(g + 0xb0, world);
    g = DiagState();
    v = static_cast<std::uint8_t*>(c[3]);
    std::uint8_t* d = static_cast<std::uint8_t*>(c[6]);
    std::uint64_t runv = GB_FIELD(std::uint64_t, v, 0xd80);
    std::uint64_t view = GB_FIELD(std::uint32_t, d, 0x10e30);
    std::uint64_t scope = GB_FIELD(std::uint64_t, v, 0xd78);
    GB_FIELD(std::uint64_t, g, 0x320) = runv;
    GB_FIELD(std::uint64_t, g, 0x348) = view;
    GB_FIELD(std::uint64_t, g, 0x350) = scope;
    sub_140305160(GB_GP(const char, 0x140c812a8), GB_FIELD(char*, g, 0x10), GB_FIELD(char*, g, 0x50), segment,
                  GB_FIELD(std::uint32_t, g, 0x408), runv, GB_FIELD(char*, g, 0xb0), view, scope);
    return res;
}

// 0x14056ba00 / 0x14056ba10: counter bumps returning the diagnostic block.
std::uint8_t* sub_14056ba00() {
    std::uint8_t* g = DiagState();
    GB_FIELD(std::uint64_t, g, 0x370) += 1;
    return g;
}

std::uint8_t* sub_14056ba10() {
    std::uint8_t* g = DiagState();
    GB_FIELD(std::uint64_t, g, 0x378) += 1;
    return g;
}

// 0x14056ba20 / 0x14056ba30 / 0x14056ba40: utf8 exception what().
const char* sub_14056ba20(const void*) { return GB_GP(const char, 0x140c81600); }  // "Invalid code point"
const char* sub_14056ba30(const void*) { return GB_GP(const char, 0x140c81613); }  // "Invalid UTF-8"
const char* sub_14056ba40(const void*) { return GB_GP(const char, 0x140c81621); }  // "Not enough space"

// 0x14056ba50 / 0x14056ba90: deleting destructor of a 0x70-byte object.
void sub_14056ba50(void* p) { sub_140af1ff0(p, 0x70); }
void sub_14056ba90(void* p) { sub_140af1ff0(p, 0x70); }

// 0x14056ba60: destructor of an object holding a std::string at +0x10.
void sub_14056ba60(std::uint8_t* p) {
    char* data = GB_FIELD(char*, p, 0x10);
    if (data != reinterpret_cast<char*>(p + 0x20)) sub_140af1ff0(data, GB_FIELD(std::uint64_t, p, 0x20) + 1);
}

namespace {

// boost::detail::function::functor_manager for an empty lambda stored in
// the small-object buffer (ops: clone/move/destroy = no-op, 3 = check type,
// 4 = get type).
inline void ManageEmpty(void* in, void** out, std::uint32_t op, void* ti) {
    if (op == 4) {
    type:
        out[0] = ti;
        GB_FIELD(std::uint16_t, out, 0x8) = 0;
        return;
    }
    if (op <= 1 || op == 2) return;
    if (op != 3) goto type;
    out[0] = sub_140a847f0(out[0], ti) != 0 ? in : nullptr;
}

}  // namespace

// App::ConfigureLuaBossVerification lambda managers.
void sub_14056baa0(void* in, void** out, std::uint32_t op) { ManageEmpty(in, out, op, GB_GP(void, 0x140c82d78)); }
void sub_14056bb10(void* in, void** out, std::uint32_t op) { ManageEmpty(in, out, op, GB_GP(void, 0x140c82d68)); }

// lambda(std::string const&)#1: one pointer capture stored in the buffer.
void sub_14056bb80(void** in, void** out, std::uint32_t op) {
    void* ti = GB_GP(void, 0x140c82d58);
    if (op == 4) {
    type:
        out[0] = ti;
        GB_FIELD(std::uint16_t, out, 0x8) = 0;
        return;
    }
    if (op <= 1) {
        out[0] = in[0];
        return;
    }
    if (op == 2) return;
    if (op != 3) goto type;
    out[0] = sub_140a847f0(out[0], ti) != 0 ? static_cast<void*>(in) : nullptr;
}

void sub_14056bc00(void* in, void** out, std::uint32_t op) { ManageEmpty(in, out, op, GB_GP(void, 0x140c82d48)); }

// 0x14056bc70: LUA_BOSS_DIALOG_ACCEPT logger, then 0x140566ac0(text).
std::uint64_t sub_14056bc70(void** c, RawString* text) {
    std::uint8_t* g = DiagState();
    std::uint32_t n = GB_FIELD(std::uint32_t, g, 0x3c4);
    GB_FIELD(std::uint32_t, g, 0x3c4) = n + 1;
    if (n <= 0x1f) {
        const char* kind = GB_GP(const char, 0x140c81632);  // "radar"
        if (sub_140a3ac60(text, GB_GP(const char, 0x140c81646), 0, 0x11) == ~std::uint64_t{0}) {
            kind = sub_140a3ac60(text, GB_GP(const char, 0x140c81658), 0, 0x12) == ~std::uint64_t{0}
                       ? GB_GP(const char, 0x140c8163d)    // "ordinary"
                       : GB_GP(const char, 0x140c81638);   // "boss"
        }
        std::uint8_t* app = *reinterpret_cast<std::uint8_t**>(c);
        RawString nm;
        sub_140558640(&nm, GB_FIELD(const char*, app, 0xbf28), GB_FIELD(std::uint64_t, app, 0xbf30));
        {
            StrPad pad{&nm, true};
            std::uint8_t* s = *reinterpret_cast<std::uint8_t**>(c);
            std::uint32_t pending = GB_FIELD(std::uint8_t, g, 0xa);
            void* hold = GB_FIELD(void*, s, 0xbd30);
            std::uint32_t tick = GB_FIELD(std::uint32_t, s, 0x1cc);
            std::uint32_t active;
            std::uint32_t exists;
            std::uint32_t ready;
            if (hold != nullptr && *static_cast<std::uint64_t*>(hold) != 0) {
                std::uint8_t* a2 = static_cast<std::uint8_t*>(sub_140008d50());
                std::uint32_t now = sub_1405bf190() != 0 ? GB_FIELD(std::uint32_t, a2, 0x1d4)
                                                         : GB_FIELD(std::uint32_t, a2, 0x1cc);
                ready = (now - GB_FIELD(std::uint32_t, s, 0xbfb0)) >= GB_FIELD(std::uint32_t, s, 0xbfbc);
                s = *reinterpret_cast<std::uint8_t**>(c);
                exists = sub_1402ad230(s + 0xbb38);
                void* h2 = GB_FIELD(void*, s, 0xbd30);
                if (h2 != nullptr && *static_cast<std::uint64_t*>(h2) != 0)
                    active = static_cast<std::uint8_t>(GB_FIELD(std::uint8_t, s, 0xbd70) ^ 1);
                else
                    active = 0;
            } else {
                exists = sub_1402ad230(s + 0xbb38);
                active = 0;
                ready = 0;
            }
            sub_140305160(GB_GP(const char, 0x140c81670), GB_FIELD(char*, g, 0x10), GB_FIELD(char*, g, 0x50), kind,
                          nm.ptr, GB_FIELD(std::uint32_t, s, 0xbfb4), active, exists, ready, pending, tick);
            pad.armed = false;
        }
        InlineDispose(&nm);
    }
    return sub_140566ac0(text);
}

// 0x14056c530 / 0x14056c540: destructor / deleting destructor (vtable 0x140c82cc0).
void sub_14056c530(void** self) {
    self[0] = GB_GP(void, 0x140c82cc0);
    sub_140ae9920(self);
}

void sub_14056c540(void** self) {
    self[0] = GB_GP(void, 0x140c82cc0);
    sub_140ae9920(self);
    sub_140af1ff0(self, 8);
}


// 0x14056c580: LUA_BOSS_HUD_DIAG logger.
void sub_14056c580(void** a1, const char* event, float x, float y, std::uint32_t finger) {
    std::uint8_t* app = static_cast<std::uint8_t*>(sub_140008d50());
    std::uint64_t off = static_cast<std::uint64_t>(finger) * 40;
    if (finger >= 12) off = 0;
    std::uint8_t* rec = GB_FIELD(std::uint8_t*, app, 0x9b8) + off;
    std::uint64_t target = GB_FIELD(std::uint64_t, rec, 0x18);
    std::uint8_t* app2 = static_cast<std::uint8_t*>(sub_140008d50());
    double dy = y;
    double dx = x;
    std::uint32_t tick = GB_FIELD(std::uint32_t, app2, 0x1cc);
    void* focus = SDL_GetKeyboardFocus();
    std::uint8_t* g = DiagState();
    std::uint8_t* st = static_cast<std::uint8_t*>(a1[0]);
    sub_140305160(GB_GP(const char, 0x140c817d0), GB_FIELD(char*, g, 0x10), GB_FIELD(char*, g, 0x50), event,
                  GB_FIELD(std::uint64_t, st, 0x20), GB_FIELD(std::uint64_t, st, 0x28),
                  GB_FIELD(std::uint64_t, st, 0x30), GB_FIELD(std::uint32_t, st, 0x48),
                  GB_FIELD(std::uint32_t, st, 0x4c), GB_FIELD(std::uint32_t, st, 0x50),
                  GB_FIELD(std::uint32_t, st, 0x54), finger, static_cast<std::uint32_t>(rec[2]),
                  static_cast<std::uint32_t>(rec[0]),
                  static_cast<std::uint32_t>(target == GB_FIELD(std::uint64_t, st, 0x38)),
                  static_cast<std::uint32_t>(target == 0), static_cast<std::uint32_t>(focus != nullptr), dx, dy,
                  tick);
}

// 0x14056c6d0: HUD input listener (input_start / input_end / input_move).
void sub_14056c6d0(void** a1, std::uint8_t* t) {
    if (t == nullptr) return;
    std::int32_t phase;
    if (GB_FIELD(std::int32_t, t, 0x00) != 0) {
        phase = static_cast<std::int32_t>(GB_FIELD(float, t, 0x10));
        if (static_cast<std::uint32_t>(phase) > 2) return;
    } else {
        GB_FIELD(std::int32_t, t, 0x00) = 1;
        GB_FIELD(std::uint32_t, t, 0x10) = 0;
        void* h = GB_FIELD(void*, t, 0x40);
        if (h != nullptr) {
            sub_140088ca0(GB_FIELD(void*, h, 0x8), t);
            phase = static_cast<std::int32_t>(GB_FIELD(float, t, 0x10));
            if (static_cast<std::uint32_t>(phase) > 2) return;
        } else {
            phase = 0;
        }
    }
    GB_FIELD(std::uint32_t, a1[0], 0x48) += 1;
    float x;
    float y;
    HudBeginPair(t + 0x48, x, y);
    std::uint32_t finger = HudBeginFinger(t + 0x90);
    const char* event = GB_GP(const char, 0x140c818b3);                  // "input_start"
    if (phase != 0)
        event = phase == 1 ? GB_GP(const char, 0x140c818bf)             // "input_end"
                           : GB_GP(const char, 0x140c818c9);            // "input_move"
    HudDiagCounted(a1, event, x, y, finger);
}

// 0x14056c890: touch_after_sdk.
void sub_14056c890(void** a1, std::uint8_t* t) {
    if (t == nullptr) return;
    GB_FIELD(std::uint32_t, a1[0], 0x4c) += 1;
    float x;
    float y;
    HudBeginPair(t, x, y);
    std::uint32_t finger = HudBeginFinger(t + 0x90);
    HudDiagCounted(a1, GB_GP(const char, 0x140c818d4), x, y, finger);
}

// 0x14056c9e0: target_removed.
void sub_14056c9e0(void** a1) {
    std::uint8_t* st = static_cast<std::uint8_t*>(a1[0]);
    std::uint32_t n = GB_FIELD(std::uint32_t, st, 0x58);
    GB_FIELD(std::uint32_t, st, 0x54) += 1;
    GB_FIELD(std::uint32_t, st, 0x58) = n + 1;
    if (n > 0x17) return;
    ::sub_14056c580(a1, GB_GP(const char, 0x140c818e4), 0.0f, 0.0f, 0);
}

// 0x14056ca30: console_start.
void sub_14056ca30(void** a1, std::uint8_t* t) {
    if (t == nullptr) return;
    float x;
    float y;
    HudBeginPair(t, x, y);
    std::uint32_t finger = HudBeginFinger(t + 0x90);
    HudDiagCounted(a1, GB_GP(const char, 0x140c818f3), x, y, finger);
}

// 0x14056cb70: console_end.
void sub_14056cb70(void** a1, std::uint8_t* t) {
    if (t == nullptr) return;
    float x;
    float y;
    HudBeginPair(t, x, y);
    std::uint32_t finger = HudBeginFinger(t + 0x90);
    HudDiagCounted(a1, GB_GP(const char, 0x140c81901), x, y, finger);
}

// 0x14056ccb0: console_move_delta.
void sub_14056ccb0(void** a1, std::uint8_t* t) {
    if (t == nullptr) return;
    GB_FIELD(std::uint32_t, a1[0], 0x5c) += 1;
    float x;
    float y;
    HudBeginPair(t + 0x48, x, y);
    std::uint32_t finger = HudBeginFinger(t + 0x90);
    HudDiagCounted(a1, GB_GP(const char, 0x140c8190d), x, y, finger);
}

// 0x14056ce10: selected.
void sub_14056ce10(void** a1) {
    GB_FIELD(std::uint8_t, DiagState(), 0x8) = 1;
    std::uint8_t* st = static_cast<std::uint8_t*>(a1[0]);
    std::uint32_t n = GB_FIELD(std::uint32_t, st, 0x58);
    GB_FIELD(std::uint32_t, st, 0x50) += 1;
    GB_FIELD(std::uint32_t, st, 0x58) = n + 1;
    if (n > 0x17) return;
    ::sub_14056c580(a1, GB_GP(const char, 0x140c81920), 0.0f, 0.0f, 0);
}

}  // namespace gt::testharness

GB_HOOK(0x1405663c0, gt::testharness::sub_1405663c0)
GB_HOOK(0x140566400, gt::testharness::sub_140566400)
GB_HOOK(0x140566480, gt::testharness::sub_140566480)
GB_HOOK(0x140566600, gt::testharness::sub_140566600)
GB_HOOK(0x1405669d0, gt::testharness::sub_1405669d0)
GB_HOOK(0x1405697e0, gt::testharness::sub_1405697e0)
GB_HOOK(0x140569960, gt::testharness::sub_140569960)
GB_HOOK(0x140569bf0, gt::testharness::sub_140569bf0)
GB_HOOK(0x14056b230, gt::testharness::sub_14056b230)
GB_HOOK(0x14056b430, gt::testharness::sub_14056b430)
GB_HOOK(0x14056ba00, gt::testharness::sub_14056ba00)
GB_HOOK(0x14056ba10, gt::testharness::sub_14056ba10)
GB_HOOK(0x14056ba20, gt::testharness::sub_14056ba20)
GB_HOOK(0x14056ba30, gt::testharness::sub_14056ba30)
GB_HOOK(0x14056ba40, gt::testharness::sub_14056ba40)
GB_HOOK(0x14056ba50, gt::testharness::sub_14056ba50)
GB_HOOK(0x14056ba60, gt::testharness::sub_14056ba60)
GB_HOOK(0x14056ba90, gt::testharness::sub_14056ba90)
GB_HOOK(0x14056baa0, gt::testharness::sub_14056baa0)
GB_HOOK(0x14056bb10, gt::testharness::sub_14056bb10)
GB_HOOK(0x14056bb80, gt::testharness::sub_14056bb80)
GB_HOOK(0x14056bc00, gt::testharness::sub_14056bc00)
GB_HOOK(0x14056bc70, gt::testharness::sub_14056bc70)
GB_HOOK(0x14056c530, gt::testharness::sub_14056c530)
GB_HOOK(0x14056c540, gt::testharness::sub_14056c540)
GB_HOOK(0x14056c580, gt::testharness::sub_14056c580)
GB_HOOK(0x14056c6d0, gt::testharness::sub_14056c6d0)
GB_HOOK(0x14056c890, gt::testharness::sub_14056c890)
GB_HOOK(0x14056c9e0, gt::testharness::sub_14056c9e0)
GB_HOOK(0x14056ca30, gt::testharness::sub_14056ca30)
GB_HOOK(0x14056cb70, gt::testharness::sub_14056cb70)
GB_HOOK(0x14056ccb0, gt::testharness::sub_14056ccb0)
GB_HOOK(0x14056ce10, gt::testharness::sub_14056ce10)
