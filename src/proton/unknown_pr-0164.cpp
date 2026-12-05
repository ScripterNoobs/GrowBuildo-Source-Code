// pr-0164 (batch 163): std::function<> _M_manager instances for small,
// locally stored functors (libstdc++ _Function_base::_Base_manager<F>::
// _M_manager(_Any_data& dest, const _Any_data& src, _Manager_operation op)).
//   op 0 (__get_type_info)   -> dest = &typeid(F)
//   op 1 (__get_functor_ptr) -> dest = &src (functor stored in place)
//   op 2 (__clone_functor)   -> copies the 8-byte functor (only 0x140269280;
//                               the other two are empty lambdas, nothing to copy)
//   op 3 (__destroy_functor) -> nothing
// All paths return false (xor eax,eax).
//
// 0x140269220: F = NativeWorldView::IdentityContext()::{lambda(unsigned long long, std::string const&)#1}
//              typeinfo at 0x140c0a7d8
// 0x140269250: F = NativeWorldView::IdentityContext()::{lambda()#2}
//              typeinfo at 0x140c0a7c8
// 0x140269280: typeinfo pointer loaded from the .refptr slot 0x140d06dd0;
//              8-byte trivially copyable functor.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace proton {

// 0x140269220 (45 bytes)
std::uint64_t IdentityContext_Lambda1_Manager(void** dest, void* src, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const std::uint8_t, 0x140c0a7d8)));
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

// 0x140269250 (45 bytes)
std::uint64_t IdentityContext_Lambda2_Manager(void** dest, void* src, int op) {
    if (op == 0) {
        *dest = const_cast<void*>(static_cast<const void*>(GB_GP(const std::uint8_t, 0x140c0a7c8)));
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

// 0x140269280 (61 bytes)
std::uint64_t sub_140269280(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d06dd0);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

}  // namespace proton

GB_HOOK(0x140269220, proton::IdentityContext_Lambda1_Manager)
GB_HOOK(0x140269250, proton::IdentityContext_Lambda2_Manager)
GB_HOOK(0x140269280, proton::sub_140269280)
