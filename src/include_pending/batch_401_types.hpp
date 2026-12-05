// batch_401_types.hpp - layouts used by batch gt-0402 (work/batches.json
// index 401, 0x140646f00..0x140650000).  Pending: owner subsystem headers in
// include/gt/ do not contain these yet.
//
// The "asset core" object (operator new 0x198, see 0x14064f300) is accessed
// by offset (GB_FIELD style) in the .cpp; the field map is documented there.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::testharness::b401 {

// std::function<...> storage (GCC): _Any_data (16 bytes), _M_manager, _M_invoker.
struct FnSlot {
    std::uint64_t data_00;
    std::uint64_t data_08;
    void* manager_10;   // bool (*)(_Any_data*, const _Any_data*, int op)
    void* invoker_18;
};
static_assert(offsetof(FnSlot, data_00) == 0x00);
static_assert(offsetof(FnSlot, data_08) == 0x08);
static_assert(offsetof(FnSlot, manager_10) == 0x10);
static_assert(offsetof(FnSlot, invoker_18) == 0x18);
static_assert(sizeof(FnSlot) == 0x20);

// Two std::function objects ("texture backend"; destroyed by 0x140b7fd58).
struct FnPair {
    FnSlot first_00;
    FnSlot second_20;
};
static_assert(offsetof(FnPair, first_00) == 0x00);
static_assert(offsetof(FnPair, second_20) == 0x20);
static_assert(sizeof(FnPair) == 0x40);

// std::__cxx11::basic_string<char> representation.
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

}  // namespace gt::testharness::b401
