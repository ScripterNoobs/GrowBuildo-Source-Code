// Layouts used by batch gt-0311 (work/batches.json index 310).
// Owned here until merged into include/gt/types_world.hpp.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world::b310 {

// std::__cxx11::string (GCC ABI).
struct RawString {
    char* ptr;               // +0x00
    std::uint64_t len;       // +0x08
    union {
        std::uint64_t cap;   // +0x10
        char buf[16];
    };
};
static_assert(offsetof(RawString, len) == 0x08);
static_assert(offsetof(RawString, cap) == 0x10);
static_assert(sizeof(RawString) == 0x20);

// Background worker owned by AssetOwner (+0x10); 0x90 bytes (operator delete size).
struct AssetWorker {
    RawString str_00;                 // +0x00
    void* mutex_20;                   // +0x20 pthread_mutex_t
    std::int32_t state_28;            // +0x28
    std::uint8_t unknown_2c[4];
    RawString str_30;                 // +0x30
    RawString str_50;                 // +0x50
    std::int32_t value_70;            // +0x70
    std::uint8_t unknown_74[4];
    std::uint64_t generation_78;      // +0x78
    std::uint8_t stop_80;             // +0x80 (atomic exchange)
    std::uint8_t unknown_81[7];
    void* thread_88;                  // +0x88 std::thread (id != 0 => joinable)
};
static_assert(offsetof(AssetWorker, mutex_20) == 0x20);
static_assert(offsetof(AssetWorker, state_28) == 0x28);
static_assert(offsetof(AssetWorker, str_30) == 0x30);
static_assert(offsetof(AssetWorker, str_50) == 0x50);
static_assert(offsetof(AssetWorker, value_70) == 0x70);
static_assert(offsetof(AssetWorker, generation_78) == 0x78);
static_assert(offsetof(AssetWorker, stop_80) == 0x80);
static_assert(offsetof(AssetWorker, thread_88) == 0x88);
static_assert(sizeof(AssetWorker) == 0x90);

// Vector element, stride 0x48.
struct AssetEntry48 {
    RawString str_00;                 // +0x00
    RawString str_20;                 // +0x20
    std::uint8_t unknown_40[8];
};
static_assert(offsetof(AssetEntry48, str_20) == 0x20);
static_assert(sizeof(AssetEntry48) == 0x48);

// Vector element, stride 0x58.
struct AssetEntry58 {
    RawString str_00;                 // +0x00
    RawString str_20;                 // +0x20
    std::uint8_t* vec_begin_40;       // +0x40 std::vector storage
    std::uint8_t* vec_end_48;         // +0x48
    std::uint8_t* vec_eos_50;         // +0x50
};
static_assert(offsetof(AssetEntry58, vec_begin_40) == 0x40);
static_assert(offsetof(AssetEntry58, vec_eos_50) == 0x50);
static_assert(sizeof(AssetEntry58) == 0x58);

template <class T>
struct RawVec {
    T* begin;
    T* end;
    T* eos;
};

// Owner object, 0x120 bytes (operator delete size).  "asset core" object
// reached through *(*(void***)self).
struct AssetOwner {
    std::uint8_t** core_ref_00;       // +0x00 -> pointer whose *() is the asset core
    void* sp_ctrl_08;                 // +0x08 shared_ptr control block
    AssetWorker* worker_10;           // +0x10
    std::uint8_t unknown_18[8];
    RawString str_20;                 // +0x20
    RawString str_40;                 // +0x40
    RawString str_60;                 // +0x60
    RawString str_80;                 // +0x80
    RawString str_a0;                 // +0xa0
    RawString str_c0;                 // +0xc0
    RawVec<AssetEntry48> vec_e0;      // +0xe0
    RawVec<AssetEntry58> vec_f8;      // +0xf8
    std::uint8_t unknown_110[8];
    std::uint8_t flag_118;            // +0x118
    std::uint8_t unknown_119;
    std::uint8_t flag_11a;            // +0x11a
    std::uint8_t unknown_11b[5];
};
static_assert(offsetof(AssetOwner, sp_ctrl_08) == 0x08);
static_assert(offsetof(AssetOwner, worker_10) == 0x10);
static_assert(offsetof(AssetOwner, str_20) == 0x20);
static_assert(offsetof(AssetOwner, str_c0) == 0xc0);
static_assert(offsetof(AssetOwner, vec_e0) == 0xe0);
static_assert(offsetof(AssetOwner, vec_f8) == 0xf8);
static_assert(offsetof(AssetOwner, flag_118) == 0x118);
static_assert(offsetof(AssetOwner, flag_11a) == 0x11a);
static_assert(sizeof(AssetOwner) == 0x120);

// Element of a vector with stride 0x20 that owns a vector at +0x08.
struct VecHolder20 {
    std::uint8_t unknown_00[8];
    std::uint8_t* vec_begin_08;       // +0x08
    std::uint8_t* vec_end_10;         // +0x10
    std::uint8_t* vec_eos_18;         // +0x18
};
static_assert(offsetof(VecHolder20, vec_begin_08) == 0x08);
static_assert(offsetof(VecHolder20, vec_eos_18) == 0x18);
static_assert(sizeof(VecHolder20) == 0x20);

}  // namespace gt::world::b310
