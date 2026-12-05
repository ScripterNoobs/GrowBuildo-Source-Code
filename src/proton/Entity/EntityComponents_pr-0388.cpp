// Batch pr-0388 (index 387): Proton entity-component pieces
// (shared/Entity/Button2DComponent.cpp, BlinkComponent, FilterComponent,
// FilterInputComponent, FocusInput/Render/UpdateComponent, LogDisplayComponent):
// destructors, the Button2DComponent constructor, small setters/handlers,
// boost::bind invoker thunks and boost::function managers of bound objects.
// Translated from the assembly (rebuild-asm chunks/1405ffef0.asm lines
// 1919..3020), cross-checked with Hex-Rays; landing pads are reproduced with
// guards.  Vtables written through refptr slots (0x140d07xxx) are read at run
// time exactly like the original (mov rax,[refptr]; add rax,0x10).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_387_types.hpp"

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);     // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);              // operator new(size_t)
void sub_140acf650(void* str);                        // std::string::_M_dispose (landing pad)
void sub_140ad2440(void* dst, void* src);             // std::string assign
bool sub_140a847f0(const void* a, const void* b);     // std::type_info::operator==
void* sub_1405ed160(void* comp);                      // EntityComponent::~EntityComponent
void sub_1405eb320(void* comp);                       // EntityComponent::EntityComponent
void* sub_1405ece20(void* comp);                      // EntityComponent::OnRemove
void sub_1400111d0(void* app);                        // App::App
void* sub_1405fe1c0(void* slot, void* ent, int flag);
void* sub_140088ca0(void* sig_impl, void* variant);   // fire Variant::m_sig_onChanged
void* sub_1405cfad0(void* db, void* name);            // VariantDB::GetVar
void sub_14023a6f0(void* p);
void sub_140001a90(void* counted);
void sub_1405cd5b0(void* p);                          // devirtualized deleting dtor (slot 1)
void sub_1400014a0(void* p);                          // sp_counted_base::destroy (default)
}

namespace proton {

namespace {

using gt::inventory::CxxString;
using b387::StringDeque;
using b387::TouchSlot;
using b387::Variant;
using b387::VariantList;

// boost::bind(&T::f, obj, ...) invoker: buf = {pmf, this-adjust, obj}.
// Low bit of pmf set = virtual (offset into the vtable + 1).  Forwards the
// remaining argument registers unchanged; the scratch register the original
// uses (r8 or rdx) carries the adjusted object / its vtable pointer.
using Target4 = void* (*)(void*, void*, void*, void*);

inline void* InvokeScratchR8(std::uintptr_t* buf, void* a1, void* a3) {
    std::uintptr_t fn = buf[0];
    char* obj = reinterpret_cast<char*>(buf[1] + buf[2]);
    void* scratch = obj;
    if (fn & 1) {
        char* vtbl = *reinterpret_cast<char**>(obj);
        scratch = vtbl;
        fn = *reinterpret_cast<std::uintptr_t*>(vtbl + fn - 1);
    }
    return reinterpret_cast<Target4>(fn)(obj, a1, scratch, a3);
}

inline void* InvokeScratchRdx(std::uintptr_t* buf, void* a2, void* a3) {
    std::uintptr_t fn = buf[0];
    char* obj = reinterpret_cast<char*>(buf[1] + buf[2]);
    void* scratch = obj;
    if (fn & 1) {
        char* vtbl = *reinterpret_cast<char**>(obj);
        scratch = vtbl;
        fn = *reinterpret_cast<std::uintptr_t*>(vtbl + fn - 1);
    }
    return reinterpret_cast<Target4>(fn)(obj, scratch, a2, a3);
}

// boost::detail::function::functor_manager for a 24-byte bind object stored
// in place: 0/1 clone/move, 2 destroy (trivial), 3 check type, 4 (and any
// other value) get type.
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

inline char* RefVtbl(char* slot_value) { return slot_value + 0x10; }

// Inlined ~std::string.
inline void DisposeInline(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

struct StrGuard {
    CxxString* s;
    bool armed;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct BaseGuard {
    void* comp;
    bool armed;
    ~BaseGuard() {
        if (armed) sub_1405ed160(comp);
    }
};

struct NewGuard {
    void* p;
    bool armed;
    ~NewGuard() {
        if (armed) sub_140af1ff0(p, 0x115f0);
    }
};

// Inlined GetApp(): lazily constructs the 0x115f0-byte App singleton.
inline char* GetApp() {
    void** gp = GB_G(void**, 0x140d04b70);
    void* app = *gp;
    if (app == nullptr) {
        app = sub_140af2030(0x115f0);
        NewGuard g{app, true};
        sub_1400111d0(app);
        g.armed = false;
        *gp = app;
    }
    return static_cast<char*>(app);
}

}  // namespace

// 0x140602690: BlinkComponent::~BlinkComponent.
void* BlinkComponent_Destructor(void* self) {
    *static_cast<char**>(self) = RefVtbl(GB_G(char*, 0x140d07e50));
    return sub_1405ed160(self);
}

// 0x1406026b0: Button2DComponent::Button2DComponent (SetName("Button2D")).
void Button2DComponent_Constructor(char* self) {
    sub_1405eb320(self);
    BaseGuard base{self, true};
    GB_FIELD(std::uint8_t, self, 0x120) = 0;
    *reinterpret_cast<void**>(self) = GB_GP(char, 0x140c8f790);
    GB_FIELD(std::uint64_t, self, 0xac) = 0;
    GB_FIELD(std::uint64_t, self, 0x9c) = 0;
    GB_FIELD(std::uint64_t, self, 0xa4) = 0;
    CxxString tmp;
    tmp.ptr = tmp.buf;
    GB_FIELD(std::uint64_t, tmp.buf, 0) = 0x44326e6f74747542ull;  // "Button2D"
    tmp.buf[8] = 0;
    tmp.length = 8;
    {
        StrGuard g{&tmp, true};
        sub_140ad2440(self + 0x18, &tmp);
        g.armed = false;
    }
    DisposeInline(&tmp);
    base.armed = false;
}

// 0x140602760: for each of the four touch slots (+0xa0, +0xac, +0xb8, +0xc4)
// that is active and whose index is below App+0x1cc (unsigned):
// sub_1405fe1c0(slot, self->+0xf8, 1).
void* Button2DComponent_sub_140602760(char* self) {
    void* r = nullptr;
    for (int i = 0; i < 4; ++i) {
        TouchSlot* slot = reinterpret_cast<TouchSlot*>(self + 0xa0 + i * 0xc);
        if (slot->active == 0) continue;
        void* parent = GB_FIELD(void*, self, 0xf8);
        std::uint32_t index = slot->index;
        char* app = GetApp();
        if (index < GB_FIELD(std::uint32_t, app, 0x1cc)) r = sub_1405fe1c0(slot, parent, 1);
    }
    return r;
}

// boost::bind invoker thunks (r8 as scratch).
void* BindInvoke_140602a40(std::uintptr_t* b, void* a1, void*, void* a3) { return InvokeScratchR8(b, a1, a3); }
void* BindInvoke_140602a60(std::uintptr_t* b, void* a1, void*, void* a3) { return InvokeScratchR8(b, a1, a3); }
void* BindInvoke_140602a80(std::uintptr_t* b, void* a1, void*, void* a3) { return InvokeScratchR8(b, a1, a3); }
void* BindInvoke_140602aa0(std::uintptr_t* b, void* a1, void*, void* a3) { return InvokeScratchR8(b, a1, a3); }
void* BindInvoke_140602ac0(std::uintptr_t* b, void* a1, void*, void* a3) { return InvokeScratchR8(b, a1, a3); }

// 0x140602ae0: self+0x98 = 0.
void sub_140602ae0(char* self) { GB_FIELD(std::uint64_t, self, 0x98) = 0; }

void* BindInvoke_140602af0(std::uintptr_t* b, void* a1, void*, void* a3) { return InvokeScratchR8(b, a1, a3); }
void* BindInvoke_140602b10(std::uintptr_t* b, void* a1, void*, void* a3) { return InvokeScratchR8(b, a1, a3); }

// 0x140602b30 / 0x140602b40: flag at +0x108.
void sub_140602b30(char* self) { GB_FIELD(std::uint8_t, self, 0x108) = 1; }
void sub_140602b40(char* self) { GB_FIELD(std::uint8_t, self, 0x108) = 0; }

void* BindInvoke_140602b50(std::uintptr_t* b, void* a1, void*, void* a3) { return InvokeScratchR8(b, a1, a3); }
void* BindInvoke_140602b70(std::uintptr_t* b, void* a1, void*, void* a3) { return InvokeScratchR8(b, a1, a3); }
// rdx as scratch: r8/r9 forwarded.
void* BindInvoke_140602b90(std::uintptr_t* b, void*, void* a2, void* a3) { return InvokeScratchRdx(b, a2, a3); }
void* BindInvoke_140602bb0(std::uintptr_t* b, void* a1, void*, void* a3) { return InvokeScratchR8(b, a1, a3); }

// 0x140602bd0: FilterInputComponent::~FilterInputComponent.
void* FilterInputComponent_Destructor(void* self) {
    *static_cast<void**>(self) = GB_GP(char, 0x140c90330);
    return sub_1405ed160(self);
}

// 0x140602be0: FilterComponent deleting destructor (0xa8).
void FilterComponent_DeletingDestructor(void* self) {
    *static_cast<char**>(self) = RefVtbl(GB_G(char*, 0x140d07e80));
    sub_1405ed160(self);
    sub_140af1ff0(self, 0xa8);
}

// 0x140602c10: FilterInputComponent deleting destructor (0xc0).
void FilterInputComponent_DeletingDestructor(void* self) {
    *static_cast<void**>(self) = GB_GP(char, 0x140c90330);
    sub_1405ed160(self);
    sub_140af1ff0(self, 0xc0);
}

// 0x140602c40: FocusInputComponent deleting destructor (0x98).
void FocusInputComponent_DeletingDestructor(void* self) {
    *static_cast<char**>(self) = RefVtbl(GB_G(char*, 0x140d07eb0));
    sub_1405ed160(self);
    sub_140af1ff0(self, 0x98);
}

// 0x140602c70: FocusRenderComponent deleting destructor (0xa0).
void FocusRenderComponent_DeletingDestructor(void* self) {
    *static_cast<char**>(self) = RefVtbl(GB_G(char*, 0x140d07ef0));
    sub_1405ed160(self);
    sub_140af1ff0(self, 0xa0);
}

// 0x140602ca0: FocusUpdateComponent deleting destructor (0x98).
void FocusUpdateComponent_DeletingDestructor(void* self) {
    *static_cast<char**>(self) = RefVtbl(GB_G(char*, 0x140d07f00));
    sub_1405ed160(self);
    sub_140af1ff0(self, 0x98);
}

// 0x140602cd0: handler(VariantList*): v[3] read as uint32 (default 0);
// unless it is 1, set it to *(uint32*)self->+0x98 and fire on-changed.
void sub_140602cd0(char* self, VariantList* vl) {
    Variant* v = &vl->v[3];
    if (v->type == 0) {
        void* sig = v->sig;
        v->type = 5;
        GB_FIELD(std::uint32_t, v->var, 0) = 0;
        if (sig == nullptr) {
            GB_FIELD(std::uint32_t, v->var, 0) = *GB_FIELD(std::uint32_t*, self, 0x98);
            return;
        }
        sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
    }
    if (GB_FIELD(std::uint32_t, v->var, 0) == 1) return;
    std::uint32_t val = *GB_FIELD(std::uint32_t*, self, 0x98);
    void* sig = v->sig;
    v->type = 5;
    GB_FIELD(std::uint32_t, v->var, 0) = val;
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
}

// 0x140602d90: handler(VariantList*): self+0x120 (vec2) +=
// *(float*)self->+0x138 * v[1] (vec2, default 0,0).
void sub_140602d90(char* self, VariantList* vl) {
    Variant* v = &vl->v[1];
    if (v->type == 0) {
        void* sig = v->sig;
        v->type = 3;
        GB_FIELD(std::uint64_t, v->var, 0) = 0;
        if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
    }
    float vx = GB_FIELD(float, v->var, 0);
    float vy = GB_FIELD(float, v->var, 4);
    float f = *GB_FIELD(float*, self, 0x138);
    float mx = f * vx;
    float my = f * vy;
    float* acc = &GB_FIELD(float, self, 0x120);
    float rx = mx + acc[0];
    float ry = my + acc[1];
    acc[0] = rx;
    acc[1] = ry;
}

// 0x140602e30: LogDisplayComponent deleting destructor (0x1a0).
void LogDisplayComponent_DeletingDestructor(char* self) {
    *reinterpret_cast<char**>(self) = RefVtbl(GB_G(char*, 0x140d07ec0));
    char* owned = GB_FIELD(char*, self, 0xf8);
    if (owned != nullptr) {
        using Fn = void (*)(void*);
        Fn slot1 = *reinterpret_cast<Fn*>(*reinterpret_cast<char**>(owned) + 0x8);
        if (slot1 == &sub_1405cd5b0) {
            *reinterpret_cast<char**>(owned) = RefVtbl(GB_G(char*, 0x140d07f90));
            sub_14023a6f0(owned + 0x28);
            GB_FIELD(char*, owned, 0x8) = RefVtbl(GB_G(char*, 0x140d08c20));
            void* cnt = GB_FIELD(void*, owned, 0x18);
            if (cnt != nullptr) sub_140001a90(cnt);
            sub_140af1ff0(owned, 0x78);
        } else {
            slot1(owned);
        }
        GB_FIELD(void*, self, 0xf8) = nullptr;
    }
    char* weak = GB_FIELD(char*, self, 0x198);
    if (weak != nullptr) {
        if (__atomic_sub_fetch(&GB_FIELD(std::int32_t, weak, 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
            using Fn = void (*)(void*);
            char* vt = *reinterpret_cast<char**>(weak);
            Fn destroy = *reinterpret_cast<Fn*>(vt + 0x18);
            if (destroy == &sub_1400014a0)
                (*reinterpret_cast<Fn*>(vt + 0x8))(weak);
            else
                destroy(weak);
        }
    }
    StringDeque* dq = reinterpret_cast<StringDeque*>(self + 0x140);
    CxxString* start_last = dq->start_last;
    CxxString** finish_node = dq->finish_node;
    CxxString* finish_cur = dq->finish_cur;
    CxxString* finish_first = dq->finish_first;
    CxxString* cur = dq->start_cur;
    CxxString** start_node = dq->start_node;
    CxxString** node = start_node + 1;
    if (node < finish_node) {
        do {
            CxxString* s = *node;
            CxxString* e = s + 16;  // 0x200-byte node buffer
            do {
                DisposeInline(s);
                ++s;
            } while (s != e);
            ++node;
        } while (node < finish_node);
    } else if (finish_node == start_node) {
        for (; cur != finish_cur; ++cur) DisposeInline(cur);
        goto free_map;
    }
    for (; cur != start_last; ++cur) DisposeInline(cur);
    for (; finish_first != finish_cur; ++finish_first) DisposeInline(finish_first);
free_map:
    if (dq->map != nullptr) {
        CxxString** end = dq->finish_node + 1;
        for (CxxString** n = dq->start_node; n < end; ++n) sub_140af1ff0(*n, 0x200);
        sub_140af1ff0(dq->map, dq->map_size * 8);
    }
    sub_1405ed160(self);
    sub_140af1ff0(self, 0x1a0);
}

// 0x1406030b0: parent var "size2d" = *(vec2*)self->+0xa8 * vec2 at
// (self->+0xc8)+0x7c, skipped if self->+0xc8 is null or (its +0x18 ==
// 2000000000 and its +0x50 == 0).
void sub_1406030b0(char* self) {
    char* p = GB_FIELD(char*, self, 0xc8);
    if (p == nullptr) return;
    if (GB_FIELD(std::int32_t, p, 0x18) == 2000000000 && GB_FIELD(std::uint64_t, p, 0x50) == 0) return;
    CxxString tmp;
    tmp.ptr = tmp.buf;
    GB_FIELD(std::uint32_t, tmp.buf, 0) = 0x657a6973u;  // "size"
    GB_FIELD(std::uint16_t, tmp.buf, 4) = 0x6432;      // "2d"
    tmp.buf[6] = 0;
    tmp.length = 6;
    {
        StrGuard g{&tmp, true};
        char* parent = GB_FIELD(char*, self, 0x38);
        Variant* var = static_cast<Variant*>(sub_1405cfad0(parent + 0x78, &tmp));
        float* a = GB_FIELD(float*, self, 0xa8);
        float* b = &GB_FIELD(float, GB_FIELD(char*, self, 0xc8), 0x7c);
        float ax = a[0], ay = a[1];
        float bx = b[0], by = b[1];
        var->type = 3;
        void* sig = var->sig;
        GB_FIELD(float, var->var, 0) = ax * bx;
        GB_FIELD(float, var->var, 4) = ay * by;
        if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), var);
        g.armed = false;
    }
    DisposeInline(&tmp);
}

// 0x1406031a0: FilterComponent::OnRemove.
void* FilterComponent_OnRemove(char* self) {
    GB_FIELD(std::int32_t, GB_FIELD(char*, self, 0x38), 0xdc) -= 1;
    return sub_1405ece20(self);
}

// 0x1406031b0: FilterInputComponent::OnRemove.
void* FilterInputComponent_OnRemove(char* self) {
    GB_FIELD(std::int32_t, GB_FIELD(char*, self, 0x38), 0xdc) -= 1;
    return sub_1405ece20(self);
}

// boost::function functor managers for bind objects (typeinfo per bind type).
#define GB_BIND_MANAGER(VA, TI)                                                           \
    void BindManager_##VA(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) { \
        BindManager(in, out, op, GB_GP(char, TI));                                        \
    }
GB_BIND_MANAGER(140603200, 0x140c90350)
GB_BIND_MANAGER(140603290, 0x140c90300)
GB_BIND_MANAGER(140603320, 0x140c902e0)
GB_BIND_MANAGER(1406033b0, 0x140c902c0)
GB_BIND_MANAGER(140603440, 0x140c902a0)
GB_BIND_MANAGER(1406034d0, 0x140c90270)
GB_BIND_MANAGER(140603560, 0x140c90260)
GB_BIND_MANAGER(1406035f0, 0x140c90218)
GB_BIND_MANAGER(140603680, 0x140c90208)
GB_BIND_MANAGER(140603710, 0x140c901f8)
GB_BIND_MANAGER(1406037a0, 0x140c901e8)
#undef GB_BIND_MANAGER

}  // namespace proton

GB_HOOK(0x140602690, proton::BlinkComponent_Destructor)
GB_HOOK(0x1406026b0, proton::Button2DComponent_Constructor)
GB_HOOK(0x140602760, proton::Button2DComponent_sub_140602760)
GB_HOOK(0x140602a40, proton::BindInvoke_140602a40)
GB_HOOK(0x140602a60, proton::BindInvoke_140602a60)
GB_HOOK(0x140602a80, proton::BindInvoke_140602a80)
GB_HOOK(0x140602aa0, proton::BindInvoke_140602aa0)
GB_HOOK(0x140602ac0, proton::BindInvoke_140602ac0)
GB_HOOK(0x140602ae0, proton::sub_140602ae0)
GB_HOOK(0x140602af0, proton::BindInvoke_140602af0)
GB_HOOK(0x140602b10, proton::BindInvoke_140602b10)
GB_HOOK(0x140602b30, proton::sub_140602b30)
GB_HOOK(0x140602b40, proton::sub_140602b40)
GB_HOOK(0x140602b50, proton::BindInvoke_140602b50)
GB_HOOK(0x140602b70, proton::BindInvoke_140602b70)
GB_HOOK(0x140602b90, proton::BindInvoke_140602b90)
GB_HOOK(0x140602bb0, proton::BindInvoke_140602bb0)
GB_HOOK(0x140602bd0, proton::FilterInputComponent_Destructor)
GB_HOOK(0x140602be0, proton::FilterComponent_DeletingDestructor)
GB_HOOK(0x140602c10, proton::FilterInputComponent_DeletingDestructor)
GB_HOOK(0x140602c40, proton::FocusInputComponent_DeletingDestructor)
GB_HOOK(0x140602c70, proton::FocusRenderComponent_DeletingDestructor)
GB_HOOK(0x140602ca0, proton::FocusUpdateComponent_DeletingDestructor)
GB_HOOK(0x140602cd0, proton::sub_140602cd0)
GB_HOOK(0x140602d90, proton::sub_140602d90)
GB_HOOK(0x140602e30, proton::LogDisplayComponent_DeletingDestructor)
GB_HOOK(0x1406030b0, proton::sub_1406030b0)
GB_HOOK(0x1406031a0, proton::FilterComponent_OnRemove)
GB_HOOK(0x1406031b0, proton::FilterInputComponent_OnRemove)
GB_HOOK(0x140603200, proton::BindManager_140603200)
GB_HOOK(0x140603290, proton::BindManager_140603290)
GB_HOOK(0x140603320, proton::BindManager_140603320)
GB_HOOK(0x1406033b0, proton::BindManager_1406033b0)
GB_HOOK(0x140603440, proton::BindManager_140603440)
GB_HOOK(0x1406034d0, proton::BindManager_1406034d0)
GB_HOOK(0x140603560, proton::BindManager_140603560)
GB_HOOK(0x1406035f0, proton::BindManager_1406035f0)
GB_HOOK(0x140603680, proton::BindManager_140603680)
GB_HOOK(0x140603710, proton::BindManager_140603710)
GB_HOOK(0x1406037a0, proton::BindManager_1406037a0)
