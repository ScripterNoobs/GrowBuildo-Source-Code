// Batch 396 (gt-0397) pending types: native test-fixture helpers (PNG
// validator result/limits, counting allocator, Lua fixture config records).
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace gt::b396 {

using gt::enet::RawString;

// Result of the PNG validator at 0x14062dfe0 (zeroed as 0x38 bytes).
struct PngInfo {
    std::uint32_t width;          // +0x00 IHDR width
    std::uint32_t height;         // +0x04 IHDR height
    std::uint64_t output_bytes;   // +0x08 width*height*4
    std::uint64_t filtered_size;  // +0x10 decompressed (filtered) byte count
    std::uint32_t channels;       // +0x18 3 (RGB) / 4 (RGBA)
    std::uint32_t interlace;      // +0x1c IHDR interlace method
    std::uint64_t idat_first;     // +0x20 offset of the first IDAT chunk
    std::uint64_t idat_end;       // +0x28 end offset of the last IDAT chunk
    std::uint8_t has_trns;        // +0x30
    std::uint8_t trns_1;          // +0x31 tRNS data byte 1
    std::uint8_t trns_3;          // +0x32 tRNS data byte 3
    std::uint8_t trns_5;          // +0x33 tRNS data byte 5
    std::uint8_t unknown_34[4];   // +0x34
};
static_assert(offsetof(PngInfo, width) == 0x00);
static_assert(offsetof(PngInfo, height) == 0x04);
static_assert(offsetof(PngInfo, output_bytes) == 0x08);
static_assert(offsetof(PngInfo, filtered_size) == 0x10);
static_assert(offsetof(PngInfo, channels) == 0x18);
static_assert(offsetof(PngInfo, interlace) == 0x1c);
static_assert(offsetof(PngInfo, idat_first) == 0x20);
static_assert(offsetof(PngInfo, idat_end) == 0x28);
static_assert(offsetof(PngInfo, has_trns) == 0x30);
static_assert(offsetof(PngInfo, trns_1) == 0x31);
static_assert(offsetof(PngInfo, trns_3) == 0x32);
static_assert(offsetof(PngInfo, trns_5) == 0x33);
static_assert(sizeof(PngInfo) == 0x38);

struct PngLimits {
    std::uint64_t max_encoded;    // +0x00
    std::uint32_t max_dimension;  // +0x08
    std::uint32_t unknown_0c;     // +0x0c
    std::uint64_t max_pixels;     // +0x10
    std::uint64_t max_output;     // +0x18
    std::uint64_t value_20;       // +0x20 (must be non-zero)
};
static_assert(offsetof(PngLimits, max_encoded) == 0x00);
static_assert(offsetof(PngLimits, max_dimension) == 0x08);
static_assert(offsetof(PngLimits, max_pixels) == 0x10);
static_assert(offsetof(PngLimits, max_output) == 0x18);
static_assert(offsetof(PngLimits, value_20) == 0x20);

// Counting allocator used by 0x14062d3b0 / 0x14062d4a0 (16-byte header holds
// the block size).
struct CountingAllocator {
    std::uint64_t limit;                               // +0x00
    std::uint64_t used;                                // +0x08
    std::uint64_t peak;                                // +0x10
    void* user;                                        // +0x18
    void* (*alloc_fn)(void* user, std::uint64_t n);    // +0x20
    void (*free_fn)(void* user, void* p);              // +0x28
    std::uint8_t free_failed;                          // +0x30
};
static_assert(offsetof(CountingAllocator, used) == 0x08);
static_assert(offsetof(CountingAllocator, peak) == 0x10);
static_assert(offsetof(CountingAllocator, user) == 0x18);
static_assert(offsetof(CountingAllocator, alloc_fn) == 0x20);
static_assert(offsetof(CountingAllocator, free_fn) == 0x28);
static_assert(offsetof(CountingAllocator, free_failed) == 0x30);

// std::set<uint64_t> node (_Rb_tree_node<unsigned long long>).
struct U64SetNode {
    std::int32_t color;           // +0x00
    std::uint32_t pad_04;         // +0x04
    U64SetNode* parent;           // +0x08
    U64SetNode* left;             // +0x10
    U64SetNode* right;            // +0x18
    std::uint64_t key;            // +0x20
};
static_assert(offsetof(U64SetNode, parent) == 0x08);
static_assert(offsetof(U64SetNode, left) == 0x10);
static_assert(offsetof(U64SetNode, right) == 0x18);
static_assert(offsetof(U64SetNode, key) == 0x20);
static_assert(sizeof(U64SetNode) == 0x28);

// std::set<uint64_t> (_Rb_tree_impl): compare, header, node count.
struct U64Set {
    std::uint64_t compare;        // +0x00
    U64SetNode header;            // +0x08 (only color/parent/left/right used)
};
static_assert(offsetof(U64Set, header) == 0x08);

// boost::function<> object (vtable|trivial-bit + 3-word functor buffer).
struct BoostFunction {
    std::uint64_t vtable;         // +0x00 manager table, bit 0 = trivially copyable
    std::uint64_t buffer[3];      // +0x08
};
static_assert(sizeof(BoostFunction) == 0x20);

// boost::signals2 slot as built on the stack in 0x14062da20.
struct BoostSlot {
    std::uint64_t tracked[3];     // +0x00 tracked-objects vector
    BoostFunction function;       // +0x18
};
static_assert(offsetof(BoostSlot, function) == 0x18);

// std::function-like record (_Any_data + manager + invoker).
struct StdFunctionRaw {
    std::uint64_t storage[2];     // +0x00
    void* manager;                // +0x10
    void* invoker;                // +0x18
};
static_assert(offsetof(StdFunctionRaw, manager) == 0x10);
static_assert(offsetof(StdFunctionRaw, invoker) == 0x18);

struct StringPair {
    RawString first;              // +0x00
    RawString second;             // +0x20
};
static_assert(sizeof(StringPair) == 0x40);

template <class T>
struct RawVec {
    T* begin;
    T* end;
    T* cap;
};

// Fixture configuration record copied by 0x14062eda0, destroyed by 0x14062e910.
struct FixtureConfig {
    RawString s_00;                     // +0x00
    RawString s_20;                     // +0x20
    std::int32_t value_40;              // +0x40
    std::uint32_t pad_44;               // +0x44
    RawString s_48;                     // +0x48
    RawVec<RawString> strings_68;       // +0x68
    RawVec<StringPair> pairs_80;        // +0x80
    RawString s_98;                     // +0x98
    RawVec<StringPair> pairs_b8;        // +0xb8
    RawVec<StringPair> pairs_d0;        // +0xd0
};
static_assert(offsetof(FixtureConfig, s_20) == 0x20);
static_assert(offsetof(FixtureConfig, value_40) == 0x40);
static_assert(offsetof(FixtureConfig, s_48) == 0x48);
static_assert(offsetof(FixtureConfig, strings_68) == 0x68);
static_assert(offsetof(FixtureConfig, pairs_80) == 0x80);
static_assert(offsetof(FixtureConfig, s_98) == 0x98);
static_assert(offsetof(FixtureConfig, pairs_b8) == 0xb8);
static_assert(offsetof(FixtureConfig, pairs_d0) == 0xd0);
static_assert(sizeof(FixtureConfig) == 0xe8);

// Element of the vector at +0x128 of FixtureConfigEx (stride 0x60).
struct StringTriple {
    RawString a;                  // +0x00
    RawString b;                  // +0x20
    RawString c;                  // +0x40
};
static_assert(sizeof(StringTriple) == 0x60);

// Element of the vector at +0x140 of FixtureConfigEx (stride 0x58).
struct StringPairBuf {
    RawString a;                  // +0x00
    RawString b;                  // +0x20
    RawVec<std::uint8_t> data;    // +0x40
};
static_assert(offsetof(StringPairBuf, data) == 0x40);
static_assert(sizeof(StringPairBuf) == 0x58);

struct FixtureConfigEx {
    FixtureConfig base;                 // +0x00
    RawString s_e8;                     // +0xe8
    RawString s_108;                    // +0x108
    RawVec<StringTriple> triples_128;   // +0x128
    RawVec<StringPairBuf> items_140;    // +0x140
};
static_assert(offsetof(FixtureConfigEx, s_e8) == 0xe8);
static_assert(offsetof(FixtureConfigEx, s_108) == 0x108);
static_assert(offsetof(FixtureConfigEx, triples_128) == 0x128);
static_assert(offsetof(FixtureConfigEx, items_140) == 0x140);

}  // namespace gt::b396
