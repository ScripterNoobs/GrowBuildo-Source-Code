// pr-0158: std::function<> _M_manager for the locally stored, trivially
// copyable lambda in NativeWorldView::KeyHolderArrow(gt::WorldState const&,
// gt::WorldData const&, gt::SpawnData&, float)::{lambda(std::array<float,2>,
// std::array<float,2>)#1} (libstdc++ _Function_base::_Base_manager::_M_manager).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace proton {

// 0x1402690a0 (45 bytes)
// op 0 (__get_type_info):   *dest = &typeinfo (lea of original 0x140c0a838).
// op 1 (__get_functor_ptr): *dest = source (&_Any_data, local storage).
// op 2/3 (clone/destroy):   nothing (trivial local functor).
// Always returns false (eax = 0).
std::uint64_t KeyHolderArrowLambda_FunctionManager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c0a838));
        return 0;
    }
    if (op == 1) {
        *dest = source;
    }
    return 0;
}

}  // namespace proton

GB_HOOK(0x1402690a0, proton::KeyHolderArrowLambda_FunctionManager)
