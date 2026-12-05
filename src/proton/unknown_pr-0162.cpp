// Batch pr-0162 (index 161): std::function<>::_M_manager instances for
// locally stored, trivially copyable functors (std::_Function_base::
// _Base_manager<Functor>::_M_manager). Signature:
//   bool _M_manager(_Any_data& dest, const _Any_data& source, _Manager_operation op)
// op: 0 = __get_type_info, 1 = __get_functor_ptr, 2 = __clone_functor,
//     3 = __destroy_functor. The original always returns false (eax = 0).
// Functors (from typeinfo addresses):
//   0x140269120 NativeWorldView::KeyHolderArrow(...)::{lambda(float)#2} (empty)
//   0x140269150 NativeWorldView::KeyHolderArrow(...)::{lambda()#4} (8-byte capture)
//   0x140269190 functor whose typeinfo is reached through pointer slot 0x140d06d50
//   0x1402691c0 NativeWorldView::IdentityContext()::{lambda()#1} (empty)
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace proton {

// 0x140269120: empty functor manager; typeinfo at 0x140c0a818.
std::uint32_t FunctionManager_KeyHolderArrow_Lambda2(void** dest, void* source, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(std::uint8_t, 0x140c0a818);
        return 0;
    }
    if (op == 1) *dest = source;
    return 0;
}

// 0x140269150: 8-byte trivially copyable functor; clone copies the qword.
std::uint32_t FunctionManager_KeyHolderArrow_Lambda4(void** dest, void** source, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(std::uint8_t, 0x140c0a808);
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *source;
    }
    return 0;
}

// 0x140269190: empty functor manager; typeinfo pointer loaded from 0x140d06d50.
std::uint32_t FunctionManager_140269190(void** dest, void* source, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d06d50);
        return 0;
    }
    if (op == 1) *dest = source;
    return 0;
}

// 0x1402691c0: empty functor manager; typeinfo at 0x140c0a7f8.
std::uint32_t FunctionManager_IdentityContext_Lambda1(void** dest, void* source, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(std::uint8_t, 0x140c0a7f8);
        return 0;
    }
    if (op == 1) *dest = source;
    return 0;
}

}  // namespace proton

GB_HOOK(0x140269120, proton::FunctionManager_KeyHolderArrow_Lambda2)
GB_HOOK(0x140269150, proton::FunctionManager_KeyHolderArrow_Lambda4)
GB_HOOK(0x140269190, proton::FunctionManager_140269190)
GB_HOOK(0x1402691c0, proton::FunctionManager_IdentityContext_Lambda1)
