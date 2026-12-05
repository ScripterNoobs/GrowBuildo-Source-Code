// batch_540 (gt-0541) pending shared types; the importer merges this into include/.
// Client Lua packages: manifest, loaded package, Lua transfer frame.
#pragma once
#include <cstddef>
#include <cstdint>
#include <gt/types_inventory.hpp>  // gt::inventory::CxxString

namespace gt::lua_bridge {

// std::vector<T> as laid out by libstdc++ (_M_start, _M_finish, _M_end_of_storage).
template <class T>
struct RawVec {
    T* begin;  // +0x00
    T* end;    // +0x08
    T* cap;    // +0x10
};
static_assert(sizeof(RawVec<char>) == 0x18);

// Two std::strings (0x40 bytes): manifest "requires" (id, version),
// "module" (name, entry) and "asset" (path, media type) records.
struct LuaPkgStrPair {
    gt::inventory::CxxString first;   // +0x00
    gt::inventory::CxxString second;  // +0x20
};
static_assert(offsetof(LuaPkgStrPair, second) == 0x20);
static_assert(sizeof(LuaPkgStrPair) == 0x40);

// Lua package manifest (0xe8 bytes).  Same object as LuaAutoPackage
// (batch_539), with the field meaning established by the validator 0x140958670
// and the text parser 0x14095ac60.
struct LuaPackageManifest {
    gt::inventory::CxxString id;              // +0x00 qualified package id ("a.b")
    gt::inventory::CxxString version;         // +0x20 checked by 0x140954d70
    std::int32_t api;                         // +0x40 must be 1
    std::uint8_t unknown_44[4];               // +0x44
    gt::inventory::CxxString entry;           // +0x48 portable relative path
    RawVec<gt::inventory::CxxString> permissions;  // +0x68
    RawVec<LuaPkgStrPair> requires_;          // +0x80 {id, version}
    gt::inventory::CxxString activation;      // +0x98 must be "startup"
    RawVec<LuaPkgStrPair> modules;            // +0xb8 {name, entry}
    RawVec<LuaPkgStrPair> assets;             // +0xd0 {path, media type}
};
static_assert(offsetof(LuaPackageManifest, version) == 0x20);
static_assert(offsetof(LuaPackageManifest, api) == 0x40);
static_assert(offsetof(LuaPackageManifest, entry) == 0x48);
static_assert(offsetof(LuaPackageManifest, permissions) == 0x68);
static_assert(offsetof(LuaPackageManifest, requires_) == 0x80);
static_assert(offsetof(LuaPackageManifest, activation) == 0x98);
static_assert(offsetof(LuaPackageManifest, modules) == 0xb8);
static_assert(offsetof(LuaPackageManifest, assets) == 0xd0);
static_assert(sizeof(LuaPackageManifest) == 0xe8);

// Loaded module source (0x60 bytes; vector stride 96 in 0x14095de00).
struct LuaModuleSource {
    gt::inventory::CxxString name;    // +0x00 module name
    gt::inventory::CxxString source;  // +0x20 file contents
    gt::inventory::CxxString chunk;   // +0x40 "<id>/<version>/<entry>"
};
static_assert(offsetof(LuaModuleSource, source) == 0x20);
static_assert(offsetof(LuaModuleSource, chunk) == 0x40);
static_assert(sizeof(LuaModuleSource) == 0x60);

// Loaded asset (0x58 bytes; vector stride 88 in 0x14095a720 / 0x14095de00).
struct LuaAssetSource {
    gt::inventory::CxxString path;        // +0x00
    gt::inventory::CxxString media_type;  // +0x20
    RawVec<std::uint8_t> data;            // +0x40 encoded bytes
};
static_assert(offsetof(LuaAssetSource, media_type) == 0x20);
static_assert(offsetof(LuaAssetSource, data) == 0x40);
static_assert(sizeof(LuaAssetSource) == 0x58);

// Loaded package built by 0x14095de00 (0x158 bytes).
struct LuaPackage {
    LuaPackageManifest manifest;             // +0x00
    gt::inventory::CxxString entry_source;   // +0xe8 main entry contents
    gt::inventory::CxxString entry_chunk;    // +0x108 "<id>/<version>/<entry>"
    RawVec<LuaModuleSource> modules;         // +0x128
    RawVec<LuaAssetSource> assets;           // +0x140
};
static_assert(offsetof(LuaPackage, entry_source) == 0xe8);
static_assert(offsetof(LuaPackage, entry_chunk) == 0x108);
static_assert(offsetof(LuaPackage, modules) == 0x128);
static_assert(offsetof(LuaPackage, assets) == 0x140);
static_assert(sizeof(LuaPackage) == 0x158);

// std::set / std::_Rb_tree object (comparator + header node + count).
struct RbSet {
    std::uint64_t cmp;      // +0x00 empty comparator slot
    std::int32_t color;     // +0x08 header._M_color
    std::uint32_t pad_0c;   // +0x0c
    void* parent;           // +0x10 header._M_parent (root)
    void* left;             // +0x18 header._M_left
    void* right;            // +0x20 header._M_right
    std::uint64_t count;    // +0x28 _M_node_count
};
static_assert(offsetof(RbSet, color) == 0x08);
static_assert(offsetof(RbSet, parent) == 0x10);
static_assert(offsetof(RbSet, count) == 0x28);
static_assert(sizeof(RbSet) == 0x30);

// pair<iterator, bool> returned by the set insert helpers.
struct RbInsertResult {
    void* node;            // +0x00
    bool inserted;         // +0x08
    std::uint8_t pad_09[7];
};
static_assert(offsetof(RbInsertResult, inserted) == 0x08);

}  // namespace gt::lua_bridge
