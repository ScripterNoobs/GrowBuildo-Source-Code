// batch_538 (gt-0539) pending shared types; the importer merges this into include/.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge {

// Transfer limits checked by 0x1409547c0 (five 64-bit limits, each must be
// 1..N; the meaning of each slot is not named by the binary).
struct LuaTransferLimits {
    std::uint64_t limit_00;  // +0x00  1..0x20
    std::uint64_t limit_08;  // +0x08  1..0x100   (index bound)
    std::uint64_t limit_10;  // +0x10  1..0x40000 (offset bound when index != -1)
    std::uint64_t limit_18;  // +0x18  1..0x400000
    std::uint64_t limit_20;  // +0x20  1..0x20000 (manifest size / offset bound when index == -1)
};
static_assert(offsetof(LuaTransferLimits, limit_00) == 0x00);
static_assert(offsetof(LuaTransferLimits, limit_08) == 0x08);
static_assert(offsetof(LuaTransferLimits, limit_10) == 0x10);
static_assert(offsetof(LuaTransferLimits, limit_18) == 0x18);
static_assert(offsetof(LuaTransferLimits, limit_20) == 0x20);

// Lua transfer descriptor validated by 0x1409547c0.
struct LuaTransferDescriptor {
    std::uint8_t kind;                    // +0x00  1 offer manifest, 2/3 index/chunk, 6 failure
    std::uint8_t unknown_01[3];
    std::uint8_t block_04[0x74];          // +0x04  copied and passed to 0x1409464a0
    std::uint32_t manifest_size;          // +0x78
    std::uint32_t index;                  // +0x7c  0xffffffff = none
    std::uint32_t offset;                 // +0x80
    std::uint8_t unknown_84[4];
    const std::uint8_t* chunk_begin;      // +0x88
    const std::uint8_t* chunk_end;        // +0x90
    std::uint8_t unknown_98[8];
    const std::uint8_t* failure_code;     // +0xa0
    std::uint64_t failure_code_len;       // +0xa8
};
static_assert(offsetof(LuaTransferDescriptor, kind) == 0x00);
static_assert(offsetof(LuaTransferDescriptor, block_04) == 0x04);
static_assert(offsetof(LuaTransferDescriptor, manifest_size) == 0x78);
static_assert(offsetof(LuaTransferDescriptor, index) == 0x7c);
static_assert(offsetof(LuaTransferDescriptor, offset) == 0x80);
static_assert(offsetof(LuaTransferDescriptor, chunk_begin) == 0x88);
static_assert(offsetof(LuaTransferDescriptor, chunk_end) == 0x90);
static_assert(offsetof(LuaTransferDescriptor, failure_code) == 0xa0);
static_assert(offsetof(LuaTransferDescriptor, failure_code_len) == 0xa8);

// std::_Rb_tree node with a 0x18-byte trivially destructible value
// (operator delete size 0x38 in 0x140955010).
struct RbNode38 {
    std::uint8_t unknown_00[0x10];
    RbNode38* left;    // +0x10
    RbNode38* right;   // +0x18
    std::uint8_t value_20[0x18];
};
static_assert(offsetof(RbNode38, left) == 0x10);
static_assert(offsetof(RbNode38, right) == 0x18);
static_assert(sizeof(RbNode38) == 0x38);

}  // namespace gt::lua_bridge
