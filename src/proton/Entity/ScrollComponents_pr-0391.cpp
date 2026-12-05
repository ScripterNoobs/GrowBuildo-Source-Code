// Batch pr-0391 (index 390): Proton entity components
// (shared/Entity/ScrollComponent.cpp, OverlayRenderComponent.cpp,
// RectRenderComponent.cpp, RenderScissorComponent.cpp,
// ScrollBarRenderComponent.cpp, SelectButtonWithCustomInputComponent.cpp,
// SliderComponent.cpp): member functions bound through boost::bind, the
// boost::function managers of those binds, destructors and constructors.
// Translated from the assembly (rebuild-asm chunks/14060bdd0.asm, objdump of
// 0x14060bdd0..0x14060f480), cross-checked with Hex-Rays and upstream Proton.
// Inlined Variant getters (Get(n).GetVector2()/GetUINT32()/GetFloat()) are
// reproduced exactly: lazily set the type, fire m_pSig_onChanged, read back.
// Float operand order follows the binary (operands of + and * as encoded).
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_390_types.hpp"

extern "C" {
void* sub_140088ca0(void* sig_impl, void* variant);   // fire Variant::m_sig_onChanged
char* sub_140008d50();                                 // GetBaseApp()
void sub_14060baa0(void* scroll, float dx, float dy, int force);  // ScrollComponent::SetPosition (isra)
std::uint32_t sub_1405c4590(std::uint32_t c, std::uint32_t mod, float alpha);  // ColorCombine
std::uint32_t sub_1405c44d0(std::uint32_t c, std::uint32_t c2, float t);       // ColorCombineMix
void sub_1405db770(void* surf, float x, float y, std::int32_t frame_x, std::int32_t frame_y,
                   std::uint32_t color, float rotation, void* rot_pt);           // SurfaceAnim::BlitAnim
void sub_1405e09b0(void* surf, float x, float y, std::int32_t frame_x, std::int32_t frame_y,
                   void* scale, std::uint32_t color, float rotation, void* rot_pt,
                   std::int32_t flip_x, std::int32_t flip_y, void* fbo,
                   void* padding);                                               // BlitScaledAnim (constprop)
void sub_1405e3160();                                  // g_globalBatcher.Flush()
void sub_1405c4eb0();                                  // SetupOrtho()
void sub_1405c48a0(float angle, void* pt);             // PushRotationMatrix
void sub_1405c56f0(void* rect, std::uint32_t color, std::uint32_t border, void* surf);  // DrawFilledBitmapRect
void sub_1405c56b0(void* rect, std::uint32_t color);   // DrawFilledRect(CL_Rectf&, color)
void sub_1405c5ae0(float x, float y, float w, float h, std::uint32_t color, float width);  // DrawRect
void sub_1405c4ed0(std::uint32_t color, float x1, float y1, float x2, float y2, float width);  // DrawLine
void sub_1405c51a0(std::uint32_t color, float x, float y, float w, float h);  // DrawFilledRect(x,y,w,h)
void* sub_1405c4890(void* out, const void* in);        // ConvertFakeScreenRectToReal
float sub_1405c4810(float v);                          // iPadMapX
float sub_1405c47e0(float v);                          // iPadMapY
void* sub_1405d58c0(void* rm, void* name, int add_base_path);  // ResourceManager::GetSurfaceAnim
void* sub_1406163e0(float* out, const float* angle);   // CL_Mat4f::rotate (constprop 0,0,1)
void* sub_1406162c0(float* self, const float* other);  // CL_Mat4f::multiply
void* sub_1406164c0(float* out, float m0, float m1, float m2, float m3, float m4, float m5,
                    float m6, float m7, float m8, float m9, float m10, float m11, float m12,
                    float m13, float m14, float m15, const float* v);  // get_transformed_point (isra)
void* sub_140001db0(void* variant);                    // Variant::GetVector2 (out of line)
void sub_1405f3840(void* ent, std::int32_t recursive, float alpha, std::int32_t ms);  // FadeEntity
void sub_1405f61e0(void* ent);                         // FakeClickAnEntity
void sub_140305160(const char* fmt, ...);              // LogMsg
void sub_1405cda10(void* surf);                        // SurfaceAnim deleting dtor (devirt target)
void sub_1405cd950(void* surf);                        // Surface::~Surface
void* sub_1405ed160(void* comp);                       // EntityComponent::~EntityComponent
void* sub_1405ece20(void* comp);                       // EntityComponent::OnRemove
void sub_1405eb320(void* comp);                        // EntityComponent::EntityComponent
void sub_140af1ff0(void* p, std::uint64_t size);       // operator delete(void*, size_t)
void sub_140acf650(void* str);                         // std::string::_M_dispose (landing pad)
void sub_140ad2440(void* dst, void* src);              // std::string assign (SetName)
bool sub_140a847f0(const void* a, const void* b);      // std::type_info::operator==
}

namespace proton {

namespace {

using b390::ComponentHead;
using b390::OverlayRenderComponent;
using b390::RectRenderComponent;
using b390::Rectf;
using b390::RenderScissorComponent;
using b390::ScrollBarRenderComponent;
using b390::ScrollComponent;
using b390::SelectButtonWithCustomInputComponent;
using b390::SurfaceAnim;
using b390::TouchTrackInfo;
using b390::Variant;
using b390::VariantList;
using b390::Vec2;
using gt::inventory::CxxString;

using GlEnumFn = void (*)(std::uint32_t);
using GlGetBoolFn = void (*)(std::uint32_t, std::uint8_t*);
using GlGetIntFn = void (*)(std::uint32_t, std::int32_t*);
using GlScissorFn = void (*)(std::int32_t, std::int32_t, std::int32_t, std::int32_t);
using GlVoidFn = void (*)();

// IAT slots (OPENGL32.dll).
constexpr std::uint64_t kGlDisable = 0x140df4de8;
constexpr std::uint64_t kGlEnable = 0x140df4e08;
constexpr std::uint64_t kGlGetBooleanv = 0x140df4e20;
constexpr std::uint64_t kGlGetIntegerv = 0x140df4e38;
constexpr std::uint64_t kGlPopMatrix = 0x140df4ea0;
constexpr std::uint64_t kGlScissor = 0x140df4ec8;
constexpr std::uint32_t kGlScissorTest = 0xc11;
constexpr std::uint32_t kGlScissorBox = 0xc10;

// cvttss2si (32/64 bit), defined for every input.
inline std::int32_t Cvtt32(float f) { return _mm_cvtt_ss2si(_mm_set_ss(f)); }
inline std::int64_t Cvtt64(float f) { return _mm_cvttss_si64(_mm_set_ss(f)); }

inline void Fire(Variant* v) {
    sub_140088ca0(*reinterpret_cast<void**>(static_cast<char*>(v->sig) + 8), v);
}

// Inlined Variant::GetVector2(): type 0 -> Set(CL_Vec2f(0,0)).
inline Vec2* GetVec2(Variant* v) {
    if (v->type == 0) {
        v->type = 3;
        v->u64 = 0;
        if (v->sig != nullptr) Fire(v);
    }
    return &v->vec;
}

// Inlined Variant::GetUINT32(): type 0 -> Set(uint32(0)).
inline std::uint32_t GetU32(Variant* v) {
    if (v->type == 0) {
        v->type = 5;
        v->u32 = 0;
        if (v->sig != nullptr) Fire(v);
    }
    return v->u32;
}

inline TouchTrackInfo* TouchBase(char* app) { return GB_FIELD(TouchTrackInfo*, app, 0x9b8); }

// Inlined BaseApp::GetTouch(index): index > 11 clamps to the last entry.
inline TouchTrackInfo* TouchAt(char* app, std::int32_t index) {
    char* base = reinterpret_cast<char*>(TouchBase(app));
    if (index > 11) return reinterpret_cast<TouchTrackInfo*>(base + 0x1b8);
    return reinterpret_cast<TouchTrackInfo*>(base + static_cast<std::int64_t>(index) * 0x28);
}

inline void ZeroVec(Vec2& v) {
    v.x = 0.0f;
    v.y = 0.0f;
}

// GCC's inline floorf expansion (SSE2, no roundss).
inline float FloorInline(float x) {
    if (__builtin_fabsf(x) < 8388608.0f) {
        float t = static_cast<float>(_mm_cvtt_ss2si(_mm_set_ss(x)));
        if (t > x) t -= 1.0f;
        return __builtin_copysignf(t, x);
    }
    return x;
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

// EntityComponent::SetName(<literal>) with a temporary std::string.
inline void SetNameLiteral(char* self, const char* name, std::size_t len) {
    CxxString tmp;
    tmp.ptr = tmp.buf;
    std::memcpy(tmp.buf, name, len);
    tmp.buf[len] = 0;
    tmp.length = len;
    {
        StrGuard g{&tmp, true};
        sub_140ad2440(self + 0x18, &tmp);
        g.armed = false;
    }
    DisposeInline(&tmp);
}

inline void StopScrollContentDrag(ScrollComponent* sc) {
    sc->dragging_by_content = 1;
    ZeroVec(sc->displacement);
}

}  // namespace

// ---------------------------------------------------------------------------
// ScrollComponent
// ---------------------------------------------------------------------------

// 0x14060bdd0: ScrollComponent::OnInput (MESSAGE_TYPE_GUI_MOUSEWHEEL == 46).
void ScrollComponent_OnInput(ScrollComponent* self, VariantList* vl) {
    Variant* v0 = &vl->v[0];
    if (v0->type == 0) {
        v0->type = 1;
        v0->u32 = 0;
        if (v0->sig == nullptr) return;
        Fire(v0);
    }
    if (Cvtt32(v0->f) != 46) return;
    if (self->is_scrolling == 0) self->is_scrolling = 1;

    Variant* v4 = &vl->v[4];
    float x;
    float* pm;
    if (v4->type != 0) {
        pm = self->power_mod;
        x = v4->vec.x;
        self->displacement.y = ((*pm * x) * 0.75f) + self->displacement.y;
    } else {
        v4->type = 3;
        v4->u64 = 0;
        if (v4->sig != nullptr) {
            Fire(v4);
            pm = self->power_mod;
            x = v4->vec.x;
            self->displacement.y = ((*pm * x) * 0.75f) + self->displacement.y;
            if (v4->type == 0) {
                v4->type = 3;
                v4->u64 = 0;
                if (v4->sig != nullptr) {
                    Fire(v4);
                    x = v4->vec.x;
                    pm = self->power_mod;
                } else {
                    x = 0.0f;
                }
            }
        } else {
            pm = self->power_mod;
            self->displacement.y = ((0.0f * *pm) * 0.75f) + self->displacement.y;
            x = 0.0f;
        }
    }
    float total = ((x * *pm) * 0.75f) + self->total_swipe.y;
    float dx = self->displacement.x;
    float dy = self->displacement.y;
    self->total_swipe.y = total;
    sub_14060baa0(self, dx, dy, 0);
}

// 0x14060cae0: ScrollComponent::~ScrollComponent.
void* ScrollComponent_Destructor(ScrollComponent* self) {
    *reinterpret_cast<void**>(self) = GB_GP(char, 0x140c90c50);
    if (self->active_finger != -1) {
        char* app = sub_140008d50();
        std::uintptr_t base = reinterpret_cast<std::uintptr_t>(TouchBase(app));
        std::int64_t index = self->active_finger;
        std::uintptr_t t;
        if (index > 11) {
            t = base + 0x1b8;
        } else {
            t = base + static_cast<std::uintptr_t>(index * 0x28);
            if (t == 0) return sub_1405ed160(self);
        }
        TouchTrackInfo* touch = reinterpret_cast<TouchTrackInfo*>(t);
        touch->entity_handled = nullptr;  // SetWasHandled(false)
        touch->handled = 0;
    }
    return sub_1405ed160(self);
}

// 0x14060cb60: ScrollComponent deleting destructor.
void ScrollComponent_DeletingDestructor(ScrollComponent* self) {
    *reinterpret_cast<void**>(self) = GB_GP(char, 0x140c90c50);
    if (self->active_finger != -1) {
        char* app = sub_140008d50();
        std::int64_t index = self->active_finger;
        std::uintptr_t base = reinterpret_cast<std::uintptr_t>(TouchBase(app));
        std::uintptr_t t;
        bool store = true;
        if (index > 11) {
            t = base + 0x1b8;
        } else {
            t = base + static_cast<std::uintptr_t>(index * 0x28);
            store = t != 0;
        }
        if (store) {
            TouchTrackInfo* touch = reinterpret_cast<TouchTrackInfo*>(t);
            touch->entity_handled = nullptr;
            touch->handled = 0;
        }
    }
    sub_1405ed160(self);
    sub_140af1ff0(self, 0x158);
}

// 0x14060cbe0: ScrollComponent::OnOverStart.
void ScrollComponent_OnOverStart(ScrollComponent* self, VariantList* vl) {
    std::int32_t finger = static_cast<std::int32_t>(GetU32(&vl->v[2]));
    if (*self->enforce_finger != 0 && self->active_finger != finger && self->active_finger != -1)
        return;
    char* app = sub_140008d50();
    TouchTrackInfo* touch = TouchAt(app, finger);
    if (*self->enforce_finger != 0 && self->active_finger == -1) {
        if (*self->dont_scroll_until_swipe == 0 && *self->eat_all_input != 0) {
            if (touch->handled != 0) return;
            touch->handled = 1;
            touch->entity_handled = self->head.parent;
            self->active_finger = finger;
        }
    }
    touch->prehandled = 1;
    touch->entity_prehandled = self->head.parent;
    if (self->is_scrolling != 0) {  // SetIsScrolling(false)
        self->is_scrolling = 0;
        ZeroVec(self->total_swipe);
    }
    self->last_touch = *GetVec2(&vl->v[0]);
}

// 0x14060cdb0: ScrollComponent::OnOverEnd.
void ScrollComponent_OnOverEnd(ScrollComponent* self, VariantList* vl) {
    std::int32_t finger = static_cast<std::int32_t>(GetU32(&vl->v[2]));
    if (*self->enforce_finger != 0 && self->active_finger != -1 && self->active_finger != finger)
        return;
    char* app = sub_140008d50();
    TouchTrackInfo* touch = TouchAt(app, finger);
    touch->prehandled = 0;
    touch->entity_prehandled = self->head.parent;
    if (self->is_scrolling != 0) {
        self->is_scrolling = 0;
        ZeroVec(self->total_swipe);
    }
    self->active_finger = -1;
}

// 0x14060cee0: ScrollComponent::OnOverMove.
void ScrollComponent_OnOverMove(ScrollComponent* self, VariantList* vl) {
    std::int32_t finger = static_cast<std::int32_t>(GetU32(&vl->v[2]));
    if (*self->enforce_finger != 0) {
        std::int32_t active = self->active_finger;
        if (active == -1) {
            char* app = sub_140008d50();
            TouchTrackInfo* touch = TouchAt(app, finger);
            if (touch->handled != 0) return;
            self->active_finger = finger;
        } else if (finger != active) {
            return;
        }
    }
    Variant* v0 = &vl->v[0];
    if (self->dragging_by_content == 0) {
        self->last_touch = *GetVec2(v0);
        return;
    }
    if (*self->scroll_style == 1) {  // STYLE_EXACT
        Vec2 v = *GetVec2(v0);
        Vec2 last = self->last_touch;
        self->displacement.x = (v.x - last.x) + self->displacement.x;
        self->displacement.y = (v.y - last.y) + self->displacement.y;
        v = *GetVec2(v0);
        last = self->last_touch;
        self->total_swipe.x = (v.x - last.x) + self->total_swipe.x;
        self->total_swipe.y = (v.y - last.y) + self->total_swipe.y;
        if (self->is_scrolling != 0 || *self->swipe_detect != 0.0f ||
            *self->dont_scroll_until_swipe == 0) {
            sub_14060baa0(self, self->displacement.x, self->displacement.y, 0);
            ZeroVec(self->displacement);
        }
    } else {
        float pm = *self->power_mod;
        Vec2 v = *GetVec2(v0);
        Vec2 last = self->last_touch;
        self->displacement.x = ((v.x - last.x) * pm) + self->displacement.x;
        self->displacement.y = ((v.y - last.y) * pm) + self->displacement.y;
        v = *GetVec2(v0);
        last = self->last_touch;
        self->total_swipe.x = (v.x - last.x) + self->total_swipe.x;
        self->total_swipe.y = (v.y - last.y) + self->total_swipe.y;
    }
    self->last_touch = *GetVec2(v0);
    float detect = *self->swipe_detect;
    if (detect == 0.0f) return;
    float tx = self->total_swipe.x;
    float ty = self->total_swipe.y;
    float len = __builtin_sqrtf((tx * tx) + (ty * ty));
    if (!(len > detect)) return;
    if (self->is_scrolling == 0) self->is_scrolling = 1;
    char* app = sub_140008d50();
    TouchTrackInfo* touch = TouchAt(app, finger);
    touch->handled = 1;
    touch->entity_handled = self->head.parent;
}

// 0x14060d360: ScrollComponent::OnUpdate.
void ScrollComponent_OnUpdate(ScrollComponent* self, VariantList*) {
    if (self->dragging_by_content == 0) {
        sub_14060baa0(self, 0.0f, 0.0f, 0);
        return;
    }
    if (*self->scroll_style != 0) return;  // STYLE_MOMENTUM only
    bool go = true;
    if (self->is_scrolling == 0) {
        char* app = sub_140008d50();
        const std::uint8_t* t = reinterpret_cast<const std::uint8_t*>(TouchBase(app));
        std::int32_t active = 0;  // GetTotalActiveTouches()
        for (int i = 0; i < 11; ++i) active += t[i * 0x28 + 2];
        if (active != 0 && *self->swipe_detect != 0.0f) go = *self->dont_scroll_until_swipe == 0;
    }
    if (!go) return;
    char* app = sub_140008d50();
    float delta = GB_FIELD(float, app, 0x1ec);
    float dy = self->displacement.y * delta;
    float dx = delta * self->displacement.x;
    sub_14060baa0(self, dx, dy, 0);
    float fric = *self->friction;
    app = sub_140008d50();
    float f = 1.0f - (fric * GB_FIELD(float, app, 0x1ec));
    Vec2 d = self->displacement;
    self->displacement.x = f * d.x;
    self->displacement.y = f * d.y;
}

// ---------------------------------------------------------------------------
// OverlayRenderComponent
// ---------------------------------------------------------------------------

// 0x14060c070: OverlayRenderComponent::OnRender.
void OverlayRenderComponent_OnRender(OverlayRenderComponent* self, VariantList* vl) {
    if (*self->visible == 0) return;
    SurfaceAnim* tex = self->tex;
    if (tex == nullptr) return;
    if (tex->texture_id == 2000000000u && tex->pending_load == nullptr) return;  // IsLoaded()
    if (!(static_cast<double>(*self->alpha) > 0.01)) return;

    Vec2* pos = self->pos;
    Vec2* v = GetVec2(&vl->v[0]);
    float vx = v->x;
    float vy = v->y;
    std::uint32_t color = sub_1405c4590(*self->color, *self->color_mod, *self->alpha);
    if (static_cast<std::uint8_t>(color) == 0) return;

    float y = pos->y + vy;
    float neg_h = -self->size->y;
    if (neg_h > y || y > *GB_G(float*, 0x140d09990)) {
        if (*self->rotation == 0.0f) return;
    }

    tex = self->tex;
    Vec2* scale = self->scale;
    Vec2* rc = self->rotation_center;
    float x = pos->x + vx;
    float sx = scale->x;
    float sy = scale->y;
    Vec2 rot_pt;
    rot_pt.x = ((tex->frame_w * sx) * rc->x) + x;
    rot_pt.y = ((tex->frame_h * sy) * rc->y) + y;

    std::uint32_t flip_x;
    std::uint32_t flip_y;
    Rectf* bp;
    if (sx == 1.0f && sy == 1.0f) {
        flip_x = *self->flip_x;
        flip_y = *self->flip_y;
        bp = self->border_padding;
        if ((flip_x | flip_y) == 0) {
            if (bp->left == 0.0f && bp->top == 0.0f && bp->right == 0.0f && bp->bottom == 0.0f) {
                std::int32_t fx = static_cast<std::int32_t>(*self->frame_x);
                std::int32_t fy = static_cast<std::int32_t>(*self->frame_y);
                sub_1405db770(tex, x, y, fx, fy, color, *self->rotation, &rot_pt);
                return;
            }
            flip_x = 0;
            flip_y = 0;
        }
    } else {
        if (sx == 0.0f) return;
        if (sy == 0.0f) return;
        flip_x = *self->flip_x;
        flip_y = *self->flip_y;
        bp = self->border_padding;
    }
    Rectf pad = *bp;
    Vec2 scale_copy = *scale;
    float rotation = *self->rotation;
    std::int32_t fx = static_cast<std::int32_t>(*self->frame_x);
    std::int32_t fy = static_cast<std::int32_t>(*self->frame_y);
    sub_1405e09b0(tex, x, y, fx, fy, &scale_copy, color, rotation, &rot_pt, flip_x != 0,
                  flip_y != 0, nullptr, &pad);
}

// ---------------------------------------------------------------------------
// boost::function managers of bind_t<void, mf1<void, T, Arg*>, list2<value<T*>, arg<1>>>
// ---------------------------------------------------------------------------

void BindManager_140c90db0(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BindManager(in, out, op, GB_GP(char, 0x140c90db0));  // OverlayRenderComponent, VariantList*
}
void BindManager_140c90da0(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BindManager(in, out, op, GB_GP(char, 0x140c90da0));  // OverlayRenderComponent, Variant*
}
void BindManager_140c90d40(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BindManager(in, out, op, GB_GP(char, 0x140c90d40));  // RectRenderComponent, VariantList*
}
void BindManager_140c90d30(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BindManager(in, out, op, GB_GP(char, 0x140c90d30));  // RectRenderComponent, Variant*
}
void BindManager_140c90ce0(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BindManager(in, out, op, GB_GP(char, 0x140c90ce0));  // RenderScissorComponent, VariantList*
}
void BindManager_140c90c80(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BindManager(in, out, op, GB_GP(char, 0x140c90c80));  // ScrollBarRenderComponent, VariantList*
}
void BindManager_140c90c70(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BindManager(in, out, op, GB_GP(char, 0x140c90c70));  // ScrollBarRenderComponent, Variant*
}
void BindManager_140c90c20(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BindManager(in, out, op, GB_GP(char, 0x140c90c20));  // ScrollComponent, VariantList*
}
void BindManager_140c90c00(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BindManager(in, out, op, GB_GP(char, 0x140c90c00));  // SelectButtonWithCustomInputComponent, VariantList*
}

// ---------------------------------------------------------------------------
// Destructors
// ---------------------------------------------------------------------------

// 0x14060c960: RectRenderComponent::~RectRenderComponent.
void* RectRenderComponent_Destructor(void* self) {
    *static_cast<void**>(self) = GB_GP(char, 0x140c90d80);
    return sub_1405ed160(self);
}
// 0x14060c970: RectRenderComponent deleting destructor.
void RectRenderComponent_DeletingDestructor(void* self) {
    *static_cast<void**>(self) = GB_GP(char, 0x140c90d80);
    sub_1405ed160(self);
    sub_140af1ff0(self, 0xf8);
}
// 0x14060c9a0: RenderScissorComponent::~RenderScissorComponent.
void* RenderScissorComponent_Destructor(void* self) {
    *static_cast<void**>(self) = GB_GP(char, 0x140c90d10);
    return sub_1405ed160(self);
}
// 0x14060c9b0: RenderScissorComponent deleting destructor.
void RenderScissorComponent_DeletingDestructor(void* self) {
    *static_cast<void**>(self) = GB_GP(char, 0x140c90d10);
    sub_1405ed160(self);
    sub_140af1ff0(self, 0xd0);
}
// 0x14060c9e0: ScrollBarRenderComponent::~ScrollBarRenderComponent.
void* ScrollBarRenderComponent_Destructor(void* self) {
    *static_cast<void**>(self) = GB_GP(char, 0x140c90cc0);
    return sub_1405ed160(self);
}
// 0x14060c9f0: ScrollBarRenderComponent deleting destructor.
void ScrollBarRenderComponent_DeletingDestructor(void* self) {
    *static_cast<void**>(self) = GB_GP(char, 0x140c90cc0);
    sub_1405ed160(self);
    sub_140af1ff0(self, 0x100);
}
// 0x14060ca20: SelectButtonWithCustomInputComponent deleting destructor
// (vtable through the refptr slot 0x140d07f60).
void SelectButtonWithCustomInputComponent_DeletingDestructor(void* self) {
    *static_cast<char**>(self) = GB_G(char*, 0x140d07f60) + 0x10;
    sub_1405ed160(self);
    sub_140af1ff0(self, 0xb0);
}
// 0x14060ca50: SliderComponent deleting destructor (refptr slot 0x140d07ea0).
void SliderComponent_DeletingDestructor(void* self) {
    *static_cast<char**>(self) = GB_G(char*, 0x140d07ea0) + 0x10;
    sub_1405ed160(self);
    sub_140af1ff0(self, 0xf0);
}

// ---------------------------------------------------------------------------
// RectRenderComponent
// ---------------------------------------------------------------------------

// 0x14060d4c0: RectRenderComponent::OnUpdateBmpBorderFileName.
void RectRenderComponent_OnUpdateBmpBorderFileName(RectRenderComponent* self, Variant* var) {
    if (var->str.length == 0) {
        self->surf = nullptr;
        return;
    }
    char* app = sub_140008d50();
    SurfaceAnim* s = static_cast<SurfaceAnim*>(sub_1405d58c0(app + 0x810, &var->str, 1));
    self->surf = s;
    if (s != nullptr && s->frames_x == 1) {  // SetupAnim(3, 3)
        s->frames_x = 3;
        s->frames_y = 3;
        s->frame_w = static_cast<float>(s->width / 3);
        s->frame_h = static_cast<float>(s->height / 3);
    }
}

// 0x14060d580: RectRenderComponent::OnRender.
void RectRenderComponent_OnRender(RectRenderComponent* self, VariantList* vl) {
    if (!(static_cast<double>(*self->alpha) > 0.01)) return;
    Vec2* pos = self->pos;
    Vec2 v = *GetVec2(&vl->v[0]);
    std::uint32_t color = sub_1405c4590(*self->color, *self->color_mod, *self->alpha);
    if (static_cast<std::uint8_t>(color) == 0) return;
    float fx = pos->x + v.x;
    float fy = pos->y + v.y;
    sub_1405e3160();
    if (*self->rotation != 0.0f) {
        sub_1405c4eb0();
        Vec2 rp{fx, fy};
        sub_1405c48a0(*self->rotation, &rp);
        fx = fx - fx;
        fy = fy - fy;
    }

    SurfaceAnim* surf = self->surf;
    if (surf != nullptr) {
        Vec2* sz = self->size;
        Rectf r{fx, fy, sz->x + fx, sz->y + fy};
        float a = 255.0f * *self->alpha;
        std::uint32_t bc = *self->border_color;
        std::uint32_t border = (bc & 0xffffff00u) + static_cast<std::uint32_t>(Cvtt64(a));
        sub_1405c56f0(&r, color, border, surf);
    } else {
        Vec2* sz = self->size;
        float right = sz->x + fx;
        float bottom = sz->y + fy;
        Rectf r{fx, fy, right, bottom};
        std::uint32_t bc;
        if (*self->visual_style != 2) {  // STYLE_BORDER_ONLY
            sub_1405c56b0(&r, color);
        }
        bc = *self->border_color;
        if (static_cast<std::uint8_t>(bc) != 0) {
            sub_1405c5ae0(fx, fy, right - fx, bottom - fy, bc, 1.0f);
        }
        if (*self->visual_style == 1) {  // STYLE_3D
            std::uint32_t shaded = sub_1405c44d0(color, 0xff, 0.4f);
            sz = self->size;
            float y1 = fy + sz->y;
            float x2 = fx + sz->x;
            sub_1405c4ed0(shaded, fx, y1, x2, y1, 1.0f);
            sz = self->size;
            float xr = fx + sz->x;
            float yb = sz->y + fy;
            sub_1405c4ed0(shaded, xr, fy, xr, yb, 1.0f);
            shaded = sub_1405c44d0(color, 0xffffffffu, 0.4f);
            sz = self->size;
            yb = sz->y + fy;
            sub_1405c4ed0(shaded, fx, fy, fx, yb, 1.0f);
            sz = self->size;
            xr = fx + sz->x;
            sub_1405c4ed0(shaded, fx, fy, xr, fy, 1.0f);
        }
    }

    if (*self->rotation != 0.0f) {  // PopRotationMatrix()
        if (*GB_G(std::uint8_t*, 0x140d098c0) == 0) {
            GB_G(GlVoidFn, kGlPopMatrix)();
            return;
        }
        char* stack = GB_G(char*, 0x140d04970);
        std::int64_t index = GB_FIELD(std::int32_t, stack, 0x100c);
        char* level = stack + index * 0x804;
        std::int32_t depth = GB_FIELD(std::int32_t, level, 0x804);
        if (depth > 0) GB_FIELD(std::int32_t, level, 0x804) = depth - 1;
    }
}

// 0x14060f260: RectRenderComponent::RectRenderComponent.
void RectRenderComponent_Constructor(char* self) {
    sub_1405eb320(self);
    BaseGuard base{self, true};
    GB_FIELD(std::uint64_t, self, 0xf0) = 0;
    *reinterpret_cast<void**>(self) = GB_GP(char, 0x140c90d80);
    SetNameLiteral(self, "RectRender", 10);
    base.armed = false;
}

// ---------------------------------------------------------------------------
// RenderScissorComponent
// ---------------------------------------------------------------------------

// 0x14060c030: RenderScissorComponent::OnRemove.
void* RenderScissorComponent_OnRemove(RenderScissorComponent* self) {
    GB_FIELD(std::int32_t, self->head.parent, 0xdc) -= 1;  // Entity::OnFilterRemove()
    return sub_1405ece20(self);
}

// 0x14060da30: RenderScissorComponent::FilterOnRender.
void RenderScissorComponent_FilterOnRender(RenderScissorComponent* self, VariantList* vl) {
    sub_1405e3160();
    std::uint8_t enabled = 0;
    GB_G(GlGetBoolFn, kGlGetBooleanv)(kGlScissorTest, &enabled);
    self->old_scissor_enabled = enabled != 0;
    if (enabled != 0) {
        std::int32_t nums[4];
        GB_G(GlGetIntFn, kGlGetIntegerv)(kGlScissorBox, nums);
        self->old_scissor_pos.x = static_cast<float>(nums[0]);
        self->old_scissor_pos.y = static_cast<float>(nums[1]);
        self->old_scissor_size.x = static_cast<float>(nums[2]);
        self->old_scissor_size.y = static_cast<float>(nums[3]);
    }

    Vec2* pos = self->pos;
    Vec2* v = GetVec2(&vl->v[0]);
    float vx = v->x;
    float vy = v->y;
    float fy = vy + pos->y;
    float fx = vx + pos->x;

    float angle = 0.0f;
    Vec2* sz = self->size;
    float right = sz->x + fx;
    float bottom = sz->y + fy;
    std::int32_t* orientation = GB_G(std::int32_t*, 0x140d09960);
    std::uint32_t o = static_cast<std::uint32_t>(*orientation - 2);
    if (o <= 2) {  // OrientationToDegrees(GetOrientation())
        angle = GB_G(float*, 0x140d04440)[o];
        while (0.0f > angle) angle = angle + 360.0f;
    }

    Rectf in{fx, fy, right, bottom};
    Rectf real;
    sub_1405c4890(&real, &in);  // ConvertFakeScreenRectToReal
    float L = real.left;
    float T = real.top;
    float R = real.right;
    float B = real.bottom;
    std::int32_t* gly = GB_G(std::int32_t*, 0x140d04a00);
    std::int32_t primary_y = *gly;
    std::int32_t primary_x = *GB_G(std::int32_t*, 0x140d049f0);
    char* app = sub_140008d50();
    if (GB_FIELD(std::uint8_t, app, 0x808) != 0) {  // GetManualRotationMode()
        std::int32_t px = primary_x;
        std::int32_t py = primary_y;
        if (static_cast<std::uint32_t>(*orientation - 3) <= 1) {  // InLandscapeGUIMode()
            px = primary_y;
            py = primary_x;
        }
        float pX = static_cast<float>(px);
        float pY = static_cast<float>(py);

        // CL_Rect(clipRect): floor(v + 0.5f).
        std::int32_t il = Cvtt32(FloorInline(L + 0.5f));
        std::int32_t it = Cvtt32(FloorInline(T + 0.5f));
        std::int32_t ir = Cvtt32(FloorInline(R + 0.5f));
        std::int32_t ib = Cvtt32(FloorInline(B + 0.5f));

        // RotateRect(r, angle, CL_Vec2f(pX, pY))
        alignas(16) float mat[16];
        float radians = (-0x1.921fb6p+1f * angle) / 180.0f;
        sub_1406163e0(mat, &radians);
        alignas(16) float m[16];
        std::int32_t ai = Cvtt32(angle);
        if (ai == 180 || ai == 270 || ai == 90) {
            for (float& e : m) e = 0.0f;
            m[0] = 1.0f;
            m[5] = 1.0f;
            m[10] = 1.0f;
            m[15] = 1.0f;
            if (ai == 180) {
                m[12] = pX;
                m[13] = pY;
            } else if (ai == 270) {
                m[12] = pY;
            } else {
                m[13] = pX;
            }
            sub_1406162c0(m, mat);  // translate * ... (operator*)
        } else {
            for (int i = 0; i < 16; ++i) m[i] = mat[i];
        }
        float p1[3] = {static_cast<float>(il), static_cast<float>(it), 0.0f};
        float out1[4];
        sub_1406164c0(out1, m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10],
                      m[11], m[12], m[13], m[14], m[15], p1);
        std::int32_t nl = Cvtt32(out1[0]);
        std::int32_t nt = Cvtt32(out1[1]);
        float p2[3] = {static_cast<float>(ir), static_cast<float>(ib), 0.0f};
        float out2[4];
        sub_1406164c0(out2, m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10],
                      m[11], m[12], m[13], m[14], m[15], p2);
        std::int32_t nr = Cvtt32(out2[0]);
        std::int32_t nb = Cvtt32(out2[1]);
        // CL_Rect::normalize()
        std::int32_t left = nl > nr ? nr : nl;
        std::int32_t rgt = nl <= nr ? nr : nl;
        std::int32_t top = nt > nb ? nb : nt;
        std::int32_t bot = nt <= nb ? nb : nt;
        L = static_cast<float>(left);
        T = static_cast<float>(top);
        R = static_cast<float>(rgt);
        B = static_cast<float>(bot);
    }
    float h = B - T;
    float w = R - L;
    std::int32_t ih = Cvtt32(h);
    std::int32_t y = *gly - (Cvtt32(T) + ih);
    GB_G(GlScissorFn, kGlScissor)(Cvtt32(L), y, Cvtt32(w), ih);
    GB_G(GlEnumFn, kGlEnable)(kGlScissorTest);
}

// 0x14060e440: RenderScissorComponent::PostOnRender.
void RenderScissorComponent_PostOnRender(RenderScissorComponent* self, VariantList*) {
    sub_1405e3160();
    if (self->old_scissor_enabled != 0) {
        GB_G(GlScissorFn, kGlScissor)(Cvtt32(self->old_scissor_pos.x), Cvtt32(self->old_scissor_pos.y),
                                      Cvtt32(self->old_scissor_size.x),
                                      Cvtt32(self->old_scissor_size.y));
        return;
    }
    GB_G(GlEnumFn, kGlDisable)(kGlScissorTest);
}

// 0x14060f300: RenderScissorComponent::RenderScissorComponent.
void RenderScissorComponent_Constructor(char* self) {
    sub_1405eb320(self);
    BaseGuard base{self, true};
    *reinterpret_cast<void**>(self) = GB_GP(char, 0x140c90d10);
    GB_FIELD(std::uint64_t, self, 0xb8) = 0;
    GB_FIELD(std::uint64_t, self, 0xc0) = 0;
    SetNameLiteral(self, "RenderScissor", 13);
    GB_FIELD(std::uint8_t, self, 0xc8) = 0;
    base.armed = false;
}

// ---------------------------------------------------------------------------
// ScrollBarRenderComponent
// ---------------------------------------------------------------------------

// 0x14060ca80: ScrollBarRenderComponent::OnUpdate.
void ScrollBarRenderComponent_OnUpdate(ScrollBarRenderComponent* self, VariantList*) {
    if (self->capsule_dragging == 0) return;
    char* app = sub_140008d50();
    if (TouchBase(app)->is_down != 0) return;
    ScrollComponent* sc = self->scroll_comp;  // StopCapsuleDrag()
    self->capsule_dragging = 0;
    if (sc != nullptr) StopScrollContentDrag(sc);
}

// 0x14060e4a0: ScrollBarRenderComponent::OnTargetOverStart
// (GetRectOfScrollCapsule, GetCapsuleHeight, StartCapsuleDrag inlined).
void ScrollBarRenderComponent_OnTargetOverStart(ScrollBarRenderComponent* self, VariantList* vl) {
    Vec2* mv = GetVec2(&vl->v[0]);
    float mx = mv->x;
    float my = mv->y;
    std::uint32_t touch = GetU32(&vl->v[2]);

    Rectf* b = self->bounds;
    float bh = b->bottom - b->top;
    Vec2* sz = self->size;
    float sy = sz->y;
    if (!(self->using_scroll_component == 0 && sy + 1.0f > bh)) {
        float ratio = (bh + sy) / sy;
        if (ratio > 1.0f) {
            float sx = sz->x;
            std::int32_t* screen_x = GB_G(std::int32_t*, 0x140d099a0);
            Vec2* pos = self->pos;
            SurfaceAnim* surf = self->surf;
            float scr = static_cast<float>(*screen_x);
            float bar_w = 3.0f + surf->frame_w;
            float x = sx + pos->x;
            if (x >= scr) x = x - (sub_1405c4810(8.0f) + bar_w);
            if (touch == 0) {
                float left = 0.0f + x;
                float right = x + bar_w;
                bool x_in = (mx >= left && right >= mx) || (left >= mx && mx >= right);
                if (x_in) {
                    Vec2* progress = self->progress;
                    float cap_min = 5.0f * surf->frame_h;
                    float bar = sy / ratio;
                    float h = cap_min > bar ? cap_min : bar;  // maxss
                    std::int32_t cap = Cvtt32(h);
                    float y = pos->y + 0.0f;
                    float bar_h = static_cast<float>(cap) + 3.0f;
                    float ny = ((sy - bar_h) * progress->y) + y;
                    float top = 0.0f + ny;
                    float bottom = bar_h + ny;
                    bool y_in;
                    if (my >= top) {
                        y_in = (bottom >= my) || (top >= my);
                    } else {
                        y_in = (top >= my) && (my >= bottom);
                    }
                    if (y_in) {
                        self->drag_start_mouse_y = my;  // StartCapsuleDrag(my)
                        float p = progress->y;
                        ScrollComponent* sc = self->scroll_comp;
                        self->capsule_dragging = 1;
                        self->drag_start_progress_y = p;
                        if (sc != nullptr) {
                            sc->dragging_by_content = 0;
                            ZeroVec(sc->displacement);
                        }
                        char* app = sub_140008d50();
                        void* parent = self->head.parent;
                        TouchTrackInfo* t0 = TouchBase(app);
                        t0->entity_handled = parent;
                        t0->handled = 1;
                    }
                }
            }
        }
    }
    sub_1405f3840(self->head.parent, 0, 0.6f, 100);
}

// 0x14060e7d0: ScrollBarRenderComponent::OnTargetOverEnd.
void ScrollBarRenderComponent_OnTargetOverEnd(ScrollBarRenderComponent* self, VariantList* vl) {
    GetVec2(&vl->v[0]);
    bool first_touch = GetU32(&vl->v[2]) == 0;
    if (self->capsule_dragging != 0 && first_touch) {
        ScrollComponent* sc = self->scroll_comp;  // StopCapsuleDrag()
        self->capsule_dragging = 0;
        if (sc != nullptr) StopScrollContentDrag(sc);
    }
    sub_1405f3840(self->head.parent, 0, 0.3f, 1000);
}

// 0x14060e8f0: ScrollBarRenderComponent::OnFileNameChanged.
void ScrollBarRenderComponent_OnFileNameChanged(ScrollBarRenderComponent* self, Variant* var) {
    SurfaceAnim* old = self->surf;
    if (old != nullptr) {  // SAFE_DELETE(m_pSurf)
        using DelFn = void (*)(void*);
        DelFn fn = GB_VCALL(void(void*), old, 0x8);
        if (reinterpret_cast<void*>(fn) == reinterpret_cast<void*>(&sub_1405cda10)) {
            *reinterpret_cast<char**>(old) = GB_G(char*, 0x140d07e20) + 0x10;
            sub_1405cd950(old);
            sub_140af1ff0(old, 0x88);
        } else {
            fn(old);
        }
        self->surf = nullptr;
    }
    char* app = sub_140008d50();
    SurfaceAnim* s = static_cast<SurfaceAnim*>(sub_1405d58c0(app + 0x810, &var->str, 1));
    self->surf = s;
    if (s != nullptr) {  // SetupAnim(1, 2)
        std::int32_t w = s->width;
        std::int32_t h = s->height;
        s->frames_x = 1;
        s->frames_y = 2;
        s->frame_w = static_cast<float>(w);
        s->frame_h = static_cast<float>(h / 2);
        return;
    }
    sub_140305160(GB_GP(const char, 0x140c90440));  // "ScrollBarRenderComponent: Can't load scroll bar pieces"
}

// 0x14060e9e0: ScrollBarRenderComponent::OnRender.
void ScrollBarRenderComponent_OnRender(ScrollBarRenderComponent* self, VariantList* vl) {
    if (static_cast<double>(*self->alpha) <= 0.07) return;
    std::uint8_t scissor = 0;
    GB_G(GlGetBoolFn, kGlGetBooleanv)(kGlScissorTest, &scissor);
    if (scissor != 0) {
        sub_1405e3160();
        GB_G(GlEnumFn, kGlDisable)(kGlScissorTest);
    }
    SurfaceAnim* surf = self->surf;
    if (surf == nullptr) return;
    std::uint32_t color = sub_1405c4590(*self->color, *self->color_mod, *self->alpha);

    std::uint8_t using_scroll = self->using_scroll_component;
    Vec2* sz = self->size;
    Rectf* bd = self->bounds;
    float bh = bd->bottom - bd->top;
    float sy = sz->y;
    float sx;
    float bw;
    float hr;
    if (using_scroll == 0 && sy + 1.0f > bh) {
        bw = bd->right - bd->left;
        sx = sz->x;
        hr = (bw + sx) / sx;
        if (sx + 1.0f > bw) goto end;
        goto check_ratio;
    }
    {
        float vr = (bh + sy) / sy;
        if (vr > 1.0f) {
            // vertical bar
            float bar = sy / vr;
            float cap_min = 5.0f * surf->frame_h;
            float bar_w = surf->frame_w;
            float sxx = sz->x;
            Vec2* pos = self->pos;
            float hh = cap_min > bar ? cap_min : bar;  // maxss
            float bar_h = static_cast<float>(Cvtt32(hh));
            Vec2* v = static_cast<Vec2*>(sub_140001db0(&vl->v[0]));
            float y = pos->y + v->y;
            float x = pos->x + v->x;
            y = y + 0.0f;
            x = x + sxx;
            float scr = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
            if (x >= scr) x = x - (sub_1405c4810(8.0f) + bar_w);
            float ny = y + ((self->size->y - bar_h) * self->progress->y);
            Vec2 zero{0.0f, 0.0f};
            sub_1405db770(self->surf, x, ny, 0, 0, color, 0.0f, &zero);
            SurfaceAnim* s2 = self->surf;
            float fh = s2->frame_h;
            float y3 = ny + fh;
            float bar_h2 = bar_h - (fh + fh);
            float yb = bar_h2 + y3;
            zero = Vec2{0.0f, 0.0f};
            sub_1405db770(s2, x, yb, 0, 1, color, 0.0f, &zero);
            float top = y3 + 0.0f;
            float left = 0.0f + x;
            float right = bar_w + x;
            sub_1405c51a0(color, left, top, right - left, yb - top);
            bd = self->bounds;
            sz = self->size;
            using_scroll = self->using_scroll_component;
        }
        sx = sz->x;
        bw = bd->right - bd->left;
        hr = (sx + bw) / sx;
        if (using_scroll == 0) {
            if (sx + 1.0f > bw) goto end;
        }
    }
check_ratio:
    if (hr > 1.0f) {
        // horizontal bar
        SurfaceAnim* s = self->surf;  // SetupAnim(2, 1)
        std::int32_t w = s->width;
        std::int32_t h = s->height;
        s->frames_x = 2;
        s->frames_y = 1;
        float fw = static_cast<float>(w / 2);
        float fh = static_cast<float>(h);
        s->frame_w = fw;
        s->frame_h = fh;
        float sxx = sz->x;
        float fw2 = fw + fw;
        float bwr = sxx / hr;
        float bar_w = fw2 > bwr ? fw2 : bwr;  // maxss
        float syy = sz->y;
        Vec2* pos = self->pos;
        Vec2* v = static_cast<Vec2*>(sub_140001db0(&vl->v[0]));
        float x = pos->x + v->x;
        float y = pos->y + v->y;
        x = x + 0.0f;
        y = y + syy;
        float scr = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
        if (y >= scr) y = y - (sub_1405c47e0(6.0f) + fh);
        float nx = ((self->size->x - bar_w) * self->progress->x) + x;
        Vec2 zero{0.0f, 0.0f};
        sub_1405db770(self->surf, nx, y, 0, 0, color, 0.0f, &zero);
        SurfaceAnim* s2 = self->surf;
        float fw3 = s2->frame_w;
        float x3 = nx + fw3;
        float bar_w2 = bar_w - (fw3 + fw3);
        float xb = bar_w2 + x3;
        zero = Vec2{0.0f, 0.0f};
        sub_1405db770(s2, xb, y, 1, 0, color, 0.0f, &zero);
        float top = 0.0f + y;
        float bottom = y + fh;
        float left = x3 + 0.0f;
        sub_1405c51a0(color, left, top, xb - left, bottom - top);
    }
end:
    if (scissor != 0) {
        sub_1405e3160();
        GB_G(GlEnumFn, kGlEnable)(kGlScissorTest);
    }
}

// 0x14060f3b0: ScrollBarRenderComponent::ScrollBarRenderComponent.
void ScrollBarRenderComponent_Constructor(char* self) {
    sub_1405eb320(self);
    BaseGuard base{self, true};
    GB_FIELD(std::uint64_t, self, 0xd8) = 0;
    *reinterpret_cast<void**>(self) = GB_GP(char, 0x140c90cc0);
    SetNameLiteral(self, "ScrollBarRender", 15);
    GB_FIELD(std::uint64_t, self, 0xec) = 0;
    GB_FIELD(std::uint16_t, self, 0xe8) = 0;
    GB_FIELD(std::uint64_t, self, 0xf8) = 0;
    base.armed = false;
}

// ---------------------------------------------------------------------------
// SelectButtonWithCustomInputComponent
// ---------------------------------------------------------------------------

// 0x14060efb0: SelectButtonWithCustomInputComponent::OnInputRaw.
void SelectButtonWithCustomInputComponent_OnInputRaw(SelectButtonWithCustomInputComponent* self,
                                                     VariantList* vl) {
    if (*self->disabled == 1) return;
    Variant* v1 = &vl->v[1];
    if (v1->type == 0) {
        v1->type = 5;
        v1->u32 = 0;
        if (v1->sig == nullptr) return;
        Fire(v1);
    }
    if (v1->u32 == 0) return;
    std::uint32_t key = GetU32(&vl->v[0]);
    std::uint32_t code = *self->key_code;
    if (code != 0 && code == key) sub_1405f61e0(self->head.parent);  // ClickButton()
}

// 0x14060f080: SelectButtonWithCustomInputComponent::OnInput
// (MESSAGE_TYPE_GUI_CHAR == 6).
void SelectButtonWithCustomInputComponent_OnInput(SelectButtonWithCustomInputComponent* self,
                                                  VariantList* vl) {
    if (*self->disabled == 1) return;
    Variant* v0 = &vl->v[0];
    if (v0->type == 0) {
        v0->type = 1;
        v0->u32 = 0;
        if (v0->sig == nullptr) return;
        Fire(v0);
    }
    if (Cvtt32(v0->f) != 6) return;
    Variant* v2 = &vl->v[2];
    if (*self->key_code != 0) {
        std::uint32_t k = GetU32(v2);
        if (k == *self->key_code) {
            sub_1405f61e0(self->head.parent);
            return;
        }
        if (self->keys->length == 0) return;
    }
    char c = static_cast<char>(GetU32(v2));
    CxxString* keys = self->keys;
    std::uint64_t n = keys->length;
    if (n != 0) {
        const char* data = keys->ptr;
        std::uint32_t i = 0;
        for (;;) {
            if (data[i] == c) break;
            ++i;
            if (!(static_cast<std::uint64_t>(i) < n)) return;
        }
    }
    sub_1405f61e0(self->head.parent);
}

}  // namespace proton

GB_HOOK(0x14060bdd0, proton::ScrollComponent_OnInput)
GB_HOOK(0x14060c030, proton::RenderScissorComponent_OnRemove)
GB_HOOK(0x14060c070, proton::OverlayRenderComponent_OnRender)
GB_HOOK(0x14060c450, proton::BindManager_140c90db0)
GB_HOOK(0x14060c4e0, proton::BindManager_140c90da0)
GB_HOOK(0x14060c570, proton::BindManager_140c90d40)
GB_HOOK(0x14060c600, proton::BindManager_140c90d30)
GB_HOOK(0x14060c690, proton::BindManager_140c90ce0)
GB_HOOK(0x14060c720, proton::BindManager_140c90c80)
GB_HOOK(0x14060c7b0, proton::BindManager_140c90c70)
GB_HOOK(0x14060c840, proton::BindManager_140c90c20)
GB_HOOK(0x14060c8d0, proton::BindManager_140c90c00)
GB_HOOK(0x14060c960, proton::RectRenderComponent_Destructor)
GB_HOOK(0x14060c970, proton::RectRenderComponent_DeletingDestructor)
GB_HOOK(0x14060c9a0, proton::RenderScissorComponent_Destructor)
GB_HOOK(0x14060c9b0, proton::RenderScissorComponent_DeletingDestructor)
GB_HOOK(0x14060c9e0, proton::ScrollBarRenderComponent_Destructor)
GB_HOOK(0x14060c9f0, proton::ScrollBarRenderComponent_DeletingDestructor)
GB_HOOK(0x14060ca20, proton::SelectButtonWithCustomInputComponent_DeletingDestructor)
GB_HOOK(0x14060ca50, proton::SliderComponent_DeletingDestructor)
GB_HOOK(0x14060ca80, proton::ScrollBarRenderComponent_OnUpdate)
GB_HOOK(0x14060cae0, proton::ScrollComponent_Destructor)
GB_HOOK(0x14060cb60, proton::ScrollComponent_DeletingDestructor)
GB_HOOK(0x14060cbe0, proton::ScrollComponent_OnOverStart)
GB_HOOK(0x14060cdb0, proton::ScrollComponent_OnOverEnd)
GB_HOOK(0x14060cee0, proton::ScrollComponent_OnOverMove)
GB_HOOK(0x14060d360, proton::ScrollComponent_OnUpdate)
GB_HOOK(0x14060d4c0, proton::RectRenderComponent_OnUpdateBmpBorderFileName)
GB_HOOK(0x14060d580, proton::RectRenderComponent_OnRender)
GB_HOOK(0x14060da30, proton::RenderScissorComponent_FilterOnRender)
GB_HOOK(0x14060e440, proton::RenderScissorComponent_PostOnRender)
GB_HOOK(0x14060e4a0, proton::ScrollBarRenderComponent_OnTargetOverStart)
GB_HOOK(0x14060e7d0, proton::ScrollBarRenderComponent_OnTargetOverEnd)
GB_HOOK(0x14060e8f0, proton::ScrollBarRenderComponent_OnFileNameChanged)
GB_HOOK(0x14060e9e0, proton::ScrollBarRenderComponent_OnRender)
GB_HOOK(0x14060efb0, proton::SelectButtonWithCustomInputComponent_OnInputRaw)
GB_HOOK(0x14060f080, proton::SelectButtonWithCustomInputComponent_OnInput)
GB_HOOK(0x14060f260, proton::RectRenderComponent_Constructor)
GB_HOOK(0x14060f300, proton::RenderScissorComponent_Constructor)
GB_HOOK(0x14060f3b0, proton::ScrollBarRenderComponent_Constructor)
