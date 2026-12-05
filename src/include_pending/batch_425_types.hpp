// Batch 425 (gt-0426) pending types.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace gt::lua_bridge {

// std::wstring (wchar_t is 16 bit on this target), GCC __cxx11 layout.
struct WStrRaw425 {
    char16_t* p;                // +0x00
    std::uint64_t len;          // +0x08
    union {
        char16_t buf[8];        // +0x10 SSO buffer (7 chars + NUL)
        std::uint64_t cap;      // +0x10 capacity when heap-allocated
    };
};
static_assert(offsetof(WStrRaw425, p) == 0x00);
static_assert(offsetof(WStrRaw425, len) == 0x08);
static_assert(offsetof(WStrRaw425, buf) == 0x10);
static_assert(sizeof(WStrRaw425) == 0x20);

// std::filesystem::path: _M_pathname (wstring) + _M_cmpts (_List, unique_ptr<_Impl>).
struct FsPathRaw425 {
    WStrRaw425 pathname;        // +0x00
    void* cmpts;                // +0x20 _List::_M_impl
};
static_assert(offsetof(FsPathRaw425, pathname) == 0x00);
static_assert(offsetof(FsPathRaw425, cmpts) == 0x20);
static_assert(sizeof(FsPathRaw425) == 0x28);

// pair<const string_type*, size_t> returned by path::_M_find_extension().
struct FsExtPairRaw425 {
    const WStrRaw425* str;      // +0x00
    std::uint64_t pos;          // +0x08
};
static_assert(sizeof(FsExtPairRaw425) == 0x10);

// std::_Rb_tree header as embedded in a std::map (map object +0x00 = compare).
struct RbMapRaw425 {
    std::uint8_t unknown_00[8];  // +0x00 key compare
    std::uint8_t header[0x10];   // +0x08 _M_header (color, parent)
    void* leftmost;              // +0x18 _M_header._M_left
    void* rightmost;             // +0x20 _M_header._M_right
    std::uint64_t node_count;    // +0x28
};
static_assert(offsetof(RbMapRaw425, header) == 0x08);
static_assert(offsetof(RbMapRaw425, leftmost) == 0x18);
static_assert(offsetof(RbMapRaw425, node_count) == 0x28);

// Map node: key string data at +0x40 / length at +0x48.
struct RbNodeRaw425 {
    std::uint8_t unknown_00[0x40];
    const char* key_p;           // +0x40
    std::uint64_t key_len;       // +0x48
};
static_assert(offsetof(RbNodeRaw425, key_p) == 0x40);
static_assert(offsetof(RbNodeRaw425, key_len) == 0x48);

// Element of the vector scanned by sub_1406dc1f0 (stride 0xf8).
struct HitEntryRaw425 {
    std::uint64_t value_00;      // +0x00
    std::uint8_t unknown_08[0x30];
    std::int32_t kind_38;        // +0x38
    std::uint8_t unknown_3c[4];
    std::int32_t coord_40;       // +0x40
    std::int32_t coord_44;       // +0x44
    std::uint8_t unknown_48;     // +0x48
    std::uint8_t flag_49;        // +0x49
    std::uint8_t unknown_4a;     // +0x4a
    std::uint8_t flag_4b;        // +0x4b
    std::uint8_t unknown_4c[0x44];
    double rect_90[4];           // +0x90 x, y, w, h
    std::uint8_t unknown_b0[0x48];
};
static_assert(offsetof(HitEntryRaw425, kind_38) == 0x38);
static_assert(offsetof(HitEntryRaw425, coord_40) == 0x40);
static_assert(offsetof(HitEntryRaw425, coord_44) == 0x44);
static_assert(offsetof(HitEntryRaw425, flag_49) == 0x49);
static_assert(offsetof(HitEntryRaw425, flag_4b) == 0x4b);
static_assert(offsetof(HitEntryRaw425, rect_90) == 0x90);
static_assert(sizeof(HitEntryRaw425) == 0xf8);

struct HitVecRaw425 {
    HitEntryRaw425* begin;       // +0x00
    HitEntryRaw425* end;         // +0x08
};

// 0x38-byte struct returned by sub_1406dc1f0 (hidden result pointer).
struct HitResultRaw425 {
    std::int32_t kind;           // +0x00
    std::uint8_t unknown_04[4];  // +0x04 not written on the match-by-coords path
    std::uint64_t value_08;      // +0x08
    std::int32_t coord_10;       // +0x10
    std::int32_t coord_14;       // +0x14
    double rect_18[4];           // +0x18
};
static_assert(offsetof(HitResultRaw425, value_08) == 0x08);
static_assert(offsetof(HitResultRaw425, coord_10) == 0x10);
static_assert(offsetof(HitResultRaw425, coord_14) == 0x14);
static_assert(offsetof(HitResultRaw425, rect_18) == 0x18);
static_assert(sizeof(HitResultRaw425) == 0x38);

// std::vector<unsigned char>.
struct ByteVecRaw425 {
    std::uint8_t* begin;         // +0x00
    std::uint8_t* end;           // +0x08
    std::uint8_t* cap;           // +0x10
};
static_assert(sizeof(ByteVecRaw425) == 0x18);

}  // namespace gt::lua_bridge
