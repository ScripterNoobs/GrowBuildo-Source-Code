// Batch gt-0101 (index 100): world / tiles / rendering (weak).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {

// 0x14018f4a0 (25 bytes): invokes a std::function<R()> member stored at
// +0x48 of the object pointed to by *self, if it is non-empty.
// layout: std::function at obj+0x48 (_Any_data), _M_manager at +0x58,
//         _M_invoker at +0x60.
// The original tail-jumps to the invoker; when empty it returns *self in rax.
std::uint64_t sub_14018f4a0(void** self) {
    std::uint8_t* obj = static_cast<std::uint8_t*>(*self);
    if (*reinterpret_cast<void**>(obj + 0x58) != nullptr) {
        auto invoker = *reinterpret_cast<std::uint64_t (**)(void*)>(obj + 0x60);
        return invoker(obj + 0x48);
    }
    return reinterpret_cast<std::uint64_t>(obj);
}

}  // namespace gt::world

GB_HOOK(0x14018f4a0, gt::world::sub_14018f4a0)
