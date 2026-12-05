// batch_499_types.hpp - layouts used by src_pending/gt/world/gt-0500.cpp
// (batch gt-0500, index 499).  To be merged into include/gt/ by the importer.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::b499 {

// Two packed floats returned in rax by value (e.g. 0x1407a65a0).
struct Vec2f {
    float x;
    float y;
};
static_assert(sizeof(Vec2f) == 8);

// GCC __cxx11 std::string storage as laid out in original objects/frames.
struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        char local[16];
        std::uint64_t cap;
    };
};
static_assert(offsetof(RawString, ptr) == 0x0);
static_assert(offsetof(RawString, len) == 0x8);
static_assert(offsetof(RawString, local) == 0x10);
static_assert(sizeof(RawString) == 0x20);

}  // namespace gt::b499

namespace gt::b499 {

// GCC std::function storage: _Any_data functor +0x00, _M_manager +0x10,
// _M_invoker +0x18.  Manager ops: 0 typeinfo, 1 functor ptr, 2 clone, 3 destroy.
using FnManager = bool (*)(void* dest, const void* src, std::int32_t op);
struct StdFn {
    std::uint64_t functor[2];
    FnManager manager;
    void* invoker;
};
static_assert(offsetof(StdFn, manager) == 0x10);
static_assert(offsetof(StdFn, invoker) == 0x18);
static_assert(sizeof(StdFn) == 0x20);

// Request object built on the stack by 0x140858eb0 / 0x14085aa70 and passed
// to 0x140848390; destroyed out of line by 0x140349c70.  0x140858eb0 throws
// "contact label extra services unavailable" when its service is empty.
struct LabelRequest {
    StdFn fn_00;
    std::int32_t kind_20;  // always 0x21 at construction
    std::uint8_t unknown_24[4];
    StdFn fn_28;
    std::uint64_t tag_48;
    StdFn fn_50;
    StdFn fn_70;
    RawString str_90;
    std::uint8_t flag_b0;
};
static_assert(offsetof(LabelRequest, kind_20) == 0x20);
static_assert(offsetof(LabelRequest, fn_28) == 0x28);
static_assert(offsetof(LabelRequest, tag_48) == 0x48);
static_assert(offsetof(LabelRequest, fn_50) == 0x50);
static_assert(offsetof(LabelRequest, fn_70) == 0x70);
static_assert(offsetof(LabelRequest, str_90) == 0x90);
static_assert(offsetof(LabelRequest, flag_b0) == 0xb0);

// Heap closure (0x30 bytes, operator new(0x30) in 0x14085aa70) held by the
// std::function whose manager/invoker are 0x140856f80 / 0x140856110:
// shared_ptr {ptr, ctrl} + std::function.
struct SpFnClosure {
    void* sp_ptr;
    void* sp_ctrl;
    StdFn fn;
};
static_assert(offsetof(SpFnClosure, sp_ctrl) == 0x08);
static_assert(offsetof(SpFnClosure, fn) == 0x10);
static_assert(sizeof(SpFnClosure) == 0x30);

}  // namespace gt::b499
