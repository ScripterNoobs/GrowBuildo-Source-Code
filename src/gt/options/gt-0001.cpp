// Batch gt-0001: two tiny leaf functions (both referenced only by address,
// i.e. stored as function pointers / vtable entries by original code).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::options {

// 0x1400014b0 (3 bytes): xor eax,eax; ret  -- returns 0 in full rax.
std::uint64_t sub_1400014b0() {
    return 0;
}

// 0x1400014d0 (4 bytes): mov [rcx+0x68],dl; ret
// layout: unknown object, std::uint8_t at +0x68
void sub_1400014d0(void* self, std::uint8_t value) {
    GB_FIELD(std::uint8_t, self, 0x68) = value;
}

}  // namespace gt::options

GB_HOOK(0x1400014b0, gt::options::sub_1400014b0)
GB_HOOK(0x1400014d0, gt::options::sub_1400014d0)
