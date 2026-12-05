// Batch gt-0205: boost::function functor managers (boost::detail::function::
// functor_manager<F>::manage) instantiated for dialog / Lua-dialog callbacks.
// Operation codes (boost functor_manager_operation_type):
//   0 clone, 1 move, 2 destroy, 3 check_functor_type, 4 get_functor_type.
// The functors are stored in place in function_buffer.  The type_info
// addresses are the original typeinfo objects (pointer identity matters).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

// bool operator==(const type_info&, const type_info&)-style comparison helper.
extern "C" bool sub_140a847f0(const void* a, const void* b);

namespace gt::ui {
namespace {

// Shared tail for op 3 / op 4 (and every op value outside 0..3, matching the
// original's fall-through to the get_functor_type path).
inline void ManageTypeOps(void* in, std::uint8_t* out, std::uint32_t op,
                          const void* ti) {
    if (op == 3) {
        bool same = sub_140a847f0(*reinterpret_cast<const void* const*>(out), ti);
        *reinterpret_cast<void**>(out) = same ? in : nullptr;
        return;
    }
    *reinterpret_cast<const void**>(out) = ti;
    *reinterpret_cast<std::uint16_t*>(out + 8) = 0;  // const_qualified, volatile_qualified
}

// In-place trivially copyable functor of 8 bytes (lambdas capturing one pointer).
inline void Manage8(void* in, std::uint8_t* out, std::uint32_t op, const void* ti) {
    if (op == 4) { ManageTypeOps(in, out, 4, ti); return; }
    if (op <= 1) {  // clone / move: plain copy
        *reinterpret_cast<std::uint64_t*>(out) = *reinterpret_cast<const std::uint64_t*>(in);
        return;
    }
    if (op == 2) return;  // destroy: trivial
    ManageTypeOps(in, out, op, ti);
}

// In-place trivially copyable functor of 24 bytes (boost::bind of mf1 + object).
inline void Manage24(void* in, std::uint8_t* out, std::uint32_t op, const void* ti) {
    if (op == 4) { ManageTypeOps(in, out, 4, ti); return; }
    if (op <= 1) {
        std::uint8_t lo[16];
        std::memcpy(lo, in, 16);
        std::memcpy(out, lo, 16);
        *reinterpret_cast<std::uint64_t*>(out + 0x10) =
            *reinterpret_cast<const std::uint64_t*>(static_cast<std::uint8_t*>(in) + 0x10);
        return;
    }
    if (op == 2) return;
    ManageTypeOps(in, out, op, ti);
}

}  // namespace

// 0x1402c2630: gt::DialogViewportFollow::OnAdd(Entity*)::{lambda(Entity*)#1}
void ManageFunctor_1402c2630(void* in, std::uint8_t* out, std::uint32_t op) {
    Manage8(in, out, op, GB_GP(const void, 0x140c19ad0));
}
// 0x1402c26b0: bind_t<mf1<void,gt::DialogViewportFollow,Variant*>, ...>
void ManageFunctor_1402c26b0(void* in, std::uint8_t* out, std::uint32_t op) {
    Manage24(in, out, op, GB_GP(const void, 0x140c19ac0));
}
// 0x1402c2740: bind_t<mf1<void,gt::ClientLuaDialogDefaultFrame,VariantList*>, ...>
void ManageFunctor_1402c2740(void* in, std::uint8_t* out, std::uint32_t op) {
    Manage24(in, out, op, GB_GP(const void, 0x140c19ab0));
}
// 0x1402c27d0: bind_t<mf1<void,gt::ClientLuaDialogDefaultBitmapFrame,VariantList*>, ...>
void ManageFunctor_1402c27d0(void* in, std::uint8_t* out, std::uint32_t op) {
    Manage24(in, out, op, GB_GP(const void, 0x140c19aa0));
}
// 0x1402c2860: bind_t<mf1<void,(anon)::LuaDialogSkinRender,VariantList*>, ...>
void ManageFunctor_1402c2860(void* in, std::uint8_t* out, std::uint32_t op) {
    Manage24(in, out, op, GB_GP(const void, 0x140c19a90));
}
// 0x1402c28f0: bind_t<mf1<void,(anon)::LuaDialogCloseRender,VariantList*>, ...>
void ManageFunctor_1402c28f0(void* in, std::uint8_t* out, std::uint32_t op) {
    Manage24(in, out, op, GB_GP(const void, 0x140c19a80));
}
// 0x1402c2980: bind_t<mf1<void,NativeGenericDialog,VariantList*>, ...>
void ManageFunctor_1402c2980(void* in, std::uint8_t* out, std::uint32_t op) {
    Manage24(in, out, op, GB_GP(const void, 0x140c199f0));
}

// 0x1402c2a10: manager for a plain function pointer (manage_ptr): move nulls
// the source, destroy nulls the destination.  The type_info pointer is loaded
// from the data slot at 0x140d069d0.
void ManageFunctor_1402c2a10(void** in, std::uint8_t* out, std::uint32_t op) {
    const void* ti = GB_G(const void*, 0x140d069d0);
    if (op == 4) { ManageTypeOps(in, out, 4, ti); return; }
    switch (op) {
    case 0:
        *reinterpret_cast<void**>(out) = *in;
        return;
    case 1:
        *reinterpret_cast<void**>(out) = *in;
        *in = nullptr;
        return;
    case 2:
        *reinterpret_cast<void**>(out) = nullptr;
        return;
    case 3:
        ManageTypeOps(in, out, 3, GB_G(const void*, 0x140d069d0));
        return;
    default:
        ManageTypeOps(in, out, op, GB_G(const void*, 0x140d069d0));
        return;
    }
}

// 0x1402c2ac0: NativeGenericDialog::Build(...)::{lambda(VariantList*)#1}
void ManageFunctor_1402c2ac0(void* in, std::uint8_t* out, std::uint32_t op) {
    Manage8(in, out, op, GB_GP(const void, 0x140c199e0));
}
// 0x1402c2b40: NativeGenericDialog::CloseInternal(bool,bool,bool)::{lambda(bool)#1}
void ManageFunctor_1402c2b40(void* in, std::uint8_t* out, std::uint32_t op) {
    Manage8(in, out, op, GB_GP(const void, 0x140c199c0));
}
// 0x1402c2bc0: CloseInternal::{lambda(unsigned int)#1}
void ManageFunctor_1402c2bc0(void* in, std::uint8_t* out, std::uint32_t op) {
    Manage8(in, out, op, GB_GP(const void, 0x140c199b0));
}
// 0x1402c2c40: CloseInternal::{lambda(std::string const&)#1}
void ManageFunctor_1402c2c40(void* in, std::uint8_t* out, std::uint32_t op) {
    Manage8(in, out, op, GB_GP(const void, 0x140c199a0));
}
// 0x1402c2cc0: CloseInternal::{lambda(std::string const&)#2}
void ManageFunctor_1402c2cc0(void* in, std::uint8_t* out, std::uint32_t op) {
    Manage8(in, out, op, GB_GP(const void, 0x140c19990));
}
// 0x1402c2d40: CloseInternal::{lambda(bool)#2}
void ManageFunctor_1402c2d40(void* in, std::uint8_t* out, std::uint32_t op) {
    Manage8(in, out, op, GB_GP(const void, 0x140c19980));
}
// 0x1402c2dc0: CloseInternal::{lambda(VariantList*)#1}
void ManageFunctor_1402c2dc0(void* in, std::uint8_t* out, std::uint32_t op) {
    Manage8(in, out, op, GB_GP(const void, 0x140c19970));
}
// 0x1402c2e40: CloseInternal::{lambda(CL_Vec2<float>)#1}
void ManageFunctor_1402c2e40(void* in, std::uint8_t* out, std::uint32_t op) {
    Manage8(in, out, op, GB_GP(const void, 0x140c19960));
}

}  // namespace gt::ui

GB_HOOK(0x1402c2630, gt::ui::ManageFunctor_1402c2630)
GB_HOOK(0x1402c26b0, gt::ui::ManageFunctor_1402c26b0)
GB_HOOK(0x1402c2740, gt::ui::ManageFunctor_1402c2740)
GB_HOOK(0x1402c27d0, gt::ui::ManageFunctor_1402c27d0)
GB_HOOK(0x1402c2860, gt::ui::ManageFunctor_1402c2860)
GB_HOOK(0x1402c28f0, gt::ui::ManageFunctor_1402c28f0)
GB_HOOK(0x1402c2980, gt::ui::ManageFunctor_1402c2980)
GB_HOOK(0x1402c2a10, gt::ui::ManageFunctor_1402c2a10)
GB_HOOK(0x1402c2ac0, gt::ui::ManageFunctor_1402c2ac0)
GB_HOOK(0x1402c2b40, gt::ui::ManageFunctor_1402c2b40)
GB_HOOK(0x1402c2bc0, gt::ui::ManageFunctor_1402c2bc0)
GB_HOOK(0x1402c2c40, gt::ui::ManageFunctor_1402c2c40)
GB_HOOK(0x1402c2cc0, gt::ui::ManageFunctor_1402c2cc0)
GB_HOOK(0x1402c2d40, gt::ui::ManageFunctor_1402c2d40)
GB_HOOK(0x1402c2dc0, gt::ui::ManageFunctor_1402c2dc0)
GB_HOOK(0x1402c2e40, gt::ui::ManageFunctor_1402c2e40)
