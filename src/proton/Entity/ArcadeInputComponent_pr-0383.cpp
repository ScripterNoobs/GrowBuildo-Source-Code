// Batch pr-0383 (index 382): Proton ArcadeInputComponent
// (shared/Entity/ArcadeInputComponent.cpp): MoveButtonState::OnPress,
// ::ReleaseIfNeeded, ::OnPressToggle, ArcadeInputComponent::ActivateBinding,
// ::OnRawKeyboard, ::OnTrackball, ::RemoveKeyBindingsStartingWith, the
// destructor, and the boost::function managers of the boost::bind objects the
// component connects.  Translated from the assembly (out/cache/text.dis
// 0x1405fa400..0x1405ff2e2), cross-checked with Hex-Rays and upstream Proton.
// Stack VariantLists are destroyed by RAII exactly where the original runs the
// (inlined or out-of-line) ~Variant loop, including its landing pads.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_382_types.hpp"

using proton::b382::ArcadeInputComponent;
using proton::b382::ArcadeKeyBind;
using proton::b382::BindNode;
using proton::b382::MoveButtonState;
using proton::b382::RawStr;
using proton::b382::Variant;
using proton::b382::VList;

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                          // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);   // basic_string::_M_create
void sub_140ae6750(void* node);                                           // _List_node_base::_M_unhook
bool sub_140a847f0(const void* a, const void* b);                         // std::type_info::operator==
char* sub_140008d50();                                                    // GetBaseApp()
void sub_14008d190(void* sig_impl, void* arg);                            // signal<void(VariantList*)>::operator()
void sub_140088ca0(void* sig_impl, void* variant);                        // Variant onChanged signal call
void sub_1405ed160(void* comp);                                           // EntityComponent::~EntityComponent
void sub_1405fb8c0(MoveButtonState* self, std::int32_t time_ms, void* sig);              // OnPress
void sub_1405fe1c0(MoveButtonState* self, void* sig, bool send);                        // ReleaseIfNeeded
void sub_1405fe440(MoveButtonState* self, bool down, void* sig, bool send);             // OnPressToggle
void sub_1405fe7e0(ArcadeInputComponent* self, ArcadeKeyBind* bind, bool down);         // ActivateBinding
}

namespace proton {

namespace {

inline void FireSignal(void* sig, void* arg) { sub_14008d190(GB_FIELD(void*, sig, 0x8), arg); }

// Sends to the custom signal when set, otherwise BaseApp::m_sig_arcade_input.
inline void SendArcade(void* custom, VList* v) {
    if (custom != nullptr) {
        FireSignal(custom, v);
    } else {
        sub_14008d190(GB_FIELD(void*, sub_140008d50(), 0x100), v);
    }
}

inline void SetU32(Variant& v, std::uint32_t value) {
    v.type = 5;
    GB_FIELD(std::uint32_t, v.var, 0) = value;
}

// boost::detail::function::functor_manager for a 24-byte, trivially copyable
// boost::_bi::bind_t stored in the small buffer.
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

}  // namespace

// functor_manager<bind_t<void, mf1<void, ArcadeInputComponent, VariantList*>, ...>>::manage
void ArcadeInput_BindVListManager(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BindManager(in, out, op, GB_GP(const char, 0x140c8f7f0));
}
// functor_manager<bind_t<void, mf1<void, ArcadeInputComponent, Variant*>, ...>>::manage
void ArcadeInput_BindVariantManager(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BindManager(in, out, op, GB_GP(const char, 0x140c8f7e0));
}
// functor_manager<bind_t<void, mf1<void, ArcadeInputComponent, Entity*>, ...>>::manage
void ArcadeInput_BindEntityManager(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BindManager(in, out, op, GB_GP(const char, 0x140c8f7d0));
}

// void ArcadeInputComponent::RemoveKeyBindingsStartingWith(VariantList*)
// (StringFromStartMatches inlined, with the prefix copied by value each time)
void ArcadeInput_RemoveKeyBindingsStartingWith(ArcadeInputComponent* self, Variant* vlist) {
    BindNode* head = reinterpret_cast<BindNode*>(&self->bindings_next);
    BindNode* node = self->bindings_next;
    while (node != head) {
        std::uint64_t len = vlist[0].str.n;
        const char* src = vlist[0].str.p;
        RawStr s;
        s.p = s.buf;
        std::uint64_t cap = len;
        bool match;
        bool copied = true;
        if (len > 15) {
            s.p = sub_140ad2550(&s, &cap, 0);
            s.cap = cap;
            if (cap == 0) {
                s.p[0] = *src;
            } else if (cap + 1 == 0) {
                copied = false;
                match = true;
            } else {
                std::memcpy(s.p, src, cap + 1);
            }
        } else if (len == 0) {
            s.p[0] = *src;
        } else {
            std::memcpy(s.p, src, len + 1);
        }

        if (copied) {
            std::uint64_t n = cap;
            s.n = n;
            if (n == 0) {
                if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
                goto erase;
            }
            std::uint64_t node_len = node->value.name.n;
            if (node_len == 0) {
                if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
                node = node->next;
                continue;
            }
            const char* nm = node->value.name.p;
            std::uint32_t i = 0;
            for (;;) {
                if (nm[i] != s.p[i]) {
                    match = false;
                    break;
                }
                i = i + 1;
                if (static_cast<std::uint64_t>(i) >= n) {
                    match = true;
                    break;
                }
                if (static_cast<std::uint64_t>(i) >= node_len) {
                    match = false;
                    break;
                }
            }
        }
        if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
        if (!match) {
            node = node->next;
            continue;
        }
    erase: {
        BindNode* next = node->next;
        self->bindings_size = self->bindings_size - 1;
        sub_140ae6750(node);
        if (node->value.name.p != node->value.name.buf) {
            sub_140af1ff0(node->value.name.p, node->value.name.cap + 1);
        }
        sub_140af1ff0(node, 0x40);
        if (self->bindings_next == head) return;
        node = next;
    }
    }
}

// void MoveButtonState::OnPress(int timeToAddMS, signal* pCustomSignal)  (bSendChange = true folded)
void MoveButtonState_OnPress(MoveButtonState* self, std::int32_t time_ms, void* sig) {
    VList v;
    if (self->is_down == 0) {
        std::uint32_t key = self->key_type;
        self->is_down = 1;
        SetU32(v.v[0], key);
        SetU32(v.v[1], 1);
        SendArcade(sig, &v);
    }
    char* app = sub_140008d50();
    std::uint32_t t = self->release_timer;
    if (t < GB_FIELD(std::uint32_t, app, 0x1cc)) {
        t = GB_FIELD(std::uint32_t, sub_140008d50(), 0x1cc);
    }
    self->release_timer = t + static_cast<std::uint32_t>(time_ms);
}

// void MoveButtonState::ReleaseIfNeeded(signal* pCustomSignal, bool bSendChange)
void MoveButtonState_ReleaseIfNeeded(MoveButtonState* self, void* sig, bool send) {
    if (self->is_down == 0) return;
    self->is_down = 0;
    VList v;
    SetU32(v.v[0], self->key_type);
    SetU32(v.v[1], 0);
    if (send) SendArcade(sig, &v);
}

// void MoveButtonState::OnPressToggle(bool bDown, signal* pCustomSignal, bool bSendChange)
void MoveButtonState_OnPressToggle(MoveButtonState* self, bool down, void* sig, bool send) {
    VList v;
    if (!down) {
        sub_1405fe1c0(self, sig, send);
        return;
    }
    if (self->is_down == 0) {
        std::uint32_t key = self->key_type;
        self->is_down = 1;
        SetU32(v.v[0], key);
        SetU32(v.v[1], 1);
        if (send) SendArcade(sig, &v);
    }
    char* app = sub_140008d50();
    std::uint32_t t = self->release_timer;
    if (t < GB_FIELD(std::uint32_t, app, 0x1cc)) {
        t = GB_FIELD(std::uint32_t, sub_140008d50(), 0x1cc);
    }
    self->release_timer = t + 60000u;
}

// void ArcadeInputComponent::ActivateBinding(ArcadeKeyBind*, bool bDown)
void ArcadeInput_ActivateBinding(ArcadeInputComponent* self, ArcadeKeyBind* bind, bool down) {
    std::uint32_t out = bind->output_keycode;
    MoveButtonState* btn;
    switch (out) {
        case 500006: btn = &self->buttons[0]; break;  // VIRTUAL_KEY_DIR_LEFT
        case 500007: btn = &self->buttons[1]; break;  // VIRTUAL_KEY_DIR_RIGHT
        case 500004: btn = &self->buttons[2]; break;  // VIRTUAL_KEY_DIR_UP
        case 500005: btn = &self->buttons[3]; break;  // VIRTUAL_KEY_DIR_DOWN
        default: btn = nullptr; break;
    }
    if (btn != nullptr) {
        sub_1405fe440(btn, down, self->custom_signal, true);
        return;
    }

    VList v;
    SetU32(v.v[0], out);
    SetU32(v.v[1], static_cast<std::uint8_t>(down));
    SendArcade(self->custom_signal, &v);

    if (down) {
        VList v2;
        v2.v[0].type = 1;  // float MESSAGE_TYPE_GUI_CHAR
        GB_FIELD(float, v2.v[0].var, 0) = 6.0f;
        v2.v[1].type = 3;  // CL_Vec2f(0,0)
        GB_FIELD(std::uint64_t, v2.v[1].var, 0) = 0;
        SetU32(v2.v[2], bind->output_keycode);
        sub_14008d190(GB_FIELD(void*, sub_140008d50(), 0x10), &v2);  // m_sig_input
    }
    if (bind->output_as_normal_key != 0) {
        sub_14008d190(GB_FIELD(void*, sub_140008d50(), 0x118), &v);  // m_sig_raw_keyboard
    }
}

// void ArcadeInputComponent::OnRawKeyboard(VariantList*)
void ArcadeInput_OnRawKeyboard(ArcadeInputComponent* self, Variant* vl) {
    std::uint32_t key;
    if (vl[0].type == 0) {
        void* sig = vl[0].sig_on_changed;
        SetU32(vl[0], 0);
        if (sig == nullptr) {
            key = 0;
        } else {
            sub_140088ca0(GB_FIELD(void*, sig, 0x8), &vl[0]);
            key = GB_FIELD(std::uint32_t, vl[0].var, 0);
        }
    } else {
        key = GB_FIELD(std::uint32_t, vl[0].var, 0);
    }

    bool down;
    if (vl[1].type == 0) {
        void* sig = vl[1].sig_on_changed;
        SetU32(vl[1], 0);
        down = false;
        if (sig != nullptr) {
            sub_140088ca0(GB_FIELD(void*, sig, 0x8), &vl[1]);
            down = GB_FIELD(std::uint32_t, vl[1].var, 0) == 1;
        }
    } else {
        down = GB_FIELD(std::uint32_t, vl[1].var, 0) == 1;
    }

    std::uint32_t mods;
    if (vl[3].type == 0) {
        void* sig = vl[3].sig_on_changed;
        SetU32(vl[3], 0);
        if (sig == nullptr) {
            mods = 0;
        } else {
            sub_140088ca0(GB_FIELD(void*, sig, 0x8), &vl[3]);
            mods = GB_FIELD(std::uint32_t, vl[3].var, 0);
        }
    } else {
        mods = GB_FIELD(std::uint32_t, vl[3].var, 0);
    }

    BindNode* head = reinterpret_cast<BindNode*>(&self->bindings_next);
    for (BindNode* n = self->bindings_next; n != head; n = n->next) {
        if (n->value.input_keycode != key) continue;
        std::uint32_t req = n->value.key_modifiers_required;
        if (req != mods && req != 0) continue;
        sub_1405fe7e0(self, &n->value, down);
    }
}

// void ArcadeInputComponent::OnTrackball(VariantList*)
void ArcadeInput_OnTrackball(ArcadeInputComponent* self, Variant* vl) {
    Variant& v1 = vl[1];
    float x;
    float y;
    if (v1.type == 0) {
        void* sig = v1.sig_on_changed;
        v1.type = 4;
        GB_FIELD(std::uint64_t, v1.var, 0) = 0;
        GB_FIELD(std::uint32_t, v1.var, 8) = 0;
        if (sig == nullptr) {
            x = 0.0f;
            y = 0.0f;
        } else {
            sub_140088ca0(GB_FIELD(void*, sig, 0x8), &v1);
            x = GB_FIELD(float, v1.var, 0);
            if (v1.type == 0) {
                void* sig2 = v1.sig_on_changed;
                v1.type = 4;
                y = 0.0f;
                GB_FIELD(std::uint64_t, v1.var, 0) = 0;
                GB_FIELD(std::uint32_t, v1.var, 8) = 0;
                if (sig2 != nullptr) {
                    sub_140088ca0(GB_FIELD(void*, sig2, 0x8), &v1);
                    y = GB_FIELD(float, v1.var, 4);
                }
            } else {
                y = GB_FIELD(float, v1.var, 4);
            }
        }
    } else {
        x = GB_FIELD(float, v1.var, 0);
        y = GB_FIELD(float, v1.var, 4);
    }

    MoveButtonState* left = &self->buttons[0];
    MoveButtonState* right = &self->buttons[1];
    MoveButtonState* up = &self->buttons[2];
    MoveButtonState* dn = &self->buttons[3];

    if (*self->trackball_mode == 1) {  // TRACKBALL_MODE_MENU_SELECTION
        float tx = x + self->trackball[0];
        float ty = y + self->trackball[1];
        self->trackball[0] = tx;
        self->trackball[1] = ty;
        if (tx < -1.0f) {
            sub_1405fb8c0(left, 0, self->custom_signal);
            sub_1405fe1c0(left, self->custom_signal, true);
            self->trackball[1] = 0.0f;
            self->trackball[0] = 1.0f + self->trackball[0];
        } else if (tx > 1.0f) {
            sub_1405fb8c0(right, 0, self->custom_signal);
            sub_1405fe1c0(right, self->custom_signal, true);
            self->trackball[1] = 0.0f;
            self->trackball[0] = self->trackball[0] - 1.0f;
        } else if (ty < -1.0f) {
            sub_1405fb8c0(up, 0, self->custom_signal);
            sub_1405fe1c0(up, self->custom_signal, true);
            self->trackball[0] = 0.0f;
            self->trackball[1] = 1.0f + self->trackball[1];
        } else if (ty > 1.0f) {
            sub_1405fb8c0(dn, 0, self->custom_signal);
            sub_1405fe1c0(dn, self->custom_signal, true);
            self->trackball[0] = 0.0f;
            self->trackball[1] = self->trackball[1] - 1.0f;
        }
        return;
    }

    if (x < 0.0f) {
        sub_1405fb8c0(left, 50, self->custom_signal);
        sub_1405fe1c0(right, self->custom_signal, true);
    } else if (x > 0.0f) {
        sub_1405fb8c0(right, 50, self->custom_signal);
        sub_1405fe1c0(left, self->custom_signal, true);
    }
    if (y < 0.0f) {
        sub_1405fb8c0(up, 50, self->custom_signal);
        sub_1405fe1c0(dn, self->custom_signal, true);
    } else if (y > 0.0f) {
        sub_1405fb8c0(dn, 50, self->custom_signal);
        sub_1405fe1c0(up, self->custom_signal, true);
    }
}

// ArcadeInputComponent::~ArcadeInputComponent() (complete object destructor)
void ArcadeInput_Destructor(ArcadeInputComponent* self) {
    BindNode* head = reinterpret_cast<BindNode*>(&self->bindings_next);
    BindNode* n = self->bindings_next;
    GB_FIELD(char*, self, 0) = GB_G(char*, 0x140d07ee0) + 0x10;  // vtable for ArcadeInputComponent
    while (n != head) {
        BindNode* cur = n;
        n = n->next;
        if (cur->value.name.p != cur->value.name.buf) {
            sub_140af1ff0(cur->value.name.p, cur->value.name.cap + 1);
        }
        sub_140af1ff0(cur, 0x40);
    }
    sub_1405ed160(self);
}

}  // namespace proton

GB_HOOK(0x1405fa400, proton::ArcadeInput_RemoveKeyBindingsStartingWith)
GB_HOOK(0x1405fa5d0, proton::ArcadeInput_BindVListManager)
GB_HOOK(0x1405fa660, proton::ArcadeInput_BindVariantManager)
GB_HOOK(0x1405fa6f0, proton::ArcadeInput_BindEntityManager)
GB_HOOK(0x1405fb8c0, proton::MoveButtonState_OnPress)
GB_HOOK(0x1405fe1c0, proton::MoveButtonState_ReleaseIfNeeded)
GB_HOOK(0x1405fe440, proton::MoveButtonState_OnPressToggle)
GB_HOOK(0x1405fe7e0, proton::ArcadeInput_ActivateBinding)
GB_HOOK(0x1405fed90, proton::ArcadeInput_OnRawKeyboard)
GB_HOOK(0x1405feea0, proton::ArcadeInput_OnTrackball)
GB_HOOK(0x1405ff270, proton::ArcadeInput_Destructor)
