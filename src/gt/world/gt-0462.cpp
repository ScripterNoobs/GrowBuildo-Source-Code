// Batch gt-0462 (index 461): 0x1407a2680 .. 0x1407a310e (last entry 0x1407a3070).
// - 25 sized-delete thunks (`mov edx,0x168; jmp operator delete`): deleting
//   destructors of trivially destructible 0x168-byte objects.
// - 0x1407a2810: inlined std::_Rb_tree::_M_erase over the tree whose root
//   pointer lives at 0x140df0f30 (node: +0x10 left, +0x18 right, size 0x28);
//   the right subtree is erased through 0x14009d8d0. The root global is not
//   cleared (static destructor style).
// - 14 identical destructors that release five std::vector buffers
//   (begin/end-of-storage pairs at +0x150/+0x160, +0x138/+0x148,
//   +0x120/+0x130, +0xe0/+0xf0, +0xc8/+0xd8) in that order.
//
// Translated from rebuild-asm/text/chunks/14079e630.asm lines 3429..4080,
// cross-checked with Hex-Rays (its `double` return types are spurious:
// operator delete returns void).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);   // operator delete(void*, size_t)
void sub_14009d8d0(void* node);                     // _Rb_tree::_M_erase (same tree type)
}

namespace gt::world {

namespace {
// layout: _Rb_tree node +0x10 left, +0x18 right
inline void* NodeAt(void* n, std::uint32_t off) {
    return *reinterpret_cast<void**>(static_cast<std::uint8_t*>(n) + off);
}

// Five std::vector buffers released in the original order.
inline void FreeFiveVectors(void* self) {
    static constexpr std::uint32_t kBegin[5] = {0x150, 0x138, 0x120, 0xe0, 0xc8};
    std::uint8_t* b = static_cast<std::uint8_t*>(self);
    for (std::uint32_t off : kBegin) {
        std::uint8_t* p = *reinterpret_cast<std::uint8_t**>(b + off);
        if (p != nullptr) {
            std::uint8_t* cap = *reinterpret_cast<std::uint8_t**>(b + off + 0x10);
            sub_140af1ff0(p, static_cast<std::uint64_t>(cap - p));
        }
    }
}
}  // namespace

void sub_1407a2680(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2690(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a26a0(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a26b0(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a26c0(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a26d0(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a26e0(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a26f0(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2700(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2710(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2720(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2730(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2740(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2750(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2760(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2770(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2780(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2790(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a27a0(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a27b0(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a27c0(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a27d0(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a27e0(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a27f0(void* self) { sub_140af1ff0(self, 0x168); }
void sub_1407a2800(void* self) { sub_140af1ff0(self, 0x168); }

void sub_1407a2810() {
    void* n = GB_G(void*, 0x140df0f30);
    while (n != nullptr) {
        sub_14009d8d0(NodeAt(n, 0x18));
        void* left = NodeAt(n, 0x10);
        sub_140af1ff0(n, 0x28);
        n = left;
    }
}

void sub_1407a2850(void* self) { FreeFiveVectors(self); }
void sub_1407a28f0(void* self) { FreeFiveVectors(self); }
void sub_1407a2990(void* self) { FreeFiveVectors(self); }
void sub_1407a2a30(void* self) { FreeFiveVectors(self); }
void sub_1407a2ad0(void* self) { FreeFiveVectors(self); }
void sub_1407a2b70(void* self) { FreeFiveVectors(self); }
void sub_1407a2c10(void* self) { FreeFiveVectors(self); }
void sub_1407a2cb0(void* self) { FreeFiveVectors(self); }
void sub_1407a2d50(void* self) { FreeFiveVectors(self); }
void sub_1407a2df0(void* self) { FreeFiveVectors(self); }
void sub_1407a2e90(void* self) { FreeFiveVectors(self); }
void sub_1407a2f30(void* self) { FreeFiveVectors(self); }
void sub_1407a2fd0(void* self) { FreeFiveVectors(self); }
void sub_1407a3070(void* self) { FreeFiveVectors(self); }

}  // namespace gt::world

GB_HOOK(0x1407a2680, gt::world::sub_1407a2680)
GB_HOOK(0x1407a2690, gt::world::sub_1407a2690)
GB_HOOK(0x1407a26a0, gt::world::sub_1407a26a0)
GB_HOOK(0x1407a26b0, gt::world::sub_1407a26b0)
GB_HOOK(0x1407a26c0, gt::world::sub_1407a26c0)
GB_HOOK(0x1407a26d0, gt::world::sub_1407a26d0)
GB_HOOK(0x1407a26e0, gt::world::sub_1407a26e0)
GB_HOOK(0x1407a26f0, gt::world::sub_1407a26f0)
GB_HOOK(0x1407a2700, gt::world::sub_1407a2700)
GB_HOOK(0x1407a2710, gt::world::sub_1407a2710)
GB_HOOK(0x1407a2720, gt::world::sub_1407a2720)
GB_HOOK(0x1407a2730, gt::world::sub_1407a2730)
GB_HOOK(0x1407a2740, gt::world::sub_1407a2740)
GB_HOOK(0x1407a2750, gt::world::sub_1407a2750)
GB_HOOK(0x1407a2760, gt::world::sub_1407a2760)
GB_HOOK(0x1407a2770, gt::world::sub_1407a2770)
GB_HOOK(0x1407a2780, gt::world::sub_1407a2780)
GB_HOOK(0x1407a2790, gt::world::sub_1407a2790)
GB_HOOK(0x1407a27a0, gt::world::sub_1407a27a0)
GB_HOOK(0x1407a27b0, gt::world::sub_1407a27b0)
GB_HOOK(0x1407a27c0, gt::world::sub_1407a27c0)
GB_HOOK(0x1407a27d0, gt::world::sub_1407a27d0)
GB_HOOK(0x1407a27e0, gt::world::sub_1407a27e0)
GB_HOOK(0x1407a27f0, gt::world::sub_1407a27f0)
GB_HOOK(0x1407a2800, gt::world::sub_1407a2800)
GB_HOOK(0x1407a2810, gt::world::sub_1407a2810)
GB_HOOK(0x1407a2850, gt::world::sub_1407a2850)
GB_HOOK(0x1407a28f0, gt::world::sub_1407a28f0)
GB_HOOK(0x1407a2990, gt::world::sub_1407a2990)
GB_HOOK(0x1407a2a30, gt::world::sub_1407a2a30)
GB_HOOK(0x1407a2ad0, gt::world::sub_1407a2ad0)
GB_HOOK(0x1407a2b70, gt::world::sub_1407a2b70)
GB_HOOK(0x1407a2c10, gt::world::sub_1407a2c10)
GB_HOOK(0x1407a2cb0, gt::world::sub_1407a2cb0)
GB_HOOK(0x1407a2d50, gt::world::sub_1407a2d50)
GB_HOOK(0x1407a2df0, gt::world::sub_1407a2df0)
GB_HOOK(0x1407a2e90, gt::world::sub_1407a2e90)
GB_HOOK(0x1407a2f30, gt::world::sub_1407a2f30)
GB_HOOK(0x1407a2fd0, gt::world::sub_1407a2fd0)
GB_HOOK(0x1407a3070, gt::world::sub_1407a3070)
