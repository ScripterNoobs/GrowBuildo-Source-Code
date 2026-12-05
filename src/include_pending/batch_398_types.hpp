// batch_398_types.hpp - layouts used by batch gt-0399 (index 398).
// ClientLuaFonts prepared-font readers, native fixture std::function bundles
// (PrepareNativeDailycaseFixture / PrepareCustomStoreNativeFixture lambdas).
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge::b398 {

// GCC std::function: _Any_data storage[16] +0x00, _M_manager +0x10, _M_invoker +0x18.
struct StdFunction {
    std::uint8_t storage[16];
    void* manager;
    void* invoker;
};
static_assert(offsetof(StdFunction, manager) == 0x10);
static_assert(offsetof(StdFunction, invoker) == 0x18);
static_assert(sizeof(StdFunction) == 0x20);

// std::basic_string_view<char> {size, data}.
struct StringView {
    std::uint64_t size;
    const char* data;
};
static_assert(offsetof(StringView, data) == 0x8);

// One handler group of the fixture bundle (copy ctor 0x1406324a0, dtor 0x140632440):
// +0x00 function<R(string_view, uint64_t, X)>, +0x20 function<void(uint64_t)>,
// +0x40 function<void()>.
struct FixtureHandlerGroup {
    StdFunction on_text;   // +0x00
    StdFunction on_value;  // +0x20
    StdFunction on_void;   // +0x40
};
static_assert(offsetof(FixtureHandlerGroup, on_value) == 0x20);
static_assert(offsetof(FixtureHandlerGroup, on_void) == 0x40);
static_assert(sizeof(FixtureHandlerGroup) == 0x60);

// Heap-stored lambda closure (operator new(0x180)): four handler groups.
// Group 0 "dialog.", 1 "ui."/"input."/"render.", 2 "scene."/"audio.", 3 other.
struct FixtureHandlers {
    FixtureHandlerGroup group[4];
};
static_assert(sizeof(FixtureHandlers) == 0x180);

// std::vector<uint8_t> (begin, end, cap).
struct ByteVector {
    const std::uint8_t* begin;
    const std::uint8_t* end;
    const std::uint8_t* cap;
};
static_assert(offsetof(ByteVector, end) == 0x8);

// std::shared_ptr<lua::ClientLuaAssets> captured by value (heap functor of 0x10).
struct SharedPtrRaw {
    void* ptr;
    void* ctrl;  // _Sp_counted_base*, use count at +0x8
};
static_assert(sizeof(SharedPtrRaw) == 0x10);

// Return of _Rb_tree::_M_get_insert_unique_pos: pair<_Base_ptr, _Base_ptr>.
struct RbInsertPos {
    void* first;
    void* second;
};
static_assert(offsetof(RbInsertPos, second) == 0x8);

}  // namespace gt::lua_bridge::b398
