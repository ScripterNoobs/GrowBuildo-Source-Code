// Batch gt-0081 (work/batches.json index 80): gt-app functions at
// 0x140168710..0x140168f5d. Translated from rebuild-asm/text/chunks/14015df90.asm
// (lines 9429-10066).
//
// The batch is a run of compiler-generated std::function helpers for small
// lambdas stored locally in _Any_data (8-byte capture, usually a pointer):
//   * _M_manager(_Any_data& dest, const _Any_data& src, _Manager_operation op)
//       op 0 __get_type_info   -> dest = &typeid(lambda)
//       op 1 __get_functor_ptr -> dest = &src
//       op 2 __clone_functor   -> dest = src   (only for capturing lambdas)
//       op 3 __destroy_functor -> nothing
//     always returns false.
//   * _M_invoke bodies (captured object pointer in *functor) that return a
//     constant, a field of the captured object, or call a nested std::function.
// The captured object is opaque here (fields by offset only).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::enet {

// 0x140168710: std::function _M_manager, copyable 8-byte functor; op0 -> *(void**)0x140d07550 (typeinfo via pointer slot)
bool manager_140168710(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d07550);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168760: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be2e68
bool manager_140168760(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2e68);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x140168790: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2e58
bool manager_140168790(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2e58);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x1401687d0: std::function _M_manager, copyable 8-byte functor; op0 -> *(void**)0x140d07540 (typeinfo via pointer slot)
bool manager_1401687d0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d07540);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168860: std::function _M_manager, copyable 8-byte functor; op0 -> *(void**)0x140d07330 (typeinfo via pointer slot)
bool manager_140168860(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d07330);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x1401688a0: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be2e48
bool manager_1401688a0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2e48);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x1401688d0: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2e38
bool manager_1401688d0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2e38);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168910: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2e28
bool manager_140168910(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2e28);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168950: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be2e18
bool manager_140168950(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2e18);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x140168980: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be2e08
bool manager_140168980(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2e08);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x1401689b0: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be2df8
bool manager_1401689b0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2df8);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x1401689e0: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2de8
bool manager_1401689e0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2de8);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168a20: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2dd8
bool manager_140168a20(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2dd8);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168a90: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2dc8
bool manager_140168a90(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2dc8);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168ad0: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2db8
bool manager_140168ad0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2db8);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168b20: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2da8
bool manager_140168b20(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2da8);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168b60: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2d98
bool manager_140168b60(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2d98);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168ba0: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be2d88
bool manager_140168ba0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2d88);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x140168bd0: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2d78
bool manager_140168bd0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2d78);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168c10: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2d68
bool manager_140168c10(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2d68);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168c50: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be2d58
bool manager_140168c50(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2d58);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x140168c90: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2d48
bool manager_140168c90(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2d48);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168cd0: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2d38
bool manager_140168cd0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2d38);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168d10: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be2d28
bool manager_140168d10(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2d28);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x140168d50: std::function _M_manager, empty functor; op0 -> &typeinfo 0x140be2d18
bool manager_140168d50(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2d18);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    return false;
}

// 0x140168d90: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2d08
bool manager_140168d90(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2d08);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168dd0: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2c78
bool manager_140168dd0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2c78);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168e10: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2c68
bool manager_140168e10(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2c68);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168e50: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2c58
bool manager_140168e50(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2c58);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168e90: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2c48
bool manager_140168e90(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2c48);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168ed0: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2c38
bool manager_140168ed0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2c38);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168f20: std::function _M_manager, copyable 8-byte functor; op0 -> &typeinfo 0x140be2c28
bool manager_140168f20(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be2c28);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// 0x140168750: _M_invoke of a lambda returning the constant 1 (mov eax,1)
std::uint32_t invoke_140168750() { return 1; }

// 0x140168810: _M_invoke(functor, const int& key). Captured object at *functor:
//   +0x11bc u8 enabled flag, +0x1120 std::list sentinel; node +0x20 = int key,
//   returns node + 0x10 (the node's value) or nullptr.
void* invoke_140168810(void** functor, const std::int32_t* key) {
    char* obj = static_cast<char*>(*functor);
    if (*reinterpret_cast<std::uint8_t*>(obj + 0x11bc) == 0) return nullptr;
    char* head = obj + 0x1120;
    char* node = *reinterpret_cast<char**>(head);
    if (head == node) return nullptr;
    std::int32_t k = *key;
    while (k != *reinterpret_cast<std::int32_t*>(node + 0x20)) {
        node = *reinterpret_cast<char**>(node);
        if (head == node) return nullptr;
    }
    return node + 0x10;
}

// 0x140168a60: _M_invoke: calls the std::function<bool()> stored in the captured
// object at +0x5b0 (manager +0x5c0, invoker +0x5c8) if it is non-empty; else 0.
std::uint32_t invoke_140168a60(void** functor) {
    char* obj = static_cast<char*>(*functor);
    std::uint32_t r = 0;
    if (*reinterpret_cast<void**>(obj + 0x5c0) != nullptr) {
        auto inv = *reinterpret_cast<bool (**)(void*)>(obj + 0x5c8);
        r = static_cast<std::uint8_t>(inv(obj + 0x5b0));
    }
    return r;
}

// 0x140168b10 / 0x140168c80: _M_invoke returning the captured pointer itself.
void* invoke_140168b10(void** functor) { return *functor; }
void* invoke_140168c80(void** functor) { return *functor; }

// 0x140168d40: _M_invoke of a lambda returning the constant 1.
std::uint32_t invoke_140168d40() { return 1; }

// 0x140168d80: _M_invoke returning the u8 at captured object +0x32a6 (zero-extended).
std::uint32_t invoke_140168d80(void** functor) {
    return *reinterpret_cast<std::uint8_t*>(static_cast<char*>(*functor) + 0x32a6);
}

// 0x140168f10: _M_invoke returning the qword at captured object +0xf48.
void* invoke_140168f10(void** functor) {
    return *reinterpret_cast<void**>(static_cast<char*>(*functor) + 0xf48);
}

}  // namespace gt::enet

GB_HOOK(0x140168710, gt::enet::manager_140168710)
GB_HOOK(0x140168760, gt::enet::manager_140168760)
GB_HOOK(0x140168790, gt::enet::manager_140168790)
GB_HOOK(0x1401687d0, gt::enet::manager_1401687d0)
GB_HOOK(0x140168860, gt::enet::manager_140168860)
GB_HOOK(0x1401688a0, gt::enet::manager_1401688a0)
GB_HOOK(0x1401688d0, gt::enet::manager_1401688d0)
GB_HOOK(0x140168910, gt::enet::manager_140168910)
GB_HOOK(0x140168950, gt::enet::manager_140168950)
GB_HOOK(0x140168980, gt::enet::manager_140168980)
GB_HOOK(0x1401689b0, gt::enet::manager_1401689b0)
GB_HOOK(0x1401689e0, gt::enet::manager_1401689e0)
GB_HOOK(0x140168a20, gt::enet::manager_140168a20)
GB_HOOK(0x140168a90, gt::enet::manager_140168a90)
GB_HOOK(0x140168ad0, gt::enet::manager_140168ad0)
GB_HOOK(0x140168b20, gt::enet::manager_140168b20)
GB_HOOK(0x140168b60, gt::enet::manager_140168b60)
GB_HOOK(0x140168ba0, gt::enet::manager_140168ba0)
GB_HOOK(0x140168bd0, gt::enet::manager_140168bd0)
GB_HOOK(0x140168c10, gt::enet::manager_140168c10)
GB_HOOK(0x140168c50, gt::enet::manager_140168c50)
GB_HOOK(0x140168c90, gt::enet::manager_140168c90)
GB_HOOK(0x140168cd0, gt::enet::manager_140168cd0)
GB_HOOK(0x140168d10, gt::enet::manager_140168d10)
GB_HOOK(0x140168d50, gt::enet::manager_140168d50)
GB_HOOK(0x140168d90, gt::enet::manager_140168d90)
GB_HOOK(0x140168dd0, gt::enet::manager_140168dd0)
GB_HOOK(0x140168e10, gt::enet::manager_140168e10)
GB_HOOK(0x140168e50, gt::enet::manager_140168e50)
GB_HOOK(0x140168e90, gt::enet::manager_140168e90)
GB_HOOK(0x140168ed0, gt::enet::manager_140168ed0)
GB_HOOK(0x140168f20, gt::enet::manager_140168f20)
GB_HOOK(0x140168750, gt::enet::invoke_140168750)
GB_HOOK(0x140168810, gt::enet::invoke_140168810)
GB_HOOK(0x140168a60, gt::enet::invoke_140168a60)
GB_HOOK(0x140168b10, gt::enet::invoke_140168b10)
GB_HOOK(0x140168c80, gt::enet::invoke_140168c80)
GB_HOOK(0x140168d40, gt::enet::invoke_140168d40)
GB_HOOK(0x140168d80, gt::enet::invoke_140168d80)
GB_HOOK(0x140168f10, gt::enet::invoke_140168f10)
