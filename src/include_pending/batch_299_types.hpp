// batch_299_types.hpp - layouts used by batch gt-0300 (index 299),
// App::VerifyW6VariantNetwork() / OnEnterForeground() / NativeWorldView test
// harness lambdas, their std::function / boost::function managers and the
// harness globals' static destructor.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_inventory.hpp>  // gt::inventory::CxxString (owner)

namespace gt::testharness::b299 {

using gt::inventory::CxxString;

// layout: std::function<...> (GCC): _Any_data (16 bytes), _M_manager, _M_invoker.
struct StdFunction {
    std::uint8_t functor[16];  // +0x00 _Any_data
    void* manager;             // +0x10 bool(*)(_Any_data&, const _Any_data&, op)
    void* invoker;             // +0x18
};
static_assert(offsetof(StdFunction, manager) == 0x10);
static_assert(offsetof(StdFunction, invoker) == 0x18);
static_assert(sizeof(StdFunction) == 0x20);

// Element of the harness std::vector at (harness globals)+0x40, stride 0x88
// (vector growth multiplies by 0x88; destructor walks +0x88).
struct HarnessStep {
    CxxString name;        // +0x00
    CxxString detail;      // +0x20
    StdFunction action;    // +0x40
    std::int32_t value;    // +0x60
    std::uint8_t unknown_64[4];
    StdFunction check;     // +0x68
};
static_assert(offsetof(HarnessStep, detail) == 0x20);
static_assert(offsetof(HarnessStep, action) == 0x40);
static_assert(offsetof(HarnessStep, value) == 0x60);
static_assert(offsetof(HarnessStep, check) == 0x68);
static_assert(sizeof(HarnessStep) == 0x88);

// Heap-stored capture of the std::function built by 0x140451a20
// (operator new(0x28)): a std::string copy and an int.
struct StringIntCapture {
    CxxString text;        // +0x00
    std::int32_t value;    // +0x20
};
static_assert(offsetof(StringIntCapture, value) == 0x20);

// Heap-stored capture (24 bytes) of VerifyW6VariantNetwork lambdas #74/#75:
// 16 bytes copied verbatim, std::shared_ptr control block at +0x10.
struct SharedCapture24 {
    std::uint8_t head[16];  // +0x00
    void* ctrl;             // +0x10 std::_Sp_counted_base* (use_count at +8)
};
static_assert(offsetof(SharedCapture24, ctrl) == 0x10);

// boost::detail::function::function_buffer as used by get_functor_type:
// type_info pointer + const/volatile qualifier bytes.
struct BoostTypeBuffer {
    const void* type;            // +0x00
    std::uint8_t const_q;        // +0x08
    std::uint8_t volatile_q;     // +0x09
};
static_assert(offsetof(BoostTypeBuffer, const_q) == 0x08);

// boost::signals2::scoped_connection (a weak_ptr<connection_body_base>).
struct ScopedConnection {
    void* body;  // +0x00 connection_body_base*
    void* ctrl;  // +0x08 boost::detail::sp_counted_base* (use +8, weak +0xc)
};
static_assert(sizeof(ScopedConnection) == 0x10);

// 48-byte value returned through a hidden pointer by 0x140452ad0 (copied
// dwords; meaning unknown).
struct Dwords48 {
    std::uint32_t d[12];
};
static_assert(sizeof(Dwords48) == 0x30);

// Harness globals reached through the .refptr at 0x140d04af0 (runtime value
// == image 0x140ded8a0):
//   +0x20 std::vector<std::string>       event log
//   +0x40 std::vector<HarnessStep>
//   +0x68 std::string
//   +0x88 .. +0x208 ScopedConnection[24]
inline constexpr std::uint64_t kHarnessRefptr = 0x140d04af0;

}  // namespace gt::testharness::b299
