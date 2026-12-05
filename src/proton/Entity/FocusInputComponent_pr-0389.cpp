// Batch pr-0389 (batch index 388): Proton shared/Entity/FocusInputComponent.cpp
//
//   0x140604450  FocusInputComponent::OnInput(VariantList*)
//   0x140604520  FocusInputComponent::OnAdd(Entity*)
//   0x140604b80  FocusInputComponent::LinkMoveMessages(VariantList*)
//   0x140604ed0  FocusInputComponent::OnInputRaw(VariantList*)
//   0x140604fd0  FocusInputComponent::LinkRawMessages(VariantList*)
//   0x140606640  FocusInputComponent::~FocusInputComponent()
//
// Translated from the disassembly.  BaseApp signals: m_sig_input impl at
// app+0x10, m_sig_input_move impl at app+0x28, m_sig_raw_keyboard impl at
// app+0x118; GetInputMode() is app+0x848.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_388_types.hpp"

extern "C" {
// Entity::CallFunctionRecursivelyWithUpdatedVarBackwards (const-propagated:
// var index 1, RECURSIVE_VAR_OP_SUBTRACTION_PLUS_ALIGNMENT_OFFSET)
void sub_1405ec030(void* ent, gt::enet::RawString* fn, void* vl, gt::enet::RawString* var);
// Entity::CallFunctionRecursively(const string&, VariantList*)
void sub_1405e9390(void* ent, gt::enet::RawString* fn, void* vl);
}

namespace proton {

using namespace proton::b388;

// 0x140604450
void FocusInputComponent_OnInput(char* self, void* vl)
{
    char* parent = F<char*>(self, 0x38);
    LStr var;
    StrLit(&var.s, "pos2d", 5);
    LStr fn;
    StrLit(&fn.s, "OnInput", 7);
    sub_1405ec030(parent, &fn.s, vl, &var.s);
    fn.release();
    var.release();
}

// 0x140604520
void FocusInputComponent_OnAdd(char* self, char* ent)
{
    F<char*>(self, 0x38) = ent;
    std::uint32_t mode;
    {
        LStr name;
        StrLit(&name.s, "mode", 4);
        Variant388* v = static_cast<Variant388*>(sub_1405cfad0(self + 0x40, &name.s));
        mode = *VarU32(v);
        name.release();
    }
    if (mode == 0) {  // MODE_START_NORMAL: GetBaseApp()->m_sig_input.connect(1, bind(&OnInput, this, _1))
        char* app = sub_140008d50();
        Slot388 slot;
        SlotBuildFn(&slot, 0x140c902f0, GB_GP(void, 0x140604450), self, &sub_1400ab140);
        SlotTrackInline(&slot, self);
        {
            OnUnwind gs{[&] { sub_1400040b0(&slot); }};
            std::int32_t group = 1;
            alignas(16) std::uint64_t conn[2];
            sub_140097750(conn, F<void*>(app, 0x10), &group, &slot);
            if (void* pn = reinterpret_cast<void*>(conn[1])) sub_140001ae0(pn);
            gs.disarm();
        }
        sub_1400040b0(&slot);
    }
    {
        LStr name;
        StrLong(&name.s, "LinkMoveMessages", 16);
        char* fo = sub_1405cff00(self + 0x40, &name.s);
        Slot388 slot;
        SlotBuildFn(&slot, 0x140c902f0, GB_GP(void, 0x140604b80), self, &sub_1400ab140);
        {
            OnUnwind gs{[&] { sub_1400040b0(&slot); }};
            sub_140001b10(&slot, self + 0x8);
            std::int32_t group = 1;
            alignas(16) std::uint64_t conn[2];
            sub_140097750(conn, F<void*>(fo, 0x18), &group, &slot);
            if (void* pn = reinterpret_cast<void*>(conn[1])) WeakRelease(pn, GB_GP(char, 0x1400014a0));
            gs.disarm();
        }
        sub_1400040b0(&slot);
        name.release();
    }
    {
        LStr name;
        StrLit(&name.s, "LinkRawMessages", 15);
        char* fo = sub_1405cff00(self + 0x40, &name.s);
        Slot388 slot;
        SlotBuildFn(&slot, 0x140c902f0, GB_GP(void, 0x140604fd0), self, &sub_1400ab140);
        {
            OnUnwind gs{[&] { sub_1400040b0(&slot); }};
            sub_140001b10(&slot, self + 0x8);
            std::int32_t group = 1;
            alignas(16) std::uint64_t conn[2];
            sub_140097750(conn, F<void*>(fo, 0x18), &group, &slot);
            if (void* pn = reinterpret_cast<void*>(conn[1])) WeakRelease(pn, GB_GP(char, 0x1400014a0));
            gs.disarm();
        }
        sub_1400040b0(&slot);
        name.release();
    }
}

// 0x140604b80
void FocusInputComponent_LinkMoveMessages(char* self)
{
    if (F<std::int32_t>(sub_140008d50(), 0x848) != 1) return;  // INPUT_MODE_SEPARATE_MOVE_TOUCHES
    char* app = sub_140008d50();
    Slot388 slot;
    SlotBuildFn(&slot, 0x140c902f0, GB_GP(void, 0x140604450), self, &sub_1400ab140);
    SlotTrackInline(&slot, self);
    {
        OnUnwind gs{[&] { sub_1400040b0(&slot); }};
        std::int32_t group = 1;
        alignas(16) std::uint64_t conn[2];
        sub_140097750(conn, F<void*>(app, 0x28), &group, &slot);
        if (void* pn = reinterpret_cast<void*>(conn[1])) sub_140001ae0(pn);
        gs.disarm();
    }
    sub_1400040b0(&slot);
}

// 0x140604ed0
void FocusInputComponent_OnInputRaw(char* self, void* vl)
{
    char* parent = F<char*>(self, 0x38);
    LStr fn;
    StrLit(&fn.s, "OnInputRaw", 10);
    sub_1405e9390(parent, &fn.s, vl);
    fn.release();
}

// 0x140604fd0
void FocusInputComponent_LinkRawMessages(char* self)
{
    char* app = sub_140008d50();
    Slot388 slot;
    SlotBuildFn(&slot, 0x140c902f0, GB_GP(void, 0x140604ed0), self, &sub_1400ab140);
    SlotTrackInline(&slot, self);
    std::int32_t group = 1;
    ConnectLocked(F<void*>(app, 0x118), &group, &slot, GB_G(void*, 0x140d05610));
}

// 0x140606640
void FocusInputComponent_dtor(void* self)
{
    F<std::uintptr_t>(self, 0) = GB_G(std::uintptr_t, 0x140d07eb0) + 0x10;
    sub_1405ed160(self);
}

}  // namespace proton

GB_HOOK(0x140604450, proton::FocusInputComponent_OnInput)
GB_HOOK(0x140604520, proton::FocusInputComponent_OnAdd)
GB_HOOK(0x140604b80, proton::FocusInputComponent_LinkMoveMessages)
GB_HOOK(0x140604ed0, proton::FocusInputComponent_OnInputRaw)
GB_HOOK(0x140604fd0, proton::FocusInputComponent_LinkRawMessages)
GB_HOOK(0x140606640, proton::FocusInputComponent_dtor)
