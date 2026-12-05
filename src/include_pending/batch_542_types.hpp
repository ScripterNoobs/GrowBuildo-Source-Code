// batch_542_types.hpp - pending layouts for gt-0543 (Lua transaction validation
// and decoders).  Offsets proven by the code in 0x14096c200 / 0x14096c350 /
// 0x14096c580 / 0x14096c750.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge {

// std::string_view-like {len, ptr} pair, passed by reference to the
// "Lua transaction" / "Lua transaction decoder" error builders
// (0x140b97920, 0x140b979f8).
struct TxStrView {
    std::uint64_t len;               // +0x00
    const char*   ptr;               // +0x08
};
static_assert(offsetof(TxStrView, ptr) == 0x08);
static_assert(sizeof(TxStrView) == 0x10);

// Transaction header validated by 0x14096c350.  The three text fields are
// std::string objects (ptr, len, SSO/capacity); only ptr/len are read.
struct LuaTxHeader {
    const char*   authority;         // +0x00
    std::uint64_t authority_len;     // +0x08
    std::uint8_t  unknown_10[0x10];
    const char*   package_id;        // +0x20 qualified package ID
    std::uint64_t package_id_len;    // +0x28
    std::uint8_t  unknown_30[0x10];
    std::int64_t  stable_actor;      // +0x40
    const char*   idempotency_key;   // +0x48
    std::uint64_t idempotency_key_len; // +0x50
};
static_assert(offsetof(LuaTxHeader, authority_len) == 0x08);
static_assert(offsetof(LuaTxHeader, package_id) == 0x20);
static_assert(offsetof(LuaTxHeader, package_id_len) == 0x28);
static_assert(offsetof(LuaTxHeader, stable_actor) == 0x40);
static_assert(offsetof(LuaTxHeader, idempotency_key) == 0x48);
static_assert(offsetof(LuaTxHeader, idempotency_key_len) == 0x50);

// One data operation validated by 0x14096c200.
struct LuaTxDataOp {
    std::uint8_t  scope;             // +0x00 1 package, 2 player, 3/4 durable
    std::uint8_t  unknown_01[7];
    std::int64_t  target_id;         // +0x08
    const char*   key;               // +0x10 (std::string data)
    std::uint64_t key_len;           // +0x18
};
static_assert(offsetof(LuaTxDataOp, target_id) == 0x08);
static_assert(offsetof(LuaTxDataOp, key) == 0x10);
static_assert(offsetof(LuaTxDataOp, key_len) == 0x18);

// Allowed field-name list for 0x14096c580 (span of TxStrView).
struct TxFieldSpan {
    const TxStrView* names;          // +0x00
    std::uint64_t    count;          // +0x08
};
static_assert(offsetof(TxFieldSpan, count) == 0x08);

// Lua 5.4 internals touched inline (lua_pushnil / lua_settop(-2) / key read).
struct LuaTValue {
    void*         value;             // +0x00
    std::uint8_t  tt;                // +0x08
    std::uint8_t  unknown_09[7];
};
static_assert(offsetof(LuaTValue, tt) == 0x08);
static_assert(sizeof(LuaTValue) == 0x10);

struct LuaStateView {
    std::uint8_t  unknown_00[0x10];
    LuaTValue*    top;               // +0x10
    std::uint8_t  unknown_18[0x28];
    LuaTValue*    tbclist;           // +0x40
};
static_assert(offsetof(LuaStateView, top) == 0x10);
static_assert(offsetof(LuaStateView, tbclist) == 0x40);

struct LuaTStringView {
    std::uint8_t  unknown_00[0x0b];
    std::uint8_t  shrlen;            // +0x0b (0xff: long string)
    std::uint8_t  unknown_0c[4];
    std::uint64_t lnglen;            // +0x10
    char          contents[1];       // +0x18
};
static_assert(offsetof(LuaTStringView, shrlen) == 0x0b);
static_assert(offsetof(LuaTStringView, lnglen) == 0x10);
static_assert(offsetof(LuaTStringView, contents) == 0x18);

}  // namespace gt::lua_bridge
