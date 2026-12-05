// Batch 333 (gt-0334) pending types.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::avatar::b333 {

// libstdc++ std::function storage (_Any_data + manager + invoker).
struct FnRaw {
    std::uint64_t data[2];  // +0x00
    void* manager;          // +0x10
    void* invoker;          // +0x18
};
static_assert(offsetof(FnRaw, manager) == 0x10);
static_assert(offsetof(FnRaw, invoker) == 0x18);
static_assert(sizeof(FnRaw) == 0x20);

// Node of a std::unordered_map<int, {uint64 tick; double accum}> (no cached
// hash; allocation size 0x20 in 0x140528a30).
struct EmitNode {
    EmitNode* next;              // +0x00
    std::int32_t key;            // +0x08
    std::uint8_t unknown_c[4];
    std::uint64_t tick;          // +0x10
    double accum;                // +0x18
};
static_assert(offsetof(EmitNode, key) == 0x08);
static_assert(offsetof(EmitNode, tick) == 0x10);
static_assert(offsetof(EmitNode, accum) == 0x18);
static_assert(sizeof(EmitNode) == 0x20);

// One 0x50-byte record of the array at <costume value> + 0x690 (stride 0x50,
// indexed in parallel with the 0x80-byte element vector at +0x78).  The
// std::_Hashtable starts at +0x18.
struct EmitRecord {
    std::uint64_t value_00;         // +0x00 (passed to 0x1406a9de0)
    std::uint64_t last_tick;        // +0x08
    std::uint32_t emitted;          // +0x10
    std::uint8_t unknown_14[4];
    EmitNode** buckets;             // +0x18
    std::uint64_t bucket_count;     // +0x20
    EmitNode* before_begin;         // +0x28 (_M_before_begin._M_nxt)
    std::uint64_t element_count;    // +0x30
    float max_load_factor;          // +0x38 (_Prime_rehash_policy)
    std::uint8_t unknown_3c[4];
    std::uint64_t next_resize;      // +0x40
    EmitNode* single_bucket;        // +0x48
};
static_assert(offsetof(EmitRecord, last_tick) == 0x08);
static_assert(offsetof(EmitRecord, emitted) == 0x10);
static_assert(offsetof(EmitRecord, buckets) == 0x18);
static_assert(offsetof(EmitRecord, bucket_count) == 0x20);
static_assert(offsetof(EmitRecord, before_begin) == 0x28);
static_assert(offsetof(EmitRecord, element_count) == 0x30);
static_assert(offsetof(EmitRecord, max_load_factor) == 0x38);
static_assert(offsetof(EmitRecord, next_resize) == 0x40);
static_assert(offsetof(EmitRecord, single_bucket) == 0x48);
static_assert(sizeof(EmitRecord) == 0x50);

// std::pair<bool, std::size_t> returned by _Prime_rehash_policy::_M_need_rehash.
struct NeedRehash {
    bool first;
    std::uint8_t unknown_1[7];
    std::uint64_t second;
};
static_assert(offsetof(NeedRehash, second) == 0x08);

// Element of the 0x80-stride vector at <costume value> + 0x78.
struct EmitElement {
    std::int32_t key;       // +0x00
    float scale_x;          // +0x04
    float scale_y;          // +0x08
    std::uint8_t mode;      // +0x0c
    std::uint8_t unknown_d[3];
    double rate;            // +0x10
    std::uint8_t unknown_18[0x68];
};
static_assert(offsetof(EmitElement, scale_x) == 0x04);
static_assert(offsetof(EmitElement, scale_y) == 0x08);
static_assert(offsetof(EmitElement, mode) == 0x0c);
static_assert(offsetof(EmitElement, rate) == 0x10);
static_assert(sizeof(EmitElement) == 0x80);

// Placement argument of the lambda at 0x140528a30.
struct Placement {
    float x;          // +0x00
    float y;          // +0x04
    float scale_x;    // +0x08
    float scale_y;    // +0x0c
    float angle_deg;  // +0x10
    std::uint8_t flip;  // +0x14
};
static_assert(offsetof(Placement, angle_deg) == 0x10);
static_assert(offsetof(Placement, flip) == 0x14);

// Captures of the lambda at 0x140528a30.
struct CostumeDrawCaptures {
    char* object;          // +0x00
    char** model_pp;       // +0x08
    void* ctx_10;          // +0x10
    float* rect;           // +0x18 (6 floats)
    std::int32_t key_20;   // +0x20
    std::uint8_t skip_24;  // +0x24
    std::uint8_t unknown_25[3];
    std::int32_t value_28; // +0x28
    std::uint8_t flag_2c;  // +0x2c
};
static_assert(offsetof(CostumeDrawCaptures, model_pp) == 0x08);
static_assert(offsetof(CostumeDrawCaptures, ctx_10) == 0x10);
static_assert(offsetof(CostumeDrawCaptures, rect) == 0x18);
static_assert(offsetof(CostumeDrawCaptures, key_20) == 0x20);
static_assert(offsetof(CostumeDrawCaptures, skip_24) == 0x24);
static_assert(offsetof(CostumeDrawCaptures, value_28) == 0x28);
static_assert(offsetof(CostumeDrawCaptures, flag_2c) == 0x2c);

}  // namespace gt::avatar::b333
