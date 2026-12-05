// Batch gt-0197 (batch index 196): dialog (GUI component) handlers around the
// dialog object whose "open dialog from text" builder is sub_14029f8f0.
//
//   0x1402a2600  OnButtonClicked-style handler: marks the dialog (+0x2c1) when
//                the clicked entity (VariantList[1]) is a direct child of the
//                entity at +0x2b8.
//   0x1402a2690  OnInput forwarder: if the focused entity (app+0x9b8 -> +0x18)
//                lies inside the dialog's root (+0x280) or one of the extra
//                roots (vector at +0x288, 24-byte elements), forwards
//                "OnInput" with key "pos2d" to the root and to every extra
//                root (reverse order).
//   0x1402a2c70  click handler: records the clicked button name (+0x490) for
//                button_ok / button_cancel / button_quick_exit / "_button_*" /
//                "player_picker_*" / "item_picker_*" and calls the close
//                routine sub_1402b7fa0; recurses into child dialogs (+0x220).
//   0x1402a3ea0  link click handler: starts the close animation and, for an
//                entity named "url", opens the URL stored at +0x358.
//
// Translated from the disassembly (out/cache/text.dis / rebuild-asm chunk
// 14029f8f0.asm), Hex-Rays used as a hint.  The VariantList argument is the
// Proton VariantList (Variant stride 0x48: type +0x00, m_pVoid +0x08,
// m_var +0x10, onChanged signal pointer +0x40).  Entities are Proton Entity
// (name std::string at +0x28, parent at +0xd0, child std::list at +0x48).
// The dialog object has no owner header yet; it is accessed by offset.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
char* sub_140008d50();                                              // app singleton accessor
std::uint32_t sub_1400eeb70();                                      // tick count (ms)
void sub_140088ca0(void* sig, void* variant);                       // Variant onChanged signal
void sub_140075c40(gt::enet::RawString* s, const char* src, void* alloc);  // std::string(const char*)
void sub_1400883a0(gt::enet::RawString* s, const char* src, std::uint64_t len);  // _M_construct
void sub_140acf650(gt::enet::RawString* s);                         // basic_string::_M_dispose
void sub_140ad2440(void* dst, const void* src);                     // basic_string::_M_assign
bool sub_140076850(const gt::enet::RawString* s, const char* lit);  // string == const char*
int sub_140158f90(const char* data, std::uint64_t size, std::uint64_t pos, std::uint64_t n,
                  const char* s);                                   // string::compare(pos, n, s)
bool sub_1402ad130(void* p);
void sub_1402b7fa0(void* dlg);                                      // dialog close
void sub_1402a2c70(void* dlg, void* vl);                            // (this batch, recursion)
void* sub_140af2030(std::uint64_t n);                               // operator new
void sub_140af1ff0(void* p, std::uint64_t n);                       // operator delete(sized)
void sub_140120080(void* vec, void* const* val);                    // vector<Entity*>::_M_realloc_insert
void sub_1405e9d40(void* ent, void* vec);                           // collect descendants
void sub_1405ec030(void* ent, gt::enet::RawString* fn, void* vl, gt::enet::RawString* key);
void sub_1405f1340(void* p);
std::uint32_t sub_1405bf190();
void sub_1405f3ae0(void* p, int a, int b, int c, std::uint32_t d);
void sub_1404616a0(void* p);
void sub_140616650(gt::enet::RawString* url);
}

namespace gt::dialogs {

using gt::enet::RawString;

namespace {

template <class T>
T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

#define Lit(VA) GB_GP(const char, VA)

// std::string local whose storage starts as the SSO buffer and that is
// disposed with the original _M_dispose (also during unwinding).
struct LocalStr {
    RawString s;
    LocalStr() { s.p = s.buf; }
    ~LocalStr() { sub_140acf650(&s); }
    LocalStr(const LocalStr&) = delete;
    LocalStr& operator=(const LocalStr&) = delete;
};

// std::vector<Entity*> on the stack; freed on unwinding like the original
// landing pad (operator delete(begin, cap - begin) when begin != null).
struct EntVec {
    void** begin;
    void** finish;
    void** cap;
    bool live = true;
    ~EntVec() {
        if (live && begin != nullptr)
            sub_140af1ff0(begin, reinterpret_cast<char*>(cap) - reinterpret_cast<char*>(begin));
    }
};

// Proton Variant::GetEntity() on the Variant at vl+off (type 6 == TYPE_ENTITY).
// Returns the signal pointer test result the way the original does: when the
// variant was unused and has no onChanged signal, nullptr is returned without
// re-reading m_pVoid.
inline void* VariantGetEntity(char* var, bool* had_sig_or_set) {
    if (F<std::int32_t>(var, 0x0) != 0) {
        *had_sig_or_set = true;
        return F<void*>(var, 0x8);
    }
    void* sig = F<void*>(var, 0x40);
    F<std::int32_t>(var, 0x0) = 6;
    F<void*>(var, 0x8) = nullptr;
    if (sig == nullptr) {
        *had_sig_or_set = false;
        return nullptr;
    }
    sub_140088ca0(F<void*>(sig, 0x8), var);
    *had_sig_or_set = true;
    return F<void*>(var, 0x8);
}

// Builds {root} + every child (and, via sub_1405e9d40, its descendants) and
// returns whether `needle` is in the vector; the vector is freed before
// returning, exactly like the inlined code in 0x1402a2690.
bool RootContains(void* root, void* needle) {
    EntVec v;
    void** p = static_cast<void**>(sub_140af2030(8));
    *p = root;
    v.begin = p;
    v.cap = p + 1;
    v.finish = p + 1;
    char* sentinel = static_cast<char*>(root) + 0x48;
    char* node = F<char*>(root, 0x48);
    while (sentinel != node) {
        if (v.cap == v.finish) {
            sub_140120080(&v, reinterpret_cast<void* const*>(node + 0x10));
        } else {
            *v.finish = F<void*>(node, 0x10);
            ++v.finish;
        }
        sub_1405e9d40(F<void*>(node, 0x10), &v);
        node = F<char*>(node, 0x0);
    }
    void** it = v.begin;
    while (it != v.finish && *it != needle) ++it;
    bool found = it != v.finish;
    v.live = false;
    if (v.begin != nullptr)
        sub_140af1ff0(v.begin, reinterpret_cast<char*>(v.cap) - reinterpret_cast<char*>(v.begin));
    return found;
}

void SendOnInput(void* ent, void* vl) {
    LocalStr key;
    LocalStr fn;
    char a1, a2;
    sub_140075c40(&key.s, Lit(0x140c15740), &a1);  // "pos2d"
    sub_140075c40(&fn.s, Lit(0x140c15746), &a2);   // "OnInput"
    sub_1405ec030(ent, &fn.s, vl, &key.s);
}

void SendOnInputInline(void* ent, void* vl) {
    LocalStr key;
    LocalStr fn;
    key.s.buf[0] = 'p'; key.s.buf[1] = 'o'; key.s.buf[2] = 's'; key.s.buf[3] = '2';
    key.s.buf[4] = 'd'; key.s.buf[5] = 0;
    fn.s.buf[0] = 'O'; fn.s.buf[1] = 'n'; fn.s.buf[2] = 'I'; fn.s.buf[3] = 'n';
    fn.s.buf[4] = 'p'; fn.s.buf[5] = 'u'; fn.s.buf[6] = 't'; fn.s.buf[7] = 0;
    key.s.n = 5;
    fn.s.n = 7;
    sub_1405ec030(ent, &fn.s, vl, &key.s);
}

}  // namespace

// 0x1402a2600
void* OnChildClicked_1402a2600(char* self, char* vl) {
    void* parent = F<void*>(self, 0x2b8);
    if (parent == nullptr) return vl;
    char* var = vl + 0x48;
    if (F<std::int32_t>(var, 0x0) != 0) {
        if (F<void*>(F<char*>(var, 0x8), 0xd0) != parent) return vl;
    } else {
        char* sig = F<char*>(var, 0x40);
        F<std::int32_t>(var, 0x0) = 6;
        F<void*>(var, 0x8) = nullptr;
        char* ent = sig;  // original keeps the (null) signal pointer as entity
        if (sig != nullptr) {
            sub_140088ca0(F<void*>(sig, 0x8), var);
            ent = F<char*>(var, 0x8);
        }
        if (*reinterpret_cast<void* volatile*>(ent + 0xd0) != F<void*>(self, 0x2b8)) return vl;
    }
    F<std::uint8_t>(self, 0x2c1) = 1;
    return vl;
}

// 0x1402a2690
void ForwardOnInput_1402a2690(char* self, char* vl) {
    if (F<std::int32_t>(vl, 0x0) != 0) {
        if (static_cast<int>(F<float>(vl, 0x10)) > 2) return;
    } else {
        void* sig = F<void*>(vl, 0x40);
        F<std::int32_t>(vl, 0x0) = 1;
        F<std::int32_t>(vl, 0x10) = 0;
        if (sig != nullptr) {
            sub_140088ca0(F<void*>(sig, 0x8), vl);
            if (static_cast<int>(F<float>(vl, 0x10)) > 2) return;
        }
    }

    char* focus = F<char*>(sub_140008d50(), 0x9b8);
    void* needle = nullptr;
    bool dispatch = false;
    if (F<std::uint8_t>(focus, 0x0) != 0) {
        void* root = F<void*>(self, 0x280);
        needle = F<void*>(focus, 0x18);
        if (root == nullptr) {
            char* end = F<char*>(self, 0x290);
            char* it = F<char*>(self, 0x288);
            if (end == it) return;
            goto list_loop_entry;
        }
        if (needle != nullptr) {
            if (RootContains(root, needle)) {
                dispatch = true;
                goto do_dispatch;
            }
        } else {
            needle = nullptr;
        }
    }
    {
        char* end;
        char* it;
    list_loop_entry:
        end = F<char*>(self, 0x290);
        it = F<char*>(self, 0x288);
        if (end != it) {
            for (;;) {
                void** pp = F<void**>(it, 0x0);
                if (pp != nullptr) {
                    void* r = *pp;
                    if (r != nullptr && needle != nullptr) {
                        if (RootContains(r, needle)) {
                            if (it != end) {
                                dispatch = true;
                                goto do_dispatch;
                            }
                            break;
                        }
                    }
                }
                it += 0x18;
                if (it == end) break;
            }
        }
        if (F<std::uint8_t>(focus, 0x0) != 0) return;
        dispatch = true;
    }
do_dispatch:
    (void)dispatch;
    {
        void* root = F<void*>(self, 0x280);
        if (root != nullptr) SendOnInput(root, vl);
        char* i = F<char*>(self, 0x290);
        if (i == F<char*>(self, 0x288)) return;
        do {
            void* e = F<void*>(i, -0x18);
            if (e != nullptr) e = *static_cast<void**>(e);
            SendOnInputInline(e, vl);
            i -= 0x18;
        } while (i != F<char*>(self, 0x288));
    }
}

// 0x1402a2c70
void OnButtonClicked_1402a2c70(char* self, char* vl) {
    char* app = sub_140008d50();
    if (F<void*>(app, 0xd348) != nullptr && F<std::uint8_t>(app, 0xd38a) == 0) return;
    if (F<void*>(app, 0xd428) != nullptr && F<std::uint8_t>(app, 0xd47b) == 0) return;
    if (F<void*>(app, 0xd650) != nullptr && F<std::uint8_t>(app, 0xda5e) == 0) return;
    if (sub_1402ad130(app + 0xbb38)) return;

    char* var = vl + 0x48;
    char* ent;
    bool ok;
    ent = static_cast<char*>(VariantGetEntity(var, &ok));
    if (ok && ent != nullptr) {
        void** rootpp = F<void**>(self, 0x1f8);
        if (rootpp != nullptr) {
            void* root = *rootpp;
            char* e = ent;
            bool inside = true;
            while (e != root) {
                e = F<char*>(e, 0xd0);
                if (e == nullptr) {
                    inside = false;
                    break;
                }
            }
            if (inside) {
                if (F<std::uint64_t>(self, 0x498) != 0) return;
                if (F<void*>(self, 0x2b8) != nullptr) return;
                LocalStr name;
                sub_1400883a0(&name.s, F<const char*>(ent, 0x28), F<std::uint64_t>(ent, 0x30));
                void*** p456 = F<void***>(self, 0x1c8);
                bool check_cancel;
                if (p456 != nullptr) {
                    void** q = *p456;
                    check_cancel = true;
                    if (q != nullptr) {
                        void* target = *q;
                        char* e2 = ent;
                        check_cancel = false;
                        while (e2 != target) {
                            e2 = F<char*>(e2, 0xd0);
                            if (e2 == nullptr) {
                                check_cancel = true;
                                break;
                            }
                        }
                    }
                    if (!check_cancel) return;  // name disposed by ~LocalStr
                } else if (F<std::uint8_t>(self, 0x1f1) == 0) {
                    if (sub_140076850(&name.s, Lit(0x140c1576e)) ||   // "button_ok"
                        sub_140076850(&name.s, Lit(0x140c1574e)) ||   // "button_cancel"
                        sub_140076850(&name.s, Lit(0x140c1575c))) {   // "button_quick_exit"
                        sub_140ad2440(self + 0x490, &name.s);
                        sub_1402b7fa0(self);
                        return;
                    }
                    const char* d = name.s.p;
                    std::uint64_t n = name.s.n;
                    if (sub_140158f90(d, n, 0, 8, Lit(0x140c15778)) != 0 &&     // "_button_"
                        sub_140158f90(d, n, 0, 14, Lit(0x140c15781)) != 0 &&    // "player_picker_"
                        sub_140158f90(d, n, 0, 12, Lit(0x140c15790)) != 0) {    // "item_picker_"
                        sub_1402b7fa0(self);
                        return;
                    }
                    sub_140ad2440(self + 0x490, &name.s);
                    sub_1402b7fa0(self);
                    return;
                }
                // check_cancel
                if (sub_140076850(&name.s, Lit(0x140c1574e)) ||   // "button_cancel"
                    sub_140076850(&name.s, Lit(0x140c1575c))) {   // "button_quick_exit"
                    sub_140ad2440(self + 0x490, &name.s);
                    sub_1402b7fa0(self);
                }
                return;
            }
        }
    }
    // not handled here: recurse into the child dialogs
    void** it = F<void**>(self, 0x220);
    void** end = F<void**>(self, 0x228);
    while (it != end) {
        void* child = *it;
        ++it;
        sub_1402a2c70(child, vl);
    }
}

// 0x1402a3ea0
void OnLinkClicked_1402a3ea0(char* self, char* vl) {
    if (F<void*>(self, 0x280) == nullptr) return;
    if (F<std::uint8_t>(self, 0x320) != 0) return;
    F<std::uint8_t>(self, 0x320) = 1;
    std::uint32_t t = sub_1400eeb70();
    F<std::uint8_t>(self, 0x48d) = 0;
    void* anim = F<void*>(self, 0x310);
    F<std::uint32_t>(self, 0x324) = t;
    sub_1405f1340(anim);
    std::uint32_t d = sub_1405bf190();
    sub_1405f3ae0(F<void*>(self, 0x310), 1, 300, 0, d);
    sub_1404616a0(F<void*>(self, 0x318));
    char* var = vl + 0x48;
    std::int32_t type = F<std::int32_t>(var, 0x0);
    F<void*>(self, 0x318) = nullptr;
    char* ent;
    if (type == 0) {
        char* sig = F<char*>(var, 0x40);
        F<std::int32_t>(var, 0x0) = 6;
        F<void*>(var, 0x8) = nullptr;
        ent = sig;  // original keeps the (null) signal pointer as entity
        if (sig != nullptr) {
            sub_140088ca0(F<void*>(sig, 0x8), var);
            ent = F<char*>(var, 0x8);
        }
    } else {
        ent = F<char*>(var, 0x8);
    }
    {
        LocalStr name;
        sub_1400883a0(&name.s, F<const char*>(ent, 0x28), F<std::uint64_t>(ent, 0x30));
        if (name.s.n != 3 || name.s.p[0] != 'u' || name.s.p[1] != 'r' || name.s.p[2] != 'l') return;
    }
    LocalStr url;
    sub_1400883a0(&url.s, F<const char*>(self, 0x358), F<std::uint64_t>(self, 0x360));
    sub_140616650(&url.s);
}

}  // namespace gt::dialogs

GB_HOOK(0x1402a2600, gt::dialogs::OnChildClicked_1402a2600)
GB_HOOK(0x1402a2690, gt::dialogs::ForwardOnInput_1402a2690)
GB_HOOK(0x1402a2c70, gt::dialogs::OnButtonClicked_1402a2c70)
GB_HOOK(0x1402a3ea0, gt::dialogs::OnLinkClicked_1402a3ea0)
