// Batch gt-0103 (index 102): std::function helpers emitted for lambdas in the
// world/tile rendering code.
//
// * 0x14018f5c0 / 0x14018f620 are std::function _M_invoker thunks for lambdas
//   that capture one pointer and forward to a std::function member of the
//   captured object (at +0x28 resp. +0x48).  libstdc++ std::function layout:
//   _Any_data[16], _M_manager at +0x10, _M_invoker at +0x18.
// * The remaining seven are _Function_base::_Base_manager<Lambda>::_M_manager
//   for locally stored, trivially copyable 8-byte functors:
//     op 0 (__get_type_info)   -> *dest = &typeid(Lambda)
//     op 1 (__get_functor_ptr) -> *dest = &src (functor stored in place)
//     op 2 (__clone_functor)   -> copy the 8-byte functor
//     op 3 (__destroy_functor) -> nothing
//   always returning false (xor eax,eax).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {

namespace {

// Minimal view of a libstdc++ std::function<R()> object (32 bytes).
struct StdFunctionView {
    std::uint8_t any_data[0x10];
    void* manager;                                   // +0x10
    std::uint64_t (*invoker)(const void* any_data);  // +0x18
};

// Common body of the in-place functor managers. `type_info` is the value the
// original stores for op 0.
inline std::uint64_t LocalFunctorManager(void** dest, void** src, int op,
                                         void* type_info) {
    if (op != 0) {
        if (op == 1) {
            *dest = src;
        } else if (op == 2) {
            *dest = *src;
        }
        return 0;
    }
    *dest = type_info;
    return 0;
}

}  // namespace

// 0x14018f5c0: invoke the std::function at captured_object+0x28 if non-empty,
// otherwise return 0 (tail call keeps the callee's rax).
std::uint64_t sub_14018f5c0(void** any_data) {
    auto* obj = static_cast<std::uint8_t*>(*any_data);
    auto* fn = reinterpret_cast<StdFunctionView*>(obj + 0x28);
    if (fn->manager != nullptr) return fn->invoker(fn);
    return 0;
}

// 0x14018f620: same for the std::function at +0x48; when empty the original
// returns with rax still holding the captured pointer.
std::uint64_t sub_14018f620(void** any_data) {
    auto* obj = static_cast<std::uint8_t*>(*any_data);
    auto* fn = reinterpret_cast<StdFunctionView*>(obj + 0x48);
    if (fn->manager != nullptr) return fn->invoker(fn);
    return reinterpret_cast<std::uint64_t>(obj);
}

// 0x14018f5e0: manager, typeinfo at 0x140be7d00.
std::uint64_t sub_14018f5e0(void** dest, void** src, int op) {
    return LocalFunctorManager(dest, src, op, GB_GP(char, 0x140be7d00));
}

// 0x14018f640: manager, typeinfo at 0x140be7cf0.
std::uint64_t sub_14018f640(void** dest, void** src, int op) {
    return LocalFunctorManager(dest, src, op, GB_GP(char, 0x140be7cf0));
}

// 0x14018f680: manager, typeinfo at 0x140be7ce0.
std::uint64_t sub_14018f680(void** dest, void** src, int op) {
    return LocalFunctorManager(dest, src, op, GB_GP(char, 0x140be7ce0));
}

// 0x14018f6c0: manager, typeinfo at 0x140be7cd0.
std::uint64_t sub_14018f6c0(void** dest, void** src, int op) {
    return LocalFunctorManager(dest, src, op, GB_GP(char, 0x140be7cd0));
}

// 0x14018f700: manager, typeinfo at 0x140be7cc0.
std::uint64_t sub_14018f700(void** dest, void** src, int op) {
    return LocalFunctorManager(dest, src, op, GB_GP(char, 0x140be7cc0));
}

// 0x14018f740: manager, typeinfo at 0x140be7cb0.
std::uint64_t sub_14018f740(void** dest, void** src, int op) {
    return LocalFunctorManager(dest, src, op, GB_GP(char, 0x140be7cb0));
}

// 0x14018f780: manager; op 0 loads the typeinfo pointer stored at
// 0x140d07740 (mov rax,[rel ...], not lea).
std::uint64_t sub_14018f780(void** dest, void** src, int op) {
    return LocalFunctorManager(dest, src, op, GB_G(void*, 0x140d07740));
}

}  // namespace gt::world

GB_HOOK(0x14018f5c0, gt::world::sub_14018f5c0)
GB_HOOK(0x14018f5e0, gt::world::sub_14018f5e0)
GB_HOOK(0x14018f620, gt::world::sub_14018f620)
GB_HOOK(0x14018f640, gt::world::sub_14018f640)
GB_HOOK(0x14018f680, gt::world::sub_14018f680)
GB_HOOK(0x14018f6c0, gt::world::sub_14018f6c0)
GB_HOOK(0x14018f700, gt::world::sub_14018f700)
GB_HOOK(0x14018f740, gt::world::sub_14018f740)
GB_HOOK(0x14018f780, gt::world::sub_14018f780)
