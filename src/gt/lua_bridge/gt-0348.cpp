// Batch gt-0348 (work/batches.json index 347): 0x140575b90 .. 0x14057926c.
//
// gt::ClientLuaUINative helpers (names from the typeinfo symbols referenced by
// the std::function managers):
//   * std::function managers of the lambdas created in
//     ClientLuaUINative::Implementation::BuildWidget(...)
//     (#1 0x140c83970, #2 0x140c83960, #3 0x140c83950, #4 0x140c83940,
//      #6 0x140c83920), ReconcilePatch(Entity*)::{lambda(Entity*)#1}
//     (0x140c83910) and `anonymous namespace'::UpdateLabel(...)::
//     {lambda(VariantList*)#1} (0x140c839a0).
//   * the OnRender bodies of the HUD portrait / bouncing HUD element / LuaText
//     lambdas, the OnInput forwarder, capture copy constructors, an
//     unrolled _Rb_tree::_M_erase and a counter.
//
// Operation codes of the managers are those of the binary (GCC 16):
//   0 clone, 1 move, 2 destroy, 3 check type (returns functor ptr), 4 / other
//   get type_info (writes the typeinfo pointer and a zero 16-bit word).
//
// Proton Variant accessors are inlined in the original: if the variant is
// still unset (type 0) it is given its type, zeroed and the on-changed signal
// (holder +0x40, signal at holder+8) is emitted through 0x140088ca0.
//
// Not converted: 0x1405771b0 (7960-byte widget update body), see manifest.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <exception>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_347_types.hpp"

using gt::lua_bridge::b347::RawString;

// catch (const std::exception&): COMDAT replica of the __class_type_info vtable whose
// slots point at the ORIGINAL members (same as src_pending/gt/lua_bridge/gt-0529.cpp);
// type_info equality is by name, so this matches the original std::exception typeinfo
// (LSDA type-table entry of 0x140575e90 -> typeinfo 0x140ba6cc0).
__asm__(".section .rdata$_ZTVN10__cxxabiv117__class_type_infoE,\"dr\"\n"
        ".linkonce discard\n"
        ".globl _ZTVN10__cxxabiv117__class_type_infoE\n"
        ".p2align 4\n"
        "_ZTVN10__cxxabiv117__class_type_infoE:\n"
        ".quad 0\n"
        ".quad gb_image_base + 0xd0c5d0\n"   // typeinfo for __cxxabiv1::__class_type_info
        ".quad gb_image_base + 0xa26bc0\n"   // ~__class_type_info (D1)
        ".quad gb_image_base + 0xa26b90\n"   // ~__class_type_info (D0)
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_pointer_p
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_function_p
        ".quad gb_image_base + 0xa293a0\n"   // __do_catch
        ".quad gb_image_base + 0xa29440\n"   // __do_upcast(const __class_type_info*, void**)
        ".quad gb_image_base + 0xa29410\n"   // __do_upcast(..., __upcast_result&)
        ".quad gb_image_base + 0xa294d0\n"   // __do_dyncast
        ".quad gb_image_base + 0xa29550\n"   // __do_find_public_src
        ".text\n");

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                        // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                // operator delete(void*, size_t)
bool sub_140a847f0(const void* self, const void* other);        // std::type_info::operator==
[[noreturn]] void sub_140b99cb0();                              // std::__throw_bad_function_call
void sub_140acf650(void* str);                                  // basic_string::_M_dispose
void sub_140075c40(void* str, const char* s, void* alloc);      // std::string(const char*, alloc)
void sub_1400883a0(void* str, const char* p, std::uint64_t n);  // string construct from (p, n)
void sub_1400057b0(void* ctrl);                                 // _Sp_counted_base::_M_release
void sub_14008c2e0(void* ctrl);                                 // _Sp_counted_base::_M_weak_release
void sub_140b7f4d6(void* arr);                                  // ~array of 5 text-run records (EH cleanup)
float sinf(float x);                                            // import (thunk 0x1409e1570)

// game / Proton
void sub_140088ca0(void* sig, void* var);                       // Variant on-changed signal emit
void sub_1405faaa0(void* out, void* entity);                    // entity pos2d (vec2)
void sub_1405fa930(void* out, void* entity);                    // entity size2d (vec2)
void* sub_1405cfad0(void* varDB, RawString* name);              // VariantDB::GetVar
void* sub_140008d50();                                          // GetApp()
void* sub_14062d9c0(void* p);                                   // font by app+0x2c0
void sub_1405cbd50(void* font, float x, float y, const void* text, float scale,
                   std::uint32_t color, std::uint64_t a7, std::uint64_t a8);
void sub_1405cae20(void* font, float x, float y, const void* text, float scale,
                   std::uint32_t color, std::uint64_t a7, std::uint64_t a8);
void sub_1408ecb10(void* out, const double* rect, double scale, double a4, const void* text);
void sub_140478400(void* run, float a2, float a3);
void sub_14047b340(void* run, std::uint32_t a2);
void sub_1404796f0(void* p, std::uint32_t a2);
std::uint64_t sub_1405c0d60(const char* fmt, ...);              // failure log
void sub_14056df90(void* p);
void sub_1405ec030(void* entity, RawString* fn, void* args, RawString* key);  // entity function call
void* sub_140aec260(void* node);                                // _Rb_tree_increment
void sub_14056f540(void* f);                                    // ~BuildWidget lambda#3
void sub_14056f710(void* f);                                    // ~BuildWidget lambda#6
void sub_14056f5d0(void* f);                                    // ~BuildWidget lambda#4
}

namespace gt::lua_bridge {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;

template <class T>
inline T& F(void* base, std::size_t off) { return GB_FIELD(T, base, off); }

using ManagerFn = void (*)(void* dst, void* src, int op);

// shared_ptr control block: use count +8, weak count +0xc.
inline void UseAddRef(void* ctrl) {
    if (__atomic_fetch_add(&F<std::int32_t>(ctrl, 0x8), 1, __ATOMIC_ACQ_REL) == 0x7fffffff)
        __builtin_trap();  // ud2
}
inline void WeakAddRef(void* ctrl) {
    if (__atomic_add_fetch(&F<std::int32_t>(ctrl, 0xc), 1, __ATOMIC_ACQ_REL) == 0)
        __builtin_trap();  // ud2
}

inline void Copy16(void* dst, const void* src) { std::memcpy(dst, src, 16); }

inline void SetTypeInfo(void** out, const void* ti) {
    out[0] = const_cast<void*>(ti);
    F<u16>(out, 8) = 0;
}

// Variant::GetVector2 as inlined (type 3, value at +0x10).
inline void VarVec2(void* var, float* x, float* y) {
    if (F<u32>(var, 0) == 0) {
        void* holder = F<void*>(var, 0x40);
        F<u32>(var, 0) = 3;
        F<u64>(var, 0x10) = 0;
        if (holder == nullptr) {
            *x = 0.0f;
            *y = 0.0f;
            return;
        }
        sub_140088ca0(F<void*>(holder, 8), var);
    }
    *x = F<float>(var, 0x10);
    *y = F<float>(var, 0x14);
}

inline void DisposeInline(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, F<u64>(s->buf, 0) + 1);
}

struct StrGuard {
    RawString* s;
    bool armed;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct ByteRestore {
    u8* p;
    u8 v;
    bool armed;
    ~ByteRestore() {
        if (armed) *p = v;
    }
};

struct RunsGuard {
    void* arr;
    bool armed;
    ~RunsGuard() {
        if (armed) sub_140b7f4d6(arr);
    }
};

// std::function member destroy (as emitted in the clone landing pads).
inline void FunctionDestroy(void* fn) {
    ManagerFn m = F<ManagerFn>(fn, 0x10);
    if (m != nullptr) m(fn, fn, 3);
}

}  // namespace

// 0x140575b90: manager of BuildWidget lambda(VariantList*)#1 (heap, 0x30 bytes:
// +0 qword, +8 std::function, +0x28 byte).
void BuildWidgetLambda1_Manager(void** in, void** out, int op) {
    const void* ti = GB_GP(const void, 0x140c83970);
    if (op == 4) {
        SetTypeInfo(out, ti);
        return;
    }
    if (op == 0) {
        char* src = static_cast<char*>(*in);
        char* f = static_cast<char*>(sub_140af2030(0x30));
        F<u64>(f, 0x18) = 0;
        F<u64>(f, 0x20) = 0;
        F<u64>(f, 0) = F<u64>(src, 0);
        ManagerFn m = F<ManagerFn>(src, 0x18);
        std::memset(f + 8, 0, 16);
        if (m != nullptr) {
            struct Pad {
                char* f;
                bool armed;
                ~Pad() {
                    if (armed) {
                        FunctionDestroy(f + 8);
                        sub_140af1ff0(f, 0x30);
                    }
                }
            } pad{f, true};
            m(f + 8, src + 8, 2);
            pad.armed = false;
            Copy16(f + 0x18, src + 0x18);
        }
        u8 b = F<u8>(src, 0x28);
        *out = f;
        F<u8>(f, 0x28) = b;
        return;
    }
    if (op == 1) {
        *out = *in;
        *in = nullptr;
        return;
    }
    if (op == 2) {
        char* f = static_cast<char*>(*out);
        if (f != nullptr) {
            ManagerFn m = F<ManagerFn>(f, 0x18);
            if (m != nullptr) m(f + 8, f + 8, 3);
            sub_140af1ff0(f, 0x30);
        }
        *out = nullptr;
        return;
    }
    if (op == 3) {
        if (sub_140a847f0(*out, ti)) {
            *out = *in;
            return;
        }
        *out = nullptr;
        return;
    }
    SetTypeInfo(out, ti);
}

// 0x140575d30: manager of BuildWidget lambda(VariantList*)#2 (stored locally,
// 16 trivially copyable bytes).
void BuildWidgetLambda2_Manager(void* in, void** out, unsigned op) {
    const void* ti = GB_GP(const void, 0x140c83960);
    if (op == 4) {
        SetTypeInfo(out, ti);
        return;
    }
    if (op <= 1) {
        Copy16(out, in);
        return;
    }
    if (op == 2) return;
    if (op == 3) {
        bool eq = sub_140a847f0(*out, ti);
        *out = eq ? in : nullptr;
        return;
    }
    SetTypeInfo(out, ti);
}

// 0x140575db0: manager of ReconcilePatch(Entity*)::{lambda(Entity*)#1}
// (stored locally: pointer + weak_ptr control block).
void ReconcilePatchLambda1_Manager(void* in, void** out, unsigned op) {
    const void* ti = GB_GP(const void, 0x140c83910);
    if (op == 4) {
        SetTypeInfo(out, ti);
        return;
    }
    if (op <= 1) {
        Copy16(out, in);
        void* c = F<void*>(out, 8);
        if (c != nullptr) WeakAddRef(c);
        if (op == 1) {
            void* sc = F<void*>(in, 8);
            if (sc != nullptr) sub_14008c2e0(sc);
        }
        return;
    }
    if (op == 2) {
        void* c = F<void*>(out, 8);
        if (c != nullptr && __atomic_sub_fetch(&F<std::int32_t>(c, 0xc), 1, __ATOMIC_ACQ_REL) == 0)
            GB_VCALL(void(void*), c, 0x18)(c);  // _M_destroy
        return;
    }
    if (op == 3) {
        bool eq = sub_140a847f0(*out, ti);
        *out = eq ? in : nullptr;
        return;
    }
    SetTypeInfo(out, ti);
}

// 0x140575e90: Lua HUD portrait OnRender lambda. Capture: +0 entity,
// +8 std::function<void(rect*)>, +0x28 "error already logged" flag.
void LuaHudPortraitRender(void** self, void* var) {
    if (var == nullptr) return;
    char* cap = static_cast<char*>(*self);
    alignas(16) float rect[4];
    sub_1405faaa0(rect, F<void*>(cap, 0));
    float vx, vy;
    VarVec2(var, &vx, &vy);
    float y = vy + rect[1];
    float x = vx + rect[0];
    float size[2];
    sub_1405fa930(size, F<void*>(cap, 0));
    rect[0] = x;
    rect[1] = y;
    rect[2] = size[0];
    rect[3] = size[1];
    if (F<void*>(cap, 0x18) != nullptr) {
        try {
            F<void (*)(void*, float*)>(cap, 0x20)(cap + 8, rect);
        } catch (const std::exception& e) {
            if (F<u8>(cap, 0x28) == 0)
                sub_1405c0d60(GB_GP(const char, 0x140c82e00), e.what());  // "Lua HUD portrait: %s"
            F<u8>(cap, 0x28) = 1;
            return;
        }
        F<u8>(cap, 0x28) = 0;
        return;
    }
    try {
        sub_140b99cb0();
    } catch (const std::exception& e) {
        if (F<u8>(cap, 0x28) == 0)
            sub_1405c0d60(GB_GP(const char, 0x140c82e00), e.what());
        F<u8>(cap, 0x28) = 1;
    }
}

// 0x140575fb0: bouncing HUD element OnRender lambda. Capture: +0 entity,
// +8 animation state {+0 float to, +4 float from, +8 u32 start, +0xc u32 pulse
// start, +0x10 bool pulse}, +0x18 std::function<void(u32*, rect*, u32*)>,
// +0x38 / +0x3c u32 arguments.
void LuaHudBounceRender(void** self, void* var) {
    if (var == nullptr) return;
    char* cap = static_cast<char*>(*self);
    alignas(16) float rect[4];
    sub_1405faaa0(rect, F<void*>(cap, 0));
    float vx, vy;
    VarVec2(var, &vx, &vy);
    float y = vy + rect[1];  // xmm8
    float x = vx + rect[0];  // xmm9
    float size[2];
    sub_1405fa930(size, F<void*>(cap, 0));
    float h = size[1];  // xmm7
    float w = size[0];  // xmm6
    char* st = F<char*>(cap, 8);
    float base = (h < w ? h : w) * 0.72f;  // minss + mulss [0x140c83be0]
    void* app = sub_140008d50();
    u32 tick = F<u32>(app, 0x1cc);
    float from = F<float>(st, 4);
    float tp = static_cast<float>(static_cast<i64>(static_cast<u32>(tick - F<u32>(st, 0xc)))) / 210.0f;
    tp = tp < 1.0f ? tp : 1.0f;  // minss
    float t = static_cast<float>(static_cast<i64>(static_cast<u32>(tick - F<u32>(st, 8)))) / 85.0f;
    bool tLess = 1.0f > t;
    float diff = F<float>(st, 0) - from;
    float s;
    if (tp < 1.0f) {
        float k = tLess ? t : 1.0f;
        float r = 1.0f - k;
        float v = from + diff * r * r;
        if (F<u8>(st, 0x10) != 0) {
            float b = sinf(tp * 3.14159274f) * 0.1f;
            s = b + v;
        } else {
            s = 0.0f + v;
        }
    } else {
        F<u8>(st, 0x10) = 0;
        float k = tLess ? t : 1.0f;
        float r = 1.0f - k;
        float v = from + diff * r * r;
        s = 0.0f + v;
    }
    u32 a2 = F<u32>(cap, 0x38);
    u32 a4 = F<u32>(cap, 0x3c);
    s = s * base;
    rect[0] = (w - s) * 0.5f + x;
    rect[1] = (h - s) * 0.5f + y;
    rect[2] = s;
    rect[3] = s;
    if (F<void*>(cap, 0x28) == nullptr) sub_140b99cb0();
    F<void (*)(void*, u32*, float*, u32*)>(cap, 0x30)(cap + 0x18, &a2, rect, &a4);
}

// 0x140576210: LuaText OnRender lambda. Capture: +0 entity, +8 bool (rich text
// layout instead of the plain shadowed text draw).
void LuaTextRender(void* self, void* var) {
    if (var == nullptr) return;
    char* ent = F<char*>(self, 0);
    u8 rich = F<u8>(self, 8);
    void* varDB = ent + 0x78;

    alignas(16) unsigned char frame[0x460];  // string temp / 5 text-run records (0xe0 each)
    RawString* str = reinterpret_cast<RawString*>(frame);
    str->p = str->buf;
    std::memcpy(str->buf, "LuaText", 8);
    str->n = 7;
    char* textVar;
    {
        StrGuard g{str, true};
        textVar = static_cast<char*>(sub_1405cfad0(varDB, str));
        g.armed = false;
    }
    DisposeInline(str);
    if (F<u64>(textVar, 0x28) == 0) return;
    void* text = textVar + 0x20;

    float pos[2];
    sub_1405faaa0(pos, ent);
    float vx, vy;
    VarVec2(var, &vx, &vy);
    float y = vy + pos[1];  // xmm7
    float x = vx + pos[0];  // xmm9

    if (rich != 0) {
        float size[2];
        sub_1405fa930(size, ent);
        if (F<u64>(textVar, 0x28) == 0) return;
        double hd = static_cast<double>(size[1]);
        double wd = static_cast<double>(size[0]);
        double sh = hd / 48.0;
        double sw = wd / 100.0;
        double s = sw < sh ? sw : sh;  // minsd
        if (0.0 >= s) return;
        double lh = 48.0 * s;
        alignas(16) double rect[4];
        rect[0] = static_cast<double>(x);
        rect[1] = (hd - lh) * 0.5 + static_cast<double>(y);
        rect[2] = wd;
        rect[3] = lh;
        sub_1408ecb10(frame, rect, s, 1.0, text);
        {
            RunsGuard g{frame, true};
            for (unsigned char* r = frame; r != frame + 0x460; r += 0xe0) {
                std::int32_t kind = F<std::int32_t>(r, 0);
                if (kind == 1)
                    sub_14047b340(r, 0);
                else if (kind == 3)
                    sub_1404796f0(r + 8, F<u32>(r, 0x80));
                else
                    sub_140478400(r, 0.0f, 0.025f);
            }
            g.armed = false;
        }
        unsigned char* r = frame + 0x460;
        do {
            r -= 0xe0;
            char* p = F<char*>(r, 0xc0);
            if (p != reinterpret_cast<char*>(r + 0xd0)) sub_140af1ff0(p, F<u64>(r, 0xd0) + 1);
            p = F<char*>(r, 0xa0);
            if (p != reinterpret_cast<char*>(r + 0xb0)) sub_140af1ff0(p, F<u64>(r, 0xb0) + 1);
        } while (r != frame);
        return;
    }

    u8 alloc;
    // "LuaTextOffset"
    sub_140075c40(str, GB_GP(const char, 0x140c82e15), &alloc);
    float ox, oy;
    {
        StrGuard g{str, true};
        void* v = sub_1405cfad0(varDB, str);
        if (F<u32>(v, 0) == 0) {
            F<u32>(v, 0) = 3;
            F<u64>(v, 0x10) = 0;
            void* holder = F<void*>(v, 0x40);
            if (holder == nullptr) {
                ox = 0.0f;
                oy = 0.0f;
            } else {
                sub_140088ca0(F<void*>(holder, 8), v);
                oy = F<float>(v, 0x14);
                ox = F<float>(v, 0x10);
            }
        } else {
            oy = F<float>(v, 0x14);
            ox = F<float>(v, 0x10);
        }
        g.armed = false;
    }
    DisposeInline(str);

    // "LuaTextScale"
    sub_140075c40(str, GB_GP(const char, 0x140c82e23), &alloc);
    float scale;
    {
        StrGuard g{str, true};
        void* v = sub_1405cfad0(varDB, str);
        if (F<u32>(v, 0) == 0) {
            void* holder = F<void*>(v, 0x40);
            F<u32>(v, 0) = 1;
            F<u32>(v, 0x10) = 0;
            if (holder == nullptr) {
                scale = 0.0f;
            } else {
                sub_140088ca0(F<void*>(holder, 8), v);
                scale = F<float>(v, 0x10);
            }
        } else {
            scale = F<float>(v, 0x10);
        }
        g.armed = false;
    }
    DisposeInline(str);

    char* app = static_cast<char*>(sub_140008d50());
    float ty = y + oy;
    void* font = sub_14062d9c0(app + 0x2c0);
    float tx = x + ox;
    char* app2 = static_cast<char*>(sub_140008d50());
    u8 saved = F<u8>(app2, 0x9f0);
    F<u8>(app2, 0x9f0) = 0;
    {
        ByteRestore br{reinterpret_cast<u8*>(app2 + 0x9f0), saved, true};
        sub_1405cbd50(font, 1.0f + tx, ty + 1.0f, text, scale, 0x96, 0, 0);
        // "LuaTextColor"
        sub_140075c40(str, GB_GP(const char, 0x140c82e30), &alloc);
        {
            StrGuard g{str, true};
            void* v = sub_1405cfad0(varDB, str);
            u32 color;
            if (F<u32>(v, 0) == 0) {
                void* holder = F<void*>(v, 0x40);
                F<u32>(v, 0) = 5;
                F<u32>(v, 0x10) = 0;
                if (holder == nullptr) {
                    color = 0;
                } else {
                    sub_140088ca0(F<void*>(holder, 8), v);
                    color = F<u32>(v, 0x10);
                }
            } else {
                color = F<u32>(v, 0x10);
            }
            sub_1405cae20(font, tx, ty, text, scale, color, 0, 0);
            g.armed = false;
        }
        DisposeInline(str);
        br.armed = false;
    }
    F<u8>(app2, 0x9f0) = saved;
}

// 0x1405767e0: lambda body forwarding its captured pointer.
void ForwardCaptured_1405767e0(void** self) { sub_14056df90(*self); }

// 0x1405767f0: copy constructor of BuildWidget lambda#3 capture
// (+0 16 bytes, +0x10 shared_ptr control, +0x18 std::function, +0x38 qword).
void BuildWidgetLambda3_Copy(char* dst, const char* src) {
    Copy16(dst, src);
    void* c = F<void*>(const_cast<char*>(src), 0x10);
    F<void*>(dst, 0x10) = c;
    if (c != nullptr) UseAddRef(c);
    ManagerFn m = F<ManagerFn>(const_cast<char*>(src), 0x28);
    F<u64>(dst, 0x28) = 0;
    F<u64>(dst, 0x30) = 0;
    std::memset(dst + 0x18, 0, 16);
    if (m != nullptr) {
        struct Pad {
            char* d;
            bool armed;
            ~Pad() {
                if (armed) {
                    FunctionDestroy(d + 0x18);
                    void* cc = F<void*>(d, 0x10);
                    if (cc != nullptr) sub_1400057b0(cc);
                }
            }
        } pad{dst, true};
        m(dst + 0x18, const_cast<char*>(src) + 0x18, 2);
        pad.armed = false;
        Copy16(dst + 0x28, src + 0x28);
    }
    F<u64>(dst, 0x38) = F<u64>(const_cast<char*>(src), 0x38);
}

// 0x1405768b0: copy constructor of BuildWidget lambda#6 capture
// (+0 weak_ptr, +0x10 24 bytes, +0x28 shared_ptr, +0x38 std::function).
void BuildWidgetLambda6_Copy(char* dst, const char* src) {
    char* s = const_cast<char*>(src);
    Copy16(dst, s);
    if (void* c = F<void*>(dst, 8)) WeakAddRef(c);
    Copy16(dst + 0x10, s + 0x10);
    F<u64>(dst, 0x20) = F<u64>(s, 0x20);
    Copy16(dst + 0x28, s + 0x28);
    if (void* c = F<void*>(dst, 0x30)) UseAddRef(c);
    ManagerFn m = F<ManagerFn>(s, 0x48);
    F<u64>(dst, 0x48) = 0;
    F<u64>(dst, 0x50) = 0;
    std::memset(dst + 0x38, 0, 16);
    if (m != nullptr) {
        struct Pad {
            char* d;
            bool armed;
            ~Pad() {
                if (armed) {
                    FunctionDestroy(d + 0x38);
                    if (void* c = F<void*>(d, 0x30)) sub_1400057b0(c);
                    if (void* c = F<void*>(d, 8)) sub_14008c2e0(c);
                }
            }
        } pad{dst, true};
        m(dst + 0x38, s + 0x38, 2);
        pad.armed = false;
        Copy16(dst + 0x48, s + 0x48);
    }
}

// 0x1405769a0: manager of `anonymous namespace'::UpdateLabel(...)::
// {lambda(VariantList*)#1} (stored locally: pointer + shared_ptr control block).
void UpdateLabelLambda1_Manager(void* in, void** out, unsigned op) {
    const void* ti = GB_GP(const void, 0x140c839a0);
    if (op == 4) {
        SetTypeInfo(out, ti);
        return;
    }
    if (op <= 1) {
        Copy16(out, in);
        void* c = F<void*>(out, 8);
        if (c != nullptr) UseAddRef(c);
        if (op != 1) return;
        void* sc = F<void*>(in, 8);
        if (sc == nullptr) return;
        sub_1400057b0(sc);
        return;
    }
    if (op == 2) {
        void* c = F<void*>(out, 8);
        if (c == nullptr) return;
        sub_1400057b0(c);
        return;
    }
    if (op == 3) {
        bool eq = sub_140a847f0(*out, ti);
        *out = eq ? in : nullptr;
        return;
    }
    SetTypeInfo(out, ti);
}

// 0x140576a80: manager of BuildWidget lambda(VariantList*)#3 (heap, 0x40 bytes).
void BuildWidgetLambda3_Manager(void** in, void** out, int op) {
    const void* ti = GB_GP(const void, 0x140c83950);
    if (op == 4) {
        SetTypeInfo(out, ti);
        return;
    }
    if (op == 0) {
        char* src = static_cast<char*>(*in);
        char* f = static_cast<char*>(sub_140af2030(0x40));
        Copy16(f, src);
        void* c = F<void*>(src, 0x10);
        F<void*>(f, 0x10) = c;
        if (c != nullptr) UseAddRef(c);
        ManagerFn m = F<ManagerFn>(src, 0x28);
        F<u64>(f, 0x28) = 0;
        F<u64>(f, 0x30) = 0;
        std::memset(f + 0x18, 0, 16);
        if (m != nullptr) {
            struct Pad {
                char* f;
                bool armed;
                ~Pad() {
                    if (armed) {
                        FunctionDestroy(f + 0x18);
                        if (void* cc = F<void*>(f, 0x10)) sub_1400057b0(cc);
                        sub_140af1ff0(f, 0x40);
                    }
                }
            } pad{f, true};
            m(f + 0x18, src + 0x18, 2);
            pad.armed = false;
            Copy16(f + 0x28, src + 0x28);
        }
        u64 q = F<u64>(src, 0x38);
        *out = f;
        F<u64>(f, 0x38) = q;
        return;
    }
    if (op == 1) {
        *out = *in;
        *in = nullptr;
        return;
    }
    if (op == 2) {
        void* f = *out;
        if (f != nullptr) {
            sub_14056f540(f);
            sub_140af1ff0(f, 0x40);
        }
        *out = nullptr;
        return;
    }
    if (op == 3) {
        if (sub_140a847f0(*out, ti)) {
            *out = *in;
            return;
        }
        *out = nullptr;
        return;
    }
    SetTypeInfo(out, ti);
}

// 0x140576c30: manager of BuildWidget lambda(VariantList*)#6 (heap, 0x58 bytes).
void BuildWidgetLambda6_Manager(void** in, void** out, int op) {
    const void* ti = GB_GP(const void, 0x140c83920);
    if (op == 4) {
        SetTypeInfo(out, ti);
        return;
    }
    if (op == 0) {
        char* src = static_cast<char*>(*in);
        char* f = static_cast<char*>(sub_140af2030(0x58));
        Copy16(f, src);
        if (void* c = F<void*>(f, 8)) WeakAddRef(c);
        Copy16(f + 0x10, src + 0x10);
        F<u64>(f, 0x20) = F<u64>(src, 0x20);
        Copy16(f + 0x28, src + 0x28);
        if (void* c = F<void*>(f, 0x30)) UseAddRef(c);
        ManagerFn m = F<ManagerFn>(src, 0x48);
        F<u64>(f, 0x48) = 0;
        F<u64>(f, 0x50) = 0;
        std::memset(f + 0x38, 0, 16);
        if (m != nullptr) {
            struct Pad {
                char* f;
                bool armed;
                ~Pad() {
                    if (armed) {
                        FunctionDestroy(f + 0x38);
                        if (void* c = F<void*>(f, 0x30)) sub_1400057b0(c);
                        if (void* c = F<void*>(f, 8)) sub_14008c2e0(c);
                        sub_140af1ff0(f, 0x58);
                    }
                }
            } pad{f, true};
            m(f + 0x38, src + 0x38, 2);
            pad.armed = false;
            Copy16(f + 0x48, src + 0x48);
        }
        *out = f;
        return;
    }
    if (op == 1) {
        *out = *in;
        *in = nullptr;
        return;
    }
    if (op == 2) {
        void* f = *out;
        if (f != nullptr) {
            sub_14056f710(f);
            sub_140af1ff0(f, 0x58);
        }
        *out = nullptr;
        return;
    }
    if (op == 3) {
        if (sub_140a847f0(*out, ti)) {
            *out = *in;
            return;
        }
        *out = nullptr;
        return;
    }
    SetTypeInfo(out, ti);
}

// 0x140576e20: is the captured widget's entity the focused one.
bool WidgetHasFocus(void** self) {
    char* o = static_cast<char*>(*self);
    u8 en = F<u8>(o, 0xc0);
    if (en == 0) return false;
    void* e = F<void*>(o, 0xb8);
    if (e == nullptr) return false;
    return F<void*>(F<char*>(o, 0x90), 0x30) == e;
}

// 0x140576e50: forward input to the focused widget entity ("OnInput" with key
// "pos2d"), then refresh the twelve per-slot hover flags at widget+0xc1.
void WidgetForwardInput(void** self, void* args) {
    if (args == nullptr) return;
    char* o = static_cast<char*>(*self);
    if (F<u8>(o, 0xc0) == 0) return;
    void* e = F<void*>(o, 0xb8);
    if (e == nullptr) return;
    char* surf = F<char*>(o, 0x90);
    if (F<void*>(surf, 0x30) != e) return;
    if (F<u8>(surf, 0xb0) == 0) return;

    RawString key, fn;
    u8 a1, a2;
    sub_140075c40(&key, GB_GP(const char, 0x140c82e3d), &a1);  // "pos2d"
    {
        StrGuard gk{&key, true};
        sub_140075c40(&fn, GB_GP(const char, 0x140c82e43), &a2);  // "OnInput"
        StrGuard gf{&fn, true};
        sub_1405ec030(e, &fn, args, &key);
        gf.armed = false;
        gk.armed = false;
    }
    sub_140acf650(&fn);
    sub_140acf650(&key);

    char* w = static_cast<char*>(*self);
    u8* flag = reinterpret_cast<u8*>(w + 0xc1);
    for (u64 off = 0; off != 0x1e0; off += 0x28, ++flag) {
        char* app = static_cast<char*>(sub_140008d50());
        char* slot = F<char*>(app, 0x9b8) + off;
        if (F<u8>(slot, 2) == 0) {
            *flag = 0;
            continue;
        }
        if (F<u8>(w, 0xc0) == 0) continue;
        void* id = F<void*>(slot, 0x18);
        if (id == nullptr) continue;
        char* tree = F<char*>(w, 0x90);
        char* node = F<char*>(tree, 0xd0);
        char* header = tree + 0xc0;
        if (node == header) continue;
        for (;;) {
            if (id == F<void*>(node, 0x28)) {
                *flag = 1;
                break;
            }
            node = static_cast<char*>(sub_140aec260(node));
            if (header == node) break;
        }
    }
}

// 0x140576fc0: _Rb_tree::_M_erase (node size 0x38, trivially destructible
// value); the original unrolls the recursion eight levels deep.
void TreeErase38(char* x) {
    while (x != nullptr) {
        TreeErase38(F<char*>(x, 0x18));
        char* y = F<char*>(x, 0x10);
        sub_140af1ff0(x, 0x38);
        x = y;
    }
}

// 0x140577170: total element count of the widget's containers.
u64 WidgetCount(void** self) {
    char* o = static_cast<char*>(*self);
    u64 r = F<u64>(F<char*>(o, 0x80), 0xe0) + F<u64>(F<char*>(o, 0x70), 0xe0);
    r += F<u64>(F<char*>(o, 0x90), 0xe0);
    return r + (F<u64>(F<char*>(o, 0xa0), 0) != 0 ? 1 : 0);
}

// 0x1405790d0: manager of BuildWidget lambda(VariantList*)#4 (heap, 0x58 bytes:
// +0 weak_ptr, +0x10 std::string, +0x30 24 bytes, +0x48 shared_ptr).
void BuildWidgetLambda4_Manager(void** in, void** out, int op) {
    const void* ti = GB_GP(const void, 0x140c83940);
    if (op == 4) {
        SetTypeInfo(out, ti);
        return;
    }
    if (op == 0) {
        char* src = static_cast<char*>(*in);
        char* f = static_cast<char*>(sub_140af2030(0x58));
        Copy16(f, src);
        if (void* c = F<void*>(f, 8)) WeakAddRef(c);
        F<char*>(f, 0x10) = f + 0x20;
        {
            struct Pad {
                char* f;
                bool armed;
                ~Pad() {
                    if (armed) {
                        if (void* c = F<void*>(f, 8)) sub_14008c2e0(c);
                        sub_140af1ff0(f, 0x58);
                    }
                }
            } pad{f, true};
            sub_1400883a0(f + 0x10, F<const char*>(src, 0x10), F<u64>(src, 0x18));
            pad.armed = false;
        }
        Copy16(f + 0x30, src + 0x30);
        F<u64>(f, 0x40) = F<u64>(src, 0x40);
        Copy16(f + 0x48, src + 0x48);
        if (void* c = F<void*>(f, 0x50)) UseAddRef(c);
        *out = f;
        return;
    }
    if (op == 1) {
        *out = *in;
        *in = nullptr;
        return;
    }
    if (op == 2) {
        void* f = *out;
        if (f != nullptr) {
            sub_14056f5d0(f);
            sub_140af1ff0(f, 0x58);
        }
        *out = nullptr;
        return;
    }
    if (op == 3) {
        if (sub_140a847f0(*out, ti)) {
            *out = *in;
            return;
        }
        *out = nullptr;
        return;
    }
    SetTypeInfo(out, ti);
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140575b90, gt::lua_bridge::BuildWidgetLambda1_Manager)
GB_HOOK(0x140575d30, gt::lua_bridge::BuildWidgetLambda2_Manager)
GB_HOOK(0x140575db0, gt::lua_bridge::ReconcilePatchLambda1_Manager)
GB_HOOK(0x140575e90, gt::lua_bridge::LuaHudPortraitRender)
GB_HOOK(0x140575fb0, gt::lua_bridge::LuaHudBounceRender)
GB_HOOK(0x140576210, gt::lua_bridge::LuaTextRender)
GB_HOOK(0x1405767e0, gt::lua_bridge::ForwardCaptured_1405767e0)
GB_HOOK(0x1405767f0, gt::lua_bridge::BuildWidgetLambda3_Copy)
GB_HOOK(0x1405768b0, gt::lua_bridge::BuildWidgetLambda6_Copy)
GB_HOOK(0x1405769a0, gt::lua_bridge::UpdateLabelLambda1_Manager)
GB_HOOK(0x140576a80, gt::lua_bridge::BuildWidgetLambda3_Manager)
GB_HOOK(0x140576c30, gt::lua_bridge::BuildWidgetLambda6_Manager)
GB_HOOK(0x140576e20, gt::lua_bridge::WidgetHasFocus)
GB_HOOK(0x140576e50, gt::lua_bridge::WidgetForwardInput)
GB_HOOK(0x140576fc0, gt::lua_bridge::TreeErase38)
GB_HOOK(0x140577170, gt::lua_bridge::WidgetCount)
GB_HOOK(0x1405790d0, gt::lua_bridge::BuildWidgetLambda4_Manager)
