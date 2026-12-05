// batch_426_types.hpp - layouts used by batch 426 (gt-0427) pending conversions.
// Owner: src_pending/gt/lua_bridge/gt-0427.cpp.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_inventory.hpp>  // gt::inventory::CxxString

namespace gt::b426 {

using gt::inventory::CxxString;

// std::function<...> storage (libstdc++): _Any_data (16 bytes), manager, invoker.
struct StdFunction {
    std::uint8_t any_data[0x10];  // +0x00
    void* manager;                // +0x10
    void* invoker;                // +0x18
};
static_assert(offsetof(StdFunction, manager) == 0x10);
static_assert(offsetof(StdFunction, invoker) == 0x18);
static_assert(sizeof(StdFunction) == 0x20);

// std::vector<std::uint8_t>
struct ByteVector {
    std::uint8_t* begin;  // +0x00
    std::uint8_t* end;    // +0x08
    std::uint8_t* cap;    // +0x10
};
static_assert(sizeof(ByteVector) == 0x18);

// Client Lua session object (pointee of *ClientLuaHost::session_ref).
struct ClientLuaSession {
    std::uint8_t unknown_000[0x68];
    std::int32_t state_68;      // +0x68
    std::uint8_t unknown_06c[4];
    std::uint64_t id_70;        // +0x70
    std::uint8_t unknown_078[8];
    std::uint64_t value_80;     // +0x80
    std::uint8_t unknown_088[8];
    std::uint8_t flag_90;       // +0x90
    std::uint8_t flag_91;       // +0x91
    std::uint8_t in_delivery_92;  // +0x92
    std::uint8_t unknown_093;
    std::int32_t value_94;      // +0x94
    std::uint8_t unknown_098[8];
    CxxString text_a0;          // +0xa0
    std::uint8_t unknown_0c0[0x20];
    std::uint64_t key_e0[2];    // +0xe0 (16 bytes)
    std::uint8_t digest_f0[0x20];  // +0xf0 (32 bytes, also copied as 2x16 from +0xf0/+0x100)
    std::uint8_t unknown_110[0x180 - 0x110];
    void* vec_begin_180;        // +0x180
    void* vec_end_188;          // +0x188
    std::uint8_t unknown_190[8];
    std::uint64_t value_198;    // +0x198
    std::uint64_t value_1a0;    // +0x1a0
};
static_assert(offsetof(ClientLuaSession, state_68) == 0x68);
static_assert(offsetof(ClientLuaSession, id_70) == 0x70);
static_assert(offsetof(ClientLuaSession, value_80) == 0x80);
static_assert(offsetof(ClientLuaSession, flag_90) == 0x90);
static_assert(offsetof(ClientLuaSession, flag_91) == 0x91);
static_assert(offsetof(ClientLuaSession, in_delivery_92) == 0x92);
static_assert(offsetof(ClientLuaSession, value_94) == 0x94);
static_assert(offsetof(ClientLuaSession, text_a0) == 0xa0);
static_assert(offsetof(ClientLuaSession, key_e0) == 0xe0);
static_assert(offsetof(ClientLuaSession, digest_f0) == 0xf0);
static_assert(offsetof(ClientLuaSession, vec_begin_180) == 0x180);
static_assert(offsetof(ClientLuaSession, vec_end_188) == 0x188);
static_assert(offsetof(ClientLuaSession, value_198) == 0x198);
static_assert(offsetof(ClientLuaSession, value_1a0) == 0x1a0);

// Owner of the client Lua session (strings "client Lua session entry is not
// reentrant", "client network send requires an accepted remote release and sender").
struct ClientLuaHost {
    std::uint8_t unknown_000[0xd0];
    ClientLuaSession** session_ref_d0;  // +0xd0
    std::uint8_t unknown_0d8[0x1a8 - 0xd8];
    StdFunction send_1a8;               // +0x1a8 (bool(std::string))
    std::uint8_t unknown_1c8[0x1f8 - 0x1c8];
    CxxString text_1f8;                 // +0x1f8
    std::uint64_t id_218;               // +0x218
    std::uint8_t unknown_220[8];
    std::uint8_t flag_228;              // +0x228
    std::uint8_t flag_229;              // +0x229
    std::uint8_t flag_22a;              // +0x22a
    std::uint8_t flag_22b;              // +0x22b
    std::uint8_t in_entry_22c;          // +0x22c
    std::uint8_t flag_22d;              // +0x22d
    std::uint8_t unknown_22e[0x278 - 0x22e];
    std::uint64_t send_seq_278;         // +0x278
};
static_assert(offsetof(ClientLuaHost, session_ref_d0) == 0xd0);
static_assert(offsetof(ClientLuaHost, send_1a8) == 0x1a8);
static_assert(offsetof(ClientLuaHost, text_1f8) == 0x1f8);
static_assert(offsetof(ClientLuaHost, id_218) == 0x218);
static_assert(offsetof(ClientLuaHost, flag_228) == 0x228);
static_assert(offsetof(ClientLuaHost, flag_229) == 0x229);
static_assert(offsetof(ClientLuaHost, flag_22a) == 0x22a);
static_assert(offsetof(ClientLuaHost, flag_22b) == 0x22b);
static_assert(offsetof(ClientLuaHost, in_entry_22c) == 0x22c);
static_assert(offsetof(ClientLuaHost, flag_22d) == 0x22d);
static_assert(offsetof(ClientLuaHost, send_seq_278) == 0x278);

// Outgoing Lua network message built on the stack by 0x1406dceb0 and
// destroyed by 0x1406dcdf0.
struct LuaNetMessage {
    std::uint8_t key_00[0x10];     // +0x00 (session +0xe0)
    std::uint8_t digest_10[0x20];  // +0x10 (session +0xf0, +0x100)
    std::uint64_t seq_30;          // +0x30
    CxxString name_38;             // +0x38
    CxxString text_58;             // +0x58
    std::uint8_t value_78[0x30];   // +0x78 (variant storage)
    std::uint8_t value_index_a8;   // +0xa8 (0xff = valueless)
    std::uint8_t unknown_a9[7];
};
static_assert(offsetof(LuaNetMessage, digest_10) == 0x10);
static_assert(offsetof(LuaNetMessage, seq_30) == 0x30);
static_assert(offsetof(LuaNetMessage, name_38) == 0x38);
static_assert(offsetof(LuaNetMessage, text_58) == 0x58);
static_assert(offsetof(LuaNetMessage, value_78) == 0x78);
static_assert(offsetof(LuaNetMessage, value_index_a8) == 0xa8);

// Status snapshot filled by 0x1406e6d90.
struct LuaSessionStatus {
    std::uint64_t id_00;       // +0x00
    CxxString digest_hex_08;   // +0x08
    CxxString text_28;         // +0x28
    std::uint8_t flag_48;      // +0x48
    std::uint8_t flag_49;      // +0x49
    std::uint8_t flag_4a;      // +0x4a
    std::uint8_t flag_4b;      // +0x4b
    std::uint8_t flag_4c;      // +0x4c
    std::uint8_t unknown_4d[3];
    std::uint64_t value_50;    // +0x50
    std::uint64_t value_58;    // +0x58
};
static_assert(offsetof(LuaSessionStatus, digest_hex_08) == 0x08);
static_assert(offsetof(LuaSessionStatus, text_28) == 0x28);
static_assert(offsetof(LuaSessionStatus, flag_48) == 0x48);
static_assert(offsetof(LuaSessionStatus, flag_4c) == 0x4c);
static_assert(offsetof(LuaSessionStatus, value_50) == 0x50);
static_assert(offsetof(LuaSessionStatus, value_58) == 0x58);

// Object with a std::vector at +0x88 and a std::string at +0xa0 (dtor 0x1406e6d30).
struct VecStrPair88 {
    std::uint8_t unknown_000[0x88];
    std::uint8_t* vec_begin_88;  // +0x88
    std::uint8_t* vec_end_90;    // +0x90
    std::uint8_t* vec_cap_98;    // +0x98
    CxxString text_a0;           // +0xa0
};
static_assert(offsetof(VecStrPair88, vec_begin_88) == 0x88);
static_assert(offsetof(VecStrPair88, vec_cap_98) == 0x98);
static_assert(offsetof(VecStrPair88, text_a0) == 0xa0);

}  // namespace gt::b426
