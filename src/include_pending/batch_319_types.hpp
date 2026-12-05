// Layouts used by batch gt-0320 (work/batches.json index 319).
// Owned here until merged into include/gt/types_world.hpp.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world::b319 {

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

// std::_Sp_counted_base<_S_atomic>: vtable, use count, weak count.
struct SpCtrl {
    void** vtbl;             // +0x00 (+0x10 _M_dispose, +0x18 _M_destroy)
    std::int32_t use;        // +0x08
    std::int32_t weak;       // +0x0c
};
static_assert(offsetof(SpCtrl, use) == 0x08);
static_assert(offsetof(SpCtrl, weak) == 0x0c);

// std::function<...> (GCC): 16 bytes storage, manager, invoker.
struct RawFunction {
    std::uint8_t storage[16];                // +0x00
    void (*manager)(void*, void*, int);      // +0x10
    void* invoker;                           // +0x18
};
static_assert(offsetof(RawFunction, manager) == 0x10);
static_assert(sizeof(RawFunction) == 0x20);

// Element of NativeSpriteScene::entries (vector stride 0x50; only the leading
// std::string is destroyed by the code of this batch).
struct SpriteEntry50 {
    RawString name;                  // +0x00
    std::uint8_t unknown_20[0x30];
};
static_assert(sizeof(SpriteEntry50) == 0x50);

// "native sprite scene" (operator new(0xb8) in 0x1404cf0f0).
struct NativeSpriteScene {
    void* asset_00;                  // +0x00 shared_ptr<native asset owner>
    SpCtrl* asset_ctrl_08;           // +0x08
    void* model_10;                  // +0x10 shared_ptr<sprite model>
    SpCtrl* model_ctrl_18;           // +0x18
    RawFunction fn_20;               // +0x20
    SpriteEntry50* entries_begin;    // +0x40 std::vector<SpriteEntry50>
    SpriteEntry50* entries_end;      // +0x48
    SpriteEntry50* entries_cap;      // +0x50
    std::uint8_t unknown_58[0x30];   // +0x58 (zero-initialised)
    std::uint8_t flag_88;            // +0x88
    std::uint8_t unknown_89[7];
    std::uint8_t invalid_90;         // +0x90
    std::uint8_t busy_91;            // +0x91 "native sprite scene is not reentrant"
    std::uint8_t unknown_92[6];
    RawString error_98;              // +0x98
};
static_assert(offsetof(NativeSpriteScene, asset_ctrl_08) == 0x08);
static_assert(offsetof(NativeSpriteScene, model_10) == 0x10);
static_assert(offsetof(NativeSpriteScene, model_ctrl_18) == 0x18);
static_assert(offsetof(NativeSpriteScene, fn_20) == 0x20);
static_assert(offsetof(NativeSpriteScene, entries_begin) == 0x40);
static_assert(offsetof(NativeSpriteScene, entries_end) == 0x48);
static_assert(offsetof(NativeSpriteScene, entries_cap) == 0x50);
static_assert(offsetof(NativeSpriteScene, unknown_58) == 0x58);
static_assert(offsetof(NativeSpriteScene, flag_88) == 0x88);
static_assert(offsetof(NativeSpriteScene, invalid_90) == 0x90);
static_assert(offsetof(NativeSpriteScene, busy_91) == 0x91);
static_assert(offsetof(NativeSpriteScene, error_98) == 0x98);
static_assert(sizeof(NativeSpriteScene) == 0xb8);

}  // namespace gt::world::b319
