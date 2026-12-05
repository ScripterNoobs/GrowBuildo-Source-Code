// batch_454_types.hpp - helper layouts for batch gt-0455 (index 454).
//
// Only generic library layouts and the small value records that the batch
// builds inline are given here; game objects (item database, inventory,
// pet registry) are reached through GB_FIELD with observed offsets.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::inventory::b454 {

// libstdc++ std::function<...> object layout (32 bytes).
struct StdFunctionRep {
    void* storage[2];  // +0x00 _Any_data
    void* manager;     // +0x10 bool(*)(_Any_data& dst, const _Any_data& src, int op)
    void* invoker;     // +0x18
};
static_assert(offsetof(StdFunctionRep, manager) == 0x10);
static_assert(offsetof(StdFunctionRep, invoker) == 0x18);
static_assert(sizeof(StdFunctionRep) == 0x20);

using FnManager = bool (*)(void* dst, const void* src, int op);

// libstdc++ std::__cxx11::basic_string<char> layout (32 bytes).
struct StdStringRep {
    char* ptr;           // +0x00
    std::uint64_t size;  // +0x08
    union {
        char buf[16];             // +0x10 (SSO)
        std::uint64_t capacity;   // +0x10
    };
};
static_assert(offsetof(StdStringRep, size) == 0x08);
static_assert(offsetof(StdStringRep, buf) == 0x10);
static_assert(sizeof(StdStringRep) == 0x20);

// std::vector<T> layout (begin / end / end of storage).
struct VecRep {
    char* begin;  // +0x00
    char* end;    // +0x08
    char* cap;    // +0x10
};
static_assert(offsetof(VecRep, end) == 0x08);
static_assert(offsetof(VecRep, cap) == 0x10);
static_assert(sizeof(VecRep) == 0x18);

// 40-byte render-layer record pushed by the pet / item layer builders
// (0x140788bb0, 0x1407882f0, 0x140788c90); allocation stride 0x28.
struct RenderLayer {
    std::int32_t a;            // +0x00
    std::int32_t b;            // +0x04
    std::int32_t c;            // +0x08
    float x;                   // +0x0c
    float y;                   // +0x10
    float z;                   // +0x14
    std::uint32_t color;       // +0x18
    std::uint8_t flag_1c;      // +0x1c
    std::uint8_t unknown_1d[3];
    std::int32_t value_20;     // +0x20
    std::uint8_t flag_24;      // +0x24
    std::uint8_t unknown_25[3];
};
static_assert(offsetof(RenderLayer, x) == 0x0c);
static_assert(offsetof(RenderLayer, color) == 0x18);
static_assert(offsetof(RenderLayer, flag_1c) == 0x1c);
static_assert(offsetof(RenderLayer, value_20) == 0x20);
static_assert(offsetof(RenderLayer, flag_24) == 0x24);
static_assert(sizeof(RenderLayer) == 0x28);

}  // namespace gt::inventory::b454
