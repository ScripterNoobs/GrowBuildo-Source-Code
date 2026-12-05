// Batch gt-0344 (work/batches.json index 343): layouts used by
// src_pending/gt/lua_bridge/gt-0344.cpp.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>  // gt::enet::RawString (std::string raw layout)

namespace gt::lua_bridge::b343 {

using RawString = gt::enet::RawString;

// Local "friends"/"after" query object built on the stack by 0x1405632e0
// and filled by 0x140671750 (same prefix as the 0x1b0-byte query of batch
// gt-0323; only the first 0x101 bytes are touched here).  The part from
// +0x48 is destroyed by 0x1404c1210 on the exception path.
struct HudQuery {
    std::uint8_t zero_00[8];    // +0x000
    std::uint64_t value_08;     // +0x008 (printed as revision)
    std::uint8_t zero_10[16];   // +0x010
    std::uint64_t value_20;     // +0x020 (printed as catalog)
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
    std::uint64_t value_f0;     // +0x0f0 (double bits from 0x140c81580)
    std::int32_t value_f8;      // +0x0f8
    std::uint8_t flag_fc;       // +0x0fc (printed as visible)
    std::uint8_t flag_fd;       // +0x0fd (printed as enabled)
    std::uint8_t unknown_fe[2];
    std::uint8_t flag_100;      // +0x100 (printed as overflow)
    std::uint8_t unknown_101[7];
};
static_assert(offsetof(HudQuery, value_08) == 0x08);
static_assert(offsetof(HudQuery, zero_10) == 0x10);
static_assert(offsetof(HudQuery, value_20) == 0x20);
static_assert(offsetof(HudQuery, str_28) == 0x28);
static_assert(offsetof(HudQuery, value_48) == 0x48);
static_assert(offsetof(HudQuery, value_50) == 0x50);
static_assert(offsetof(HudQuery, value_58) == 0x58);
static_assert(offsetof(HudQuery, str_60) == 0x60);
static_assert(offsetof(HudQuery, value_80) == 0x80);
static_assert(offsetof(HudQuery, str_88) == 0x88);
static_assert(offsetof(HudQuery, tag_a8) == 0xa8);
static_assert(offsetof(HudQuery, tag_c8) == 0xc8);
static_assert(offsetof(HudQuery, value_e8) == 0xe8);
static_assert(offsetof(HudQuery, value_f0) == 0xf0);
static_assert(offsetof(HudQuery, value_f8) == 0xf8);
static_assert(offsetof(HudQuery, flag_fc) == 0xfc);
static_assert(offsetof(HudQuery, flag_fd) == 0xfd);
static_assert(offsetof(HudQuery, flag_100) == 0x100);

}  // namespace gt::lua_bridge::b343
