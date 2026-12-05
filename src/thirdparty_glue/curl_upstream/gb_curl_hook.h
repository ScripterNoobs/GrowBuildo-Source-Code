/* gb_curl_hook.h - C equivalent of GB_HOOK (include/gb/hook.hpp) for the curl
 * swap.  GB_HOOK is C++-only and needs the function's declaration; most curl
 * functions that the original image contains out of line are `static`, so
 * the hook record must be emitted inside the C translation unit that defines
 * them.  The record is byte-for-byte the gb::HookRec that build.py reads
 * (32 bytes: orig_va, ret_kind, magic 'GBHK', impl, reserved) and its symbol
 * is gb_hook_<va> with external linkage, exactly as GB_HOOK names it, so a
 * second hook for the same VA is still a link-time duplicate.
 *
 * KIND is the return kind of GB_HOOK: 0 void, 1 rax (integers, pointers,
 * enums, structs incl. hidden-pointer returns), 2 xmm0.  It is generated
 * from the GCC -aux-info prototype of each function (no curl function in
 * the swapped set returns float/double).
 *
 * Taking the address of a static function keeps an out-of-line copy with
 * the standard Microsoft x64 ABI, the ABI the original non-clone function
 * has at its VA (GCC only changes signatures in .isra/.constprop/.part
 * clones, which are not hooked; curl-SWAP.md section 3). */
#ifndef GB_CURL_HOOK_H
#define GB_CURL_HOOK_H

struct gb_curl_hookrec {
    unsigned long long orig_va;
    unsigned int ret_kind;
    unsigned int magic;
    const void *impl;
    unsigned long long reserved;
};
_Static_assert(sizeof(struct gb_curl_hookrec) == 32, "layout of gb::HookRec (include/gb/hook.hpp)");

#define GB_CURL_HOOK(VA, FN, KIND)                                              \
    __attribute__((used, section(".gbhook"), aligned(32)))                      \
    const struct gb_curl_hookrec gb_hook_##VA = {                               \
        VA##ull, (KIND), 0x4b484247u, (const void *)&FN, 0};                    \
    _Static_assert((VA##ull) >= 0x140001000ull && (VA##ull) < 0x140b9b000ull,   \
                   "GB_CURL_HOOK: VA outside original .text");

#endif
