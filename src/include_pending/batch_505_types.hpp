// Pending types for batch gt-0506 (index 505). Merge into include/gt/ by the importer.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::batch505 {

// libstdc++ std::function<...> raw layout (_Any_data, _M_manager, _M_invoker).
struct RawFn {
    std::uint64_t storage[2];  // +0x00
    void* manager;             // +0x10
    void* invoker;             // +0x18
};
static_assert(offsetof(RawFn, manager) == 0x10);
static_assert(offsetof(RawFn, invoker) == 0x18);
static_assert(sizeof(RawFn) == 0x20);

// Three std::function objects passed by pointer to 0x1408811f0
// ("Human music timing owner").
struct MusicTimingFns {
    RawFn begin;    // +0x00  void()
    RawFn now;      // +0x20  int()
    RawFn convert;  // +0x40  int(int&)
};
static_assert(offsetof(MusicTimingFns, now) == 0x20);
static_assert(offsetof(MusicTimingFns, convert) == 0x40);

}  // namespace gt::batch505
