// Batch gt-0080 (work/batches.json index 79): gt-app functions at
// 0x140167eb0..0x14016870d. Translated from rebuild-asm/text/chunks/14015df90.asm
// (lines 8786-9428) / out/cache/text.dis.
//
// Mostly compiler-generated std::function helpers for small lambdas stored
// locally in _Any_data (8-byte capture, usually a pointer):
//   * _M_manager(_Any_data& dest, const _Any_data& src, _Manager_operation op)
//       op 0 __get_type_info   -> dest = &typeid(lambda) (or a pointer loaded from a slot)
//       op 1 __get_functor_ptr -> dest = &src
//       op 2 __clone_functor   -> dest = src   (only for capturing lambdas)
//       op 3 __destroy_functor -> nothing
//     always returns false.
//   * _M_invoke bodies operating on the captured object pointer (*functor).
// Plus one 48-bit LCG step (drand48 constants) on a state reached via a pointer slot.
// Captured objects are opaque here (fields by offset only).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::enet {

// 0x140167eb0: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be3058
bool manager_140167eb0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be3058);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x140167ee0: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be3048
bool manager_140167ee0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be3048);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140167f20: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be3038
bool manager_140167f20(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be3038);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140167f60: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be3028
bool manager_140167f60(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be3028);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x140167f90: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2fe8
bool manager_140167f90(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2fe8);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140167fd0: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2fd8
bool manager_140167fd0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2fd8);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168010: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be2fc8
bool manager_140168010(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2fc8);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x140168040: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be2f98
bool manager_140168040(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2f98);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x140168070: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2f88
bool manager_140168070(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2f88);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x1401680b0: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be2f78
bool manager_1401680b0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2f78);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x1401680e0: 48-bit LCG step (a=0x5deece66d, c=0xb), state at *(uint64_t**)0x140d04bc0; returns state >> 17
std::uint64_t lcg_next_1401680e0() {
    std::uint64_t* state = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t v = (*state * 0x5deece66dULL + 0xbULL) & 0xffffffffffffULL;
    *state = v;
    return v >> 17;
}

// 0x140168110: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be2f68
bool manager_140168110(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2f68);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x140168140: std::function _M_invoke; returns byte at captured_obj+0x11bc (zero-extended)
std::uint64_t invoke_140168140(void** functor) {
    return GB_FIELD(std::uint8_t, *functor, 0x11bc);
}

// 0x140168150: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2f58
bool manager_140168150(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2f58);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168190: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2f48
bool manager_140168190(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2f48);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x1401681d0: std::function _M_manager, copyable 8-byte functor; op0 -> *(void**)0x140d07380 (typeinfo via pointer slot)
bool manager_1401681d0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d07380);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168210: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be2f38
bool manager_140168210(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2f38);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x140168240: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2f28
bool manager_140168240(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2f28);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168280: std::function _M_manager, copyable 8-byte functor; op0 -> *(void**)0x140d07370 (typeinfo via pointer slot)
bool manager_140168280(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d07370);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x1401682c0: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be2f18
bool manager_1401682c0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2f18);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x1401682f0: std::function _M_invoke(functor, u32* a, u32* b, u8* c).
// layout: captured obj +0x3158 -> array of 12-byte slots {u32 a; u32 b; u8 c; u8 d; u8 e;}, 50 slots
//         obj +0x2aac u32 counter (incremented), obj +0x998 s32 (>=31 -> d=100 else 50)
// Picks a slot (first with d==0, otherwise the scan below) and fills it.
std::uint64_t invoke_1401682f0(void** functor, const std::uint32_t* pa, const std::uint32_t* pb,
                               const std::uint8_t* pc) {
    std::uint8_t* obj = static_cast<std::uint8_t*>(*functor);
    std::uint32_t a = *pa;
    std::uint32_t b = *pb;
    std::uint8_t c = *pc;
    std::uint8_t* base = GB_FIELD(std::uint8_t*, obj, 0x3158);
    GB_FIELD(std::uint32_t, obj, 0x2aac) += 1;
    std::int32_t level = GB_FIELD(std::int32_t, obj, 0x998);
    std::uint32_t i = 0;
    std::uint8_t d = base[9];
    std::uint8_t* cur = base;
    std::uint8_t* sel = base;
    std::uint8_t* best;
outer:
    if (d == 0) goto done;
    best = base + static_cast<std::uint64_t>(i) * 12;
    i += 1;
    if (i == 50) goto done;
inner:
    cur += 12;
    d = cur[9];
    sel = cur;
    if (d < best[9]) goto outer;
    i += 1;
    sel = best;
    if (i != 50) goto inner;
done:
    std::uint32_t r = 50;
    sel[8] = c;
    if (level >= 31) r = 100;
    sel[10] = 0;
    std::uint64_t ab = static_cast<std::uint64_t>(a) | (static_cast<std::uint64_t>(b) << 32);
    std::memcpy(sel, &ab, 8);
    sel[9] = static_cast<std::uint8_t>(r);
    return r;
}

// 0x140168390: std::function _M_manager, copyable 8-byte functor; op0 -> *(void**)0x140d07360 (typeinfo via pointer slot)
bool manager_140168390(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d07360);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x1401683d0: std::function _M_invoke(functor, T** arg); functor unused.
// layout: T +0x14 u16, +0x1a u16 flags (|= 4), +0xf2 u16 = flags + (+0x14) + *(u16*)*(void**)0x140d055c0
void* invoke_1401683d0(void** /*functor*/, void** arg) {
    std::uint8_t* p = static_cast<std::uint8_t*>(*arg);
    if (p != nullptr) {
        std::uint32_t flags = static_cast<std::uint32_t>(GB_FIELD(std::uint16_t, p, 0x1a)) | 4u;
        std::uint16_t g = *GB_G(std::uint16_t*, 0x140d055c0);
        std::uint16_t s = static_cast<std::uint16_t>(g + GB_FIELD(std::uint16_t, p, 0x14));
        std::uint16_t sum = static_cast<std::uint16_t>(s + flags);
        GB_FIELD(std::uint16_t, p, 0x1a) = static_cast<std::uint16_t>(flags);
        GB_FIELD(std::uint16_t, p, 0xf2) = sum;
    }
    return p;
}

// 0x140168400: std::function _M_manager, empty functor; op0 -> *(void**)0x140d07340 (typeinfo via pointer slot)
bool manager_140168400(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d07340);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x140168430: std::function _M_manager, copyable 8-byte functor; op0 -> *(void**)0x140d07350 (typeinfo via pointer slot)
bool manager_140168430(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d07350);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168470: std::function _M_invoke; returns captured_obj + 0x1030
void* invoke_140168470(void** functor) {
    return static_cast<std::uint8_t*>(*functor) + 0x1030;
}

// 0x140168480: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2f08
bool manager_140168480(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2f08);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x1401684c0: std::function _M_invoke; returns captured_obj + 0xf80
void* invoke_1401684c0(void** functor) {
    return static_cast<std::uint8_t*>(*functor) + 0xf80;
}

// 0x1401684d0: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2ef8
bool manager_1401684d0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2ef8);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168510: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2ee8
bool manager_140168510(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2ee8);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168550: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2ed8
bool manager_140168550(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2ed8);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168590: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be2ec8
bool manager_140168590(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2ec8);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x1401685c0: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be2eb8
bool manager_1401685c0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2eb8);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x1401685f0: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be2ea8
bool manager_1401685f0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2ea8);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x140168620: std::function _M_invoke(functor, const bool* v); captured_obj+0x3240 = (*v != 0); rax = captured obj
void* invoke_140168620(void** functor, const std::uint8_t* v) {
    void* obj = *functor;
    GB_FIELD(std::uint8_t, obj, 0x3240) = (*v != 0);
    return obj;
}

// 0x140168630: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2e98
bool manager_140168630(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2e98);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168670: std::function _M_invoke; returns byte at captured_obj+0x11bc (zero-extended)
std::uint64_t invoke_140168670(void** functor) {
    return GB_FIELD(std::uint8_t, *functor, 0x11bc);
}

// 0x140168680: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2e88
bool manager_140168680(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2e88);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x1401686c0: std::function _M_invoke; returns the captured pointer
void* invoke_1401686c0(void** functor) {
    return *functor;
}

// 0x1401686d0: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2e78
bool manager_1401686d0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2e78);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

}  // namespace gt::enet

GB_HOOK(0x140167eb0, gt::enet::manager_140167eb0)
GB_HOOK(0x140167ee0, gt::enet::manager_140167ee0)
GB_HOOK(0x140167f20, gt::enet::manager_140167f20)
GB_HOOK(0x140167f60, gt::enet::manager_140167f60)
GB_HOOK(0x140167f90, gt::enet::manager_140167f90)
GB_HOOK(0x140167fd0, gt::enet::manager_140167fd0)
GB_HOOK(0x140168010, gt::enet::manager_140168010)
GB_HOOK(0x140168040, gt::enet::manager_140168040)
GB_HOOK(0x140168070, gt::enet::manager_140168070)
GB_HOOK(0x1401680b0, gt::enet::manager_1401680b0)
GB_HOOK(0x1401680e0, gt::enet::lcg_next_1401680e0)
GB_HOOK(0x140168110, gt::enet::manager_140168110)
GB_HOOK(0x140168140, gt::enet::invoke_140168140)
GB_HOOK(0x140168150, gt::enet::manager_140168150)
GB_HOOK(0x140168190, gt::enet::manager_140168190)
GB_HOOK(0x1401681d0, gt::enet::manager_1401681d0)
GB_HOOK(0x140168210, gt::enet::manager_140168210)
GB_HOOK(0x140168240, gt::enet::manager_140168240)
GB_HOOK(0x140168280, gt::enet::manager_140168280)
GB_HOOK(0x1401682c0, gt::enet::manager_1401682c0)
GB_HOOK(0x1401682f0, gt::enet::invoke_1401682f0)
GB_HOOK(0x140168390, gt::enet::manager_140168390)
GB_HOOK(0x1401683d0, gt::enet::invoke_1401683d0)
GB_HOOK(0x140168400, gt::enet::manager_140168400)
GB_HOOK(0x140168430, gt::enet::manager_140168430)
GB_HOOK(0x140168470, gt::enet::invoke_140168470)
GB_HOOK(0x140168480, gt::enet::manager_140168480)
GB_HOOK(0x1401684c0, gt::enet::invoke_1401684c0)
GB_HOOK(0x1401684d0, gt::enet::manager_1401684d0)
GB_HOOK(0x140168510, gt::enet::manager_140168510)
GB_HOOK(0x140168550, gt::enet::manager_140168550)
GB_HOOK(0x140168590, gt::enet::manager_140168590)
GB_HOOK(0x1401685c0, gt::enet::manager_1401685c0)
GB_HOOK(0x1401685f0, gt::enet::manager_1401685f0)
GB_HOOK(0x140168620, gt::enet::invoke_140168620)
GB_HOOK(0x140168630, gt::enet::manager_140168630)
GB_HOOK(0x140168670, gt::enet::invoke_140168670)
GB_HOOK(0x140168680, gt::enet::manager_140168680)
GB_HOOK(0x1401686c0, gt::enet::invoke_1401686c0)
GB_HOOK(0x1401686d0, gt::enet::manager_1401686d0)
