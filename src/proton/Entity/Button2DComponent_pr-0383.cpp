// Batch pr-0383 (index 382): Proton Button2DComponent / BlinkComponent pieces
// (shared/Entity/Button2DComponent.cpp, BlinkComponent.cpp): the destructors,
// the boost::signals2::slot<void(VariantList*)> constructor instantiated for a
// boost::bind(&Button2DComponent::..., this, _1) object (with automatic
// tracking of the bound component), and the boost::function managers of the
// bound objects.  Translated from the assembly (out/cache/text.dis
// 0x1405f9b00..0x1405f9cfc, 0x1405fa780..0x1405fa924), cross-checked with
// Hex-Rays; the landing pads of the slot constructor are reproduced with
// guards.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_382_types.hpp"

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);       // operator delete(void*, size_t)
bool sub_140a847f0(const void* a, const void* b);      // std::type_info::operator==
void sub_1405ed160(void* comp);                        // EntityComponent::~EntityComponent
void sub_1400ab140(void* src_fn, void* dst_fn);        // boost::function<void(VariantList*)> move/assign
void sub_140088600(void* slot, void* tracked);         // slot_base: push tracked void_weak_ptr_variant
void sub_140088570(void* tracked);                     // ~void_weak_ptr_variant
void sub_140078310(void* tracked_vec);                 // ~vector<void_weak_ptr_variant>
void sub_140001ae0(void* counted);                     // sp_counted_base::weak_release
}

namespace proton {

namespace {

// boost::function vtable pointer with the "trivially copyable" low bit;
// manager in slot 0.  Destroy (op 2) the functor stored at `functor`.
inline void DestroyBoostFunction(std::uint64_t vt, void* functor) {
    if (vt == 0 || (vt & 1) != 0) return;
    using Mgr = void (*)(void*, void*, std::int32_t);
    Mgr m = *reinterpret_cast<Mgr*>(vt & ~static_cast<std::uint64_t>(1));
    if (m != nullptr) m(functor, functor, 2);
}

inline void BindManager(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op,
                        const void* tinfo) {
    if (op != 4) {
        if (op <= 1) {
            out[0] = in[0];
            out[1] = in[1];
            out[2] = in[2];
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            bool same = sub_140a847f0(reinterpret_cast<const void*>(out[0]), tinfo);
            out[0] = same ? reinterpret_cast<std::uint64_t>(in) : 0;
            return;
        }
    }
    out[0] = reinterpret_cast<std::uint64_t>(tinfo);
    GB_FIELD(std::uint16_t, out, 0x8) = 0;
}

// slot layout: +0x00 vector<void_weak_ptr_variant> tracked (begin/end/cap),
// +0x18 boost::function vtable, +0x20 functor (24 bytes).
struct SlotMemberGuard {
    char* slot;
    bool armed;
    ~SlotMemberGuard() {
        if (!armed) return;
        DestroyBoostFunction(GB_FIELD(std::uint64_t, slot, 0x18), slot + 0x20);
        sub_140078310(slot);
    }
};

struct TempFunction {
    std::uint64_t vt;        // +0x00
    std::uint64_t functor[3];  // +0x08
};

struct TempFunctionGuard {
    TempFunction* f;
    bool armed;
    ~TempFunctionGuard() {
        if (armed) DestroyBoostFunction(f->vt, f->functor);
    }
};

// void_weak_ptr_variant on the stack: which (int) + storage (px, pn).
struct TrackedVariant {
    std::int32_t which;    // +0x00
    std::uint32_t pad_04;
    void* px;              // +0x08
    void* pn;              // +0x10
};

struct TrackedVariantGuard {
    TrackedVariant* v;
    bool armed;
    ~TrackedVariantGuard() {
        if (armed) sub_140088570(v);
    }
};

}  // namespace

// BlinkComponent::~BlinkComponent() (deleting destructor, object size 0xb0)
void BlinkComponent_DeletingDestructor(void* self) {
    GB_FIELD(char*, self, 0) = GB_G(char*, 0x140d07e50) + 0x10;  // vtable for BlinkComponent
    sub_1405ed160(self);
    sub_140af1ff0(self, 0xb0);
}

// Button2DComponent::~Button2DComponent() (complete object destructor)
void Button2DComponent_Destructor(void* self) {
    GB_FIELD(void*, self, 0) = GB_GP(char, 0x140c8f790);  // vtable for Button2DComponent
    sub_1405ed160(self);
}

// Button2DComponent::~Button2DComponent() (deleting destructor, object size 0x128)
void Button2DComponent_DeletingDestructor(void* self) {
    GB_FIELD(void*, self, 0) = GB_GP(char, 0x140c8f790);
    sub_1405ed160(self);
    sub_140af1ff0(self, 0x128);
}

// boost::signals2::slot<void(VariantList*), boost::function<void(VariantList*)>>::slot(
//     const boost::_bi::bind_t<void, mf1<void, Button2DComponent, VariantList*>, ...>&)
void Button2D_SlotFromBind(char* slot, const std::uint64_t* bind) {
    GB_FIELD(std::uint64_t, slot, 0x00) = 0;
    GB_FIELD(std::uint64_t, slot, 0x08) = 0;
    GB_FIELD(std::uint64_t, slot, 0x10) = 0;
    GB_FIELD(std::uint64_t, slot, 0x18) = 0;
    SlotMemberGuard members{slot, true};

    TempFunction tmp;
    tmp.functor[0] = bind[0];
    tmp.functor[1] = bind[1];
    tmp.functor[2] = bind[2];
    tmp.vt = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x140c8f760)) | 1;
    {
        TempFunctionGuard tg{&tmp, true};
        sub_1400ab140(&tmp, slot + 0x18);
        tg.armed = false;
    }
    DestroyBoostFunction(tmp.vt, tmp.functor);

    char* obj = reinterpret_cast<char*>(bind[2]);
    if (obj != nullptr) {
        // track(trackable): weak_ptr<trackable_pointee> from the object's
        // trackable shared_ptr at +0x08/+0x10
        void* px = GB_FIELD(void*, obj, 0x08);
        void* pn = GB_FIELD(void*, obj, 0x10);
        if (pn != nullptr) {
            __atomic_fetch_add(reinterpret_cast<std::int32_t*>(static_cast<char*>(pn) + 0xc), 1,
                               __ATOMIC_SEQ_CST);
        }
        TrackedVariant tv;
        tv.px = px;
        tv.pn = pn;
        tv.which = 0;
        {
            TrackedVariantGuard vg{&tv, true};
            sub_140088600(slot, &tv);
            vg.armed = false;
        }
        std::int32_t w = tv.which ^ (tv.which >> 31);
        if (w == 1) {
            if (tv.pn != nullptr) sub_140001ae0(tv.pn);
        } else if (w == 2) {
            void* fo = tv.px;
            if (fo != nullptr) GB_VCALL(void(void*), fo, 0x8)(fo);
        } else {
            if (tv.pn != nullptr) sub_140001ae0(tv.pn);
        }
    }
    members.armed = false;
}

// functor_manager<bind_t<void, mf1<void, BlinkComponent, VariantList*>, ...>>::manage
void Blink_BindVListManager(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BindManager(in, out, op, GB_GP(const char, 0x140c8f7b0));
}
// functor_manager<bind_t<void, mf1<void, Button2DComponent, VariantList*>, ...>>::manage
void Button2D_BindVListManager(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BindManager(in, out, op, GB_GP(const char, 0x140c8f748));
}
// functor_manager<bind_t<void, mf1<void, Button2DComponent, Variant*>, ...>>::manage
void Button2D_BindVariantManager(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BindManager(in, out, op, GB_GP(const char, 0x140c8f738));
}

}  // namespace proton

GB_HOOK(0x1405f9b00, proton::BlinkComponent_DeletingDestructor)
GB_HOOK(0x1405f9b30, proton::Button2DComponent_Destructor)
GB_HOOK(0x1405f9b40, proton::Button2DComponent_DeletingDestructor)
GB_HOOK(0x1405f9b70, proton::Button2D_SlotFromBind)
GB_HOOK(0x1405fa780, proton::Blink_BindVListManager)
GB_HOOK(0x1405fa810, proton::Button2D_BindVListManager)
GB_HOOK(0x1405fa8a0, proton::Button2D_BindVariantManager)
