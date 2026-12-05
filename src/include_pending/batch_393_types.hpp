// Batch 393 (pr-0394) pending types and shared inline helpers: Proton
// TouchDragComponent, TouchHandlerComponent, TouchHandlerArcadeComponent,
// TyperComponent, UnderlineRenderComponent, AdProvider(Flurry) defaults,
// TextRender/TextBoxRender destructors (0x140617c00..0x14061ff0f).
// Layouts observed in rebuild-asm/text/chunks/140617c00.asm.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gb/orig.hpp>

namespace proton::b393 {

// libstdc++ __cxx11 std::string as laid out in the original.
struct RawStr {
    char* p;                 // +0x00
    std::uint64_t n;         // +0x08
    union {
        char buf[16];        // +0x10 SSO buffer
        std::uint64_t cap;   // +0x10 capacity when heap-allocated
    };
};
static_assert(offsetof(RawStr, p) == 0x00);
static_assert(offsetof(RawStr, n) == 0x08);
static_assert(offsetof(RawStr, buf) == 0x10);
static_assert(sizeof(RawStr) == 0x20);

// Proton Variant (stride 0x48 in a VariantList).  Types: 1 float, 3 vector2,
// 5 uint32, 6 entity, 7 component, 8 rect.
struct Variant {
    std::int32_t type;               // +0x00 m_type
    std::uint32_t pad_04;            // +0x04
    void* pvoid;                     // +0x08 m_pVoid
    alignas(8) std::uint8_t var[16]; // +0x10 m_var
    RawStr str;                      // +0x20 m_string
    void* sig_on_changed;            // +0x40 m_pSig_onChanged (impl pointer at +0x8)
};
static_assert(offsetof(Variant, type) == 0x00);
static_assert(offsetof(Variant, pvoid) == 0x08);
static_assert(offsetof(Variant, var) == 0x10);
static_assert(offsetof(Variant, str) == 0x20);
static_assert(offsetof(Variant, sig_on_changed) == 0x40);
static_assert(sizeof(Variant) == 0x48);

// Proton TouchTrackInfo (BaseApp::m_touchTracker element, stride 40 proven by
// the inlined BaseApp::GetTouch index arithmetic).
struct TouchTrackInfo {
    std::uint8_t was_handled;        // +0x00 m_bHandled
    std::uint8_t was_pre_handled;    // +0x01 m_bPreHandled
    std::uint8_t unknown_02[2];
    float pos_x;                     // +0x04 m_vPos.x
    float pos_y;                     // +0x08 m_vPos.y
    std::uint8_t unknown_0c[0x0c];
    void* entity_handled;            // +0x18 m_pEntityThatHandledIt
    std::uint8_t unknown_20[8];
};
static_assert(offsetof(TouchTrackInfo, was_pre_handled) == 0x01);
static_assert(offsetof(TouchTrackInfo, pos_x) == 0x04);
static_assert(offsetof(TouchTrackInfo, pos_y) == 0x08);
static_assert(offsetof(TouchTrackInfo, entity_handled) == 0x18);
static_assert(sizeof(TouchTrackInfo) == 0x28);

// Common EntityComponent head (vtable, trackable, m_parent, m_sharedDB).
struct ComponentHead {
    void* vtable;                    // +0x00
    std::uint8_t trackable[0x30];    // +0x08 boost::signals2::trackable
    char* parent;                    // +0x38 m_parent (Entity*; its VariantDB is at +0x78)
    std::uint8_t shared_db[0x58];    // +0x40 VariantDB (size not proven)
};
static_assert(offsetof(ComponentHead, trackable) == 0x08);
static_assert(offsetof(ComponentHead, parent) == 0x38);
static_assert(offsetof(ComponentHead, shared_db) == 0x40);

// shared/Entity/TouchDragComponent.h
struct TouchDragComponent {
    ComponentHead h;
    std::uint32_t* limited_to_finger_id;  // +0x98 m_pLimitedToThisFingerID
    std::uint32_t* disabled;              // +0xa0 m_pDisabled
    std::uint32_t* visual_style;          // +0xa8 m_pVisualStyle
    float* pos2d;                         // +0xb0 m_pPos2d
    float* size2d;                        // +0xb8 m_pSize2d
    float* mult;                          // +0xc0 m_pMult (unused here)
    std::uint32_t* swap_x_and_y;          // +0xc8 m_pSwapXAndY
    std::uint32_t* reverse_x;             // +0xd0 m_pReverseX
    std::uint32_t* reverse_y;             // +0xd8 m_pReverseY
    float last_pos[2];                    // +0xe0 m_lastPos
    std::int32_t active_finger_id;        // +0xe8 m_activeFingerID
    std::uint32_t pad_ec;
    void* on_touch_drag_update;           // +0xf0 m_pOnTouchDragUpdate (FunctionObject*)
    float* touch_padding;                 // +0xf8 m_pTouchPadding
};
static_assert(offsetof(TouchDragComponent, limited_to_finger_id) == 0x98);
static_assert(offsetof(TouchDragComponent, disabled) == 0xa0);
static_assert(offsetof(TouchDragComponent, visual_style) == 0xa8);
static_assert(offsetof(TouchDragComponent, pos2d) == 0xb0);
static_assert(offsetof(TouchDragComponent, size2d) == 0xb8);
static_assert(offsetof(TouchDragComponent, swap_x_and_y) == 0xc8);
static_assert(offsetof(TouchDragComponent, reverse_x) == 0xd0);
static_assert(offsetof(TouchDragComponent, reverse_y) == 0xd8);
static_assert(offsetof(TouchDragComponent, last_pos) == 0xe0);
static_assert(offsetof(TouchDragComponent, active_finger_id) == 0xe8);
static_assert(offsetof(TouchDragComponent, on_touch_drag_update) == 0xf0);
static_assert(offsetof(TouchDragComponent, touch_padding) == 0xf8);

// shared/Entity/TouchHandlerComponent.h
struct TouchHandlerComponent {
    ComponentHead h;
    Variant* touch_over;                  // +0x98 m_pTouchOver
    float* size2d;                        // +0xa0 m_pSize2d
    float* pos2d;                         // +0xa8 m_pPos2d
    float* touch_padding;                 // +0xb0 m_pTouchPadding
    std::uint32_t* alignment;             // +0xb8 m_pAlignment
    std::uint32_t* ignore_outside_rect;   // +0xc0 m_pIgnoreTouchesOutsideRect
    float touch_area[4];                  // +0xc8 m_touchArea (left, top, right, bottom)
};
static_assert(offsetof(TouchHandlerComponent, touch_over) == 0x98);
static_assert(offsetof(TouchHandlerComponent, size2d) == 0xa0);
static_assert(offsetof(TouchHandlerComponent, pos2d) == 0xa8);
static_assert(offsetof(TouchHandlerComponent, touch_padding) == 0xb0);
static_assert(offsetof(TouchHandlerComponent, alignment) == 0xb8);
static_assert(offsetof(TouchHandlerComponent, ignore_outside_rect) == 0xc0);
static_assert(offsetof(TouchHandlerComponent, touch_area) == 0xc8);

// shared/Entity/TouchHandlerArcadeComponent.h
struct TouchHandlerArcadeComponent {
    ComponentHead h;
    Variant* touch_over;                  // +0x98 m_pTouchOver
    float* size2d;                        // +0xa0 m_pSize2d
    float* pos2d;                         // +0xa8 m_pPos2d
    float* touch_padding;                 // +0xb0 m_pTouchPadding
    std::uint32_t* alignment;             // +0xb8 m_pAlignment
    std::uint32_t* allow_slide_ons;       // +0xc0 m_pAllowSlideOns
    std::uint32_t* dont_claim_ownership;  // +0xc8 m_pDontClaimOwnership
    float touch_area[4];                  // +0xd0 m_touchArea (left, top, right, bottom)
    std::int32_t active_finger;           // +0xe0 m_activeFinger
    std::int32_t second_finger;           // +0xe4 m_secondFinger
    float finger_start_pos[2];            // +0xe8 m_fingerStartPos
    float second_finger_start_pos[2];     // +0xf0 m_secondFingerStartPos
    std::uint8_t is_pinching;             // +0xf8 m_bIsPinching
    std::uint8_t unknown_f9[7];
    std::uint32_t* disabled;              // +0x100 m_pDisabled
};
static_assert(offsetof(TouchHandlerArcadeComponent, touch_over) == 0x98);
static_assert(offsetof(TouchHandlerArcadeComponent, size2d) == 0xa0);
static_assert(offsetof(TouchHandlerArcadeComponent, pos2d) == 0xa8);
static_assert(offsetof(TouchHandlerArcadeComponent, touch_padding) == 0xb0);
static_assert(offsetof(TouchHandlerArcadeComponent, alignment) == 0xb8);
static_assert(offsetof(TouchHandlerArcadeComponent, allow_slide_ons) == 0xc0);
static_assert(offsetof(TouchHandlerArcadeComponent, dont_claim_ownership) == 0xc8);
static_assert(offsetof(TouchHandlerArcadeComponent, touch_area) == 0xd0);
static_assert(offsetof(TouchHandlerArcadeComponent, active_finger) == 0xe0);
static_assert(offsetof(TouchHandlerArcadeComponent, second_finger) == 0xe4);
static_assert(offsetof(TouchHandlerArcadeComponent, finger_start_pos) == 0xe8);
static_assert(offsetof(TouchHandlerArcadeComponent, second_finger_start_pos) == 0xf0);
static_assert(offsetof(TouchHandlerArcadeComponent, is_pinching) == 0xf8);
static_assert(offsetof(TouchHandlerArcadeComponent, disabled) == 0x100);

// shared/Entity/TyperComponent.h
struct TyperComponent {
    ComponentHead h;
    std::uint32_t* mode;                  // +0x98 m_pMode
    std::uint32_t* update_speed_ms;       // +0xa0 m_pUpdateSpeedMS
    std::uint32_t timer;                  // +0xa8 m_timer
    std::int32_t cur_pos;                 // +0xac m_curPos
    std::uint32_t* paused;                // +0xb0 m_pPaused
    RawStr* text;                         // +0xb8 m_pText
};
static_assert(offsetof(TyperComponent, mode) == 0x98);
static_assert(offsetof(TyperComponent, update_speed_ms) == 0xa0);
static_assert(offsetof(TyperComponent, timer) == 0xa8);
static_assert(offsetof(TyperComponent, cur_pos) == 0xac);
static_assert(offsetof(TyperComponent, paused) == 0xb0);
static_assert(offsetof(TyperComponent, text) == 0xb8);

// shared/Entity/UnderlineRenderComponent.h
struct UnderlineRenderComponent {
    ComponentHead h;
    float* pos2d;                         // +0x98 m_pPos2d
    float* size2d;                        // +0xa0 m_pSize2d
    std::uint32_t* color;                 // +0xa8 m_pColor
    std::uint32_t* color_mod;             // +0xb0 m_pColorMod
    float* alpha;                         // +0xb8 m_pAlpha
    float* scale2d;                       // +0xc0 m_pScale2d
    std::uint32_t* alignment;             // +0xc8 m_pAlignment
    float* rotation;                      // +0xd0 m_pRotation
};
static_assert(offsetof(UnderlineRenderComponent, pos2d) == 0x98);
static_assert(offsetof(UnderlineRenderComponent, size2d) == 0xa0);
static_assert(offsetof(UnderlineRenderComponent, color) == 0xa8);
static_assert(offsetof(UnderlineRenderComponent, color_mod) == 0xb0);
static_assert(offsetof(UnderlineRenderComponent, alpha) == 0xb8);
static_assert(offsetof(UnderlineRenderComponent, scale2d) == 0xc0);
static_assert(offsetof(UnderlineRenderComponent, alignment) == 0xc8);
static_assert(offsetof(UnderlineRenderComponent, rotation) == 0xd0);

// TextBoxRenderComponent: the std::deque<std::string> destroyed by its
// destructor (32-byte elements, 16 per 512-byte node).
struct TextBoxRenderComponent {
    std::uint8_t unknown_00[0xf8];
    RawStr** map;                         // +0xf8 _M_map
    std::uint64_t map_size;               // +0x100 _M_map_size
    RawStr* start_cur;                    // +0x108
    RawStr* start_first;                  // +0x110
    RawStr* start_last;                   // +0x118
    RawStr** start_node;                  // +0x120
    RawStr* finish_cur;                   // +0x128
    RawStr* finish_first;                 // +0x130
    RawStr* finish_last;                  // +0x138
    RawStr** finish_node;                 // +0x140
};
static_assert(offsetof(TextBoxRenderComponent, map) == 0xf8);
static_assert(offsetof(TextBoxRenderComponent, map_size) == 0x100);
static_assert(offsetof(TextBoxRenderComponent, start_cur) == 0x108);
static_assert(offsetof(TextBoxRenderComponent, start_last) == 0x118);
static_assert(offsetof(TextBoxRenderComponent, start_node) == 0x120);
static_assert(offsetof(TextBoxRenderComponent, finish_cur) == 0x128);
static_assert(offsetof(TextBoxRenderComponent, finish_first) == 0x130);
static_assert(offsetof(TextBoxRenderComponent, finish_node) == 0x140);

// AdProviderFlurry (shared/Ad/AdProviderFlurry.h): one std::string at +0x10;
// the deleting destructor frees 0x30 bytes.
struct AdProviderFlurry {
    void* vtable;                         // +0x00
    std::int32_t ad_provider_type;        // +0x08 m_adProviderType
    std::uint32_t pad_0c;
    RawStr str_10;                        // +0x10
};
static_assert(offsetof(AdProviderFlurry, str_10) == 0x10);
static_assert(sizeof(AdProviderFlurry) == 0x30);

// Class with vtable 0x140bedca0+0x10 (no RTTI): four strings and two handles
// released through the object returned by sub_14030d300 (slot +0x30).
struct UnknownBedcb0 {
    void* vtable;                         // +0x00
    RawStr str_08;                        // +0x08
    RawStr str_28;                        // +0x28
    RawStr str_48;                        // +0x48
    RawStr str_68;                        // +0x68
    std::uint8_t unknown_88[8];
    std::uint64_t handle_90;              // +0x90
    std::uint64_t handle_98;              // +0x98
};
static_assert(offsetof(UnknownBedcb0, str_08) == 0x08);
static_assert(offsetof(UnknownBedcb0, str_28) == 0x28);
static_assert(offsetof(UnknownBedcb0, str_48) == 0x48);
static_assert(offsetof(UnknownBedcb0, str_68) == 0x68);
static_assert(offsetof(UnknownBedcb0, handle_90) == 0x90);
static_assert(offsetof(UnknownBedcb0, handle_98) == 0x98);

}  // namespace proton::b393

// ----------------------------------------------------------------- originals
extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                                    // operator delete(void*, size_t)
char* sub_140ad2550(proton::b393::RawStr* s, std::uint64_t* cap, std::uint64_t old); // basic_string::_M_create
void sub_140ad2440(proton::b393::RawStr* d, const proton::b393::RawStr* s);         // basic_string::_M_assign
void sub_140acf650(proton::b393::RawStr* s);                                        // basic_string::~basic_string
void sub_140075c40(proton::b393::RawStr* s, const char* lit, void* alloc);          // string(const char*, const alloc&)
void sub_140088440(proton::b393::RawStr* s, const char* b, const char* e, std::uint64_t tag);  // _M_construct(b, e, fwd_tag)
proton::b393::Variant* sub_1405cfad0(void* db, proton::b393::RawStr* name);                    // VariantDB::GetVar
proton::b393::Variant* sub_1405cf700(void* db, proton::b393::RawStr* name, proton::b393::Variant* def);  // VariantDB::GetVarWithDefault
void* sub_1405cff00(void* db, proton::b393::RawStr* name);                          // VariantDB::GetFunction
void* sub_1405cfe50(void* db, proton::b393::RawStr* name);                          // VariantDB::GetFunctionIfExists
void sub_140622750(proton::b393::Variant* v);                                       // Variant::~Variant
void sub_140627e00(proton::b393::Variant* v, proton::b393::RawStr* s);              // Variant::Set(const string&)
void sub_140088ca0(void* sig_impl, proton::b393::Variant* v);                       // onChanged signal call
void sub_14008d190(void* sig_impl, void* vlist);                                    // FunctionObject sig_function(VariantList*)
void* sub_140623680(proton::b393::Variant* v);                                      // Variant::GetSigOnChanged
void sub_1400072b0(void* list, proton::b393::Variant* a, proton::b393::Variant* b, proton::b393::Variant* c);  // VariantList(v0,v1,v2)
void sub_14028f100(void* list, proton::b393::Variant* a, proton::b393::Variant* b, proton::b393::Variant* c,
                   proton::b393::Variant* d);                                       // VariantList(v0,v1,v2,v3)
char* sub_140008d50();                                                              // GetBaseApp()
bool sub_14010e040(float left, float right, float top, float bottom, float x, float y);  // CL_Rectf::contains (.isra)
void sub_140305160(const char* fmt, ...);                                           // LogMsg
void sub_1400ab140(void* src_fn, void* dst_fn);                                     // boost::function assign (VariantList*)
void sub_14010e220(void* src_fn, void* dst_fn);                                     // boost::function assign (Variant*)
void sub_140001b10(void* slot, void* trackable);                                    // slot::track
void sub_140097750(void* conn, void* impl, const std::int32_t* group, void* slot);  // signal.connect(group, slot)
void sub_14010eac0(void* conn, void* impl, void* slot);                             // signal.connect(slot)
void sub_140001ae0(void* pn);                                                       // sp_counted_base::weak_release
void sub_1400040b0(void* slot);                                                     // slot<void(VariantList*)>::~slot
void sub_1400f9330(void* slot);                                                     // slot<void(Variant*)>::~slot
void sub_140078310(void* slot);                                                     // slot tracked-objects vector dtor
void sub_1400014a0(void* pn);                                                       // sp_counted_base::destroy (default)
}

namespace proton::b393 {

using ManagerFn = void (*)(void* in, void* out, std::int32_t op);

inline void FireChanged(Variant* v) {
    void* sig = v->sig_on_changed;
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
}

inline void DisposeStr(RawStr* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Inlined std::string(const char*) of a literal of known length.
inline void StrInitInline(RawStr* s, const char* lit, std::uint64_t n) {
    s->p = s->buf;
    if (n > 15) {
        std::uint64_t c = n;
        s->p = sub_140ad2550(s, &c, 0);
        s->cap = c;
    }
    __builtin_memcpy(s->p, lit, n);
    s->n = n;
    s->p[n] = 0;
}

// Temporary key string.  Normal destruction is the inlined ~basic_string;
// ReleaseOOL() is used where the original calls the out-of-line destructor.
struct Key {
    RawStr s;
    bool live;
    explicit Key(const char* lit) : live(true) {
        char alloc;
        sub_140075c40(&s, lit, &alloc);
    }
    Key(const char* lit, std::uint64_t n) : live(true) { StrInitInline(&s, lit, n); }
    // std::string(begin, end) through the out-of-line _M_construct.
    Key(const char* b, const char* e) : live(true) {
        s.p = s.buf;
        sub_140088440(&s, b, e, 0);
    }
    ~Key() {
        if (live) DisposeStr(&s);
    }
    void ReleaseOOL() {
        live = false;
        sub_140acf650(&s);
    }
    void Release() {
        live = false;
        DisposeStr(&s);
    }
    Key(const Key&) = delete;
    Key& operator=(const Key&) = delete;
};

inline void VarInit(Variant* v, std::int32_t type) {
    v->type = type;
    v->str.p = v->str.buf;
    v->str.n = 0;
    v->str.buf[0] = 0;
    v->sig_on_changed = nullptr;
}

// Temporary Variant (GetVarWithDefault default / VariantList argument).
struct VarTemp {
    Variant v;
    bool live;
    explicit VarTemp(std::int32_t type) : live(true) { VarInit(&v, type); }
    ~VarTemp() {
        if (live) sub_140622750(&v);
    }
    void Destroy() {
        live = false;
        sub_140622750(&v);
    }
    VarTemp(const VarTemp&) = delete;
    VarTemp& operator=(const VarTemp&) = delete;
};

// Variant::Get*(): an unset Variant becomes the requested type with a zero value.
inline std::uint32_t* GetU32(Variant* v) {
    if (v->type == 0) {
        v->type = 5;
        GB_FIELD(std::uint32_t, v->var, 0) = 0;
        FireChanged(v);
    }
    return reinterpret_cast<std::uint32_t*>(v->var);
}
inline float* GetFloat(Variant* v) {
    if (v->type == 0) {
        v->type = 1;
        GB_FIELD(std::uint32_t, v->var, 0) = 0;
        FireChanged(v);
    }
    return reinterpret_cast<float*>(v->var);
}
inline float* GetVec2(Variant* v) {
    if (v->type == 0) {
        v->type = 3;
        GB_FIELD(std::uint64_t, v->var, 0) = 0;
        FireChanged(v);
    }
    return reinterpret_cast<float*>(v->var);
}
inline float* GetRect(Variant* v) {
    if (v->type == 0) {
        v->type = 8;
        GB_FIELD(std::uint64_t, v->var, 0) = 0;
        GB_FIELD(std::uint64_t, v->var, 8) = 0;
        FireChanged(v);
    }
    return reinterpret_cast<float*>(v->var);
}
inline void SetU32(Variant* v, std::uint32_t x) {
    v->type = 5;
    GB_FIELD(std::uint32_t, v->var, 0) = x;
    FireChanged(v);
}

// Inlined Variant::operator= (Set(const Variant&)).
inline void VarAssign(Variant* d, const Variant* s) {
    d->type = s->type;
    __builtin_memcpy(&d->pvoid, &s->pvoid, sizeof(void*));
    __builtin_memcpy(d->var, s->var, 16);
    sub_140ad2440(&d->str, &s->str);
    FireChanged(d);
}

// VariantList (8 Variants, 0x240 bytes).  live after construction.
struct VList {
    Variant v[8];
    bool live = false;
    void InitDefault() {
        for (int i = 0; i < 8; ++i) VarInit(&v[i], 0);
        live = true;
    }
    void Destroy() {
        live = false;
        for (int i = 7; i >= 0; --i) sub_140622750(&v[i]);
    }
    ~VList() {
        if (live) Destroy();
    }
};

// Temporary Variants of a VariantList(...) expression.  t[0] is the last
// argument (constructed first, destroyed last).
template <int N>
struct ArgTemps {
    Variant t[N];
    bool live = true;
    void Destroy() {
        live = false;
        for (int i = N - 1; i >= 0; --i) sub_140622750(&t[i]);
    }
    ~ArgTemps() {
        if (live) Destroy();
    }
};
template <int N>
inline void InitArgTemps(ArgTemps<N>* a) {
    for (int i = 0; i < N; ++i) VarInit(&a->t[i], 0);
}
// Inlined VariantList(v0..vN-1): list[i] = argument i.
template <int N>
inline void AssignList(VList* l, ArgTemps<N>* a) {
    for (int i = 0; i < N; ++i) VarAssign(&l->v[i], &a->t[N - 1 - i]);
}

inline void ArgVec2(Variant* v, const float* pt) {
    VarInit(v, 3);
    __builtin_memcpy(v->var, pt, 8);
}
inline void ArgU32(Variant* v, std::uint32_t x) {
    VarInit(v, 5);
    GB_FIELD(std::uint32_t, v->var, 0) = x;
}
inline void ArgPtr(Variant* v, std::int32_t type, void* p) {
    VarInit(v, type);
    v->pvoid = p;
}
inline void ArgFloat(Variant* v, float x) {
    VarInit(v, 1);
    GB_FIELD(float, v->var, 0) = x;
}

// FunctionObject::sig_function(&list).
inline void CallFunction(void* fobj, void* list) { sub_14008d190(GB_FIELD(void*, fobj, 0x18), list); }

// Inlined CL_Rectf::contains(pt) (accepts either orientation; false on NaN).
inline bool RectContains(const float* r, float x, float y) {
    if (!((x >= r[0] && r[2] >= x) || (r[0] >= x && x >= r[2]))) return false;
    return (y >= r[1] && r[3] >= y) || (r[1] >= y && y >= r[3]);
}

// Inlined BaseApp::GetTouch(index).
inline TouchTrackInfo* GetTouch(char* app, std::int32_t index) {
    TouchTrackInfo* base = GB_FIELD(TouchTrackInfo*, app, 0x9b8);
    if (index > 11) return base + 11;
    return base + index;
}

struct BFn {
    std::uintptr_t vt;
    std::uint64_t st[3];
};

inline void BFnDestroy(std::uintptr_t vt, void* storage) {
    if (vt != 0 && (vt & 1) == 0) {
        ManagerFn m = *reinterpret_cast<ManagerFn*>(vt & ~static_cast<std::uintptr_t>(1));
        if (m != nullptr) m(storage, storage, 2);
    }
}

struct Conn {
    void* px;
    void* pn;
};

struct TmpFnGuard {
    BFn* fn;
    bool armed;
    ~TmpFnGuard() {
        if (armed) BFnDestroy(fn->vt, fn->st);
    }
};

// signals2 slot under construction: on unwind destroy its function and the
// tracked-objects vector (what the original landing pad does).
struct PartialSlotGuard {
    std::uint8_t* slot;
    bool armed;
    ~PartialSlotGuard() {
        if (!armed) return;
        BFnDestroy(GB_FIELD(std::uintptr_t, slot, 0x18), slot + 0x20);
        sub_140078310(slot);
    }
};

struct SlotGuard {
    void* slot;
    void (*dtor)(void*);
    ~SlotGuard() { dtor(slot); }
};

// Inlined boost::detail::weak_count destructor (sp_counted_base::weak_release).
inline void WeakReleaseInline(void* pn) {
    if (pn == nullptr) return;
    if (__atomic_sub_fetch(&GB_FIELD(std::int32_t, pn, 0xc), 1, __ATOMIC_ACQ_REL) != 0) return;
    void** vt = *static_cast<void***>(pn);
    auto destroy = reinterpret_cast<void (*)(void*)>(vt[3]);
    if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0)) {
        reinterpret_cast<void (*)(void*)>(vt[1])(pn);
    } else {
        destroy(pn);
    }
}

// fobj->sig_function.connect(1, boost::bind(cb, self, _1)); the caller keeps
// the key string alive around this.
inline void ConnectFunction(ComponentHead* self, void* fobj, void* cb, std::uint64_t fnvt_va,
                            bool inline_release) {
    BFn tmp;
    tmp.st[1] = 0;
    tmp.st[0] = reinterpret_cast<std::uint64_t>(cb);
    tmp.st[2] = reinterpret_cast<std::uint64_t>(self);
    tmp.vt = reinterpret_cast<std::uintptr_t>(GB_GP(char, fnvt_va)) | 1;
    alignas(16) std::uint8_t slot[0x48];
    __builtin_memset(slot, 0, 0x20);
    {
        PartialSlotGuard pg{slot, true};
        TmpFnGuard tg{&tmp, true};
        sub_1400ab140(&tmp, slot + 0x18);
        tg.armed = false;
        pg.armed = false;
    }
    BFnDestroy(tmp.vt, tmp.st);
    SlotGuard sg{slot, &sub_1400040b0};
    sub_140001b10(slot, self->trackable);
    std::int32_t group = 1;
    Conn c;
    sub_140097750(&c, GB_FIELD(void*, fobj, 0x18), &group, slot);
    if (inline_release) {
        WeakReleaseInline(c.pn);
    } else if (c.pn != nullptr) {
        sub_140001ae0(c.pn);
    }
}

// GetParent()->GetVar(name)->GetSigOnChanged()->connect(boost::bind(cb, self, _1)).
inline void ConnectVarChanged(ComponentHead* self, const char* name, void* cb, std::uint64_t fnvt_va) {
    Key key(name);
    Variant* var = sub_1405cfad0(self->parent + 0x78, &key.s);
    std::uint8_t* sig = static_cast<std::uint8_t*>(sub_140623680(var));
    BFn tmp;
    tmp.st[1] = 0;
    tmp.st[0] = reinterpret_cast<std::uint64_t>(cb);
    tmp.st[2] = reinterpret_cast<std::uint64_t>(self);
    tmp.vt = reinterpret_cast<std::uintptr_t>(GB_GP(char, fnvt_va)) | 1;
    alignas(16) std::uint8_t slot[0x40];
    __builtin_memset(slot, 0, 0x20);
    {
        PartialSlotGuard pg{slot, true};
        TmpFnGuard tg{&tmp, true};
        sub_14010e220(&tmp, slot + 0x18);
        tg.armed = false;
        pg.armed = false;
    }
    BFnDestroy(tmp.vt, tmp.st);
    SlotGuard sg{slot, &sub_1400f9330};
    sub_140001b10(slot, self->trackable);
    Conn c;
    sub_14010eac0(&c, GB_FIELD(void*, sig, 0x8), slot);
    if (c.pn != nullptr) sub_140001ae0(c.pn);
}

}  // namespace proton::b393
