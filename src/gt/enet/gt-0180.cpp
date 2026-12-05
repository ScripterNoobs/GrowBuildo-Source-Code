// Batch gt-0180 (index 179): ENet / packet handling + avatar (weak) part.
// Translated from text/chunks/1402719f0.asm lines 3707.. + ida-full Hex-Rays.
//
// 35 of the 40 functions are LTO-emitted std::function _M_manager instances
// for locally stored lambdas (GCC layout): op 0 __get_type_info stores the
// typeinfo address (either an address in .rdata via `lea`, or a pointer loaded
// from a data slot via `mov rax,[rel X]`), op 1 __get_functor_ptr stores src,
// op 2 __clone_functor copies the 8- or 16-byte functor (empty lambdas have no
// clone branch), op 3 destroy does nothing. They always return false (eax=0).
// The remaining 5 are tiny _M_invoke bodies of lambdas.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::enet {
namespace {

// kIndirect: typeinfo pointer is read from the data slot at TI (mov rax,[rel TI])
// instead of being the address TI itself (lea rax,[rel TI]).
template <std::uint64_t TI, bool kIndirect, int kClone>
inline bool LocalManager(void* dst, void* src, int op) {
    if (op == 0) {
        if constexpr (kIndirect) {
            *static_cast<void**>(dst) = GB_G(void*, TI);
        } else {
            *static_cast<void**>(dst) = GB_GP(void, TI);
        }
    } else if (op == 1) {
        *static_cast<void**>(dst) = src;
    } else if (op == 2) {
        if constexpr (kClone == 16) {
            std::memcpy(dst, src, 16);
        } else if constexpr (kClone == 8) {
            *static_cast<void**>(dst) = *static_cast<void**>(src);
        }
    }
    return false;
}

}  // namespace

#define GB_MGR(VA, TI, IND, CLONE)                                                          \
    bool Manager_##VA(void* d, void* s, int op) { return LocalManager<TI, IND, CLONE>(d, s, op); } \
    GB_HOOK(0x##VA, gt::enet::Manager_##VA)

GB_MGR(140275260, 0x140c0f4a0, false, 16)
GB_MGR(1402752b0, 0x140c0f480, false, 8)
GB_MGR(1402752f0, 0x140c0f470, false, 0)
GB_MGR(140275320, 0x140c0f460, false, 8)
GB_MGR(140275360, 0x140c0f450, false, 8)
GB_MGR(1402753b0, 0x140c0f440, false, 8)
GB_MGR(140275400, 0x140c0f430, false, 8)
GB_MGR(140275440, 0x140d06fd0, true, 8)
GB_MGR(140275480, 0x140c0f420, false, 0)
GB_MGR(1402754b0, 0x140c0f410, false, 8)
GB_MGR(1402754f0, 0x140c0f400, false, 16)
GB_MGR(140275530, 0x140d06fe0, true, 8)
GB_MGR(140275570, 0x140c0f3f0, false, 0)
GB_MGR(1402755c0, 0x140c0f3e0, false, 0)
GB_MGR(1402755f0, 0x140c0f3d0, false, 0)
GB_MGR(140275620, 0x140c0f3c0, false, 16)
GB_MGR(140275660, 0x140c0f3b0, false, 8)
GB_MGR(1402756b0, 0x140c0f390, false, 8)
GB_MGR(1402756f0, 0x140c0f370, false, 8)
GB_MGR(140275730, 0x140c0f360, false, 8)
GB_MGR(140275770, 0x140d06d00, true, 16)
GB_MGR(1402757b0, 0x140c0f350, false, 8)
GB_MGR(140275810, 0x140c0f340, false, 8)
GB_MGR(140275850, 0x140c0f330, false, 8)
GB_MGR(140275890, 0x140c0f320, false, 0)
GB_MGR(1402758c0, 0x140d06d30, true, 16)
GB_MGR(140275950, 0x140d06d20, true, 8)
GB_MGR(140275990, 0x140c0f310, false, 8)
GB_MGR(1402759d0, 0x140d06d10, true, 8)
GB_MGR(140275a10, 0x140c0f300, false, 16)
GB_MGR(140275a50, 0x140c0f2f0, false, 0)
GB_MGR(140275a80, 0x140d06fc0, true, 16)
GB_MGR(140275ac0, 0x140d06fa0, true, 0)

#undef GB_MGR

// _M_invoke: lambda capturing one pointer, returns the captured pointer.
void* sub_1402752a0(const void* functor) { return *static_cast<void* const*>(functor); }
void* sub_1402753a0(const void* functor) { return *static_cast<void* const*>(functor); }
void* sub_1402756a0(const void* functor) { return *static_cast<void* const*>(functor); }

// _M_invoke: captured pointer + 0x1e38 (address of a member subobject).
char* sub_1402753f0(const void* functor) { return *static_cast<char* const*>(functor) + 0x1e38; }

// _M_invoke(functor, T*&& arg): !arg->byte_1e4 (eax zero-extended).
std::uint32_t sub_1402755a0(const void* /*functor*/, void* const* arg) {
    std::uint8_t b = GB_FIELD(std::uint8_t, *arg, 0x1e4);
    return static_cast<std::uint8_t>(b ^ 1u);
}

// _M_invoke(functor, const T& arg): arg.word_14 == 0x58e || arg.word_14 == 0x9b8.
std::uint32_t sub_1402757f0(const void* /*functor*/, const void* arg) {
    std::uint16_t id = GB_FIELD(std::uint16_t, arg, 0x14);
    bool a = id == 0x58e;
    bool b = id == 0x9b8;
    return static_cast<std::uint8_t>(a | b);
}

// _M_invoke(functor, arg1 (unused), const int& key): the lambda captures a
// pointer to an object holding a vector of 4-byte {int16 key; uint8 value}
// entries at +0x08/+0x10; returns the value of the first matching key, else 0.
std::uint32_t sub_140275900(const void* functor, const void* /*arg1*/, const std::int32_t* key) {
    const char* owner = *static_cast<const char* const*>(functor);
    const char* it = GB_FIELD(const char*, owner, 0x08);
    const char* end = GB_FIELD(const char*, owner, 0x10);
    if (it == end) return 0;
    std::int32_t k = *key;
    for (;;) {
        if (k == static_cast<std::int32_t>(*reinterpret_cast<const std::int16_t*>(it)))
            return *reinterpret_cast<const std::uint8_t*>(it + 2);
        it += 4;
        if (end == it) return 0;
    }
}

}  // namespace gt::enet

GB_HOOK(0x1402752a0, gt::enet::sub_1402752a0)
GB_HOOK(0x1402753a0, gt::enet::sub_1402753a0)
GB_HOOK(0x1402756a0, gt::enet::sub_1402756a0)
GB_HOOK(0x1402753f0, gt::enet::sub_1402753f0)
GB_HOOK(0x1402755a0, gt::enet::sub_1402755a0)
GB_HOOK(0x1402757f0, gt::enet::sub_1402757f0)
GB_HOOK(0x140275900, gt::enet::sub_140275900)
