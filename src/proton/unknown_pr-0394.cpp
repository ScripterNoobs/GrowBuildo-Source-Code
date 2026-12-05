// Batch pr-0394 (index 393): small Proton helpers next to the GUI components.
//   0x14061f5a0: trivial override returning 0.  (The one-byte `ret` stubs
//       0x14061f5b0/5e0/630/680 are too small to patch and are skipped.)
//   0x14061f5f0, 0x14061f610, 0x14061f640, 0x14061f660: boost::function
//       invokers for boost::bind(&C::f, obj, _1) (Itanium member-function
//       pointer {ptr, adj} + object in the function buffer).
//   0x14061f6c0, 0x14061f6f0: atexit destructors of two static std::strings
//       (0x140df0ca0, 0x140df0c80).
//   0x14061faf0, 0x14061fc10: complete / deleting destructor of the class
//       with vtable 0x140bedca0 (no RTTI): releases two handles through the
//       object returned by sub_14030d300 (vtable slot +0x30), then four strings.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../include_pending/batch_393_types.hpp"

using namespace proton::b393;

extern "C" {
void* sub_14030d300();                          // owner of the handles released below
void sub_1404b42f0(void* obj, std::uint64_t h);  // default (empty) implementation of that slot
}

namespace proton {

// 0x14061f5a0: returns 0.
std::uint64_t unknown_pr0394_ret0_5a0() { return 0; }

namespace {
// boost::detail::function::void_function_obj_invoker1 for
// bind_t<void, mf1<void, C, A>, list2<value<C*>, arg<1>>>.
inline void InvokeBoundMemFn(std::uint64_t* buf, void* a1) {
    std::uint64_t ptr = buf[0];
    char* obj = reinterpret_cast<char*>(buf[2]) + buf[1];
    void* fn = reinterpret_cast<void*>(ptr);
    if ((ptr & 1) != 0) fn = *reinterpret_cast<void**>(*reinterpret_cast<char**>(obj) + ptr - 1);
    reinterpret_cast<void (*)(void*, void*)>(fn)(obj, a1);
}
}  // namespace

// 0x14061f5f0
void unknown_pr0394_invoke_5f0(std::uint64_t* buf, void* a1) { InvokeBoundMemFn(buf, a1); }
// 0x14061f610
void unknown_pr0394_invoke_610(std::uint64_t* buf, void* a1) { InvokeBoundMemFn(buf, a1); }
// 0x14061f640
void unknown_pr0394_invoke_640(std::uint64_t* buf, void* a1) { InvokeBoundMemFn(buf, a1); }
// 0x14061f660
void unknown_pr0394_invoke_660(std::uint64_t* buf, void* a1) { InvokeBoundMemFn(buf, a1); }

// 0x14061f6c0: atexit destructor of the static std::string at 0x140df0ca0.
void unknown_pr0394_static_str_dtor_6c0() { DisposeStr(GB_GP(RawStr, 0x140df0ca0)); }
// 0x14061f6f0: atexit destructor of the static std::string at 0x140df0c80.
void unknown_pr0394_static_str_dtor_6f0() { DisposeStr(GB_GP(RawStr, 0x140df0c80)); }

namespace {
inline void ReleaseHandle(std::uint64_t h) {
    void* o = sub_14030d300();
    auto f = GB_VCALL(void(void*, std::uint64_t), o, 0x30);
    if (reinterpret_cast<void*>(f) != reinterpret_cast<void*>(&sub_1404b42f0)) f(o, h);
}

inline void UnknownBedcb0_DtorBody(UnknownBedcb0* self) {
    self->vtable = GB_G(char*, 0x140d07e30) + 0x10;
    if (self->handle_90 != 0) {
        ReleaseHandle(self->handle_90);
        self->handle_90 = 0;
    }
    if (self->handle_98 != 0) ReleaseHandle(self->handle_98);
    DisposeStr(&self->str_68);
    DisposeStr(&self->str_48);
    DisposeStr(&self->str_28);
    DisposeStr(&self->str_08);
}
}  // namespace

// 0x14061faf0: complete destructor.
void UnknownBedcb0_Dtor(UnknownBedcb0* self) { UnknownBedcb0_DtorBody(self); }

// 0x14061fc10: deleting destructor (0xb8 bytes).
void UnknownBedcb0_DeletingDtor(UnknownBedcb0* self) {
    UnknownBedcb0_DtorBody(self);
    sub_140af1ff0(self, 0xb8);
}

}  // namespace proton

GB_HOOK(0x14061f5a0, proton::unknown_pr0394_ret0_5a0)
GB_HOOK(0x14061f5f0, proton::unknown_pr0394_invoke_5f0)
GB_HOOK(0x14061f610, proton::unknown_pr0394_invoke_610)
GB_HOOK(0x14061f640, proton::unknown_pr0394_invoke_640)
GB_HOOK(0x14061f660, proton::unknown_pr0394_invoke_660)
GB_HOOK(0x14061f6c0, proton::unknown_pr0394_static_str_dtor_6c0)
GB_HOOK(0x14061f6f0, proton::unknown_pr0394_static_str_dtor_6f0)
GB_HOOK(0x14061faf0, proton::UnknownBedcb0_Dtor)
GB_HOOK(0x14061fc10, proton::UnknownBedcb0_DeletingDtor)
