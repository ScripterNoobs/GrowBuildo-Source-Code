// Batch 334 (gt-0335) pending types and inline helpers.
//
// Stack/heap layouts used by the App::VerifyLuaFlappy / VerifyFishingNetwork
// harness code of this batch (hand-spot field snapshot guard, std::string and
// std::function temporaries).  Every out-of-line piece binds to the ORIGINAL
// runtime instance through its sub_<va> symbol.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void sub_140af2410(void* exc);                    // __cxa_free_exception
void sub_140acf650(void* str);                    // std::__cxx11::string::_M_dispose()
}

namespace gt::b334 {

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

// Calls the original out-of-line string::_M_dispose (as the landing pads and
// the normal paths of this batch do).
struct StrDisposeGuard {
    RawString* s;
    ~StrDisposeGuard() { sub_140acf650(s); }
};

// libstdc++ std::function layout.
using FnManager = bool (*)(void* dst, const void* src, int op);
struct Fn {
    void* storage[2];  // +0x00
    FnManager mgr;     // +0x10
    void* inv;         // +0x18
};
static_assert(offsetof(Fn, mgr) == 0x10);
static_assert(sizeof(Fn) == 0x20);

// Pair of std::function objects passed by pointer to 0x14079c120; its
// destructor (out of line at 0x140b71e8e) destroys the second, then the first.
struct FnPair {
    Fn first;   // +0x00
    Fn second;  // +0x20
};
static_assert(offsetof(FnPair, second) == 0x20);
static_assert(sizeof(FnPair) == 0x40);

struct FnPairGuard {
    FnPair* p;
    ~FnPairGuard() {
        if (p->second.mgr != nullptr) p->second.mgr(&p->second, &p->second, 3);
        if (p->first.mgr != nullptr) p->first.mgr(&p->first, &p->first, 3);
    }
};

// Snapshot of the 18 four-byte hand-spot fields plus four byte fields,
// taken by the guard constructor 0x14052dc70 and written back by 0x14052dac0.
struct HandSpotSnapshot {
    void* owner;               // +0x00 (holds the storage pointer at +0x1470)
    std::uint32_t fields[18];  // +0x08
    std::uint8_t b_e10;        // +0x50 <- storage +0xe10
    std::uint8_t b_e24;        // +0x51 <- storage +0xe24
    std::uint8_t b_e60;        // +0x52 <- storage +0xe60
    std::uint8_t b_e61;        // +0x53 <- storage +0xe61
};
static_assert(offsetof(HandSpotSnapshot, fields) == 0x08);
static_assert(offsetof(HandSpotSnapshot, b_e10) == 0x50);
static_assert(offsetof(HandSpotSnapshot, b_e24) == 0x51);
static_assert(offsetof(HandSpotSnapshot, b_e60) == 0x52);
static_assert(offsetof(HandSpotSnapshot, b_e61) == 0x53);

// Zero-initialised 0x198-byte stack object handed to 0x1407e6f80 and
// destroyed by 0x1401b2150.
struct Opaque198 {
    std::uint8_t raw[0x198];
};
static_assert(sizeof(Opaque198) == 0x198);

// Two floats returned through a hidden result pointer by 0x1402ade20.
struct Float2 {
    float x;  // +0x00
    float y;  // +0x04
};
static_assert(sizeof(Float2) == 8);

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

struct SizedDeleteGuard {
    void* p;
    std::uint64_t size;
    bool armed;
    ~SizedDeleteGuard() {
        if (armed) sub_140af1ff0(p, size);
    }
};

}  // namespace gt::b334
