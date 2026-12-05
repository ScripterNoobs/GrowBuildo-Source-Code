// Batch pr-0396 (index 395): Proton shared/util/Variant.cpp
//
//   0x140627e00  Variant::Set(const std::string&)
//   0x140627f00  Variant::Set(const Variant&)
//
// Translated from the assembly (rebuild-asm chunk 140623a30.asm lines
// 3485..3503, 3555..3653).  Set(const Variant&) is the upstream switch whose
// per-type setters fire m_sig_onChanged and which then fires it once more;
// types 0 and >9 only fire once (jump table 0x140c91c10).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_395_types.hpp"

namespace proton {

using namespace proton::b395;

// 0x140627e00: Variant::Set(const string&)
void Variant_SetString(Variant* self, const RawStr* s) {
    self->type = 2;
    sub_140ad2440(&self->str, s);
    void* sig = self->sig_on_changed;
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), self);
}

// 0x140627f00: Variant::Set(const Variant&)
void Variant_SetVariant(Variant* self, const Variant* v) {
    switch (static_cast<std::uint32_t>(v->type)) {
        case 1:
            self->type = 1;
            GB_FIELD(float, self->var, 0) = GB_FIELD(float, v->var, 0);
            break;
        case 2:
            Variant_SetString(self, &v->str);
            FireChanged(self);
            return;
        case 3:
            self->type = 3;
            GB_FIELD(std::uint64_t, self->var, 0) = GB_FIELD(std::uint64_t, v->var, 0);
            break;
        case 4:
            self->type = 4;
            GB_FIELD(std::uint64_t, self->var, 0) = GB_FIELD(std::uint64_t, v->var, 0);
            GB_FIELD(float, self->var, 8) = GB_FIELD(float, v->var, 8);
            break;
        case 5:
            self->type = 5;
            GB_FIELD(std::uint32_t, self->var, 0) = GB_FIELD(std::uint32_t, v->var, 0);
            break;
        case 6:
            self->type = 6;
            self->pvoid = v->pvoid;
            break;
        case 7:
            self->type = 7;
            self->pvoid = v->pvoid;
            break;
        case 8: {
            std::uint8_t tmp[16];
            std::memcpy(tmp, v->var, 16);
            self->type = 8;
            std::memcpy(self->var, tmp, 16);
            break;
        }
        case 9:
            self->type = 9;
            GB_FIELD(std::uint32_t, self->var, 0) = GB_FIELD(std::uint32_t, v->var, 0);
            break;
        default:
            FireChanged(self);
            return;
    }
    // per-type setter fires, then Set(const Variant&) fires again
    if (self->sig_on_changed == nullptr) return;
    FireChanged(self);
    FireChanged(self);
}

}  // namespace proton

GB_HOOK(0x140627e00, proton::Variant_SetString)
GB_HOOK(0x140627f00, proton::Variant_SetVariant)
