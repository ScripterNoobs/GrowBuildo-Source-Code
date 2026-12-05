// Batch gt-0440 (index 439): types for the std::function managers of the
// gt::lua::MakeClientLua*Bindings lambdas.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge {

// GCC __cxx11 std::string layout (32 bytes): data ptr, length, SSO buffer.
struct B439String {
    char* data;                 // +0x00
    std::uint64_t length;       // +0x08
    char local_buf[16];         // +0x10
};
static_assert(offsetof(B439String, data) == 0x00);
static_assert(offsetof(B439String, length) == 0x08);
static_assert(offsetof(B439String, local_buf) == 0x10);

// Heap-stored lambda capture: {std::shared_ptr<gt::ClientLua*>, std::string}.
// Size proven by operator new(0x30) / operator delete(p, 0x30).
struct B439Capture {
    void* object;               // +0x00 shared_ptr element pointer
    void* ctrl;                 // +0x08 shared_ptr control block (_Sp_counted_base*)
    B439String name;            // +0x10 captured std::string
};
static_assert(offsetof(B439Capture, object) == 0x00);
static_assert(offsetof(B439Capture, ctrl) == 0x08);
static_assert(offsetof(B439Capture, name) == 0x10);
static_assert(sizeof(B439Capture) == 0x30);

}  // namespace gt::lua_bridge
