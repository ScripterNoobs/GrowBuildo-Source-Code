// Batch gt-0211 (work/batches.json index 210): gt-app functions at
// 0x1402d98a0..0x1402da52e ("menus / HUD / GUI components").  Translated from
// rebuild-asm/text/chunks/1402ce610.asm (lines 9299-10020); Hex-Rays was used
// only as a hint (it dropped the xmm1/xmm2 float arguments of the
// 0x1405d2c10 / 0x1405d2f40 calls and mis-rendered the boost::function /
// variant temporaries of 0x1402da170).
//
//   0x1402d98a0  new 0x310-byte GUI message object (boost::signals2::trackable
//                head, 9 std::string members, position x/y) -> queue
//                0x1405d2820(&g_14dec280, obj)
//   0x1402d9bb0  0x1405d2c10(&g_14dec280, p->x, p->y, 0)
//   0x1402d9bd0  0x1405d2f40(&g_14dec280, p->x, p->y, 0)
//   0x1402d9bf0  entity screen position + 0.5*scale -> 0x1405d2c10 + 0x1405d2f40
//   0x1402d9c80  "ic_bob" component predicate (duration_ms == 100,
//                interpolation == 1, on_finish == 1, deleteAfterPlayCount == 2,
//                target.y == owner+0x2dc - 10)
//   0x1402da0a0  "no ic_bob component and entity pos.y == owner+0x2dc"
//   0x1402da170  boost::signals2::slot constructor from a 24-byte trivially
//                copyable functor (bind(mfp, obj)); tracks obj's trackable
//   0x1402da300  std::string = TEXT_TRASH/TextRender "text" (or "")
//   0x1402da470  recompute 0x48-byte layout block (+0x2d0) from the screen
//                size globals, keep the bottom offset (+0x324), relayout
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void sub_140acf650(void* str);                                   // string::_M_dispose
void sub_140075c40(void* str, const char* s, void* alloc);      // string(const char*, const allocator&)
void sub_1400883a0(void* str, const char* src, std::uint64_t len);  // string::_M_construct<true>
void sub_140001a90(void* ctrl);                                  // boost sp_counted_base::release
void sub_140001ae0(void* ctrl);                                  // boost sp_counted_base::weak_release

// original code
void* sub_140008d50();                                           // application singleton
std::int64_t sub_1405d2820(void* queue, void* obj);
std::int64_t sub_1405d2c10(void* queue, float x, float y, int flag);
std::int64_t sub_1405d2f40(void* queue, float x, float y, int flag);
void* sub_1405faf30(void* out_vec2, void* entity, void* offset_vec2);
void* sub_1405faaa0(void* out_vec2, void* entity);
void* sub_1405e98f0(void* entity, void* name);                   // component by name
void* sub_1405e9310(void* entity, void* name);                   // child entity by name
void* sub_1405cfad0(void* varmap, void* name);                   // Variant* by name
void sub_140088ca0(void* sig, void* variant);                    // fire variant changed signal
void* sub_140001db0(void* variant);                              // Variant::GetVector2()
void sub_1400ab140(void* tmp_fn, void* fn);                      // boost::function swap
void sub_140088600(void* vec, void* variant);                    // tracked_objects push_back
void sub_140088570(void* variant);                               // ~tracked variant
void sub_140078310(void* vec);                                   // ~tracked_objects vector
std::uint32_t sub_1405c3b10();
void sub_14078a120(void* out, std::int32_t a, std::int32_t b, std::uint32_t c, std::int32_t d);
std::int64_t sub_1402d2c60(void* self);
}

namespace gt::ui {

namespace {
template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// libstdc++ std::__cxx11::string layout.
struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(RawString) == 0x20);

// Builds an SSO string from a short literal exactly like the inlined code.
inline void SetShort(RawString* s, const char* text, std::uint64_t n) {
    s->ptr = s->buf;
    std::memcpy(s->buf, text, n);
    s->buf[n] = 0;
    s->len = n;
}

struct StrGuard {
    RawString* s;
    ~StrGuard() { sub_140acf650(s); }
};

inline void* Queue() { return GB_GP(void, 0x140dec280); }

struct Vec2 {
    float x;
    float y;
};

// Inlined Variant::GetUINT32 (TYPE_UNUSED -> Set(uint32 0)).  Returns false
// when the variant was unset and has no changed-signal (original jumps
// straight to the "false" exit), otherwise compares the value.
inline bool VarUintEquals(void* var, std::uint32_t expect) {
    if (F<std::int32_t>(var, 0) == 0) {
        void* sig = F<void*>(var, 0x40);
        F<std::int32_t>(var, 0) = 5;
        F<std::int32_t>(var, 0x10) = 0;
        if (sig == nullptr) return false;
        sub_140088ca0(F<void*>(sig, 8), var);
    }
    return F<std::uint32_t>(var, 0x10) == expect;
}

// boost::function vtable pointer helpers (bit 0 = trivially copyable functor)
using FnManager = void (*)(void*, void*, int);
inline void DestroyBoostFunction(std::uintptr_t vt, void* functor) {
    if (vt != 0 && (vt & 1) == 0) {
        FnManager mgr = *reinterpret_cast<FnManager*>(vt & ~static_cast<std::uintptr_t>(1));
        if (mgr != nullptr) mgr(functor, functor, 2);  // destroy_functor_tag
    }
}
}  // namespace

// 0x1402d98a0
std::int64_t sub_1402d98a0(std::int32_t kind, const Vec2* pos) {
    float y = pos->y;
    float x = pos->x;
    std::uint8_t* o = static_cast<std::uint8_t*>(sub_140af2030(0x310));
    std::memset(o, 0, 0x10);
    void* cnt;
    {
        struct NewGuard {
            std::uint8_t* o;
            bool armed;
            ~NewGuard() {
                if (armed) {
                    void* c = F<void*>(o, 8);
                    if (c != nullptr) sub_140001a90(c);
                    sub_140af1ff0(o, 0x310);
                }
            }
        } g{o, true};
        cnt = sub_140af2030(0x18);
        g.armed = false;
    }
    F<void*>(o, 8) = cnt;
    F<std::uint64_t>(cnt, 8) = 0x100000001ull;
    F<std::uint64_t>(cnt, 0x10) = 0;
    F<void*>(cnt, 0) = GB_GP(char, 0x140ba65c8) + 0x10;  // sp_counted_impl_p<trackable_pointee>
    F<std::uint64_t>(o, 0x14) = 0x100000000ull;
    F<void*>(o, 0x50) = o + 0x60;
    F<void*>(o, 0x98) = o + 0xa8;
    F<void*>(o, 0xe0) = o + 0xf0;
    F<void*>(o, 0x128) = o + 0x138;
    F<void*>(o, 0x170) = o + 0x180;
    F<void*>(o, 0x1b8) = o + 0x1c8;
    F<std::int32_t>(o, 0x10) = kind;
    F<std::uint8_t>(o, 0x60) = 0;
    F<std::uint64_t>(o, 0x58) = 0;
    F<std::uint64_t>(o, 0x70) = 0;
    F<std::uint8_t>(o, 0xa8) = 0;
    F<std::uint64_t>(o, 0xa0) = 0;
    F<std::uint32_t>(o, 0x78) = 0;
    F<std::uint64_t>(o, 0xb8) = 0;
    F<std::uint8_t>(o, 0xf0) = 0;
    F<std::uint64_t>(o, 0xe8) = 0;
    F<std::uint32_t>(o, 0xc0) = 0;
    F<std::uint64_t>(o, 0x100) = 0;
    F<std::uint8_t>(o, 0x138) = 0;
    F<std::uint64_t>(o, 0x130) = 0;
    F<std::uint32_t>(o, 0x108) = 0;
    F<std::uint64_t>(o, 0x148) = 0;
    F<std::uint8_t>(o, 0x180) = 0;
    F<std::uint64_t>(o, 0x178) = 0;
    F<std::uint32_t>(o, 0x150) = 0;
    F<std::uint64_t>(o, 0x190) = 0;
    F<std::uint8_t>(o, 0x1c8) = 0;
    F<void*>(o, 0x200) = o + 0x210;
    F<void*>(o, 0x248) = o + 0x258;
    F<void*>(o, 0x290) = o + 0x2a0;
    F<void*>(o, 0x2c8) = o + 0x2d8;
    F<std::uint64_t>(o, 0x1c0) = 0;
    F<std::uint32_t>(o, 0x198) = 0;
    F<std::uint64_t>(o, 0x1d8) = 0;
    F<std::uint8_t>(o, 0x210) = 0;
    F<std::uint64_t>(o, 0x208) = 0;
    F<std::uint32_t>(o, 0x1e0) = 0;
    F<std::uint64_t>(o, 0x220) = 0;
    F<std::uint8_t>(o, 0x258) = 0;
    F<std::uint64_t>(o, 0x250) = 0;
    F<std::uint32_t>(o, 0x228) = 0;
    F<std::uint64_t>(o, 0x268) = 0;
    F<std::uint8_t>(o, 0x2a0) = 0;
    F<std::uint64_t>(o, 0x298) = 0;
    F<std::uint32_t>(o, 0x270) = 0;
    F<std::uint64_t>(o, 0x2b0) = 0;
    F<std::uint8_t>(o, 0x2d8) = 0;
    F<std::uint64_t>(o, 0x2d0) = 0;
    F<void*>(o, 0x2e8) = o + 0x2f8;
    F<std::uint8_t>(o, 0x2f8) = 0;
    F<std::uint64_t>(o, 0x2f0) = 0;
    F<std::uint64_t>(o, 0x2c) = 0;
    F<std::uint64_t>(o, 0x308) = 0;
    F<std::uint32_t>(o, 0x24) = 0;
    std::memset(o + 0x2b8, 0, 0x10);
    F<float>(o, 0x1c) = x;
    F<float>(o, 0x20) = y;
    F<std::int32_t>(o, 0x2c) = F<std::int32_t>(sub_140008d50(), 0x1cc);
    return sub_1405d2820(Queue(), o);
}

// 0x1402d9bb0
std::int64_t sub_1402d9bb0(const Vec2* p) {
    return sub_1405d2c10(Queue(), p->x, p->y, 0);
}

// 0x1402d9bd0
std::int64_t sub_1402d9bd0(const Vec2* p) {
    return sub_1405d2f40(Queue(), p->x, p->y, 0);
}

// 0x1402d9bf0
std::int64_t sub_1402d9bf0(void* self, std::uint32_t index) {
    float half = GB_G(float, 0x140c1bce0) * F<float>(self, 0x2d8);  // 0.5f * scale
    std::uint64_t zero = 0;
    Vec2 pos;
    sub_1405faf30(&pos, F<void*>(self, 0x298 + static_cast<std::uint64_t>(index) * 8), &zero);
    void* q = Queue();
    float y = pos.y + half;
    float x = half + pos.x;
    sub_1405d2c10(q, x, y, 0);
    return sub_1405d2f40(q, x, y, 0);
}

// 0x1402d9c80
bool sub_1402d9c80(void** self, std::uint32_t index) {
    void* entity = F<void*>(*self, 0x298 + static_cast<std::uint64_t>(index) * 8);
    void* comp;
    {
        RawString name;
        SetShort(&name, "ic_bob", 6);
        StrGuard g{&name};
        comp = sub_1405e98f0(entity, &name);
    }
    if (comp == nullptr) return false;

    void* vars = static_cast<std::uint8_t*>(comp) + 0x40;
    std::uint8_t alloc[4];

    RawString s_dur;
    SetShort(&s_dur, "duration_ms", 11);
    StrGuard g_dur{&s_dur};
    if (!VarUintEquals(sub_1405cfad0(vars, &s_dur), 100)) return false;

    RawString s_interp;
    sub_140075c40(&s_interp, GB_GP(const char, 0x140c1b017), &alloc[0]);  // "interpolation"
    StrGuard g_interp{&s_interp};
    if (!VarUintEquals(sub_1405cfad0(vars, &s_interp), 1)) return false;

    RawString s_finish;
    sub_140075c40(&s_finish, GB_GP(const char, 0x140c1b025), &alloc[1]);  // "on_finish"
    StrGuard g_finish{&s_finish};
    if (!VarUintEquals(sub_1405cfad0(vars, &s_finish), 1)) return false;

    RawString s_del;
    sub_140075c40(&s_del, GB_GP(const char, 0x140c1b02f), &alloc[2]);  // "deleteAfterPlayCount"
    StrGuard g_del{&s_del};
    if (!VarUintEquals(sub_1405cfad0(vars, &s_del), 2)) return false;

    RawString s_target;
    sub_140075c40(&s_target, GB_GP(const char, 0x140c1b044), &alloc[3]);  // "target"
    StrGuard g_target{&s_target};
    Vec2* t = static_cast<Vec2*>(sub_140001db0(sub_1405cfad0(vars, &s_target)));
    float v = F<float>(*self, 0x2dc) - GB_G(float, 0x140c1bca4);  // - 10.0f
    return v == t->y;
}

// 0x1402da0a0
bool sub_1402da0a0(void** self, std::uint32_t index) {
    RawString name;
    SetShort(&name, "ic_bob", 6);
    StrGuard g{&name};
    bool r = false;
    if (sub_1405e98f0(F<void*>(*self, 0x298 + static_cast<std::uint64_t>(index) * 8), &name) == nullptr) {
        Vec2 pos;
        sub_1405faaa0(&pos, F<void*>(*self, 0x298 + static_cast<std::uint64_t>(index) * 8));
        r = F<float>(*self, 0x2dc) == pos.y;
    }
    return r;
}

// 0x1402da170: boost::signals2::slot<...>::slot(const bind_t& f)
void sub_1402da170(std::uint8_t* slot, const std::uint64_t* f) {
    std::memset(slot, 0, 0x20);  // tracked_objects vector + slot_function vtable

    struct TmpFn {
        std::uintptr_t vt;
        std::uint64_t functor[3];
    } tmp;
    tmp.functor[0] = f[0];
    tmp.functor[1] = f[1];
    tmp.functor[2] = f[2];
    tmp.vt = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c1abf0)) | 1;

    struct VecGuard {
        std::uint8_t* slot;
        bool armed;
        ~VecGuard() {
            if (armed) sub_140078310(slot);
        }
    } g_vec{slot, true};
    {
        struct TmpGuard {
            TmpFn* t;
            ~TmpGuard() { DestroyBoostFunction(t->vt, t->functor); }
        } g_tmp{&tmp};
        sub_1400ab140(&tmp, slot + 0x18);
    }

    std::uint64_t* obj = reinterpret_cast<std::uint64_t*>(f[2]);
    if (obj != nullptr) {
        struct Variant {
            std::int32_t which;
            std::int32_t pad;
            void* s0;
            void* s1;
        } var;
        void* px = reinterpret_cast<void*>(obj[0]);
        void* pn = reinterpret_cast<void*>(obj[1]);
        if (pn != nullptr) __atomic_fetch_add(&F<std::int32_t>(pn, 0xc), 1, __ATOMIC_SEQ_CST);
        var.s0 = px;
        var.s1 = pn;
        var.which = 0;
        {
            struct PushGuard {
                Variant* v;
                std::uint8_t* slot;
                bool armed;
                ~PushGuard() {
                    if (armed) {
                        sub_140088570(v);
                        DestroyBoostFunction(F<std::uintptr_t>(slot, 0x18), slot + 0x20);
                    }
                }
            } g_push{&var, slot, true};
            sub_140088600(slot, &var);
            g_push.armed = false;
        }
        g_vec.armed = false;
        std::int32_t w = var.which ^ (var.which >> 31);
        if (w == 1) {
            if (var.s1 != nullptr) sub_140001ae0(var.s1);
        } else if (w == 2) {
            if (var.s0 != nullptr) GB_VCALL(void(void*), var.s0, 8)(var.s0);
        } else {
            if (var.s1 != nullptr) sub_140001ae0(var.s1);
        }
        return;
    }
    g_vec.armed = false;
}

// 0x1402da300: std::string (returned by hidden pointer)
RawString* sub_1402da300(RawString* result, void* self) {
    void* entity = F<void*>(self, 0x260);
    RawString name;
    if (entity != nullptr) {
        SetShort(&name, "TEXT_TRASH", 10);
        void* child = sub_1405e9310(entity, &name);
        if (child != nullptr) {
            RawString cname;
            SetShort(&cname, "TextRender", 10);
            StrGuard g_c{&cname};
            void* comp = sub_1405e98f0(child, &cname);
            SetShort(&name, "text", 4);
            StrGuard g_n{&name};
            void* var = sub_1405cfad0(static_cast<std::uint8_t*>(comp) + 0x40, &name);
            result->ptr = result->buf;
            sub_1400883a0(result, F<const char*>(var, 0x20), F<std::uint64_t>(var, 0x28));
            return result;
        }
    }
    sub_140075c40(result, GB_GP(const char, 0x140c1b04b), &name);  // ""
    return result;
}

// 0x1402da470
std::int64_t sub_1402da470(void* self) {
    std::int32_t* height = GB_GP(std::int32_t, 0x140dec2bc);
    float keep = static_cast<float>(*height) - F<float>(self, 0x324);
    std::uint32_t c = sub_1405c3b10();
    std::uint8_t out[0x48];
    sub_14078a120(out, GB_G(std::int32_t, 0x140dec2b8), *height, c, 1);
    std::memcpy(&F<std::uint8_t>(self, 0x2d0), out, 0x48);
    F<float>(self, 0x324) = static_cast<float>(*height) - keep;
    return sub_1402d2c60(self);
}

}  // namespace gt::ui

GB_HOOK(0x1402d98a0, gt::ui::sub_1402d98a0)
GB_HOOK(0x1402d9bb0, gt::ui::sub_1402d9bb0)
GB_HOOK(0x1402d9bd0, gt::ui::sub_1402d9bd0)
GB_HOOK(0x1402d9bf0, gt::ui::sub_1402d9bf0)
GB_HOOK(0x1402d9c80, gt::ui::sub_1402d9c80)
GB_HOOK(0x1402da0a0, gt::ui::sub_1402da0a0)
GB_HOOK(0x1402da170, gt::ui::sub_1402da170)
GB_HOOK(0x1402da300, gt::ui::sub_1402da300)
GB_HOOK(0x1402da470, gt::ui::sub_1402da470)
