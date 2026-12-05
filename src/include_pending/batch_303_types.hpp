// batch_303_types.hpp - layouts first observed in batch gt-0304 (index 303).
// Pending (src_pending) types; move into include/gt/types_<subsystem>.hpp on merge.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::b303 {

// std::function<R()> object as laid out by libstdc++ (GCC 16):
// 16 bytes _Any_data storage, _M_manager, _M_invoker.  Empty when manager == 0.
struct FnSlot303 {
    std::uint8_t storage[16];  // +0x00 (_Any_data, passed to the invoker)
    void* manager;             // +0x10
    void* invoker;             // +0x18
};
static_assert(sizeof(FnSlot303) == 0x20);
static_assert(offsetof(FnSlot303, manager) == 0x10);
static_assert(offsetof(FnSlot303, invoker) == 0x18);

// Object handled by 0x14046d020: seven std::function callbacks followed by a
// bitmask of active sources and two state bytes.
struct CallbackHub303 {
    FnSlot303 on_type1_a;   // +0x00  (event 1)
    FnSlot303 on_type1_b;   // +0x20  (event 1)
    FnSlot303 on_type1_c;   // +0x40  (event 1)
    FnSlot303 on_begin;     // +0x60  (event 3, first bit)
    FnSlot303 on_end_flag;  // +0x80  (event 4, last bit, flag_ed set)
    FnSlot303 on_end;       // +0xa0  (event 4, last bit, flag_ed clear)
    FnSlot303 query_flag;   // +0xc0  bool() (event 3, first bit)
    std::uint8_t unknown_e0[8];  // +0xe0
    std::uint32_t mask_e8;  // +0xe8
    std::uint8_t active_ec; // +0xec
    std::uint8_t flag_ed;   // +0xed
};
static_assert(offsetof(CallbackHub303, on_type1_b) == 0x20);
static_assert(offsetof(CallbackHub303, on_type1_c) == 0x40);
static_assert(offsetof(CallbackHub303, on_begin) == 0x60);
static_assert(offsetof(CallbackHub303, on_end_flag) == 0x80);
static_assert(offsetof(CallbackHub303, on_end) == 0xa0);
static_assert(offsetof(CallbackHub303, query_flag) == 0xc0);
static_assert(offsetof(CallbackHub303, mask_e8) == 0xe8);
static_assert(offsetof(CallbackHub303, active_ec) == 0xec);
static_assert(offsetof(CallbackHub303, flag_ed) == 0xed);

// std::_Sp_counted_base<_S_atomic> (vptr, use count, weak count).
struct SpCounted303 {
    void* vptr;                  // +0x00
    std::int32_t use_count;      // +0x08
    std::int32_t weak_count;     // +0x0c
};
static_assert(offsetof(SpCounted303, use_count) == 0x08);
static_assert(offsetof(SpCounted303, weak_count) == 0x0c);

// boost::detail::function::function_buffer (small-object form used by the
// manager at 0x14046a990): obj/type pointer followed by the cv flags.
struct FunctionBuffer303 {
    const void* ptr;          // +0x00  functor data / const type_info*
    std::uint16_t cv_flags;   // +0x08  const_qualified, volatile_qualified
};
static_assert(offsetof(FunctionBuffer303, cv_flags) == 0x08);

// libstdc++ std::string object layout (pointer, length, SSO/capacity).
struct RawStr303 {
    char* p;                 // +0x00
    std::uint64_t len;       // +0x08
    union {
        std::uint64_t cap;   // +0x10
        char buf[16];
    };
};
static_assert(sizeof(RawStr303) == 0x20);

// std::vector<std::string>.
struct StrVec303 {
    RawStr303* begin;  // +0x00
    RawStr303* end;    // +0x08
    RawStr303* cap;    // +0x10
};
static_assert(sizeof(StrVec303) == 0x18);

}  // namespace gt::b303
