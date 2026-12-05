// Batch gt-0163 (index 162): std::function manager at 0x1402691f0
// (text/chunks/140266190.asm), translated from the disassembly.
//
// Manager of an empty lambda inside
// NativeWorldView::IdentityContext()::{lambda(unsigned long long, std::string const&)#1}
//   ::operator()::{lambda(std::string const&)#1}
// (typeinfo name from Hex-Rays). Handles only op 0 (__get_type_info) and
// op 1 (__get_functor_ptr); always returns false.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {

// std::function manager, empty functor (ops 0/1 only); typeinfo &0x140c0a7e8.
bool sub_1402691f0(void** dest, const void* source, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140c0a7e8));
        return false;
    }
    if (op == 1) {
        *dest = const_cast<void*>(source);
    }
    return false;
}

}  // namespace gt::world

GB_HOOK(0x1402691f0, gt::world::sub_1402691f0)
