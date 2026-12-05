// batch_359_types.hpp - layouts observed by batch gt-0360 (work/batches.json index 359).
// Pending: to be merged append-only into include/gt/types_enet.hpp by the coordinator.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace gt::enet {

// Callback table passed to the net update function 0x1405bdcf0: 22
// std::function<> objects (0x20 bytes each, see network-layer.md 3.6,
// built by 0x140133260, destroyed by 0x14012aaa0).  Slot meanings are taken
// from how 0x1405bdcf0 calls them (argument lists of the invokers):
//   [0]  int64(int key)                    read a client field by key
//   [1]  void(int key, int size, int64 v)  write a client field by key
//   [2]  uint32()                          current time (ms)
//   [3]  void(string)                      log line
//   [4]  void(string)                      "Connection succeeded." line
//   [5]  void(string, int seconds)         connection error dialog
//   [6..9], [10..16], [17] service, [18..21] see 0x1405bdcf0.
struct NetHookTable {
    RawStdFunction fn[22];  // +0x000
};
static_assert(offsetof(NetHookTable, fn) == 0x0);
static_assert(sizeof(NetHookTable) == 0x2c0);

// Heap capture of the two wrapping lambdas installed into fn[0] / fn[1]:
// { owner (rcx of 0x1405bdcf0), copy of the previous std::function }.
// Size proven by operator new(0x28) / operator delete(p, 0x28).
struct NetHookWrapCapture {
    void* owner;         // +0x00
    RawStdFunction fn;   // +0x08
};
static_assert(offsetof(NetHookWrapCapture, owner) == 0x0);
static_assert(offsetof(NetHookWrapCapture, fn) == 0x8);
static_assert(sizeof(NetHookWrapCapture) == 0x28);

// Event record filled by the service callback fn[17] (type 1 connect,
// 2 disconnect, 3 receive); only these 24 bytes are initialised / read.
struct NetServiceEvent {
    std::int32_t type;          // +0x00
    std::uint32_t unknown_4;    // +0x04 (never written by 0x1405bdcf0)
    std::uint64_t peer;         // +0x08
    std::uint64_t value_10;     // +0x10
};
static_assert(offsetof(NetServiceEvent, type) == 0x0);
static_assert(offsetof(NetServiceEvent, peer) == 0x8);
static_assert(offsetof(NetServiceEvent, value_10) == 0x10);

}  // namespace gt::enet
