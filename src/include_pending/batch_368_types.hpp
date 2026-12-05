// Types for batch gt-0369 (index 368).
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world::b368 {

// GCC __cxx11 std::string layout (32 bytes, SSO buffer of 16).
struct RawString {
    char* ptr;                    // +0x00
    std::uint64_t length;         // +0x08
    union {
        std::uint64_t capacity;   // +0x10
        char local[16];           // +0x10
    };
};
static_assert(offsetof(RawString, ptr) == 0x00);
static_assert(offsetof(RawString, length) == 0x08);
static_assert(offsetof(RawString, capacity) == 0x10);
static_assert(sizeof(RawString) == 0x20);

// boost::function function_buffer (as touched by the functor manager).
struct FunctionBuffer {
    void* obj_ptr;                // +0x00 (also type.type)
    std::uint16_t qualifiers;     // +0x08 const/volatile flags
};
static_assert(offsetof(FunctionBuffer, qualifiers) == 0x08);

}  // namespace gt::world::b368
