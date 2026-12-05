// pr-0098 (batch 97): proton-sdk-engine.
//
// Two libstdc++ std::function _Base_manager<F>::_M_manager instances for
// small, locally stored, trivially copyable functors:
//   op 0 (__get_type_info)  : *dest = &typeid(F)
//   op 1 (__get_functor_ptr): *dest = &source
//   op 2 (__clone_functor)  : *dest = *source   (one pointer-sized word)
//   other (__destroy_functor): nothing
// Always returns false (eax = 0).
//
// 0x14018f380: the typeinfo address is loaded from the .refptr slot
//              0x140d07730 (mov rax,[rip+..]).
// 0x14018f3c0: the typeinfo address is 0x140be7d70 (lea).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace proton {

std::int64_t FunctionManager_14018f380(void** dest, void** source, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d07730);
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *source;
    }
    return 0;
}

std::int64_t FunctionManager_14018f3c0(void** dest, void** source, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<unsigned char*>(GB_GP(const unsigned char, 0x140be7d70));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *source;
    }
    return 0;
}

}  // namespace proton

GB_HOOK(0x14018f380, proton::FunctionManager_14018f380)
GB_HOOK(0x14018f3c0, proton::FunctionManager_14018f3c0)
