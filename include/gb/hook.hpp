// gb/hook.hpp - declare that a C++ function replaces an original function.
//
//   #include <gb/hook.hpp>
//   namespace gt::pilot {
//   int ItemCountClamp(int v) { ... }          // faithful translation
//   }
//   GB_HOOK(0x140123450, gt::pilot::ItemCountClamp)
//
// GB_HOOK emits a 32-byte record into section .gbhook.  build.py reads the
// records from the object files, generates an ABI-preserving trampoline per
// record and patches `jmp rel32 -> trampoline` over the original entry.
// The original function stays callable as `sub_<va>` (see gb/orig.hpp): such a
// call enters the original entry and therefore reaches the replacement
// whenever the hook is active, and the original code when it is disabled in
// work/disabled_hooks.txt.
//
// The trampoline restores every volatile register except the return
// register(s), because the original image was built with LTO and -fipa-ra,
// so original callers may keep values in volatile registers that the
// original callee did not clobber.  The return kind is derived from the
// function type: void -> nothing returned, floating/vector -> xmm0, anything
// else -> rax.  Up to 16 stack-passed arguments are forwarded.
#pragma once
#include <cstdint>
#include <type_traits>

namespace gb {

enum RetKind : std::uint32_t { kRetVoid = 0, kRetInt = 1, kRetFloat = 2 };

// 32 bytes, 32-aligned: GCC raises the alignment of 24..31-byte globals, so
// the record is padded explicitly and build.py reads it at fixed stride.
struct alignas(32) HookRec {
    std::uint64_t orig_va;
    std::uint32_t ret_kind;
    std::uint32_t magic;  // 'GBHK'
    const void* impl;
    std::uint64_t reserved;
};
static_assert(sizeof(HookRec) == 32, "HookRec layout is read by build.py");

template <class R>
constexpr std::uint32_t ret_kind_of() {
    if constexpr (std::is_void_v<R>) return kRetVoid;
    else if constexpr (std::is_floating_point_v<R>) return kRetFloat;
    else return kRetInt;  // integers, pointers, enums, bool, structs (rax or hidden pointer)
    // __m128 / vector returns (xmm0) are not expected in gt code: use GB_HOOK_KIND(.., 2).
}

template <class F> struct FnTraits;
template <class R, class... A> struct FnTraits<R (*)(A...)> { using Ret = R; };
template <class R, class... A> struct FnTraits<R (*)(A..., ...)> { using Ret = R; };
template <class R, class... A> struct FnTraits<R (*)(A...) noexcept> { using Ret = R; };
template <class R, class... A> struct FnTraits<R (*)(A..., ...) noexcept> { using Ret = R; };

template <class F>
constexpr std::uint32_t hook_kind(F) { return ret_kind_of<typename FnTraits<F>::Ret>(); }

}  // namespace gb

#define GB_HOOK_MAGIC 0x4b484247u

// GB_HOOK(0x1401234560, qualified::function)  -- place at namespace scope,
// after the definition.  The record symbol is gb_hook_<va> (C linkage), so a
// second hook for the same VA is a link-time "multiple definition" error.
#define GB_HOOK(VA, FN)                                                          \
    extern "C" __attribute__((used, section(".gbhook")))                         \
    const ::gb::HookRec gb_hook_##VA = {                                          \
        (VA##ull), ::gb::hook_kind(&FN), GB_HOOK_MAGIC,                           \
        reinterpret_cast<const void*>(&FN)};                                      \
    static_assert((VA##ull) >= 0x140001000ull && (VA##ull) < 0x140b9b000ull,       \
                  "GB_HOOK: VA outside original .text");

// Explicit return-kind override for the rare function whose C++ return type
// does not match the register the original returns in (e.g. a function that
// leaves a meaningful value in rax but is declared void).  KIND: 0,1,2.
#define GB_HOOK_KIND(VA, FN, KIND)                                               \
    extern "C" __attribute__((used, section(".gbhook")))                         \
    const ::gb::HookRec gb_hook_##VA = {                                          \
        (VA##ull), (KIND), GB_HOOK_MAGIC, reinterpret_cast<const void*>(&FN), 0};
