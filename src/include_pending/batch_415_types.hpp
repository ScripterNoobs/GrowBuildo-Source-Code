// Batch gt-0416 (index 415): layouts used by src_pending/gt/lua_bridge/gt-0416.cpp.
// The nameplate registry is a std::map<std::uint64_t, NameplateEntry> (GCC
// _Rb_tree, node size 0x98 from operator new(0x98)/delete(p, 0x98)).
// std::string layouts follow the GCC 16 __cxx11 libstdc++ ABI.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge::b415 {

// std::__cxx11::basic_string<char> (SSO, 0x20 bytes)
struct Str {
    char* p;             // +0x00 _M_p
    std::uint64_t n;     // +0x08 _M_string_length
    union {
        std::uint64_t cap;   // +0x10 _M_allocated_capacity
        char buf[16];        // +0x10 _M_local_buf
    };
};
static_assert(sizeof(Str) == 0x20);
static_assert(offsetof(Str, n) == 0x08);
static_assert(offsetof(Str, cap) == 0x10);

// Nameplate style/selector record validated by 0x140699ca0
// ("nameplate net_id must be -1 or a nonnegative int32",
//  "nameplate outline/glow exceeds its finite pixel bounds",
//  "nameplate scale must be finite and between 0.5 and 2").
// 0x14069ee20 copies 0x38 bytes of it, 0x14069f610 copies 0x32 bytes.
struct NameplateStyle {
    std::int32_t net_id;           // +0x00
    std::uint8_t unknown_04[0x14]; // +0x04
    double outline;                // +0x18 (0 .. 4)
    double glow;                   // +0x20 (0 .. 8)
    double scale;                  // +0x28 (0.5 .. 2)
    std::uint16_t value_30;        // +0x30
    std::uint8_t unknown_32[6];    // +0x32
};
static_assert(sizeof(NameplateStyle) == 0x38);
static_assert(offsetof(NameplateStyle, outline) == 0x18);
static_assert(offsetof(NameplateStyle, glow) == 0x20);
static_assert(offsetof(NameplateStyle, scale) == 0x28);
static_assert(offsetof(NameplateStyle, value_30) == 0x30);

// _Rb_tree_node_base
struct RbNode {
    std::uint32_t color;          // +0x00
    std::uint8_t unknown_04[4];   // +0x04
    RbNode* parent;               // +0x08
    RbNode* left;                 // +0x10
    RbNode* right;                // +0x18
};
static_assert(sizeof(RbNode) == 0x20);

// _Rb_tree_node<pair<const uint64_t, entry>> (0x98 bytes)
struct NameplateNode {
    RbNode base;                  // +0x00
    std::uint64_t key;            // +0x20 handle (map key)
    std::uint64_t handle;         // +0x28
    std::int64_t world_scope;     // +0x30 ("nameplate requires a positive world scope")
    std::uint64_t value_38;       // +0x38 copy of registry +0x48
    Str package;                  // +0x40 qualified package name
    NameplateStyle style;         // +0x60
};
static_assert(sizeof(NameplateNode) == 0x98);
static_assert(offsetof(NameplateNode, key) == 0x20);
static_assert(offsetof(NameplateNode, handle) == 0x28);
static_assert(offsetof(NameplateNode, world_scope) == 0x30);
static_assert(offsetof(NameplateNode, value_38) == 0x38);
static_assert(offsetof(NameplateNode, package) == 0x40);
static_assert(offsetof(NameplateNode, style) == 0x60);

// Registry object reached through *arg0 (first qword of the caller's
// handle/shared_ptr). Map header at +0x08.
struct NameplateRegistry {
    std::uint8_t unknown_00[8];   // +0x00
    RbNode header;                // +0x08 (root +0x10, leftmost +0x18, rightmost +0x20)
    std::uint64_t count;          // +0x28 map size
    std::uint8_t unknown_30[0x18];// +0x30
    std::uint64_t value_48;       // +0x48 (0 => insert returns 0)
};
static_assert(offsetof(NameplateRegistry, header) == 0x08);
static_assert(offsetof(NameplateRegistry, count) == 0x28);
static_assert(offsetof(NameplateRegistry, value_48) == 0x48);

}  // namespace gt::lua_bridge::b415
