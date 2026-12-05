// Batch gt-0192 (0x1402899c0..0x14029412b): GUI components (pause menu /
// dialog / text box helpers), a libstdc++ deque<48-byte> helper, text-box
// entity teardown, scissor render components and Lua-name checks.
// Translated from text/chunks/1402899c0.asm with the Hex-Rays output
// (ida-full/chunks/1402899c0.c) as a hint.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
__declspec(dllimport) void __stdcall glScissor(int x, int y, int w, int h);
__declspec(dllimport) void __stdcall glEnable(unsigned int cap);
__declspec(dllimport) void __stdcall glDisable(unsigned int cap);
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                               // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                       // operator delete(void*, size_t)
[[noreturn]] void sub_140b99a30(const char* what);                     // std::__throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                 // std::__throw_out_of_range_fmt
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old); // string::_M_create
void sub_140acf650(void* str);                                         // string::_M_dispose
void sub_140ae6750(void* node);                                        // _List_node_base::_M_unhook
int sub_1409e1468(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");  // memcmp (CRT import thunk)
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");  // memcpy (CRT import thunk)

// boost / shared_ptr helpers
void sub_140006e40(void* p);
void sub_140001a90(void* counted);  // boost sp_counted_base::release
void sub_140077ce0(void* counted);  // std _Sp_counted_base::_M_release_last_use_cold
void sub_1400014a0();               // boost sp_counted_base::destroy (default)

// engine / app
void* sub_140008d50();                                     // app singleton
std::uint8_t* sub_1405cfad0(void* var_db, void* name);     // VariantDB::GetVar
void sub_140088ca0(void* signal_impl, void* variant);      // Variant onChanged signal
void* sub_1405e98f0(void* entity, void* name);             // Entity::GetComponentByName
void sub_1405f0550(void* entity);                          // Entity::~Entity
void sub_1405f1340(void* entity);
void sub_1405f3ae0(void* entity, int a, int b, int c, int d);
std::uint32_t sub_1400eeb70();
std::uint64_t sub_140780b00(void* str);
void sub_1402bc640();
void* sub_1405faf30(void* out_vec2, void* entity, const void* offset);
void* sub_1405fa930(void* out_vec2, void* entity);
void* sub_1405faaa0(void* out_vec2, void* entity);
std::uint64_t sub_1405fab70(void* entity, const void* vec2);
bool sub_1406bda60(void* obj, std::uint64_t arg);
void sub_1402896d0(void* deque, std::uint64_t nodes, bool at_front);  // deque::_M_reallocate_map
void sub_14009d720(void* p);
void sub_1400057b0(void* counted);  // std::_Sp_counted_base::_M_release (out of line)
void sub_14028bb80(void* ent, std::uint8_t flag, std::uint32_t val, void* cfg);
void sub_14028b470(void* ent);
void sub_1400888e0(void* body, void* gc_lock);   // connection_body::dec_slot_refcount / nolock disconnect
void sub_140001bd0(void* gc_lock);               // garbage_collecting_lock::~garbage_collecting_lock
void sub_140b6df20(void* auto_buffer);           // auto_buffer<shared_ptr<void>, 10>::~auto_buffer
void sub_1405e3160();  // takes no arguments (reads globals)
std::uint64_t sub_1405ece20(void* self);
void sub_1407c7e80(void* obj, int a, int b);
void sub_1402b9b50(void* vec);                           // vector<DialogRecord> dtor
void sub_1400072b0(void* list, void* a, void* b, void* c);  // VariantList(Variant, Variant, Variant)
void sub_1405c0d60(const char* fmt, ...);                 // self-test failure log
void* sub_14028d360(void* self, void* name, std::uint8_t a, std::uint8_t b);
std::uint8_t sub_14028ab60(void* self);
void* sub_14028ae00(void* out, void* self);
void* sub_14028aa20(void* out, void* self, void* name);
void sub_140ad3540(void* dst, void* src);                 // string move-assign
void sub_14028e3c0(void* self);
void sub_14028f100(void* list, void* a, void* b, void* c, void* d);
void sub_14008d190(void* signal_impl, void* params);     // FunctionObject signal call
std::uint64_t sub_140a3ad40(const void* str, char c, std::uint64_t pos);  // string::find(char, pos)
void sub_140ad2300(void* str, std::uint64_t pos, std::uint64_t n);       // string::_M_erase
void sub_140088440(void* str, const char* b, const char* e, int tag);     // string::_M_construct(b, e)
void sub_140190230(void* dst_count, void* src_count);    // __weak_count copy
void sub_14008c2e0(void* ctrl);                          // _Sp_counted_base::_M_weak_release
void sub_1400aaf90(void* src_function, void* dst_function);  // boost::function move
void sub_14008a020(void* conn_out, void* signal_impl, void* slot);  // signal::connect
void sub_140001ae0(void* counted);                       // boost sp_counted_base::weak_release
void sub_140003e80(void* slot);                          // slot dtor
void sub_140293140(void* ent, void* out);
void sub_1405db770(void* obj, float x, float y, std::int32_t col, std::int32_t row, std::uint32_t color, std::int32_t z, void* extra);
void sub_1405e09b0(void* obj, float x, float y, std::int32_t col, std::int32_t row, const float* scale, std::uint32_t color, std::int32_t a, void* b, std::int32_t c, std::int32_t d, std::uint64_t e, void* f);
void* sub_1405cf700(void* var_db, void* name, void* def);  // VariantDB::GetVarWithDefault
std::uint32_t sub_1405c4590(std::uint32_t color, std::uint32_t mod, float alpha);
const float* sub_140001db0(void* variant);               // Variant::GetVector2
void sub_14028c2d0(void* ent, void* cfg);
bool sub_140076850(const void* str, const char* s);       // string == const char*
void* sub_1405cf650(void* var_db, void* name);           // VariantDB::GetVarIfExists
void sub_14028c420(void* ent, void* theme, std::uint8_t with_rect);
void sub_140ae79c0(void* ios_base);                      // ios_base::ios_base()
void sub_140ae7a60(void* ios_base);                      // ios_base::~ios_base()
void sub_140ae89c0(void* ios, void* sb);                 // basic_ios::init
void sub_140ace190(void* loc);                           // locale::locale()
void sub_140ace280(void* loc);                           // locale::~locale()
void* sub_140aeb180(void* os, const char* s, std::int64_t n);  // __ostream_insert
void* sub_140a8c550(void* os, double v);                 // ostream::_M_insert<double>
void* sub_140a8b4b0(void* os, char c);                   // ostream::put
void sub_140ae3bf0(void* oss);                           // ~basic_ostringstream (D1)
void* sub_1405cff00(void* var_db, void* name);           // VariantDB::GetFunction
void sub_1400ab140(void* src_function, void* dst_function);  // boost::function move
void sub_140001b10(void* slot, void* tracked);
void sub_1400975d0(void* conn_out, void* signal_impl, std::int32_t* pos, void* slot);  // signal::connect
void sub_1400a9470(void* conn_out, void* signal_impl, void* lock, std::int32_t* group, void* slot);  // nolock_connect(group)
void sub_140088b80(void* gc_lock);                       // garbage_collecting_lock dtor (unlock)
void sub_1400040b0(void* slot);                          // slot dtor
void sub_140078310(void* vec);                           // tracked-objects vector dtor
void sub_140291160(void* self);
void sub_140291d10(void* self, void* pos_var);
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
std::uint64_t sub_140290670(void* anchor, void* popup);
void sub_1405ec2b0(void* entity, void* fn_name, void* params, void* arg_name);  // FunctionCall on entity
std::uint32_t sub_140290540(std::uint32_t rgba, float a);
void sub_1405c56b0(const float* rect, std::uint32_t color);
void sub_1405c5ae0(float x, float y, float w, float h, std::uint32_t color, float f);
void sub_1405e9bd0(void* entity, void* name);          // Entity::RemoveComponentByName
void sub_140627e00(void* variant, const void* str);     // Variant::Set(std::string)
void sub_1405eb320(void* comp);                         // EntityComponent::EntityComponent
void sub_1405ed160(void* comp);                         // EntityComponent::~EntityComponent
void* sub_1405e92c0(void* entity, void* comp);          // Entity::AddComponent
void sub_1400883a0(void* str, const char* p, std::uint64_t n);  // string::_M_construct
std::uint64_t sub_140a3ac60(const void* str, const char* s, std::uint64_t pos, std::uint64_t n);  // string::find
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s, std::uint64_t n2);  // _M_replace
void sub_140ad2440(void* dst, const void* src);       // string::_M_assign
void sub_140622750(void* variant);                    // Variant::~Variant
void sub_140075c40(void* out_str, const char* s, void* alloc);  // std::string(const char*)
std::int32_t sub_1405f3040(void* entity);
std::uint64_t sub_140305160(const char* fmt, ...);    // self-test logger
}

namespace gt::ui {
namespace {

using u8p = std::uint8_t*;

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// std::__cxx11::basic_string<char> layout.
struct Str {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(Str) == 0x20);

inline void DisposeInline(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Local SSO string built inline from a short literal; inline destructor.
struct LocalStr {
    Str s;
    LocalStr(const char* lit, std::uint64_t n) {
        s.p = s.buf;
        std::memcpy(s.buf, lit, n + 1);
        s.len = n;
    }
    ~LocalStr() { DisposeInline(&s); }
};

// Variant at v: type at +0, value at +0x10, onChanged signal at +0x40.
inline void VarSetU32(u8p v, std::uint32_t val) {
    u8p sig = F<u8p>(v, 0x40);
    F<std::int32_t>(v, 0) = 5;
    F<std::uint32_t>(v, 0x10) = val;
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
}
inline void VarSetFloat(u8p v, float val) {
    u8p sig = F<u8p>(v, 0x40);
    F<std::int32_t>(v, 0) = 1;
    F<float>(v, 0x10) = val;
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
}

// SSE minss/maxss semantics (first operand kept only when strictly less/greater).
inline float MinSS(float a, float b) { return a < b ? a : b; }
inline float MaxSS(float a, float b) { return a > b ? a : b; }

// boost::detail::sp_counted_base::weak_release() with destroy() devirtualized.
inline void BoostWeakRelease(u8p c) {
    if (__atomic_sub_fetch(&F<std::int32_t>(c, 0xc), 1, __ATOMIC_ACQ_REL) == 0) {
        auto destroy = GB_VCALL(void(void*), c, 0x18);
        if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0))
            GB_VCALL(void(void*), c, 0x8)(c);
        else
            destroy(c);
    }
}
// boost::detail::sp_counted_base::release() inline.
inline void BoostRelease(u8p c) {
    if (__atomic_sub_fetch(&F<std::int32_t>(c, 0x8), 1, __ATOMIC_ACQ_REL) == 0) {
        GB_VCALL(void(void*), c, 0x10)(c);
        BoostWeakRelease(c);
    }
}

// std::_Sp_counted_base<_S_atomic>::_M_release() inline (GCC 12+ form).
inline void StdSpRelease(u8p c) {
    if (F<std::uint64_t>(c, 8) == 0x100000001ull) {
        F<std::uint64_t>(c, 8) = 0;
        GB_VCALL(void(void*), c, 0x10)(c);
        GB_VCALL(void(void*), c, 0x18)(c);
    } else if (__atomic_sub_fetch(&F<std::int32_t>(c, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(c);
    }
}

inline std::int32_t* ScreenW() { return GB_G(std::int32_t*, 0x140d099a0); }  // -> 0x140dec2b8
inline std::int32_t* ScreenH() { return GB_G(std::int32_t*, 0x140d099b0); }  // -> 0x140dec2bc

}  // namespace

// 0x1402899c0: std::deque<T (48 bytes)>::_M_new_elements_at_back(size_t).
// layout: deque {map +0, map_size +8, start{cur,first,last,node} +0x10, finish +0x30}
void* DequeNewElementsAtBack(u8p d, std::uint64_t n) {
    u8p fnode = F<u8p>(d, 0x48);
    std::uint64_t sz = static_cast<std::uint64_t>(
        (static_cast<std::int64_t>(F<u8p>(d, 0x20) - F<u8p>(d, 0x10)) >> 4) * 0xaaaaaaaaaaaaaaabull +
        (static_cast<std::int64_t>(F<u8p>(d, 0x30) - F<u8p>(d, 0x38)) >> 4) * 0xaaaaaaaaaaaaaaabull +
        10 * ((static_cast<std::int64_t>(fnode - F<u8p>(d, 0x28)) >> 3) - 1 + (fnode == nullptr)));
    if (0x2aaaaaaaaaaaaaaull - sz < n) sub_140b99a30(GB_GP(const char, 0x140c145a0));
    std::uint64_t new_nodes = (n + 9) / 10;
    if (F<std::uint64_t>(d, 8) - static_cast<std::uint64_t>(static_cast<std::int64_t>(fnode - F<u8p>(d, 0)) >> 3) <
        new_nodes + 1) {
        sub_1402896d0(d, new_nodes, false);
        fnode = F<u8p>(d, 0x48);
    }
    std::uint64_t i = 1;
    void* last;
    try {
        for (;; ++i) {
            last = sub_140af2030(0x1e0);
            F<void*>(fnode, 8 * i) = last;
            if (new_nodes == i) break;
        }
    } catch (...) {
        for (std::uint64_t j = 1; j != i; ++j) sub_140af1ff0(F<void*>(F<u8p>(d, 0x48), 8 * j), 0x1e0);
        throw;
    }
    return last;
}

// 0x14028aa20: position of the first of five entities (+0x28..+0x50) whose
// name (entity +0x28) equals `name`; (-10000,-10000) when none matches.
void* FindNamedEntityPos(void* out, u8p self, const Str* name) {
    for (void** it = &F<void*>(self, 0x28); it != &F<void*>(self, 0x50); ++it) {
        u8p e = static_cast<u8p>(*it);
        if (e == nullptr) continue;
        Str tmp;
        std::uint64_t len = F<std::uint64_t>(e, 0x30);
        const char* src = F<const char*>(e, 0x28);
        tmp.p = tmp.buf;
        std::uint64_t cap = len;
        char* dst = tmp.buf;
        if (len > 0xf) {
            dst = sub_140ad2550(&tmp, &cap, 0);
            tmp.p = dst;
            tmp.cap = cap;
        }
        if (cap == 0)
            *dst = *src;
        else
            sub_1409e1470(dst, src, cap + 1);
        tmp.len = cap;
        if (name->len == cap && (cap == 0 || sub_1409e1468(tmp.p, name->p, cap) == 0)) {
            DisposeInline(&tmp);
            sub_1405faaa0(out, e);
            return out;
        }
        DisposeInline(&tmp);
    }
    F<std::uint64_t>(out, 0) = 0xc61c4000c61c4000ull;
    return out;
}

// 0x14028c2d0: apply the rect colour/settings to a RectRender entity.
void ApplyRectStyle(u8p ent, u8p cfg);

// 0x14028d0f0: delete the 0x1a0-byte object at +0x10.
void DeleteOwnedObject(u8p self) {
    u8p o = F<u8p>(self, 0x10);
    if (o == nullptr) return;
    sub_140006e40(o + 0x190);
    if (u8p c = F<u8p>(o, 0x198)) BoostWeakRelease(c);
    sub_140006e40(o + 0x180);
    if (u8p c = F<u8p>(o, 0x188)) BoostWeakRelease(c);
    for (u8p n = F<u8p>(o, 0x150); n != nullptr;) {
        sub_14009d720(F<void*>(n, 0x18));
        u8p next = F<u8p>(n, 0x10);
        sub_140af1ff0(n, 0x28);
        n = next;
    }
    if (auto m = F<void (*)(void*, void*, int)>(o, 0x130)) m(o + 0x120, o + 0x120, 3);
    if (auto m = F<void (*)(void*, void*, int)>(o, 0x110)) m(o + 0x100, o + 0x100, 3);
    sub_1405f0550(o);
    sub_140af1ff0(o, 0x1a0);
}

}  // namespace gt::ui

namespace gt::ui {

// 0x14028c2d0
void ApplyRectStyle(u8p ent, u8p cfg) {
    if (ent == nullptr) return;
    {
        LocalStr n("RectRender", 10);
        if (sub_1405e98f0(ent, &n.s) == nullptr) return;
    }
    if (F<std::uint8_t>(cfg, 0x50) != 0) {
        LocalStr n("color", 5);
        u8p v = sub_1405cfad0(ent + 0x78, &n.s);
        std::uint32_t c = __builtin_bswap32(F<std::uint32_t>(cfg, 0x5c));
        F<std::int32_t>(v, 0) = 5;
        F<std::uint32_t>(v, 0x10) = (c << 8) | (c >> 24);
        if (u8p sig = F<u8p>(v, 0x40)) sub_140088ca0(F<void*>(sig, 8), v);
    }
    sub_14028bb80(ent, F<std::uint8_t>(cfg, 0x51), F<std::uint32_t>(cfg, 0x60), cfg);
    sub_14028b470(ent);
}

// 0x14028d230: tear down the text-box entity and reset the edit state.
char* ResetTextBox(u8p self) {
    sub_140006e40(self + 0x80);
    u8p sp = F<u8p>(self, 0x10);
    if (sp != nullptr) {
        u8p e = F<u8p>(sp, 0);
        if (e != nullptr) {
            u8p parent = F<u8p>(e, 0xd0);
            if (parent != nullptr) {
                u8p head = parent + 0x48;
                for (u8p n = F<u8p>(parent, 0x48); n != head; n = F<u8p>(n, 0)) {
                    if (F<u8p>(n, 0x10) == e) {
                        F<std::uint64_t>(parent, 0x58) -= 1;
                        sub_140ae6750(n);
                        sub_140af1ff0(n, 0x18);
                        break;
                    }
                }
            }
            F<void*>(e, 0xd0) = nullptr;
            sub_1405f0550(e);
            sub_140af1ff0(e, 0xf8);
        }
    }
    u8p cnt = F<u8p>(self, 0x18);
    F<std::uint64_t>(self, 0x10) = 0;
    F<std::uint64_t>(self, 0x18) = 0;
    if (cnt != nullptr) BoostRelease(cnt);
    F<std::uint64_t>(self, 0x20) = 0;
    F<std::uint16_t>(self, 0x5c) = 0;
    F<std::uint64_t>(self, 0x48) = 0;
    F<std::uint64_t>(self, 0x28) = 0;
    F<std::uint64_t>(self, 0x30) = 0;
    F<std::uint64_t>(self, 0x38) = 0;
    F<std::uint64_t>(self, 0x40) = 0;
    char* r = F<char*>(self, 0x60);
    *r = 0;
    F<std::uint64_t>(self, 0x68) = 0;
    return r;
}

// 0x14028e3c0: clear the edit text and give focus to the text-box entity.
void ActivateTextBox(u8p self) {
    if (F<std::uint8_t>(self, 0x5d) != 0) return;
    void** sp = F<void**>(self, 0x10);
    if (sp == nullptr || *sp == nullptr) return;
    *F<char*>(self, 0x60) = 0;
    F<std::uint64_t>(self, 0x68) = 0;
    sp = F<void**>(self, 0x10);
    sub_1405f1340(sp != nullptr ? *sp : nullptr);
    u8p app = static_cast<u8p>(sub_140008d50());
    sp = F<void**>(self, 0x10);
    int flag = static_cast<std::uint8_t>(F<std::uint8_t>(app, 0x1e4) ^ 1);
    sub_1405f3ae0(sp != nullptr ? *sp : nullptr, 1, 499, 0, flag);
    if (F<std::uint8_t>(self, 0x5c) == 0) F<std::uint32_t>(self, 0x50) = sub_1400eeb70();
    F<std::uint8_t>(self, 0x5c) = 1;
}

// 0x140290f60: strings starting with "lua_" are handed to sub_140780b00.
std::uint64_t CheckLuaPrefixed(Str* s) {
    std::uint64_t n = s->len;
    if (n == 0) return 0;
    if (n > 4) n = 4;
    int r = sub_1409e1468(s->p, GB_GP(const char, 0x140c14e13), n);
    if ((static_cast<std::uint32_t>(n - 4) | static_cast<std::uint32_t>(r)) != 0) return 0;
    return sub_140780b00(s);
}

// 0x140290540: byte-reverse RGBA and scale the alpha byte by clamp(a, 0, 1).
std::uint32_t ScaleColorAlpha(std::uint32_t rgba, float a) {
    float f = 1.0f;
    std::uint32_t c = __builtin_bswap32(rgba) & 0xffffffu;
    float alpha = static_cast<float>(static_cast<std::int32_t>(rgba & 0xffu));
    c = (c << 8) | (c >> 24);
    if (1.0f > a) f = MaxSS(a, 0.0f);
    float r = alpha * f + 0.5f;
    return c + static_cast<std::uint32_t>(static_cast<std::int64_t>(r));
}

// 0x140290fc0: destructor of {string +0, vector<string> +0x20, vector<> +0x38}.
void DestroyStringListRecord(u8p self) {
    if (u8p p = F<u8p>(self, 0x38)) sub_140af1ff0(p, F<u8p>(self, 0x48) - p);
    Str* end = F<Str*>(self, 0x28);
    Str* it = F<Str*>(self, 0x20);
    if (end != it) {
        do {
            DisposeInline(it);
            ++it;
        } while (end != it);
        it = F<Str*>(self, 0x20);
    }
    if (it != nullptr) sub_140af1ff0(it, F<u8p>(self, 0x30) - reinterpret_cast<u8p>(it));
    DisposeInline(reinterpret_cast<Str*>(self));
}

// 0x140290590: set "alpha" of every entity of a vector<{T*, ?}> to item->alpha * a.
void SetEntitiesAlpha(void*** vec, float a) {
    void** it = vec[0];
    void** end = vec[1];
    for (; it != end; it += 2) {
        u8p item = static_cast<u8p>(it[0]);
        u8p e = F<u8p>(item, 0);
        if (e == nullptr) continue;
        LocalStr n("alpha", 5);
        u8p v = sub_1405cfad0(e + 0x78, &n.s);
        float f = F<float>(static_cast<u8p>(it[0]), 8);
        u8p sig = F<u8p>(v, 0x40);
        F<std::int32_t>(v, 0) = 1;
        F<float>(v, 0x10) = f * a;
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
    }
}

// 0x140290670: keep `popup` inside the screen next to `anchor`.
std::uint64_t PlacePopupNearEntity(void* anchor, void* popup) {
    float pos[2];
    float asz[2];
    float psz[2];
    float res[2];
    F<std::uint64_t>(asz, 0) = 0;
    sub_1405faf30(pos, anchor, asz);
    sub_1405fa930(asz, anchor);
    sub_1405fa930(psz, popup);
    float w = psz[0];
    float h = psz[1];
    float x = pos[0] + asz[0];
    x = x - 0.6666667f * w;
    float y = pos[1] - 0.375f * h;
    float ly = static_cast<float>(*ScreenH()) - h;
    ly = MinSS(ly, y);
    float lx = static_cast<float>(*ScreenW()) - w;
    lx = MinSS(lx, x);
    ly = MaxSS(ly, 0.0f);
    lx = MaxSS(lx, 0.0f);
    res[0] = lx - pos[0];
    res[1] = ly - pos[1];
    return sub_1405fab70(popup, res);
}

// 0x140291060: set FilterInput.mode = 2 on the entity.
void SetFilterInputMode2(void* ent) {
    if (ent == nullptr) return;
    sub_1402bc640();
    LocalStr comp("FilterInput", 11);
    u8p c = static_cast<u8p>(sub_1405e98f0(ent, &comp.s));
    LocalStr n("mode", 4);
    u8p v = sub_1405cfad0(c + 0x40, &n.s);
    u8p sig = F<u8p>(v, 0x40);
    F<std::int32_t>(v, 0) = 5;
    F<std::uint32_t>(v, 0x10) = 2;
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
}

// 0x1402939b0: lock the weak_ptr at +0, and if the target is alive and
// sub_1406bda60(target, +0x10) holds, invoke the std::function at +0xa0.
std::uint32_t InvokeIfTargetAlive(u8p self) {
    u8p cnt = F<u8p>(self, 8);
    if (cnt == nullptr) return false;
    std::int32_t* use = &F<std::int32_t>(cnt, 8);
    std::int32_t c = *use;
    for (;;) {
        if (c == 0) return false;
        if (__atomic_compare_exchange_n(use, &c, c + 1, false, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) break;
    }
    if (c == 0x7fffffff) __builtin_trap();
    bool r = false;
    if (*use != 0) {
        void* obj = F<void*>(self, 0);
        if (obj != nullptr) {
            try {
                r = sub_1406bda60(obj, F<std::uint64_t>(self, 0x10));
                if (r) {
                    if (F<void*>(self, 0xb0) != nullptr)
                        r = F<bool (*)(void*)>(self, 0xb8)(self + 0xa0);
                    else
                        r = false;
                }
            } catch (...) {
                sub_1400057b0(cnt);
                throw;
            }
        }
    }
    StdSpRelease(cnt);
    return r;
}

}  // namespace gt::ui

namespace gt::ui {
namespace {

// boost::signals2::detail::garbage_collecting_lock<connection_body_base>
// (auto_buffer<shared_ptr<void>, store_n_objects<10>> + unique_lock ref).
struct GcLock {
    std::uint8_t storage[160];
    std::uint64_t cap;
    u8p ptr;
    std::uint64_t size;
    void* mutex;
};
static_assert(offsetof(GcLock, cap) == 0xa0 && offsetof(GcLock, mutex) == 0xb8);

// boost weak_release() with the destroy() check through the .refptr slot.
inline void BoostWeakReleaseRef(u8p c) {
    if (__atomic_sub_fetch(&F<std::int32_t>(c, 0xc), 1, __ATOMIC_ACQ_REL) == 0) {
        auto destroy = GB_VCALL(void(void*), c, 0x18);
        if (reinterpret_cast<void*>(destroy) == GB_G(void*, 0x140d05610))
            GB_VCALL(void(void*), c, 0x8)(c);
        else
            destroy(c);
    }
}

// boost add_ref_lock (atomic_conditional_increment); true when the old count was non-zero.
inline bool BoostAddRefLock(u8p c) {
    std::int32_t* use = &F<std::int32_t>(c, 8);
    std::int32_t v = *use;
    for (;;) {
        if (v == 0) return false;
        if (__atomic_compare_exchange_n(use, &v, v + 1, false, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) break;
    }
    return v != 0;
}

// boost::signals2::connection::disconnect() inlined on the weak body at
// (px_off, pn_off).  inline_dtor selects the inlined lock destructor.
inline void DisconnectWeak(u8p self, std::uintptr_t px_off, std::uintptr_t pn_off, bool inline_dtor) {
    u8p cnt = F<u8p>(self, pn_off);
    if (cnt == nullptr || !BoostAddRefLock(cnt)) return;
    u8p body = F<u8p>(self, px_off);
    if (body == nullptr) {
        sub_140001a90(cnt);
        return;
    }
    GcLock g;
    g.mutex = body;
    g.ptr = g.storage;
    g.cap = 10;
    g.size = 0;
    try {
        GB_VCALL(void(void*), body, 0x18)(body);  // lock
    } catch (...) {
        if (g.ptr != nullptr) sub_140b6df20(&g);
        sub_140001a90(cnt);
        throw;
    }
    try {
        if (F<std::uint8_t>(body, 0x18) != 0) {
            F<std::uint8_t>(body, 0x18) = 0;
            sub_1400888e0(body, &g);
        }
    } catch (...) {
        sub_140001bd0(&g);
        sub_140001a90(cnt);
        throw;
    }
    if (!inline_dtor) {
        sub_140001bd0(&g);
        sub_140001a90(cnt);
        return;
    }
    GB_VCALL(void(void*), g.mutex, 0x20)(g.mutex);  // unlock
    if (g.ptr != nullptr) {
        if (g.size != 0) {
            u8p lo = g.ptr - 16;
            for (u8p e = g.ptr + 16 * (g.size - 1); lo < e; e -= 16) {
                u8p c = F<u8p>(e, 8);
                if (c != nullptr && __atomic_sub_fetch(&F<std::int32_t>(c, 8), 1, __ATOMIC_ACQ_REL) == 0) {
                    GB_VCALL(void(void*), c, 0x10)(c);
                    BoostWeakReleaseRef(c);
                }
            }
        }
        if (g.cap > 10) sub_140af1ff0(g.ptr, g.cap << 4);
    }
    sub_140001a90(cnt);
}

}  // namespace

// 0x14028cef0: destructor of the large dialog state object.
void DestroyDialogState(u8p self) {
    if (u8p c = F<u8p>(self, 0x28c8)) StdSpRelease(c);
    DisposeInline(&F<Str>(self, 0x28a0));
    for (u8p s = self + 0x2880; s != self + 0x2800; s -= 0x20) DisposeInline(reinterpret_cast<Str*>(s));
    if (void* p = F<void*>(self, 0x15c0)) sub_140af1ff0(p, 0xc0);
    if (auto m = F<void (*)(void*, void*, int)>(self, 0x15b0)) m(self + 0x15a0, self + 0x15a0, 3);
    if (u8p o = F<u8p>(self, 0x1598)) {
        auto dtor = GB_VCALL(void(void*), o, 0x8);
        if (reinterpret_cast<void*>(dtor) == reinterpret_cast<void*>(GB_GP(char, 0x1407c73b0))) {
            F<char*>(o, 0) = GB_G(char*, 0x140d08070) + 0x10;
            sub_1407c7e80(o, 0, 0x51c130);
            DisposeInline(&F<Str>(o, 0x248));
            sub_140af1ff0(o, 0x268);
        } else {
            dtor(o);
        }
    }
    if (auto m = F<void (*)(void*, void*, int)>(self, 0x1580)) m(self + 0x1570, self + 0x1570, 3);
    if (auto m = F<void (*)(void*, void*, int)>(self, 0x1560)) m(self + 0x1550, self + 0x1550, 3);
    if (auto m = F<void (*)(void*, void*, int)>(self, 0x1540)) m(self + 0x1530, self + 0x1530, 3);
    if (auto m = F<void (*)(void*, void*, int)>(self, 0x1520)) m(self + 0x1510, self + 0x1510, 3);
}

// 0x140290030: scissor component render/teardown step.
std::uint64_t ScissorComponentFinish(u8p self, void* arg) {
    if (F<std::uint8_t>(self, 0xc9) != 0) {
        sub_1405e3160();
        glScissor(F<std::int32_t>(self, 0xb8), F<std::int32_t>(self, 0xbc), F<std::int32_t>(self, 0xc0),
                  F<std::int32_t>(self, 0xc4));
        if (F<std::uint8_t>(self, 0xc8) != 0)
            glEnable(0xc11);
        else
            glDisable(0xc11);
        F<std::uint8_t>(self, 0xc9) = 0;
    }
    DisconnectWeak(self, 0xa8, 0xb0, true);
    F<std::int32_t>(F<u8p>(self, 0x38), 0xdc) -= 1;
    return sub_1405ece20(self);
}

// 0x140290280: disconnect the two signal connections, then sub_1405ece20.
std::uint64_t DisconnectTwoSignals(u8p self) {
    DisconnectWeak(self, 0xa8, 0xb0, true);
    DisconnectWeak(self, 0xb8, 0xc0, false);
    return sub_1405ece20(self);
}

}  // namespace gt::ui

namespace gt::ui {
namespace {

// vector<std::string> {begin +0, end +8, cap +0x10} destructor (inlined form).
inline void DestroyStrVec(u8p v) {
    Str* end = F<Str*>(v, 8);
    Str* it = F<Str*>(v, 0);
    if (end != it) {
        do {
            DisposeInline(it);
            ++it;
        } while (end != it);
        it = F<Str*>(v, 0);
    }
    if (it != nullptr) sub_140af1ff0(it, F<u8p>(v, 0x10) - reinterpret_cast<u8p>(it));
}

}  // namespace

// 0x140293750: destructor of a record of string vectors.
void DestroyStringTables(u8p self) {
    {
        u8p end = F<u8p>(self, 0xa8);
        u8p it = F<u8p>(self, 0xa0);
        if (end != it) {
            do {
                DisposeInline(reinterpret_cast<Str*>(it));
                it += 0x28;
            } while (end != it);
            it = F<u8p>(self, 0xa0);
        }
        if (it != nullptr) sub_140af1ff0(it, F<u8p>(self, 0xb0) - it);
    }
    DestroyStrVec(self + 0x70);
    DisposeInline(&F<Str>(self, 0x50));
    DisposeInline(&F<Str>(self, 0x30));
    {
        u8p end = F<u8p>(self, 0x20);
        u8p it = F<u8p>(self, 0x18);
        if (end != it) {
            do {
                if (u8p p = F<u8p>(it, 0x38)) sub_140af1ff0(p, F<u8p>(it, 0x48) - p);
                DestroyStrVec(it + 0x20);
                DisposeInline(reinterpret_cast<Str*>(it));
                it += 0x58;
            } while (end != it);
            it = F<u8p>(self, 0x18);
        }
        if (it != nullptr) sub_140af1ff0(it, F<u8p>(self, 0x28) - it);
    }
    {
        u8p end = F<u8p>(self, 8);
        u8p it = F<u8p>(self, 0);
        if (end != it) {
            do {
                DestroyStrVec(it + 0x20);
                DisposeInline(reinterpret_cast<Str*>(it));
                it += 0x40;
            } while (end != it);
            it = F<u8p>(self, 0);
        }
        if (it != nullptr) sub_140af1ff0(it, F<u8p>(self, 0x10) - it);
    }
}

// 0x14028f100: construct eight 0x48-byte Variants and copy the first four.
void ConstructVariantBlock(u8p self, u8p a, u8p b, u8p c, u8p d) {
    for (int i = 0; i < 8; ++i) {
        u8p v = self + 0x48 * i;
        F<u8p>(v, 0x20) = v + 0x30;
        F<std::uint8_t>(v, 0x30) = 0;
        F<std::uint64_t>(v, 0x28) = 0;
        F<std::int32_t>(v, 0) = 0;
        F<std::uint64_t>(v, 0x40) = 0;
    }
    u8p src[4] = {a, b, c, d};
    try {
        for (int i = 0; i < 4; ++i) {
            u8p v = self + 0x48 * i;
            u8p s = src[i];
            F<std::int32_t>(v, 0) = F<std::int32_t>(s, 0);
            F<std::uint64_t>(v, 8) = F<std::uint64_t>(s, 8);
            std::memcpy(v + 0x10, s + 0x10, 16);
            sub_140ad2440(v + 0x20, s + 0x20);
            if (u8p sig = F<u8p>(v, 0x40)) sub_140088ca0(F<void*>(sig, 8), v);
        }
    } catch (...) {
        for (u8p v = self + 0x1f8;; v -= 0x48) {
            sub_140622750(v);
            if (v == self) break;
        }
        throw;
    }
}

// 0x14028cc60: return `in` (moved) with every "<CR>" replaced by "\n".
Str* ReplaceCRTags(Str* out, Str* in) {
    Str tmp;
    std::uint64_t len = in->len;
    tmp.p = tmp.buf;
    if (in->p == in->buf) {
        std::uint32_t n = static_cast<std::uint32_t>(len + 1) & 0x3f;
        for (std::uint32_t i = 0; i < n; ++i) tmp.buf[i] = in->buf[i];
    } else {
        tmp.p = in->p;
        tmp.cap = in->cap;
    }
    tmp.len = len;
    in->p = in->buf;
    in->buf[0] = 0;
    in->len = 0;
    std::uint64_t pos = 0;
    try {
        for (;;) {
            std::uint64_t r = sub_140a3ac60(&tmp, GB_GP(const char, 0x140c14799), pos, 4);
            if (r == ~std::uint64_t{0}) break;
            std::uint64_t sz = tmp.len;
            std::uint64_t n = sz - r;
            if (n > 4) n = 4;
            if (sz < r) sub_140b99ad0(GB_GP(const char, 0x140c14760), GB_GP(const char, 0x140c14745), r, sz);
            sub_140acf670(&tmp, r, n, GB_GP(const char, 0x140c14797), 1);
            pos = r + 1;
        }
    } catch (...) {
        sub_140acf650(&tmp);
        throw;
    }
    std::uint64_t sz = tmp.len;
    out->p = out->buf;
    if (tmp.p == tmp.buf) {
        std::memcpy(out->buf, tmp.buf, static_cast<std::uint32_t>(sz + 1));
    } else {
        out->p = tmp.p;
        out->cap = tmp.cap;
    }
    out->len = sz;
    return out;
}

// 0x14028ab60: self-test check of the pause-menu layout (five buttons).
std::uint32_t CheckPauseLayout(u8p self) {
    void** sp = F<void**>(self, 0x10);
    if (sp == nullptr || *sp == nullptr) return 0;
    std::int32_t* pw = ScreenW();
    std::int32_t* ph = ScreenH();
    float sw = static_cast<float>(*pw);
    std::int32_t sh = *ph;
    float sz[2];
    sub_1405fa930(sz, *sp);
    bool ok = (sw == sz[0]) && (static_cast<float>(sh) == sz[1]);
    std::int64_t i = 0;
    const char* verdict;
    for (;;) {
        if (!ok) goto fail;
        {
            std::int32_t h = *ph;
            float half = static_cast<float>(*pw) * 0.5f;
            float p[2];
            sub_1405faaa0(p, F<void*>(self, 0x28 + 8 * i));
            if (!(half == p[0])) goto fail;
            float hf = static_cast<float>(h);
            float y = static_cast<float>(static_cast<std::int32_t>(50.0f * hf)) / 320.0f;
            y = y * static_cast<float>(static_cast<std::int32_t>(i));
            float y2 = static_cast<float>(static_cast<std::int32_t>(hf * 130.0f)) / 768.0f;
            y = y + y2;
            if (!(y == p[1])) goto fail;
            if (sub_1405f3040(F<void*>(self, 0x28 + 8 * i)) != 1) goto fail;
            void* ent = F<void*>(self, 0x28 + 8 * i);
            char a1, a2;
            Str n1, n2;
            sub_140075c40(&n1, GB_GP(const char, 0x140c145c9), &a1);
            u8p comp;
            try {
                comp = static_cast<u8p>(sub_1405e98f0(ent, &n1));
                sub_140075c40(&n2, GB_GP(const char, 0x140c145d2), &a2);
            } catch (...) {
                sub_140acf650(&n1);
                throw;
            }
            try {
                u8p v = sub_1405cfad0(comp + 0x40, &n2);
                bool skip = false;
                if (F<std::int32_t>(v, 0) == 0) {
                    u8p sig = F<u8p>(v, 0x40);
                    F<std::int32_t>(v, 0) = 5;
                    F<std::uint32_t>(v, 0x10) = 0;
                    if (sig == nullptr) {
                        ok = false;
                        skip = true;
                    } else {
                        sub_140088ca0(F<void*>(sig, 8), v);
                    }
                }
                if (!skip) ok = F<std::int32_t>(v, 0x10) == 1;
            } catch (...) {
                sub_140acf650(&n2);
                sub_140acf650(&n1);
                throw;
            }
            sub_140acf650(&n2);
            DisposeInline(&n1);
        }
        if (++i == 5) break;
    }
    verdict = ok ? GB_GP(const char, 0x140c145bf) : GB_GP(const char, 0x140c145c4);
    goto log;
fail:
    ok = false;
    verdict = GB_GP(const char, 0x140c145c4);
log:
    sub_140305160(GB_GP(const char, 0x140c145e0), *pw, *ph, verdict);
    return ok;
}

}  // namespace gt::ui

namespace gt::ui {
namespace {

// std::string built by the out-of-line std::string(const char*) ctor and
// destroyed by the out-of-line _M_dispose (equivalent to the inline form).
struct TStr {
    Str s;
    explicit TStr(const char* lit) {
        char alloc;
        sub_140075c40(&s, lit, &alloc);
    }
    ~TStr() { sub_140acf650(&s); }
    TStr(const TStr&) = delete;
    TStr& operator=(const TStr&) = delete;
};

// Owned std::string copy (out-of-line dispose on scope exit).
struct OwnStr {
    Str s;
    OwnStr() {
        s.p = s.buf;
        s.buf[0] = 0;
        s.len = 0;
    }
    ~OwnStr() { sub_140acf650(&s); }
    OwnStr(const OwnStr&) = delete;
    OwnStr& operator=(const OwnStr&) = delete;
};

// Inlined Variant::GetUINT32() that remembers the "type was 0 and no signal"
// shortcut of the original: the result is the old type (0) in that case.
inline std::uint32_t VarU32Lazy(u8p v) {
    std::uint32_t t = F<std::uint32_t>(v, 0);
    if (t != 0) return F<std::uint32_t>(v, 0x10);
    F<std::int32_t>(v, 0) = 5;
    F<std::uint32_t>(v, 0x10) = 0;
    u8p sig = F<u8p>(v, 0x40);
    if (sig == nullptr) return t;
    sub_140088ca0(F<void*>(sig, 8), v);
    return F<std::uint32_t>(v, 0x10);
}

struct CompGuard {
    u8p c;
    std::uint64_t size;
    bool constructed;
    ~CompGuard() {
        if (c == nullptr) return;
        if (constructed) sub_1405ed160(c);
        sub_140af1ff0(c, size);
    }
};

}  // namespace

// 0x14028b470: switch a dialog rect between the plain frame and the bitmap frame.
void UpdateDialogFrame(u8p ent) {
    if (ent == nullptr) return;
    u8p rect;
    {
        LocalStr n("RectRender", 10);
        rect = static_cast<u8p>(sub_1405e98f0(ent, &n.s));
    }
    if (rect == nullptr) return;
    u8p bmp;
    {
        Str n;
        char alloc;
        sub_140075c40(&n, GB_GP(const char, 0x140c1464a), &alloc);
        bmp = static_cast<u8p>(sub_1405e98f0(ent, &n));
        DisposeInline(&n);
    }
    bool use_bitmap;
    {
        Str n;
        char alloc;
        sub_140075c40(&n, GB_GP(const char, 0x140c14666), &alloc);
        u8p v;
        try {
            v = sub_1405cfad0(ent + 0x78, &n);
        } catch (...) {
            sub_140acf650(&n);
            throw;
        }
        if (F<std::int32_t>(v, 0) == 0) {
            u8p sig = F<u8p>(v, 0x40);
            F<std::int32_t>(v, 0) = 5;
            F<std::uint32_t>(v, 0x10) = 0;
            if (sig == nullptr) {
                DisposeInline(&n);
                use_bitmap = false;
                goto decided;
            }
            try {
                sub_140088ca0(F<void*>(sig, 8), v);
            } catch (...) {
                sub_140acf650(&n);
                throw;
            }
        }
        use_bitmap = F<std::uint8_t>(v, 0x10) != 0;
        DisposeInline(&n);
    }
decided:
    if (use_bitmap) {
        if (bmp == nullptr) return;
        OwnStr asset;
        {
            TStr n(GB_GP(const char, 0x140c1466c));
            u8p v = sub_1405cfad0(bmp + 0x40, &n.s);
            sub_1400883a0(&asset.s, F<const char*>(v, 0x20), F<std::uint64_t>(v, 0x28));
        }
        std::uint32_t bc;
        {
            TStr n(GB_GP(const char, 0x140c14672));
            u8p v = sub_1405cfad0(bmp + 0x40, &n.s);
            bc = VarU32Lazy(v);
        }
        {
            TStr n(GB_GP(const char, 0x140c1464a));
            sub_1405e9bd0(ent, &n.s);
        }
        {
            TStr n(GB_GP(const char, 0x140c1467f));
            u8p v = sub_1405cfad0(rect + 0x40, &n.s);
            sub_140627e00(v, &asset.s);
        }
        {
            TStr n(GB_GP(const char, 0x140c14691));
            u8p v = sub_1405cfad0(rect + 0x40, &n.s);
            VarSetU32(v, bc);
        }
        return;
    }
    if (bmp != nullptr) return;
    {
        TStr n(GB_GP(const char, 0x140c1469d));
        if (sub_1405e98f0(ent, &n.s) != nullptr) return;
    }
    u8p rdb = rect + 0x40;
    OwnStr file;
    {
        TStr n(GB_GP(const char, 0x140c1467f));
        u8p v = sub_1405cfad0(rect + 0x40, &n.s);
        sub_1400883a0(&file.s, F<const char*>(v, 0x20), F<std::uint64_t>(v, 0x28));
    }
    if (file.s.len == 0) return;
    std::uint32_t bc;
    {
        TStr n(GB_GP(const char, 0x140c14691));
        u8p v = sub_1405cfad0(rdb, &n.s);
        bc = VarU32Lazy(v);
    }
    CompGuard g{static_cast<u8p>(sub_140af2030(0xa0)), 0xa0, false};
    u8p comp = g.c;
    sub_1405eb320(comp);
    g.constructed = true;
    F<std::uint64_t>(comp, 0x98) = 0;
    F<void*>(comp, 0) = GB_GP(char, 0x140c14bb0);  // vtable
    {
        TStr n(GB_GP(const char, 0x140c1464a));
        sub_140ad2440(comp + 0x18, &n.s);
    }
    {
        TStr n(GB_GP(const char, 0x140c1466c));
        u8p v = sub_1405cfad0(comp + 0x40, &n.s);
        sub_140627e00(v, &file.s);
    }
    {
        TStr n(GB_GP(const char, 0x140c14672));
        u8p v = sub_1405cfad0(comp + 0x40, &n.s);
        VarSetU32(v, bc);
    }
    g.c = nullptr;
    sub_1405e92c0(ent, comp);
    {
        TStr k(GB_GP(const char, 0x140c1467f));
        u8p v = sub_1405cfad0(rdb, &k.s);
        OwnStr empty;
        sub_140627e00(v, &empty.s);
    }
    {
        TStr n(GB_GP(const char, 0x140c14691));
        u8p v = sub_1405cfad0(rdb, &n.s);
        VarSetU32(v, 0);
    }
}

// 0x14028bb80: apply border colour / width to a dialog rect (frame component).
void ApplyDialogBorder(u8p ent, std::uint8_t use_color, std::uint32_t rgba, u8p cfg) {
    if (ent == nullptr) return;
    if (use_color == 0 && F<std::uint8_t>(cfg, 0x80) == 0) return;
    u8p rect;
    {
        Str n;
        char alloc;
        sub_140075c40(&n, GB_GP(const char, 0x140c146b3), &alloc);
        rect = static_cast<u8p>(sub_1405e98f0(ent, &n));
        DisposeInline(&n);
    }
    if (rect == nullptr) return;
    u8p frame;
    {
        Str n;
        char alloc;
        sub_140075c40(&n, GB_GP(const char, 0x140c1469d), &alloc);
        frame = static_cast<u8p>(sub_1405e98f0(ent, &n));
        DisposeInline(&n);
    }
    u8p bmp;
    {
        Str n;
        char alloc;
        sub_140075c40(&n, GB_GP(const char, 0x140c1464a), &alloc);
        bmp = static_cast<u8p>(sub_1405e98f0(ent, &n));
        DisposeInline(&n);
    }
    std::uint32_t color;
    if (use_color != 0) {
        std::uint32_t c = __builtin_bswap32(rgba);
        color = (c << 8) | (c >> 24);
    } else if (frame != nullptr) {
        TStr n(GB_GP(const char, 0x140c14672));
        color = VarU32Lazy(sub_1405cfad0(frame + 0x40, &n.s));
    } else if (bmp != nullptr) {
        TStr n(GB_GP(const char, 0x140c14672));
        color = VarU32Lazy(sub_1405cfad0(bmp + 0x40, &n.s));
    } else {
        TStr n(GB_GP(const char, 0x140c14691));
        color = VarU32Lazy(sub_1405cfad0(rect + 0x40, &n.s));
    }
    float width;
    if (F<std::uint8_t>(cfg, 0x80) != 0)
        width = static_cast<float>(F<double>(cfg, 0x88));
    else
        width = GB_G(float, 0x140c14c7c);
    if (bmp != nullptr) {
        Str n;
        char alloc;
        sub_140075c40(&n, GB_GP(const char, 0x140c1464a), &alloc);
        try {
            sub_1405e9bd0(ent, &n);
        } catch (...) {
            sub_140acf650(&n);
            throw;
        }
        DisposeInline(&n);
    }
    u8p rdb = rect + 0x40;
    {
        TStr k(GB_GP(const char, 0x140c1467f));
        u8p v = sub_1405cfad0(rdb, &k.s);
        OwnStr empty;
        sub_140627e00(v, &empty.s);
    }
    {
        TStr n(GB_GP(const char, 0x140c14691));
        u8p v = sub_1405cfad0(rdb, &n.s);
        VarSetU32(v, 0);
    }
    if (frame != nullptr) {
        u8p fdb = frame + 0x40;
        {
            TStr n(GB_GP(const char, 0x140c14672));
            VarSetU32(sub_1405cfad0(fdb, &n.s), color);
        }
        {
            TStr n(GB_GP(const char, 0x140c146be));
            VarSetFloat(sub_1405cfad0(fdb, &n.s), width);
        }
        return;
    }
    CompGuard g{static_cast<u8p>(sub_140af2030(0x98)), 0x98, false};
    u8p comp = g.c;
    sub_1405eb320(comp);
    g.constructed = true;
    F<void*>(comp, 0) = GB_GP(char, 0x140c14b80);  // vtable
    {
        TStr n(GB_GP(const char, 0x140c1469d));
        sub_140ad2440(comp + 0x18, &n.s);
    }
    {
        TStr n(GB_GP(const char, 0x140c14672));
        VarSetU32(sub_1405cfad0(comp + 0x40, &n.s), color);
    }
    {
        TStr n(GB_GP(const char, 0x140c146be));
        VarSetFloat(sub_1405cfad0(comp + 0x40, &n.s), width);
    }
    g.c = nullptr;
    sub_1405e92c0(ent, comp);
}

}  // namespace gt::ui

namespace gt::ui {

// 0x14028e460: call the entity's "OnRender" function with a Vector2(0,0) argument.
void CallOnRender(u8p self) {
    void** sp = F<void**>(self, 0x10);
    if (sp == nullptr || *sp == nullptr) return;
    alignas(16) std::uint8_t tmp[0x48];
    alignas(16) std::uint8_t list[0x240];
    std::memset(tmp, 0, sizeof(tmp));  // original leaves +0x08/+0x18 uninitialised
    F<std::int32_t>(tmp, 0) = 3;
    F<std::uint64_t>(tmp, 0x10) = 0;
    F<u8p>(tmp, 0x20) = tmp + 0x30;
    F<std::uint8_t>(tmp, 0x30) = 0;
    F<std::uint64_t>(tmp, 0x28) = 0;
    F<std::uint64_t>(tmp, 0x40) = 0;
    for (int i = 0; i < 8; ++i) {
        u8p v = list + 0x48 * i;
        F<u8p>(v, 0x20) = v + 0x30;
        F<std::uint8_t>(v, 0x30) = 0;
        F<std::uint64_t>(v, 0x28) = 0;
        F<std::int32_t>(v, 0) = 0;
        F<std::uint64_t>(v, 0x40) = 0;
    }
    F<std::int32_t>(list, 0) = 3;
    F<std::uint64_t>(list, 8) = F<std::uint64_t>(tmp, 8);
    std::memcpy(list + 0x10, tmp + 0x10, 16);
    try {
        sub_140ad2440(list + 0x20, tmp + 0x20);
        if (u8p sig = F<u8p>(list, 0x40)) sub_140088ca0(F<void*>(sig, 8), list);
    } catch (...) {
        for (u8p v = list + 0x1f8;; v -= 0x48) {
            sub_140622750(v);
            if (v == list) break;
        }
        sub_140622750(tmp);
        throw;
    }
    sub_140622750(tmp);
    sp = F<void**>(self, 0x10);
    void* ent = sp != nullptr ? *sp : nullptr;
    Str fn;
    Str arg;
    fn.p = fn.buf;
    std::memcpy(fn.buf, "OnRender", 9);
    fn.len = 8;
    arg.p = arg.buf;
    std::memcpy(arg.buf, "pos2d", 6);
    arg.len = 5;
    try {
        sub_1405ec2b0(ent, &fn, list, &arg);
    } catch (...) {
        sub_140acf650(&fn);
        sub_140acf650(&arg);
        for (u8p v = list + 0x1f8;; v -= 0x48) {
            sub_140622750(v);
            if (v == list) break;
        }
        throw;
    }
    DisposeInline(&fn);
    DisposeInline(&arg);
    for (u8p v = list + 0x1f8;; v -= 0x48) {
        sub_140622750(v);
        if (v == list) break;
    }
}

// 0x140291d10: draw a rounded/bordered rect behind the owner entity when the
// bound callback allows it.  `pos_var` is a Vector2 Variant (offset).
void DrawBackgroundRect(u8p self, u8p pos_var) {
    if (pos_var == nullptr) return;
    u8p b = F<u8p>(self, 0x98);
    if (F<std::uint8_t>(b, 0x19) != 0) return;
    u8p cnt = F<u8p>(b, 8);
    if (cnt == nullptr) return;
    std::int32_t* use = &F<std::int32_t>(cnt, 8);
    std::int32_t c = *use;
    for (;;) {
        if (c == 0) return;
        if (__atomic_compare_exchange_n(use, &c, c + 1, false, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) break;
    }
    if (c == 0x7fffffff) __builtin_trap();
    bool ok = false;
    try {
        if (*use != 0 && F<void*>(b, 0) != nullptr && sub_1406bda60(F<void*>(b, 0), F<std::uint64_t>(b, 0x10)) &&
            F<void*>(b, 0xb0) != nullptr)
            ok = F<bool (*)(void*)>(b, 0xb8)(b + 0xa0);
    } catch (...) {
        sub_1400057b0(cnt);
        throw;
    }
    sub_1400057b0(cnt);
    if (!ok) return;
    float p[2];
    sub_1405faaa0(p, F<void*>(self, 0x38));
    float vx, vy;
    if (F<std::int32_t>(pos_var, 0) != 0) {
        vx = F<float>(pos_var, 0x10);
        vy = F<float>(pos_var, 0x14);
    } else {
        u8p sig = F<u8p>(pos_var, 0x40);
        F<std::int32_t>(pos_var, 0) = 3;
        F<std::uint64_t>(pos_var, 0x10) = 0;
        if (sig != nullptr) {
            sub_140088ca0(F<void*>(sig, 8), pos_var);
            vx = F<float>(pos_var, 0x10);
            vy = F<float>(pos_var, 0x14);
        } else {
            vy = 0.0f;
            vx = 0.0f;
        }
    }
    float py = p[1];
    float px = p[0];
    float sz[2];
    sub_1405fa930(sz, F<void*>(self, 0x38));
    float sw = sz[0];
    if (0.0f >= sw) return;
    float sh = sz[1];
    if (0.0f >= sh) return;
    u8p cfg = F<u8p>(self, 0x98);
    u8p ent = F<u8p>(self, 0x38);
    float a;
    {
        Str n;
        char alloc;
        sub_140075c40(&n, GB_GP(const char, 0x140c14e32), &alloc);
        u8p v;
        try {
            v = sub_1405cfad0(ent + 0x78, &n);
            if (F<std::int32_t>(v, 0) == 0) {
                F<std::int32_t>(v, 0) = 1;
                F<std::uint32_t>(v, 0x10) = 0;
                u8p sig = F<u8p>(v, 0x40);
                if (sig == nullptr) {
                    a = 0.0f;
                    goto have_alpha;
                }
                sub_140088ca0(F<void*>(sig, 8), v);
            }
            a = F<float>(v, 0x10);
        } catch (...) {
            sub_140acf650(&n);
            throw;
        }
    have_alpha:
        sub_140acf650(&n);
    }
    float y = vy + py;
    float x = vx + px;
    float r = MinSS(sh, sw) * 0.25f;
    r = MinSS(r, static_cast<float>(F<double>(cfg, 0x30)));
    sub_1405e3160();
    float y1 = sh + y;
    std::uint32_t col = sub_140290540(F<std::uint32_t>(cfg, 0x20), a);
    float x1 = sw + x;
    alignas(16) float outer[4] = {x, y, x1, y1};
    alignas(16) float inner[4] = {r + x, r + y, x1 - r, y1 - r};
    sub_1405c56b0(outer, col);
    col = sub_140290540(F<std::uint32_t>(cfg, 0x1c), a);
    std::memcpy(outer, inner, sizeof(inner));
    sub_1405c56b0(outer, col);
    float t = 6.0f * r;
    if (!(sw > t)) return;
    if (!(sh > t)) return;
    col = sub_140290540(F<std::uint32_t>(cfg, 0x20), a * 0.28f);
    float r2 = r + r;
    float ax = x + r2;
    float ay = y + r2;
    sub_1405c5ae0(ax, ay, (x1 - r2) - ax, (y1 - r2) - ay, col, 1.0f);
}

}  // namespace gt::ui

namespace gt::ui {

// 0x140291160: highlight/un-highlight the rect frame according to the bound
// callback; toggles the attached popup's visibility.
void UpdateRectHighlight(u8p self) {
    u8p ent = F<u8p>(self, 0x38);
    u8p rect;
    {
        LocalStr n("RectRender", 10);
        rect = static_cast<u8p>(sub_1405e98f0(ent, &n.s));
    }
    if (rect == nullptr) return;
    u8p b = F<u8p>(self, 0x98);
    u8p cnt = F<u8p>(b, 8);
    std::uint32_t locked = 0;   // r14d
    std::uint8_t popup = 0;     // r15b
    bool hi = false;            // bpl
    std::uint32_t color = 0x9f7d27d2u;
    if (cnt != nullptr) {
        std::int32_t* use = &F<std::int32_t>(cnt, 8);
        std::int32_t c = *use;
        bool got = false;
        for (;;) {
            if (c == 0) break;
            if (__atomic_compare_exchange_n(use, &c, c + 1, false, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) {
                got = true;
                break;
            }
        }
        if (got) {
            locked = 1;
            if (c == 0x7fffffff) __builtin_trap();
            bool r = false;
            try {
                if (*use != 0 && F<void*>(b, 0) != nullptr) {
                    r = sub_1406bda60(F<void*>(b, 0), F<std::uint64_t>(b, 0x10));
                    if (r) {
                        if (F<void*>(b, 0xb0) != nullptr)
                            r = F<bool (*)(void*)>(b, 0xb8)(b + 0xa0);
                        else
                            r = false;
                    }
                }
            } catch (...) {
                sub_1400057b0(cnt);
                throw;
            }
            sub_1400057b0(cnt);
            if (r) {
                popup = F<std::uint8_t>(F<u8p>(self, 0x98), 0x19);
                if (popup != 0) {
                    hi = false;
                    color = 0x9f7d27ffu;
                } else {
                    popup = 1;
                    hi = true;
                }
            } else {
                locked = 0;
            }
        }
    }
    {
        LocalStr n("color", 5);
        u8p v = sub_1405cfad0(ent + 0x78, &n.s);
        F<std::int32_t>(v, 0) = 5;
        if (hi) color = 0;
        u8p sig = F<u8p>(v, 0x40);
        F<std::uint32_t>(v, 0x10) = color;
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
    }
    OwnStr file;
    if (!hi) {
        char alloc;
        sub_140075c40(&file.s, GB_GP(const char, 0x140c15280), &alloc);
    }
    u8p rdb = rect + 0x40;
    {
        Str k;
        k.p = k.buf;
        std::uint64_t cap = 0x11;
        char* p = sub_140ad2550(&k, &cap, 0);
        k.p = p;
        k.cap = cap;
        std::memcpy(p, GB_GP(const char, 0x140c152b0), 16);
        p[16] = 'e';
        k.p[cap] = 0;
        k.len = cap;
        u8p v;
        try {
            v = sub_1405cfad0(rdb, &k);
        } catch (...) {
            sub_140acf650(&k);
            throw;
        }
        std::uint64_t n = F<std::uint64_t>(v, 0x28);
        bool same = n == file.s.len && (n == 0 || sub_1409e1468(F<const char*>(v, 0x20), file.s.p, n) == 0);
        DisposeInline(&k);
        if (!same) {
            TStr nm(GB_GP(const char, 0x140c14e18));
            sub_140627e00(sub_1405cfad0(rdb, &nm.s), &file.s);
        }
    }
    {
        LocalStr n("borderColor", 11);
        u8p v = sub_1405cfad0(rdb, &n.s);
        F<std::int32_t>(v, 0) = 5;
        F<std::uint32_t>(v, 0x10) = hi ? 0u : 0xccb887ffu;
        if (u8p sig = F<u8p>(v, 0x40)) sub_140088ca0(F<void*>(sig, 8), v);
    }
    u8p cfg = F<u8p>(self, 0x98);
    if (F<std::uint8_t>(cfg, 0x19) != 0) {
        u8p pop = F<u8p>(cfg, 0x100);
        if (pop != nullptr) {
            {
                TStr n(GB_GP(const char, 0x140c14e2a));
                VarSetU32(sub_1405cfad0(pop + 0x78, &n.s), locked);
            }
            if (popup != 0) sub_140290670(ent, F<void*>(F<u8p>(self, 0x98), 0x100));
        }
    }
}

}  // namespace gt::ui

namespace gt::ui {
namespace {

// boost::function functor manager op 2 (destroy) for a non-trivial vtable.
inline void BoostFunctionDestroy(std::uintptr_t vt, void* functor) {
    if (vt != 0 && (vt & 1) == 0) {
        auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~std::uintptr_t{1});
        if (mgr != nullptr) mgr(functor, functor, 2);
    }
}

// boost::signals2 slot<void(...)> object as laid out on the original stack:
// tracked-objects vector at +0, boost::function at +0x18 (vtable) / +0x20.
struct SlotBuf {
    alignas(16) std::uint8_t b[0x40];
};

// Build the bind(&fn, self) slot and connect it to the signal of `var`.
// grouped=false: signal.connect(slot, at_back (0)); grouped=true: group 2 connect under lock.
void ConnectEntityFunction(u8p var, void* fn, u8p self, bool grouped) {
    alignas(16) std::uint8_t tmp[0x20];  // boost::function: vtable +0, functor +8..+0x20
    SlotBuf slot;
    F<std::uintptr_t>(tmp, 0) = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c15270)) | 1;
    F<void*>(tmp, 8) = fn;
    F<std::uint64_t>(tmp, 0x10) = 0;
    F<u8p>(tmp, 0x18) = self;
    std::memset(slot.b, 0, 0x20);
    try {
        sub_1400ab140(tmp, slot.b + 0x18);
    } catch (...) {
        BoostFunctionDestroy(F<std::uintptr_t>(tmp, 0), tmp + 8);
        BoostFunctionDestroy(F<std::uintptr_t>(slot.b, 0x18), slot.b + 0x20);
        sub_140078310(slot.b);
        throw;
    }
    BoostFunctionDestroy(F<std::uintptr_t>(tmp, 0), tmp + 8);
    try {
        sub_140001b10(slot.b, self + 8);
    } catch (...) {
        BoostFunctionDestroy(F<std::uintptr_t>(slot.b, 0x18), slot.b + 0x20);
        sub_140078310(slot.b);
        throw;
    }
    void* conn[2];
    if (!grouped) {
        std::int32_t pos = 0;
        try {
            sub_1400975d0(conn, F<void*>(var, 0x18), &pos, slot.b);
        } catch (...) {
            sub_1400040b0(slot.b);
            throw;
        }
    } else {
        u8p sig = F<u8p>(var, 0x18);
        std::int32_t group = 2;
        GcLock g;
        g.ptr = g.storage;
        g.cap = 10;
        g.size = 0;
        g.mutex = F<void*>(sig, 0x18);
        EnterCriticalSection(g.mutex);
        try {
            sub_1400a9470(conn, sig, &g, &group, slot.b);
        } catch (...) {
            sub_140088b80(&g);
            sub_1400040b0(slot.b);
            throw;
        }
        sub_140088b80(&g);
    }
    if (u8p c = static_cast<u8p>(conn[1])) BoostWeakRelease(c);
    sub_1400040b0(slot.b);
}

}  // namespace

// 0x140291660: attach to the entity: connect OnRender/OnUpdate handlers.
void AttachToEntity(u8p self, u8p ent) {
    F<u8p>(self, 0x38) = ent;
    u8p db = ent + 0x78;
    {
        LocalStr n("OnRender", 8);
        u8p var = static_cast<u8p>(sub_1405cff00(db, &n.s));
        ConnectEntityFunction(var, reinterpret_cast<void*>(&sub_140291160), self, false);
    }
    {
        LocalStr n("OnRender", 8);
        u8p var = static_cast<u8p>(sub_1405cff00(db, &n.s));
        ConnectEntityFunction(var, reinterpret_cast<void*>(&sub_140291d10), self, true);
    }
    {
        LocalStr n("OnUpdate", 8);
        u8p var = static_cast<u8p>(sub_1405cff00(db, &n.s));
        ConnectEntityFunction(var, reinterpret_cast<void*>(&sub_140291160), self, false);
    }
    sub_140291160(self);
}

}  // namespace gt::ui

namespace gt::ui {
namespace {

// Inline std::ostringstream (0x180 bytes): ostream vptr +0, basic_stringbuf
// +0x08 (get/put area +0x10..+0x38, locale +0x40, mode +0x48, string +0x50),
// virtual base basic_ios +0x70.
constexpr std::uintptr_t kOssIos = 0x70;

struct Oss {
    alignas(16) std::uint8_t b[0x180];
};

inline std::uintptr_t OssVbOff(const char* vptr) {
    return static_cast<std::uintptr_t>(*reinterpret_cast<const std::int64_t*>(vptr - 0x18));
}

inline void OssIosDtor(u8p S) {
    F<char*>(S, kOssIos) = GB_G(char*, 0x140d092a0) + 0x10;
    sub_140ae7a60(S + kOssIos);
}

// Inline basic_ostringstream() (VTT at 0x140d07dd0).
void OssConstruct(u8p S, char** v1_out, char** v2_out) {
    char* vt_oss = GB_G(char*, 0x140d08cf0);
    char* vt_sb_base = GB_G(char*, 0x140d08f30);
    sub_140ae79c0(S + kOssIos);
    F<std::uint16_t>(S, 0x150) = 0;
    std::memset(S + 0x158, 0, 0x20);
    F<char*>(S, kOssIos) = GB_G(char*, 0x140d092a0) + 0x10;
    char** vtt = GB_G(char**, 0x140d07dd0);
    char* v1 = vtt[1];
    char* v2 = vtt[2];
    *v1_out = v1;
    *v2_out = v2;
    F<std::uint64_t>(S, 0x148) = 0;
    F<char*>(S, 0) = v1;
    F<char*>(S, OssVbOff(v1)) = v2;
    try {
        sub_140ae89c0(S + OssVbOff(v1), nullptr);
    } catch (...) {
        OssIosDtor(S);
        throw;
    }
    F<char*>(S, 0) = vt_oss + 0x18;
    F<char*>(S, 8) = vt_sb_base + 0x10;
    F<char*>(S, kOssIos) = vt_oss + 0x40;
    std::memset(S + 0x10, 0, 0x30);
    sub_140ace190(S + 0x40);
    F<std::int32_t>(S, 0x48) = 16;
    F<std::uint8_t>(S, 0x60) = 0;
    F<char*>(S, 8) = GB_G(char*, 0x140d08cc0) + 0x10;
    F<u8p>(S, 0x50) = S + 0x60;
    F<std::uint64_t>(S, 0x58) = 0;
    try {
        sub_140ae89c0(S + kOssIos, S + 8);
    } catch (...) {
        sub_140acf650(S + 0x50);
        F<char*>(S, 8) = vt_sb_base + 0x10;
        sub_140ace280(S + 0x40);
        F<char*>(S, 0) = v1;
        F<char*>(S, OssVbOff(v1)) = v2;
        OssIosDtor(S);
        throw;
    }
}

// Inline ~basic_ostringstream() (normal path).
void OssDestroy(u8p S, char* v1, char* v2) {
    char* vt_oss = GB_G(char*, 0x140d08cf0);
    F<char*>(S, 0) = vt_oss + 0x18;
    F<char*>(S, kOssIos) = vt_oss + 0x40;
    DisposeInline(&F<Str>(S, 0x50));
    F<char*>(S, 8) = GB_G(char*, 0x140d08f30) + 0x10;
    sub_140ace280(S + 0x40);
    F<char*>(S, 0) = v1;
    F<char*>(S, OssVbOff(v1)) = v2;
    OssIosDtor(S);
}

// Inlined `os << c`.
inline void OssPutChar(u8p os, char c) {
    char ch = c;
    if (F<std::int64_t>(os, OssVbOff(F<char*>(os, 0)) + 0x10) != 0)
        sub_140aeb180(os, &ch, 1);
    else
        sub_140a8b4b0(os, c);
}

// Inlined ostringstream::str() into a fresh result string.
void OssStr(Str* out, u8p S) {
    out->buf[0] = 0;
    out->p = out->buf;
    out->len = 0;
    char* pptr = F<char*>(S, 0x30);
    if (pptr != nullptr) {
        char* egptr = F<char*>(S, 0x20);
        char* hi = pptr;
        if (egptr >= pptr) hi = egptr;
        if (egptr == nullptr) hi = pptr;
        char* pbase = F<char*>(S, 0x28);
        sub_140acf670(out, 0, 0, pbase, static_cast<std::uint64_t>(hi - pbase));
    } else {
        sub_140ad2440(out, S + 0x50);
    }
}

}  // namespace

// 0x14028ae00: JSON description of the pause menu for the self-test harness.
Str* DescribePauseMenuJson(Str* out, u8p self) {
    void** sp = F<void**>(self, 0x10);
    if (sp == nullptr || *sp == nullptr) {
        char alloc;
        sub_140075c40(out, GB_GP(const char, 0x140c1460c), &alloc);
        return out;
    }
    Oss oss;
    u8p S = oss.b;
    char* v1;
    char* v2;
    OssConstruct(S, &v1, &v2);
    Str tmp;
    bool tmp_live = false;
    try {
        sub_140aeb180(S, GB_GP(const char, 0x140c1460f), 11);
        if (F<std::uint8_t>(self, 0x5c) != 0)
            sub_140aeb180(S, GB_GP(const char, 0x140c14607), 4);
        else
            sub_140aeb180(S, GB_GP(const char, 0x140c14601), 5);
        sub_140aeb180(S, GB_GP(const char, 0x140c1461b), 9);
        u8p ent = F<u8p>(self, 0x20);
        tmp.p = tmp.buf;
        std::memcpy(tmp.buf, "alpha", 6);
        tmp.len = 5;
        tmp_live = true;
        u8p v = sub_1405cfad0(ent + 0x78, &tmp);
        double a;
        if (F<std::int32_t>(v, 0) == 0) {
            u8p sig = F<u8p>(v, 0x40);
            F<std::int32_t>(v, 0) = 1;
            F<std::uint32_t>(v, 0x10) = 0;
            if (sig == nullptr) {
                a = 0.0;
                goto have_alpha;
            }
            sub_140088ca0(F<void*>(sig, 8), v);
        }
        a = static_cast<double>(F<float>(v, 0x10));
    have_alpha:
        sub_140aeb180(sub_140a8c550(S, a), GB_GP(const char, 0x140c14625), 12);
        tmp_live = false;
        DisposeInline(&tmp);
        for (std::int64_t i = 0; i != 5; ++i) {
            if (i != 0) OssPutChar(S, ',');
            float p[2];
            sub_1405faaa0(p, F<void*>(self, 0x28 + 8 * i));
            sub_140aeb180(S, GB_GP(const char, 0x140c14632), 7);
            u8p e = F<u8p>(self, 0x28 + 8 * i);
            std::uint64_t len = F<std::uint64_t>(e, 0x30);
            const char* src = F<const char*>(e, 0x28);
            tmp.p = tmp.buf;
            std::uint64_t cap = len;
            char* dst = tmp.buf;
            if (len > 0xf) {
                dst = sub_140ad2550(&tmp, &cap, 0);
                tmp.p = dst;
                tmp.cap = cap;
            }
            if (cap == 0)
                *dst = *src;
            else
                sub_1409e1470(dst, src, cap + 1);
            tmp.len = cap;
            tmp_live = true;
            void* os = sub_140aeb180(S, tmp.p, cap);
            sub_140aeb180(os, GB_GP(const char, 0x140c1463a), 6);
            os = sub_140a8c550(os, static_cast<double>(p[0]));
            sub_140aeb180(os, GB_GP(const char, 0x140c14641), 5);
            os = sub_140a8c550(os, static_cast<double>(p[1]));
            OssPutChar(static_cast<u8p>(os), '}');
            tmp_live = false;
            DisposeInline(&tmp);
        }
        sub_140aeb180(S, GB_GP(const char, 0x140c14647), 2);
    } catch (...) {
        if (tmp_live) sub_140acf650(&tmp);
        sub_140ae3bf0(S);
        throw;
    }
    try {
        OssStr(out, S);
    } catch (...) {
        sub_140acf650(out);
        sub_140ae3bf0(S);
        throw;
    }
    OssDestroy(S, v1, v2);
    return out;
}

}  // namespace gt::ui

namespace gt::ui {
namespace {

inline void SetColorVar(u8p ent, const char* name_va_str, std::uint32_t rgba) {
    TStr n(name_va_str);
    u8p v = sub_1405cfad0(ent + 0x78, &n.s);
    F<std::int32_t>(v, 0) = 5;
    std::uint32_t c = __builtin_bswap32(rgba);
    F<std::uint32_t>(v, 0x10) = (c << 8) | (c >> 24);
    if (u8p sig = F<u8p>(v, 0x40)) sub_140088ca0(F<void*>(sig, 8), v);
}

inline bool HasComp(u8p ent, const char* name) {
    TStr n(name);
    return sub_1405e98f0(ent, &n.s) != nullptr;
}

}  // namespace

// 0x14028c420: apply a dialog colour theme to an entity tree (recursive).
void ApplyDialogTheme(u8p ent, u8p theme, std::uint8_t with_rect) {
    if (ent == nullptr) return;
    if (HasComp(ent, GB_GP(const char, 0x140c146cb))) return;  // "LuaDialogRender"
    if (with_rect != 0) sub_14028c2d0(ent, theme);
    OwnStr name;
    sub_1400883a0(&name.s, F<const char*>(ent, 0x28), F<std::uint64_t>(ent, 0x30));
    if (F<std::uint8_t>(theme, 0x52) != 0) {
        bool text = HasComp(ent, GB_GP(const char, 0x140c146db)) ||   // "TextRender"
                    HasComp(ent, GB_GP(const char, 0x140c146e6)) ||   // "TextBoxRender"
                    HasComp(ent, GB_GP(const char, 0x140c146f4));     // "InputTextRender"
        if (text) SetColorVar(ent, GB_GP(const char, 0x140c14704), F<std::uint32_t>(theme, 0x64));
    }
    bool rect_path = false;
    bool check_buttons = true;
    if (name.s.len != 0) {
        std::uint64_t n = name.s.len > 6 ? 6 : name.s.len;
        int r = sub_1409e1468(name.s.p, GB_GP(const char, 0x140c1470d), n);  // "BGRect"
        if ((static_cast<std::uint32_t>(n - 6) | static_cast<std::uint32_t>(r)) == 0) {
            rect_path = true;
            check_buttons = false;
        }
    }
    if (check_buttons) {
        if (sub_140076850(&name.s, GB_GP(const char, 0x140c14714)) ||   // "Buy"
            sub_140076850(&name.s, GB_GP(const char, 0x140c14718)))     // "Back"
            rect_path = HasComp(ent, GB_GP(const char, 0x140c145c9));   // "Button2D"
    }
    if (rect_path && HasComp(ent, GB_GP(const char, 0x140c146b3))) {    // "RectRender"
        if (F<std::uint8_t>(theme, 0x53) != 0)
            SetColorVar(ent, GB_GP(const char, 0x140c14666), F<std::uint32_t>(theme, 0x68));
        sub_14028bb80(ent, F<std::uint8_t>(theme, 0x54), F<std::uint32_t>(theme, 0x6c), theme);
        sub_14028b470(ent);
    }
    if (F<std::uint8_t>(theme, 0x57) != 0 && sub_140076850(&name.s, GB_GP(const char, 0x140c1471d))) {
        if (HasComp(ent, GB_GP(const char, 0x140c1472f)))  // "OverlayRender"
            SetColorVar(ent, GB_GP(const char, 0x140c14704), F<std::uint32_t>(theme, 0x78));
    }
    if (F<std::uint8_t>(theme, 0x58) != 0) {
        bool apply = false;
        {
            TStr ov(GB_GP(const char, 0x140c1472f));
            if (sub_1405e98f0(ent, &ov.s) != nullptr) {
                TStr ck(GB_GP(const char, 0x140c1473d));  // "checked"
                apply = sub_1405cf650(ent + 0x78, &ck.s) != nullptr;
            }
        }
        if (apply) SetColorVar(ent, GB_GP(const char, 0x140c14704), F<std::uint32_t>(theme, 0x7c));
    }
    u8p head = ent + 0x48;
    for (u8p node = F<u8p>(ent, 0x48); node != head; node = F<u8p>(node, 0)) {
        u8p child = F<u8p>(node, 0x10);
        bool input;
        {
            LocalStr n("InputTextRender", 15);
            input = sub_1405e98f0(child, &n.s) != nullptr;
            if (input) {
                u8p rect;
                {
                    LocalStr r("RectRender", 10);
                    rect = static_cast<u8p>(sub_1405e98f0(ent, &r.s));
                }
                if (rect == nullptr) input = false;
            }
        }
        if (input) {
            if (F<std::uint8_t>(theme, 0x55) != 0) {
                Str n;
                char alloc;
                sub_140075c40(&n, GB_GP(const char, 0x140c14666), &alloc);
                u8p v;
                try {
                    v = sub_1405cfad0(ent + 0x78, &n);
                    F<std::int32_t>(v, 0) = 5;
                    std::uint32_t c = __builtin_bswap32(F<std::uint32_t>(theme, 0x70));
                    F<std::uint32_t>(v, 0x10) = (c << 8) | (c >> 24);
                    if (u8p sig = F<u8p>(v, 0x40)) sub_140088ca0(F<void*>(sig, 8), v);
                } catch (...) {
                    sub_140acf650(&n);
                    throw;
                }
                DisposeInline(&n);
            }
            sub_14028bb80(ent, F<std::uint8_t>(theme, 0x56), F<std::uint32_t>(theme, 0x74), theme);
            sub_14028b470(ent);
        }
        sub_14028c420(child, theme, 0);
    }
}

}  // namespace gt::ui

namespace gt::ui {
namespace {

// Variant (0x48 bytes) constructed inline with an empty string member.
inline void VariantInitU32(u8p v, std::int32_t type, std::uint32_t bits) {
    F<std::uint8_t>(v, 0x30) = 0;
    F<u8p>(v, 0x20) = v + 0x30;
    F<std::uint64_t>(v, 0x28) = 0;
    F<std::uint64_t>(v, 0x40) = 0;
    F<std::int32_t>(v, 0) = type;
    F<std::uint32_t>(v, 0x10) = bits;
}

}  // namespace

// 0x14028f3e0: draw the border frame (four rects) of the owner entity.
void DrawBorderFrame(u8p self, u8p pos_var) {
    if (pos_var == nullptr) return;
    u8p ent = F<u8p>(self, 0x38);
    u8p db = self + 0x40;
    float sz[2];
    sub_1405fa930(sz, ent);
    float h = sz[1];
    float w = sz[0];
    float bw;
    {
        LocalStr n("border_width", 12);
        u8p v = sub_1405cfad0(db, &n.s);
        if (F<std::int32_t>(v, 0) == 0) {
            u8p sig = F<u8p>(v, 0x40);
            F<std::int32_t>(v, 0) = 1;
            F<std::uint32_t>(v, 0x10) = 0;
            if (sig == nullptr) {
                bw = 0.0f;
                goto have_bw;
            }
            sub_140088ca0(F<void*>(sig, 8), v);
        }
        bw = F<float>(v, 0x10);
    have_bw:;
    }
    float r = MinSS(h, w) * 0.5f;
    r = MinSS(r, bw);
    if (0.0f >= r) return;
    if (0.0f >= w) return;
    if (0.0f >= h) return;
    alignas(16) std::uint8_t def1[0x48];
    VariantInitU32(def1, 1, 0x3f800000u);
    std::uint32_t color;
    try {
        float alpha;
        TStr na(GB_GP(const char, 0x140c148a2));
        u8p va = static_cast<u8p>(sub_1405cf700(ent + 0x78, &na.s, def1));
        if (F<std::int32_t>(va, 0) == 0) {
            u8p sig = F<u8p>(va, 0x40);
            F<std::int32_t>(va, 0) = 1;
            F<std::uint32_t>(va, 0x10) = 0;
            if (sig == nullptr) {
                alpha = 0.0f;
                goto have_alpha;
            }
            sub_140088ca0(F<void*>(sig, 8), va);
        }
        alpha = F<float>(va, 0x10);
    have_alpha:
        alignas(16) std::uint8_t def2[0x48];
        VariantInitU32(def2, 5, 0xffffffffu);
        std::uint32_t mod, bc;
        try {
            TStr nm(GB_GP(const char, 0x140c14704));
            mod = VarU32Lazy(static_cast<u8p>(sub_1405cf700(ent + 0x78, &nm.s, def2)));
            TStr nb(GB_GP(const char, 0x140c14672));
            bc = VarU32Lazy(sub_1405cfad0(db, &nb.s));
        } catch (...) {
            sub_140622750(def2);
            throw;
        }
        sub_140622750(def2);
        color = sub_1405c4590(bc, mod, alpha);
    } catch (...) {
        sub_140622750(def1);
        throw;
    }
    sub_140622750(def1);
    if (static_cast<std::uint8_t>(color) == 0) return;
    float p[2];
    sub_1405faaa0(p, ent);
    const float* off = sub_140001db0(pos_var);
    float y = p[1] + off[1];
    float x = p[0] + off[0];
    sub_1405e3160();
    float yr = y + r;
    float x1 = w + x;
    alignas(16) float rc[4] = {x, y, x1, yr};
    sub_1405c56b0(rc, color);
    float y1 = y + h;
    float y1r = y1 - r;
    rc[0] = x;
    rc[1] = y1r;
    rc[2] = x1;
    rc[3] = y1;
    sub_1405c56b0(rc, color);
    if (h > r + r) {
        rc[0] = x;
        rc[1] = yr;
        rc[2] = x + r;
        rc[3] = y1r;
        sub_1405c56b0(rc, color);
        rc[0] = x1 - r;
        rc[1] = yr;
        rc[2] = x1;
        rc[3] = y1r;
        sub_1405c56b0(rc, color);
    }
}

}  // namespace gt::ui

namespace gt::ui {

// 0x14028f9a0: draw a 9-slice frame around the owner entity (corner pieces
// via sub_1405db770, stretched edges via sub_1405e09b0).
void DrawNineSliceFrame(u8p self, u8p pos_var) {
    if (pos_var == nullptr) return;
    if (F<void*>(self, 0x98) == nullptr) return;
    u8p ent = F<u8p>(self, 0x38);
    alignas(16) std::uint8_t def[0x48];
    VariantInitU32(def, 1, 0x3f800000u);
    float alpha;
    try {
        LocalStr n("alpha", 5);
        u8p v = static_cast<u8p>(sub_1405cf700(ent + 0x78, &n.s, def));
        if (F<std::int32_t>(v, 0) == 0) {
            u8p sig = F<u8p>(v, 0x40);
            F<std::int32_t>(v, 0) = 1;
            F<std::uint32_t>(v, 0x10) = 0;
            if (sig == nullptr) {
                alpha = 0.0f;
                goto have_alpha;
            }
            sub_140088ca0(F<void*>(sig, 8), v);
        }
        alpha = F<float>(v, 0x10);
    have_alpha:;
    } catch (...) {
        sub_140622750(def);
        throw;
    }
    sub_140622750(def);
    if (0.01f >= alpha) return;
    float sz[2];
    sub_1405fa930(sz, ent);
    float w = sz[0];
    if (0.0f >= w) return;
    float h = sz[1];
    if (0.0f >= h) return;
    std::uint32_t color;
    {
        TStr n(GB_GP(const char, 0x140c14672));
        u8p v = sub_1405cfad0(self + 0x40, &n.s);
        if (F<std::int32_t>(v, 0) == 0) {
            u8p sig = F<u8p>(v, 0x40);
            F<std::int32_t>(v, 0) = 5;
            F<std::uint32_t>(v, 0x10) = 0;
            if (sig == nullptr) {
                color = 0;
                goto have_color;
            }
            sub_140088ca0(F<void*>(sig, 8), v);
        }
        color = F<std::uint32_t>(v, 0x10) & 0xffffff00u;
    have_color:;
    }
    color += static_cast<std::uint32_t>(static_cast<std::int64_t>(255.0f * alpha));
    float p[2];
    sub_1405faaa0(p, ent);
    const float* off = sub_140001db0(pos_var);
    float y = p[1] + off[1];
    float x = p[0] + off[0];
    sub_1405e3160();
    alignas(16) std::uint64_t z16[2] = {0, 0};
    std::uint64_t z8 = 0;
    sub_1405db770(F<void*>(self, 0x98), x, y, 0, 0, color, 0, z16);
    float xr = (w + x) - 10.0f;
    z16[0] = 0;
    sub_1405db770(F<void*>(self, 0x98), xr, y, 2, 0, color, 0, z16);
    float yb = (h + y) - 10.0f;
    z16[0] = 0;
    sub_1405db770(F<void*>(self, 0x98), x, yb, 0, 2, color, 0, z16);
    z16[0] = 0;
    sub_1405db770(F<void*>(self, 0x98), xr, yb, 2, 2, color, 0, z16);
    float sx = (w - 20.0f) / 10.0f;
    float x10 = 10.0f + x;
    float scale[2] = {sx, 1.0f};
    z8 = 0;
    z16[0] = 0;
    z16[1] = 0;
    sub_1405e09b0(F<void*>(self, 0x98), x10, y, 1, 0, scale, color, 0, &z8, 0, 0, 0, z16);
    scale[0] = sx;
    scale[1] = 1.0f;
    z8 = 0;
    z16[0] = 0;
    z16[1] = 0;
    sub_1405e09b0(F<void*>(self, 0x98), x10, yb, 1, 2, scale, color, 0, &z8, 0, 0, 0, z16);
    float sy = (h - 20.0f) / 10.0f;
    float y10 = 10.0f + y;
    scale[0] = 1.0f;
    scale[1] = sy;
    z8 = 0;
    z16[0] = 0;
    z16[1] = 0;
    sub_1405e09b0(F<void*>(self, 0x98), x, y10, 0, 1, scale, color, 0, &z8, 0, 0, 0, z16);
    scale[0] = 1.0f;
    scale[1] = sy;
    z8 = 0;
    z16[0] = 0;
    z16[1] = 0;
    sub_1405e09b0(F<void*>(self, 0x98), xr, y10, 2, 1, scale, color, 0, &z8, 0, 0, 0, z16);
}

}  // namespace gt::ui

namespace gt::ui {

// 0x140292c70: for each child with a LuaDialogRender component (flag +0x1a8),
// match the next record of `recs` (80-byte {string, 5 doubles, int}) and copy
// its int (+0x48) into the component (+0x230) when name and doubles match.
void SyncDialogRenderRecords(u8p ent, u8p* recs) {
    if (ent == nullptr) return;
    u8p e = recs[0];
    if (e == recs[1]) return;
    u8p head = ent + 0x48;
    for (u8p node = F<u8p>(ent, 0x48); node != head; node = F<u8p>(node, 0)) {
        u8p comp;
        {
            LocalStr n("LuaDialogRender", 15);
            comp = static_cast<u8p>(sub_1405e98f0(F<void*>(node, 0x10), &n.s));
        }
        if (comp == nullptr || F<std::uint8_t>(comp, 0x1a8) == 0) continue;
        // Local copy of the component's record (only its string has effects).
        Str L;
        {
            std::uint64_t len = F<std::uint64_t>(comp, 0xc0);
            const char* src = F<const char*>(comp, 0xb8);
            L.p = L.buf;
            std::uint64_t cap = len;
            char* dst = L.buf;
            if (len > 0xf) {
                dst = sub_140ad2550(&L, &cap, 0);
                L.p = dst;
                L.cap = cap;
            }
            if (cap == 0)
                *dst = *src;
            else
                sub_1409e1470(dst, src, cap + 1);
            L.len = cap;
        }
        if (F<std::uint8_t>(comp, 0x1a8) != 0) {
            std::uint64_t n = F<std::uint64_t>(comp, 0xc0);
            if (F<std::uint64_t>(e, 8) == n &&
                (n == 0 || sub_1409e1468(F<const char*>(comp, 0xb8), F<const char*>(e, 0), n) == 0) &&
                F<double>(comp, 0x1b0) == F<double>(e, 0x20) && F<double>(comp, 0x1b8) == F<double>(e, 0x28) &&
                F<double>(comp, 0x1c0) == F<double>(e, 0x30) && F<double>(comp, 0x1c8) == F<double>(e, 0x38) &&
                F<double>(e, 0x40) == F<double>(comp, 0x1d0))
                F<std::int32_t>(comp, 0x230) = F<std::int32_t>(e, 0x48);
        }
        e += 0x50;
        DisposeInline(&L);
        if (e == recs[1]) return;
    }
}

}  // namespace gt::ui

namespace gt::ui {

// 0x140293140: for every entity in the tree (skipping LuaDialogRender
// subtrees) that has a float "alpha" variable, create a shared record
// {entity, alpha}, connect a weak-bound handler to the entity's signal at
// +0x18 and append the record to the vector<shared_ptr<...>> `out`.
void CollectAlphaRecords(u8p ent, u8p* out) {
    if (ent == nullptr) return;
    {
        TStr n(GB_GP(const char, 0x140c14e52));
        if (sub_1405e98f0(ent, &n.s) != nullptr) return;
    }
    std::int32_t* av;
    {
        TStr n(GB_GP(const char, 0x140c14e32));
        av = static_cast<std::int32_t*>(sub_1405cf650(ent + 0x78, &n.s));
    }
    if (av != nullptr && *av == 1) {
        // std::make_shared control block (0x20 bytes) with the object inline at +0x10.
        u8p cb = static_cast<u8p>(sub_140af2030(0x20));
        F<std::uint64_t>(cb, 8) = 0x100000001ull;
        F<void*>(cb, 0) = GB_GP(char, 0x140c15110);
        F<std::uint64_t>(cb, 0x18) = 0x3f800000ull;
        float alpha = reinterpret_cast<float*>(av)[4];
        u8p obj = cb + 0x10;
        F<u8p>(cb, 0x10) = ent;
        // weak_ptr w(sp): {ptr, ctrl}
        void* w[2] = {obj, cb};
        F<float>(cb, 0x18) = alpha;
        if (__atomic_add_fetch(&F<std::int32_t>(cb, 0xc), 1, __ATOMIC_ACQ_REL) == 0) __builtin_trap();
        try {
            // By-value copies of the weak_ptr through the bind/function layers.
            void* c1[2];
            void* c2[2];
            void* c3[2];
            void* c4[2];
            void* c5[2];
            void* c6[2];
            void* c7[2];
            void* c8[2];
            alignas(16) std::uint8_t fn[0x18];  // boost::function: vtable +0, functor {ptr, ctrl} +8
            SlotBuf slot;
            c1[0] = w[0];
            sub_140190230(&c1[1], &w[1]);
            std::memset(slot.b, 0, 0x20);
            void* r1 = c1[1];
            try {
                c2[0] = c1[0];
                sub_140190230(&c2[1], &c1[1]);
                void* r2 = c2[1];
                void* r3 = nullptr;
                try {
                    c3[0] = c2[0];
                    sub_140190230(&c3[1], &c2[1]);
                    r3 = c3[1];
                    c4[0] = c3[0];
                    sub_140190230(&c4[1], &c3[1]);
                    F<std::uint64_t>(fn, 0) = 0;
                    c5[0] = c4[0];
                    sub_140190230(&c5[1], &c4[1]);
                    c6[0] = c5[0];
                    sub_140190230(&c6[1], &c5[1]);
                    c7[0] = c6[0];
                    sub_140190230(&c7[1], &c6[1]);
                    c8[0] = c7[0];
                    sub_140190230(&c8[1], &c7[1]);
                    F<void*>(fn, 8) = c8[0];
                    sub_140190230(fn + 0x10, &c8[1]);
                    if (c8[1] != nullptr) sub_14008c2e0(c8[1]);
                    if (c7[1] != nullptr) sub_14008c2e0(c7[1]);
                    if (c6[1] != nullptr) sub_14008c2e0(c6[1]);
                    F<void*>(fn, 0) = GB_GP(char, 0x140c150f0);
                    if (c5[1] != nullptr) sub_14008c2e0(c5[1]);
                    if (c4[1] != nullptr) sub_14008c2e0(c4[1]);
                    sub_1400aaf90(fn, slot.b + 0x18);
                    BoostFunctionDestroy(F<std::uintptr_t>(fn, 0), fn + 8);
                } catch (...) {
                    BoostFunctionDestroy(F<std::uintptr_t>(fn, 0), fn + 8);
                    if (r3 != nullptr) sub_14008c2e0(r3);
                    if (r2 != nullptr) sub_14008c2e0(r2);
                    BoostFunctionDestroy(F<std::uintptr_t>(slot.b, 0x18), slot.b + 0x20);
                    sub_140078310(slot.b);
                    throw;
                }
                if (r3 != nullptr) sub_14008c2e0(r3);
                if (r2 != nullptr) sub_14008c2e0(r2);
                void* conn[2];
                try {
                    sub_14008a020(conn, F<void*>(ent, 0x18), slot.b);
                } catch (...) {
                    sub_140003e80(slot.b);
                    throw;
                }
                if (conn[1] != nullptr) sub_140001ae0(conn[1]);
                sub_140003e80(slot.b);
            } catch (...) {
                if (r1 != nullptr) sub_14008c2e0(r1);
                throw;
            }
            if (r1 != nullptr) sub_14008c2e0(r1);
            // out->push_back(std::move(sp))
            u8p fin = out[1];
            u8p eos = out[2];
            if (fin != eos) {
                F<u8p>(fin, 0) = obj;
                F<u8p>(fin, 8) = cb;
                out[1] = fin + 0x10;
            } else {
                u8p begin = out[0];
                std::uint64_t off = static_cast<std::uint64_t>(fin - begin);
                std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::int64_t>(off) >> 4);
                if (n == 0x7ffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140c14e38));
                std::uint64_t grow = n != 0 ? n : 1;
                std::uint64_t cap = n + grow;
                if (cap > 0x7ffffffffffffffull) cap = 0x7ffffffffffffffull;
                std::uint64_t bytes = cap << 4;
                u8p nb = static_cast<u8p>(sub_140af2030(bytes));
                F<u8p>(nb + off, 0) = obj;
                F<u8p>(nb + off, 8) = cb;
                u8p nfin;
                if (fin == begin) {
                    nfin = nb + 0x10;
                    if (begin == nullptr) goto set;
                } else {
                    std::uint64_t cnt = (static_cast<std::uint64_t>((fin - 0x10) - begin) >> 4) + 1;
                    for (std::uint64_t i = 0; i < cnt; ++i) std::memcpy(nb + 16 * i, begin + 16 * i, 16);
                    nfin = nb + (fin - begin) + 0x10;
                }
                sub_140af1ff0(begin, static_cast<std::uint64_t>(eos - begin));
            set:
                out[0] = nb;
                out[1] = nfin;
                out[2] = nb + bytes;
            }
        } catch (...) {
            if (w[1] != nullptr) sub_14008c2e0(w[1]);
            sub_1400057b0(cb);
            throw;
        }
        if (w[1] != nullptr) sub_14008c2e0(w[1]);
    }
    u8p head = ent + 0x48;
    for (u8p node = F<u8p>(ent, 0x48); node != head; node = F<u8p>(node, 0))
        sub_140293140(F<void*>(node, 0x10), out);
}

}  // namespace gt::ui

namespace gt::ui {
namespace {

[[noreturn]] inline void ThrowSubstr(std::uint64_t pos, std::uint64_t size) {
    sub_140b99ad0(GB_GP(const char, 0x140c14d58), GB_GP(const char, 0x140c14d40), pos, size);
}

inline bool Eq8(const char* p, const char* lit) {
    std::uint64_t a, b;
    std::memcpy(&a, p, 8);
    std::memcpy(&b, lit, 8);
    return a == b;
}

}  // namespace

// 0x140290760: validate the dialog command text (set_dialog_live| /
// set_dialog_transition| / end_dialog| lines).  Returns 0, 1 or 0xffffffff.
std::uint64_t ValidateDialogCommands(Str* s) {
    std::uint64_t len = s->len;
    if (len > 0x100000) return 0xffffffffull;
    if (len == 0) return len;
    std::uint64_t pos = 0;
    std::uint32_t trans = 0, ends = 0, lives = 0;
    for (;;) {
        std::uint64_t nl = sub_140a3ad40(s, '\n', pos);
        std::uint64_t slen = s->len;
        std::uint64_t end = nl == ~0ull ? slen : nl;
        std::uint64_t cnt = end - pos;
        if (slen < pos) ThrowSubstr(pos, slen);
        Str line;
        {
            std::uint64_t n = slen - pos;
            const char* src = s->p + pos;
            line.p = line.buf;
            if (n > cnt) n = cnt;
            std::uint64_t cap = n;
            if (n > 0xf) {
                line.p = sub_140ad2550(&line, &cap, 0);
                line.cap = cap;
                sub_1409e1470(line.p, src, n);
            } else if (n == 1) {
                line.buf[0] = *src;
            } else if (n != 0) {
                sub_1409e1470(line.p, src, n);
            }
            line.len = cap;
            line.p[cap] = 0;
        }
        bool fail = false;
        bool check_end = false;
        try {
            // line.erase(std::remove(begin, end, '\r'), end)
            {
                char* b = line.p;
                char* e = line.p + line.len;
                char* w = b;
                while (w != e && *w != '\r') ++w;
                if (w != e) {
                    for (char* r = w + 1; r != e; ++r)
                        if (*r != '\r') *w++ = *r;
                }
                if (e == line.p + line.len) {
                    *w = 0;
                    line.len = static_cast<std::uint64_t>(w - line.p);
                } else {
                    sub_140ad2300(&line, static_cast<std::uint64_t>(w - line.p), static_cast<std::uint64_t>(e - w));
                }
            }
            std::uint64_t L = line.len;
            const char* p = line.p;
            enum { kNone, kTrans, kEnd } next = kNone;
            if (L == 15) {
                if (Eq8(p, "set_dial") && Eq8(p + 7, "log_live")) {
                    fail = true;
                } else {
                    next = kNone;
                    goto check_trans_prefix;
                }
            } else if (L != 0) {
                std::uint64_t n = L > 16 ? 16 : L;
                int r = sub_1409e1468(p, GB_GP(const char, 0x140c14d9f), n);
                if (r == 0 && n == 16) {
                    if (++lives > 1 || L != 18 || !Eq8(p, "set_dial") || !Eq8(p + 8, "og_live|") ||
                        *reinterpret_cast<const std::uint16_t*>(p + 16) != 0x7c31)
                        fail = true;
                    else
                        next = kEnd;
                } else if (L != 21) {
                    goto check_trans_prefix;
                } else if (!Eq8(p, "set_dial") || !Eq8(p + 8, "og_trans") || !Eq8(p + 13, "ansition")) {
                    next = kEnd;
                } else {
                    next = kTrans;
                }
            }
            if (false) {
            check_trans_prefix:
                std::uint64_t n = L > 22 ? 22 : L;
                int r = sub_1409e1468(p, GB_GP(const char, 0x140c14dd9), n);
                next = ((static_cast<std::uint32_t>(n - 22) | static_cast<std::uint32_t>(r)) != 0) ? kEnd : kTrans;
            }
            if (!fail && next == kTrans) {
                if (++trans > 1) {
                    fail = true;
                } else {
                    std::uint64_t k = sub_140a3ad40(&line, '|', 22);
                    std::uint64_t LL = line.len;
                    if (k == ~0ull || LL == 0 || line.p[LL - 1] != '|') {
                        fail = true;
                    } else {
                        if (LL <= 0x15) ThrowSubstr(0x16, LL);
                        std::uint64_t c1 = k - 22;
                        if (LL - 22 <= c1) c1 = LL - 22;
                        Str a;
                        a.p = a.buf;
                        sub_140088440(&a, line.p + 22, line.p + 22 + c1, 0);
                        Str b;
                        bool bad;
                        try {
                            std::uint64_t L2 = line.len;
                            std::uint64_t k1 = k + 1;
                            std::uint64_t c2 = L2 - 2 - k;
                            if (L2 < k1) ThrowSubstr(k1, L2);
                            b.p = b.buf;
                            if (L2 - k1 <= c2) c2 = L2 - k1;
                            sub_140088440(&b, line.p + k1, line.p + k1 + c2, 0);
                        } catch (...) {
                            sub_140acf650(&a);
                            throw;
                        }
                        std::uint64_t alen = a.len;
                        bool none4 = alen == 4 && *reinterpret_cast<const std::uint32_t*>(a.p) == 0x656e6f6eu;
                        bool fade4 = alen == 4 && *reinterpret_cast<const std::uint32_t*>(a.p) == 0x65646166u;
                        bad = !(none4 || fade4 || sub_140076850(&a, GB_GP(const char, 0x140c14df0)) ||
                                sub_140076850(&a, GB_GP(const char, 0x140c14dfb))) ||
                              b.len == 0;
                        if (!bad && (b.len > 3 || (b.len != 1 && b.p[0] == '0'))) bad = true;
                        if (!bad) {
                            std::int32_t v = 0;
                            for (const char* q = b.p; q != b.p + b.len; ++q) {
                                if (static_cast<std::uint8_t>(*q - 48) > 9) {
                                    bad = true;
                                    break;
                                }
                                v = static_cast<std::int32_t>(static_cast<signed char>(*q)) + 10 * v - 48;
                            }
                            if (!bad) {
                                if (none4) {
                                    if (v != 0) bad = true;
                                } else if (static_cast<std::uint32_t>(v - 80) > 0x208) {
                                    bad = true;
                                }
                            }
                        }
                        DisposeInline(&b);
                        DisposeInline(&a);
                        if (bad)
                            fail = true;
                        else
                            next = line.len == 0 ? kNone : kEnd;
                    }
                }
            }
            if (!fail && next == kEnd) {
                std::uint64_t L3 = line.len;
                std::uint64_t n = L3 > 11 ? 11 : L3;
                int r = sub_1409e1468(line.p, GB_GP(const char, 0x140c14e07), n);
                ends += ((static_cast<std::uint32_t>(n - 11) | static_cast<std::uint32_t>(r)) == 0) ? 1 : 0;
                check_end = true;
            }
        } catch (...) {
            sub_140acf650(&line);
            throw;
        }
        (void)check_end;
        if (fail) {
            DisposeInline(&line);
            return 0xffffffffull;
        }
        if (nl == ~0ull) {
            sub_140acf650(&line);
            break;
        }
        pos = nl + 1;
        DisposeInline(&line);
        if (pos >= s->len) break;
    }
    if (lives == 0) return static_cast<std::uint32_t>(-(trans != 0 ? 1 : 0));
    if (s->len > 0x2000) return 0xffffffffull;
    if (sub_140a3ad40(s, '\0', 0) != ~0ull) return 0xffffffffull;
    if (sub_140a3ad40(s, '\r', 0) != ~0ull) return 0xffffffffull;
    if (ends != 1) return 0xffffffffull;
    return 1;
}

}  // namespace gt::ui

namespace gt::ui {
namespace {

inline void DestroyVariantList(u8p list) {
    for (u8p v = list + 0x1f8;; v -= 0x48) {
        sub_140622750(v);
        if (v == list) break;
    }
}

}  // namespace

// 0x140293ad0: update a touch button's hover state; fires OnOverEnd when the
// hover ends and refreshes Button2D.disabled / FilterInput.mode.
void UpdateTouchButtonState(u8p self) {
    if (F<void*>(self, 0x100) == nullptr) return;
    std::uint32_t disabled = 1;  // r14d
    std::uint8_t active = 0;     // r13b
    bool reset = true;
    u8p cnt = F<u8p>(self, 8);
    if (cnt != nullptr) {
        std::int32_t* use = &F<std::int32_t>(cnt, 8);
        std::int32_t c = *use;
        bool got = false;
        for (;;) {
            if (c == 0) break;
            if (__atomic_compare_exchange_n(use, &c, c + 1, false, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) {
                got = true;
                break;
            }
        }
        if (got) {
            if (c == 0x7fffffff) __builtin_trap();
            bool ok = false;
            try {
                if (*use != 0 && F<void*>(self, 0) != nullptr &&
                    sub_1406bda60(F<void*>(self, 0), F<std::uint64_t>(self, 0x10)) && F<void*>(self, 0xb0) != nullptr)
                    ok = F<bool (*)(void*)>(self, 0xb8)(self + 0xa0);
            } catch (...) {
                sub_1400057b0(cnt);
                throw;
            }
            sub_1400057b0(cnt);
            if (ok && F<void*>(self, 0xd0) != nullptr) {
                active = F<std::uint8_t (*)(void*)>(self, 0xd8)(self + 0xc0);
                if (active != 0) {
                    F<std::uint8_t>(self, 0x10a) = 1;
                    disabled = 0;
                    reset = false;
                }
            }
        }
    }
    if (reset) {
        if (F<std::uint8_t>(self, 0x10a) != 0) {
            bool fire = true;
            if (F<std::uint8_t>(self, 0x108) == 0) {
                u8p ent = F<u8p>(self, 0x100);
                TStr n(GB_GP(const char, 0x140c14e62));
                u8p v = sub_1405cfad0(ent + 0x78, &n.s);
                if (F<std::int32_t>(v, 0) == 0) {
                    F<std::int32_t>(v, 0) = 5;
                    F<std::uint32_t>(v, 0x10) = 0;
                    u8p sig = F<u8p>(v, 0x40);
                    if (sig == nullptr) {
                        fire = false;
                        goto decided;
                    }
                    sub_140088ca0(F<void*>(sig, 8), v);
                }
                fire = F<std::uint32_t>(v, 0x10) != 0;
            decided:;
            }
            if (fire) {
                u8p ent = F<u8p>(self, 0x100);
                {
                    TStr n(GB_GP(const char, 0x140c14e62));
                    VarSetU32(sub_1405cfad0(ent + 0x78, &n.s), 0);
                }
                alignas(16) std::uint8_t v1[0x48], v2[0x48], v3[0x48], v4[0x48], list[0x240];
                VariantInitU32(v1, 3, 0);
                F<std::uint64_t>(v1, 0x10) = 0;
                VariantInitU32(v2, 6, 0);
                F<void*>(v2, 8) = F<void*>(self, 0x100);
                VariantInitU32(v3, 5, 0);
                VariantInitU32(v4, 5, 0);
                try {
                    sub_14028f100(list, v1, v2, v3, v4);
                } catch (...) {
                    sub_140622750(v4);
                    sub_140622750(v3);
                    sub_140622750(v2);
                    sub_140622750(v1);
                    throw;
                }
                sub_140622750(v4);
                sub_140622750(v3);
                sub_140622750(v2);
                sub_140622750(v1);
                try {
                    u8p e2 = F<u8p>(self, 0x100);
                    TStr n(GB_GP(const char, 0x140c14e6c));
                    u8p fn = static_cast<u8p>(sub_1405cff00(e2 + 0x78, &n.s));
                    sub_14008d190(F<void*>(fn, 0x18), list);
                } catch (...) {
                    DestroyVariantList(list);
                    throw;
                }
                DestroyVariantList(list);
            }
        }
        F<std::uint8_t>(self, 0x10a) = 0;
        disabled = 1;
        active = 0;
        F<std::uint16_t>(self, 0x108) = 0;
        F<std::int32_t>(self, 0x10c) = 12;
    }
    {
        LocalStr n("Button2D", 8);
        u8p comp = static_cast<u8p>(sub_1405e98f0(F<void*>(self, 0x100), &n.s));
        LocalStr k("disabled", 8);
        VarSetU32(sub_1405cfad0(comp + 0x40, &k.s), disabled);
    }
    {
        LocalStr n("FilterInput", 11);
        u8p comp = static_cast<u8p>(sub_1405e98f0(F<void*>(self, 0x100), &n.s));
        LocalStr k("mode", 4);
        VarSetU32(sub_1405cfad0(comp + 0x40, &k.s), active != 0 ? 4u : 2u);
    }
}

}  // namespace gt::ui

namespace gt::ui {
namespace {

// Builds VariantList(Variant(float f), Variant(vec2 pos), Variant(uint32 0))
// with sub_1400072b0 and fires the app's touch signal (*(app+0x10)) with it.
void FirePauseTouch(u8p list, float f, std::uint64_t pos_bits) {
    alignas(16) std::uint8_t v1[0x48], v2[0x48], v3[0x48];
    VariantInitU32(v1, 1, 0);
    F<float>(v1, 0x10) = f;
    VariantInitU32(v2, 3, 0);
    F<std::uint64_t>(v2, 0x10) = pos_bits;
    VariantInitU32(v3, 5, 0);
    try {
        sub_1400072b0(list, v1, v2, v3);
    } catch (...) {
        sub_140622750(v3);
        sub_140622750(v2);
        sub_140622750(v1);
        throw;
    }
    sub_140622750(v3);
    sub_140622750(v2);
    sub_140622750(v1);
    try {
        u8p app = static_cast<u8p>(sub_140008d50());
        sub_14008d190(F<void*>(app, 0x10), list);
    } catch (...) {
        DestroyVariantList(list);
        throw;
    }
}

}  // namespace

// 0x14028e850: one step of the native pause-menu input self-test.
std::uint32_t PauseInputSelfTestStep(u8p self) {
    const char* table[6] = {GB_G(const char*, 0x140c14d20), GB_GP(const char, 0x140c147f0),
                            GB_G(const char*, 0x140c14d28), GB_GP(const char, 0x140c147ae),
                            GB_G(const char*, 0x140c14d10), GB_GP(const char, 0x140c1479e)};
    const char* fmt = GB_GP(const char, 0x140c148bc);
    std::int32_t state = F<std::int32_t>(self, 0x58);
    bool check_only = false;
    if (F<std::uint8_t>(self, 0x5e) == 0) {
        if (state == 0) {
            check_only = true;
        } else {
            if (sub_1400eeb70() - F<std::uint32_t>(self, 0x54) <= 0x257) return 0;
            state = F<std::int32_t>(self, 0x58);
        }
    }
    if (!check_only) {
        if (state == 6) {
            void** sp = F<void**>(self, 0x10);
            if (sp == nullptr || *sp == nullptr) {
                sub_140305160(GB_GP(const char, 0x140c148e0));
                return 1;
            }
            sub_1405c0d60(fmt, GB_GP(const char, 0x140c148a8));
            return 0xffffffffu;
        }
        if (F<std::uint8_t>(self, 0x5e) != 1 && state != 0) {
            Str s;
            char alloc;
            sub_140075c40(&s, GB_GP(const char, 0x140c1494d), &alloc);
            try {
                sub_14028d360(self, &s, state == 5, 0);
            } catch (...) {
                sub_140acf650(&s);
                throw;
            }
            sub_140acf650(&s);
            if (sub_14028ab60(self) == 0) {
                sub_1405c0d60(fmt, GB_GP(const char, 0x140c14953));
                return 0xffffffffu;
            }
            goto have_layout;
        }
    }
    if (sub_14028ab60(self) == 0) {
        sub_1405c0d60(fmt, GB_GP(const char, 0x140c14953));
        return 0xffffffffu;
    }
have_layout:
    Str j1;
    sub_14028ae00(&j1, self);
    std::uint32_t ret;
    try {
        {
            Str s;
            char alloc;
            sub_140075c40(&s, GB_GP(const char, 0x140c1495a), &alloc);
            try {
                sub_14028d360(self, &s, 1, 1);
            } catch (...) {
                sub_140acf650(&s);
                throw;
            }
            DisposeInline(&s);
        }
        {
            Str j2;
            sub_14028ae00(&j2, self);
            bool same = j2.len == j1.len && (j2.len == 0 || sub_1409e1468(j2.p, j1.p, j2.len) == 0);
            DisposeInline(&j2);
            if (!same) {
                sub_1405c0d60(fmt, GB_GP(const char, 0x140c14960));
                ret = 0xffffffffu;
                goto done;
            }
        }
        u8p app = static_cast<u8p>(sub_140008d50());
        u8p in = F<u8p>(app, 0x9b8);
        float pos[2];
        {
            Str s;
            char alloc;
            sub_140075c40(&s, table[F<std::int32_t>(self, 0x58)], &alloc);
            try {
                sub_14028aa20(pos, self, &s);
            } catch (...) {
                sub_140acf650(&s);
                throw;
            }
            sub_140acf650(&s);
        }
        std::uint64_t pos_bits;
        std::memcpy(&pos_bits, pos, 8);
        alignas(16) std::uint8_t list[0x240];
        if (F<std::uint8_t>(self, 0x5e) == 0) {
            F<std::uint8_t>(in, 2) = 1;
            F<std::uint16_t>(in, 0) = 0;
            std::memset(in + 0x18, 0, 16);
            FirePauseTouch(list, 0.0f, pos_bits);
            F<std::uint8_t>(self, 0x5e) = 1;
            try {
                F<std::uint32_t>(self, 0x54) = sub_1400eeb70();
            } catch (...) {
                DestroyVariantList(list);
                throw;
            }
            DestroyVariantList(list);
            ret = 0;
            goto done;
        }
        if (sub_1400eeb70() - F<std::uint32_t>(self, 0x54) <= 1) {
            ret = 0;
            goto done;
        }
        {
            OwnStr tmp;
            u8p str60 = self + 0x60;
            bool pressed = false;
            if (F<std::uint64_t>(self, 0x68) != 0) {
                sub_140ad3540(&tmp.s, str60);
                *F<char*>(self, 0x60) = 0;
                F<std::uint64_t>(self, 0x68) = 0;
                pressed = sub_140076850(&tmp.s, table[F<std::int32_t>(self, 0x58)]);
            }
            if (!pressed) {
                sub_1405c0d60(fmt, GB_GP(const char, 0x140c14985));
                ret = 0xffffffffu;
                goto done;
            }
            sub_14028e3c0(self);
            F<std::uint8_t>(in, 2) = 0;
            for (int i = 0; i < 4; ++i) F<float>(in, 4 + 4 * i) = GB_G(float, 0x140c14d18);
            FirePauseTouch(list, 1.0f, pos_bits);
            bool bad;
            try {
                if (F<std::uint64_t>(self, 0x68) != 0) {
                    sub_140ad3540(&tmp.s, str60);
                    *F<char*>(self, 0x60) = 0;
                    F<std::uint64_t>(self, 0x68) = 0;
                    bad = true;
                } else {
                    void** sp = F<void**>(self, 0x10);
                    bad = sp != nullptr && *sp != nullptr && F<std::uint8_t>(self, 0x5c) == 0;
                }
                if (bad) {
                    sub_1405c0d60(fmt, GB_GP(const char, 0x140c149a8));
                    ret = 0xffffffffu;
                } else {
                    F<std::uint16_t>(in, 0) = 0;
                    std::memset(in + 0x18, 0, 16);
                    F<std::uint8_t>(self, 0x5e) = 0;
                    std::uint32_t t = sub_1400eeb70();
                    F<std::int32_t>(self, 0x58) += 1;
                    F<std::uint32_t>(self, 0x54) = t;
                    ret = 0;
                }
            } catch (...) {
                DestroyVariantList(list);
                throw;
            }
            DestroyVariantList(list);
        }
    } catch (...) {
        sub_140acf650(&j1);
        throw;
    }
done:
    DisposeInline(&j1);
    return ret;
}

}  // namespace gt::ui

namespace gt::ui {
namespace {

// Dialog record (0x50 bytes): name string +0, 5 doubles +0x20, int +0x48.
inline void RecMoveConstruct(u8p dst, Str* src_name, const u8p src_rest) {
    Str* d = reinterpret_cast<Str*>(dst);
    d->p = d->buf;
    std::uint64_t len = src_name->len;
    if (src_name->p == src_name->buf) {
        std::memcpy(d->buf, src_name->buf, static_cast<std::uint32_t>(len + 1));
    } else {
        d->p = src_name->p;
        d->cap = src_name->cap;
    }
    d->len = len;
    std::memcpy(dst + 0x20, src_rest, 0x2c);
}

}  // namespace

// 0x140292160: collect {name, 5 doubles, int} of every child's
// LuaDialogRender component (flag +0x1a8) into a new vector (returned).
u8p* CollectDialogRenderRecords(u8p* out, u8p ent) {
    out[2] = nullptr;
    out[0] = nullptr;
    out[1] = nullptr;
    if (ent == nullptr) return out;
    u8p head = ent + 0x48;
    for (u8p node = F<u8p>(ent, 0x48); node != head; node = F<u8p>(node, 0)) {
        u8p comp;
        try {
            LocalStr n("LuaDialogRender", 15);
            comp = static_cast<u8p>(sub_1405e98f0(F<void*>(node, 0x10), &n.s));
        } catch (...) {
            sub_1402b9b50(out);
            throw;
        }
        if (comp == nullptr || F<std::uint8_t>(comp, 0x1a8) == 0) continue;
        Str L;
        alignas(8) std::uint8_t rest[0x30];
        try {
            std::uint64_t len = F<std::uint64_t>(comp, 0xc0);
            const char* src = F<const char*>(comp, 0xb8);
            L.p = L.buf;
            std::uint64_t cap = len;
            char* dst = L.buf;
            if (len > 0xf) {
                dst = sub_140ad2550(&L, &cap, 0);
                L.p = dst;
                L.cap = cap;
            }
            if (cap == 0)
                *dst = *src;
            else
                sub_1409e1470(dst, src, cap + 1);
            L.len = cap;
        } catch (...) {
            sub_1402b9b50(out);
            throw;
        }
        std::memcpy(rest, comp + 0x1b0, 0x28);
        std::memcpy(rest + 0x28, comp + 0x230, 4);
        u8p fin = out[1];
        u8p eos = out[2];
        if (fin != eos) {
            RecMoveConstruct(fin, &L, rest);
            out[1] = fin + 0x50;
            continue;
        }
        u8p begin = out[0];
        std::uint64_t n = static_cast<std::uint64_t>((fin - begin) / 0x50);
        if (n == 0x199999999999999ull) {
            try {
                sub_140b99a30(GB_GP(const char, 0x140c14e38));
            } catch (...) {
                sub_140acf650(&L);
                sub_1402b9b50(out);
                throw;
            }
        }
        std::uint64_t grow = n != 0 ? n : 1;
        std::uint64_t cap = n + grow;
        if (cap > 0x199999999999999ull) cap = 0x199999999999999ull;
        std::uint64_t bytes = cap * 0x50;
        u8p nb;
        try {
            nb = static_cast<u8p>(sub_140af2030(bytes));
        } catch (...) {
            sub_140acf650(&L);
            sub_1402b9b50(out);
            throw;
        }
        RecMoveConstruct(nb + (fin - begin), &L, rest);
        L.p = L.buf;
        L.buf[0] = 0;
        L.len = 0;
        u8p d = nb;
        for (u8p s = begin; s != fin; s += 0x50, d += 0x50)
            RecMoveConstruct(d, reinterpret_cast<Str*>(s), s + 0x20);
        u8p nfin = d + 0x50;
        if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(eos - begin));
        out[0] = nb;
        out[1] = nfin;
        out[2] = nb + bytes;
        DisposeInline(&L);
    }
    return out;
}

}  // namespace gt::ui

GB_HOOK(0x1402899c0, gt::ui::DequeNewElementsAtBack)
GB_HOOK(0x14028aa20, gt::ui::FindNamedEntityPos)
GB_HOOK(0x14028ab60, gt::ui::CheckPauseLayout)
GB_HOOK(0x14028ae00, gt::ui::DescribePauseMenuJson)
GB_HOOK(0x14028b470, gt::ui::UpdateDialogFrame)
GB_HOOK(0x14028bb80, gt::ui::ApplyDialogBorder)
GB_HOOK(0x14028c2d0, gt::ui::ApplyRectStyle)
GB_HOOK(0x14028c420, gt::ui::ApplyDialogTheme)
GB_HOOK(0x14028cc60, gt::ui::ReplaceCRTags)
GB_HOOK(0x14028cef0, gt::ui::DestroyDialogState)
GB_HOOK(0x14028d0f0, gt::ui::DeleteOwnedObject)
GB_HOOK(0x14028d230, gt::ui::ResetTextBox)
GB_HOOK(0x14028e3c0, gt::ui::ActivateTextBox)
GB_HOOK(0x14028e460, gt::ui::CallOnRender)
GB_HOOK(0x14028e850, gt::ui::PauseInputSelfTestStep)
GB_HOOK(0x14028f100, gt::ui::ConstructVariantBlock)
GB_HOOK(0x14028f3e0, gt::ui::DrawBorderFrame)
GB_HOOK(0x14028f9a0, gt::ui::DrawNineSliceFrame)
GB_HOOK(0x140290030, gt::ui::ScissorComponentFinish)
GB_HOOK(0x140290280, gt::ui::DisconnectTwoSignals)
GB_HOOK(0x140290540, gt::ui::ScaleColorAlpha)
GB_HOOK(0x140290590, gt::ui::SetEntitiesAlpha)
GB_HOOK(0x140290670, gt::ui::PlacePopupNearEntity)
GB_HOOK(0x140290760, gt::ui::ValidateDialogCommands)
GB_HOOK(0x140290f60, gt::ui::CheckLuaPrefixed)
GB_HOOK(0x140290fc0, gt::ui::DestroyStringListRecord)
GB_HOOK(0x140291060, gt::ui::SetFilterInputMode2)
GB_HOOK(0x140291160, gt::ui::UpdateRectHighlight)
GB_HOOK(0x140291660, gt::ui::AttachToEntity)
GB_HOOK(0x140291d10, gt::ui::DrawBackgroundRect)
GB_HOOK(0x140292160, gt::ui::CollectDialogRenderRecords)
GB_HOOK(0x140292c70, gt::ui::SyncDialogRenderRecords)
GB_HOOK(0x140293140, gt::ui::CollectAlphaRecords)
GB_HOOK(0x140293750, gt::ui::DestroyStringTables)
GB_HOOK(0x1402939b0, gt::ui::InvokeIfTargetAlive)
GB_HOOK(0x140293ad0, gt::ui::UpdateTouchButtonState)
