// pr-0100 (batch 99): proton-sdk-engine.
//
// libstdc++ std::function _Base_manager<F>::_M_manager instance for a small,
// locally stored, trivially copyable functor:
//   op 0 (__get_type_info)  : *dest = &typeid(F)  (lea 0x140be7d50)
//   op 1 (__get_functor_ptr): *dest = &source
//   op 2 (__clone_functor)  : *dest = *source   (one pointer-sized word)
//   other (__destroy_functor): nothing
// Always returns false (xor eax,eax).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace proton {

std::int64_t FunctionManager_14018f460(void** dest, void** source, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<unsigned char*>(GB_GP(const unsigned char, 0x140be7d50));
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

GB_HOOK(0x14018f460, proton::FunctionManager_14018f460)
