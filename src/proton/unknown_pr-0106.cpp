// Batch pr-0106 (index 105): NativeWorldSelectMenu helpers.
//  * 0x14018ff40 forwards to 0x1405f1340 with (*self)->+0x108.
//  * 0x14018ff50 / 0x14018ffe0 / 0x140190070 are boost::detail::function::
//    functor_manager<F>::manage(in_buffer, out_buffer, op) instances for
//    functors stored in-place in the function_buffer (trivially copyable and
//    destructible).  op: 0 clone, 1 move, 2 destroy (no-op),
//    3 check_functor_type, 4 / any other value get_functor_type.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" std::uint64_t sub_1405f1340(void* p);
extern "C" bool sub_140a847f0(const void* self_type, const void* other);  // std::type_info::operator==

namespace proton {

// 0x14018ff40 (15 bytes): mov rax,[rcx]; mov rcx,[rax+0x108]; jmp 0x1405f1340
std::uint64_t sub_14018ff40(void** self) {
    void* obj = *self;
    void* inner;
    std::memcpy(&inner, static_cast<char*>(obj) + 0x108, sizeof inner);
    return sub_1405f1340(inner);
}

namespace {

// Common body of the in-place functor managers. Size = bytes copied on clone/move.
template <std::uintptr_t TypeInfoVa, std::size_t Size>
inline void ManageInPlace(void* in, void* out, std::uint32_t op) {
    char* o = static_cast<char*>(out);
    if (op != 4) {
        if (op <= 1) {
            // clone / move: copy the stored functor bytes
            if constexpr (Size == 24) {
                std::uint8_t lo[16];
                std::memcpy(lo, in, 16);
                std::memcpy(o, lo, 16);
                std::uint64_t hi;
                std::memcpy(&hi, static_cast<char*>(in) + 16, 8);
                std::memcpy(o + 16, &hi, 8);
            } else {
                std::uint64_t v;
                std::memcpy(&v, in, 8);
                std::memcpy(o, &v, 8);
            }
            return;
        }
        if (op == 2) return;  // destroy: trivially destructible
        if (op == 3) {
            // check_functor_type: out.members.obj_ptr = (type == typeid(F)) ? in : nullptr
            const void* req;
            std::memcpy(&req, o, sizeof req);
            bool same = sub_140a847f0(req, GB_GP(const void, TypeInfoVa));
            void* r = same ? in : nullptr;
            std::memcpy(o, &r, sizeof r);
            return;
        }
    }
    // get_functor_type: type = &typeid(F), const_qualified = volatile_qualified = false
    const void* ti = GB_GP(const void, TypeInfoVa);
    std::memcpy(o, &ti, sizeof ti);
    std::uint16_t z = 0;
    std::memcpy(o + 8, &z, sizeof z);
}

}  // namespace

// 0x14018ff50: manager for boost::bind(&NativeWorldSelectMenu::f, menu, _1) with f(VariantList*)
void NativeWorldSelectMenu_BindVariantList_Manage(void* in, void* out, std::uint32_t op) {
    ManageInPlace<0x140be7ca0, 24>(in, out, op);
}

// 0x14018ffe0: manager for boost::bind(&NativeWorldSelectMenu::f, menu, _1) with f(Variant*)
void NativeWorldSelectMenu_BindVariant_Manage(void* in, void* out, std::uint32_t op) {
    ManageInPlace<0x140be7c90, 24>(in, out, op);
}

// 0x140190070: manager for NativeWorldSelectMenu::PresentLuaReplacement(...)::{lambda(Variant*)#1}
void NativeWorldSelectMenu_PresentLuaReplacementLambda_Manage(void* in, void* out, std::uint32_t op) {
    ManageInPlace<0x140be7c80, 8>(in, out, op);
}

}  // namespace proton

GB_HOOK(0x14018ff40, proton::sub_14018ff40)
GB_HOOK(0x14018ff50, proton::NativeWorldSelectMenu_BindVariantList_Manage)
GB_HOOK(0x14018ffe0, proton::NativeWorldSelectMenu_BindVariant_Manage)
GB_HOOK(0x140190070, proton::NativeWorldSelectMenu_PresentLuaReplacementLambda_Manage)
