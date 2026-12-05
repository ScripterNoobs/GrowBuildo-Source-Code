// batch_406_types.hpp - layouts used by batch gt-0407 (work/batches.json
// index 406, 0x140666370..0x14067079a).  Pending: owner subsystem headers in
// include/gt/ do not contain these yet.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge::b406 {

// std::__cxx11::basic_string<char> representation (GCC).
struct StrRep {
    char* ptr_00;
    std::uint64_t len_08;
    union {
        char buf_10[16];
        std::uint64_t cap_10;
    };
};
static_assert(offsetof(StrRep, ptr_00) == 0x00);
static_assert(offsetof(StrRep, len_08) == 0x08);
static_assert(offsetof(StrRep, buf_10) == 0x10);
static_assert(sizeof(StrRep) == 0x20);

// Any 16-byte value copied with one movdqu (std::shared_ptr, std::string_view).
struct Pair16 {
    std::uint64_t lo_00;
    std::uint64_t hi_08;
};
static_assert(offsetof(Pair16, lo_00) == 0x00);
static_assert(offsetof(Pair16, hi_08) == 0x08);
static_assert(sizeof(Pair16) == 0x10);

// Heap-stored lambda closures of the gt::lua binding factories
// (std::function _M_manager clone sizes 0x10 / 0x30 / 0x40).
struct ClosureSp {          // [shared_ptr]                       new(0x10)
    Pair16 sp_00;
};
static_assert(offsetof(ClosureSp, sp_00) == 0x00);
static_assert(sizeof(ClosureSp) == 0x10);

struct ClosureSpStr {       // [shared_ptr, std::string]          new(0x30)
    Pair16 sp_00;
    StrRep str_10;
};
static_assert(offsetof(ClosureSpStr, sp_00) == 0x00);
static_assert(offsetof(ClosureSpStr, str_10) == 0x10);
static_assert(sizeof(ClosureSpStr) == 0x30);

struct ClosureSpSpStr {     // [shared_ptr, shared_ptr, std::string] new(0x40)
    Pair16 sp_00;
    Pair16 sp_10;
    StrRep str_20;
};
static_assert(offsetof(ClosureSpSpStr, sp_00) == 0x00);
static_assert(offsetof(ClosureSpSpStr, sp_10) == 0x10);
static_assert(offsetof(ClosureSpSpStr, str_20) == 0x20);
static_assert(sizeof(ClosureSpSpStr) == 0x40);

}  // namespace gt::lua_bridge::b406
