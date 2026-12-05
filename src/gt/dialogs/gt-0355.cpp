// Batch gt-0355 (batch index 354): gt-app functions 0x1405a1bf0..0x1405a23ad
// (dialogs / GenericDialog / Lua dialog UI; dialog self-test fixtures).
//
// Translated from text/chunks/1405979f0.asm (asm_line 7589 / 7855), Hex-Rays
// used as a hint only (both functions carry JUMPOUT markers that are just the
// noreturn __throw_length_error / _Unwind_Resume landing pads).
//
//   0x1405a1bf0  builds the "Live workshop fixture" dialog text:
//                [live ? "set_dialog_live|1|\n" : ""] + "add_textbox|..add_button|"
//                + nav_name + "|Navigate|...end_dialog|" + close_name
//                + "|Close||\nadd_quick_exit|\n"   (std::string operator+ chain,
//                hidden result pointer in rcx).
//   0x1405a20c0  lambda body: builds the skinned native dialog text
//                ("add_native_skin|...end_dialog|" + name + "|Cancel|OK|\n..."),
//                hands it to 0x14029f8f0 and throws
//                std::runtime_error("skinned native dialog starts") when that
//                returns false.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_354_types.hpp"

extern "C" {
// runtime / std helpers (original instances)
std::uint64_t sub_1409e1260(const char* s) __asm__("strlen");                    // strlen (CRT import thunk)
void sub_140af1ff0(void* p, std::uint64_t n);                                     // operator delete(sized)
[[noreturn]] void sub_140b99a30(const char* what);                                // __throw_length_error
void sub_140acf650(gt::enet::RawString* s);                                       // basic_string::_M_dispose
char* sub_140ad2550(gt::enet::RawString* s, std::uint64_t* cap, std::uint64_t old);  // basic_string::_M_create
gt::enet::RawString* sub_140ad2390(gt::enet::RawString* s, const char* p, std::uint64_t n);  // basic_string::_M_append
void* sub_140af2120(std::uint64_t size);                                          // __cxa_allocate_exception
void sub_140af2410(void* obj);                                                    // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dtor)(void*));     // __cxa_throw
void sub_140abd5c0(void* self, const char* what);                                 // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* self);                                                   // std::runtime_error::~runtime_error

// game code
void sub_140297e00(void* obj);
bool sub_14029f8f0(void* obj, gt::enet::RawString* text, void* p2, std::int32_t zero,
                   std::int32_t flag, void* p5);
}

namespace gt::dialogs {

using gt::enet::RawString;

namespace {

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// std::string local of the original frame. The normal path disposes it inline
// (operator delete(p, cap + 1)); the landing pads call _M_dispose.
struct Str354 {
    RawString s;
    bool live;
    Str354() : live(true) {
        s.p = s.buf;
    }
    ~Str354() {
        if (live) sub_140acf650(&s);
    }
    void DisposeInline() {
        if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
        live = false;
    }
    Str354(const Str354&) = delete;
    Str354& operator=(const Str354&) = delete;
};

// std::string move construction from an operator+ result (libstdc++ inline):
// the SSO buffer is copied with (uint32)(len + 1) bytes, heap storage is
// stolen; the source becomes an empty SSO string.
inline void MoveFrom354(RawString* d, RawString* r) {
    d->p = d->buf;
    if (r->p == r->buf) {
        __builtin_memcpy(d->buf, r->buf, static_cast<std::uint32_t>(r->n + 1));
    } else {
        d->p = r->p;
        d->cap = r->cap;
    }
    std::uint64_t n = r->n;
    r->p = r->buf;
    r->buf[0] = 0;
    r->n = 0;
    d->n = n;
}

}  // namespace

// 0x1405a1bf0
RawString* BuildLiveWorkshopFixtureDialog(RawString* out, const char* close_name,
                                          const char* nav_name, bool live) {
    Str354 s0;  // [rsp+0x40]
    if (live) {
        std::uint64_t cap = 0x13;
        char* p = sub_140ad2550(&s0.s, &cap, 0);
        s0.s.p = p;
        s0.s.cap = cap;
        __builtin_memcpy(p, "set_dialog_live|1|\n", 0x13);
        std::uint64_t n = cap;
        s0.s.p[n] = 0;
        s0.s.n = n;
        if (n + 0x800000000000005bull <= 0x59)
            sub_140b99a30(GB_GP(const char, 0x140c87c82));  // "basic_string::append"
    } else {
        s0.s.buf[0] = 0;
        s0.s.n = 0;
    }
    // "add_textbox|Live workshop fixture|left|\nadd_text_input|value|Value|Initial|24|\nadd_button|"
    RawString* r = sub_140ad2390(&s0.s, GB_GP(const char, 0x140c87d40), 0x5a);
    Str354 s1;  // [rsp+0x60]
    MoveFrom354(&s1.s, r);
    std::uint64_t len = sub_1409e1260(nav_name);
    if (0x7ffffffffffffffeull - s1.s.n < len) sub_140b99a30(GB_GP(const char, 0x140c87c82));
    r = sub_140ad2390(&s1.s, nav_name, len);
    Str354 s2;  // [rsp+0x80]
    MoveFrom354(&s2.s, r);
    if (s2.s.n + 0x8000000000000066ull <= 0x64) sub_140b99a30(GB_GP(const char, 0x140c87c82));
    // "|Navigate|noflags|\nadd_button|other|Other action|noflags|\nadd_checkbox|enabled|Enabled|0|\nend_dialog|"
    r = sub_140ad2390(&s2.s, GB_GP(const char, 0x140c87da0), 0x65);
    Str354 s3;  // [rsp+0xa0]
    MoveFrom354(&s3.s, r);
    len = sub_1409e1260(close_name);
    if (0x7ffffffffffffffeull - s3.s.n < len) sub_140b99a30(GB_GP(const char, 0x140c87c82));
    r = sub_140ad2390(&s3.s, close_name, len);
    Str354 s4;  // [rsp+0xc0]
    MoveFrom354(&s4.s, r);
    if (s4.s.n + 0x800000000000001aull <= 0x18) sub_140b99a30(GB_GP(const char, 0x140c87c82));
    // "|Close||\nadd_quick_exit|\n"
    r = sub_140ad2390(&s4.s, GB_GP(const char, 0x140c87e06), 0x19);
    MoveFrom354(out, r);
    s4.DisposeInline();
    s3.DisposeInline();
    s2.DisposeInline();
    s1.DisposeInline();
    s0.DisposeInline();
    return out;
}

// 0x1405a20c0 — lambda body; cap: [0] dialog owner, [2] argument, [3] -> argument.
void ShowSkinnedNativeDialogFixture(void** cap, const char* name, std::uint8_t flag) {
    std::int32_t flag32 = flag;
    sub_140297e00(cap[0]);
    void* owner = cap[0];
    void* p2 = cap[2];
    void* p5 = *static_cast<void**>(cap[3]);
    Str354 s80;  // [rsp+0x80]
    std::uint64_t c = 0x43;
    char* p = sub_140ad2550(&s80.s, &c, 0);
    s80.s.p = p;
    s80.s.cap = c;
    __builtin_memcpy(p, "add_native_skin|\nadd_text_input|value|Value|Initial|12|\nend_dialog|", 0x43);
    std::uint64_t n = c;
    s80.s.p[n] = 0;
    s80.s.n = n;
    std::uint64_t len = sub_1409e1260(name);
    if (0x7ffffffffffffffeull - n < len) sub_140b99a30(GB_GP(const char, 0x140c87c82));
    RawString* r = sub_140ad2390(&s80.s, name, len);
    Str354 s60;  // [rsp+0x60]
    MoveFrom354(&s60.s, r);
    if (s60.s.n + 0x800000000000001dull <= 0x1b) sub_140b99a30(GB_GP(const char, 0x140c87c82));
    // "|Cancel|OK|\nadd_quick_exit|\n"
    r = sub_140ad2390(&s60.s, GB_GP(const char, 0x140c87e20), 0x1c);
    Str354 s40;  // [rsp+0x40]
    MoveFrom354(&s40.s, r);
    s60.DisposeInline();
    s80.DisposeInline();
    if (!sub_14029f8f0(owner, &s40.s, p2, 0, flag32, p5)) {
        void* exc = sub_140af2120(16);
        {
            Exc354Guard ge{exc};
            sub_140abd5c0(exc, GB_GP(const char, 0x140c87e3d));  // "skinned native dialog starts"
            ge.obj = nullptr;
        }
        sub_140af2760(exc, GB_G(void*, 0x140d06a80), &sub_140abd840);
    }
    s40.DisposeInline();
}

}  // namespace gt::dialogs

GB_HOOK(0x1405a1bf0, gt::dialogs::BuildLiveWorkshopFixtureDialog)
GB_HOOK(0x1405a20c0, gt::dialogs::ShowSkinnedNativeDialogFixture)
