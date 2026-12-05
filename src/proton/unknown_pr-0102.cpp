// Batch pr-0102 (index 101): four libstdc++ std::function _M_manager
// instantiations for empty (locally stored, trivially copyable) functors.
// _Manager_operation: 0 = __get_type_info, 1 = __get_functor_ptr,
// 2 = __clone_functor, 3 = __destroy_functor (no-op). All return false
// (the original does `xor eax,eax`, so the full rax is zero).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace proton {

namespace {
// Shared body; the typeinfo object address differs per instantiation.
inline std::uint64_t FunctorManager(void** dest, void** source, int op,
                                    const void* type_info) {
    if (op == 0) {
        *dest = const_cast<void*>(type_info);
    } else if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *source;
    }
    return 0;
}
}  // namespace

// 0x14018f4c0: typeinfo at 0x140be7d40
std::uint64_t sub_14018f4c0(void** dest, void** source, int op) {
    return FunctorManager(dest, source, op, GB_GP(const std::uint8_t, 0x140be7d40));
}

// 0x14018f500: typeinfo at 0x140be7d30
std::uint64_t sub_14018f500(void** dest, void** source, int op) {
    return FunctorManager(dest, source, op, GB_GP(const std::uint8_t, 0x140be7d30));
}

// 0x14018f540: typeinfo at 0x140be7d20
std::uint64_t sub_14018f540(void** dest, void** source, int op) {
    return FunctorManager(dest, source, op, GB_GP(const std::uint8_t, 0x140be7d20));
}

// 0x14018f580: typeinfo at 0x140be7d10
std::uint64_t sub_14018f580(void** dest, void** source, int op) {
    return FunctorManager(dest, source, op, GB_GP(const std::uint8_t, 0x140be7d10));
}

}  // namespace proton

GB_HOOK(0x14018f4c0, proton::sub_14018f4c0)
GB_HOOK(0x14018f500, proton::sub_14018f500)
GB_HOOK(0x14018f540, proton::sub_14018f540)
GB_HOOK(0x14018f580, proton::sub_14018f580)
