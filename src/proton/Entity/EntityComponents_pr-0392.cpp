// Batch pr-0392 (work/batches.json index 391): Proton GUI entity components,
// 0x14060f480 .. 0x140615cef (shared/Entity/*.cpp of the Proton SDK, older
// revision than third_party/proton - translated from the binary):
//
//   0x14060f480  ScrollComponent::ScrollComponent()
//   0x14060f580  SelectButtonWithCustomInputComponent::~SelectButtonWithCustomInputComponent (D1)
//   0x14060f5a0  SliderComponent::~SliderComponent (D1)
//   0x14060f5c0  OverlayRenderComponent::OnAdd(Entity*)
//   0x140610730  RectRenderComponent::OnAdd(Entity*)
//   0x1406112a0  RenderScissorComponent::OnAdd(Entity*)
//   0x140611930  ScrollBarRenderComponent::OnAdd(Entity*)
//   0x140612af0  ScrollBarRenderComponent::OnOverMove(VariantList*)
//   0x140612f10  ScrollComponent::OnAdd(Entity*)
//   0x140614430  SelectButtonWithCustomInputComponent::OnAdd(Entity*)
//   0x140614a00 .. 0x140614be0 (9x)  boost::function invokers of
//                bind_t<void, mf1<void, T, X*>, list2<value<T*>, arg<1>>>
//   0x140614a60 / 0x140614b10  rect = (pos, pos + size) grown by a padding rect
//   0x140614c60  SliderComponent::GetSliderButton()
//   0x140614e10  SliderComponent::OnProgressChanged(Variant*) (SetSliderPosition inlined)
//   0x140615010  SliderComponent::SetPositionWithMouseClick(CL_Vec2f) (by pointer,
//                SetKnobAlongTrack inlined)
//   0x1406152a0  SliderComponent::OnInput(VariantList*)
//   0x140615590 .. 0x140615a10 (9x)  boost::function managers of the bind_t
//                objects of SliderComponent, TouchDragComponent,
//                TouchHandlerComponent, TouchHandlerArcadeComponent,
//                TyperComponent, UnderlineRenderComponent
//   0x140615aa0 / 0x140615b20  TouchDragComponent::~TouchDragComponent (D1 / D0, 0x100)
//   0x140615ba0 / 0x140615bb0  TouchHandlerComponent::~TouchHandlerComponent (D1 / D0, 0xd8)
//   0x140615be0 / 0x140615c60  TouchHandlerArcadeComponent::~TouchHandlerArcadeComponent (D1 / D0, 0x108)
//
// Names from RTTI vtables (rebuild-asm/ida-names/vtable-slots.tsv, slot 2 =
// OnAdd), the bind_t typeinfo names and the variant/function name strings.
// Translated from rebuild-asm/text/chunks/14060bdd0.asm (lines 2958..8720),
// Hex-Rays as a guide.  The landing pads (string _M_dispose, ~Variant, the
// temporary boost::function, the half-built slot 0x140078310, ~slot,
// ~void_weak_ptr_variant, ~EntityComponent, ~VariantList) are reproduced with
// armed guards that run only while unwinding.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_391_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void sub_140acf650(void* str);                                    // std::string::_M_dispose
void sub_140ad2440(void* dst, const void* src);                   // std::string::_M_assign
void sub_140075c40(void* str, const char* s, void* alloc);        // std::string(const char*, const alloc&)
bool sub_140a847f0(const void* a, const void* b);                 // std::type_info::operator==

// Proton
void sub_1405eb320(void* comp);                                   // EntityComponent::EntityComponent
void sub_1405ed160(void* comp);                                   // EntityComponent::~EntityComponent
void* sub_1405cfad0(void* vardb, void* name);                     // VariantDB::GetVar
void* sub_1405cf700(void* vardb, void* name, void* def);          // VariantDB::GetVarWithDefault
void* sub_1405cff00(void* vardb, void* name);                     // VariantDB::GetFunction
void sub_140088ca0(void* sig_impl, void* variant);                // Variant on-changed signal
void sub_140622750(void* variant);                                // Variant::~Variant
void* sub_140623680(void* variant);                               // Variant::GetSigOnChanged
void sub_140627e00(void* variant, void* str);                     // Variant::Set(const std::string&)
void* sub_1400f8230(void* variant);                               // Variant::GetRect
void* sub_140001db0(void* variant);                               // Variant::GetVector2
void* sub_1405e98f0(void* ent, void* name);                       // Entity::GetComponentByName
void* sub_1405e9310(void* ent, void* name);                       // Entity::GetEntityByName
std::uint8_t* sub_140008d50();                                    // GetBaseApp
void sub_14060baa0(void* scroll, float dx, float dy, bool force); // ScrollComponent::SetPosition
void* sub_140614c60(void* slider);                                // SliderComponent::GetSliderButton
void sub_140615010(void* slider, const void* pt);                 // SliderComponent::SetPositionWithMouseClick

// boost::signals2 / boost::function
void sub_1400ab140(void* src, void* dst);                         // function<void(VariantList*)> move
void sub_14010e220(void* src, void* dst);                         // function<void(Variant*)> move
void sub_140001b10(void* slot, void* trackable);                  // slot::track(trackable)
void sub_140088600(void* slot, void* tracked);                    // slot_base: push void_weak_ptr_variant
void sub_140088570(void* tracked);                                // ~void_weak_ptr_variant
void sub_140078310(void* slot);                                   // ~vector<void_weak_ptr_variant>
void sub_140097750(void* conn, void* sig, std::int32_t* group,
                   void* slot);                                   // signal<void(VariantList*)>::connect(group, slot)
void sub_14010eac0(void* conn, void* sig, void* slot);            // signal<void(Variant*)>::connect(slot)
void sub_140001ae0(void* counted);                                // sp_counted_base::weak_release
void sub_1400040b0(void* slot);                                   // ~slot<void(VariantList*)>
void sub_1400f9330(void* slot);                                   // ~slot<void(Variant*)>

// bound member functions (member function pointer targets)
void sub_14060b840();  // OverlayRenderComponent::SetupAnim (VariantList*)
void sub_140607480();  // OverlayRenderComponent::OnFileNameChanged (Variant*)
void sub_1406030b0();  // OverlayRenderComponent::OnScaleChanged (Variant*)
void sub_14060c070();  // OverlayRenderComponent::OnRender (VariantList*)
void sub_14060d580();  // RectRenderComponent::OnRender
void sub_14060d4c0();  // RectRenderComponent::OnFileNameChanged (Variant*)
void sub_14060da30();  // RenderScissorComponent::FilterOnRender
void sub_14060e440();  // RenderScissorComponent::PostOnRender
void sub_14060ca80();  // ScrollBarRenderComponent::OnUpdate
void sub_14060e9e0();  // ScrollBarRenderComponent::OnRender
void sub_14060e4a0();  // ScrollBarRenderComponent::OnOverStart
void sub_14060e7d0();  // ScrollBarRenderComponent::OnOverEnd
void sub_140612af0();  // ScrollBarRenderComponent::OnOverMove
void sub_14060e8f0();  // ScrollBarRenderComponent::OnFileNameChanged (Variant*)
void sub_14060cbe0();  // ScrollComponent::OnOverStart
void sub_14060cdb0();  // ScrollComponent::OnOverEnd
void sub_14060cee0();  // ScrollComponent::OnOverMove
void sub_14060d360();  // ScrollComponent::OnUpdate
void sub_14060bdd0();  // ScrollComponent::OnInput
void sub_14060bd00();  // ScrollComponent::SetProgress
void sub_14060f080();  // SelectButtonWithCustomInputComponent::OnInput
void sub_14060efb0();  // SelectButtonWithCustomInputComponent::OnRawInput (app signal)
}

namespace proton {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;
using b391::BindFunctor;
using b391::BoundFunction;
using b391::Connection;
using b391::RawStr;
using b391::Slot;
using b391::TrackedVariant;
using b391::Variant;
using b391::VariantList8;

inline u8* Parent(u8* self) { return GB_FIELD(u8*, self, 0x38); }  // EntityComponent::m_parent

// cvttss2si (out-of-range values give 0x80000000 like the original)
inline i32 TruncToInt(float f) { return _mm_cvttss_si32(_mm_set_ss(f)); }

// Temporary std::string: inline SSO build or the out-of-line constructor;
// normal path disposes inline (or through _M_dispose where the original
// does), the landing pad calls _M_dispose.
struct Name {
    RawStr s;
    bool armed = false;
    void Ctor(const char* lit) {
        char alloc;
        sub_140075c40(&s, lit, &alloc);
        armed = true;
    }
    void Sso(const char* lit, u64 n) {
        s.p = s.buf;
        std::memcpy(s.buf, lit, n);
        s.buf[n] = 0;
        s.n = n;
        armed = true;
    }
    void Done() {
        armed = false;
        if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
    }
    void DoneCall() {
        armed = false;
        sub_140acf650(&s);
    }
    ~Name() {
        if (armed) sub_140acf650(&s);
    }
};

// Default Variant on the stack (Variant(value)): m_type, m_var, empty
// string, null signal; destroyed with ~Variant.
struct DefVar {
    Variant v;
    bool armed = false;
    void Init(i32 type, u64 lo, u64 hi) {
        v.str.p = v.str.buf;
        v.str.buf[0] = 0;
        v.str.n = 0;
        v.sig_on_changed = nullptr;
        v.type = type;
        std::memcpy(v.var, &lo, 8);
        std::memcpy(v.var + 8, &hi, 8);
        armed = true;
    }
    void Done() {
        armed = false;
        sub_140622750(&v);
    }
    ~DefVar() {
        if (armed) sub_140622750(&v);
    }
};

inline void FireChanged(u8* var) {
    void* sig = GB_FIELD(void*, var, 0x40);
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), var);
}

// The inlined Variant::GetXXX(): an unused Variant gets the type, a zero
// value and fires its changed signal.
inline void EnsureType(u8* var, i32 type) {
    if (type == 0 || GB_FIELD(i32, var, 0x0) != 0) return;
    GB_FIELD(i32, var, 0x0) = type;
    switch (type) {
        case 1:
        case 5:
            GB_FIELD(u32, var, 0x10) = 0;
            break;
        case 3:
            GB_FIELD(u64, var, 0x10) = 0;
            break;
        case 6:
            GB_FIELD(u64, var, 0x8) = 0;
            break;
        case 8:
            GB_FIELD(u64, var, 0x10) = 0;
            GB_FIELD(u64, var, 0x18) = 0;
            break;
        default:
            break;
    }
    FireChanged(var);
}

// Variant::Set(CL_Vec2f) / Set(float) as inlined.
inline void SetVec2(u8* var, float x, float y) {
    void* sig = GB_FIELD(void*, var, 0x40);
    GB_FIELD(i32, var, 0x0) = 3;
    GB_FIELD(float, var, 0x10) = x;
    GB_FIELD(float, var, 0x14) = y;
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), var);
}
inline void SetFloat(u8* var, float f) {
    void* sig = GB_FIELD(void*, var, 0x40);
    GB_FIELD(i32, var, 0x0) = 1;
    GB_FIELD(float, var, 0x10) = f;
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), var);
}

// GetVar(name)->GetXXX(): `inl` selects the inline SSO name build.
u8* VarT(u8* vardb, const char* lit, i32 type, bool inl = false) {
    Name n;
    if (inl)
        n.Sso(lit, __builtin_strlen(lit));
    else
        n.Ctor(lit);
    u8* v = static_cast<u8*>(sub_1405cfad0(vardb, &n.s));
    EnsureType(v, type);
    n.Done();
    return v;
}

// GetVarWithDefault(name, Variant(default))->GetXXX()
u8* VarDefT(u8* vardb, const char* lit, i32 type, u64 lo, u64 hi = 0, bool inl = false) {
    DefVar d;
    d.Init(type, lo, hi);
    Name n;
    if (inl)
        n.Sso(lit, __builtin_strlen(lit));
    else
        n.Ctor(lit);
    u8* v = static_cast<u8*>(sub_1405cf700(vardb, &n.s, &d.v));
    EnsureType(v, type);
    n.Done();
    d.Done();
    return v;
}

// boost::function manager op 2 (destroy) on a function whose vtable pointer
// is `vt` (bit 0 set = trivially copyable functor, nothing to do).
inline void DestroyBoostFunction(u64 vt, void* functor) {
    if (vt == 0 || (vt & 1) != 0) return;
    using Mgr = void (*)(void*, void*, i32);
    Mgr m = *reinterpret_cast<Mgr*>(vt & ~static_cast<u64>(1));
    if (m != nullptr) m(functor, functor, 2);
}

struct TempFnPad {
    BoundFunction* f;
    bool armed;
    ~TempFnPad() {
        if (armed) DestroyBoostFunction(f->vt, &f->mf);
    }
};

// 1: half-built slot (function + tracked vector), 2: complete slot.
struct SlotPad {
    Slot* s;
    int state;
    bool variant_slot;
    ~SlotPad() {
        if (state == 1) {
            DestroyBoostFunction(s->fn_vt, s->fn_functor);
            sub_140078310(s);
        } else if (state == 2) {
            if (variant_slot)
                sub_1400f9330(s);
            else
                sub_1400040b0(s);
        }
    }
};

struct TrackedPad {
    TrackedVariant* t;
    bool armed;
    ~TrackedPad() {
        if (armed) sub_140088570(t);
    }
};

enum class Track { Call, Inline };

// slot(boost::bind(&T::fn, self, _1)).track(self) connected to the signal
// read from *(sig_owner + sig_off): group 1 for VariantList signals,
// plain connect for Variant on-changed signals.
void ConnectBound(u8* sig_owner, u64 sig_off, void (*mf)(), u64 bind_vt, u8* self, Track track,
                  bool variant_sig) {
    BoundFunction tf;
    tf.mf = reinterpret_cast<u64>(mf);
    tf.adj = 0;
    tf.obj = self;
    tf.vt = bind_vt + 1;
    Slot slot;
    slot.tracked_begin = nullptr;
    slot.tracked_end = nullptr;
    slot.tracked_cap = nullptr;
    slot.fn_vt = 0;
    SlotPad sp{&slot, 1, variant_sig};
    {
        TempFnPad tp{&tf, true};
        if (variant_sig)
            sub_14010e220(&tf, &slot.fn_vt);
        else
            sub_1400ab140(&tf, &slot.fn_vt);
        tp.armed = false;
        DestroyBoostFunction(tf.vt, &tf.mf);
    }
    if (track == Track::Call) {
        sub_140001b10(&slot, self + 0x8);
    } else {
        // inlined slot::track(trackable): weak_ptr copy of the tracked pointer
        TrackedVariant tv;
        void* px = GB_FIELD(void*, self, 0x8);
        u8* pn = GB_FIELD(u8*, self, 0x10);
        if (pn != nullptr) __atomic_add_fetch(reinterpret_cast<i32*>(pn + 0xc), 1, __ATOMIC_SEQ_CST);
        tv.px = px;
        tv.pn = pn;
        tv.which = 0;
        TrackedPad tvp{&tv, true};
        sub_140088600(&slot, &tv);
        tvp.armed = false;
        sub_140088570(&tv);
    }
    sp.state = 2;
    Connection c;
    void* sig = GB_FIELD(void*, sig_owner, sig_off);
    if (variant_sig) {
        sub_14010eac0(&c, sig, &slot);
    } else {
        i32 group = 1;
        sub_140097750(&c, sig, &group, &slot);
    }
    if (c.pn != nullptr) sub_140001ae0(c.pn);
    sp.state = 0;
    if (variant_sig)
        sub_1400f9330(&slot);
    else
        sub_1400040b0(&slot);
}

// GetFunction(name)->sig_function.connect(1, ...)
void ConnectFunction(u8* vardb, const char* lit, bool inl, void (*mf)(), u64 bind_vt, u8* self, Track track) {
    Name n;
    if (inl)
        n.Sso(lit, __builtin_strlen(lit));
    else
        n.Ctor(lit);
    u8* fo = static_cast<u8*>(sub_1405cff00(vardb, &n.s));
    ConnectBound(fo, 0x18, mf, bind_vt, self, track, false);
    n.Done();
}

// GetVar(name)->GetSigOnChanged()->connect(...)
void ConnectVarChanged(u8* vardb, const char* lit, void (*mf)(), u64 bind_vt, u8* self, Track track) {
    Name n;
    n.Ctor(lit);
    u8* v = static_cast<u8*>(sub_1405cfad0(vardb, &n.s));
    u8* so = static_cast<u8*>(sub_140623680(v));
    ConnectBound(so, 0x8, mf, bind_vt, self, track, true);
    n.Done();
}

inline u64 BindVt(u64 va_rva_off) { return reinterpret_cast<u64>(::gb_image_base) + va_rva_off; }
#define GB_BINDVT(VA) BindVt(static_cast<u64>(VA) - GB_IMAGE_BASE)

// BaseApp touch tracker entry for a finger (stride 0x28, 12 entries).
inline u8* TouchEntry(u8* base, i64 finger) {
    if (static_cast<i32>(finger) > 11) return base + 0x1b8;
    return base + finger * 40;
}

// boost::detail::function::functor_manager<bind_t<...>>::manage
inline void BindManager(const u64* in, u64* out, u32 op, const void* tinfo) {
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
            out[0] = same ? reinterpret_cast<u64>(in) : 0;
            return;
        }
    }
    out[0] = reinterpret_cast<u64>(tinfo);
    GB_FIELD(u16, out, 0x8) = 0;
}

// void_function_obj_invoker1<bind_t<void, mf1<void,T,X*>, ...>, void, X*>::invoke
inline void InvokeBound(BindFunctor* b, void* arg) {
    u64 fn = b->mf;
    u8* obj = reinterpret_cast<u8*>(b->adj + reinterpret_cast<i64>(b->obj));
    if ((fn & 1) != 0) fn = *reinterpret_cast<u64*>(GB_FIELD(u8*, obj, 0) + fn - 1);
    reinterpret_cast<void (*)(void*, void*)>(fn)(obj, arg);
}

// rect at +out_off = (pos, pos + size) then grown by the padding rect
inline void GrowRect(u8* self, u64 out_off) {
    const float* a = GB_FIELD(float*, self, 0xa8);
    float x0 = a[0];
    float y0 = a[1];
    const float* b = GB_FIELD(float*, self, 0xa0);
    float x1 = b[0];
    float y1 = b[1];
    const float* pad = GB_FIELD(float*, self, 0xb0);
    float r = x1 + x0;
    float bt = y1 + y0;
    float* out = reinterpret_cast<float*>(self + out_off);
    out[0] = x0;
    out[1] = y0;
    out[2] = r;
    out[3] = bt;
    float o0 = x0 - pad[0];
    float o1 = y0 - pad[1];
    float o2 = r + pad[2];
    float o3 = bt + pad[3];
    out[0] = o0;
    out[1] = o1;
    out[2] = o2;
    out[3] = o3;
}

// Destructor body shared by TouchDragComponent / TouchHandlerArcadeComponent:
// release the touch they were tracking.
inline void ReleaseTouch(u8* self, u64 finger_off) {
    u8* app = sub_140008d50();
    u8* base = GB_FIELD(u8*, app, 0x9b8);
    i64 f = GB_FIELD(i32, self, finger_off);
    u8* t;
    if (static_cast<i32>(f) > 11) {
        t = base + 0x1b8;
    } else {
        t = base + f * 40;
        if (t == nullptr) return;
    }
    GB_FIELD(void*, t, 0x18) = nullptr;
    GB_FIELD(u8, t, 0x0) = 0;
}

struct BaseDtorPad {
    u8* self;
    bool armed;
    ~BaseDtorPad() {
        if (armed) sub_1405ed160(self);
    }
};

}  // namespace

// ---------------------------------------------------------------------------
// 0x14060f480: ScrollComponent::ScrollComponent()
void ScrollComponent_Ctor(u8* self) {
    sub_1405eb320(self);
    BaseDtorPad bp{self, true};
    const u64 zero = 0;
    GB_FIELD(u64, self, 0xd0) = 0;
    GB_FIELD(void*, self, 0x0) = GB_GP(char, 0x140c90c50);  // vtable for ScrollComponent
    GB_FIELD(u64, self, 0xe8) = 0;
    GB_FIELD(u64, self, 0x108) = 0;
    std::memcpy(self + 0x12c, &zero, 8);
    {
        Name n;
        n.Sso("Scroll", 6);
        sub_140ad2440(self + 0x18, &n.s);  // SetName("Scroll")
        n.Done();
    }
    bp.armed = false;
    GB_FIELD(i32, self, 0x118) = -1;     // m_activeFinger
    GB_FIELD(u8, self, 0x128) = 0;       // m_bIsScrolling
    std::memcpy(self + 0x12c, &zero, 8); // m_vTotalDisplacementOnCurrentSwipe
    GB_FIELD(u64, self, 0xd0) = 0xC2C80000C2C80000ull;  // m_lastTouchPos = (-100, -100)
    GB_FIELD(u64, self, 0xe8) = 0;       // m_vecDisplacement
    GB_FIELD(u8, self, 0x150) = 1;       // m_bDraggingByContentEnabled
}

// 0x14060f580: SelectButtonWithCustomInputComponent::~SelectButtonWithCustomInputComponent
void SelectButtonWithCustomInputComponent_D1(u8* self) {
    GB_FIELD(char*, self, 0x0) = GB_G(char*, 0x140d07f60) + 0x10;
    sub_1405ed160(self);
}

// 0x14060f5a0: SliderComponent::~SliderComponent
void SliderComponent_D1(u8* self) {
    GB_FIELD(char*, self, 0x0) = GB_G(char*, 0x140d07ea0) + 0x10;
    sub_1405ed160(self);
}

// ---------------------------------------------------------------------------
// 0x14060f5c0: OverlayRenderComponent::OnAdd(Entity*)
void OverlayRenderComponent_OnAdd(u8* self, u8* ent) {
    GB_FIELD(u8*, self, 0x38) = ent;
    GB_FIELD(u64, self, 0xc8) = 0;
    u8* pdb = ent + 0x78;
    GB_FIELD(u8*, self, 0x98) = VarT(pdb, "pos2d", 3) + 0x10;
    GB_FIELD(u8*, self, 0xa0) = VarT(Parent(self) + 0x78, "size2d", 3) + 0x10;
    GB_FIELD(u8*, self, 0xa8) = VarDefT(Parent(self) + 0x78, "scale2d", 3, 0x3F8000003F800000ull) + 0x10;
    GB_FIELD(u8*, self, 0xe8) = VarT(Parent(self) + 0x78, "rotation", 1) + 0x10;
    GB_FIELD(u8*, self, 0xf0) =
        VarDefT(Parent(self) + 0x78, "rotationCenter", 3, 0x3F0000003F000000ull) + 0x10;
    GB_FIELD(u8*, self, 0xb0) = VarDefT(Parent(self) + 0x78, "color", 5, 0xFFFFFFFFull) + 0x10;
    GB_FIELD(u8*, self, 0xb8) = VarDefT(Parent(self) + 0x78, "colorMod", 5, 0xFFFFFFFFull) + 0x10;
    GB_FIELD(u8*, self, 0xc0) = VarDefT(Parent(self) + 0x78, "alpha", 1, 0x3F800000ull) + 0x10;
    GB_FIELD(u8*, self, 0x100) = VarDefT(Parent(self) + 0x78, "visible", 5, 1) + 0x10;
    u8* cdb = self + 0x40;
    GB_FIELD(u8*, self, 0xd8) = VarT(cdb, "frameX", 5) + 0x10;
    GB_FIELD(u8*, self, 0xe0) = VarT(cdb, "frameY", 5) + 0x10;
    GB_FIELD(u8*, self, 0x108) = VarT(cdb, "flipX", 5) + 0x10;
    GB_FIELD(u8*, self, 0x110) = VarT(cdb, "flipY", 5) + 0x10;
    GB_FIELD(u8*, self, 0x118) = VarDefT(cdb, "borderPaddingPixels", 8, 0, 0) + 0x10;
    GB_FIELD(u8*, self, 0xd0) = VarT(cdb, "fileName", 0) + 0x20;
    VarDefT(cdb, "frameSize2d", 3, 0);
    ConnectFunction(cdb, "SetupAnim", false, &sub_14060b840, GB_BINDVT(0x140c90dd0), self, Track::Call);
    ConnectVarChanged(cdb, "fileName", &sub_140607480, GB_BINDVT(0x140c90dc0), self, Track::Call);
    ConnectVarChanged(pdb, "scale2d", &sub_1406030b0, GB_BINDVT(0x140c90dc0), self, Track::Call);
    ConnectFunction(Parent(self) + 0x78, "OnRender", false, &sub_14060c070, GB_BINDVT(0x140c90dd0), self,
                    Track::Call);
}

// 0x140610730: RectRenderComponent::OnAdd(Entity*)
void RectRenderComponent_OnAdd(u8* self, u8* ent) {
    GB_FIELD(u8*, self, 0x38) = ent;
    GB_FIELD(u8*, self, 0x98) = VarT(ent + 0x78, "pos2d", 3) + 0x10;
    GB_FIELD(u8*, self, 0xa0) = VarT(Parent(self) + 0x78, "size2d", 3) + 0x10;
    GB_FIELD(u8*, self, 0xa8) = VarDefT(Parent(self) + 0x78, "scale2d", 3, 0x3F8000003F800000ull) + 0x10;
    GB_FIELD(u8*, self, 0xd8) = VarT(Parent(self) + 0x78, "rotation", 1) + 0x10;
    GB_FIELD(u8*, self, 0xb0) = VarDefT(Parent(self) + 0x78, "color", 5, 0xFFFFFFFFull) + 0x10;
    GB_FIELD(u8*, self, 0xb8) = VarDefT(Parent(self) + 0x78, "colorMod", 5, 0xFFFFFFFFull) + 0x10;
    GB_FIELD(u8*, self, 0xc8) = VarDefT(Parent(self) + 0x78, "alpha", 1, 0x3F800000ull) + 0x10;
    GB_FIELD(u8*, self, 0xd0) = VarT(Parent(self) + 0x78, "alignment", 5) + 0x10;
    ConnectFunction(Parent(self) + 0x78, "OnRender", false, &sub_14060d580, GB_BINDVT(0x140c90d50), self,
                    Track::Call);
    u8* cdb = self + 0x40;
    GB_FIELD(u8*, self, 0xc0) = VarDefT(cdb, "borderColor", 5, 0xFFFFFF00ull) + 0x10;
    GB_FIELD(u8*, self, 0xe0) = VarDefT(cdb, "visualStyle", 5, 0) + 0x10;
    GB_FIELD(u8*, self, 0xe8) = VarT(cdb, "m_pBmpBorderFileName", 0) + 0x20;
    ConnectVarChanged(cdb, "bmpBorderFileName", &sub_14060d4c0, GB_BINDVT(0x140c90d60), self, Track::Call);
}

// 0x1406112a0: RenderScissorComponent::OnAdd(Entity*)
void RenderScissorComponent_OnAdd(u8* self, u8* ent) {
    GB_FIELD(u8*, self, 0x38) = ent;
    GB_FIELD(i32, ent, 0xdc) += 1;
    ConnectFunction(ent + 0x78, "FilterOnRender", true, &sub_14060da30, GB_BINDVT(0x140c90cf0), self,
                    Track::Call);
    ConnectFunction(Parent(self) + 0x78, "PostOnRender", true, &sub_14060e440, GB_BINDVT(0x140c90cf0), self,
                    Track::Call);
    GB_FIELD(u8*, self, 0xa0) = VarT(Parent(self) + 0x78, "pos2d", 3, true) + 0x10;
    GB_FIELD(u8*, self, 0x98) = VarT(Parent(self) + 0x78, "size2d", 3, true) + 0x10;
    GB_FIELD(u8*, self, 0xa8) = VarT(Parent(self) + 0x78, "alignment", 5, true) + 0x10;
    GB_FIELD(u8*, self, 0xb0) = VarDefT(Parent(self) + 0x78, "ScissorMode", 5, 0, 0, true) + 0x10;
}

// 0x140611930: ScrollBarRenderComponent::OnAdd(Entity*)
void ScrollBarRenderComponent_OnAdd(u8* self, u8* ent) {
    GB_FIELD(u8*, self, 0x38) = ent;
    GB_FIELD(u8*, self, 0x98) = VarT(ent + 0x78, "pos2d", 3) + 0x10;
    GB_FIELD(u8*, self, 0xa0) = VarT(Parent(self) + 0x78, "size2d", 3) + 0x10;
    GB_FIELD(u8*, self, 0xa8) = VarDefT(Parent(self) + 0x78, "scale2d", 3, 0x3F8000003F800000ull) + 0x10;
    GB_FIELD(u8*, self, 0xb0) = VarDefT(Parent(self) + 0x78, "alpha", 1, 0x3E99999Aull) + 0x10;
    GB_FIELD(u8*, self, 0xc0) = VarDefT(Parent(self) + 0x78, "color", 5, 0x82BCE0FFull) + 0x10;
    GB_FIELD(u8*, self, 0xc8) = VarDefT(Parent(self) + 0x78, "colorMod", 5, 0xFFFFFFFFull) + 0x10;
    u8* cdb = self + 0x40;
    GB_FIELD(u8*, self, 0xe0) = VarT(cdb, "fileName", 0) + 0x20;
    const u64 vt = GB_BINDVT(0x140c90c90);
    ConnectFunction(Parent(self) + 0x78, "OnUpdate", false, &sub_14060ca80, vt, self, Track::Inline);
    ConnectFunction(Parent(self) + 0x78, "OnRender", false, &sub_14060e9e0, vt, self, Track::Inline);
    ConnectFunction(Parent(self) + 0x78, "OnOverStart", false, &sub_14060e4a0, vt, self, Track::Inline);
    ConnectFunction(Parent(self) + 0x78, "OnOverEnd", false, &sub_14060e7d0, vt, self, Track::Inline);
    ConnectFunction(Parent(self) + 0x78, "OnOverMove", false, &sub_140612af0, vt, self, Track::Inline);
    ConnectVarChanged(cdb, "fileName", &sub_14060e8f0, GB_BINDVT(0x140c90ca0), self, Track::Call);
    {
        Name a;
        a.Ctor("fileName");
        u8* v = static_cast<u8*>(sub_1405cfad0(cdb, &a.s));
        Name b;
        b.Ctor("interface/scroll_bar_caps.rttex");
        sub_140627e00(v, &b.s);
        b.Done();
        a.Done();
    }
    {
        Name n;
        n.Ctor("Scroll");
        GB_FIELD(void*, self, 0xf8) = sub_1405e98f0(Parent(self), &n.s);
        n.Done();
    }
    u8* scroll = GB_FIELD(u8*, self, 0xf8);
    if (scroll != nullptr) {
        GB_FIELD(u8, self, 0xe8) = 1;
        {
            Name n;
            n.Ctor("boundsRect");
            u8* v = static_cast<u8*>(sub_1405cfad0(scroll + 0x40, &n.s));
            EnsureType(v, 8);
            GB_FIELD(u8*, self, 0xb8) = v + 0x10;
            n.DoneCall();
        }
        u8* sc = GB_FIELD(u8*, self, 0xf8);
        {
            Name n;
            n.Ctor("progress2d");
            u8* v = static_cast<u8*>(sub_1405cfad0(sc + 0x40, &n.s));
            EnsureType(v, 3);
            GB_FIELD(u8*, self, 0xd0) = v + 0x10;
            n.DoneCall();
        }
    } else {
        {
            u8* p = Parent(self);
            Name n;
            n.Ctor("boundsRect");
            u8* v = static_cast<u8*>(sub_1405cfad0(p + 0x78, &n.s));
            GB_FIELD(void*, self, 0xb8) = sub_1400f8230(v);
            n.DoneCall();
        }
        {
            u8* p = Parent(self);
            Name n;
            n.Ctor("progress2d");
            u8* v = static_cast<u8*>(sub_1405cfad0(p + 0x78, &n.s));
            GB_FIELD(void*, self, 0xd0) = sub_140001db0(v);
            n.DoneCall();
        }
    }
}

// 0x140612af0: ScrollBarRenderComponent::OnOverMove(VariantList*): dragging
// the capsule sets the ScrollComponent position (SetProgress inlined).
void ScrollBarRenderComponent_OnOverMove(u8* self, Variant* vl) {
    if (GB_FIELD(u8, self, 0xe9) == 0) return;
    u8* v0 = reinterpret_cast<u8*>(&vl[0]);
    float y;
    if (GB_FIELD(i32, v0, 0x0) == 0) {
        GB_FIELD(i32, v0, 0x0) = 3;
        GB_FIELD(u64, v0, 0x10) = 0;
        void* sig = GB_FIELD(void*, v0, 0x40);
        if (sig == nullptr) {
            y = 0.0f;
            goto have_y;
        }
        sub_140088ca0(GB_FIELD(void*, sig, 0x8), v0);
    }
    y = GB_FIELD(float, v0, 0x14);
have_y:
    {
        u8* v2 = reinterpret_cast<u8*>(&vl[2]);
        EnsureType(v2, 5);
        if (GB_FIELD(u32, v2, 0x10) != 0) return;  // finger id
    }
    {
        u8* app = sub_140008d50();
        u8* touch = GB_FIELD(u8*, app, 0x9b8);  // finger 0
        GB_FIELD(void*, touch, 0x18) = Parent(self);
        GB_FIELD(u8, touch, 0x0) = 1;
    }
    float sy = GB_FIELD(float*, self, 0xa0)[1];
    const float* br = GB_FIELD(float*, self, 0xb8);
    float t = (br[3] - br[1]) + sy;
    t = t / sy;
    float r = sy / t;
    float k = GB_G(float, 0x140c90e40) * GB_FIELD(float, GB_FIELD(u8*, self, 0xd8), 0x80);
    k = (k > r) ? k : r;  // maxss
    i32 ik = TruncToInt(k);
    float track = sy - static_cast<float>(ik);
    float one = GB_G(float, 0x140c90e00);
    if (one > track) return;
    float v = (y - GB_FIELD(float, self, 0xec)) / track + GB_FIELD(float, self, 0xf0);
    float py;
    if (0.0f > v)
        py = 0.0f;
    else
        py = (one < v) ? one : v;
    u8* sc = GB_FIELD(u8*, self, 0xf8);
    if (sc == nullptr) return;
    float px = *GB_FIELD(float*, self, 0xd0);
    VariantList8 list;
    for (int i = 0; i < 8; ++i) {
        list.v[i].str.p = list.v[i].str.buf;
        list.v[i].str.buf[0] = 0;
        list.v[i].str.n = 0;
        list.v[i].type = 0;
        list.v[i].sig_on_changed = nullptr;
    }
    list.v[0].type = 3;
    std::memcpy(list.v[0].var, &px, 4);
    std::memcpy(list.v[0].var + 4, &py, 4);
    struct ListPad {
        VariantList8* l;
        ~ListPad() {
            Variant* p = &l->v[8];
            do {
                --p;
                sub_140622750(p);
            } while (p != &l->v[0]);
        }
    } lp{&list};
    const float* rect = GB_FIELD(float*, sc, 0xd8);
    float right = rect[2];
    GB_FIELD(float, sc, 0x108) = right - ((right - rect[0]) * px);
    float bottom = rect[3];
    GB_FIELD(float, sc, 0x10c) = bottom - (py * (bottom - rect[1]));
    sub_14060baa0(sc, 0.0f, 0.0f, true);
}

// 0x140612f10: ScrollComponent::OnAdd(Entity*)
void ScrollComponent_OnAdd(u8* self, u8* ent) {
    GB_FIELD(u8*, self, 0x38) = ent;
    GB_FIELD(u64, self, 0x108) = 0;  // m_vecChildPos
    GB_FIELD(u64, self, 0xe8) = 0;   // m_vecDisplacement
    GB_FIELD(u8*, self, 0x98) = VarT(ent + 0x78, "pos2d", 3) + 0x10;
    GB_FIELD(u8*, self, 0xa0) = VarT(Parent(self) + 0x78, "size2d", 3) + 0x10;
    u8* cdb = self + 0x40;
    GB_FIELD(u8*, self, 0xd8) = VarDefT(cdb, "boundsRect", 8, 0, 0) + 0x10;
    GB_FIELD(u8*, self, 0xe0) = VarDefT(cdb, "scrollStyle", 5, 0) + 0x10;
    GB_FIELD(u8*, self, 0xf0) = VarDefT(cdb, "friction", 1, 0x3DCCCCCDull) + 0x10;
    GB_FIELD(u8*, self, 0xf8) = VarDefT(cdb, "maxScrollSpeed", 1, 0x40E00000ull) + 0x10;
    GB_FIELD(u8*, self, 0x100) = VarDefT(cdb, "powerMod", 1, 0x3E19999Aull) + 0x10;
    GB_FIELD(u8*, self, 0x110) = VarT(cdb, "progress2d", 0);  // m_progressVar
    GB_FIELD(u8*, self, 0x120) = VarDefT(cdb, "fingerTracking", 5, 0) + 0x10;
    GB_FIELD(u8*, self, 0x138) = VarDefT(cdb, "swipeDetectDistance", 1, 0x41C80000ull) + 0x10;
    GB_FIELD(u8*, self, 0x140) = VarDefT(cdb, "dontScrollUntilSwipeDetected", 5, 0) + 0x10;
    GB_FIELD(u8*, self, 0x148) = VarDefT(cdb, "eatAllInput", 5, 0) + 0x10;
    const u64 vt = GB_BINDVT(0x140c90c30);
    ConnectFunction(Parent(self) + 0x78, "OnOverStart", false, &sub_14060cbe0, vt, self, Track::Inline);
    ConnectFunction(Parent(self) + 0x78, "OnOverEnd", false, &sub_14060cdb0, vt, self, Track::Inline);
    ConnectFunction(Parent(self) + 0x78, "OnOverMove", false, &sub_14060cee0, vt, self, Track::Inline);
    ConnectFunction(Parent(self) + 0x78, "OnUpdate", false, &sub_14060d360, vt, self, Track::Inline);
    ConnectFunction(Parent(self) + 0x78, "OnInput", false, &sub_14060bdd0, vt, self, Track::Inline);
    ConnectFunction(cdb, "SetProgress", false, &sub_14060bd00, vt, self, Track::Inline);
}

// 0x140614430: SelectButtonWithCustomInputComponent::OnAdd(Entity*)
void SelectButtonWithCustomInputComponent_OnAdd(u8* self, u8* ent) {
    GB_FIELD(u8*, self, 0x38) = ent;
    const u64 vt = GB_BINDVT(0x140c90c10);
    ConnectFunction(ent + 0x78, "OnInput", true, &sub_14060f080, vt, self, Track::Call);
    u8* app = sub_140008d50();
    ConnectBound(app, 0x118, &sub_14060efb0, vt, self, Track::Call, false);  // app raw input signal
    u8* cdb = self + 0x40;
    GB_FIELD(u8*, self, 0xa0) = VarDefT(cdb, "disabled", 5, 0, 0, true) + 0x10;
    GB_FIELD(u8*, self, 0x98) = VarT(cdb, "keys", 0, true) + 0x20;
    GB_FIELD(u8*, self, 0xa8) = VarT(cdb, "keycode", 5, true) + 0x10;
}

// ---------------------------------------------------------------------------
// 0x140614a00 .. 0x140614be0: void_function_obj_invoker1<bind_t<...>>::invoke
void BoundInvoke_140614a00(BindFunctor* b, void* arg) { InvokeBound(b, arg); }
void BoundInvoke_140614a20(BindFunctor* b, void* arg) { InvokeBound(b, arg); }
void BoundInvoke_140614a40(BindFunctor* b, void* arg) { InvokeBound(b, arg); }
void BoundInvoke_140614ad0(BindFunctor* b, void* arg) { InvokeBound(b, arg); }
void BoundInvoke_140614af0(BindFunctor* b, void* arg) { InvokeBound(b, arg); }
void BoundInvoke_140614b80(BindFunctor* b, void* arg) { InvokeBound(b, arg); }
void BoundInvoke_140614ba0(BindFunctor* b, void* arg) { InvokeBound(b, arg); }
void BoundInvoke_140614bc0(BindFunctor* b, void* arg) { InvokeBound(b, arg); }
void BoundInvoke_140614be0(BindFunctor* b, void* arg) { InvokeBound(b, arg); }

// 0x140614a60 / 0x140614b10: rect = (pos, pos + size) grown by padding
void sub_140614a60(u8* self) { GrowRect(self, 0xc8); }
void sub_140614b10(u8* self) { GrowRect(self, 0xd0); }

// ---------------------------------------------------------------------------
// 0x140614c60: SliderComponent::GetSliderButton()
void* SliderComponent_GetSliderButton(u8* self) {
    void* r = GB_FIELD(void*, self, 0xd8);
    if (r != nullptr) return r;
    {
        Name n;
        n.Sso("sliderButton", 12);
        u8* v = static_cast<u8*>(sub_1405cfad0(Parent(self) + 0x78, &n.s));
        EnsureType(v, 6);
        GB_FIELD(void*, self, 0xd8) = GB_FIELD(void*, v, 0x8);
        n.Done();
    }
    if (GB_FIELD(void*, self, 0xd8) == nullptr) {
        u8* parent = Parent(self);
        Name n;
        n.Ctor("sliderButton");
        GB_FIELD(void*, self, 0xd8) = sub_1405e9310(parent, &n.s);
        n.DoneCall();
    }
    return GB_FIELD(void*, self, 0xd8);
}

// 0x140614e10: SliderComponent::OnProgressChanged(Variant*)
void SliderComponent_OnProgressChanged(u8* self, u8* var) {
    EnsureType(var, 1);
    *GB_FIELD(float*, self, 0xc8) = GB_FIELD(float, var, 0x10);  // *m_pProgress
    if (sub_140614c60(self) == nullptr) return;
    float x;
    float y;
    {
        Name n;
        n.Sso("pos2d", 5);
        u8* v = static_cast<u8*>(sub_1405cfad0(GB_FIELD(u8*, self, 0xd8) + 0x78, &n.s));
        EnsureType(v, 3);
        x = GB_FIELD(float, v, 0x10);
        y = GB_FIELD(float, v, 0x14);
        n.Done();
    }
    float p = *GB_FIELD(float*, self, 0xc8);
    const float* size = GB_FIELD(float*, self, 0xa0);
    if (*GB_FIELD(u32*, self, 0xd0) != 0)
        y = p * size[1];
    else
        x = p * size[0];
    {
        Name n;
        n.Sso("pos2d", 5);
        u8* v = static_cast<u8*>(sub_1405cfad0(GB_FIELD(u8*, self, 0xd8) + 0x78, &n.s));
        SetVec2(v, x, y);
        n.Done();
    }
}

// 0x140615010: SliderComponent::SetPositionWithMouseClick(const CL_Vec2f*)
void SliderComponent_SetPositionWithMouseClick(u8* self, const float* pt) {
    if (sub_140614c60(self) == nullptr) return;
    const float* pos = GB_FIELD(float*, self, 0x98);
    const float* size = GB_FIELD(float*, self, 0xa0);
    float along;
    float length;
    if (*GB_FIELD(u32*, self, 0xd0) == 0) {
        along = pt[0] - pos[0];
        length = size[0];
    } else {
        along = pt[1] - pos[1];
        length = size[1];
    }
    float v = 0.0f;
    if (!(0.0f > along)) v = (length < along) ? length : along;  // minss
    float x;
    float y;
    {
        Name n;
        n.Sso("pos2d", 5);
        u8* var = static_cast<u8*>(sub_1405cfad0(GB_FIELD(u8*, self, 0xd8) + 0x78, &n.s));
        EnsureType(var, 3);
        x = GB_FIELD(float, var, 0x10);
        y = GB_FIELD(float, var, 0x14);
        n.Done();
    }
    if (*GB_FIELD(u32*, self, 0xd0) != 0)
        y = v;
    else
        x = v;
    {
        Name n;
        n.Sso("pos2d", 5);
        u8* var = static_cast<u8*>(sub_1405cfad0(GB_FIELD(u8*, self, 0xd8) + 0x78, &n.s));
        SetVec2(var, x, y);
        n.Done();
    }
    {
        Name n;
        n.Sso("progress", 8);
        u8* var = static_cast<u8*>(sub_1405cfad0(self + 0x40, &n.s));
        float prog = (length > 0.0f) ? v / length : 0.0f;
        SetFloat(var, prog);
        n.Done();
    }
}

// 0x1406152a0: SliderComponent::OnInput(VariantList*)
void SliderComponent_OnInput(u8* self, Variant* vl) {
    u8* v1 = reinterpret_cast<u8*>(&vl[1]);
    EnsureType(v1, 3);
    float pt[2];
    std::memcpy(pt, v1 + 0x10, 8);
    u8* v0 = reinterpret_cast<u8*>(&vl[0]);
    EnsureType(v0, 1);
    i32 msg = TruncToInt(GB_FIELD(float, v0, 0x10));
    if (msg == 1 || msg == 2) {
        u8* v2 = reinterpret_cast<u8*>(&vl[2]);
        EnsureType(v2, 5);
        i64 finger = GB_FIELD(i32, v2, 0x10);
        u8* app = sub_140008d50();
        u8* touch = TouchEntry(GB_FIELD(u8*, app, 0x9b8), finger);
        if (Parent(self) == GB_FIELD(u8*, touch, 0x18)) {
            float arg[2] = {pt[0], pt[1]};
            sub_140615010(self, arg);
        }
        return;
    }
    if (msg != 0) return;

    // MESSAGE_TYPE_GUI_CLICK_START: hit test with 12 px padding across the track
    const float* size = GB_FIELD(float*, self, 0xa0);
    const float* pos = GB_FIELD(float*, self, 0x98);
    float pad = GB_G(float, 0x140c917a0);
    float bottom = size[1] + pos[1];
    float right = size[0] + pos[0];
    float top = pos[1];
    float left = pos[0];
    float x = pt[0];
    if (*GB_FIELD(u32*, self, 0xd0) == 0) {
        bottom = bottom + pad;
        top = top - pad;
    } else {
        left = left - pad;
        right = right + pad;
    }
    if (!(x >= left) || !(right >= x)) {
        if (!(left >= x)) return;
        if (!(x >= right)) return;
    }
    float y = pt[1];
    if (!(y >= top) || !(bottom >= y)) {
        if (!(top >= y)) return;
        if (!(y >= bottom)) return;
    }
    std::memcpy(self + 0xe0, pt, 8);  // m_pClickStartPos
    u8* v2 = reinterpret_cast<u8*>(&vl[2]);
    EnsureType(v2, 5);
    i64 finger = GB_FIELD(i32, v2, 0x10);
    u8* app = sub_140008d50();
    u8* touch = TouchEntry(GB_FIELD(u8*, app, 0x9b8), finger);
    u8* parent = Parent(self);
    GB_FIELD(u8, touch, 0x0) = 1;  // SetWasHandled(true, parent)
    GB_FIELD(u8*, touch, 0x18) = parent;
    float arg[2] = {pt[0], pt[1]};
    sub_140615010(self, arg);
}

// ---------------------------------------------------------------------------
// 0x140615590 .. 0x140615a10: functor_manager<bind_t<...>>::manage
void BindManage_140615590(const u64* in, u64* out, u32 op) {
    BindManager(in, out, op, GB_GP(const char, 0x140c91770));  // SliderComponent, Variant*
}
void BindManage_140615620(const u64* in, u64* out, u32 op) {
    BindManager(in, out, op, GB_GP(const char, 0x140c91760));  // SliderComponent, VariantList*
}
void BindManage_1406156b0(const u64* in, u64* out, u32 op) {
    BindManager(in, out, op, GB_GP(const char, 0x140c91710));  // TouchDragComponent, VariantList*
}
void BindManage_140615740(const u64* in, u64* out, u32 op) {
    BindManager(in, out, op, GB_GP(const char, 0x140c916b0));  // TouchHandlerComponent, VariantList*
}
void BindManage_1406157d0(const u64* in, u64* out, u32 op) {
    BindManager(in, out, op, GB_GP(const char, 0x140c916a0));  // TouchHandlerComponent, Variant*
}
void BindManage_140615860(const u64* in, u64* out, u32 op) {
    BindManager(in, out, op, GB_GP(const char, 0x140c91640));  // TouchHandlerArcadeComponent, VariantList*
}
void BindManage_1406158f0(const u64* in, u64* out, u32 op) {
    BindManager(in, out, op, GB_GP(const char, 0x140c91630));  // TouchHandlerArcadeComponent, Variant*
}
void BindManage_140615980(const u64* in, u64* out, u32 op) {
    BindManager(in, out, op, GB_GP(const char, 0x140c91610));  // TyperComponent, VariantList*
}
void BindManage_140615a10(const u64* in, u64* out, u32 op) {
    BindManager(in, out, op, GB_GP(const char, 0x140c915f0));  // UnderlineRenderComponent, VariantList*
}

// ---------------------------------------------------------------------------
// 0x140615aa0: TouchDragComponent::~TouchDragComponent (complete object)
void TouchDragComponent_D1(u8* self) {
    GB_FIELD(void*, self, 0x0) = GB_GP(char, 0x140c91740);  // vtable for TouchDragComponent
    if (GB_FIELD(i32, self, 0xe8) != -1) ReleaseTouch(self, 0xe8);
    sub_1405ed160(self);
}

// 0x140615b20: TouchDragComponent::~TouchDragComponent (deleting, 0x100 bytes)
void TouchDragComponent_D0(u8* self) {
    GB_FIELD(void*, self, 0x0) = GB_GP(char, 0x140c91740);
    if (GB_FIELD(i32, self, 0xe8) != -1) ReleaseTouch(self, 0xe8);
    sub_1405ed160(self);
    sub_140af1ff0(self, 0x100);
}

// 0x140615ba0: TouchHandlerComponent::~TouchHandlerComponent (complete object)
void TouchHandlerComponent_D1(u8* self) {
    GB_FIELD(void*, self, 0x0) = GB_GP(char, 0x140c916f0);  // vtable for TouchHandlerComponent
    sub_1405ed160(self);
}

// 0x140615bb0: TouchHandlerComponent::~TouchHandlerComponent (deleting, 0xd8 bytes)
void TouchHandlerComponent_D0(u8* self) {
    GB_FIELD(void*, self, 0x0) = GB_GP(char, 0x140c916f0);
    sub_1405ed160(self);
    sub_140af1ff0(self, 0xd8);
}

// 0x140615be0: TouchHandlerArcadeComponent::~TouchHandlerArcadeComponent (complete object)
void TouchHandlerArcadeComponent_D1(u8* self) {
    GB_FIELD(void*, self, 0x0) = GB_GP(char, 0x140c91680);  // vtable for TouchHandlerArcadeComponent
    if (GB_FIELD(i32, self, 0xe0) != -1) {
        const u32* p = GB_FIELD(u32*, self, 0xc8);
        if (p != nullptr && *p == 0) ReleaseTouch(self, 0xe0);
    }
    sub_1405ed160(self);
}

// 0x140615c60: TouchHandlerArcadeComponent::~TouchHandlerArcadeComponent (deleting, 0x108 bytes)
void TouchHandlerArcadeComponent_D0(u8* self) {
    GB_FIELD(void*, self, 0x0) = GB_GP(char, 0x140c91680);
    if (GB_FIELD(i32, self, 0xe0) != -1) {
        const u32* p = GB_FIELD(u32*, self, 0xc8);
        if (p != nullptr && *p == 0) ReleaseTouch(self, 0xe0);
    }
    sub_1405ed160(self);
    sub_140af1ff0(self, 0x108);
}

}  // namespace proton

GB_HOOK(0x14060f480, proton::ScrollComponent_Ctor)
GB_HOOK(0x14060f580, proton::SelectButtonWithCustomInputComponent_D1)
GB_HOOK(0x14060f5a0, proton::SliderComponent_D1)
GB_HOOK(0x14060f5c0, proton::OverlayRenderComponent_OnAdd)
GB_HOOK(0x140610730, proton::RectRenderComponent_OnAdd)
GB_HOOK(0x1406112a0, proton::RenderScissorComponent_OnAdd)
GB_HOOK(0x140611930, proton::ScrollBarRenderComponent_OnAdd)
GB_HOOK(0x140612af0, proton::ScrollBarRenderComponent_OnOverMove)
GB_HOOK(0x140612f10, proton::ScrollComponent_OnAdd)
GB_HOOK(0x140614430, proton::SelectButtonWithCustomInputComponent_OnAdd)
GB_HOOK(0x140614a00, proton::BoundInvoke_140614a00)
GB_HOOK(0x140614a20, proton::BoundInvoke_140614a20)
GB_HOOK(0x140614a40, proton::BoundInvoke_140614a40)
GB_HOOK(0x140614a60, proton::sub_140614a60)
GB_HOOK(0x140614ad0, proton::BoundInvoke_140614ad0)
GB_HOOK(0x140614af0, proton::BoundInvoke_140614af0)
GB_HOOK(0x140614b10, proton::sub_140614b10)
GB_HOOK(0x140614b80, proton::BoundInvoke_140614b80)
GB_HOOK(0x140614ba0, proton::BoundInvoke_140614ba0)
GB_HOOK(0x140614bc0, proton::BoundInvoke_140614bc0)
GB_HOOK(0x140614be0, proton::BoundInvoke_140614be0)
GB_HOOK(0x140614c60, proton::SliderComponent_GetSliderButton)
GB_HOOK(0x140614e10, proton::SliderComponent_OnProgressChanged)
GB_HOOK(0x140615010, proton::SliderComponent_SetPositionWithMouseClick)
GB_HOOK(0x1406152a0, proton::SliderComponent_OnInput)
GB_HOOK(0x140615590, proton::BindManage_140615590)
GB_HOOK(0x140615620, proton::BindManage_140615620)
GB_HOOK(0x1406156b0, proton::BindManage_1406156b0)
GB_HOOK(0x140615740, proton::BindManage_140615740)
GB_HOOK(0x1406157d0, proton::BindManage_1406157d0)
GB_HOOK(0x140615860, proton::BindManage_140615860)
GB_HOOK(0x1406158f0, proton::BindManage_1406158f0)
GB_HOOK(0x140615980, proton::BindManage_140615980)
GB_HOOK(0x140615a10, proton::BindManage_140615a10)
GB_HOOK(0x140615aa0, proton::TouchDragComponent_D1)
GB_HOOK(0x140615b20, proton::TouchDragComponent_D0)
GB_HOOK(0x140615ba0, proton::TouchHandlerComponent_D1)
GB_HOOK(0x140615bb0, proton::TouchHandlerComponent_D0)
GB_HOOK(0x140615be0, proton::TouchHandlerArcadeComponent_D1)
GB_HOOK(0x140615c60, proton::TouchHandlerArcadeComponent_D0)
