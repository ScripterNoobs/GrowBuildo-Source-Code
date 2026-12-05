// batch_536 (gt-0537) pending shared types; the importer merges this into include/.
// Lua release package validation (strings "Lua release: ...").
#pragma once
#include <cstddef>
#include <cstdint>
#include <gt/types_enet.hpp>     // gt::enet::RawString (std::string raw layout)
#include <gt/types_options.hpp>  // gt::RbTreeHeader

namespace gt::lua_bridge {

// std::string_view {len, ptr} passed by reference to the "Lua release: "
// exception builder 0x140b97760.
struct ReleaseErrorView {
    std::uint64_t len;  // +0x00
    const char* ptr;    // +0x08
};
static_assert(offsetof(ReleaseErrorView, len) == 0x0);
static_assert(offsetof(ReleaseErrorView, ptr) == 0x8);
static_assert(sizeof(ReleaseErrorView) == 0x10);

// Package file entry, std::vector stride 0x90 (validated by 0x140943350).
struct ReleaseFileEntry {
    std::uint8_t kind;                 // +0x00  1 == entry file
    std::uint8_t unknown_01[7];
    gt::enet::RawString path;          // +0x08
    std::uint8_t unknown_28[0x40];
    std::uint32_t size_68;             // +0x68  byte size counted against the aggregate limit
    std::uint8_t unknown_6c[0x24];
};
static_assert(offsetof(ReleaseFileEntry, kind) == 0x00);
static_assert(offsetof(ReleaseFileEntry, path) == 0x08);
static_assert(offsetof(ReleaseFileEntry, size_68) == 0x68);
static_assert(sizeof(ReleaseFileEntry) == 0x90);

// Package dependency, std::vector stride 0x40, name std::string first.
struct ReleaseDependency {
    gt::enet::RawString name;          // +0x00
    std::uint8_t unknown_20[0x20];
};
static_assert(offsetof(ReleaseDependency, name) == 0x00);
static_assert(sizeof(ReleaseDependency) == 0x40);

// Package descriptor (self of 0x140945d70 / 0x140943fb0).
struct ReleasePackage {
    std::uint8_t unknown_00[0x48];
    ReleaseDependency* deps_begin;     // +0x48
    ReleaseDependency* deps_end;       // +0x50
    std::uint8_t unknown_58[8];
    ReleaseFileEntry* files_begin;     // +0x60
    ReleaseFileEntry* files_end;       // +0x68
};
static_assert(offsetof(ReleasePackage, deps_begin) == 0x48);
static_assert(offsetof(ReleasePackage, deps_end) == 0x50);
static_assert(offsetof(ReleasePackage, files_begin) == 0x60);
static_assert(offsetof(ReleasePackage, files_end) == 0x68);

// Object built by 0x140943fb0 (sret), copied by 0x14062eda0, consumed by
// 0x140958670 and destroyed by 0x14062e910 (which touches up to +0xe0).
// Size not proven; 0xf0 bytes are reserved (original stack slot is 0xf0).
struct ReleasePackageState {
    std::uint8_t unknown_00[0x68];
    gt::enet::RawString* names_begin;  // +0x68  std::vector<std::string>
    gt::enet::RawString* names_end;    // +0x70
    std::uint8_t unknown_78[0x78];
};
static_assert(offsetof(ReleasePackageState, names_begin) == 0x68);
static_assert(offsetof(ReleasePackageState, names_end) == 0x70);

// std::set<std::string> as laid out by libstdc++: empty comparator, header, count.
struct ReleaseStringSet {
    std::uint8_t compare_00[8];
    gt::RbTreeHeader header;           // +0x08
};
static_assert(offsetof(ReleaseStringSet, header) == 0x08);
static_assert(sizeof(ReleaseStringSet) == 0x30);

// std::pair<iterator, bool> returned (sret) by set::insert 0x14015e090.
struct ReleaseSetInsertResult {
    void* node;          // +0x00
    bool inserted;       // +0x08
    std::uint8_t unknown_09[7];
};
static_assert(offsetof(ReleaseSetInsertResult, inserted) == 0x08);

// {data, size} byte span passed by reference to 0x140946660.
struct ReleaseByteSpan {
    const std::uint8_t* data;  // +0x00
    std::uint64_t size;        // +0x08
};
static_assert(offsetof(ReleaseByteSpan, size) == 0x08);

struct ReleaseSha256 {
    std::uint8_t bytes[32];
};
static_assert(sizeof(ReleaseSha256) == 0x20);

}  // namespace gt::lua_bridge
