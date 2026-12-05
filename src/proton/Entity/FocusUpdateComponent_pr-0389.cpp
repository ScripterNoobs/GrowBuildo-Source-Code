// Batch pr-0389 (batch index 388): Proton shared/Entity/FocusUpdateComponent.cpp
//
//   0x140604f50  FocusUpdateComponent::OnUpdate(VariantList*)
//   0x140605300  FocusUpdateComponent::OnAdd(Entity*)
//   0x140606680  FocusUpdateComponent::~FocusUpdateComponent()
//
// Translated from the disassembly.  BaseApp m_sig_update impl at app+0x58,
// connected through the inlined signal_impl::connect (garbage_collecting_lock).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_388_types.hpp"

extern "C" {
// Entity::CallFunctionRecursively(const string&, VariantList*)
void sub_1405e9390(void* ent, gt::enet::RawString* fn, void* vl);
}

namespace proton {

using namespace proton::b388;

// 0x140604f50
void FocusUpdateComponent_OnUpdate(char* self, void* vl)
{
    char* parent = F<char*>(self, 0x38);
    LStr fn;
    StrLit(&fn.s, "OnUpdate", 8);
    sub_1405e9390(parent, &fn.s, vl);
    fn.release();
}

// 0x140605300
void FocusUpdateComponent_OnAdd(char* self, char* ent)
{
    F<char*>(self, 0x38) = ent;
    char* app = sub_140008d50();
    Slot388 slot;
    SlotBuildFn(&slot, 0x140c902b0, GB_GP(void, 0x140604f50), self, &sub_1400ab140);
    SlotTrackInline(&slot, self);
    std::int32_t group = 1;
    ConnectLocked(F<void*>(app, 0x58), &group, &slot, GB_G(void*, 0x140d05610));
}

// 0x140606680
void FocusUpdateComponent_dtor(void* self)
{
    F<std::uintptr_t>(self, 0) = GB_G(std::uintptr_t, 0x140d07f00) + 0x10;
    sub_1405ed160(self);
}

}  // namespace proton

GB_HOOK(0x140604f50, proton::FocusUpdateComponent_OnUpdate)
GB_HOOK(0x140605300, proton::FocusUpdateComponent_OnAdd)
GB_HOOK(0x140606680, proton::FocusUpdateComponent_dtor)
