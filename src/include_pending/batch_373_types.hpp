// batch gt-0374 (index 373): stack objects used by ShaderPipeline init.
#pragma once
#include <cstddef>
#include <cstdint>

namespace b373 {

// boost::function<void()> as laid out by the original (manager pointer with the
// "trivial functor" tag in bit 0, followed by a 24-byte function_buffer).
struct BoostFunction {
    std::uintptr_t manager;   // +0x00  tagged vtable pointer
    void* buffer[3];          // +0x08  function_buffer
};
static_assert(offsetof(BoostFunction, manager) == 0x00);
static_assert(offsetof(BoostFunction, buffer) == 0x08);

// boost::signals2 slot<void()>: tracked-object vector + boost::function.
struct Signals2Slot {
    void* tracked_begin;      // +0x00
    void* tracked_end;        // +0x08
    void* tracked_cap;        // +0x10
    BoostFunction fn;         // +0x18
};
static_assert(offsetof(Signals2Slot, fn) == 0x18);

// boost::signals2::connection (weak_ptr<connection_body_base>).
struct Signals2Connection {
    void* px;                 // +0x00
    void* pn;                 // +0x08  sp_counted_base*
};

}  // namespace b373
