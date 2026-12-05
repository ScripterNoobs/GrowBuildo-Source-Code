// Batch gt-0150 (index 149): std::function managers and lambda invokers at
// 0x1402600f0..0x14026095d (text/chunks/14025a400.asm), translated from the
// disassembly.
//
// GCC std::function: _Any_data storage[16]; manager(dest, source, op) with
// op 0 __get_type_info, 1 __get_functor_ptr, 2 __clone_functor,
// 3 __destroy_functor; always returns false.  Locally stored functors are
// trivially copyable (clone = 8- or 16-byte copy, destroy = no-op); managers
// of empty lambdas handle only ops 0 and 1.  The typeinfo pointer is either
// the address of a typeinfo in .rdata (lea) or a pointer loaded from an
// original .rdata slot (mov rax,[rel ...]); both are reproduced exactly.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {

namespace {

// Typeinfo pointer obtained by lea: the address itself.
template <std::uint64_t VA>
inline const void* TiAddr() { return GB_GP(const char, VA); }
// Typeinfo pointer obtained by mov from a pointer slot.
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

// std::function manager, 16-byte local functor; typeinfo *0x140d06bf0.
bool sub_1402600f0(void** dest, const void* source, std::int32_t op) {
    return Manage<16>(dest, source, op, &TiLoad<0x140d06bf0ull>);
}

// invoker: returns the 8-byte value stored in the functor.
void* sub_140260130(void* const* functor) { return *functor; }

// std::function manager, 8-byte local functor; typeinfo &0x140c05df8.
bool sub_140260140(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05df8ull>);
}

// std::function manager, 16-byte local functor; typeinfo *0x140d06be0.
bool sub_140260180(void** dest, const void* source, std::int32_t op) {
    return Manage<16>(dest, source, op, &TiLoad<0x140d06be0ull>);
}

// std::function manager, 8-byte local functor; typeinfo *0x140d06bd0.
bool sub_1402601c0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiLoad<0x140d06bd0ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05de8.
bool sub_140260200(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05de8ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05dd8.
bool sub_140260240(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05dd8ull>);
}

// std::function<R(float, int)> invoker for a stored plain function pointer;
// R is returned through a hidden result pointer (rcx), which is returned.
void* sub_140260280(void* result, void* const* functor, const float* a, const std::int32_t* b) {
    using Fp = void* (*)(void*, float, std::int32_t);
    reinterpret_cast<Fp>(*functor)(result, *a, *b);
    return result;
}

// std::function manager, 8-byte local functor; typeinfo *0x140d069c0.
bool sub_1402602a0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiLoad<0x140d069c0ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05dc8.
bool sub_1402602e0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05dc8ull>);
}

// std::function manager, 16-byte local functor; typeinfo *0x140d072b0.
bool sub_140260320(void** dest, const void* source, std::int32_t op) {
    return Manage<16>(dest, source, op, &TiLoad<0x140d072b0ull>);
}

// std::function manager, 16-byte local functor; typeinfo *0x140d072a0.
bool sub_140260360(void** dest, const void* source, std::int32_t op) {
    return Manage<16>(dest, source, op, &TiLoad<0x140d072a0ull>);
}

// std::function manager, 8-byte local functor; typeinfo *0x140d072c0.
bool sub_1402603a0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiLoad<0x140d072c0ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05db8.
bool sub_1402603e0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05db8ull>);
}

// invoker: (obj->byte_1c == 1) & obj->byte_a0 (bitwise byte and).
std::uint32_t sub_140260420(const void* /*functor*/, const std::uint8_t* obj) {
    std::uint8_t r = static_cast<std::uint8_t>(obj[0x1c] == 1);
    r &= obj[0xa0];
    return r;
}

// std::function manager, empty functor (ops 0/1 only); typeinfo &0x140c05da8.
bool sub_140260440(void** dest, const void* source, std::int32_t op) {
    return Manage<0>(dest, source, op, &TiAddr<0x140c05da8ull>);
}

// std::function manager, 8-byte local functor; typeinfo *0x140d07000.
bool sub_140260470(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiLoad<0x140d07000ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05d98.
bool sub_1402604b0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05d98ull>);
}

// invoker: captured pointer + 0x1960 (sub-object address).
void* sub_1402604f0(char* const* functor) { return *functor + 0x1960; }

// std::function manager, 8-byte local functor; typeinfo &0x140c05d88.
bool sub_140260500(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05d88ull>);
}

// std::function manager, empty functor (ops 0/1 only); typeinfo &0x140c05d78.
bool sub_140260540(void** dest, const void* source, std::int32_t op) {
    return Manage<0>(dest, source, op, &TiAddr<0x140c05d78ull>);
}

// invoker: captured pointer + 0x1e38 (sub-object address).
void* sub_140260570(char* const* functor) { return *functor + 0x1e38; }

// std::function manager, 8-byte local functor; typeinfo &0x140c05d68.
bool sub_140260580(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05d68ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05d58.
bool sub_1402605c0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05d58ull>);
}

// std::function manager, 16-byte local functor; typeinfo &0x140c05d48.
bool sub_140260600(void** dest, const void* source, std::int32_t op) {
    return Manage<16>(dest, source, op, &TiAddr<0x140c05d48ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05d38.
bool sub_140260640(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05d38ull>);
}

// invoker: captured pointer + 0x1960 (sub-object address).
void* sub_140260680(char* const* functor) { return *functor + 0x1960; }

// std::function manager, 8-byte local functor; typeinfo &0x140c05d28.
bool sub_140260690(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05d28ull>);
}

// std::function manager, 8-byte local functor; typeinfo *0x140d07220.
bool sub_1402606d0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiLoad<0x140d07220ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05d18.
bool sub_140260710(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05d18ull>);
}

// invoker: float field +0x10c8 of the captured object.
float sub_140260750(char* const* functor) { return GB_FIELD(float, *functor, 0x10c8); }

// std::function manager, 8-byte local functor; typeinfo &0x140c05d08.
bool sub_140260760(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05d08ull>);
}

// std::function manager, empty functor (ops 0/1 only); typeinfo &0x140c05ce8.
bool sub_1402607a0(void** dest, const void* source, std::int32_t op) {
    return Manage<0>(dest, source, op, &TiAddr<0x140c05ce8ull>);
}

// invoker: float field +0x13fc of the captured object.
float sub_1402607d0(char* const* functor) { return GB_FIELD(float, *functor, 0x13fc); }

// std::function manager, 8-byte local functor; typeinfo &0x140c05cd8.
bool sub_1402607e0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05cd8ull>);
}

// std::function manager, 8-byte local functor; typeinfo &0x140c05cc8.
bool sub_140260820(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiAddr<0x140c05cc8ull>);
}

// std::function manager, 8-byte local functor; typeinfo *0x140d07260.
bool sub_140260860(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiLoad<0x140d07260ull>);
}

// std::function manager, 8-byte local functor; typeinfo *0x140d07270.
bool sub_1402608a0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiLoad<0x140d07270ull>);
}

// std::function manager, 8-byte local functor; typeinfo *0x140d07240.
bool sub_1402608e0(void** dest, const void* source, std::int32_t op) {
    return Manage<8>(dest, source, op, &TiLoad<0x140d07240ull>);
}

// std::function manager, 16-byte local functor; typeinfo *0x140d07250.
bool sub_140260920(void** dest, const void* source, std::int32_t op) {
    return Manage<16>(dest, source, op, &TiLoad<0x140d07250ull>);
}

}  // namespace gt::world

GB_HOOK(0x1402600f0, gt::world::sub_1402600f0)
GB_HOOK(0x140260130, gt::world::sub_140260130)
GB_HOOK(0x140260140, gt::world::sub_140260140)
GB_HOOK(0x140260180, gt::world::sub_140260180)
GB_HOOK(0x1402601c0, gt::world::sub_1402601c0)
GB_HOOK(0x140260200, gt::world::sub_140260200)
GB_HOOK(0x140260240, gt::world::sub_140260240)
GB_HOOK(0x140260280, gt::world::sub_140260280)
GB_HOOK(0x1402602a0, gt::world::sub_1402602a0)
GB_HOOK(0x1402602e0, gt::world::sub_1402602e0)
GB_HOOK(0x140260320, gt::world::sub_140260320)
GB_HOOK(0x140260360, gt::world::sub_140260360)
GB_HOOK(0x1402603a0, gt::world::sub_1402603a0)
GB_HOOK(0x1402603e0, gt::world::sub_1402603e0)
GB_HOOK(0x140260420, gt::world::sub_140260420)
GB_HOOK(0x140260440, gt::world::sub_140260440)
GB_HOOK(0x140260470, gt::world::sub_140260470)
GB_HOOK(0x1402604b0, gt::world::sub_1402604b0)
GB_HOOK(0x1402604f0, gt::world::sub_1402604f0)
GB_HOOK(0x140260500, gt::world::sub_140260500)
GB_HOOK(0x140260540, gt::world::sub_140260540)
GB_HOOK(0x140260570, gt::world::sub_140260570)
GB_HOOK(0x140260580, gt::world::sub_140260580)
GB_HOOK(0x1402605c0, gt::world::sub_1402605c0)
GB_HOOK(0x140260600, gt::world::sub_140260600)
GB_HOOK(0x140260640, gt::world::sub_140260640)
GB_HOOK(0x140260680, gt::world::sub_140260680)
GB_HOOK(0x140260690, gt::world::sub_140260690)
GB_HOOK(0x1402606d0, gt::world::sub_1402606d0)
GB_HOOK(0x140260710, gt::world::sub_140260710)
GB_HOOK(0x140260750, gt::world::sub_140260750)
GB_HOOK(0x140260760, gt::world::sub_140260760)
GB_HOOK(0x1402607a0, gt::world::sub_1402607a0)
GB_HOOK(0x1402607d0, gt::world::sub_1402607d0)
GB_HOOK(0x1402607e0, gt::world::sub_1402607e0)
GB_HOOK(0x140260820, gt::world::sub_140260820)
GB_HOOK(0x140260860, gt::world::sub_140260860)
GB_HOOK(0x1402608a0, gt::world::sub_1402608a0)
GB_HOOK(0x1402608e0, gt::world::sub_1402608e0)
GB_HOOK(0x140260920, gt::world::sub_140260920)
