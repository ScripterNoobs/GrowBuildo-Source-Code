// Batch gt-0047 (index 46): gt-app functions at 0x1400c03a0..0x1400c34d0.
//
// * 0x1400c03a0: erase of one element from a std::list<{?, shared ptr}>
//   that is indexed by a std::map<Key, list iterator> (key = {int a, int x,
//   int b}, compared by a, and by b when a == 1).  The map entry of the key
//   group either moves to the next list element or is erased.  The
//   std::map::operator[] / _M_get_insert_hint_unique_pos code is inlined in
//   the original and written out here with the same library calls.
// * 0x1400c0920, 0x1400c0ad0, 0x1400c0b50, 0x1400c1ec0, 0x1400c24a0..
//   0x1400c2500, 0x1400c2550: lambda invokers of App::Init (the functor
//   storage holds the captured App* in its first qword, except 0x1400c0b50
//   which does not use it).
// * 0x1400c2510 / 0x1400c2530: boost::function invokers of
//   boost::bind(&App::f, app, _1) for mf1<void, App, int> and
//   mf1<void, App, VariantList*> (Itanium member-function-pointer call).
// * 0x1400c2750..0x1400c34d0: boost functor_manager<F>::manage for the
//   empty (8-byte, in-place) App::Init lambdas.  Op codes: 0 clone, 1 move,
//   2 destroy, 3 check_functor_type, 4 get_functor_type (>4 behaves as 4).
//
// Translated from text/chunks/1400c03a0.asm (out/cache/text.dis) and the
// ida-full Hex-Rays output.  The App layout is not owned by any header yet;
// fields are reached through GB_FIELD with the observed offsets.
#include <cstdint>
#include <cstdio>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>
#include <gt/types_platform.hpp>

using gt::enet::RawString;
using gt::enet::Signals2Slot;
using gt::platform::BoostFunctionTypeInfo;

extern "C" {
// runtime
bool sub_140a847f0(const void* self_type, const void* other);       // std::type_info::operator==
void* sub_140af2030(std::uint64_t size);                             // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                     // operator delete(void*, size_t)
void sub_140acf650(RawString* s);                                    // basic_string::_M_dispose (out of line)
void sub_140ad2440(void* dst, const void* src);                      // basic_string::_M_assign
void sub_140ad25d0(void* str, std::uint64_t pos, std::uint64_t len1, const char* s, std::uint64_t len2);  // _M_mutate
void sub_140075c40(RawString* s, const char* lit, void* alloc);     // basic_string(const char*, const alloc&)
void sub_1400883a0(RawString* s, const char* p, std::uint64_t n);   // basic_string::_M_construct(range)
void* sub_140aec890(void* node, void* header);                       // _Rb_tree_rebalance_for_erase
void sub_140aecde0(bool insert_left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
void* sub_140aec1b0(void* node);                                     // _Rb_tree_decrement
void* sub_140aec260(void* node);                                     // _Rb_tree_increment
void sub_140ae6750(void* node);                                      // _List_node_base::_M_unhook
void sub_140ae6730(void* node, void* pos);                           // _List_node_base::_M_hook
void sub_140077ce0(void* ctrl);                                      // _Sp_counted_base::_M_release_last_use_cold
char* getenv(const char* name) noexcept;                             // import thunk 0x1409e1638
int sub_1409d2b30(void* f, const char* fmt, ...);                    // fprintf

// original code
void sub_1400d1440(void* result, void* tree, const void* key);       // map::_M_get_insert_unique_pos
void sub_140001a90(void* p);
void sub_14020bf30(void* p);
void sub_14038a790(void* p);
void sub_14024b2a0(void* p);
void sub_14009da80(void* node);                                      // map<., string>::_M_erase
std::int32_t sub_1400eeb70();
void sub_1401865d0(void* p, const void* str, std::int32_t v);
void sub_140302f20(RawString* out, RawString* in);
void sub_140306a40(RawString* a, RawString* b, RawString* c);
char* sub_140008d50();
char* sub_1405f7010(void* p, void* pos, void* size, std::int32_t v);
void sub_140616160(void* p);
void sub_1405e92c0(void* ent, void* comp);
char* sub_1405f0c40(void* ent, const char* name, std::uint64_t name_len, RawString* file, float x, float y,
                    std::int32_t v);
void sub_1405ea4b0(void* ent, RawString* s);
char* sub_1405e98f0(void* ent, RawString* name);
char* sub_1405cfad0(void* vars, RawString* name);                    // VariantDB::GetVar
void sub_140088ca0(void* sig, void* var);
void sub_1405f16a0(void* ent, std::int32_t v);
void sub_1405f3410(void* ent, std::int32_t a, std::int32_t b, std::int32_t c);
void sub_1405f1b00(void* ent);
void sub_1405d28f0(void* audio, std::int32_t a, RawString* file, std::int32_t b, std::int32_t c);
void* sub_1405fa930(void* out, void* ent);
void sub_1405face0(void* ent, void* v);
void sub_1405fab70(void* ent, void* v);
char* sub_14062d8d0(std::int32_t idx, void* p);
char* sub_1405f6680(void* ent, const char* name, std::uint64_t name_len, void* pos, void* size, RawString* text,
                    float scale, std::int32_t v);
void sub_1405f2600(void* ent, std::int32_t v, float f);
void sub_1405f48b0(void* ent, std::int32_t a, std::int32_t b, std::int32_t c, RawString* s);
void sub_1405f2fa0(void* ent);
std::int32_t sub_1405bf190();
void sub_1405ee3e0(void* ent, std::int32_t a, std::int32_t b, std::int32_t c);
void sub_1405eee10(void* ent, void* v, std::int32_t a, std::int32_t b, std::int32_t c);
char* sub_1405cff00(void* vars, RawString* name);                    // VariantDB::GetFunction
void sub_1400ab140(void* fn, void* dst);
void sub_14008b3b0(void* result, void* sig, void* slot);
void sub_140001ae0(void* p);
void sub_1400040b0(void* slot);
void sub_140078310(void* slot);
void sub_14029a840(void* p, void* sp);
void sub_14029aaf0(void* p, void* sp);
void sub_1400057b0(void* ctrl);
void sub_1402fa1e0(void* p);
void sub_14006d8d0(void* app);
void sub_140183450(void* p);
void sub_14018cb00(void* p);
void sub_1405ea620(void* ent, RawString* name);
char* sub_1405f7850(void* ent, float a, float b, std::int32_t c, std::int32_t d);
void sub_1405f1340(void* p);
std::uint8_t sub_14029f8f0(void* p, const void* str, void* q, bool b, std::int32_t c, void* parent);
void sub_140184dd0(void* p);
void sub_1402ce470(void* p);
void sub_1402ce540(void* p);
void sub_140152d80(void* p, std::int32_t v);
void sub_140151ff0(void* p, std::int32_t a, std::int32_t b, std::int32_t c);
void sub_1402fc220(void* p, std::int32_t v);
}

namespace gt::platform {
namespace {

template <class T>
inline T& F(const void* base, std::uintptr_t off) { return GB_FIELD(T, base, off); }
inline char* At(const void* base, std::uintptr_t off) {
    return reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

// Runs f() only when the scope is left by an exception (landing pads of the
// original); disarm() on the normal path.
template <class Fn>
struct OnUnwind {
    Fn f;
    bool armed = true;
    ~OnUnwind() {
        if (armed) f();
    }
    void disarm() { armed = false; }
};
template <class Fn>
OnUnwind(Fn) -> OnUnwind<Fn>;

// Inline ~basic_string normal path.
inline void StrFree(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// std::string local: constructed by an original helper, disposed inline on
// the normal path, by the out-of-line _M_dispose when unwinding.
struct LStr {
    RawString s;
    bool armed = false;
    ~LStr() {
        if (armed) sub_140acf650(&s);
    }
    void Copy(const RawString* src) {
        s.p = s.buf;
        sub_1400883a0(&s, src->p, src->n);
        armed = true;
    }
    void Lit(std::uint64_t va, void* alloc) {
        sub_140075c40(&s, GB_GP(const char, va), alloc);
        armed = true;
    }
    void Free() {
        armed = false;
        StrFree(&s);
    }
};

// basic_string::operator=(basic_string&&) (inlined in the original).
inline void StrMoveAssign(RawString* dst, RawString* src) {
    if (src->p != src->buf) {
        if (dst->p == dst->buf) {
            dst->p = src->p;
            dst->n = src->n;
            dst->cap = src->cap;
            src->p = src->buf;
        } else {
            char* old = dst->p;
            std::uint64_t old_cap = dst->cap;
            dst->p = src->p;
            dst->n = src->n;
            dst->cap = src->cap;
            if (old != nullptr) {
                src->p = old;
                src->cap = old_cap;
            } else {
                src->p = src->buf;
            }
        }
    } else {
        std::uint64_t n = src->n;
        if (n != 0) {
            if (n == 1)
                dst->p[0] = src->buf[0];
            else
                __builtin_memcpy(dst->p, src->buf, n);
        }
        dst->p[n] = 0;
        dst->n = n;
    }
    src->n = 0;
    src->p[0] = 0;
}

// boost functor_manager<F>::manage for an 8-byte in-place functor.
template <std::uint64_t TypeInfoVa>
inline void BoostManageSmall8(const void* in, void* out, std::uint32_t op) {
    if (op == 4) goto get_type;
    if (op <= 1) {
        F<std::uint64_t>(out, 0) = F<std::uint64_t>(in, 0);
        return;
    }
    if (op == 2) return;
    if (op == 3) {
        bool same = sub_140a847f0(F<const void*>(out, 0), GB_GP(const void, TypeInfoVa));
        F<const void*>(out, 0) = same ? in : nullptr;
        return;
    }
get_type:
    {
        BoostFunctionTypeInfo* t = static_cast<BoostFunctionTypeInfo*>(out);
        t->type = GB_GP(const void, TypeInfoVa);
        F<std::uint16_t>(out, 8) = 0;  // const_qualified = volatile_qualified = false
    }
}

// Key {int a; int x; int b} at node + 0x20: ordered by a, and by b when a == 1.
inline bool KeyLess(const void* l, const void* r) {
    std::int32_t la = F<std::int32_t>(l, 0), ra = F<std::int32_t>(r, 0);
    if (la != ra) return la < ra;
    if (la == 1) return F<std::int32_t>(l, 8) < F<std::int32_t>(r, 8);
    return false;
}

// std::_Sp_counted_base<_S_atomic>::_M_release (inline form of the original).
inline void SpRelease(char* ctrl) {
    if (F<std::uint64_t>(ctrl, 8) == 0x100000001ull) {
        F<std::uint64_t>(ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(&F<std::int32_t>(ctrl, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

// boost::shared_ptr add_ref_copy with overflow trap (ud2).
inline void SpAddRefChecked(char* ctrl) {
    if (__atomic_fetch_add(&F<std::int32_t>(ctrl, 8), 1, __ATOMIC_SEQ_CST) == 0x7fffffff) __builtin_trap();
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1400c03a0: erase list element *it from an indexed list.
//   self + 0x00: std::list head (size at +0x10), nodes 0x20 bytes, shared
//                control block at node + 0x18
//   self + 0x18: std::map<Key, list node*> (header +0x20, root +0x28,
//                leftmost +0x30, rightmost +0x38, count +0x40), nodes 0x38
//                bytes, key at +0x20, value at +0x30
// Returns the list node following the erased one.
void* IndexedListErase(char* self, const std::int32_t* key, char** it) {
    char* header = self + 0x20;
    char* root = F<char*>(self, 0x28);

    char* lb = header;
    for (char* x = root; x != nullptr;) {
        if (KeyLess(x + 0x20, key)) {
            x = F<char*>(x, 0x18);
        } else {
            lb = x;
            x = F<char*>(x, 0x10);
        }
    }
    char* node = *it;
    if (node == F<char*>(lb, 0x30)) {
        char* next = F<char*>(node, 0);
        char* ub = header;
        for (char* x = root; x != nullptr;) {
            if (KeyLess(key, x + 0x20)) {
                ub = x;
                x = F<char*>(x, 0x10);
            } else {
                x = F<char*>(x, 0x18);
            }
        }
        char* group_end = (ub == header) ? self : F<char*>(ub, 0x30);
        if (group_end == next) {
            void* n = sub_140aec890(lb, header);
            sub_140af1ff0(n, 0x38);
            F<std::uint64_t>(self, 0x40) -= 1;
        } else {
            // map[key] = next
            char* pos = header;
            for (char* x = root; x != nullptr;) {
                if (KeyLess(x + 0x20, key)) {
                    x = F<char*>(x, 0x18);
                } else {
                    pos = x;
                    x = F<char*>(x, 0x10);
                }
            }
            if (pos == header || KeyLess(key, pos + 0x20)) {
                char* z = static_cast<char*>(sub_140af2030(0x38));
                F<void*>(z, 0x30) = nullptr;
                F<std::uint64_t>(z, 0x20) = F<std::uint64_t>(key, 0);
                F<std::int32_t>(z, 0x28) = key[2];
                char* kz = z + 0x20;

                char* x = nullptr;
                char* p = nullptr;
                bool use_giup = false;
                bool equal = false;
                if (pos == header) {
                    if (F<std::uint64_t>(self, 0x40) != 0 && KeyLess(F<char*>(self, 0x38) + 0x20, kz)) {
                        p = F<char*>(self, 0x38);
                    } else {
                        use_giup = true;
                    }
                } else if (KeyLess(kz, pos + 0x20)) {
                    if (pos == F<char*>(self, 0x30)) {
                        x = pos;
                        p = pos;
                    } else {
                        char* before = static_cast<char*>(sub_140aec1b0(pos));
                        if (KeyLess(before + 0x20, kz)) {
                            if (F<void*>(before, 0x18) == nullptr) {
                                p = before;
                            } else {
                                x = pos;
                                p = pos;
                            }
                        } else {
                            use_giup = true;
                        }
                    }
                } else if (KeyLess(pos + 0x20, kz)) {
                    if (pos == F<char*>(self, 0x38)) {
                        p = pos;
                    } else {
                        char* after = static_cast<char*>(sub_140aec260(pos));
                        if (KeyLess(kz, after + 0x20)) {
                            if (F<void*>(pos, 0x18) == nullptr) {
                                p = pos;
                            } else {
                                x = after;
                                p = after;
                            }
                        } else {
                            use_giup = true;
                        }
                    }
                } else {
                    equal = true;
                }
                if (use_giup) {
                    char* res[2];
                    sub_1400d1440(res, self + 0x18, kz);
                    if (res[1] == nullptr) {
                        equal = true;
                        pos = res[0];
                    } else {
                        x = res[0];
                        p = res[1];
                    }
                }
                if (equal) {
                    sub_140af1ff0(z, 0x38);
                } else {
                    bool insert_left = x != nullptr || p == header || KeyLess(kz, p + 0x20);
                    sub_140aecde0(insert_left, z, p, header);
                    F<std::uint64_t>(self, 0x40) += 1;
                    pos = z;
                }
            }
            F<char*>(pos, 0x30) = next;
        }
        node = *it;
    }
    char* result = F<char*>(node, 0);
    F<std::uint64_t>(self, 0x10) -= 1;
    sub_140ae6750(node);
    void* ctrl = F<void*>(node, 0x18);
    if (ctrl != nullptr) sub_140001a90(ctrl);
    sub_140af1ff0(node, 0x20);
    return result;
}

// ---------------------------------------------------------------------------
// 0x1400c0920: App::Init lambda(std::string const&): when the string differs
// from app+0x3c38, reset several owned objects, then store it.
void AppInit_ResetOnStringChange(char** fn, const RawString* s) {
    char* app = *fn;
    std::uint64_t len = F<std::uint64_t>(app, 0x3c40);
    if (len == s->n) {
        if (len == 0) return;
        if (std::memcmp(F<const char*>(app, 0x3c38), s->p, len) == 0) return;
    }
    sub_14020bf30(app + 0x2220);
    void* p = F<void*>(app, 0x3b60);
    F<void*>(app, 0x3b60) = nullptr;
    if (p != nullptr) {
        sub_14038a790(p);
        sub_140af1ff0(p, 0xe28);
    }
    char* ctrl = F<char*>(app, 0x3390);
    F<std::uint64_t>(app, 0x3388) = 0;
    F<std::uint64_t>(app, 0x3390) = 0;
    if (ctrl != nullptr) SpRelease(ctrl);
    p = F<void*>(app, 0x3b20);
    F<void*>(app, 0x3b20) = nullptr;
    if (p != nullptr) {
        sub_14024b2a0(p);
        sub_140af1ff0(p, 0x4f0);
    }
    // std::map<?, std::string>::clear (nodes 0x48 bytes, string at +0x20)
    char* n = F<char*>(app, 0x3ce0);
    while (n != nullptr) {
        char* cur = n;
        sub_14009da80(F<void*>(n, 0x18));
        char* sp = F<char*>(cur, 0x20);
        n = F<char*>(n, 0x10);
        if (sp != cur + 0x30) sub_140af1ff0(sp, F<std::uint64_t>(cur, 0x30) + 1);
        sub_140af1ff0(cur, 0x48);
    }
    F<void*>(app, 0x3ce0) = nullptr;
    F<char*>(app, 0x3ce8) = app + 0x3cd8;
    F<char*>(app, 0x3cf0) = app + 0x3cd8;
    F<std::uint64_t>(app, 0x3cf8) = 0;
    sub_140ad2440(app + 0x3c38, s);
    F<std::uint8_t>(app, 0x3bb8) = 0;
}

// 0x1400c0ad0: App::Init lambda(std::string const&, int)#?.
void AppInit_StringInt(char** fn, const RawString* s, std::int32_t v) {
    char* app = *fn;
    if (F<std::uint64_t>(app, 0x110a8) == 0 || F<std::uint8_t>(app, 0x1125c) != 0) return;
    std::int32_t t = sub_1400eeb70();
    F<std::uint8_t>(app, 0x11240) = 0;
    F<std::int32_t>(app, 0x11238) = t;
    sub_140ad2440(app + 0x111f8, s);
    F<std::int32_t>(app, 0x11248) = v;
    sub_1401865d0(app + 0x11020, s, v);
}

// ---------------------------------------------------------------------------
// 0x1400c0b50: notification popup (image, text, tap-to-continue) or, when
// show_popup is false, forward to 0x140306a40.
void AppInit_ShowNotification(void* /*fn*/, const RawString* a2, const RawString* a3, const RawString* a4,
                              bool show_popup) {
    const std::int32_t* pw = GB_G(std::int32_t*, 0x140d099a0);  // .refptr -> screen width
    const std::int32_t* ph = GB_G(std::int32_t*, 0x140d099b0);  // .refptr -> screen height
    char alloc[16];

    LStr s4, s3, s2;  // copies of a4, a3, a2
    s4.Copy(a4);
    s3.Copy(a3);
    s2.Copy(a2);
    if (!show_popup) {
        LStr c4, c3, c2;
        c4.Copy(&s4.s);
        c3.Copy(&s3.s);
        c2.Copy(&s2.s);
        sub_140306a40(&c2.s, &c3.s, &c4.s);
        c2.Free();
        c3.Free();
        c4.Free();
    } else {
        LStr sound, text, image;  // copies of s4, s3, s2
        sound.Copy(&s4.s);
        text.Copy(&s3.s);
        image.Copy(&s2.s);
        {
            RawString r;
            sub_140302f20(&r, &image.s);
            StrMoveAssign(&image.s, &r);
            StrFree(&r);
        }

        std::uint64_t pos0 = 0;
        float size0[2];
        {
            std::int32_t h = *ph;
            std::int32_t w = *pw;
            size0[0] = static_cast<float>(w);
            size0[1] = static_cast<float>(h);
        }
        char* base = sub_140008d50();
        char* ent = sub_1405f7010(base + 0x8b8, &pos0, size0, 0xa0);
        {
            LStr name;
            name.Lit(0x140bce62d, alloc + 5);  // "Notification"
            sub_140ad2440(ent + 0x28, &name.s);
            name.Free();
        }
        {
            void* comp = sub_140af2030(0x108);
            OnUnwind del{[&] { sub_140af1ff0(comp, 0x108); }};
            sub_140616160(comp);
            del.disarm();
            sub_1405e92c0(ent, comp);
        }
        float half_h = static_cast<float>(*ph) * 0.5f;
        float half_w = static_cast<float>(*pw) * 0.5f;
        char* img;
        {
            LStr file, name;
            file.Copy(&image.s);
            name.Lit(0x140bce63a, alloc + 6);  // "NotificationImage"
            img = sub_1405f0c40(ent, name.s.p, name.s.n, &file.s, half_w, half_h, 0);
            name.Free();
            file.Free();
        }
        {
            LStr file;
            file.Copy(&image.s);
            sub_1405ea4b0(img, &file.s);
            file.Free();
        }
        if (img != nullptr) {
            char* overlay;
            {
                LStr name;
                name.Lit(0x140bce64c, alloc + 7);  // "OverlayRender"
                overlay = sub_1405e98f0(img, &name.s);
                name.Free();
            }
            if (overlay != nullptr) {
                LStr name;
                name.Lit(0x140bce65a, alloc + 8);  // "unloadImageAtOnKill"
                char* var = sub_1405cfad0(overlay + 0x40, &name.s);
                char* sig = F<char*>(var, 0x40);
                F<std::int32_t>(var, 0) = 5;
                F<std::uint32_t>(var, 0x10) = 1;
                if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
                name.armed = false;
                sub_140acf650(&name.s);
            }
        }
        sub_1405f16a0(ent, 0);
        sub_1405f3410(ent, 0, 0x514, 0);
        sub_1405f1b00(ent);
        char* ent_vars = ent + 0x78;
        {
            LStr name;
            name.Lit(0x140bce66e, alloc + 4);  // "size2d"
            char* var = sub_1405cfad0(ent_vars, &name.s);
            if (F<std::int32_t>(var, 0) == 0) {
                char* sig = F<char*>(var, 0x40);
                F<std::int32_t>(var, 0) = 3;
                F<std::uint64_t>(var, 0x10) = 0;
                if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
            }
            name.Free();
        }
        void* audio;
        {
            LStr file;
            file.Lit(0x140bce675, alloc + 3);  // "audio/swoosh.wav"
            audio = GB_G(void*, 0x140d04a50);   // .refptr -> audio manager
            sub_1405d28f0(audio, 0xd, &file.s, 0x190, 1);
            file.Free();
        }
        float v90[2];
        sub_1405fa930(v90, img);
        float img_h = v90[1];
        float limit = static_cast<float>(*ph) - 120.0f;
        float scale;
        if (img_h > limit)
            scale = (static_cast<float>(*ph) - 60.0f) / img_h;
        else
            scale = 1.0f;
        float scale2[2] = {scale, scale};
        sub_1405face0(img, scale2);
        float v98[2];
        sub_1405fa930(v98, img);
        float va0[2];
        float img_w2 = v98[0];
        float img_h2 = v98[1];
        {
            float t = img_w2 * 0.5f;
            float w = static_cast<float>(*pw);
            std::int32_t h = *ph;
            va0[0] = w * 0.5f - t;
            float y;
            if (img_h > limit) {
                y = 5.0f;
            } else {
                float u = img_h2 * 0.5f;
                y = static_cast<float>(h) * 0.5f - u;
            }
            va0[1] = y;
        }
        float img_y = va0[1];
        sub_1405fab70(img, va0);
        float text_w = 30.0f * scale;
        std::int32_t font_flag;
        float font_scale =
            text_w / static_cast<float>(F<std::int16_t>(sub_14062d8d0(0, sub_140008d50() + 0x2c0), 0x12));
        if (1.0f >= font_scale) {
            font_flag = 0;
        } else {
            font_flag = 1;
            font_scale =
                text_w / static_cast<float>(F<std::int16_t>(sub_14062d8d0(1, sub_140008d50() + 0x2c0), 0x12));
        }
        char* txt;
        {
            LStr empty, name;
            empty.Lit(0x140bce686, alloc + 2);  // ""
            float text_size[2] = {scale * 481.0f, 900.0f};
            float text_pos[2] = {scale * 17.0f, scale * 390.0f};
            name.Lit(0x140bce687, alloc + 9);  // "NotificationText"
            txt = sub_1405f6680(img, name.s.p, name.s.n, text_pos, text_size, &empty.s, font_scale, 1);
            name.Free();
            empty.Free();
        }
        sub_1405f2600(txt, font_flag, 0.0f);
        {
            LStr t;
            t.Copy(&text.s);
            sub_1405f48b0(txt, 0x320, 0x19, 0, &t.s);
            t.Free();
        }
        char* tap;
        {
            float w = static_cast<float>(*pw);
            float tap_y = img_y + img_h2;
            float tap_x = 0.5f * w;
            LStr file, name;
            file.Lit(0x140bce698, alloc + 1);  // "interface/tutorial/taptocontinue.rttex"
            name.Lit(0x140bce6bf, alloc + 10);  // "NotificationTap"
            tap = sub_1405f0c40(ent, name.s.p, name.s.n, &file.s, tap_x, tap_y, 1);
            name.Free();
            file.Free();
        }
        sub_1405f2fa0(tap);
        sub_1405face0(tap, scale2);
        sub_1405ee3e0(tap, 0x320, 0x320, sub_1405bf190());
        {
            std::int32_t h = *ph;
            float size_y;
            LStr name;
            name.Lit(0x140bce66e, alloc + 0);  // "size2d"
            char* var = sub_1405cfad0(img + 0x78, &name.s);
            if (F<std::int32_t>(var, 0) == 0) {
                char* sig = F<char*>(var, 0x40);
                F<std::int32_t>(var, 0) = 3;
                F<std::uint64_t>(var, 0x10) = 0;
                if (sig == nullptr) {
                    size_y = 0.0f;
                    goto have_size;
                }
                sub_140088ca0(F<void*>(sig, 8), var);
            }
            size_y = F<float>(var, 0x14);
        have_size:
            name.Free();
            float va8[2];
            F<std::int32_t>(va8, 0) = 0;
            va8[1] = -(static_cast<float>(h) + size_y);
            sub_1405eee10(img, va8, 0x320, 1, 0);
        }
        sub_1405ee3e0(ent, 0x320, 0, sub_1405bf190());
        {
            LStr name;
            name.Lit(0x140bce6cf, alloc + 11);  // "OnTouchStart"
            char* fn_sig = sub_1405cff00(ent_vars, &name.s);
            Signals2Slot slot;
            std::memset(&slot, 0, 0x20);
            struct BoostFn {
                std::uintptr_t vtable;
                void* buf[3];
            } tmp;
            tmp.buf[0] = GB_G(void*, 0x140d04830);  // .refptr -> &sub_1403053f0
            tmp.vtable = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140bcee20)) | 1;
            auto destroy_fn = [](std::uintptr_t vt, void* buf) {
                if (vt != 0 && (vt & 1) == 0) {
                    auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~std::uintptr_t{1});
                    if (mgr != nullptr) mgr(buf, buf, 2);
                }
            };
            {
                OnUnwind g{[&] {
                    destroy_fn(tmp.vtable, tmp.buf);
                    destroy_fn(slot.function_vtable, slot.function_storage);
                    sub_140078310(&slot);
                }};
                sub_1400ab140(&tmp, &slot.function_vtable);
                g.disarm();
            }
            destroy_fn(tmp.vtable, tmp.buf);
            {
                OnUnwind g{[&] { sub_1400040b0(&slot); }};
                void* conn[2];
                sub_14008b3b0(conn, F<void*>(fn_sig, 0x18), &slot);
                if (conn[1] != nullptr) sub_140001ae0(conn[1]);
                g.disarm();
            }
            sub_1400040b0(&slot);
            name.Free();
        }
        {
            LStr file;
            file.Copy(&sound.s);
            sub_1405d28f0(audio, 0xd, &file.s, 0x320, 1);
            file.Free();
        }
        image.Free();
        text.Free();
        sound.Free();
    }
    s2.Free();
    s3.Free();
    s4.Free();
}

// ---------------------------------------------------------------------------
// 0x1400c1ec0: App::Init lambda(std::string const&): dialog request.
void AppInit_DialogRequest(char** fn, const RawString* s) {
    char* env = getenv(GB_GP(const char, 0x140bce6dc));  // "GT_LOG_DIALOG_REQUEST"
    if (env != nullptr && *env == '/') {
        LStr hex;
        hex.s.buf[0] = 0;
        hex.s.p = hex.s.buf;
        hex.s.n = 0;
        hex.armed = true;
        const char* digits = GB_GP(const char, 0x140bce6f2);  // "0123456789abcdef"
        const unsigned char* b = reinterpret_cast<const unsigned char*>(s->p);
        const unsigned char* e = b + s->n;
        for (; b != e; ++b) {
            unsigned char c = *b;
            char hi = digits[c >> 4];
            std::uint64_t n = hex.s.n;
            std::uint64_t cap = (hex.s.p != hex.s.buf) ? hex.s.cap : 15;
            if (cap < n + 1) sub_140ad25d0(&hex.s, n, 0, nullptr, 1);
            hex.s.p[n] = hi;
            hex.s.p[n + 1] = 0;
            hex.s.n = n + 1;
            char lo = digits[c & 0xf];
            cap = (hex.s.p != hex.s.buf) ? hex.s.cap : 15;
            if (cap < n + 2) sub_140ad25d0(&hex.s, n + 1, 0, nullptr, 1);
            hex.s.p[n + 1] = lo;
            hex.s.p[n + 2] = 0;
            hex.s.n = n + 2;
        }
        std::FILE* f = std::fopen(env, GB_GP(const char, 0x140bce703));  // "a"
        if (f != nullptr) {
            sub_1409d2b30(f, GB_GP(const char, 0x140bce705), hex.s.p);  // "Q %s\n"
            std::fclose(f);
        }
        hex.Free();
    }

    char* app = *fn;
    {
        char* sp[2];
        char* holder = F<char*>(app, 0xe490);
        if (holder != nullptr) {
            char* obj = F<char*>(holder, 0);
            sp[0] = F<char*>(obj, 0xe8);
            sp[1] = F<char*>(obj, 0xf0);
            if (sp[1] != nullptr) SpAddRefChecked(sp[1]);
        } else {
            sp[0] = nullptr;
            sp[1] = nullptr;
        }
        OnUnwind g{[&] {
            if (sp[1] != nullptr) sub_1400057b0(sp[1]);
        }};
        sub_14029a840(app + 0xbb38, sp);
        g.disarm();
        if (sp[1] != nullptr) sub_1400057b0(sp[1]);
    }
    {
        app = *fn;
        char* sp[2];
        sp[0] = F<char*>(app, 0xe4b8);
        char* ctrl = F<char*>(app, 0xe4c0);
        if (ctrl != nullptr) SpAddRefChecked(ctrl);
        sp[1] = ctrl;
        OnUnwind g{[&] {
            if (sp[1] != nullptr) sub_1400057b0(sp[1]);
        }};
        sub_14029aaf0(app + 0xbb38, sp);
        g.disarm();
        if (sp[1] != nullptr) sub_1400057b0(sp[1]);
    }
    sub_1402fa1e0(*fn + 0xc778);
    sub_14006d8d0(*fn);
    app = *fn;
    char* parent = F<char*>(app, 0x110a8);
    bool created = false;
    char* fader = nullptr;
    if (parent != nullptr && F<std::uint8_t>(app, 0x1125c) == 0) {
        char* owner = parent;
        if (F<std::uint64_t>(app, 0x112a8) != 0) {
            sub_140183450(app + 0x11020);
            sub_14018cb00(app + 0x11020);
            F<std::uint8_t>(app, 0x112d8) = 0;
            owner = F<char*>(app, 0x110a8);
        }
        char alloc;
        fader = static_cast<char*>(sub_140af2030(0xf8));
        {
            bool del = true;
            OnUnwind g{[&] {
                if (del) sub_140af1ff0(fader, 0xf8);
            }};
            LStr name;
            name.Lit(0x140bce70b, &alloc);  // "DialogParent"
            sub_1405ea620(fader, &name.s);
            del = false;
            F<char*>(fader, 0xd0) = owner;
            char* ln = static_cast<char*>(sub_140af2030(0x18));
            F<char*>(ln, 0x10) = fader;
            sub_140ae6730(ln, owner + 0x48);
            F<std::uint64_t>(owner, 0x58) += 1;
            name.Free();
            g.disarm();
        }
        char* comp = sub_1405f7850(fader, 0.0f, 0.7f, 500, 0);
        {
            LStr name;
            name.Lit(0x140bce718, &alloc);  // "WorldFader"
            sub_140ad2440(comp + 0x28, &name.s);
            name.Free();
        }
        created = true;
        sub_1405f1340(F<void*>(app, 0x110a8));
        app = *fn;
    }
    LStr enter;
    enter.s.p = enter.s.buf;
    std::memcpy(enter.s.buf, "enter", 6);
    enter.s.n = 5;
    enter.armed = true;
    char* var = sub_1405cfad0(app + 0xd5a8, &enter.s);
    bool flag;
    if (F<std::int32_t>(var, 0) == 0) {
        F<std::int32_t>(var, 0) = 5;
        F<std::uint32_t>(var, 0x10) = 0;
        char* sig = F<char*>(var, 0x40);
        if (sig == nullptr) {
            flag = false;
            goto call;
        }
        sub_140088ca0(F<void*>(sig, 8), var);
    }
    flag = F<std::uint32_t>(var, 0x10) != 0;
call:
    std::uint8_t r = sub_14029f8f0(app + 0xbb38, s, *fn + 0xeb80, flag, 1, fader);
    if (r == 1 || !created) {
        enter.Free();
        return;
    }
    enter.Free();
    sub_140184dd0(*fn + 0x11020);
}

// ---------------------------------------------------------------------------
// 0x1400c24a0 .. 0x1400c2500: small App::Init lambdas (rax keeps the App*).
char* AppInit_Lambda_1400c24a0(char** fn) {
    char* app = *fn;
    F<std::int32_t>(app, 0xc688) = 0;
    std::int32_t v = F<std::int32_t>(app, 0xebe8);
    F<std::int32_t>(app, 0x2b84) = v;
    F<std::uint8_t>(app, 0x3bd4) = v == 32;
    return app;
}

char* AppInit_Lambda_1400c24d0(char** fn) {
    char* app = *fn;
    F<std::uint8_t>(app, 0xcc06) = 0;
    F<std::uint64_t>(app, 0xcc08) = 0xffffffff00000000ull;
    return app;
}

char* AppInit_Lambda_1400c24f0(char** fn) {
    char* app = *fn;
    F<std::uint8_t>(app, 0xc970) = 1;
    return app;
}

char* AppInit_Lambda_1400c2500(char** fn, std::int32_t v) {
    char* app = *fn;
    F<std::int32_t>(app, 0xc978) = v;
    return app;
}

// 0x1400c2510 / 0x1400c2530: boost bind_t<void, mf1<void, App, A>, list2<value<App*>, arg<1>>>
// invokers: functor buffer = {pmf ptr, pmf adj, App*}.
void BoostInvoke_Bind_App_mf1_int(char* buf, std::int32_t a0) {
    std::uintptr_t fn = F<std::uintptr_t>(buf, 0);
    char* self = F<char*>(buf, 0x10) + F<std::int64_t>(buf, 8);
    if (fn & 1) fn = F<std::uintptr_t>(F<char*>(self, 0), fn - 1);
    reinterpret_cast<void (*)(void*, std::int32_t)>(fn)(self, a0);
}

void BoostInvoke_Bind_App_mf1_VariantList(char* buf, void* a0) {
    std::uintptr_t fn = F<std::uintptr_t>(buf, 0);
    char* self = F<char*>(buf, 0x10) + F<std::int64_t>(buf, 8);
    if (fn & 1) fn = F<std::uintptr_t>(F<char*>(self, 0), fn - 1);
    reinterpret_cast<void (*)(void*, void*)>(fn)(self, a0);
}

// 0x1400c2550: App::Init lambda(bool).
void AppInit_LambdaBool_1400c2550(char** fn, bool on) {
    char* app = *fn;
    if (F<std::uint8_t>(app, 0xbaa0) != 0 && F<std::uint64_t>(app, 0xb6e8) != 0) {
        if (on) sub_140184dd0(app + 0x11020);
        return;
    }
    if (on) {
        if (F<std::uint64_t>(app, 0xb5d8) != 0) {
            bool b = false;
            F<void (*)(void*, bool*)>(app, 0xb5e0)(app + 0xb5c8, &b);
        } else {
            sub_1402ce470(app + 0xc038);
            sub_140152d80(*fn + 0xdc00, 0);
            char* a = *fn;
            if (F<std::uint64_t>(a, 0xc890) != 0 && F<std::uint8_t>(a, 0xc971) != 0) {
                char* timer = a + 0xc778;
                std::int32_t v;
                if (F<std::uint64_t>(a, 0xc7b8) != 0) {
                    v = F<std::int32_t (*)(void*)>(a, 0xc7c0)(a + 0xc7a8);
                    F<std::int32_t>(a, 0xc978) = v;
                } else {
                    v = F<std::int32_t>(a, 0xc978);
                }
                F<std::uint8_t>(a, 0xc971) = 0;
                float f = static_cast<float>(v);
                std::int32_t i = 0x7fffffff;
                F<float>(a, 0xc980) = f;
                if (!(f >= 2147483648.0f)) {
                    if (-2147483648.0f >= f)
                        i = static_cast<std::int32_t>(0x80000000u);
                    else
                        i = static_cast<std::int32_t>(f);
                }
                F<std::int32_t>(a, 0xc97c) = i;
                F<std::int32_t>(a, 0xc984) = 0;
                F<std::uint8_t>(a, 0xc970) = 0;
                sub_1402fc220(timer, 1);
            }
        }
        sub_140184dd0(*fn + 0x11020);
        char* c = *fn;
        if (F<std::uint64_t>(c, 0x110a8) != 0 && F<std::uint8_t>(c, 0x1125c) == 0)
            sub_140151ff0(c + 0xdc00, 0, 1, 0);
    } else if (F<std::uint64_t>(app, 0xb5b8) != 0) {
        bool b = false;
        F<void (*)(void*, bool*)>(app, 0xb5c0)(app + 0xb5a8, &b);
    } else {
        sub_1402ce540(app + 0xc038);
        sub_140152d80(*fn + 0xdc00, 1);
    }
}

// ---------------------------------------------------------------------------
// boost functor managers for App::Init lambdas (type_info VA in the name).
#define GB_MANAGER(VA, TI)                                                  \
    void BoostManage_AppInit_##VA(const void* in, void* out, std::uint32_t op) { \
        BoostManageSmall8<TI>(in, out, op);                                 \
    }
GB_MANAGER(1400c2750, 0x140bd0208)  // UljE_          lambda(unsigned)
GB_MANAGER(1400c27d0, 0x140bd01f8)  // UlRKSsE2_      lambda(string const&)
GB_MANAGER(1400c2850, 0x140bd01e8)  // UlP11VariantListE_
GB_MANAGER(1400c28d0, 0x140bd01d8)  // UljE0_
GB_MANAGER(1400c2950, 0x140bd01c8)  // UljE3_
GB_MANAGER(1400c29d0, 0x140bd01b8)  // UlvE21_
GB_MANAGER(1400c2a50, 0x140bd01a8)  // UlvE22_
GB_MANAGER(1400c2ad0, 0x140bd0198)  // UljE4_
GB_MANAGER(1400c2b50, 0x140bd0188)  // UlRKSsiE0_
GB_MANAGER(1400c2bd0, 0x140bd0178)  // UlvE23_
GB_MANAGER(1400c2c50, 0x140bd0168)  // UlRKN2gt15TradeItemEffectEE_
GB_MANAGER(1400c2cd0, 0x140bd0158)  // UlRKN2gt16ItemEffectActionEE_
GB_MANAGER(1400c2d50, 0x140bd0138)  // UlibiiE_
GB_MANAGER(1400c2dd0, 0x140bd0128)  // UliRKSsS7_S7_E_
GB_MANAGER(1400c2e50, 0x140bd0118)  // UljE5_
GB_MANAGER(1400c2ed0, 0x140bd0108)  // UlRKSsE3_
GB_MANAGER(1400c2f50, 0x140bd00f8)  // UlRKSsE4_
GB_MANAGER(1400c2fd0, 0x140bd00e8)  // UlRKSsE5_
GB_MANAGER(1400c3050, 0x140bd00d8)  // UljE6_
GB_MANAGER(1400c30d0, 0x140bd00c8)  // UlfE0_
GB_MANAGER(1400c3150, 0x140bd00b8)  // UlvE25_
GB_MANAGER(1400c31d0, 0x140bd00a8)  // UlfE1_
GB_MANAGER(1400c3250, 0x140bd0098)  // UlfE2_
GB_MANAGER(1400c32d0, 0x140bd0088)  // UlvE27_
GB_MANAGER(1400c3350, 0x140bd0078)  // UlfE3_
GB_MANAGER(1400c33d0, 0x140bd0068)  // UlvE28_
GB_MANAGER(1400c3450, 0x140bd0058)  // UlRKN2gt15AdventureEffectEE_
GB_MANAGER(1400c34d0, 0x140bd0048)  // UliE2_
#undef GB_MANAGER

}  // namespace gt::platform

GB_HOOK(0x1400c03a0, gt::platform::IndexedListErase)
GB_HOOK(0x1400c0920, gt::platform::AppInit_ResetOnStringChange)
GB_HOOK(0x1400c0ad0, gt::platform::AppInit_StringInt)
GB_HOOK(0x1400c0b50, gt::platform::AppInit_ShowNotification)
GB_HOOK(0x1400c1ec0, gt::platform::AppInit_DialogRequest)
GB_HOOK(0x1400c24a0, gt::platform::AppInit_Lambda_1400c24a0)
GB_HOOK(0x1400c24d0, gt::platform::AppInit_Lambda_1400c24d0)
GB_HOOK(0x1400c24f0, gt::platform::AppInit_Lambda_1400c24f0)
GB_HOOK(0x1400c2500, gt::platform::AppInit_Lambda_1400c2500)
GB_HOOK(0x1400c2510, gt::platform::BoostInvoke_Bind_App_mf1_int)
GB_HOOK(0x1400c2530, gt::platform::BoostInvoke_Bind_App_mf1_VariantList)
GB_HOOK(0x1400c2550, gt::platform::AppInit_LambdaBool_1400c2550)
GB_HOOK(0x1400c2750, gt::platform::BoostManage_AppInit_1400c2750)
GB_HOOK(0x1400c27d0, gt::platform::BoostManage_AppInit_1400c27d0)
GB_HOOK(0x1400c2850, gt::platform::BoostManage_AppInit_1400c2850)
GB_HOOK(0x1400c28d0, gt::platform::BoostManage_AppInit_1400c28d0)
GB_HOOK(0x1400c2950, gt::platform::BoostManage_AppInit_1400c2950)
GB_HOOK(0x1400c29d0, gt::platform::BoostManage_AppInit_1400c29d0)
GB_HOOK(0x1400c2a50, gt::platform::BoostManage_AppInit_1400c2a50)
GB_HOOK(0x1400c2ad0, gt::platform::BoostManage_AppInit_1400c2ad0)
GB_HOOK(0x1400c2b50, gt::platform::BoostManage_AppInit_1400c2b50)
GB_HOOK(0x1400c2bd0, gt::platform::BoostManage_AppInit_1400c2bd0)
GB_HOOK(0x1400c2c50, gt::platform::BoostManage_AppInit_1400c2c50)
GB_HOOK(0x1400c2cd0, gt::platform::BoostManage_AppInit_1400c2cd0)
GB_HOOK(0x1400c2d50, gt::platform::BoostManage_AppInit_1400c2d50)
GB_HOOK(0x1400c2dd0, gt::platform::BoostManage_AppInit_1400c2dd0)
GB_HOOK(0x1400c2e50, gt::platform::BoostManage_AppInit_1400c2e50)
GB_HOOK(0x1400c2ed0, gt::platform::BoostManage_AppInit_1400c2ed0)
GB_HOOK(0x1400c2f50, gt::platform::BoostManage_AppInit_1400c2f50)
GB_HOOK(0x1400c2fd0, gt::platform::BoostManage_AppInit_1400c2fd0)
GB_HOOK(0x1400c3050, gt::platform::BoostManage_AppInit_1400c3050)
GB_HOOK(0x1400c30d0, gt::platform::BoostManage_AppInit_1400c30d0)
GB_HOOK(0x1400c3150, gt::platform::BoostManage_AppInit_1400c3150)
GB_HOOK(0x1400c31d0, gt::platform::BoostManage_AppInit_1400c31d0)
GB_HOOK(0x1400c3250, gt::platform::BoostManage_AppInit_1400c3250)
GB_HOOK(0x1400c32d0, gt::platform::BoostManage_AppInit_1400c32d0)
GB_HOOK(0x1400c3350, gt::platform::BoostManage_AppInit_1400c3350)
GB_HOOK(0x1400c33d0, gt::platform::BoostManage_AppInit_1400c33d0)
GB_HOOK(0x1400c3450, gt::platform::BoostManage_AppInit_1400c3450)
GB_HOOK(0x1400c34d0, gt::platform::BoostManage_AppInit_1400c34d0)
