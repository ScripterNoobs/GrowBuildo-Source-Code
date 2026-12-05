// gt-0414 (ENet / packet handling, weak): 0x140693650.
// Inlined move constructor of a record holding four std::string members
// (+0x00, +0x20, +0x58, +0x78) and a trivially copied 0x18-byte block at
// +0x40. dst in rcx, src in rdx; rax = src on return (mov rax,rdx at entry,
// never overwritten).
// Each string move is the libstdc++ basic_string(basic_string&&) inline body:
// heap pointer stolen, or the local buffer copied with length = (u32)(n + 1)
// (the binary's size-class copy sequence copies exactly that many bytes),
// then the source is reset to an empty local string.
// Layouts: ../../include_pending/batch_413_types.hpp.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_413_types.hpp"

namespace gt::enet {

using b413::Str;
using b413::Rec413;

namespace {

// Byte copy of exactly `count` bytes (no library call: the original copies
// inline with overlapping block moves of the same total extent).
inline void CopyBytes413(char* dst, const char* src, std::uint32_t count) {
    for (std::uint32_t i = 0; i < count; ++i) {
        dst[i] = src[i];
    }
}

inline void MoveStr413(Str* dst, Str* src) {
    dst->p = dst->buf;
    if (src->p != src->buf) {
        dst->p = src->p;
        dst->cap = src->cap;
    } else {
        std::uint32_t count = static_cast<std::uint32_t>(src->n) + 1u;
        CopyBytes413(dst->buf, src->buf, count);
    }
    dst->n = src->n;
    src->p = src->buf;
    src->buf[0] = 0;
    src->n = 0;
}

}  // namespace

// 0x140693650
Rec413* Rec413_MoveConstruct(Rec413* dst, Rec413* src) {
    MoveStr413(&dst->s_00, &src->s_00);
    MoveStr413(&dst->s_20, &src->s_20);
    for (int i = 0; i < 16; ++i) dst->raw_40[i] = src->raw_40[i];
    dst->value_50 = src->value_50;
    MoveStr413(&dst->s_58, &src->s_58);
    MoveStr413(&dst->s_78, &src->s_78);
    return src;
}

}  // namespace gt::enet

GB_HOOK(0x140693650, gt::enet::Rec413_MoveConstruct)
