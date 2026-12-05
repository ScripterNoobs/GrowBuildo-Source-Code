// pr-0156: std::function<> _M_manager for a locally stored, trivially
// copyable functor (libstdc++ _Function_base::_Base_manager::_M_manager).
// Proton-engine origin (caller in world/tile rendering), functor type unknown.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace proton {

// 0x140268fc0 (45 bytes)
// op 0 (__get_type_info):   *dest = typeinfo pointer loaded from the
//                           original slot at 0x140d06d60 (.refptr).
// op 1 (__get_functor_ptr): *dest = source (&_Any_data, local storage).
// op 2/3 (clone/destroy):   nothing (trivial local functor).
// Always returns false (eax = 0).
std::uint64_t sub_140268fc0_FunctionManager(void** dest, void* source, int op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d06d60);
        return 0;
    }
    if (op == 1) {
        *dest = source;
    }
    return 0;
}

}  // namespace proton

GB_HOOK(0x140268fc0, proton::sub_140268fc0_FunctionManager)
