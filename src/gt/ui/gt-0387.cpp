// Batch gt-0387 (work/batches.json index 386): Proton ArcadeInputComponent /
// Button2DComponent code (upstream shared/Entity/ArcadeInputComponent.cpp and
// shared/Entity/Button2DComponent.cpp, LTO-built into the gt-app range).
// Translated from rebuild-asm/text/chunks/1405ffef0.asm lines 1077-2000.
//
//   0x140601620  ArcadeInputComponent::AddKeyBinding(VariantList*)
//   0x1406017f0  Button2DComponent::PerformClick(VariantList*)
//   0x140601d60  Button2DComponent::OnTouchEnd(VariantList*)
//   0x140601ea0  Button2DComponent::OnTouchStart(VariantList*)
//   0x140601fd0  AddKeyBinding(EntityComponent*, string, uint32, uint32, bool, uint32)
//
// Inlined: Variant::GetUINT32 (type 0 -> becomes UINT32 0 and fires the
// change signal), BaseApp::GetTouch (index > 11 clamps to 11),
// Variant::operator=, Variant(string)/Variant(uint32) constructors.
// Exception landing pads are reproduced with catch(...)/rethrow in the same
// cleanup order as the original pads.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_386_types.hpp"

using gt::inventory::CxxString;
using gt::ui::b386::ArcadeInputComponent;
using gt::ui::b386::ArcadeKeyBindNode;
using gt::ui::b386::Button2DComponent;
using gt::ui::b386::TouchTrackInfo;
using gt::ui::b386::Variant;
using gt::ui::b386::VariantList;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                    // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                            // operator delete(void*, size_t)
void sub_140acf650(void* str);                                              // string::_M_dispose
void sub_1400883a0(void* str, const char* src, std::uint64_t len);         // string::_M_construct
void sub_140ad2440(void* self, const void* other);                         // string::_M_assign
void sub_140075c40(void* str, const char* s, void* alloc);                 // string(const char*, const allocator&)
void sub_140ae6730(void* node, void* pos);                                  // _List_node_base::_M_hook
// original code
void sub_140088ca0(void* sig, void* variant);                              // signal operator()(Variant*)
void sub_14008d190(void* sig, void* vlist);                                // signal operator()(VariantList*)
void sub_140622750(void* variant);                                         // Variant::~Variant
Variant* sub_1405cfad0(void* db, void* key);                               // VariantDB::GetVar(const string&)
void* sub_1405cff00(void* db, void* key);                                  // VariantDB::GetFunction(const string&)
void* sub_140008d50();                                                     // GetApp()
std::uint32_t sub_1405bf190();                                             // timing value passed to MessageManager
void* sub_14030d300();                                                     // GetAudioManager()
void sub_1403f58f0(void* msg, std::int32_t msgClass, std::uint32_t timing, std::int32_t type);  // Message::Message
void sub_1405d1fe0(void* msg, void* ent);                                  // Message::SetTargetEntity
void sub_1405d1f90(void* msg, std::uint32_t deliveryTime);                 // Message::SetDeliveryTime
void sub_1405d2820(void* mm, void* msg);                                   // MessageManager::Add
void sub_1405d3900(void* mm, void* ent, std::int32_t a3, void* fn, void* vlist, std::uint32_t timing);  // MessageManager::CallEntityFunction
void* sub_140001db0(void* variant);                                        // Variant::GetVector2
void sub_1405f4ff0(void* ent, std::int32_t type, void* vec);               // SendFakeInputMessageToEntity
void sub_1406017f0(void* self, void* vlist);                               // Button2DComponent::PerformClick (this batch)
}

namespace gt::ui {
namespace {

inline void str_init_local(CxxString* s) {
    s->ptr = s->buf;
    s->length = 0;
    s->buf[0] = 0;
}

inline void str_free_inline(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

inline void sig_fire(void* sig, void* v) {
    sub_140088ca0(*reinterpret_cast<void**>(static_cast<char*>(sig) + 8), v);
}

inline std::uint32_t& var_u32(Variant* v) { return *reinterpret_cast<std::uint32_t*>(v->var); }

// inlined Variant::GetUINT32()
inline std::uint32_t variant_get_uint32(Variant* v) {
    if (v->type == 0) {
        v->type = 5;
        var_u32(v) = 0;
        if (v->sig == nullptr) return 0;
        sig_fire(v->sig, v);
    }
    return var_u32(v);
}

// inlined BaseApp::GetTouch(pVList->Get(2).GetUINT32())
inline TouchTrackInfo* get_touch(void* app, VariantList* vl) {
    std::int32_t idx = static_cast<std::int32_t>(variant_get_uint32(&vl->v[2]));
    TouchTrackInfo* base = GB_FIELD(TouchTrackInfo*, app, 0x9b8);
    if (idx > 11) return reinterpret_cast<TouchTrackInfo*>(reinterpret_cast<char*>(base) + 0x1b8);
    return reinterpret_cast<TouchTrackInfo*>(reinterpret_cast<char*>(base) + static_cast<std::int64_t>(idx) * 40);
}

// GetParent()->GetVar(key)->Set(...): key string temporary, inline free on
// the normal path, _M_dispose on the exception path.
template <class F>
inline void set_parent_var(void* parent, const char* key, F&& set) {
    CxxString s;
    char alloc;
    sub_140075c40(&s, key, &alloc);
    try {
        Variant* v = sub_1405cfad0(static_cast<char*>(parent) + 0x78, &s);
        set(v);
        if (v->sig != nullptr) sig_fire(v->sig, v);
    } catch (...) {
        sub_140acf650(&s);
        throw;
    }
    str_free_inline(&s);
}

// inlined Variant::operator=(const Variant&)
inline void variant_assign(Variant* dst, Variant* src) {
    dst->type = src->type;
    dst->pvoid = src->pvoid;
    std::memcpy(dst->var, src->var, 16);
    sub_140ad2440(&dst->str, &src->str);
    if (dst->sig != nullptr) sig_fire(dst->sig, dst);
}

inline void variant_init_default(Variant* v) {
    v->type = 0;
    str_init_local(&v->str);
    v->sig = nullptr;
}

}  // namespace

// 0x140601620
void ArcadeInputComponent_AddKeyBinding(ArcadeInputComponent* self, VariantList* vl) {
    CxxString name;
    str_init_local(&name);
    std::uint64_t codes = 0;          // m_inputkeycode | m_outputkeycode << 32
    std::uint8_t also = 0;
    std::uint32_t mods = 0;
    ArcadeKeyBindNode* node;
    try {
        sub_140ad2440(&name, &vl->v[0].str);
        std::uint32_t in = variant_get_uint32(&vl->v[1]);
        codes = (codes & 0xffffffff00000000ull) | in;
        std::uint32_t out = variant_get_uint32(&vl->v[2]);
        codes = (codes & 0xffffffffull) | (static_cast<std::uint64_t>(out) << 32);
        also = variant_get_uint32(&vl->v[3]) != 0;
        if (vl->v[4].type == 5) mods = var_u32(&vl->v[4]);
        node = static_cast<ArcadeKeyBindNode*>(sub_140af2030(0x40));
        node->name.ptr = node->name.buf;
        try {
            sub_1400883a0(&node->name, name.ptr, name.length);
        } catch (...) {
            sub_140af1ff0(node, 0x40);
            throw;
        }
        std::memcpy(&node->inputkeycode, &codes, 8);
        node->output_as_normal_key = also;
        node->modifiers_required = mods;
        sub_140ae6730(node, self->bindings);
    } catch (...) {
        sub_140acf650(&name);
        throw;
    }
    ++self->binding_count;
    str_free_inline(&name);
}

// 0x1406017f0
void Button2DComponent_PerformClick(Button2DComponent* self, VariantList* vl) {
    Variant* v1 = &vl->v[1];
    v1->pvoid = self->parent;
    v1->type = 6;
    if (v1->sig != nullptr) sig_fire(v1->sig, v1);

    switch (*self->visual_style) {
        case 1:  // STYLE_FADE_ALPHA_ON_HOVER
            set_parent_var(self->parent, "alpha", [&](Variant* v) {
                float f = 0.5f * self->alpha_save;
                v->type = 1;
                *reinterpret_cast<float*>(v->var) = f;
            });
            set_parent_var(self->parent, "alpha", [&](Variant* v) {
                float f = self->alpha_save;
                v->type = 1;
                *reinterpret_cast<float*>(v->var) = f;
            });
            break;
        case 2:  // STYLE_SCALE_DOWN_ON_HOVER
            set_parent_var(self->parent, "scale2d", [&](Variant* v) {
                v->type = 3;
                std::memcpy(v->var, self->scale2d_save, 8);
            });
            set_parent_var(self->parent, "touchPadding", [&](Variant* v) {
                std::uint8_t r[16];
                std::memcpy(r, self->touch_padding_save, 16);
                v->type = 8;
                std::memcpy(v->var, r, 16);
            });
            break;
        case 3: {  // STYLE_INVISIBLE_UNTIL_CLICKED
            set_parent_var(self->parent, "alpha", [&](Variant* v) {
                float f = self->alpha_save;
                v->type = 1;
                *reinterpret_cast<float*>(v->var) = f;
            });
            std::uint32_t timing = sub_1405bf190();
            // Variant(0.0f)
            Variant tmp;
            str_init_local(&tmp.str);
            tmp.sig = nullptr;
            tmp.type = 1;
            var_u32(&tmp) = 0;
            try {
                CxxString key;
                char alloc;
                sub_140075c40(&key, "alpha", &alloc);
                try {
                    void* parent = self->parent;
                    std::uint32_t delay = *self->repeat_delay_ms;
                    char* msg = static_cast<char*>(sub_140af2030(0x310));
                    try {
                        sub_1403f58f0(msg, 2, timing, 10);
                    } catch (...) {
                        sub_140af1ff0(msg, 0x310);
                        throw;
                    }
                    Variant* mv = reinterpret_cast<Variant*>(msg + 0x30);
                    mv->type = tmp.type;
                    mv->pvoid = tmp.pvoid;
                    std::memcpy(mv->var, tmp.var, 16);
                    sub_140ad2440(&mv->str, &tmp.str);
                    if (mv->sig != nullptr) sig_fire(mv->sig, mv);
                    sub_140ad2440(msg + 0x2c8, &key);
                    sub_1405d1fe0(msg, parent);
                    sub_1405d1f90(msg, delay);
                    sub_1405d2820(GB_G(void*, 0x140d04a50), msg);
                } catch (...) {
                    sub_140acf650(&key);
                    throw;
                }
                str_free_inline(&key);
            } catch (...) {
                sub_140622750(&tmp);
                throw;
            }
            sub_140622750(&tmp);
            break;
        }
        default:
            break;
    }

    if (*self->disabled != 0) return;
    if (*self->visible == 0) return;
    std::uint32_t rt = self->repeat_timer;
    if (!(rt < GB_FIELD(std::uint32_t, sub_140008d50(), 0x1cc))) return;
    {
        char* app = static_cast<char*>(sub_140008d50());
        self->repeat_timer = GB_FIELD(std::uint32_t, app, 0x1cc) + *self->repeat_delay_ms;
    }
    if (self->on_click_audio_file->length != 0) {
        void* am = sub_14030d300();
        using PlayFn = std::uint32_t (*)(void*, CxxString*, std::uint32_t, std::uint32_t, std::uint32_t,
                                         std::uint32_t);
        PlayFn play = GB_VCALL(std::uint32_t(void*, CxxString*, std::uint32_t, std::uint32_t, std::uint32_t,
                                             std::uint32_t),
                               am, 0x20);
        CxxString* file = self->on_click_audio_file;
        CxxString s;
        s.ptr = s.buf;
        sub_1400883a0(&s, file->ptr, file->length);
        try {
            if (reinterpret_cast<void*>(play) != GB_GP(void, 0x1405c0240)) play(am, &s, 0, 0, 1, 0);
        } catch (...) {
            sub_140acf650(&s);
            throw;
        }
        sub_140acf650(&s);
    }
    {
        std::uint32_t timing = sub_1405bf190();
        CxxString s;
        char alloc;
        sub_140075c40(&s, "OnButtonSelected", &alloc);
        try {
            sub_1405d3900(GB_G(void*, 0x140d04a50), self->parent, 1, &s, vl, timing);
        } catch (...) {
            sub_140acf650(&s);
            throw;
        }
        sub_140acf650(&s);
    }
    if (*self->button_style != 1) return;   // BUTTON_STYLE_CLICK_ON_TOUCH
    if (*self->repeat_delay_ms == 0) return;
    std::uint64_t* pos = static_cast<std::uint64_t*>(sub_140001db0(vl));
    void* parent = self->parent;
    std::uint64_t vec = *pos;
    sub_1405f4ff0(parent, 1, &vec);
}

// 0x140601d60
void Button2DComponent_OnTouchEnd(Button2DComponent* self, VariantList* vl) {
    std::uint32_t style = *self->button_style;
    if (style == 0) {  // BUTTON_STYLE_CLICK_ON_TOUCH_RELEASE
        void* app = sub_140008d50();
        TouchTrackInfo* t = get_touch(app, vl);
        if (t->handled != 0) {
            void* e = t->handled_by;
            if (e != nullptr && e != self->parent) {
                self->pressed = 0;
                return;
            }
        }
        if (*self->disabled == 0) sub_1406017f0(self, vl);
    } else if (style == 2) {  // BUTTON_STYLE_CLICK_ON_TOUCH_PRESS_RELEASE
        if (self->pressed != 0 && *self->disabled == 0) sub_1406017f0(self, vl);
    }
    self->pressed = 0;
}

// 0x140601ea0
void Button2DComponent_OnTouchStart(Button2DComponent* self, VariantList* vl) {
    void* app = sub_140008d50();
    TouchTrackInfo* t = get_touch(app, vl);
    if (t->handled != 0) return;
    std::uint32_t* bs = self->button_style;
    self->pressed = 1;
    if ((*bs & 0xfffffffdu) != 1) return;  // CLICK_ON_TOUCH or CLICK_ON_TOUCH_IGNORE_DRAGGING
    t->handled = 1;
    t->handled_by = self->parent;
    std::uint32_t vs = *self->visual_style;
    if (vs == 1) {
        self->alpha_save = *self->alpha;
    } else if (vs == 2) {
        std::memcpy(self->scale2d_save, self->scale2d, 8);
        std::memcpy(self->touch_padding_save, self->touch_padding, 16);
    }
    sub_1406017f0(self, vl);
}

// 0x140601fd0
void AddKeyBinding(void* comp, CxxString* name, std::uint32_t inputcode, std::uint32_t outputcode,
                   std::uint8_t bAlsoSendAsNormalRawKey, std::uint32_t modifiersRequired) {
    // Variant temporaries (only type, m_var low dword, string and signal set,
    // exactly like the original; the rest is copied as found).
    Variant t_mods, t_also, t_out, t_in, t_str;
    str_init_local(&t_mods.str); t_mods.sig = nullptr; t_mods.type = 5; var_u32(&t_mods) = modifiersRequired;
    str_init_local(&t_also.str); t_also.sig = nullptr; t_also.type = 5; var_u32(&t_also) = bAlsoSendAsNormalRawKey;
    str_init_local(&t_out.str);  t_out.sig = nullptr;  t_out.type = 5;  var_u32(&t_out) = outputcode;
    str_init_local(&t_in.str);   t_in.sig = nullptr;   t_in.type = 5;   var_u32(&t_in) = inputcode;
    str_init_local(&t_str.str);  t_str.sig = nullptr;  t_str.type = 2;
    try {
        sub_140ad2440(&t_str.str, name);
        if (t_str.sig != nullptr) sig_fire(t_str.sig, &t_str);
    } catch (...) {
        sub_140acf650(&t_str.str);
        sub_140622750(&t_in);
        sub_140622750(&t_out);
        sub_140622750(&t_also);
        sub_140622750(&t_mods);
        throw;
    }

    VariantList list;
    for (int i = 0; i < 8; ++i) variant_init_default(&list.v[i]);
    try {
        variant_assign(&list.v[0], &t_str);
        variant_assign(&list.v[1], &t_in);
        variant_assign(&list.v[2], &t_out);
        variant_assign(&list.v[3], &t_also);
        variant_assign(&list.v[4], &t_mods);
    } catch (...) {
        for (int i = 7; i >= 0; --i) sub_140622750(&list.v[i]);
        sub_140622750(&t_str);
        sub_140622750(&t_in);
        sub_140622750(&t_out);
        sub_140622750(&t_also);
        sub_140622750(&t_mods);
        throw;
    }
    sub_140622750(&t_str);
    sub_140622750(&t_in);
    sub_140622750(&t_out);
    sub_140622750(&t_also);
    sub_140622750(&t_mods);

    CxxString key;
    key.ptr = key.buf;
    std::memcpy(key.buf, "AddKeyBinding", 14);
    key.length = 13;
    try {
        void* fo = sub_1405cff00(static_cast<char*>(comp) + 0x40, &key);
        sub_14008d190(*reinterpret_cast<void**>(static_cast<char*>(fo) + 0x18), &list);
    } catch (...) {
        sub_140acf650(&key);
        for (int i = 7; i >= 0; --i) sub_140622750(&list.v[i]);
        throw;
    }
    str_free_inline(&key);
    for (int i = 7; i >= 0; --i) sub_140622750(&list.v[i]);
}

}  // namespace gt::ui

GB_HOOK(0x140601620, gt::ui::ArcadeInputComponent_AddKeyBinding)
GB_HOOK(0x1406017f0, gt::ui::Button2DComponent_PerformClick)
GB_HOOK(0x140601d60, gt::ui::Button2DComponent_OnTouchEnd)
GB_HOOK(0x140601ea0, gt::ui::Button2DComponent_OnTouchStart)
GB_HOOK(0x140601fd0, gt::ui::AddKeyBinding)
