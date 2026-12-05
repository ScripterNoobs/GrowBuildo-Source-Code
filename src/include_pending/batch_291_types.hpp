// Pending shared layouts for batch index 291 (gt-0292): App verify/command
// harness lambdas (chat / console, beta switch, battle network self-test).
// To be merged into an owning include/gt/types_<subsystem>.hpp by the importer.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>  // gt::enet::RawString, gt::enet::RawStdFunction

namespace gt::batch291 {

// std::vector<std::uint8_t> storage (GCC layout).
struct ByteVec {
    std::uint8_t* begin;  // +0x00
    std::uint8_t* end;    // +0x08
    std::uint8_t* cap;    // +0x10
};
static_assert(offsetof(ByteVec, begin) == 0x00);
static_assert(offsetof(ByteVec, end) == 0x08);
static_assert(offsetof(ByteVec, cap) == 0x10);
static_assert(sizeof(ByteVec) == 0x18);

// Element of the argument vector serialised by 0x14042a8a0 and built from an
// initializer_list by 0x14042ae80 (stride 0x38 proven by the 0x6db6db6db6db6db7
// division and imul $0x38).  kind == 2 selects the string payload, any other
// kind the 32-bit value at +0x28.
struct CallArg {
    std::uint64_t kind;          // +0x00 (read as int32 by the serialiser)
    gt::enet::RawString str;     // +0x08
    std::uint8_t value[16];      // +0x28 (copied as 16 bytes; +0x28 read as u32)
};
static_assert(offsetof(CallArg, kind) == 0x00);
static_assert(offsetof(CallArg, str) == 0x08);
static_assert(offsetof(CallArg, value) == 0x28);
static_assert(sizeof(CallArg) == 0x38);

struct CallArgVec {
    CallArg* begin;  // +0x00
    CallArg* end;    // +0x08
    CallArg* cap;    // +0x10
};
static_assert(sizeof(CallArgVec) == 0x18);

// Packet builder on the stack of 0x14042a8a0 and passed to 0x14073e980:
// 0x38-byte header, a pointer to that header, then the payload bytes.
struct PacketBuilder {
    std::uint8_t header[0x38];  // +0x00 ([0]=1, +4/+0x14 = -1, +0xc = 8, +0x34 = payload size)
    std::uint8_t* header_ptr;   // +0x38
    ByteVec data;               // +0x40
};
static_assert(offsetof(PacketBuilder, header_ptr) == 0x38);
static_assert(offsetof(PacketBuilder, data) == 0x40);
static_assert(sizeof(PacketBuilder) == 0x58);

// std::_Rb_tree node with an int key (map<int, ...>).
struct RbNodeInt {
    std::uint8_t unknown_0[0x10];
    RbNodeInt* left;   // +0x10
    RbNodeInt* right;  // +0x18
    std::int32_t key;  // +0x20
};
static_assert(offsetof(RbNodeInt, left) == 0x10);
static_assert(offsetof(RbNodeInt, right) == 0x18);
static_assert(offsetof(RbNodeInt, key) == 0x20);

// Result of 0x140411e90 (hidden result pointer): team and flag of an actor.
struct TeamFlag {
    std::uint32_t team;  // +0x00
    std::uint32_t flag;  // +0x04
};
static_assert(sizeof(TeamFlag) == 8);

}  // namespace gt::batch291
