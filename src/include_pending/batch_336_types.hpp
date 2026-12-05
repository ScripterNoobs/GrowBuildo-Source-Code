// Batch 336 (gt-0337) local layouts.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge::b336 {

// libstdc++ std::__cxx11::string layout.
struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(RawString) == 0x20);
static_assert(offsetof(RawString, len) == 0x08);
static_assert(offsetof(RawString, buf) == 0x10);

// boost::detail::sp_counted_base (vtable +0x08 destroy-self (deleting dtor),
// +0x10 dispose, +0x18 destroy; use count +0x08, weak count +0x0c).
struct SpCountedBase {
    void** vtable;
    std::int32_t use_count;
    std::int32_t weak_count;
};
static_assert(offsetof(SpCountedBase, use_count) == 0x08);
static_assert(offsetof(SpCountedBase, weak_count) == 0x0c);

// boost::shared_ptr<void> element of the auto_buffer (stride 0x10).
struct SharedPtrVoid {
    void* px;
    SpCountedBase* pn;
};
static_assert(sizeof(SharedPtrVoid) == 0x10);

// boost::signals2::detail::garbage_collecting_lock<connection_body_base>:
// auto_buffer<shared_ptr<void>, store_n_objects<10>> followed by the
// unique_lock's mutex reference (stack frame rsp+0x30 .. rsp+0xf0).
struct GcLock {
    SharedPtrVoid storage[10];
    std::uint64_t capacity;
    SharedPtrVoid* buffer;
    std::uint64_t size;
    void* mutex;
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, buffer) == 0xa8);
static_assert(offsetof(GcLock, size) == 0xb0);
static_assert(offsetof(GcLock, mutex) == 0xb8);

}  // namespace gt::lua_bridge::b336
