// Batch 451 (gt-0452) pending types.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge::b451 {

// layout: std::__cxx11::basic_string<char> (GCC libstdc++ ABI) viewed as raw.
struct Str {
    char* p;                 // +0x00
    std::uint64_t size;      // +0x08
    union {
        char buf[16];        // +0x10 SSO buffer
        std::uint64_t cap;   // +0x10 capacity when heap-allocated
    };
};
static_assert(offsetof(Str, size) == 0x08);
static_assert(offsetof(Str, buf) == 0x10);
static_assert(sizeof(Str) == 0x20);

// Indexed view over an array of std::string: {&count, &array}.  Elements
// have a 0x20 stride (shl 5 in 0x14077a580/0x14077a630/0x14077a730).
struct StrListRef {
    std::uint64_t* count;    // +0x00
    Str** items;             // +0x08
};
static_assert(offsetof(StrListRef, items) == 0x08);

// Argument of 0x14077a730: {prefix string, list}.
struct PrefixedList {
    Str* prefix;             // +0x00
    StrListRef* list;        // +0x08
};
static_assert(offsetof(PrefixedList, list) == 0x08);

// Argument of 0x14077aad0: {&count, owner}; owner+0x70 is the container
// passed to 0x14015d8b0.
struct CountedOwner {
    std::uint64_t* count;    // +0x00
    std::uint8_t* owner;     // +0x08
};
static_assert(offsetof(CountedOwner, owner) == 0x08);

}  // namespace gt::lua_bridge::b451

namespace gt::world::b451 {

// Pool slot of the effect spawner (stride 0x38: imul 0x38 / 0x6db6db6db6db6db7).
struct PoolSlot {
    std::uint32_t used;          // +0x00 (0 = free)
    std::uint8_t unknown_4[0x30];
    std::uint8_t priority;       // +0x34 (lowest is replaced)
    std::uint8_t unknown_35[3];
};
static_assert(offsetof(PoolSlot, priority) == 0x34);
static_assert(sizeof(PoolSlot) == 0x38);

struct PoolVector {              // std::vector<PoolSlot>
    PoolSlot* begin;             // +0x00
    PoolSlot* end;               // +0x08
};
static_assert(offsetof(PoolVector, end) == 0x08);

// libstdc++ std::function storage.
struct Function {
    void* functor[2];            // +0x00
    void* manager;               // +0x10
    void* invoker;               // +0x18
};
static_assert(offsetof(Function, manager) == 0x10);
static_assert(offsetof(Function, invoker) == 0x18);

// Effect spawner object, `this` of 0x14077abe0.
struct EffectSpawner {
    std::uint8_t unknown_0[0x20];
    void* value_20;              // +0x20
    Function* audio_owner_28;    // +0x28 (std::function*: +0x10 manager, +0x18 invoker)
    void* value_30;              // +0x30
    PoolVector* pool_vec_38;     // +0x38 (null -> embedded pool at +0xd8)
    std::int32_t pool_count_40;  // +0x40
    std::uint8_t unknown_44[0x2c];
    std::uint8_t field_70[0x20]; // +0x70 (address passed)
    std::uint8_t field_90[0x48]; // +0x90 (address passed)
    PoolSlot pool[512];          // +0xd8
    std::uint8_t unknown_70d8[0x60];
    std::uint8_t field_7138[0xc0];  // +0x7138 (address passed)
    Function on_spawn_71f8;      // +0x71f8
};
static_assert(offsetof(EffectSpawner, value_20) == 0x20);
static_assert(offsetof(EffectSpawner, audio_owner_28) == 0x28);
static_assert(offsetof(EffectSpawner, value_30) == 0x30);
static_assert(offsetof(EffectSpawner, pool_vec_38) == 0x38);
static_assert(offsetof(EffectSpawner, pool_count_40) == 0x40);
static_assert(offsetof(EffectSpawner, field_70) == 0x70);
static_assert(offsetof(EffectSpawner, field_90) == 0x90);
static_assert(offsetof(EffectSpawner, pool) == 0xd8);
static_assert(offsetof(EffectSpawner, field_7138) == 0x7138);
static_assert(offsetof(EffectSpawner, on_spawn_71f8) == 0x71f8);

struct Vec2 {
    float x;
    float y;
};

}  // namespace gt::world::b451
