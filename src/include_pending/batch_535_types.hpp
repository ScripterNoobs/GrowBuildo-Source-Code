// batch_535 (gt-0536) pending shared types; the importer merges this into include/.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge {

#ifndef GB_LUA_BRIDGE_STRVIEW_DEFINED
#define GB_LUA_BRIDGE_STRVIEW_DEFINED
// std::string_view as laid out by libstdc++ (length first, then data); same
// layout as StrView in batch_559_types.hpp (merge into one owner on import).
struct StrView {
    std::uint64_t len;  // +0x00
    const char* ptr;    // +0x08
};
static_assert(offsetof(StrView, len) == 0x0);
static_assert(offsetof(StrView, ptr) == 0x8);
static_assert(sizeof(StrView) == 0x10);
#endif

// Binary record reader used by the Lua network value codec.
struct BinReader {
    const std::uint8_t* data;  // +0x00
    std::uint64_t size;        // +0x08
    std::uint64_t pos;         // +0x10
};
static_assert(offsetof(BinReader, data) == 0x0);
static_assert(offsetof(BinReader, size) == 0x8);
static_assert(offsetof(BinReader, pos) == 0x10);

// Decode context for budgeted strings (0x14093bf90).
struct TextCtx {
    BinReader* reader;             // +0x00
    std::uint8_t unknown_08[8];    // +0x08
    std::uint64_t budget;          // +0x10 (bytes of text consumed, limit 0x1000)
};
static_assert(offsetof(TextCtx, reader) == 0x0);
static_assert(offsetof(TextCtx, budget) == 0x10);

// Second argument of the envelope header reader (0x140943680).
struct EnvelopeExpect {
    std::uint8_t unknown_00[8];
    const std::uint32_t* magic;  // +0x08
};
static_assert(offsetof(EnvelopeExpect, magic) == 0x8);

// std::_Rb_tree_node with either a uint64 or a std::string key at +0x20.
struct RbNode {
    std::uint32_t color;          // +0x00
    std::uint8_t unknown_04[4];
    RbNode* parent;               // +0x08
    RbNode* left;                 // +0x10
    RbNode* right;                // +0x18
    union {
        std::uint64_t ukey;       // +0x20 (uint64 key)
        const char* skey_ptr;     // +0x20 (std::string key: data pointer)
    };
    std::uint64_t skey_len;       // +0x28 (std::string key: length)
};
static_assert(offsetof(RbNode, left) == 0x10);
static_assert(offsetof(RbNode, right) == 0x18);
static_assert(offsetof(RbNode, ukey) == 0x20);
static_assert(offsetof(RbNode, skey_ptr) == 0x20);
static_assert(offsetof(RbNode, skey_len) == 0x28);

// std::_Rb_tree (std::map) object: comparator at +0, header node at +8.
struct RbTree {
    std::uint8_t unknown_00[8];
    RbNode header;                // +0x08 (root = header.parent at +0x10, leftmost at +0x18)
};
static_assert(offsetof(RbTree, header) == 0x8);

// pair<_Base_ptr, _Base_ptr> returned through a hidden pointer.
struct NodePair {
    RbNode* first;   // +0x00
    RbNode* second;  // +0x08
};
static_assert(offsetof(NodePair, second) == 0x8);

// Lua network value (variant): payload at +0x00, type tag at +0x30
// (2 = int64, 3 = double, 4 = string).
struct LuaValue {
    union {
        std::int64_t i64;      // +0x00
        double num;            // +0x00
        const char* str_ptr;   // +0x00 (std::string data pointer)
    };
    std::uint64_t str_len;     // +0x08
    std::uint8_t unknown_10[0x20];
    std::uint8_t type;         // +0x30
};
static_assert(offsetof(LuaValue, str_len) == 0x8);
static_assert(offsetof(LuaValue, type) == 0x30);

// std::vector<uint8_t> (begin, end, end of storage).
struct ByteVec {
    std::uint8_t* begin;  // +0x00
    std::uint8_t* end;    // +0x08
    std::uint8_t* cap;    // +0x10
};
static_assert(offsetof(ByteVec, end) == 0x8);
static_assert(offsetof(ByteVec, cap) == 0x10);
static_assert(sizeof(ByteVec) == 0x18);

// Lua bundle file entry validated by 0x140943350.
struct LuaFileEntry {
    std::uint8_t kind;             // +0x00 (1 entry, 2 module, 3 asset)
    std::uint8_t unknown_01[7];
    const char* path_ptr;          // +0x08 (std::string path)
    std::uint64_t path_len;        // +0x10
    std::uint8_t unknown_18[0x10];
    const char* name_ptr;          // +0x28 (std::string)
    std::uint64_t name_len;        // +0x30
    std::uint8_t unknown_38[0x10];
    const char* mime_ptr;          // +0x48 (std::string mime type)
    std::uint64_t mime_len;        // +0x50
    std::uint8_t unknown_58[0x10];
    std::uint32_t limit_68;        // +0x68
};
static_assert(offsetof(LuaFileEntry, path_ptr) == 0x8);
static_assert(offsetof(LuaFileEntry, path_len) == 0x10);
static_assert(offsetof(LuaFileEntry, name_ptr) == 0x28);
static_assert(offsetof(LuaFileEntry, name_len) == 0x30);
static_assert(offsetof(LuaFileEntry, mime_ptr) == 0x48);
static_assert(offsetof(LuaFileEntry, mime_len) == 0x50);
static_assert(offsetof(LuaFileEntry, limit_68) == 0x68);

}  // namespace gt::lua_bridge
