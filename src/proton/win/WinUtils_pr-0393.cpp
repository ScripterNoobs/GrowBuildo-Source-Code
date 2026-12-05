// Batch pr-0393 (batch index 392): Proton shared/win/WinUtils.cpp
//
//   0x140616650  LaunchURL(string url)
//
// Translated from the disassembly (rebuild-asm chunk 14060bdd0.asm, line 9267);
// Hex-Rays (9 warnings) and upstream Proton used as hints.  The std::string
// expression  string("Windows doesn't know how to open ") + url + string("\n\n...")
// is reproduced with the same original helpers (_M_create, _M_append,
// operator+(string&&, string&&)) and the inlined move constructor / move
// assignment; temporaries are disposed in the original order, and on unwinding
// by the same guards the original landing pads implement.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_392_types.hpp"

extern "C" {
void sub_140acf650(gt::enet::RawString* s);                                   // string::_M_dispose
char* sub_140ad2550(gt::enet::RawString* s, std::uint64_t* cap, std::uint64_t old_cap); // string::_M_create
gt::enet::RawString* sub_140ad2390(gt::enet::RawString* s, const char* p, std::uint64_t n); // string::_M_append
gt::enet::RawString* sub_140077ea0(gt::enet::RawString* out, gt::enet::RawString* a,
                                   gt::enet::RawString* b);                    // operator+(string&&, string&&)
[[noreturn]] void sub_140b99a30(const char* what);                            // __throw_length_error
__declspec(dllimport) void* __stdcall ShellExecuteA(void* hwnd, const char* op, const char* file,
                                                    const char* params, const char* dir, int show);
__declspec(dllimport) void* __stdcall GetForegroundWindow();
__declspec(dllimport) int __stdcall MessageBoxA(void* hwnd, const char* text, const char* caption,
                                                unsigned int type);
}

namespace proton {

using gt::enet::RawString;

namespace {

struct LocalStr392W {
    RawString s;
    LocalStr392W() { s.p = s.buf; }
    ~LocalStr392W() { sub_140acf650(&s); }
    LocalStr392W(const LocalStr392W&) = delete;
    LocalStr392W& operator=(const LocalStr392W&) = delete;
};

// string(const char*) for a literal of known length n (> 15): inlined _M_construct.
inline void ConstructLong(RawString* s, const char* lit, std::uint64_t n) {
    std::uint64_t cap = n;
    char* p = sub_140ad2550(s, &cap, 0);
    s->p = p;
    s->cap = cap;
    std::memcpy(p, lit, n);
    s->p[cap] = 0;
    s->n = cap;
}

// basic_string(basic_string&&) as inlined in the original.
inline void MoveConstruct(RawString* d, RawString* src) {
    d->p = d->buf;
    std::uint64_t n;
    if (src->p != src->buf) {
        d->p = src->p;
        d->cap = src->cap;
        n = src->n;
    } else {
        n = src->n;
        std::uint32_t cnt = static_cast<std::uint32_t>(n + 1) & 0x3f;
        for (std::uint32_t i = 0; i < cnt; ++i) d->buf[i] = src->buf[i];
    }
    d->n = n;
    src->p = src->buf;
    src->buf[0] = 0;
    src->n = 0;
}

// basic_string::operator=(basic_string&&) as inlined in the original.
inline void MoveAssign(RawString* d, RawString* src) {
    if (src->p == src->buf) {
        std::uint64_t n = src->n;
        if (n != 0) {
            if (n == 1)
                d->p[0] = src->buf[0];
            else
                std::memcpy(d->p, src->buf, n);
        }
        d->n = n;
        d->p[n] = 0;
    } else {
        char* oldp = d->p;
        std::uint64_t oldcap = d->cap;
        bool wasLocal = (oldp == d->buf);
        d->p = src->p;
        d->n = src->n;
        d->cap = src->cap;
        if (!wasLocal && oldp != nullptr) {
            src->p = oldp;
            src->cap = oldcap;
        } else {
            src->p = src->buf;
        }
    }
    src->n = 0;
    src->p[0] = 0;
}

}  // namespace

// 0x140616650
void LaunchURL(RawString* url) {
    int result = static_cast<int>(reinterpret_cast<std::intptr_t>(
        ShellExecuteA(nullptr, GB_GP(const char, 0x140c90e6d), url->p, nullptr, nullptr, 1)));
    if (result > 31 || result == 2) return;

    LocalStr392W s;
    s.s.buf[0] = 0;
    s.s.n = 0;
    {
        LocalStr392W tail;   // "\n\nYou need to use file explorer ..."
        ConstructLong(&tail.s,
                      "\n\nYou need to use file explorer and associate this file type with something first.",
                      82);
        LocalStr392W head;   // "Windows doesn't know how to open "
        ConstructLong(&head.s, "Windows doesn't know how to open ", 33);
        std::uint64_t urlLen = url->n;
        if (0x7ffffffffffffffeull - head.s.n < urlLen) {
            sub_140b99a30(GB_GP(const char, 0x140c90e72));   // "basic_string::append"
        }
        RawString* app = sub_140ad2390(&head.s, url->p, urlLen);
        LocalStr392W mid;
        MoveConstruct(&mid.s, app);
        LocalStr392W sum;
        sub_140077ea0(&sum.s, &mid.s, &tail.s);
        MoveAssign(&s.s, &sum.s);
    }
    const char* caption = url->p;
    const char* text = s.s.p;
    MessageBoxA(GetForegroundWindow(), text, caption, 0x10);
}

}  // namespace proton

GB_HOOK(0x140616650, proton::LaunchURL)
