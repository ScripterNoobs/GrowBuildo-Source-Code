// batch_444_types.hpp - layouts used by src_pending/gt/world/gt-0445.cpp.
// Only libstdc++ (GCC __cxx11 ABI) helper layouts; game objects are accessed
// through GB_FIELD with "// layout:" comments in the .cpp.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world::b444 {

// std::__cxx11::basic_string<char> (libstdc++): pointer, length, SSO buffer/capacity.
struct CxxString {
    char* ptr;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(offsetof(CxxString, ptr) == 0x00);
static_assert(offsetof(CxxString, len) == 0x08);
static_assert(offsetof(CxxString, cap) == 0x10);
static_assert(sizeof(CxxString) == 0x20);

}  // namespace gt::world::b444
