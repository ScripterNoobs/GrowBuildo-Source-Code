// Types for batch gt-0325 (index 324): Lua dialog image / image-button
// verification harness helpers at 0x1404ec6b0 .. 0x1404f52f0.
// Layouts are observed from the disassembly only; no sizes are asserted
// unless proven.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::testharness::b324 {

// std::__cxx11::string (GCC ABI): pointer, length, SSO buffer / capacity.
struct RawStr {
    char* p;
    std::uint64_t n;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(offsetof(RawStr, p) == 0x00);
static_assert(offsetof(RawStr, n) == 0x08);
static_assert(offsetof(RawStr, cap) == 0x10);
static_assert(sizeof(RawStr) == 0x20);  // std::string, vector<string> stride 0x20

// Two consecutive floats (screen / world position) as written by
// sub_1402ade20, sub_1405faf30, sub_1405fa930.
struct Vec2f {
    float x;
    float y;
};
static_assert(offsetof(Vec2f, y) == 0x04);
static_assert(sizeof(Vec2f) == 0x08);

// std::vector<T> storage triple (begin, end, end_of_storage).
struct VecRaw {
    std::uint8_t* begin;
    std::uint8_t* end;
    std::uint8_t* cap;
};
static_assert(offsetof(VecRaw, end) == 0x08);
static_assert(offsetof(VecRaw, cap) == 0x10);

// std::function<...> object: 16-byte functor storage, manager, invoker.
using FnManager = bool (*)(void* dst, const void* src, int op);
struct FnSlot {
    std::uint8_t storage[16];
    FnManager manager;
    void* invoker;
};
static_assert(offsetof(FnSlot, manager) == 0x10);
static_assert(offsetof(FnSlot, invoker) == 0x18);
static_assert(sizeof(FnSlot) == 0x20);

// Object copy-constructed by 0x1404f37d0: shared_ptr {ptr, ctrl}, two
// plain qwords, four std::function members, one trailing qword.
struct HarnessCallbackSet {
    void* sp_ptr;
    std::uint8_t* sp_ctrl;  // _Sp_counted_base*, use count at +0x08
    std::uint64_t value_10;
    std::uint64_t value_18;
    FnSlot fn[4];
    std::uint64_t value_a0;
};
static_assert(offsetof(HarnessCallbackSet, sp_ctrl) == 0x08);
static_assert(offsetof(HarnessCallbackSet, value_10) == 0x10);
static_assert(offsetof(HarnessCallbackSet, value_18) == 0x18);
static_assert(offsetof(HarnessCallbackSet, fn) == 0x20);
static_assert(offsetof(HarnessCallbackSet, value_a0) == 0xa0);

// Image-dialog harness fixture (rcx of the 0x1404f2bb0.. helpers):
//   +0x30 GUI owner object, +0x38 embedded dialog driver,
//   +0x528 dialog input passed to sub_14029f8f0,
//   +0x550 std::vector<std::string>* (reply list).
struct ImageDialogFixture {
    std::uint8_t unknown_0[0x30];
    void* gui_30;                    // +0x30
    std::uint8_t driver_38[0x4f0];   // +0x38 (embedded object, size unknown)
    std::uint8_t input_528[0x28];    // +0x528
    VecRaw* replies_550;             // +0x550 (vector<string>)
};
static_assert(offsetof(ImageDialogFixture, gui_30) == 0x30);
static_assert(offsetof(ImageDialogFixture, driver_38) == 0x38);
static_assert(offsetof(ImageDialogFixture, input_528) == 0x528);
static_assert(offsetof(ImageDialogFixture, replies_550) == 0x550);

}  // namespace gt::testharness::b324
