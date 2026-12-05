// Batch gt-0185 (index 184): ENet / packet handling (weak) part.
// Translated from text/chunks/14027d9c0.asm + ida-full Hex-Rays.
//
// 30 of the 40 functions are LTO-emitted std::function _M_manager instances
// for locally stored lambdas (GCC layout): op 0 __get_type_info stores the
// typeinfo address (either an address in .rdata via `lea`, or a pointer loaded
// from a data slot via `mov rax,[rel X]`), op 1 __get_functor_ptr stores src,
// op 2 __clone_functor copies the 8- or 16-byte functor (empty lambdas have no
// clone branch), op 3 destroy does nothing. They always return false (eax=0).
// The remaining 10 are tiny _M_invoke bodies of lambdas.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::enet {
namespace {

// kIndirect: typeinfo pointer is read from the data slot at TI (mov rax,[rel TI])
// instead of being the address TI itself (lea rax,[rel TI]).
template <std::uint64_t TI, bool kIndirect, int kClone>
inline bool LocalManager185(void* dst, void* src, int op) {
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
    bool Manager_##VA(void* d, void* s, int op) { return LocalManager185<TI, IND, CLONE>(d, s, op); } \
    GB_HOOK(0x##VA, gt::enet::Manager_##VA)

GB_MGR(14027d9c0, 0x140c14410, false, 8)
GB_MGR(14027da00, 0x140c14400, false, 0)
GB_MGR(14027da30, 0x140d07080, true, 0)
GB_MGR(14027da60, 0x140c143f0, false, 8)
GB_MGR(14027daa0, 0x140c143e0, false, 8)
GB_MGR(14027dae0, 0x140d07030, true, 16)
GB_MGR(14027db60, 0x140d07040, true, 8)
GB_MGR(14027dba0, 0x140c143d0, false, 0)
GB_MGR(14027dbd0, 0x140c143c0, false, 16)
GB_MGR(14027dc10, 0x140d07090, true, 0)
GB_MGR(14027dc40, 0x140c143b0, false, 8)
GB_MGR(14027dc80, 0x140d07020, true, 8)
GB_MGR(14027dcd0, 0x140c143a0, false, 0)
GB_MGR(14027dd10, 0x140c14390, false, 0)
GB_MGR(14027dd40, 0x140c14380, false, 8)
GB_MGR(14027dd90, 0x140c14370, false, 8)
GB_MGR(14027ddd0, 0x140c14360, false, 0)
GB_MGR(14027de00, 0x140c14350, false, 8)
GB_MGR(14027de40, 0x140c14310, false, 8)
GB_MGR(14027de90, 0x140c14300, false, 8)
GB_MGR(14027dee0, 0x140c142f0, false, 8)
GB_MGR(14027df20, 0x140c142e0, false, 8)
GB_MGR(14027df60, 0x140c142d0, false, 0)
GB_MGR(14027df90, 0x140c142c0, false, 0)
GB_MGR(14027dfc0, 0x140c142b0, false, 8)
GB_MGR(14027e010, 0x140c14290, false, 8)
GB_MGR(14027e060, 0x140c14280, false, 8)
GB_MGR(14027e0b0, 0x140c14270, false, 8)
GB_MGR(14027e100, 0x140c14260, false, 8)
GB_MGR(14027e140, 0x140c14250, false, 0)

#undef GB_MGR

// _M_invoke(functor, arg1 (unused), const int& key): the lambda captures an
// object pointer; key 0x208 -> byte +0x310, 0x209 -> byte +0x311, else +0x313
// (eax zero-extended).
std::uint32_t sub_14027db20(const void* functor, const void* /*arg1*/, const std::int32_t* key) {
    const char* obj = *static_cast<const char* const*>(functor);
    std::int32_t k = *key;
    if (k == 0x208) return GB_FIELD(std::uint8_t, obj, 0x310);
    if (k == 0x209) return GB_FIELD(std::uint8_t, obj, 0x311);
    return GB_FIELD(std::uint8_t, obj, 0x313);
}

// _M_invoke: returns the pointer stored in an original data slot.
void* sub_14027dcc0() { return GB_G(void*, 0x140d050d0); }
void* sub_14027dd00() { return GB_G(void*, 0x140d050c0); }

// _M_invoke: captured pointer + 0x1960 (address of a member subobject).
char* sub_14027dd80(const void* functor) { return *static_cast<char* const*>(functor) + 0x1960; }
char* sub_14027ded0(const void* functor) { return *static_cast<char* const*>(functor) + 0x1960; }
char* sub_14027e000(const void* functor) { return *static_cast<char* const*>(functor) + 0x1960; }

// _M_invoke: lambda capturing one pointer, returns the captured pointer.
void* sub_14027de80(const void* functor) { return *static_cast<void* const*>(functor); }
void* sub_14027e050(const void* functor) { return *static_cast<void* const*>(functor); }
void* sub_14027e0a0(const void* functor) { return *static_cast<void* const*>(functor); }
void* sub_14027e0f0(const void* functor) { return *static_cast<void* const*>(functor); }

}  // namespace gt::enet

GB_HOOK(0x14027db20, gt::enet::sub_14027db20)
GB_HOOK(0x14027dcc0, gt::enet::sub_14027dcc0)
GB_HOOK(0x14027dd00, gt::enet::sub_14027dd00)
GB_HOOK(0x14027dd80, gt::enet::sub_14027dd80)
GB_HOOK(0x14027ded0, gt::enet::sub_14027ded0)
GB_HOOK(0x14027e000, gt::enet::sub_14027e000)
GB_HOOK(0x14027de80, gt::enet::sub_14027de80)
GB_HOOK(0x14027e050, gt::enet::sub_14027e050)
GB_HOOK(0x14027e0a0, gt::enet::sub_14027e0a0)
GB_HOOK(0x14027e0f0, gt::enet::sub_14027e0f0)
