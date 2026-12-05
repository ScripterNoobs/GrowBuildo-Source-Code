// Batch 427 (gt-0428) pending types: 0x1406e7100 .. 0x1406e80fd.
// Layouts observed in out/cache/text.dis (0x1406e71c0) only; nothing here is
// a shared owner struct, everything else is accessed through byte offsets.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::testharness::b427 {

// libstdc++ __cxx11 std::string as laid out in the original.
struct RawStr {
    char* p;                 // +0x00
    std::uint64_t n;         // +0x08
    union {
        char buf[16];        // +0x10 SSO buffer
        std::uint64_t cap;   // +0x10 capacity when heap-allocated
    };
};
static_assert(offsetof(RawStr, n) == 0x08);
static_assert(offsetof(RawStr, buf) == 0x10);
static_assert(sizeof(RawStr) == 0x20);

// std::string_view-like key argument of 0x1406e71c0 (size first, then data).
struct KeyView {
    std::uint64_t len;       // +0x00
    const char* data;        // +0x08
};
static_assert(offsetof(KeyView, data) == 0x08);

// 16-byte {T*, control block*} pair (std::shared_ptr / std::weak_ptr).
struct PtrPair {
    void* ptr;               // +0x00
    void* ctrl;              // +0x08
};
static_assert(sizeof(PtrPair) == 0x10);

}  // namespace gt::testharness::b427
