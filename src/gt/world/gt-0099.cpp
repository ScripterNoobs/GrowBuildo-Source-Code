// Batch gt-0099 (index 98): two std::function helpers (locally stored functor
// of pointer size) translated from text/chunks/14018d670.asm.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {

// 0x14018f400 (61 bytes): std::_Function_base::_Base_manager<F>::_M_manager
// for an 8-byte locally stored functor.
//   op 0 (__get_type_info)   -> *dest = &typeinfo (original data 0x140be7d60)
//   op 1 (__get_functor_ptr) -> *dest = src
//   op 2 (__clone_functor)   -> *dest = *src
//   op 3 (__destroy_functor) -> nothing
// Always returns 0 (xor eax,eax).
std::uint64_t sub_14018f400(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140be7d60));
        return 0;
    }
    if (op == 1) {
        *dest = static_cast<void*>(src);
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// 0x14018f440 (27 bytes): std::_Function_handler<...>::_M_invoke for a functor
// holding a pointer to an object with an embedded std::function at +0x28
// (_M_manager at +0x38, _M_invoker at +0x40). If that std::function is
// non-empty, tail-calls its invoker with &obj->+0x28 and forwards rax;
// otherwise returns 0.
std::uint64_t sub_14018f440(void** any_data) {
    char* obj = static_cast<char*>(*any_data);
    if (*reinterpret_cast<void**>(obj + 0x38) == nullptr) return 0;
    using Invoker = std::uint64_t (*)(void*);
    Invoker inv = *reinterpret_cast<Invoker*>(obj + 0x40);
    return inv(obj + 0x28);
}

}  // namespace gt::world

GB_HOOK(0x14018f400, gt::world::sub_14018f400)
GB_HOOK(0x14018f440, gt::world::sub_14018f440)
