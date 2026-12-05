// Batch 294 (gt-0295) pending types.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::app {

// Raw layout of a libstdc++ (GCC __cxx11 ABI) std::string: 0x20 bytes.
struct StdStringRaw {
    char* p;                 // +0x00 _M_dataplus._M_p
    std::uint64_t length;    // +0x08 _M_string_length
    char local_buf[16];      // +0x10 _M_local_buf
};
static_assert(offsetof(StdStringRaw, p) == 0x00);
static_assert(offsetof(StdStringRaw, length) == 0x08);
static_assert(offsetof(StdStringRaw, local_buf) == 0x10);
static_assert(sizeof(StdStringRaw) == 0x20);

}  // namespace gt::app
