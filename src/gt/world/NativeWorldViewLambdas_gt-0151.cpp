// Batch gt-0151 (index 150): std::function managers and lambda invokers at
// 0x140260960..0x14026115d (text/chunks/14025a400.asm), translated from the
// disassembly.
//
// GCC std::function manager(dest, source, op): op 0 __get_type_info,
// 1 __get_functor_ptr, 2 __clone_functor (8/16-byte copy), 3 destroy (no-op);
// always returns false. Empty-lambda managers handle only ops 0 and 1.
// Typeinfo via lea = original address; via mov = loaded from original slot.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

namespace gt::world {

namespace {

template <std::uint64_t VA>
inline const void* TiAddr() { return GB_GP(const char, VA); }
template <std::uint64_t VA>
inline const void* TiLoad() { return GB_G(const void* const, VA); }

template <int CloneBytes>
inline bool Manage(void** dest, const void* source, std::int32_t op, const void* (*ti)()) {
    if (op == 0) {
        *dest = const_cast<void*>(ti());
        return false;
    }
    if (op == 1) {
        *dest = const_cast<void*>(source);
        return false;
    }
    if constexpr (CloneBytes != 0) {
        if (op == 2) std::memcpy(dest, source, CloneBytes);
    }
    return false;
}

}  // namespace

// std::function manager, 16-byte local functor; typeinfo *0x140d07230.
bool sub_140260960(void** dest, const void* source, std::int32_t op) {
    return Manage<16>(dest, source, op, &TiLoad<0x140d07230ull>);
}

// invoker: returns the 8-byte value stored in the functor.
void* sub_1402609a0(void* const* functor) { return *functor; }

// std::function manager, 8-byte local functor; typeinfo &0x140c05ca8.
bool sub_1402609b0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05ca8ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05c98.
bool sub_1402609f0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05c98ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05c88.
bool sub_140260a30(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05c88ull>);
}

// invoker: unpacks two bytes of a uint16 (low, high), converts both to float
// and multiplies lane-wise by the float pair at 0x140c06190 (mulps); the
// 8-byte float pair is returned in rax.
gt::inventory::Vec2f sub_140260a70(const void* /*functor*/, const std::uint16_t* packed) {
    std::uint16_t v = *packed;
    const float* k = GB_GP(const float, 0x140c06190);
    gt::inventory::Vec2f r;
    r.x = static_cast<float>(static_cast<std::int32_t>(v & 0xff)) * k[0];
    r.y = static_cast<float>(static_cast<std::int32_t>(v >> 8)) * k[1];
    return r;
}

// std::function manager, empty functor (ops 0/1 only); typeinfo &0x140c05c78.
bool sub_140260ab0(void** dest, const void* source, std::int32_t op) {
    return Manage<0>(dest, source, op, &TiAddr<0x140c05c78ull>);
}

// invoker: address of member +0x19e8 of the captured object.
char* sub_140260ae0(char* const* functor) { return *functor + 0x19e8; }

// std::function manager, 8-byte local functor; typeinfo &0x140c05c68.
bool sub_140260af0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05c68ull>);
}

// std::function manager, empty functor (ops 0/1 only); typeinfo &0x140c05c58.
bool sub_140260b30(void** dest, const void* source, std::int32_t op) {
    return Manage<0>(dest, source, op, &TiAddr<0x140c05c58ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05c48.
bool sub_140260b60(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05c48ull>);
}

// std::function manager, 16-byte local functor; typeinfo *0x140d06b40.
bool sub_140260ba0(void** dest, const void* source, std::int32_t op) {
    return Manage<16>(dest, source, op, &TiLoad<0x140d06b40ull>);
}

// invoker: address of member +0x1e38 of the captured object.
char* sub_140260be0(char* const* functor) { return *functor + 0x1e38; }

// std::function manager, 8-byte local functor; typeinfo &0x140c05c38.
bool sub_140260bf0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05c38ull>);
}

// invoker: lrand48-style 48-bit LCG on the state reached through the
// pointer stored at 0x140d04bc0; returns state >> 17.
std::uint64_t sub_140260c30() {
    std::uint64_t* state = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t v = (0x5deece66dULL * *state + 0xb) & 0xffffffffffffULL;
    *state = v;
    return v >> 17;
}

// std::function manager, empty functor (ops 0/1 only); typeinfo &0x140c05c28.
bool sub_140260c60(void** dest, const void* source, std::int32_t op) {
    return Manage<0>(dest, source, op, &TiAddr<0x140c05c28ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05c08.
bool sub_140260c90(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05c08ull>);
}

// std::function manager, empty functor (ops 0/1 only); typeinfo &0x140c05bd8.
bool sub_140260cd0(void** dest, const void* source, std::int32_t op) {
    return Manage<0>(dest, source, op, &TiAddr<0x140c05bd8ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05bc8.
bool sub_140260d00(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05bc8ull>);
}

// std::function manager, 16-byte local functor; typeinfo *0x140d06df0.
bool sub_140260d40(void** dest, const void* source, std::int32_t op) {
    return Manage<16>(dest, source, op, &TiLoad<0x140d06df0ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05bb8.
bool sub_140260d80(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05bb8ull>);
}

// std::function manager, empty functor (ops 0/1 only); typeinfo &0x140c05ba8.
bool sub_140260dc0(void** dest, const void* source, std::int32_t op) {
    return Manage<0>(dest, source, op, &TiAddr<0x140c05ba8ull>);
}

// invoker: obj = captured pointer; returns (float)(k*obj.d28 + obj.d18),
// (float)(k*obj.d30 + obj.d20) with k = double at 0x140c061a0 (mulpd, addpd,
// cvtpd2ps); 8-byte float pair in rax.
gt::inventory::Vec2f sub_140260df0(char* const* functor) {
    const char* obj = *functor;
    double k = GB_G(const double, 0x140c061a0);
    double a0, a1, b0, b1;
    std::memcpy(&a0, obj + 0x28, 8);
    std::memcpy(&a1, obj + 0x30, 8);
    std::memcpy(&b0, obj + 0x18, 8);
    std::memcpy(&b1, obj + 0x20, 8);
    double m0 = k * a0;
    double m1 = k * a1;
    gt::inventory::Vec2f r;
    r.x = static_cast<float>(m0 + b0);
    r.y = static_cast<float>(m1 + b1);
    return r;
}

// std::function manager, 8-byte local functor; typeinfo *0x140d07c80.
bool sub_140260e20(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiLoad<0x140d07c80ull>);
}

// invoker: constant 0x6000000.
std::int32_t sub_140260e60() { return 0x6000000; }

// std::function manager, empty functor (ops 0/1 only); typeinfo &0x140c05b98.
bool sub_140260e70(void** dest, const void* source, std::int32_t op) {
    return Manage<0>(dest, source, op, &TiAddr<0x140c05b98ull>);
}

// invoker: returns the 8-byte value stored in the functor.
void* sub_140260ea0(void* const* functor) { return *functor; }

// std::function manager, 8-byte local functor; typeinfo *0x140d07c90.
bool sub_140260eb0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiLoad<0x140d07c90ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05b88.
bool sub_140260ef0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05b88ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05b78.
bool sub_140260f30(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05b78ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05b68.
bool sub_140260f70(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05b68ull>);
}

// invoker: float member +0x10c8 of the captured object.
float sub_140260fb0(char* const* functor) { float f; std::memcpy(&f, *functor + 0x10c8, 4); return f; }

// std::function manager, 8-byte local functor; typeinfo &0x140c05b48.
bool sub_140260fc0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05b48ull>);
}

// invoker: float member +0x13fc of the captured object.
float sub_140261000(char* const* functor) { float f; std::memcpy(&f, *functor + 0x13fc, 4); return f; }

// std::function manager, 8-byte local functor; typeinfo &0x140c05b38.
bool sub_140261010(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05b38ull>);
}

// invoker: pointer member +0x958 of the captured object.
void* sub_140261050(char* const* functor) { void* p; std::memcpy(&p, *functor + 0x958, 8); return p; }

// std::function manager, 8-byte local functor; typeinfo &0x140c05b28.
bool sub_140261060(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05b28ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05b18.
bool sub_1402610a0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05b18ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05b08.
bool sub_1402610e0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05b08ull>);
}

// std::function manager, 16-byte local functor; typeinfo &0x140c05af8.
bool sub_140261120(void** dest, const void* source, std::int32_t op) {
    return Manage<16>(dest, source, op, &TiAddr<0x140c05af8ull>);
}

}  // namespace gt::world

GB_HOOK(0x140260960, gt::world::sub_140260960)
GB_HOOK(0x1402609a0, gt::world::sub_1402609a0)
GB_HOOK(0x1402609b0, gt::world::sub_1402609b0)
GB_HOOK(0x1402609f0, gt::world::sub_1402609f0)
GB_HOOK(0x140260a30, gt::world::sub_140260a30)
GB_HOOK(0x140260a70, gt::world::sub_140260a70)
GB_HOOK(0x140260ab0, gt::world::sub_140260ab0)
GB_HOOK(0x140260ae0, gt::world::sub_140260ae0)
GB_HOOK(0x140260af0, gt::world::sub_140260af0)
GB_HOOK(0x140260b30, gt::world::sub_140260b30)
GB_HOOK(0x140260b60, gt::world::sub_140260b60)
GB_HOOK(0x140260ba0, gt::world::sub_140260ba0)
GB_HOOK(0x140260be0, gt::world::sub_140260be0)
GB_HOOK(0x140260bf0, gt::world::sub_140260bf0)
GB_HOOK(0x140260c30, gt::world::sub_140260c30)
GB_HOOK(0x140260c60, gt::world::sub_140260c60)
GB_HOOK(0x140260c90, gt::world::sub_140260c90)
GB_HOOK(0x140260cd0, gt::world::sub_140260cd0)
GB_HOOK(0x140260d00, gt::world::sub_140260d00)
GB_HOOK(0x140260d40, gt::world::sub_140260d40)
GB_HOOK(0x140260d80, gt::world::sub_140260d80)
GB_HOOK(0x140260dc0, gt::world::sub_140260dc0)
GB_HOOK(0x140260df0, gt::world::sub_140260df0)
GB_HOOK(0x140260e20, gt::world::sub_140260e20)
GB_HOOK(0x140260e60, gt::world::sub_140260e60)
GB_HOOK(0x140260e70, gt::world::sub_140260e70)
GB_HOOK(0x140260ea0, gt::world::sub_140260ea0)
GB_HOOK(0x140260eb0, gt::world::sub_140260eb0)
GB_HOOK(0x140260ef0, gt::world::sub_140260ef0)
GB_HOOK(0x140260f30, gt::world::sub_140260f30)
GB_HOOK(0x140260f70, gt::world::sub_140260f70)
GB_HOOK(0x140260fb0, gt::world::sub_140260fb0)
GB_HOOK(0x140260fc0, gt::world::sub_140260fc0)
GB_HOOK(0x140261000, gt::world::sub_140261000)
GB_HOOK(0x140261010, gt::world::sub_140261010)
GB_HOOK(0x140261050, gt::world::sub_140261050)
GB_HOOK(0x140261060, gt::world::sub_140261060)
GB_HOOK(0x1402610a0, gt::world::sub_1402610a0)
GB_HOOK(0x1402610e0, gt::world::sub_1402610e0)
GB_HOOK(0x140261120, gt::world::sub_140261120)
