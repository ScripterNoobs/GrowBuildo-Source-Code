// Batch gt-0201 (batch index 200): 0x1402b6010 - the "Dialog opening input"
// self-test step of the dialog test harness.  A timed state machine (state at
// +0x330, phase start tick at +0x334) that opens a fixture dialog, feeds early
// text/backspace, wheel, drag, Enter, quick-exit and overlapping-close input
// and checks the dialog's reactions.  Translated from out/cache/text.dis
// (authoritative; Hex-Rays had 23 warnings and dropped the float arguments)
// with ida-full as a hint.  The dialog object's layout is accessed by
// observed offset (GB_FIELD) because no owner header defines it yet.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
std::uint32_t sub_1400eeb70();                                // tick count (ms)
char* sub_140008d50();                                        // app singleton accessor
std::uint64_t sub_1405c0d60(const char* fmt, ...);            // failure logger
std::uint64_t sub_140305160(const char* fmt, ...);            // self-test logger
void sub_140075c40(gt::enet::RawString* s, const char* src, void* alloc);  // std::string(const char*)
void sub_140acf650(gt::enet::RawString* s);                   // basic_string::_M_dispose
gt::enet::RawString* sub_140ad2390(gt::enet::RawString* s, const char* src, std::uint64_t n);  // _M_append
gt::enet::RawString* sub_140ad0ee0(gt::enet::RawString* s, const char* src);  // append(const char*)
[[noreturn]] void sub_140b99a30(const char* what);            // std::__throw_length_error
bool sub_14029f8f0(void* dlg, gt::enet::RawString* text, void* arg, std::uint32_t a4,
                   std::uint32_t a5, void* a6);               // open dialog from text
void sub_1402b4bf0(void* dlg, gt::enet::RawString* text);     // type text into focused input
void* sub_1402b5330(void* dlg, int key);                      // key press
void* sub_1402ae1e0(gt::enet::RawString* result, void* dlg, gt::enet::RawString* name);  // input value
bool sub_140076850(void* str, const char* s);                 // string == const char*
void sub_140294e90(void* dlg);
void* sub_1402ade20(void* result_xy, void* dlg, gt::enet::RawString* name);  // entity position
void sub_140071a60(void* app, float delta);                   // wheel event
void* sub_1405f56d0(void* result_xy, void* entity);
void sub_1402ae530(void* entity, float value);
void sub_1402ae020(void* dlg, const char* name);              // click named entity
void* sub_1405e9310(void* root, gt::enet::RawString* name);   // find child entity
void* sub_1405e98f0(void* entity, gt::enet::RawString* name); // get component
void* sub_1405cfad0(void* vars, gt::enet::RawString* key);    // variant lookup/insert
void sub_140088ca0(void* signal, void* var);
void sub_140061ac0(void* app, float x, float y);              // pointer down
std::uint64_t sub_1405d3270(int phase, float x, float y, int flags);  // pointer event
void sub_1400ed0b0(void* app, float x, float y);              // pointer up
}

namespace gt::dialogs {

using gt::enet::RawString;

namespace {

template <class T>
T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// std::string temporary built with the original out-of-line constructor and
// destroyed with the original _M_dispose (also on unwinding).
struct TmpStr {
    RawString s;
    explicit TmpStr(const char* src) {
        char alloc;
        sub_140075c40(&s, src, &alloc);
    }
    ~TmpStr() { sub_140acf650(&s); }
    TmpStr(const TmpStr&) = delete;
    TmpStr& operator=(const TmpStr&) = delete;
};

// std::string returned by value; only disposed once the producer returned.
struct ResultStr {
    RawString s;
    bool armed = false;
    ~ResultStr() {
        if (armed) sub_140acf650(&s);
    }
};

#define Lit(VA) GB_GP(const char, VA)

inline std::uint64_t Fail(const char* reason) {
    sub_1405c0d60(GB_GP(const char, 0x140c16280), reason);  // "Dialog opening input: %s"
    return 0xffffffffull;
}

inline void NextState(char* self) { F<std::int32_t>(self, 0x330) = F<std::int32_t>(self, 0x330) + 1; }

struct XY {
    float x, y;
    std::uint8_t pad[24];
};

// Reads the "disabled" variant of a Button2D component and forces it to an
// int (type 5) when still unset.  Returns false when the variant had no
// signal to notify (the original then skips reading the value).
inline bool ReadDisabled(char* self, const char* button, std::int32_t* value) {
    void* root = F<void*>(self, 0x248);
    TmpStr name(button);
    void* ent = sub_1405e9310(root, &name.s);
    TmpStr comp(GB_GP(const char, 0x140c16156));             // "Button2D"
    char* c = static_cast<char*>(sub_1405e98f0(ent, &comp.s));
    TmpStr key(GB_GP(const char, 0x140c1615f));              // "disabled"
    char* v = static_cast<char*>(sub_1405cfad0(c + 0x40, &key.s));
    if (F<std::int32_t>(v, 0) == 0) {
        char* sig = F<char*>(v, 0x40);
        F<std::int32_t>(v, 0) = 5;
        F<std::int32_t>(v, 0x10) = 0;
        if (sig == nullptr) return false;
        sub_140088ca0(F<void*>(sig, 8), v);
    }
    *value = F<std::int32_t>(v, 0x10);
    return true;
}

}  // namespace

// 0x1402b6010: one step of the "Dialog opening input" self-test.  Returns 0
// while running, 1 when finished, 0xffffffff on failure.
std::uint64_t DialogOpeningInputTestStep(char* self, void* arg) {
    std::uint32_t now = sub_1400eeb70();
    std::int32_t state = F<std::int32_t>(self, 0x330);
    std::uint32_t elapsed = now - F<std::uint32_t>(self, 0x334);
    switch (static_cast<std::uint32_t>(state)) {
    case 0: {
        TmpStr text(Lit(0x140c161b8));
        for (int i = 60; i != 0; --i) {
            if (text.s.n + 0x800000000000002aull <= 0x28) sub_140b99a30(Lit(0x140c15fb2));
            sub_140ad2390(&text.s, Lit(0x140c16208), 0x29);
        }
        sub_140ad0ee0(&text.s, Lit(0x140c16238));
        if (!sub_14029f8f0(self, &text.s, arg, 1, 1, nullptr)) {
            return Fail(Lit(0x140c1626f));                     // "fixture creation"
        }
        F<std::uint32_t>(self, 0x334) = sub_1400eeb70();
        break;
    }
    case 1: {
        if (elapsed <= 0x4f) return 0;
        {
            TmpStr s(Lit(0x140c16299));                         // "X"
            sub_1402b4bf0(self, &s.s);
        }
        sub_1402b5330(self, 8);
        {
            TmpStr s(Lit(0x140c1629b));                         // "Y"
            sub_1402b4bf0(self, &s.s);
        }
        break;
    }
    case 2: {
        if (elapsed <= 0x9f) return 0;
        bool eq;
        {
            TmpStr key(Lit(0x140c1629d));                       // "value"
            ResultStr val;
            sub_1402ae1e0(&val.s, self, &key.s);
            val.armed = true;
            eq = sub_140076850(&val.s, Lit(0x140c162a3));       // "InitialY"
        }
        if (!eq) return Fail(Lit(0x140c162b0));
        sub_140294e90(self);
        char* p = F<char*>(sub_140008d50(), 0x9b8);
        {
            TmpStr key(Lit(0x140c162d6));                       // "scroll"
            XY xy;
            sub_1402ade20(&xy, self, &key.s);
            float old4 = F<float>(p, 4);
            float old8 = F<float>(p, 8);
            F<float>(p, 4) = xy.x;
            F<float>(p, 8) = xy.y;
            F<float>(p, 0xc) = old4;
            F<float>(p, 0x10) = old8;
        }
        const float* table = GB_GP(const float, 0x140c16c60);
        for (int i = 0; i != 7; ++i) {
            float d = table[i];
            sub_140071a60(sub_140008d50(), d);
        }
        break;
    }
    case 3: {
        if (elapsed <= 0xef) return 0;
        void* e = F<void*>(self, 0x240);
        if (e != nullptr) {
            XY xy;
            sub_1405f56d0(&xy, e);
            if (!(xy.y == 0.0f)) return Fail(Lit(0x140c162e0));
            e = F<void*>(self, 0x240);
        }
        sub_1402ae530(e, 0.0f);
        sub_1402ae020(self, Lit(0x140c16305));                 // "_button_early"
        break;
    }
    case 4: {
        if (elapsed <= 0x13f) return 0;
        void** d = F<void**>(self, 0x1f8);
        if (d == nullptr || *d == nullptr || F<std::uint8_t>(self, 0x238) != 0 ||
            F<std::uint64_t>(self, 0x498) != 0) {
            return Fail(Lit(0x140c16318));
        }
        sub_1402ae530(F<void*>(self, 0x240), 0.0f);
        void* e = F<void*>(self, 0x240);
        float y = 0.0f;
        if (e != nullptr) {
            XY xy;
            sub_1405f56d0(&xy, e);
            y = xy.y;
        }
        F<float>(self, 0x348) = y;
        {
            TmpStr key(Lit(0x140c162d6));                       // "scroll"
            XY xy;
            sub_1402ade20(&xy, self, &key.s);
            std::uint64_t bits;
            __builtin_memcpy(&bits, &xy, 8);
            F<std::uint64_t>(self, 0x34c) = bits;  // original copies the 8 bytes via rax
        }
        char* app = sub_140008d50();
        sub_140061ac0(app, F<float>(self, 0x34c), F<float>(self, 0x350));
        break;
    }
    case 5: {
        if (elapsed <= 0x18f) return 0;
        sub_140008d50();
        float y = F<float>(self, 0x350) - GB_G(const float, 0x140c16d58);
        sub_1405d3270(2, F<float>(self, 0x34c), y, 0);
        break;
    }
    case 6: {
        if (elapsed <= 0x1df) return 0;
        void* e = F<void*>(self, 0x240);
        float y = 0.0f;
        if (e != nullptr) {
            XY xy;
            sub_1405f56d0(&xy, e);
            y = xy.y;
        }
        if (F<float>(self, 0x348) >= y) return Fail(Lit(0x140c16340));
        char* app = sub_140008d50();
        float yy = F<float>(self, 0x350) - GB_G(const float, 0x140c16d58);
        sub_1400ed0b0(app, F<float>(self, 0x34c), yy);
        sub_1402ae530(F<void*>(self, 0x240), 0.0f);
        break;
    }
    case 7: {
        if (elapsed <= 0x2cf) return 0;
        std::int32_t disabled = 0;
        if (!ReadDisabled(self, Lit(0x140c1614c), &disabled) || disabled != 1) {  // "button_ok"
            return Fail(Lit(0x140c16361));                     // "early content button enabled"
        }
        sub_1402b5330(self, 13);
        if (F<std::uint64_t>(self, 0x498) != 0) return Fail(Lit(0x140c16380));
        break;
    }
    case 8: {
        if (elapsed <= 0x333) return 0;
        if (elapsed > 0x383) return Fail(Lit(0x140c163a8));
        std::int32_t disabled = 0;
        if (ReadDisabled(self, Lit(0x140c16305), &disabled) && disabled != 0) {  // "_button_early"
            return Fail(Lit(0x140c163d0));
        }
        sub_1402ae530(F<void*>(self, 0x240), 0.0f);
        sub_1402ae020(self, Lit(0x140c16305));                 // "_button_early"
        break;
    }
    case 9: {
        if (elapsed <= 0x35b) return 0;
        const char* reply = Lit(0x140c163f8);
        void** d = F<void**>(self, 0x1f8);
        bool cleanupFail;
        if (d != nullptr && *d != nullptr) {
            if (F<std::uint8_t>(self, 0x238) == 0) return Fail(Lit(0x140c1644e));
            if (!sub_140076850(self + 0x378, reply)) return Fail(Lit(0x140c1644e));
            cleanupFail = GB_G(std::uint64_t, 0x140ded888) != 0;
        } else {
            if (!sub_140076850(self + 0x378, reply)) return Fail(Lit(0x140c1644e));
            if (F<std::uint64_t>(self, 0x210) != F<std::uint64_t>(self, 0x208) ||
                F<std::uint64_t>(self, 0x228) != F<std::uint64_t>(self, 0x220)) {
                cleanupFail = GB_G(std::uint64_t, 0x140ded888) != 0;
            } else {
                cleanupFail = true;
            }
        }
        if (cleanupFail) return Fail(Lit(0x140c164c6));        // "closing tree/focus cleanup"
        *F<char*>(self, 0x378) = 0;
        F<std::uint64_t>(self, 0x380) = 0;
        bool ok;
        {
            TmpStr text(Lit(0x140c16470));
            ok = sub_14029f8f0(self, &text.s, arg, 0, 1, nullptr);
        }
        if (!ok) return Fail(Lit(0x140c164e8));
        F<std::uint32_t>(self, 0x334) = sub_1400eeb70();
        break;
    }
    case 10: {
        if (elapsed <= 0x63) return 0;
        sub_1402ae020(self, Lit(0x140c1650d));                 // "button_quick_exit"
        break;
    }
    case 11: {
        if (elapsed <= 0x9f) return 0;
        void** d = F<void**>(self, 0x1f8);
        if (d != nullptr && *d != nullptr && F<std::uint8_t>(self, 0x238) == 0) {
            return Fail(Lit(0x140c16520));
        }
        if (F<std::uint64_t>(self, 0x380) != 0) return Fail(Lit(0x140c16520));
        break;
    }
    case 12: {
        void** d = F<void**>(self, 0x1f8);
        if (d != nullptr && *d != nullptr) return 0;
        if (F<std::uint64_t>(self, 0x210) != F<std::uint64_t>(self, 0x208)) return 0;
        if (F<std::uint64_t>(self, 0x228) != F<std::uint64_t>(self, 0x220)) return 0;
        if (GB_G(std::uint64_t, 0x140ded888) != 0) return Fail(Lit(0x140c165e8));
        char* p = F<char*>(sub_140008d50(), 0x9b8);
        if (F<std::uint8_t>(p, 2) != 0) return Fail(Lit(0x140c165e8));
        sub_140305160(Lit(0x140c16548));
        break;
    }
    default:
        return 1;
    }
    NextState(self);
    return 0;
}

#undef Lit

}  // namespace gt::dialogs

GB_HOOK(0x1402b6010, gt::dialogs::DialogOpeningInputTestStep)
