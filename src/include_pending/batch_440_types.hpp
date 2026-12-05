// Batch gt-0441 (index 440): layouts used by src_pending/gt/lua_bridge/gt-0441.cpp.
// Only standard-library object shapes (GCC __cxx11 ABI) are described here; game
// objects are reached with GB_FIELD at observed offsets.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::b440 {

// std::__cxx11::basic_string<char> (0x20 bytes, SSO buffer at +0x10).
struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(offsetof(RawString, ptr) == 0x0);
static_assert(offsetof(RawString, len) == 0x8);
static_assert(offsetof(RawString, buf) == 0x10);
static_assert(sizeof(RawString) == 0x20);

// std::basic_string_view<char> (libstdc++: length first).
struct StrView {
    std::uint64_t len;
    const char* ptr;
};
static_assert(offsetof(StrView, len) == 0x0);
static_assert(offsetof(StrView, ptr) == 0x8);
static_assert(sizeof(StrView) == 0x10);

// std::initializer_list / span of string_view: {begin, count}.
struct StrViewList {
    const StrView* begin;
    std::uint64_t count;
};
static_assert(offsetof(StrViewList, count) == 0x8);

// std::function<...> storage (0x20 bytes).
using FnManager = bool (*)(void* dst, const void* src, int op);
struct RawFunction {
    void* functor[2];   // _Any_data
    FnManager manager;  // +0x10
    void* invoker;      // +0x18
};
static_assert(offsetof(RawFunction, manager) == 0x10);
static_assert(offsetof(RawFunction, invoker) == 0x18);
static_assert(sizeof(RawFunction) == 0x20);

// std::vector<uint8_t> (begin, end, end_of_storage).
struct RawByteVector {
    std::uint8_t* begin;
    std::uint8_t* end;
    std::uint8_t* cap;
};
static_assert(sizeof(RawByteVector) == 0x18);

// _Rb_tree_node<std::pair<const std::string, V>>: key string at +0x20.
// _Rb_tree_node<std::pair<const uint32_t, std::string>>: key at +0x20, value string at +0x28.

}  // namespace gt::b440
