// Batch pr-0393 (batch index 392): Proton shared/Entity/UnderlineRenderComponent.cpp
//
//   0x1406162a0  UnderlineRenderComponent::~UnderlineRenderComponent()  (complete)
//   0x140615d20  UnderlineRenderComponent::~UnderlineRenderComponent()  (deleting, size 0xd8)
//   0x140615e00  UnderlineRenderComponent::OnRender(VariantList*)
//
// Translated from the disassembly (rebuild-asm chunk 14060bdd0.asm, lines 8725, 8779,
// 9043); Hex-Rays (8 warnings, wrong DrawLine arguments) and upstream Proton used as
// hints.  Inlined: Variant::GetVector2, SetupOrtho's guard, PopRotationMatrix.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_392_types.hpp"

extern "C" {
void sub_1405ed160(void* self);                                      // EntityComponent::~EntityComponent
void sub_140af1ff0(void* p, std::uint64_t n);                        // operator delete(void*, size_t)
void sub_140088ca0(void* sig_impl, void* variant);                   // Variant onChanged signal call
void sub_1405c4ab0();                                                // SetupOrtho (body)
void sub_1405c48a0(float rotation, const proton::Vec2Raw392* pt);    // PushRotationMatrix
std::uint32_t sub_1405c4590(std::uint32_t c1, std::uint32_t c2, float alpha);   // ColorCombine
void sub_1405c4ed0(std::uint32_t rgba, float ax, float ay, float bx, float by, float width); // DrawLine
__declspec(dllimport) void __stdcall glPopMatrix();
}

namespace proton {

namespace {

template <typename T>
inline T& At(void* p, std::uintptr_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p) + off);
}

inline void SetUnderlineVtable(void* self) {
    At<char*>(self, 0) = GB_G(char*, 0x140d07f40) + 0x10;
}

}  // namespace

// 0x1406162a0
void UnderlineRenderComponent_Dtor(void* self) {
    SetUnderlineVtable(self);
    sub_1405ed160(self);
}

// 0x140615d20
void UnderlineRenderComponent_DeletingDtor(void* self) {
    SetUnderlineVtable(self);
    sub_1405ed160(self);
    sub_140af1ff0(self, 0xd8);
}

// 0x140615e00
void UnderlineRenderComponent_OnRender(void* self, VariantRaw392* pVList) {
    Vec2Raw392* pPos = At<Vec2Raw392*>(self, 0x98);
    VariantRaw392* v = &pVList[0];
    Vec2Raw392 var;
    if (v->type == 0) {
        void* sig = v->sig_on_changed;
        v->type = 3;
        At<std::uint64_t>(v->var, 0) = 0;
        if (sig != nullptr) {
            sub_140088ca0(*reinterpret_cast<void**>(static_cast<char*>(sig) + 8), v);
            var = At<Vec2Raw392>(v->var, 0);
        } else {
            var.x = 0.0f;
            var.y = 0.0f;
        }
    } else {
        var = At<Vec2Raw392>(v->var, 0);
    }

    float alpha = *At<float*>(self, 0xb8);
    if (!(alpha > 0.0f)) return;

    Vec2Raw392 pos = *pPos;
    float fx = pos.x + var.x;
    float fy = pos.y + var.y;

    if (*At<float*>(self, 0xd0) != 0.0f) {
        if (*GB_G(std::uint8_t*, 0x140d09950) != 0) sub_1405c4ab0();
        float rot = *At<float*>(self, 0xd0);
        Vec2Raw392 rotPt;
        rotPt.x = fx;
        rotPt.y = fy;
        sub_1405c48a0(rot, &rotPt);
        fy = fy - fy;
        fx = fx - fx;
        alpha = *At<float*>(self, 0xb8);
    }

    std::uint32_t colorMod = *At<std::uint32_t*>(self, 0xb0);
    std::uint32_t color0 = *At<std::uint32_t*>(self, 0xa8);
    std::uint32_t color = sub_1405c4590(color0, colorMod, alpha);
    Vec2Raw392* pSize = At<Vec2Raw392*>(self, 0xa0);
    float by = (pSize->y + fy) + GB_G(float, 0x140c917c0);
    float bx = pSize->x + fx;
    sub_1405c4ed0(color, fx, by, bx, by, 2.0f);

    if (*At<float*>(self, 0xd0) != 0.0f) {
        // PopRotationMatrix()
        if (*GB_G(std::uint8_t*, 0x140d098c0) != 0) {
            char* base = GB_G(char*, 0x140d04970);
            std::int64_t idx = At<std::int32_t>(base, 0x100c);
            char* e = base + idx * 0x804;
            std::int32_t cnt = At<std::int32_t>(e, 0x804);
            if (cnt > 0) At<std::int32_t>(e, 0x804) = cnt - 1;
        } else {
            glPopMatrix();
        }
    }
}

}  // namespace proton

GB_HOOK(0x1406162a0, proton::UnderlineRenderComponent_Dtor)
GB_HOOK(0x140615d20, proton::UnderlineRenderComponent_DeletingDtor)
GB_HOOK(0x140615e00, proton::UnderlineRenderComponent_OnRender)
