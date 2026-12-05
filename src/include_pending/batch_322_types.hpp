// batch_322_types.hpp - layouts used by src_pending/gt/chat/gt-0323.cpp
// (batch index 322, gt-0323, 0x1404e2fc0 .. 0x1404e3df7).
//
// Only local helper layouts. Game objects are reached through GB_FIELD.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace gt::chat::b322 {

using gt::enet::RawString;

// Capture block of the std::function lambdas 0x1404e2fc0..0x1404e37a0:
// a weak_ptr (object, control block) plus three 64-bit values.
struct WeakCapture {
    void* obj;            // +0x00 (weak_ptr element)
    std::uint8_t* ctrl;   // +0x08 (_Sp_counted_base*)
    std::uint64_t v10;    // +0x10 (map key)
    std::uint64_t v18;    // +0x18
    std::uint64_t v20;    // +0x20
};
static_assert(offsetof(WeakCapture, obj) == 0x00);
static_assert(offsetof(WeakCapture, ctrl) == 0x08);
static_assert(offsetof(WeakCapture, v10) == 0x10);
static_assert(offsetof(WeakCapture, v18) == 0x18);
static_assert(offsetof(WeakCapture, v20) == 0x20);

// Stack object built before calling 0x1404dc8d0 (tag strings "friends" and
// "after"); same layout in 0x1404e30a0 (rsp+0x30) and 0x1404e37a0 (rsp+0x40).
// 0x1404c1210 destroys the part starting at +0x48.
struct FriendsQuery {
    std::uint8_t zero_00[32];   // +0x000
    std::uint64_t value_20;     // +0x020
    RawString str_28;           // +0x028
    std::uint32_t value_48;     // +0x048
    std::uint8_t unknown_4c[4];
    std::uint64_t value_50;     // +0x050
    std::uint32_t value_58;     // +0x058
    std::uint8_t unknown_5c[4];
    RawString str_60;           // +0x060
    std::uint32_t value_80;     // +0x080
    std::uint8_t unknown_84[4];
    RawString str_88;           // +0x088
    RawString tag_a8;           // +0x0a8 "friends"
    RawString tag_c8;           // +0x0c8 "after"
    std::uint32_t value_e8;     // +0x0e8
    std::uint8_t unknown_ec[4];
    std::uint64_t value_f0;     // +0x0f0 (double bits from 0x140c6c748)
    std::int32_t value_f8;      // +0x0f8
    std::uint8_t flag_fc;       // +0x0fc
    std::uint8_t flag_fd;       // +0x0fd (read after 0x1404dc8d0)
    std::uint8_t unknown_fe[2];
    std::uint8_t flag_100;      // +0x100
    std::uint8_t unknown_101[7];
    std::uint8_t zero_108[0x50];  // +0x108
    std::uint64_t value_158;    // +0x158
    std::uint8_t zero_160[0x40];  // +0x160
    std::uint32_t value_1a0;    // +0x1a0
    std::uint8_t flag_1a4;      // +0x1a4
    std::uint8_t unknown_1a5[3];
    std::uint64_t value_1a8;    // +0x1a8
};
static_assert(offsetof(FriendsQuery, value_20) == 0x20);
static_assert(offsetof(FriendsQuery, str_28) == 0x28);
static_assert(offsetof(FriendsQuery, value_48) == 0x48);
static_assert(offsetof(FriendsQuery, value_50) == 0x50);
static_assert(offsetof(FriendsQuery, value_58) == 0x58);
static_assert(offsetof(FriendsQuery, str_60) == 0x60);
static_assert(offsetof(FriendsQuery, value_80) == 0x80);
static_assert(offsetof(FriendsQuery, str_88) == 0x88);
static_assert(offsetof(FriendsQuery, tag_a8) == 0xa8);
static_assert(offsetof(FriendsQuery, tag_c8) == 0xc8);
static_assert(offsetof(FriendsQuery, value_e8) == 0xe8);
static_assert(offsetof(FriendsQuery, value_f0) == 0xf0);
static_assert(offsetof(FriendsQuery, value_f8) == 0xf8);
static_assert(offsetof(FriendsQuery, flag_fc) == 0xfc);
static_assert(offsetof(FriendsQuery, flag_fd) == 0xfd);
static_assert(offsetof(FriendsQuery, flag_100) == 0x100);
static_assert(offsetof(FriendsQuery, zero_108) == 0x108);
static_assert(offsetof(FriendsQuery, value_158) == 0x158);
static_assert(offsetof(FriendsQuery, zero_160) == 0x160);
static_assert(offsetof(FriendsQuery, value_1a0) == 0x1a0);
static_assert(offsetof(FriendsQuery, flag_1a4) == 0x1a4);
static_assert(offsetof(FriendsQuery, value_1a8) == 0x1a8);
static_assert(sizeof(FriendsQuery) == 0x1b0);

}  // namespace gt::chat::b322
