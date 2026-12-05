// Batch pr-0160: std::function<void(float)> manager for the lambda in
// NativeWorldView::KeyHolderArrow(gt::WorldState const&, gt::WorldData const&,
// gt::SpawnData&, float)::{lambda(float)#1} (locally stored, trivially copyable).
#include <cstdint>
#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace proton {

// std::_Function_base::_Base_manager<Lambda>::_M_manager(_Any_data& dest,
//     const _Any_data& src, _Manager_operation op)
// op 0 (__get_type_info): dest = &typeid(Lambda) (original typeinfo 0x140c0a828)
// op 1 (__get_functor_ptr): dest = &src (functor stored locally)
// op 2/3 (clone/destroy): nothing (trivial); always returns false (eax = 0).
std::uint64_t KeyHolderArrowLambda_M_manager(void** dest, void* src, std::int32_t op)
{
    if (op == 0) {
        *dest = GB_GP(char, 0x140c0a828);
        return 0;
    }
    if (op == 1)
        *dest = src;
    return 0;
}

} // namespace proton

GB_HOOK(0x1402690e0, proton::KeyHolderArrowLambda_M_manager)
