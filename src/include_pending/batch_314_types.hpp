// Layouts first observed in batch gt-0315 (index 314), 0x1404b4510..0x1404b5c57.
// Pending: owned here until merged into include/gt/types_world.hpp.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::b314 {

// GCC __cxx11 std::string storage (32 bytes, SSO buffer at +0x10).
struct SsoString {
    char* data;             // +0x00
    std::uint64_t length;   // +0x08
    union {
        char local[16];     // +0x10
        std::uint64_t capacity;
    };
};
static_assert(offsetof(SsoString, data) == 0x00);
static_assert(offsetof(SsoString, length) == 0x08);
static_assert(offsetof(SsoString, local) == 0x10);
static_assert(sizeof(SsoString) == 0x20);

// libstdc++ std::function storage (32 bytes).
using FnManager = bool (*)(void* dest, const void* src, int op);
struct FnRaw {
    std::uint64_t data[2];  // +0x00 _Any_data
    FnManager manager;      // +0x10
    void* invoker;          // +0x18
};
static_assert(offsetof(FnRaw, manager) == 0x10);
static_assert(offsetof(FnRaw, invoker) == 0x18);
static_assert(sizeof(FnRaw) == 0x20);

// Audio request built on the stack by 0x1404b51b0 and passed to
// 0x1407926c0; destroyed by 0x14000dda0 (func, text_28, text_08).
struct AudioRequest {
    std::uint64_t head_0;   // +0x00 initialised to 0x100000002 (i32 2, byte 1 at +4)
    SsoString text_08;      // +0x08
    SsoString text_28;      // +0x28
    FnRaw func_48;          // +0x48
};
static_assert(offsetof(AudioRequest, head_0) == 0x00);
static_assert(offsetof(AudioRequest, text_08) == 0x08);
static_assert(offsetof(AudioRequest, text_28) == 0x28);
static_assert(offsetof(AudioRequest, func_48) == 0x48);
static_assert(sizeof(AudioRequest) == 0x68);

// 0x28-byte value copied out of an object at +0x10 by the invoker 0x1404b4d50.
struct Blob28 {
    std::uint64_t q[5];
};
static_assert(sizeof(Blob28) == 0x28);

// libstdc++ std::vector<bool> (_Bvector_impl) storage.
struct BitVector {
    std::uint32_t* start_p;     // +0x00
    std::uint32_t start_off;    // +0x08
    std::uint8_t unknown_0c[4];
    std::uint32_t* finish_p;    // +0x10
    std::uint32_t finish_off;   // +0x18
    std::uint8_t unknown_1c[4];
    std::uint32_t* end_of_storage;  // +0x20
};
static_assert(offsetof(BitVector, start_p) == 0x00);
static_assert(offsetof(BitVector, start_off) == 0x08);
static_assert(offsetof(BitVector, finish_p) == 0x10);
static_assert(offsetof(BitVector, finish_off) == 0x18);
static_assert(offsetof(BitVector, end_of_storage) == 0x20);

// Descriptor passed to 0x1406a3b40 by 0x1404b5860 (0x58 bytes on the stack).
struct TerrainDesc {
    std::uint8_t flag_0;        // +0x00 (=1)
    std::uint8_t unknown_1[15]; // zero
    std::uint64_t value_10;     // +0x10 (=0)
    double d_18;                // +0x18 32*w
    double d_20;                // +0x20 32*h
    double d_28;                // +0x28 32*w
    double d_30;                // +0x30 32*h
    std::uint64_t value_38;     // +0x38 qword 0x140c67ee0 (1.0)
    std::uint8_t zero_40[16];   // +0x40
    std::int32_t w_50;          // +0x50
    std::int32_t h_54;          // +0x54
};
static_assert(offsetof(TerrainDesc, flag_0) == 0x00);
static_assert(offsetof(TerrainDesc, value_10) == 0x10);
static_assert(offsetof(TerrainDesc, d_18) == 0x18);
static_assert(offsetof(TerrainDesc, d_30) == 0x30);
static_assert(offsetof(TerrainDesc, value_38) == 0x38);
static_assert(offsetof(TerrainDesc, zero_40) == 0x40);
static_assert(offsetof(TerrainDesc, w_50) == 0x50);
static_assert(offsetof(TerrainDesc, h_54) == 0x54);
static_assert(sizeof(TerrainDesc) == 0x58);

// std::shared_ptr<T> (object pointer, control block).
struct SharedPtrRaw {
    void* ptr;      // +0x00
    void* ctrl;     // +0x08
};
static_assert(sizeof(SharedPtrRaw) == 0x10);

}  // namespace gt::b314
