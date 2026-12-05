// Pending types for batch gt-0356 (index 355). Layouts observed in
// src_pending/gt/dialogs/gt-0356.cpp; move to include/gt/types_<subsystem>.hpp
// when merged.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::dialogs {

// std::vector<int32_t> (begin/end/end_of_storage)
struct IntVector {
    std::int32_t* begin;
    std::int32_t* end;
    std::int32_t* end_of_storage;
};
static_assert(offsetof(IntVector, begin) == 0x0);
static_assert(offsetof(IntVector, end) == 0x8);
static_assert(offsetof(IntVector, end_of_storage) == 0x10);
static_assert(sizeof(IntVector) == 0x18);

// closure of 0x1405a9c20
struct ClockWaitClosure {
    std::uint8_t unknown_0[8];
    void** target;  // *target passed to sub_140597490
    void* arg;
};
static_assert(offsetof(ClockWaitClosure, target) == 0x8);
static_assert(offsetof(ClockWaitClosure, arg) == 0x10);

// lambda captures used by invoker 0x1405abc20
struct CounterFlagLambda {
    std::int32_t* counter;
    std::uint8_t* flag;
};
static_assert(offsetof(CounterFlagLambda, counter) == 0x0);
static_assert(offsetof(CounterFlagLambda, flag) == 0x8);

// heap-stored capture (24 bytes) of lambda(std::string const&)#3
struct FollowUpCapture {
    void* a;
    void* b;
    void** c;
};
static_assert(offsetof(FollowUpCapture, a) == 0x0);
static_assert(offsetof(FollowUpCapture, b) == 0x8);
static_assert(offsetof(FollowUpCapture, c) == 0x10);
static_assert(sizeof(FollowUpCapture) == 0x18);

// GCC __cxx11 std::string raw layout
struct RawStr {
    char* ptr;
    std::uint64_t size;
    union {
        char local[16];
        std::uint64_t capacity;
    };
};
static_assert(offsetof(RawStr, ptr) == 0x0);
static_assert(offsetof(RawStr, size) == 0x8);
static_assert(offsetof(RawStr, local) == 0x10);
static_assert(sizeof(RawStr) == 0x20);

// 136-byte record copied by 0x1405ac220 (array stride 0x88)
struct StringRecord4 {
    RawStr s0;
    RawStr s1;
    RawStr s2;
    RawStr s3;
    std::uint8_t flag;
    std::uint8_t unknown_81[7];
};
static_assert(offsetof(StringRecord4, s1) == 0x20);
static_assert(offsetof(StringRecord4, s2) == 0x40);
static_assert(offsetof(StringRecord4, s3) == 0x60);
static_assert(offsetof(StringRecord4, flag) == 0x80);
static_assert(sizeof(StringRecord4) == 0x88);

}  // namespace gt::dialogs
