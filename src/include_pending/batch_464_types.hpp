// batch_464_types.hpp - layouts observed by batch gt-0465 (index 464).
// Pending header; the importer merges it into include/gt/.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world::b464 {

// std::__cxx11::basic_string<char> as laid out in original stack frames.
struct RawString {
    char* ptr;              // +0x00
    std::uint64_t len;      // +0x08
    union {
        char buf[16];       // +0x10 (SSO)
        std::uint64_t cap;  // +0x10
    };
};
static_assert(offsetof(RawString, len) == 0x8);
static_assert(offsetof(RawString, buf) == 0x10);
static_assert(sizeof(RawString) == 0x20);

}  // namespace gt::world::b464
