// Batch 331 (gt-0332) pending types and inline helpers.
//
// Layouts of the stack objects that the NativeWorldView::VerifyLuaLaserNative /
// VerifyLuaPlatformRenderingNative harness lambdas build (game packet +
// extra-data vector, std::function objects, std::string temporaries) and the
// exception helpers they use.  Every out-of-line piece binds to the ORIGINAL
// runtime instance through its sub_<va> symbol.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/orig.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                                // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* exc);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);    // __cxa_throw
void sub_140abd5c0(void* exc, const char* what);                        // runtime_error(const char*)
void sub_140abd6b0(void* exc, const void* what);                        // runtime_error(const string&)
void sub_140abd840(void* exc);                                          // ~runtime_error()
}

namespace gt::b331 {

// std::__cxx11::string layout.
struct RawString {
    char* ptr;          // +0x00
    std::uint64_t len;  // +0x08
    union {
        std::uint64_t cap;
        char buf[16];
    };                  // +0x10
};
static_assert(offsetof(RawString, len) == 0x08);
static_assert(offsetof(RawString, buf) == 0x10);
static_assert(sizeof(RawString) == 0x20);

// std::vector<unsigned char> layout.
struct U8Vec {
    std::uint8_t* b;  // +0x00 begin
    std::uint8_t* e;  // +0x08 end
    std::uint8_t* c;  // +0x10 end of storage
};
static_assert(sizeof(U8Vec) == 0x18);

// Game packet (0x38 bytes) followed by a pointer to its header and the
// extra-data vector (same stack object as in batch gt-0301).
struct PacketWithExtra {
    std::uint8_t data[0x38];  // +0x00
    std::uint8_t* hdr;        // +0x38 (points at data)
    U8Vec extra;              // +0x40
};
static_assert(offsetof(PacketWithExtra, hdr) == 0x38);
static_assert(offsetof(PacketWithExtra, extra) == 0x40);
static_assert(sizeof(PacketWithExtra) == 0x58);

// libstdc++ std::function layout.
using FnManager = bool (*)(void* dst, const void* src, int op);
struct Fn {
    void* storage[2];  // +0x00
    FnManager mgr;     // +0x10
    void* inv;         // +0x18
};
static_assert(offsetof(Fn, mgr) == 0x10);
static_assert(sizeof(Fn) == 0x20);

struct FnGuard {
    Fn* f;
    ~FnGuard() {
        if (f->mgr != nullptr) f->mgr(f, f, 3);
    }
};

// Frees a vector<unsigned char> buffer (begin, end-of-storage).
struct U8VecGuard {
    U8Vec* v;
    ~U8VecGuard() {
        if (v->b != nullptr) sub_140af1ff0(v->b, static_cast<std::uint64_t>(v->c - v->b));
    }
};

// std::string destructor (_M_dispose).
struct StrGuard {
    RawString* s;
    ~StrGuard() {
        if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
    }
};

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

// Readback result of 0x14051ca80: width, height and RGBA bytes.
struct PixelReadback {
    std::int32_t w;  // +0x00
    std::int32_t h;  // +0x04
    U8Vec pixels;    // +0x08
};
static_assert(offsetof(PixelReadback, h) == 0x04);
static_assert(offsetof(PixelReadback, pixels) == 0x08);

// Inline basic_string(const char*) for literals longer than 15 chars, as
// emitted (_M_create, copy, length taken from the returned capacity).
inline void StrFromLong(RawString* s, const char* lit, std::uint64_t n) {
    s->ptr = s->buf;
    std::uint64_t cap = n;
    char* p = sub_140ad2550(s, &cap, 0);
    s->ptr = p;
    s->cap = cap;
    std::memcpy(p, lit, n);
    std::uint64_t len = cap;
    s->ptr[len] = 0;
    s->len = len;
}

// throw std::runtime_error(const char*)  (typeinfo via .refptr 0x140d06a80).
[[noreturn]] inline void ThrowRuntimeErrorC(const char* what) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140abd5c0(exc, what);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// throw std::runtime_error(const std::string&).
[[noreturn]] inline void ThrowRuntimeErrorS(const RawString* what) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140abd6b0(exc, what);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

}  // namespace gt::b331
