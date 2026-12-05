// Types for batch index 347 (gt-0348): gt::ClientLuaUINative helpers.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge::b347 {

// GCC __cxx11 std::string raw layout (32 bytes): pointer, length, SSO buffer
// (the first 8 bytes of the buffer hold the capacity when heap allocated).
struct RawString {
    char* p;
    std::uint64_t n;
    char buf[16];
};
static_assert(offsetof(RawString, p) == 0x0);
static_assert(offsetof(RawString, n) == 0x8);
static_assert(offsetof(RawString, buf) == 0x10);
static_assert(sizeof(RawString) == 0x20);

// Raw layout of a GCC std::function<...> (32 bytes): _Any_data storage,
// _M_manager (+0x10), _M_invoker (+0x18).
struct RawFunction {
    std::uint8_t storage[16];
    void* manager;
    void* invoker;
};
static_assert(offsetof(RawFunction, storage) == 0x0);
static_assert(offsetof(RawFunction, manager) == 0x10);
static_assert(offsetof(RawFunction, invoker) == 0x18);
static_assert(sizeof(RawFunction) == 0x20);

// Proton Variant fields touched here (opaque, accessed by offset):
//   +0x00 u32 type (0 unused, 1 float, 3 vector2, 5 uint32)
//   +0x10 value (float / vector2 / uint32)
//   +0x20 std::string m_string (length at +0x28)
//   +0x40 pointer to the on-changed signal holder (signal at holder+8)

}  // namespace gt::lua_bridge::b347
