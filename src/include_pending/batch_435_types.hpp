// batch_435 (gt-0436) pending types; the importer merges this into include/.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge {

// std::wstring (wchar_t is 16 bit on this target), GCC __cxx11 layout.
struct WStr435 {
    char16_t* p;                // +0x00
    std::uint64_t len;          // +0x08
    union {
        char16_t buf[8];        // +0x10 SSO buffer (7 chars + NUL)
        std::uint64_t cap;      // +0x10 capacity when heap-allocated
    };
};
static_assert(offsetof(WStr435, p) == 0x00);
static_assert(offsetof(WStr435, len) == 0x08);
static_assert(offsetof(WStr435, buf) == 0x10);
static_assert(sizeof(WStr435) == 0x20);

// std::filesystem::path: _M_pathname + _M_cmpts (_List, tagged _Impl*; the
// low two bits of the pointer word hold path::_Type).
struct FsPath435 {
    WStr435 pathname;           // +0x00
    std::uint64_t cmpts;        // +0x20 _List::_M_impl (tagged)
};
static_assert(offsetof(FsPath435, cmpts) == 0x20);
static_assert(sizeof(FsPath435) == 0x28);

// path::_Cmpt: path + size_t _M_pos (array stride 0x30).
struct FsCmpt435 {
    FsPath435 path;             // +0x00
    std::uint64_t pos;          // +0x28
};
static_assert(sizeof(FsCmpt435) == 0x30);

// std::string, GCC __cxx11 layout.
struct Str435 {
    char* p;                    // +0x00
    std::uint64_t len;          // +0x08
    union {
        char buf[16];           // +0x10
        std::uint64_t cap;      // +0x10
    };
};
static_assert(offsetof(Str435, len) == 0x08);
static_assert(offsetof(Str435, buf) == 0x10);
static_assert(sizeof(Str435) == 0x20);

// Binary record reader { data, size, pos }.
struct BinReader435 {
    const std::uint8_t* data;   // +0x00
    std::uint64_t size;         // +0x08
    std::uint64_t pos;          // +0x10
};
static_assert(offsetof(BinReader435, size) == 0x08);
static_assert(offsetof(BinReader435, pos) == 0x10);

// {pointer, length} result of the record readers (returned via hidden pointer).
struct ByteSpan435 {
    const std::uint8_t* ptr;    // +0x00
    std::uint64_t len;          // +0x08
};
static_assert(sizeof(ByteSpan435) == 0x10);

// std::vector<T> triple.
struct VecRaw435 {
    std::uint8_t* begin;        // +0x00
    std::uint8_t* end;          // +0x08
    std::uint8_t* cap;          // +0x10
};
static_assert(sizeof(VecRaw435) == 0x18);

// Element of the vector at +0x60 of a manifest entry (stride 0x90).
struct ManifestSub90_435 {
    std::uint8_t unknown_00[8];
    Str435 str_08;              // +0x08
    Str435 str_28;              // +0x28
    Str435 str_48;              // +0x48
    std::uint8_t unknown_68[0x28];
};
static_assert(offsetof(ManifestSub90_435, str_08) == 0x08);
static_assert(offsetof(ManifestSub90_435, str_28) == 0x28);
static_assert(offsetof(ManifestSub90_435, str_48) == 0x48);
static_assert(sizeof(ManifestSub90_435) == 0x90);

// Element of the vector at +0x48 of a manifest entry (stride 0x40).
struct ManifestSub40_435 {
    Str435 str_00;              // +0x00
    Str435 str_20;              // +0x20
};
static_assert(sizeof(ManifestSub40_435) == 0x40);

// Parsed Lua manifest entry (stride 0x98).
struct ManifestEntry435 {
    Str435 str_00;              // +0x00
    Str435 str_20;              // +0x20
    std::uint8_t unknown_40[8];
    VecRaw435 vec_48;           // +0x48 vector<ManifestSub40_435>
    VecRaw435 vec_60;           // +0x60 vector<ManifestSub90_435>
    std::uint8_t unknown_78[0x20];
};
static_assert(offsetof(ManifestEntry435, str_20) == 0x20);
static_assert(offsetof(ManifestEntry435, vec_48) == 0x48);
static_assert(offsetof(ManifestEntry435, vec_60) == 0x60);
static_assert(sizeof(ManifestEntry435) == 0x98);

// Result of the manifest parser 0x140948100 (written through rcx).
struct ManifestParse435 {
    std::uint64_t value_00;     // +0x00
    std::uint64_t value_08;     // +0x08
    VecRaw435 entries;          // +0x10 vector<ManifestEntry435>
};
static_assert(offsetof(ManifestParse435, entries) == 0x10);
static_assert(sizeof(ManifestParse435) == 0x28);

// Format limits passed by value-copy to the parser (5 qwords).
struct ManifestLimits435 {
    std::uint64_t v[5];
};
static_assert(sizeof(ManifestLimits435) == 0x28);

// 32-byte content hash (0x140946660 output).
struct Hash32_435 {
    std::uint64_t q[4];
};
static_assert(sizeof(Hash32_435) == 0x20);

// Client Lua manifest / clock state (owner unknown).
struct LuaClientState435 {
    std::uint8_t unknown_00[0x28];
    ManifestLimits435 limits;   // +0x28
    std::uint8_t unknown_50[0x18];
    std::int32_t state_68;      // +0x68 (8 = failed)
    std::uint8_t unknown_6c[0x1c];
    std::uint64_t clock_88;     // +0x88
    std::uint8_t unknown_90;    // +0x90
    std::uint8_t flag_91;       // +0x91
    std::uint8_t unknown_92;    // +0x92
    std::uint8_t flag_93;       // +0x93
    std::uint8_t unknown_94[4];
    std::uint32_t size_98;      // +0x98 expected manifest byte size
    std::int32_t value_9c;      // +0x9c
    Str435 error_a0;            // +0xa0 last error message
    std::uint8_t block_c0[0x30];            // +0xc0
    Hash32_435 expected_hash_f0;            // +0xf0
    std::uint8_t block_110[0x20];           // +0x110
    std::uint32_t value_130;    // +0x130
    std::uint8_t unknown_134[4];
    VecRaw435 manifest_bytes;   // +0x138 vector<uint8_t>
    Hash32_435 hash_150;        // +0x150
    std::uint64_t value_170;    // +0x170
    std::uint64_t value_178;    // +0x178
    VecRaw435 entries;          // +0x180 vector<ManifestEntry435>
    std::uint64_t value_198;    // +0x198
    std::uint64_t value_1a0;    // +0x1a0
    VecRaw435 vecs_1a8;         // +0x1a8 vector<vector<...>> (24-byte elements)
    VecRaw435 vecs_1c0;         // +0x1c0 vector<vector<...>> (24-byte elements)
};
static_assert(offsetof(LuaClientState435, limits) == 0x28);
static_assert(offsetof(LuaClientState435, state_68) == 0x68);
static_assert(offsetof(LuaClientState435, clock_88) == 0x88);
static_assert(offsetof(LuaClientState435, flag_91) == 0x91);
static_assert(offsetof(LuaClientState435, flag_93) == 0x93);
static_assert(offsetof(LuaClientState435, size_98) == 0x98);
static_assert(offsetof(LuaClientState435, value_9c) == 0x9c);
static_assert(offsetof(LuaClientState435, error_a0) == 0xa0);
static_assert(offsetof(LuaClientState435, block_c0) == 0xc0);
static_assert(offsetof(LuaClientState435, expected_hash_f0) == 0xf0);
static_assert(offsetof(LuaClientState435, value_130) == 0x130);
static_assert(offsetof(LuaClientState435, manifest_bytes) == 0x138);
static_assert(offsetof(LuaClientState435, hash_150) == 0x150);
static_assert(offsetof(LuaClientState435, value_170) == 0x170);
static_assert(offsetof(LuaClientState435, entries) == 0x180);
static_assert(offsetof(LuaClientState435, value_198) == 0x198);
static_assert(offsetof(LuaClientState435, vecs_1a8) == 0x1a8);
static_assert(offsetof(LuaClientState435, vecs_1c0) == 0x1c0);

}  // namespace gt::lua_bridge
