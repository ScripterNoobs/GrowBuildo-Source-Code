// Batch gt-0031 (batch index 30): std::function support code.
// Most entries are libstdc++ std::_Function_handler<...>::_M_manager
// instantiations (op 0 = __get_type_info, 1 = __get_functor_ptr,
// 2 = __clone_functor, 3 = __destroy_functor; always return false), the rest
// are the matching _M_invoke bodies of small lambdas that capture one pointer
// (stored locally in the std::_Any_data) and read a field of the captured
// object.  All are referenced only by address (std::function tables).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::options {

// Manager for an empty (stateless) functor stored locally: clone/destroy are
// no-ops.
#define GB_MGR_EMPTY(VA, TI)                                                   \
    bool sub_##VA(void** dest, void** source, std::int32_t op) {               \
        if (op == 0) {                                                         \
            *dest = GB_GP(void, TI);                                           \
            return false;                                                      \
        }                                                                      \
        if (op == 1) *dest = source;                                           \
        return false;                                                          \
    }

// Manager for a locally stored 8-byte functor (one captured pointer):
// clone copies the 8 bytes.
#define GB_MGR_PTR(VA, TI)                                                     \
    bool sub_##VA(void** dest, void** source, std::int32_t op) {               \
        if (op == 0) {                                                         \
            *dest = GB_GP(void, TI);                                           \
            return false;                                                      \
        }                                                                      \
        if (op == 1) {                                                         \
            *dest = source;                                                    \
            return false;                                                      \
        }                                                                      \
        if (op == 2) *dest = *source;                                          \
        return false;                                                          \
    }

// 0x1400985b0: lambda [p]{ return p->byte_10ea6; }
std::uint32_t sub_1400985b0(void* const* functor) {
    return GB_FIELD(std::uint8_t, *functor, 0x10ea6);
}

GB_MGR_PTR(1400985c0, 0x140bc9e40)
GB_MGR_PTR(140098600, 0x140bc9e30)

// 0x140098640: stateless lambda returning *(uint8*)g_ptr_140d09940
std::uint32_t sub_140098640(void* const* /*functor*/) {
    return *GB_G(const std::uint8_t*, 0x140d09940);
}

GB_MGR_EMPTY(140098650, 0x140bc9e20)
GB_MGR_EMPTY(140098680, 0x140bc9e10)
GB_MGR_EMPTY(1400986b0, 0x140bc9e00)

// 0x1400986e0: locally stored 16-byte functor (movdqu/movups copy on clone).
bool sub_1400986e0(void** dest, void** source, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140bc9de0);
        return false;
    }
    if (op == 1) {
        *dest = source;
        return false;
    }
    if (op == 2) std::memcpy(dest, source, 16);
    return false;
}

GB_MGR_EMPTY(140098720, 0x140bc9dd0)
GB_MGR_EMPTY(140098750, 0x140bc9dc0)

// 0x140098780: empty lambda body (void invoker).
void sub_140098780() {}

GB_MGR_EMPTY(140098790, 0x140bc9db0)
GB_MGR_PTR(1400987c0, 0x140bc9da0)

// 0x140098800: empty lambda body (void invoker).
void sub_140098800() {}

GB_MGR_EMPTY(140098810, 0x140bc9d90)
GB_MGR_PTR(140098840, 0x140bc9d80)

// 0x140098880: like GB_MGR_PTR but the type_info address is loaded from the
// pointer slot at 0x140d07b60 (mov rax,[rel ...]).
bool sub_140098880(void** dest, void** source, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d07b60);
        return false;
    }
    if (op == 1) {
        *dest = source;
        return false;
    }
    if (op == 2) *dest = *source;
    return false;
}

GB_MGR_PTR(1400988c0, 0x140bc9ca0)
GB_MGR_PTR(140098900, 0x140bc9c90)
GB_MGR_PTR(140098940, 0x140bc9c80)
GB_MGR_PTR(140098980, 0x140bc9c70)
GB_MGR_PTR(1400989c0, 0x140bc9c60)
GB_MGR_PTR(140098a00, 0x140bc9c50)

// 0x140098a40: [p]{ return p->ptr_b6e8 != 0 && !p->byte_b938; }
std::uint32_t sub_140098a40(void* const* functor) {
    void* p = *functor;
    if (GB_FIELD(std::uint64_t, p, 0xb6e8) == 0) return 0;
    return static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, p, 0xb938)) ^ 1u;
}

GB_MGR_PTR(140098a60, 0x140bc9c40)
GB_MGR_PTR(140098aa0, 0x140bc9c30)
GB_MGR_PTR(140098ae0, 0x140bc9c20)

// 0x140098b20: [p]{ return p->ptr_bd30 && *p->ptr_bd30 && !p->byte_bd70; }
std::uint32_t sub_140098b20(void* const* functor) {
    void* p = *functor;
    const std::uint64_t* q = GB_FIELD(const std::uint64_t*, p, 0xbd30);
    if (q == nullptr || *q == 0) return 0;
    return static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, p, 0xbd70)) ^ 1u;
}

GB_MGR_PTR(140098b50, 0x140bc9c10)

// 0x140098b90: [p]{ return p->ptr_b6e8 != 0; }
bool sub_140098b90(void* const* functor) {
    return GB_FIELD(std::uint64_t, *functor, 0xb6e8) != 0;
}

GB_MGR_PTR(140098ba0, 0x140bc9c00)
GB_MGR_PTR(140098be0, 0x140bc9bf0)
GB_MGR_PTR(140098c20, 0x140bc9be0)

// 0x140098c60: [p]{ return std::find_if(vec.begin(), vec.end(),
//                   [](e){ return e.id == 0x12; }) != vec.end(); }
// layout: object +0xebb0 begin, +0xebb8 end of a vector of 4-byte elements
// whose first int16 is compared with 0x12.
bool sub_140098c60(void* const* functor) {
    void* p = *functor;
    const std::uint8_t* end = GB_FIELD(const std::uint8_t*, p, 0xebb8);
    const std::uint8_t* it = GB_FIELD(const std::uint8_t*, p, 0xebb0);
    for (; it != end; it += 4) {
        std::int16_t v;
        std::memcpy(&v, it, sizeof v);
        if (v == 0x12) break;
    }
    return it != end;
}

GB_MGR_PTR(140098d00, 0x140bc9bd0)
GB_MGR_PTR(140098d40, 0x140bc9bc0)
GB_MGR_PTR(140098d80, 0x140bc9bb0)

// 0x140098dc0: [p]{ return p->ptr_c590 != 0; }
bool sub_140098dc0(void* const* functor) {
    return GB_FIELD(std::uint64_t, *functor, 0xc590) != 0;
}

GB_MGR_PTR(140098dd0, 0x140bc9ba0)

// 0x140098e10: [p]{ return p->int_ebec; }
std::int32_t sub_140098e10(void* const* functor) {
    return GB_FIELD(std::int32_t, *functor, 0xebec);
}

#undef GB_MGR_EMPTY
#undef GB_MGR_PTR

}  // namespace gt::options

// 0x140098780 and 0x140098800 are 1-byte `ret` entries followed directly by
// the next function: too small to patch, kept unhooked.
#define H(VA) GB_HOOK(0x##VA, gt::options::sub_##VA)
H(1400985b0) H(1400985c0) H(140098600) H(140098640) H(140098650) H(140098680)
H(1400986b0) H(1400986e0) H(140098720) H(140098750) H(140098790)
H(1400987c0) H(140098810) H(140098840) H(140098880) H(1400988c0)
H(140098900) H(140098940) H(140098980) H(1400989c0) H(140098a00) H(140098a40)
H(140098a60) H(140098aa0) H(140098ae0) H(140098b20) H(140098b50) H(140098b90)
H(140098ba0) H(140098be0) H(140098c20) H(140098c60) H(140098d00) H(140098d40)
H(140098d80) H(140098dc0) H(140098dd0) H(140098e10)
#undef H
