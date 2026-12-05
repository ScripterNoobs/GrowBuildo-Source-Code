// Batch pr-0389 (batch index 388): Proton shared/Entity/FocusRenderComponent.cpp
//
//   0x140605630  FocusRenderComponent::OnRender(VariantList*)
//   0x140606660  FocusRenderComponent::~FocusRenderComponent()
//   0x1406081f0  FocusRenderComponent::OnAdd(Entity*)
//
// Translated from the disassembly.  BaseApp m_sig_render impl at app+0x70,
// connected with *m_pPriority as group through the inlined
// signal_impl::connect (garbage_collecting_lock).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_388_types.hpp"

extern "C" {
// Entity::CallFunctionRecursivelyWithUpdatedVar (const-propagated: var
// index 0, RECURSIVE_VAR_OP_ADDITION_PLUS_ALIGNMENT_OFFSET)
void sub_1405ec2b0(void* ent, gt::enet::RawString* fn, void* vl, gt::enet::RawString* var);
}

namespace proton {

using namespace proton::b388;

// 0x140605630
void FocusRenderComponent_OnRender(char* self, void* vl)
{
    char* parent = F<char*>(self, 0x38);
    LStr var;
    StrLit(&var.s, "pos2d", 5);
    LStr fn;
    StrLit(&fn.s, "OnRender", 8);
    sub_1405ec2b0(parent, &fn.s, vl, &var.s);
    fn.release();
    var.release();
}

// 0x140606660
void FocusRenderComponent_dtor(void* self)
{
    F<std::uintptr_t>(self, 0) = GB_G(std::uintptr_t, 0x140d07ef0) + 0x10;
    sub_1405ed160(self);
}

// 0x1406081f0
void FocusRenderComponent_OnAdd(char* self, char* ent)
{
    F<char*>(self, 0x38) = ent;
    {
        Variant388 def;
        VarTempInit(&def, 9, 0);  // int32(INTERPOLATE_LINEAR)
        OnUnwind gd{[&] { sub_140622750(&def); }};
        {
            LStr name;
            StrLit(&name.s, "priority", 8);
            Variant388* v = static_cast<Variant388*>(sub_1405cf700(self + 0x40, &name.s, &def));
            F<std::int32_t*>(self, 0x98) = VarI32(v);  // m_pPriority
            name.release();
        }
        gd.disarm();
        sub_140622750(&def);
    }
    char* app = sub_140008d50();
    Slot388 slot;
    SlotBuildFn(&slot, 0x140c902d0, GB_GP(void, 0x140605630), self, &sub_1400ab140);
    SlotTrackInline(&slot, self);
    std::int32_t* group = F<std::int32_t*>(self, 0x98);
    ConnectLocked(F<void*>(app, 0x70), group, &slot, GB_GP(char, 0x1400014a0));
}

}  // namespace proton

GB_HOOK(0x140605630, proton::FocusRenderComponent_OnRender)
GB_HOOK(0x140606660, proton::FocusRenderComponent_dtor)
GB_HOOK(0x1406081f0, proton::FocusRenderComponent_OnAdd)
