// batch_292_types.hpp - layouts used by batch gt-0293 (index 292),
// 0x14042dcc0 .. 0x140437be0 (native test harness: event log, variant
// packets, test-case registration; App-singleton lambda invokers).
//
// All layouts below are observed from the assembly of this batch; nothing is
// shared with other subsystems yet, so they live in a private namespace.
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace gt::testharness::b292 {

// One variant argument of a native "call function" style packet (0x38 bytes).
// Serialised by 0x1404323f0: type 2 = string (length + bytes), type 3 = two
// dwords, type 4 = three dwords, every other type = one dword at +0x28.
struct VariantValue {
    std::uint8_t type;          // +0x00
    std::uint8_t unknown_01[7];
    std::string s;              // +0x08 (type 2)
    std::uint64_t u28;          // +0x28 (dword data[0..1])
    std::uint32_t u30;          // +0x30 (dword data[2])
    std::uint8_t unknown_34[4];
};
static_assert(offsetof(VariantValue, s) == 0x08);
static_assert(offsetof(VariantValue, u28) == 0x28);
static_assert(offsetof(VariantValue, u30) == 0x30);
static_assert(sizeof(VariantValue) == 0x38);  // vector stride (0x38)

// Element of the std::vector filled by the lambda at 0x140433460 (0x30 bytes).
struct IdTextFlag {
    std::int32_t id;            // +0x00
    std::string text;           // +0x08
    std::uint8_t flag;          // +0x28 (stored as passed, not normalised)
};
static_assert(offsetof(IdTextFlag, text) == 0x08);
static_assert(offsetof(IdTextFlag, flag) == 0x28);
static_assert(sizeof(IdTextFlag) == 0x30);   // vector stride (0x30)

// libstdc++ std::function storage (0x20 bytes) whose manager/invoker are
// ORIGINAL functions.  Copy = manager op 2 (clone), destroy = op 3.
using FnManager = bool (*)(void* dst, const void* src, int op);
struct RawFunction {
    void* storage[2];
    FnManager manager;
    void* invoker;

    RawFunction(void* functor, FnManager m, void* inv) : storage{functor, nullptr}, manager(m), invoker(inv) {}
    RawFunction(const RawFunction& o) : storage{nullptr, nullptr}, manager(nullptr), invoker(nullptr) {
        if (o.manager != nullptr) {
            o.manager(this, &o, 2);
            manager = o.manager;
            invoker = o.invoker;
        }
    }
    RawFunction& operator=(const RawFunction&) = delete;
    ~RawFunction() {
        if (manager != nullptr) manager(this, this, 3);
    }
};
static_assert(sizeof(RawFunction) == 0x20);

// Test case record handed to 0x140451b60 (0x88 bytes); destructor 0x140434d70.
struct TestCase {
    std::string name;           // +0x00
    std::string desc;           // +0x20
    RawFunction run;            // +0x40
    std::int32_t kind;          // +0x60
    RawFunction check;          // +0x68
};
static_assert(offsetof(TestCase, desc) == 0x20);
static_assert(offsetof(TestCase, run) == 0x40);
static_assert(offsetof(TestCase, kind) == 0x60);
static_assert(offsetof(TestCase, check) == 0x68);
static_assert(sizeof(TestCase) == 0x88);

// Heap functor of the lambda registered by 0x140436690 (0x28 bytes,
// manager 0x140448000 / invoker 0x140448170).
struct BytesCapture {
    std::uint64_t ctx;          // +0x00 owner->+8
    std::int32_t a;             // +0x08
    std::int32_t b;             // +0x0c
    std::uint8_t* begin;        // +0x10 std::vector<uint8_t> (moved in)
    std::uint8_t* end;          // +0x18
    std::uint8_t* cap;          // +0x20
};
static_assert(sizeof(BytesCapture) == 0x28);

// Heap functor of the lambda registered by 0x140436180 (0x48 bytes,
// manager 0x14044d650 / invoker 0x140448190).
struct ArgsCapture {
    std::uint64_t ctx;                  // +0x00 owner->+8
    std::uint32_t a;                    // +0x08
    std::uint32_t b;                    // +0x0c
    std::string text;                   // +0x10
    std::vector<VariantValue> args;     // +0x30
};
static_assert(offsetof(ArgsCapture, text) == 0x10);
static_assert(offsetof(ArgsCapture, args) == 0x30);
static_assert(sizeof(ArgsCapture) == 0x48);

// Raw view of a std::vector<uint8_t> (begin/end/capacity).
struct RawVec8 {
    std::uint8_t* begin;
    std::uint8_t* end;
    std::uint8_t* cap;
};

// boost::signals2::detail::garbage_collecting_lock<connection_body_base>
// (auto_buffer<shared_ptr<void>, store_n_objects<10>> + mutex reference).
struct SpVoid {
    void* ptr;
    void* ctrl;  // _Sp_counted_base*
};
struct GcLock {
    SpVoid storage[10];       // +0x00
    std::uint64_t capacity;   // +0xa0
    SpVoid* buffer;           // +0xa8
    std::uint64_t size;       // +0xb0
    void* mutex;              // +0xb8 connection_body_base& (lock/unlock vslots 0x18/0x20)
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, buffer) == 0xa8);
static_assert(offsetof(GcLock, size) == 0xb0);
static_assert(offsetof(GcLock, mutex) == 0xb8);

}  // namespace gt::testharness::b292
