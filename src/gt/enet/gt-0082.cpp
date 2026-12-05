// Batch gt-0082 (index 81): std::function plumbing for small lambdas in the
// 0x140168f60..0x140169780 range.  Most functions are
// std::_Function_handler<...>::_M_manager instances for locally stored,
// trivially copyable functors (one captured pointer, or empty functors);
// the rest are the matching _M_invoke bodies.  Translated 1:1 from the
// machine code (out/cache/text.dis).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::enet {

// ---------------------------------------------------------------------------
// _M_manager(_Any_data& dest, const _Any_data& src, _Manager_operation op)
//   op 0: dest = &typeid(Functor); op 1: dest = &src;
//   op 2: copy the 8-byte functor ("3op" variants only); op 3: nothing.
// Always returns false (xor eax,eax).
// "L" typeinfo: lea of the typeinfo object; "P": typeinfo pointer loaded
// from an original data slot (.refptr-style).
// ---------------------------------------------------------------------------
#define GB82_TI_L(VA) (static_cast<const void*>(GB_GP(const char, VA)))
#define GB82_TI_P(VA) (static_cast<const void*>(GB_G(void* const, VA)))

#define GB82_MANAGER_3OP_8(NAME, TI)                                          \
    bool NAME(void** dest, void* const* src, std::int32_t op) {               \
        if (op == 0) {                                                        \
            *dest = const_cast<void*>(TI);                                    \
            return false;                                                     \
        }                                                                     \
        if (op == 1) {                                                        \
            *dest = const_cast<void**>(src);                                  \
            return false;                                                     \
        }                                                                     \
        if (op == 2) *dest = *src;                                            \
        return false;                                                         \
    }

#define GB82_MANAGER_2OP(NAME, TI)                                            \
    bool NAME(void** dest, void* const* src, std::int32_t op) {               \
        if (op == 0) {                                                        \
            *dest = const_cast<void*>(TI);                                    \
            return false;                                                     \
        }                                                                     \
        if (op == 1) *dest = const_cast<void**>(src);                         \
        return false;                                                         \
    }

GB82_MANAGER_2OP(sub_140168f60, GB82_TI_L(0x140be2c18))
GB82_MANAGER_3OP_8(sub_140168f90, GB82_TI_L(0x140be2c08))
GB82_MANAGER_3OP_8(sub_140168fe0, GB82_TI_L(0x140be2bf8))
GB82_MANAGER_3OP_8(sub_140169050, GB82_TI_L(0x140be2be8))
GB82_MANAGER_2OP(sub_1401690a0, GB82_TI_L(0x140be2bd8))
GB82_MANAGER_2OP(sub_1401690d0, GB82_TI_L(0x140be2bc8))
GB82_MANAGER_3OP_8(sub_140169100, GB82_TI_L(0x140be2bb8))
GB82_MANAGER_2OP(sub_140169140, GB82_TI_L(0x140be2ba8))
GB82_MANAGER_3OP_8(sub_140169170, GB82_TI_L(0x140be2b98))
GB82_MANAGER_3OP_8(sub_1401691c0, GB82_TI_L(0x140be2b88))
GB82_MANAGER_2OP(sub_140169200, GB82_TI_L(0x140be2b78))
GB82_MANAGER_3OP_8(sub_140169230, GB82_TI_P(0x140d074d0))
GB82_MANAGER_3OP_8(sub_140169270, GB82_TI_P(0x140d074c0))
GB82_MANAGER_3OP_8(sub_1401692b0, GB82_TI_L(0x140be2b68))
GB82_MANAGER_3OP_8(sub_140169300, GB82_TI_L(0x140be2b58))
GB82_MANAGER_3OP_8(sub_140169340, GB82_TI_L(0x140be2b48))
GB82_MANAGER_3OP_8(sub_140169380, GB82_TI_L(0x140be2b38))
GB82_MANAGER_3OP_8(sub_1401693c0, GB82_TI_L(0x140be2b28))
GB82_MANAGER_3OP_8(sub_140169400, GB82_TI_L(0x140be2b18))
GB82_MANAGER_2OP(sub_140169440, GB82_TI_L(0x140be2b08))
GB82_MANAGER_2OP(sub_140169470, GB82_TI_P(0x140d07320))
GB82_MANAGER_2OP(sub_1401694b0, GB82_TI_L(0x140be2af8))
GB82_MANAGER_2OP(sub_1401694f0, GB82_TI_L(0x140be2ae8))
GB82_MANAGER_2OP(sub_140169520, GB82_TI_L(0x140be2ad8))
GB82_MANAGER_2OP(sub_140169550, GB82_TI_L(0x140be2ac8))
GB82_MANAGER_3OP_8(sub_1401695b0, GB82_TI_L(0x140be2ab8))
GB82_MANAGER_3OP_8(sub_1401695f0, GB82_TI_L(0x140be2aa8))
GB82_MANAGER_3OP_8(sub_140169640, GB82_TI_L(0x140be2a98))
GB82_MANAGER_3OP_8(sub_140169680, GB82_TI_L(0x140be2a88))
GB82_MANAGER_3OP_8(sub_140169740, GB82_TI_L(0x140be2a78))

// ---------------------------------------------------------------------------
// _M_invoke bodies.  The functor is stored in place, so `functor` points at
// the captured pointer.
// ---------------------------------------------------------------------------

// 0x140168fd0: return *(u64*)(obj + 0x9a8).
std::uint64_t sub_140168fd0(char* const* functor) {
    return GB_FIELD(const std::uint64_t, *functor, 0x9a8);
}

// 0x140169020: forwards to the std::function stored at obj+0x650 (its
// _M_manager at +0x660, _M_invoker at +0x668) if non-empty (tail call with
// the remaining argument registers unchanged); otherwise returns obj (rax).
std::uint64_t sub_140169020(char* const* functor, void* a2, void* a3, void* a4) {
    char* obj = *functor;
    if (GB_FIELD(const std::uint64_t, obj, 0x660) != 0) {
        using Invoker = std::uint64_t (*)(void*, void*, void*, void*);
        return GB_FIELD(Invoker const, obj, 0x668)(obj + 0x650, a2, a3, a4);
    }
    return reinterpret_cast<std::uint64_t>(obj);
}

// 0x140169090: returns the 8-byte global at 0x140d04a50.
std::uint64_t sub_140169090(void* /*functor*/) { return GB_G(const std::uint64_t, 0x140d04a50); }

// 0x1401691b0: *(u8*)(obj + 0x3240) = 0.
void sub_1401691b0(char* const* functor) { GB_FIELD(std::uint8_t, *functor, 0x3240) = 0; }

// 0x1401692f0: return *(u32*)(obj + 0x1308).
std::uint32_t sub_1401692f0(char* const* functor) {
    return GB_FIELD(const std::uint32_t, *functor, 0x1308);
}

// 0x1401694a0 / 0x1401694e0: empty lambdas (bare ret).
void sub_1401694a0(void* /*functor*/) {}
void sub_1401694e0(void* /*functor*/) {}

// 0x140169580: forwards to the std::function stored at obj+0x590 (manager
// +0x5a0, invoker +0x5a8) if non-empty, else returns 0.
std::uint64_t sub_140169580(char* const* functor, void* a2, void* a3, void* a4) {
    char* obj = *functor;
    if (GB_FIELD(const std::uint64_t, obj, 0x5a0) != 0) {
        using Invoker = std::uint64_t (*)(void*, void*, void*, void*);
        return GB_FIELD(Invoker const, obj, 0x5a8)(obj + 0x590, a2, a3, a4);
    }
    return 0;
}

// 0x140169630: return (u8)obj[0x11bc] zero-extended.
std::uint32_t sub_140169630(char* const* functor) {
    return GB_FIELD(const std::uint8_t, *functor, 0x11bc);
}

// 0x1401696c0: std::set<int>-style membership test on the red-black tree
// whose header is at obj+0x1178 (root at header+8); node: left +0x10,
// right +0x18, key (int32) +0x20.  lower_bound, then
// found = (it != end && !(key < it.key)).
bool sub_1401696c0(char* const* functor, const std::int32_t* key_p) {
    char* obj = *functor;
    char* node = GB_FIELD(char* const, obj, 0x1180);
    if (node == nullptr) return false;
    char* header = obj + 0x1178;
    const std::int32_t key = *key_p;
    char* y = header;
    do {
        char* left = GB_FIELD(char* const, node, 0x10);
        char* right = GB_FIELD(char* const, node, 0x18);
        if (key > GB_FIELD(const std::int32_t, node, 0x20)) {
            node = right;
        } else {
            y = node;
            node = left;
        }
    } while (node != nullptr);
    if (header == y) return false;
    return key >= GB_FIELD(const std::int32_t, y, 0x20);
}

}  // namespace gt::enet

GB_HOOK(0x140168f60, gt::enet::sub_140168f60)
GB_HOOK(0x140168f90, gt::enet::sub_140168f90)
GB_HOOK(0x140168fd0, gt::enet::sub_140168fd0)
GB_HOOK(0x140168fe0, gt::enet::sub_140168fe0)
GB_HOOK(0x140169020, gt::enet::sub_140169020)
GB_HOOK(0x140169050, gt::enet::sub_140169050)
GB_HOOK(0x140169090, gt::enet::sub_140169090)
GB_HOOK(0x1401690a0, gt::enet::sub_1401690a0)
GB_HOOK(0x1401690d0, gt::enet::sub_1401690d0)
GB_HOOK(0x140169100, gt::enet::sub_140169100)
GB_HOOK(0x140169140, gt::enet::sub_140169140)
GB_HOOK(0x140169170, gt::enet::sub_140169170)
GB_HOOK(0x1401691b0, gt::enet::sub_1401691b0)
GB_HOOK(0x1401691c0, gt::enet::sub_1401691c0)
GB_HOOK(0x140169200, gt::enet::sub_140169200)
GB_HOOK(0x140169230, gt::enet::sub_140169230)
GB_HOOK(0x140169270, gt::enet::sub_140169270)
GB_HOOK(0x1401692b0, gt::enet::sub_1401692b0)
GB_HOOK(0x1401692f0, gt::enet::sub_1401692f0)
GB_HOOK(0x140169300, gt::enet::sub_140169300)
GB_HOOK(0x140169340, gt::enet::sub_140169340)
GB_HOOK(0x140169380, gt::enet::sub_140169380)
GB_HOOK(0x1401693c0, gt::enet::sub_1401693c0)
GB_HOOK(0x140169400, gt::enet::sub_140169400)
GB_HOOK(0x140169440, gt::enet::sub_140169440)
GB_HOOK(0x140169470, gt::enet::sub_140169470)
// 0x1401694a0: not hooked - 1-byte entry (ret) followed by the next function per build.py; cannot patch
GB_HOOK(0x1401694b0, gt::enet::sub_1401694b0)
// 0x1401694e0: not hooked - 1-byte entry (ret) followed by the next function per build.py; cannot patch
GB_HOOK(0x1401694f0, gt::enet::sub_1401694f0)
GB_HOOK(0x140169520, gt::enet::sub_140169520)
GB_HOOK(0x140169550, gt::enet::sub_140169550)
GB_HOOK(0x140169580, gt::enet::sub_140169580)
GB_HOOK(0x1401695b0, gt::enet::sub_1401695b0)
GB_HOOK(0x1401695f0, gt::enet::sub_1401695f0)
GB_HOOK(0x140169630, gt::enet::sub_140169630)
GB_HOOK(0x140169640, gt::enet::sub_140169640)
GB_HOOK(0x140169680, gt::enet::sub_140169680)
GB_HOOK(0x1401696c0, gt::enet::sub_1401696c0)
GB_HOOK(0x140169740, gt::enet::sub_140169740)
