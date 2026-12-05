// Batch gt-0196 (0x1402952c0..0x14029f8e4): Lua dialog / GUI component code
// around the "LuaDialog" page/layer machinery (LuaDialogPageLayer creation,
// slide-in/out page transitions, page reset and teardown), label/progress
// helpers, a few destructors of dialog element records and the dialog
// builder functions.
//
// Translated from out/cache/text.dis with the Hex-Rays output
// (ida-full/chunks/1402952c0.c) as a hint.  Exception landing pads were
// mapped from the original LSDA call-site tables (GCC SEH handler data,
// gb-analysis-scratch/tools/lsda.py) and are reproduced with guards that only
// act during unwinding (normal paths do the original explicit cleanup).
// Calls that the original LSDA does not cover (nothrow in the original) are
// declared noexcept.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

using gt::enet::RawString;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                                   // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size) noexcept;                  // operator delete(void*, size_t)
void sub_140acf650(void* str) noexcept;                                    // std::string::_M_dispose
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);    // std::string::_M_create
void sub_140ad2440(void* dst, const void* src);                            // std::string::_M_assign
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s, std::uint64_t n2);  // _M_replace
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);            // std::string::_M_append
void* sub_140a3af40(void* out, const void* str, std::uint64_t pos, std::uint64_t n);  // std::string::substr
[[noreturn]] void sub_140b99a30(const char* what);                         // std::__throw_length_error
void sub_140ae6730(void* node, void* head) noexcept;                       // _List_node_base::_M_hook
void sub_140ae6750(void* node) noexcept;                                   // _List_node_base::_M_unhook
void sub_140077ce0(void* cb) noexcept;                                     // _Sp_counted_base::_M_release_last_use_cold
void sub_1400057b0(void* cb);                                              // _Sp_counted_base::_M_release
void sub_140001a90(void* cb);                                              // boost sp_counted_base::release
void sub_1400014a0(void* cb);                                              // boost sp_counted_base::destroy (default)
void sub_1400883a0(void* str, const void* p, std::uint64_t n);             // string construct from (p, n)
void sub_140075c40(void* str, const char* s, void* alloc);                 // string(const char*, alloc)
bool sub_140076850(const void* str, const char* s);                        // string == const char*

// boost::signals2 helpers
void* sub_1405cff00(void* var_db, const void* name);                       // VariantDB::GetFunction
void sub_1402b9bc0(void* slot, const void* bind);
void sub_14009f950(void* out_conn, void* sig_impl, void* lock, void* slot);
void sub_140088b80(void* lock);
void sub_140b6df20(void* lock);
void sub_1400040b0(void* slot);
void sub_140006e40(void* conn);                                            // connection::disconnect
void sub_140007050(void* conn);                                            // scoped_connection dtor
void sub_140088ca0(void* sig, void* variant);
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

// engine / app
void* sub_140008d50();                                                     // GetBaseApp
void sub_1405ea620(void* ent, const void* name);                           // Entity::Entity(name)
void sub_1405f0550(void* ent) noexcept;                                    // Entity::~Entity
void sub_1405f0840(void* ent, void* child) noexcept;
void* sub_1405e98f0(void* ent, const void* name);                          // GetComponentByName
void sub_1405e9a20(void* parent, void* child);                             // AddEntity
void* sub_1405cfad0(void* var_db, const void* name);                       // VariantDB::GetVar
void sub_1405fab70(void* ent, const void* vec2);                           // SetPos2DEntity
void sub_1405faa00(void* ent, const void* vec2);                           // SetSize2DEntity
void* sub_1405fa930(void* out_vec2, void* ent);                            // GetPos2DEntity
void* sub_1405faaa0(void* out_vec2, void* ent);                            // GetSize2DEntity
void* sub_1405fac10(void* out_vec2, void* ent);                            // GetScale2DEntity
void* sub_1405f6de0(void* parent, const void* rect, std::uint32_t color);
void sub_1400f8280(void* ent, const char* file, std::uint32_t color);
void* sub_14062d8d0(std::uint32_t font, void* font_mgr);
void sub_1405f3410(void* ent, std::int32_t a, std::uint32_t b, std::uint32_t c);
std::uint32_t sub_1400eeb70();
std::uint32_t sub_1405bf190();
double sub_1406b1be0(double a, double b);
void sub_140290590(void* p, float v);
void sub_140294e90(void* self);
void sub_1402c18b0(void* p, std::int32_t v);
void sub_140293750(void* state);
void sub_1400b61f0(void* p);
void sub_1402bbac0(void* p);
void sub_1402adcd0(void* self, void* str);
void sub_140001520(void* out, std::int32_t v) noexcept;                    // std::to_string(int)
void* sub_140077ea0(void* out, void* lhs, void* rhs);                       // operator+(string&&, const string&)
void sub_1405f2ba0(std::uint32_t* font, float* scale, float size);
void sub_140252540(void* st);
void sub_14023a6f0(void* st) noexcept;
void sub_1405c8890(void* font, const void* bounds, const char* text, void* st, float scale, float* out);
void* sub_1405c8140(float* out, void* font, const void* str, float scale);
void* sub_1405f6680(void* parent, const char* name, std::uint64_t name_len, const void* pos, const void* size,
                    const void* text, float scale, std::uint32_t flags);
void sub_1405f2600(void* ent, std::uint32_t font, float scale);
void* sub_1405f7010(void* parent, const void* pos, const void* size, std::uint32_t color);
std::int32_t sub_14077e310(const char* s);
void sub_140ad3540(void* dst, void* src);                                   // std::string::operator=(string&&)
void* sub_140ad0ee0(void* str, const char* s);                              // std::string::append(const char*)
void sub_140ad27c0(void* dst, void* src) noexcept;                          // std::string(string&&)
void sub_1402b9830();
void sub_1405d73f0(void* tex);
void* sub_1405e9280(void* parent, void* child);                             // AddEntity
void* sub_1402d2020(void* parent, const char* name, std::uint64_t name_len, void* items, std::int32_t id,
                    const void* pos, std::int32_t frame);
void sub_140085a30(void* out, const char* lhs, const void* rhs);           // operator+(const char*, const string&)
void sub_1400ab140(void* src_function, void* dst_function);                 // boost::function assign
void sub_140078310(void* tracked_vec);
void sub_1405f29c0(void* ent, std::int32_t v);
void sub_1405f2fa0(void* ent);
void sub_140627e00(void* var, const void* str);                             // Variant::Set(string)
std::uint64_t sub_140a3ac60(const void* str, const char* s, std::uint64_t pos, std::uint64_t n);  // string::find
float sub_1405c4810(float v);
void sub_1405eca70(void* ent);
void* sub_14028cc60(void* out_str, const void* in_str);
void sub_1405f2e60(void* ent, std::int32_t align);
void sub_1405f5c50(void* ent, const void* vec2, std::int32_t a, std::int32_t b);
void sub_1406160c0(void* comp);
void sub_1406026b0(void* comp);
void* sub_14008b3b0(void* out_conn, void* sig, void* slot);
void sub_140001ae0(void* cb) noexcept;
void* sub_14029bae0(void* self, std::int32_t icon, const void* pos);
void sub_14000dda0(void* req);
void* sub_14030a6a0(void* out_str);
void* sub_14030a8b0(void* out_str);
void sub_1402b9810();
void* sub_1407926c0(void* out_str, const void* path, void* req);
void* sub_1405d58c0(void* mgr, const void* name, std::int32_t flag);
void sub_140305160(const char* fmt, ...);
void sub_1406071a0(void* comp);
void sub_1405e92c0(void* ent, void* comp);
void sub_1405cda10(void* obj);
void sub_1405cd950(void* obj) noexcept;
void sub_140607250(void* comp);
void sub_140607340(void* comp);
void sub_1405ea280(void* ent, std::int32_t col, std::int32_t row);
float sub_1405c47e0(float v);
void* sub_1405f63c0(void* parent, const char* name, std::uint64_t name_len, float x, float y, const void* text);
void sub_140ad2260(void* str, std::uint64_t n);                            // std::string::reserve
void* sub_1405f69d0(void* parent, const char* name, std::uint64_t name_len, float x, float y, const void* text,
                    float w, std::uint32_t flags);
void sub_1405f4700(void* ent, const void* vec2);
void sub_140120080(void* vec, void* const* val);                           // vector<void*>::_M_realloc_append

void sub_140297470(void* self, std::uint8_t a2);
void sub_140297e00(void* self);
void sub_140298a90(void* self) noexcept;
void sub_14029aaf0(void* self, void* sp);
void sub_14029a840(void* self, void* sp);
}

namespace gt::ui {
namespace {

using u8p = std::uint8_t*;

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// Generic cleanup guard: runs only while armed (the normal path disarms it
// after doing the original explicit cleanup).
template <class Fn>
struct OnUnwind {
    Fn fn;
    bool armed = true;
    ~OnUnwind() noexcept(false) {
        if (armed) fn();
    }
};
template <class Fn>
OnUnwind(Fn) -> OnUnwind<Fn>;

// Inline std::string destructor (local-buffer check + sized delete).
inline void StrFree(void* s) {
    char* p = F<char*>(s, 0);
    if (p != static_cast<char*>(s) + 0x10) sub_140af1ff0(p, F<std::uint64_t>(s, 0x10) + 1);
}
inline void StrLocal(RawString* s) { s->p = s->buf; }

// Inline libstdc++ std::shared_ptr release (_M_release, combined-count fast path).
inline void SpRelease(void* c) {
    if (F<std::uint64_t>(c, 8) == 0x100000001ull) {
        F<std::uint64_t>(c, 8) = 0;
        GB_VCALL(void(void*), c, 0x10)(c);
        GB_VCALL(void(void*), c, 0x18)(c);
    } else if (__atomic_sub_fetch(&F<std::int32_t>(c, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(c);
    }
}
// shared_ptr copy add-ref with the libstdc++ overflow trap.
inline void SpAddRef(void* c) {
    std::int32_t old = __atomic_fetch_add(&F<std::int32_t>(c, 8), 1, __ATOMIC_ACQ_REL);
    if (old == 0x7fffffff) __builtin_trap();
}
// Inline std::weak_ptr release (lock dec weak count, virtual _M_destroy).
inline void WeakReleaseSlot18(void* c) {
    if (__atomic_sub_fetch(&F<std::int32_t>(c, 0xc), 1, __ATOMIC_ACQ_REL) == 0) GB_VCALL(void(void*), c, 0x18)(c);
}

// Inline boost::detail::sp_counted_base::release() with the devirtualised
// destroy() check against the default implementation (0x1400014a0).
inline void BoostRelease(void* c) {
    if (__atomic_sub_fetch(&F<std::int32_t>(c, 8), 1, __ATOMIC_ACQ_REL) != 0) return;
    GB_VCALL(void(void*), c, 0x10)(c);
    if (__atomic_sub_fetch(&F<std::int32_t>(c, 0xc), 1, __ATOMIC_ACQ_REL) != 0) return;
    auto destroy = GB_VCALL(void(void*), c, 0x18);
    if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0)) {
        GB_VCALL(void(void*), c, 0x8)(c);
    } else {
        destroy(c);
    }
}
// Same, but the default destroy() address is read from the pointer slot at
// 0x140d05610.
inline void BoostReleaseSlot(void* c) {
    if (__atomic_sub_fetch(&F<std::int32_t>(c, 8), 1, __ATOMIC_ACQ_REL) != 0) return;
    GB_VCALL(void(void*), c, 0x10)(c);
    if (__atomic_sub_fetch(&F<std::int32_t>(c, 0xc), 1, __ATOMIC_ACQ_REL) != 0) return;
    auto destroy = GB_VCALL(void(void*), c, 0x18);
    if (reinterpret_cast<void*>(destroy) == GB_G(void*, 0x140d05610)) {
        GB_VCALL(void(void*), c, 0x8)(c);
    } else {
        destroy(c);
    }
}
// boost weak_release() with the devirtualised destroy() check.
inline void BoostWeakRelease(void* c) {
    if (__atomic_sub_fetch(&F<std::int32_t>(c, 0xc), 1, __ATOMIC_ACQ_REL) != 0) return;
    auto destroy = GB_VCALL(void(void*), c, 0x18);
    if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0)) {
        GB_VCALL(void(void*), c, 0x8)(c);
    } else {
        destroy(c);
    }
}

// boost::signals2::detail::garbage_collecting_lock (0xC0 bytes).
struct GcLock {
    std::uint8_t storage[0xa0];  // +0x00 auto_buffer<shared_ptr<void>, 10>
    std::uint64_t capacity;      // +0xa0
    void* buffer;                // +0xa8
    std::uint64_t size;          // +0xb0
    void* mutex;                 // +0xb8
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, buffer) == 0xa8);
static_assert(offsetof(GcLock, size) == 0xb0);
static_assert(offsetof(GcLock, mutex) == 0xb8);
static_assert(sizeof(GcLock) == 0xc0);

// Entity (0xf8 bytes): +0xd0 parent, +0x48 std::list<Entity*> children
// (sentinel), +0x58 child count.  Removes `ent` from its parent's child list,
// then destroys and frees it.
inline void UnparentAndDeleteEntity(u8p ent) {
    u8p parent = F<u8p>(ent, 0xd0);
    if (parent != nullptr) {
        u8p head = parent + 0x48;
        for (u8p n = F<u8p>(parent, 0x48); n != head; n = F<u8p>(n, 0)) {
            if (F<u8p>(n, 0x10) == ent) {
                F<std::uint64_t>(parent, 0x58) -= 1;
                sub_140ae6750(n);
                sub_140af1ff0(n, 0x18);
                break;
            }
        }
    }
    F<u8p>(ent, 0xd0) = nullptr;
    sub_1405f0550(ent);
    sub_140af1ff0(ent, 0xf8);
}

// Element of the 0x220-byte record vectors destroyed by 0x14029aed0 / 0x14029ac90.
inline void DestroyRecord220(u8p e) {
    u8p v = F<u8p>(e, 0x1b8);
    if (v != nullptr) sub_140af1ff0(v, static_cast<std::uint64_t>(F<u8p>(e, 0x1c8) - v));
    void* c = F<void*>(e, 0x1b0);
    if (c != nullptr) SpRelease(c);
    StrFree(e + 0x180);
    StrFree(e + 0x160);
    StrFree(e + 0x130);
    StrFree(e + 0x108);
    StrFree(e + 0xd0);
    StrFree(e + 0x60);
    StrFree(e + 0x40);
    StrFree(e + 0x20);
    StrFree(e + 0x00);
}

// Element of the vectors at +0x208 / +0x288 (stride 0x18):
// { holder* (first qword = Entity*), boost sp_counted_base*, ? }.
inline void ResetEntityHolderPair(u8p e) {
    u8p holder = F<u8p>(e, 0);
    if (holder != nullptr) {
        u8p ent = F<u8p>(holder, 0);
        if (ent != nullptr) UnparentAndDeleteEntity(ent);
    }
    void* c = F<void*>(e, 8);
    F<std::uint64_t>(e, 0) = 0;
    F<std::uint64_t>(e, 8) = 0;
    if (c != nullptr) {
        BoostRelease(c);
        void* c2 = *static_cast<void* volatile*>(static_cast<void*>(e + 8));
        if (c2 != nullptr) BoostRelease(c2);
    }
}

// libstdc++ basic_string move assignment (equal allocators).
inline void StrMoveAssign(RawString* d, RawString* s) {
    char* dp = d->p;
    if (s->p == s->buf) {
        std::uint64_t n = s->n;
        if (n != 0) {
            if (n == 1) {
                *dp = s->buf[0];
            } else {
                std::memcpy(dp, s->buf, n);
            }
            dp = d->p;
        }
        dp[n] = 0;
        d->n = n;
    } else if (dp == d->buf) {
        d->p = s->p;
        d->n = s->n;
        d->cap = s->cap;
        s->p = s->buf;
    } else {
        std::uint64_t oc = d->cap;
        d->p = s->p;
        d->n = s->n;
        d->cap = s->cap;
        if (dp != nullptr) {
            s->p = dp;
            s->cap = oc;
        } else {
            s->p = s->buf;
        }
    }
    s->p[0] = 0;
    s->n = 0;
}

// Inline string move construction from the reference returned by
// _M_replace / _M_append (GCC copies (len+1)&0x3f bytes of the local buffer).
inline void StrMoveConstruct(RawString* d, RawString* s) {
    d->p = d->buf;
    if (s->p != s->buf) {
        d->p = s->p;
        d->cap = s->cap;
    } else {
        std::uint32_t cnt = static_cast<std::uint32_t>(s->n + 1) & 0x3f;
        for (std::uint32_t i = 0; i < cnt; ++i) d->buf[i] = s->buf[i];
    }
    d->n = s->n;
    s->p = s->buf;
    s->buf[0] = 0;
    s->n = 0;
}


// Short literal (< 16 bytes) placed into the local buffer.
inline void LocalLiteral(RawString* s, const char* lit, std::uint64_t n) {
    s->p = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->n = n;
}

// VariantDB::GetVar(name) = uint32 (type 5) + change signal; frees `name`.
inline void SetIntVar(u8p db, RawString* name, std::uint32_t v) {
    OnUnwind g{[&] { sub_140acf650(name); }};
    u8p var = static_cast<u8p>(sub_1405cfad0(db, name));
    u8p sig = F<u8p>(var, 0x40);
    F<std::uint32_t>(var, 0) = 5;
    F<std::uint32_t>(var, 0x10) = v;
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
    g.armed = false;
    StrFree(name);
}

}  // namespace

// ===========================================================================
// 0x140299970: destructor of a record { ...; weak ctl +0x10; weak ctl +0x28;
// weak ctl +0x40; std::string +0x50; std::string +0x70 }.
void Record_Destroy99970(u8p self) {
    StrFree(self + 0x70);
    StrFree(self + 0x50);
    void* c = F<void*>(self, 0x40);
    if (c != nullptr) WeakReleaseSlot18(c);
    c = F<void*>(self, 0x28);
    if (c != nullptr) WeakReleaseSlot18(c);
    c = F<void*>(self, 0x10);
    if (c != nullptr) WeakReleaseSlot18(c);
}

// ===========================================================================
// 0x14029b150: destructor of { ?; shared_ptr ctl +0x8; std::function +0x20,
// +0x40, +0x60, +0x80 } (members destroyed in reverse order).
void Record_Destroy9b150(u8p self) {
    using Mgr = void (*)(void*, void*, int);
    Mgr m = F<Mgr>(self, 0x90);
    if (m != nullptr) m(self + 0x80, self + 0x80, 3);
    m = F<Mgr>(self, 0x70);
    if (m != nullptr) m(self + 0x60, self + 0x60, 3);
    m = F<Mgr>(self, 0x50);
    if (m != nullptr) m(self + 0x40, self + 0x40, 3);
    m = F<Mgr>(self, 0x30);
    if (m != nullptr) m(self + 0x20, self + 0x20, 3);
    void* c = F<void*>(self, 8);
    if (c != nullptr) SpRelease(c);
}

// ===========================================================================
// 0x14029aed0: destructor (0x1402bbac0 on +0x130, strings +0xd0 / +0xb0,
// vector<0x220-byte record> +0x58, strings +0x30 / +0x10).
void Record_Destroy9aed0(u8p self) {
    sub_1402bbac0(self + 0x130);
    StrFree(self + 0xd0);
    StrFree(self + 0xb0);
    u8p end = F<u8p>(self, 0x60);
    u8p it = F<u8p>(self, 0x58);
    if (end != it) {
        for (; it != end; it += 0x220) DestroyRecord220(it);
        it = F<u8p>(self, 0x58);
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(F<u8p>(self, 0x68) - it));
    StrFree(self + 0x30);
    StrFree(self + 0x10);
}

// ===========================================================================
// 0x14029ac90: destructor (vector<0x220-byte record> +0xe0, strings +0x80 /
// +0x60, then 0x1402bbac0 on +0x8).
void Record_Destroy9ac90(u8p self) {
    u8p end = F<u8p>(self, 0xe8);
    u8p it = F<u8p>(self, 0xe0);
    if (end != it) {
        for (; it != end; it += 0x220) DestroyRecord220(it);
        it = F<u8p>(self, 0xe0);
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(F<u8p>(self, 0xf0) - it));
    StrFree(self + 0x80);
    StrFree(self + 0x60);
    sub_1402bbac0(self + 0x8);
}

// ===========================================================================
// 0x14029aaf0: recursively hand a std::shared_ptr (by move) to a dialog node
// and all its children (vector<node*> +0x220); stored at +0x158.
void DialogNode_SetSharedA(u8p self, void** sp) {
    void* val = sp[0];
    if (val != F<void*>(self, 0x158)) {
        sub_140297470(self, 0);
        u8p p = F<u8p>(self, 0x168);
        if (p != nullptr) *p = 0;
        p = F<u8p>(self, 0x1a8);
        if (p != nullptr) *p = 0;
        val = sp[0];
    }
    u8p* it = F<u8p*>(self, 0x220);
    u8p* end = F<u8p*>(self, 0x228);
    for (; it != end; ++it) {
        void* tmp[2];
        tmp[0] = val;
        void* c = sp[1];
        u8p child = *it;
        if (c != nullptr) SpAddRef(c);
        tmp[1] = c;
        {
            OnUnwind g{[&] {
                if (tmp[1] != nullptr) sub_1400057b0(tmp[1]);
            }};
            sub_14029aaf0(child, tmp);
            g.armed = false;
        }
        if (tmp[1] != nullptr) SpRelease(tmp[1]);
        val = sp[0];
    }
    void* c = sp[1];
    sp[0] = nullptr;
    sp[1] = nullptr;
    void* old = F<void*>(self, 0x160);
    F<void*>(self, 0x158) = val;
    F<void*>(self, 0x160) = c;
    if (old != nullptr) SpRelease(old);
}

// ===========================================================================
// 0x14029a840: same propagation for the shared_ptr at +0xb8; when it changes,
// the page is reset and the "LuaComponent" / "LuaInsertionButton" entries of
// the 0x58-byte table at +0x3d8 get their +0x50 cleared.
void DialogNode_SetSharedB(u8p self, void** sp) {
    void* val = sp[0];
    if (F<void*>(self, 0xb8) != val) {
        sub_140297470(self, 0);
        void* oc = F<void*>(self, 0x180);
        F<std::uint64_t>(self, 0x178) = 0;
        F<std::uint64_t>(self, 0x180) = 0;
        if (oc != nullptr) sub_1400057b0(oc);
        u8p p = F<u8p>(self, 0x168);
        if (p != nullptr) *p = 0;
        p = F<u8p>(self, 0x1a8);
        if (p != nullptr) *p = 0;
        u8p end = F<u8p>(self, 0x3e0);
        for (u8p e = F<u8p>(self, 0x3d8); e != end; e += 0x58) {
            std::uint64_t n = F<std::uint64_t>(e, 8);
            const char* s = F<const char*>(e, 0);
            if (n == 0xc) {
                if (F<std::uint64_t>(s, 0) == 0x6f706d6f4361754cull && F<std::uint32_t>(s, 8) == 0x746e656eu)
                    F<std::uint64_t>(e, 0x50) = 0;
            } else if (n == 0x12) {
                if (((F<std::uint64_t>(s, 0) ^ 0x7265736e4961754cull) | (F<std::uint64_t>(s, 8) ^ 0x747475426e6f6974ull)) == 0 &&
                    F<std::uint16_t>(s, 0x10) == 0x6e6f)
                    F<std::uint64_t>(e, 0x50) = 0;
            }
        }
        val = sp[0];
    }
    u8p* it = F<u8p*>(self, 0x220);
    u8p* end = F<u8p*>(self, 0x228);
    for (; it != end; ++it) {
        u8p child = *it;
        void* tmp[2];
        tmp[0] = val;
        void* c = sp[1];
        tmp[1] = c;
        if (c != nullptr) SpAddRef(c);
        {
            OnUnwind g{[&] {
                if (tmp[1] != nullptr) sub_1400057b0(tmp[1]);
            }};
            sub_14029a840(child, tmp);
            g.armed = false;
        }
        if (tmp[1] != nullptr) SpRelease(tmp[1]);
        val = sp[0];
    }
    void* c = sp[1];
    sp[0] = nullptr;
    sp[1] = nullptr;
    void* old = F<void*>(self, 0xc0);
    F<void*>(self, 0xb8) = val;
    F<void*>(self, 0xc0) = c;
    if (old != nullptr) SpRelease(old);
}

// ===========================================================================
// 0x140299580: constructor of a transition/animation settings block
// ("bounce" / "ease_in" easing names, 1000 / 500 ms durations).
std::uint64_t TransitionSettings_Init(u8p self) {
    std::uint8_t c650[16];
    std::memcpy(c650, GB_GP(const void, 0x140c15650), 16);
    std::uint8_t c660[16];
    std::memcpy(c660, GB_GP(const void, 0x140c15660), 16);
    std::memcpy(self + 0x74, c650, 16);
    F<u8p>(self, 0x10) = self + 0x20;
    F<u8p>(self, 0x30) = self + 0x40;
    F<std::uint32_t>(self, 0xe0) = 0x65736165u;  // "ease"
    F<std::uint64_t>(self, 0x50) = GB_G(std::uint64_t, 0x140c15640);
    F<std::uint16_t>(self, 0x70) = 0;
    F<u8p>(self, 0xb0) = self + 0xc0;
    F<u8p>(self, 0xd0) = self + 0xe0;
    F<std::uint64_t>(self, 0xf0) = 0x1f4000003e8ull;
    std::memset(self + 0x00, 0, 16);
    std::memset(self + 0x58, 0, 16);
    F<std::uint8_t>(self, 0x20) = 0;
    F<std::uint64_t>(self, 0x18) = 0;
    F<std::uint8_t>(self, 0x40) = 0;
    F<std::uint64_t>(self, 0x38) = 0;
    F<std::uint64_t>(self, 0x68) = 0;
    F<std::uint8_t>(self, 0x98) = 1;
    F<std::uint64_t>(self, 0xa0) = 0;
    F<std::uint16_t>(self, 0xa8) = 0;
    F<std::uint32_t>(self, 0xc0) = 0x6e756f62u;  // "boun"
    F<std::uint16_t>(self, 0xc4) = 0x6563;       // "ce"
    F<std::uint8_t>(self, 0xc6) = 0;
    F<std::uint64_t>(self, 0xb8) = 6;
    F<std::uint32_t>(self, 0xe3) = 0x6e695f65u;  // "e_in"
    F<std::uint8_t>(self, 0xe7) = 0;
    F<std::uint64_t>(self, 0xd8) = 7;
    F<std::uint64_t>(self, 0xf8) = 0;
    F<std::uint8_t>(self, 0x100) = 0;
    std::memcpy(self + 0x88, c660, 16);
    std::memset(self + 0x108, 0, 16);
    std::uint64_t one = GB_G(std::uint64_t, 0x140c15670);
    F<std::uint64_t>(self, 0x140) = 0;
    F<std::uint64_t>(self, 0x128) = one;
    F<std::uint64_t>(self, 0x118) = one;
    F<std::uint64_t>(self, 0x120) = one;
    std::memset(self + 0x130, 0, 16);
    return one;  // rax keeps the 1.0 bit pattern
}

// ===========================================================================
// 0x1402996d0: connect a slot bound to (*holder, 0x1402a2c70) to the
// VariantDB function named by the 16-byte literal at 0x140c15680 of `target`.
void ConnectDialogFunction(void** holder, u8p target) {
    RawString name;
    name.p = name.buf;
    std::uint64_t len = 0x10;
    name.p = sub_140ad2550(&name, &len, 0);
    name.cap = len;
    std::memcpy(name.p, GB_GP(const void, 0x140c15680), 16);
    name.p[len] = 0;
    name.n = len;
    OnUnwind gname{[&] { sub_140acf650(&name); }};
    u8p fn = static_cast<u8p>(sub_1405cff00(target + 0x78, &name));
    struct {
        void* f;
        std::uint64_t z;
        void* obj;
    } bind;
    bind.z = 0;
    bind.f = GB_G(void*, 0x140d04d40);
    bind.obj = holder[0];
    alignas(16) std::uint8_t slot[0x40];
    sub_1402b9bc0(slot, &bind);
    OnUnwind gslot{[&] { sub_1400040b0(slot); }};
    u8p sig = F<u8p>(fn, 0x18);
    GcLock lock;
    lock.buffer = lock.storage;
    lock.capacity = 10;
    lock.size = 0;
    lock.mutex = F<void*>(sig, 0x18);
    void* conn[2];
    {
        OnUnwind gbuf{[&] {
            if (lock.buffer != nullptr) sub_140b6df20(&lock);
        }};
        EnterCriticalSection(lock.mutex);
        gbuf.armed = false;
    }
    {
        OnUnwind glk{[&] { sub_140088b80(&lock); }};
        sub_14009f950(conn, sig, &lock, slot);
        glk.armed = false;
    }
    LeaveCriticalSection(lock.mutex);
    u8p buf = static_cast<u8p>(lock.buffer);
    if (buf != nullptr) {
        if (lock.size != 0) {
            u8p first = buf - 16;
            for (u8p e = buf + 16 * (lock.size - 1); first < e; e -= 16) {
                void* c = F<void*>(e, 8);
                if (c != nullptr) BoostReleaseSlot(c);
            }
            buf = static_cast<u8p>(lock.buffer);
        }
        if (lock.capacity > 10) sub_140af1ff0(buf, lock.capacity << 4);
    }
    void* wc = conn[1];
    if (wc != nullptr) BoostWeakRelease(wc);
    gslot.armed = false;
    sub_1400040b0(slot);
    gname.armed = false;
    StrFree(&name);
}

// ===========================================================================
// 0x140297220: wrap all current layers of the dialog (std::list<Entity*>
// +0x48, size +0x58) into a new "LuaDialogPageLayer" entity and return it.
void* LuaDialog_PushPageLayer(u8p self) {
    std::uint64_t n = F<std::uint64_t>(self, 0x58);
    u8p node = F<u8p>(self, 0x48);
    if ((n >> 60) != 0) sub_140b99a30(GB_GP(const char, 0x140c14f28));
    std::uint64_t bytes = n * 8;
    u8p* vec = nullptr;
    if (n != 0) vec = static_cast<u8p*>(sub_140af2030(bytes));
    OnUnwind gvec{[&] {
        if (vec != nullptr) sub_140af1ff0(vec, bytes);
    }};
    u8p head = self + 0x48;
    u8p* out = vec;
    while (node != head) {
        u8p v = F<u8p>(node, 0x10);
        node = F<u8p>(node, 0);
        *out++ = v;
    }
    u8p layer = static_cast<u8p>(sub_140af2030(0xf8));
    RawString name;
    {
        OnUnwind glayer{[&] { sub_140af1ff0(layer, 0xf8); }};
        name.p = name.buf;
        std::uint64_t len = 0x12;
        name.p = sub_140ad2550(&name, &len, 0);
        name.cap = len;
        std::memcpy(name.p, GB_GP(const void, 0x140c152e0), 16);
        F<std::uint16_t>(name.p, 0x10) = 0x7265;  // "er"
        name.p[len] = 0;
        name.n = len;
        OnUnwind gname{[&] { sub_140acf650(&name); }};
        sub_1405ea620(layer, &name);
        glayer.armed = false;
        F<u8p>(layer, 0xd0) = self;
        u8p nd = static_cast<u8p>(sub_140af2030(0x18));
        F<u8p>(nd, 0x10) = layer;
        sub_140ae6730(nd, head);
        gname.armed = false;
    }
    F<std::uint64_t>(self, 0x58) += 1;
    StrFree(&name);
    std::uint64_t zero = 0;
    sub_1405fab70(layer, &zero);
    for (u8p* it = vec; it != out; ++it) {
        u8p ent = *it;
        for (u8p nd = F<u8p>(self, 0x48); nd != head; nd = F<u8p>(nd, 0)) {
            if (F<u8p>(nd, 0x10) == ent) {
                F<std::uint64_t>(self, 0x58) -= 1;
                sub_140ae6750(nd);
                sub_140af1ff0(nd, 0x18);
                break;
            }
        }
        F<u8p>(ent, 0xd0) = layer;
        u8p nd = static_cast<u8p>(sub_140af2030(0x18));
        F<u8p>(nd, 0x10) = ent;
        sub_140ae6730(nd, layer + 0x48);
        F<std::uint64_t>(layer, 0x58) += 1;
    }
    gvec.armed = false;
    if (vec != nullptr) sub_140af1ff0(vec, bytes);
    return layer;
}

// ===========================================================================
// 0x140297470: finish the running page transition (record at +0x1c8, its
// shared_ptr ctl at +0x1d0): drop the transient page entity, apply the final
// positions / sizes, move the incoming layer's children into the page
// container (+0x248), restore FilterInput mode and the fade, and optionally
// forward the transition's queued action (substr(13) of its string +0xb8).
void LuaDialog_FinishTransition(u8p self, std::uint8_t run_action) {
    void* old_ctl = F<void*>(self, 0x1d0);
    u8p tr = F<u8p>(self, 0x1c8);
    F<std::uint64_t>(self, 0x1c8) = 0;
    F<std::uint64_t>(self, 0x1d0) = 0;
    OnUnwind grel{[&] {
        if (old_ctl != nullptr) sub_1400057b0(old_ctl);
    }};
    if (tr != nullptr) {
        u8p flag = F<u8p>(tr, 0x20);
        if (flag != nullptr) *flag = 0;
        u8p holder = F<u8p>(tr, 0);
        if (holder != nullptr) {
            u8p ent = F<u8p>(holder, 0);
            if (ent != nullptr) UnparentAndDeleteEntity(ent);
        }
        void* c = F<void*>(tr, 8);
        F<std::uint64_t>(tr, 0) = 0;
        F<std::uint64_t>(tr, 8) = 0;
        if (c != nullptr) sub_140001a90(c);
        u8p* page = F<u8p*>(self, 0x1f8);
        if (page != nullptr && page[0] != nullptr) {
            sub_1405fab70(page[0], tr + 0x80);
            u8p* p2 = F<u8p*>(self, 0x1f8);
            u8p e2 = nullptr;
            if (p2 != nullptr) e2 = p2[0];
            sub_1405faa00(e2, tr + 0x88);
            u8p e240 = F<u8p>(self, 0x240);
            if (e240 != nullptr) sub_1405faa00(e240, tr + 0x90);
            sub_140290590(tr + 0x58, GB_G(float, 0x140c1529c));
            u8p src = F<u8p>(tr, 0x18);
            u8p dst = F<u8p>(self, 0x248);
            if (dst != nullptr && src != nullptr) {
                u8p first = F<u8p>(src, 0x48);
                u8p shead = src + 0x48;
                std::uint64_t cnt = F<std::uint64_t>(src, 0x58);
                if ((cnt >> 60) != 0) sub_140b99a30(GB_GP(const char, 0x140c14f28));
                u8p* vec;
                std::uint64_t bytes = cnt;
                if (cnt == 0) {
                    vec = nullptr;
                    if (shead == first) {
                        sub_1405f0840(dst, src);
                        goto after_move;
                    }
                } else {
                    bytes = cnt << 3;
                    vec = static_cast<u8p*>(sub_140af2030(bytes));
                    if (shead == first) {
                        sub_1405f0840(dst, src);
                        sub_140af1ff0(vec, bytes);
                        goto after_move;
                    }
                }
                {
                    u8p* out = vec;
                    u8p it = first;
                    do {
                        u8p v = F<u8p>(it, 0x10);
                        it = F<u8p>(it, 0);
                        *out++ = v;
                    } while (shead != it);
                    if (vec == out) {
                        sub_1405f0840(dst, src);
                        sub_140af1ff0(vec, bytes);
                        goto after_move;
                    }
                    OnUnwind gvec{[&] {
                        if (vec != nullptr) sub_140af1ff0(vec, bytes);
                    }};
                    u8p* cur = vec;
                    u8p scan = first;
                    for (;;) {
                        u8p ent = *cur;
                        for (; scan != it; scan = F<u8p>(scan, 0)) {
                            if (F<u8p>(scan, 0x10) == ent) {
                                F<std::uint64_t>(src, 0x58) -= 1;
                                sub_140ae6750(scan);
                                sub_140af1ff0(scan, 0x18);
                                break;
                            }
                        }
                        F<u8p>(ent, 0xd0) = dst;
                        u8p nd = static_cast<u8p>(sub_140af2030(0x18));
                        F<u8p>(nd, 0x10) = ent;
                        ++cur;
                        sub_140ae6730(nd, dst + 0x48);
                        F<std::uint64_t>(dst, 0x58) += 1;
                        if (out == cur) break;
                        scan = F<u8p>(src, 0x48);
                    }
                    gvec.armed = false;
                    sub_1405f0840(dst, src);
                    if (vec != nullptr) sub_140af1ff0(vec, bytes);
                }
            }
        after_move:
            float* fade = F<float*>(self, 0x1b8);
            if (fade != nullptr) F<std::uint32_t>(fade, 0) = 0x3f800000u;
            u8p filt = F<u8p>(self, 0x240);
            if (filt != nullptr) {
                RawString s1;
                std::uint8_t a1, a2;
                sub_140075c40(&s1, GB_GP(const char, 0x140c14f59), &a1);  // "FilterInput"
                u8p comp;
                {
                    OnUnwind g1{[&] { sub_140acf650(&s1); }};
                    comp = static_cast<u8p>(sub_1405e98f0(filt, &s1));
                    RawString s2;
                    sub_140075c40(&s2, GB_GP(const char, 0x140c14f65), &a2);  // "mode"
                    {
                        OnUnwind g2{[&] { sub_140acf650(&s2); }};
                        u8p var = static_cast<u8p>(sub_1405cfad0(comp + 0x40, &s2));
                        std::uint32_t mode = F<std::uint32_t>(tr, 0xd8);
                        F<std::uint32_t>(var, 0) = 5;
                        F<std::uint32_t>(var, 0x10) = mode;
                        u8p sig = F<u8p>(var, 0x40);
                        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
                        g2.armed = false;
                    }
                    StrFree(&s2);
                    g1.armed = false;
                }
                StrFree(&s1);
                if (F<void*>(self, 0x240) != nullptr && F<std::uint8_t>(self, 0x1f1) == 0) {
                    std::uint32_t now = sub_1400eeb70();
                    std::uint32_t start = F<std::uint32_t>(self, 0x478);
                    if (now - start < F<std::uint32_t>(self, 0x480)) {
                        std::uint32_t col = sub_1405bf190();
                        sub_1405f3410(F<void*>(self, 0x240), 1, start + F<std::uint32_t>(self, 0x480) - now, col);
                    } else {
                        std::uint32_t col = sub_1405bf190();
                        sub_1405f3410(F<void*>(self, 0x240), 1, 0, col);
                    }
                }
            }
            if (run_action != 0 && F<std::uint64_t>(tr, 0xc0) != 0) {
                RawString sub;
                sub_140a3af40(&sub, tr + 0xb8, 0xd, ~0ull);
                OnUnwind gs{[&] { sub_140acf650(&sub); }};
                sub_1402adcd0(self, &sub);
            }
        }
    }
}

// ===========================================================================
// 0x1402979c0: per-frame update of the page transition (record +0x1c8):
// ease-out cubic slide of the outgoing / incoming layers, interpolated page
// position / size, and the FilterInput overlay size.  Finishes the
// transition when its time is up or the page entity is gone.
void LuaDialog_UpdateTransition(u8p self) {
    void* ctl = F<void*>(self, 0x1d0);
    u8p tr = F<u8p>(self, 0x1c8);
    if (ctl == nullptr) {
        if (tr == nullptr) return;
        if (F<void*>(self, 0x1f8) == nullptr) {
            sub_140297470(self, 1);
            return;
        }
    } else {
        SpAddRef(ctl);
    }
    OnUnwind grel{[&] {
        if (ctl != nullptr) sub_1400057b0(ctl);
    }};
    if (tr == nullptr) return;  // ctl != nullptr here
    u8p* page = F<u8p*>(self, 0x1f8);
    if (page == nullptr) {
        sub_140297470(self, 1);
        return;
    }
    if (page[0] == nullptr || sub_1400eeb70() - F<std::uint32_t>(tr, 0xdc) >= F<std::uint32_t>(tr, 0xe0)) {
        sub_140297470(self, 1);
        return;
    }
    {
        std::uint32_t el = sub_1400eeb70() - F<std::uint32_t>(tr, 0xdc);
        const float one = GB_G(float, 0x140c1529c);
        float t = static_cast<float>(static_cast<std::int64_t>(el));
        float dur = static_cast<float>(static_cast<std::int64_t>(F<std::uint32_t>(tr, 0xe0)));
        t = t / dur;
        float m = t < one ? t : one;
        float a = one - m;
        float e = one - a * a * a;
        float* fade = F<float*>(self, 0x1b8);
        if (fade != nullptr) *fade = e;
        float* inv = F<float*>(tr, 0x30);
        if (inv != nullptr) *inv = one - e;
        sub_140290590(tr + 0x58, e);
        float ie = one - e;
        sub_140290590(tr + 0x40, ie);
        float sh = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
        float sw = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
        float r = static_cast<float>(sub_1406b1be0(static_cast<double>(sw), static_cast<double>(sh)));
        float lim = GB_G(float, 0x140c152f0) * F<float>(tr, 0x88);
        float rr = r * GB_G(float, 0x140c152f4);
        float d = lim < rr ? lim : rr;
        float s = d;
        bool right = false;
        if (F<std::uint64_t>(tr, 0xa0) == 0xb) {
            const char* nm = F<const char*>(tr, 0x98);
            if (F<std::uint64_t>(nm, 0) == 0x69725f6564696c73ull && F<std::uint32_t>(nm, 7) == 0x74686769u) right = true;
        }
        if (right) {
            s = -d;
        } else {
            if (!sub_140076850(tr + 0x98, GB_GP(const char, 0x140c14df0))) s = 0.0f * d;
        }
        float v[2];
        v[1] = 0.0f;
        v[0] = ie * s;
        sub_1405fab70(F<void*>(tr, 0x18), v);
        v[1] = 0.0f;
        v[0] = -s * e;
        sub_1405fab70(F<void*>(tr, 0x10), v);
        float a0x = F<float>(tr, 0x78), a0y = F<float>(tr, 0x7c);
        float b0x = F<float>(tr, 0x88), b0y = F<float>(tr, 0x8c);
        float p1[2];
        p1[0] = (b0x - a0x) * e + a0x;
        p1[1] = (b0y - a0y) * e + a0y;
        float a1x = F<float>(tr, 0x70), a1y = F<float>(tr, 0x74);
        float b1x = F<float>(tr, 0x80), b1y = F<float>(tr, 0x84);
        float p2[2];
        p2[0] = (b1x - a1x) * e + a1x;
        p2[1] = (b1y - a1y) * e + a1y;
        u8p* pg = F<u8p*>(self, 0x1f8);
        u8p pe = reinterpret_cast<u8p>(pg);
        if (pg != nullptr) pe = pg[0];
        sub_1405fab70(pe, p2);
        pg = F<u8p*>(self, 0x1f8);
        pe = reinterpret_cast<u8p>(pg);
        if (pg != nullptr) pe = pg[0];
        sub_1405faa00(pe, p1);
        float sz[2];
        sub_1405faaa0(sz, F<void*>(self, 0x240));
        float ny = (p1[1] - sz[1]) - sz[1];
        float nx = p1[0] - ((sz[0] + sz[0]) + GB_G(float, 0x140c15310));
        float o[2];
        o[0] = one < nx ? nx : one;
        o[1] = one < ny ? ny : one;
        sub_1405faa00(F<void*>(self, 0x240), o);
        u8p holder = F<u8p>(tr, 0);
        if (holder != nullptr && F<void*>(holder, 0) != nullptr) sub_1405faa00(F<void*>(holder, 0), o);
    }
}

// ===========================================================================
// 0x140297e00: reset the dialog to its empty state (finish transition, drop
// shared_ptrs, delete the page / extra entities, clear element vectors and
// move-assign a default-constructed page state into +0x3c0).
void LuaDialog_Reset(u8p self) {
    sub_140297470(self, 0);
    void* c = F<void*>(self, 0x180);
    F<std::uint64_t>(self, 0x178) = 0;
    F<std::uint64_t>(self, 0x180) = 0;
    if (c != nullptr) sub_1400057b0(c);
    u8p p = F<u8p>(self, 0x168);
    if (p != nullptr) *p = 0;
    c = F<void*>(self, 0x170);
    F<std::uint64_t>(self, 0x168) = 0;
    F<std::uint64_t>(self, 0x170) = 0;
    if (c != nullptr) sub_1400057b0(c);
    p = F<u8p>(self, 0x1a8);
    F<std::uint64_t>(self, 0x1d8) = 0;
    F<std::uint64_t>(self, 0x1e0) = 0;
    if (p != nullptr) *p = 0;
    c = F<void*>(self, 0x1b0);
    F<std::uint64_t>(self, 0x1a8) = 0;
    F<std::uint64_t>(self, 0x1b0) = 0;
    if (c != nullptr) sub_1400057b0(c);
    c = F<void*>(self, 0x1c0);
    F<std::uint64_t>(self, 0x1b8) = 0;
    F<std::uint64_t>(self, 0x1c0) = 0;
    if (c != nullptr) sub_1400057b0(c);
    F<std::uint8_t>(self, 0x1f2) = 0;
    F<std::uint16_t>(self, 0x1f0) = 0;
    F<std::uint64_t>(self, 0x1e8) = 0;
    sub_140294e90(self);
    u8p ent = F<u8p>(self, 0x2b8);
    if (ent != nullptr) {
        if (F<std::uint8_t>(self, 0x2c0) != 0) {
            sub_1402c18b0(F<void*>(self, 0x30), 0);
            ent = F<u8p>(self, 0x2b8);
            F<std::uint64_t>(self, 0x2b8) = 0;
        } else {
            F<std::uint64_t>(self, 0x2b8) = 0;
        }
        if (ent != nullptr) {
            sub_1405f0550(ent);
            sub_140af1ff0(ent, 0xf8);
        }
    }
    F<std::uint8_t>(self, 0x2c1) = 0;
    F<std::uint32_t>(self, 0x2c8) = 0;
    sub_140006e40(self + 0x4d0);
    u8p holder = F<u8p>(self, 0x1f8);
    if (holder != nullptr) {
        u8p pe = F<u8p>(holder, 0);
        if (pe != nullptr) UnparentAndDeleteEntity(pe);
    }
    c = F<void*>(self, 0x200);
    F<std::uint64_t>(self, 0x1f8) = 0;
    F<std::uint64_t>(self, 0x200) = 0;
    if (c != nullptr) sub_140001a90(c);
    {
        u8p b = F<u8p>(self, 0x208);
        u8p e = F<u8p>(self, 0x210);
        if (b != e) {
            for (u8p it = b; it != e; it += 0x18) ResetEntityHolderPair(it);
            F<u8p>(self, 0x210) = b;
        }
    }
    {
        u8p* b = F<u8p*>(self, 0x220);
        u8p* e = F<u8p*>(self, 0x228);
        if (b != e) {
            for (u8p* it = b; it != e; ++it) {
                u8p o = *it;
                if (o != nullptr) {
                    sub_140298a90(o);
                    sub_140af1ff0(o, 0x4f0);
                }
            }
            F<u8p*>(self, 0x228) = b;
        }
    }
    F<std::uint8_t>(self, 0x238) = 0;
    if (F<u8p>(self, 0x250) != F<u8p>(self, 0x258)) F<u8p>(self, 0x258) = F<u8p>(self, 0x250);
    if (F<u8p>(self, 0x268) != F<u8p>(self, 0x270)) F<u8p>(self, 0x270) = F<u8p>(self, 0x268);
    sub_140006e40(self + 0x2a8);
    ent = F<u8p>(self, 0x280);
    F<std::uint64_t>(self, 0x280) = 0;
    if (ent != nullptr) {
        sub_1405f0550(ent);
        sub_140af1ff0(ent, 0xf8);
    }
    {
        u8p b = F<u8p>(self, 0x288);
        u8p e = F<u8p>(self, 0x290);
        if (b != e) {
            for (u8p it = b; it != e; it += 0x18) ResetEntityHolderPair(it);
            F<u8p>(self, 0x290) = b;
        }
    }
    F<std::uint8_t>(self, 0x320) = 0;
    std::memset(self + 0x310, 0, 16);
    std::memset(self + 0x240, 0, 16);

    // Default-constructed page state (0xb8 bytes) move-assigned into +0x3c0.
    alignas(16) std::uint8_t tmp[0xb8];
    std::memset(tmp, 0, sizeof(tmp));
    RawString* ts1 = reinterpret_cast<RawString*>(tmp + 0x30);
    RawString* ts2 = reinterpret_cast<RawString*>(tmp + 0x50);
    ts1->p = ts1->buf;
    ts2->p = ts2->buf;
    {
        // vector<0x40-byte { string; vector<string> }> at +0x3c0
        u8p ob = F<u8p>(self, 0x3c0);
        u8p oe = F<u8p>(self, 0x3c8);
        u8p oc = F<u8p>(self, 0x3d0);
        std::memcpy(self + 0x3c0, tmp + 0x00, 0x18);
        std::memset(tmp + 0x00, 0, 0x18);
        for (u8p it = ob; it != oe; it += 0x40) {
            u8p sb = F<u8p>(it, 0x20);
            u8p se = F<u8p>(it, 0x28);
            if (se != sb) {
                for (u8p s = sb; s != se; s += 0x20) StrFree(s);
                sb = F<u8p>(it, 0x20);
            }
            if (sb != nullptr) sub_140af1ff0(sb, static_cast<std::uint64_t>(F<u8p>(it, 0x30) - sb));
            StrFree(it);
        }
        if (ob != nullptr) sub_140af1ff0(ob, static_cast<std::uint64_t>(oc - ob));
    }
    {
        // vector<0x58-byte { string; vector<string> +0x20; vector<pod> +0x38 }> at +0x3d8
        u8p oc = F<u8p>(self, 0x3e8);
        u8p ob = F<u8p>(self, 0x3d8);
        u8p oe = F<u8p>(self, 0x3e0);
        std::memcpy(self + 0x3d8, tmp + 0x18, 0x18);
        std::memset(tmp + 0x18, 0, 0x18);
        for (u8p it = ob; it != oe; it += 0x58) {
            u8p v = F<u8p>(it, 0x38);
            if (v != nullptr) sub_140af1ff0(v, static_cast<std::uint64_t>(F<u8p>(it, 0x48) - v));
            u8p sb = F<u8p>(it, 0x20);
            u8p se = F<u8p>(it, 0x28);
            if (se != sb) {
                for (u8p s = sb; s != se; s += 0x20) StrFree(s);
                sb = F<u8p>(it, 0x20);
            }
            if (sb != nullptr) sub_140af1ff0(sb, static_cast<std::uint64_t>(F<u8p>(it, 0x30) - sb));
            StrFree(it);
        }
        if (ob != nullptr) sub_140af1ff0(ob, static_cast<std::uint64_t>(oc - ob));
    }
    StrMoveAssign(reinterpret_cast<RawString*>(self + 0x3f0), ts1);
    StrMoveAssign(reinterpret_cast<RawString*>(self + 0x410), ts2);
    {
        // vector<string> at +0x430
        u8p ob = F<u8p>(self, 0x430);
        u8p oe = F<u8p>(self, 0x438);
        u8p oc = F<u8p>(self, 0x440);
        std::memcpy(self + 0x430, tmp + 0x70, 0x18);
        std::memset(tmp + 0x70, 0, 0x18);
        for (u8p s = ob; s != oe; s += 0x20) StrFree(s);
        if (ob != nullptr) sub_140af1ff0(ob, static_cast<std::uint64_t>(oc - ob));
    }
    {
        // POD members and vector<0x28-byte { string; ... }> at +0x460
        u8p ob = F<u8p>(self, 0x460);
        u8p oe = F<u8p>(self, 0x468);
        u8p oc = F<u8p>(self, 0x470);
        F<std::uint16_t>(self, 0x448) = F<std::uint16_t>(tmp, 0x88);
        std::memcpy(self + 0x460, tmp + 0xa0, 0x10);
        std::memset(tmp + 0xa0, 0, 0x10);
        std::memcpy(self + 0x44c, tmp + 0x8c, 8);
        F<std::uint32_t>(self, 0x454) = F<std::uint32_t>(tmp, 0x94);
        F<std::uint8_t>(self, 0x458) = F<std::uint8_t>(tmp, 0x98);
        F<std::uint64_t>(self, 0x470) = F<std::uint64_t>(tmp, 0xb0);
        F<std::uint64_t>(tmp, 0xb0) = 0;
        for (u8p s = ob; s != oe; s += 0x28) StrFree(s);
        if (ob != nullptr) sub_140af1ff0(ob, static_cast<std::uint64_t>(oc - ob));
    }
    sub_140293750(tmp);
    *F<u8p>(self, 0x490) = 0;
    F<std::uint64_t>(self, 0x498) = 0;
    *F<u8p>(self, 0x4b0) = 0;
    F<std::uint64_t>(self, 0x4b8) = 0;
    F<std::uint8_t>(self, 0x48d) = 0;
}

// ===========================================================================
// 0x140298a90: LuaDialog element destructor (object size 0x4f0).
void LuaDialog_Destroy(u8p self) noexcept {
    sub_140297e00(self);
    sub_140007050(self + 0x4d0);
    StrFree(self + 0x4b0);
    StrFree(self + 0x490);
    sub_140293750(self + 0x3c0);
    {
        u8p end = F<u8p>(self, 0x3a8);
        u8p it = F<u8p>(self, 0x3a0);
        if (end != it) {
            for (; it != end; it += 0x118) {
                // std::map<string, ...> nodes (0x48 bytes) of the element
                u8p n = F<u8p>(it, 0xf8);
                while (n != nullptr) {
                    sub_1400b61f0(F<void*>(n, 0x18));
                    u8p left = F<u8p>(n, 0x10);
                    StrFree(n + 0x28);
                    sub_140af1ff0(n, 0x48);
                    n = left;
                }
            }
            it = F<u8p>(self, 0x3a0);
        }
        if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(F<u8p>(self, 0x3b0) - it));
    }
    StrFree(self + 0x378);
    StrFree(self + 0x358);
    StrFree(self + 0x2f0);
    StrFree(self + 0x2d0);
    u8p ent = F<u8p>(self, 0x2b8);
    if (ent != nullptr) {
        sub_1405f0550(ent);
        sub_140af1ff0(ent, 0xf8);
    }
    sub_140007050(self + 0x2a8);
    {
        u8p end = F<u8p>(self, 0x290);
        u8p it = F<u8p>(self, 0x288);
        if (end != it) {
            for (; it != end; it += 0x18) ResetEntityHolderPair(it);
            it = F<u8p>(self, 0x288);
        }
        if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(F<u8p>(self, 0x298) - it));
    }
    ent = F<u8p>(self, 0x280);
    if (ent != nullptr) {
        sub_1405f0550(ent);
        sub_140af1ff0(ent, 0xf8);
    }
    u8p v = F<u8p>(self, 0x268);
    if (v != nullptr) sub_140af1ff0(v, static_cast<std::uint64_t>(F<u8p>(self, 0x278) - v));
    v = F<u8p>(self, 0x250);
    if (v != nullptr) sub_140af1ff0(v, static_cast<std::uint64_t>(F<u8p>(self, 0x260) - v));
    {
        u8p* end = F<u8p*>(self, 0x228);
        u8p* it = F<u8p*>(self, 0x220);
        if (end != it) {
            for (; it != end; ++it) {
                u8p o = *it;
                if (o != nullptr) {
                    sub_140298a90(o);
                    sub_140af1ff0(o, 0x4f0);
                }
            }
            it = F<u8p*>(self, 0x220);
        }
        if (it != nullptr)
            sub_140af1ff0(it, static_cast<std::uint64_t>(F<u8p>(self, 0x230) - reinterpret_cast<u8p>(it)));
    }
    {
        u8p end = F<u8p>(self, 0x210);
        u8p it = F<u8p>(self, 0x208);
        if (end != it) {
            for (; it != end; it += 0x18) ResetEntityHolderPair(it);
            it = F<u8p>(self, 0x208);
        }
        if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(F<u8p>(self, 0x218) - it));
    }
    u8p holder = F<u8p>(self, 0x1f8);
    if (holder != nullptr) {
        u8p pe = F<u8p>(holder, 0);
        if (pe != nullptr) UnparentAndDeleteEntity(pe);
    }
    void* c = F<void*>(self, 0x200);
    F<std::uint64_t>(self, 0x1f8) = 0;
    F<std::uint64_t>(self, 0x200) = 0;
    if (c != nullptr) {
        sub_140001a90(c);
        void* c2 = *static_cast<void* volatile*>(static_cast<void*>(self + 0x200));
        if (c2 != nullptr) sub_140001a90(c2);
    }
    c = F<void*>(self, 0x1d0);
    if (c != nullptr) sub_1400057b0(c);
    c = F<void*>(self, 0x1c0);
    if (c != nullptr) sub_1400057b0(c);
    c = F<void*>(self, 0x1b0);
    if (c != nullptr) sub_1400057b0(c);
    using Mgr = void (*)(void*, void*, int);
    Mgr m = F<Mgr>(self, 0x198);
    if (m != nullptr) m(self + 0x188, self + 0x188, 3);
    c = F<void*>(self, 0x180);
    if (c != nullptr) sub_1400057b0(c);
    c = F<void*>(self, 0x170);
    if (c != nullptr) sub_1400057b0(c);
    c = F<void*>(self, 0x160);
    if (c != nullptr) sub_1400057b0(c);
    StrFree(self + 0xf0);
    StrFree(self + 0xd0);
    c = F<void*>(self, 0xc0);
    if (c != nullptr) sub_1400057b0(c);
    // boost::signals2 / boost::function members with restored vtables
    F<std::uintptr_t>(self, 0xa0) = GB_G(std::uintptr_t, 0x140d08a70) + 0x10;
    c = F<void*>(self, 0xb0);
    if (c != nullptr) sub_140001a90(c);
    F<std::uintptr_t>(self, 0x88) = GB_G(std::uintptr_t, 0x140d08a80) + 0x10;
    c = F<void*>(self, 0x98);
    if (c != nullptr) sub_140001a90(c);
    std::uintptr_t vt_af0 = GB_G(std::uintptr_t, 0x140d08af0);
    F<std::uintptr_t>(self, 0x70) = vt_af0 + 0x10;
    c = F<void*>(self, 0x80);
    if (c != nullptr) sub_140001a90(c);
    F<std::uintptr_t>(self, 0x58) = GB_G(std::uintptr_t, 0x140d08bf0) + 0x10;
    c = F<void*>(self, 0x68);
    if (c != nullptr) sub_140001a90(c);
    std::uintptr_t vt_b30 = GB_G(std::uintptr_t, 0x140d08b30);
    F<std::uintptr_t>(self, 0x40) = vt_b30 + 0x10;
    c = F<void*>(self, 0x50);
    if (c != nullptr) sub_140001a90(c);
    c = F<void*>(self, 0x38);
    F<std::uintptr_t>(self, 0x28) = vt_b30 + 0x10;
    if (c != nullptr) sub_140001a90(c);
    c = F<void*>(self, 0x20);
    F<std::uintptr_t>(self, 0x10) = vt_af0 + 0x10;
    if (c != nullptr) sub_140001a90(c);
    c = F<void*>(self, 0x8);
    if (c != nullptr) sub_140001a90(c);
}

// ===========================================================================
// 0x140299240: add a "BGRect<name>" background rect (gui_box_upwhite) behind
// a text entity, sized from its TextRender font height and scale.
void* LuaDialog_AddTextBackground(u8p self, u8p text_ent, std::uint32_t color) {
    float pos[2];
    sub_1405fa930(pos, text_ent);
    RawString tmp;
    tmp.p = tmp.buf;
    F<std::uint64_t>(tmp.buf, 0) = 0x646e655274786554ull;  // "TextRend"
    F<std::uint16_t>(tmp.buf, 8) = 0x7265;               // "er"
    tmp.buf[10] = 0;
    float h = pos[1];
    tmp.n = 10;
    OnUnwind gtmp{[&] { sub_140acf650(&tmp); }};
    u8p comp = static_cast<u8p>(sub_1405e98f0(text_ent, &tmp));
    gtmp.armed = false;
    StrFree(&tmp);
    float sc[2];
    if (comp != nullptr) {
        u8p app = static_cast<u8p>(sub_140008d50());
        tmp.p = tmp.buf;
        F<std::uint32_t>(tmp.buf, 0) = 0x746e6f66u;  // "font"
        tmp.buf[4] = 0;
        tmp.n = 4;
        gtmp.armed = true;
        u8p var = static_cast<u8p>(sub_1405cfad0(comp + 0x40, &tmp));
        if (F<std::uint32_t>(var, 0) == 0) {
            F<std::uint32_t>(var, 0) = 5;
            F<std::uint32_t>(var, 0x10) = 0;
            u8p sig = F<u8p>(var, 0x40);
            if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
        }
        u8p font = static_cast<u8p>(sub_14062d8d0(F<std::uint32_t>(var, 0x10), app + 0x2c0));
        sub_1405fac10(sc, text_ent);
        gtmp.armed = false;
        float sx = sc[0];
        std::int32_t lh = F<std::int16_t>(font, 0x12);
        StrFree(&tmp);
        float fh = static_cast<float>(lh) * sx;
        h = fh > h ? fh : h;
    }
    h = h + GB_G(float, 0x140c15314);
    float w = GB_G(float, 0x140c15318) + pos[0];
    sub_1405faaa0(sc, text_ent);
    float y0 = sc[1] - GB_G(float, 0x140c152c4);
    float x0 = sc[0] - GB_G(float, 0x140c15310);
    h = h + y0;
    w = w + x0;
    float rect[4] = {x0, y0, w, h};
    u8p bg = static_cast<u8p>(sub_1405f6de0(F<void*>(self, 0x248), rect, color));
    tmp.p = tmp.buf;
    sub_1400883a0(&tmp, F<const void*>(text_ent, 0x28), F<std::uint64_t>(text_ent, 0x30));
    {
        OnUnwind g2{[&] { sub_140acf650(&tmp); }};
        RawString* r = static_cast<RawString*>(sub_140acf670(&tmp, 0, 0, GB_GP(const char, 0x140c14f6a), 6));  // "BGRect"
        RawString nm;
        StrMoveConstruct(&nm, r);
        {
            OnUnwind g3{[&] { sub_140acf650(&nm); }};
            sub_140ad2440(bg + 0x28, &nm);
            g3.armed = false;
        }
        StrFree(&nm);
        g2.armed = false;
    }
    StrFree(&tmp);
    sub_1400f8280(bg, GB_GP(const char, 0x140c14f71), color);  // "game/gui_box_upwhite.rttex"
    sub_1405e9a20(F<void*>(self, 0x248), bg);
    return bg;
}


// ===========================================================================
// 0x140299a20: add the "Level N" / "(cur/max)" (or "(MAX!)") labels and the
// progress bar (outline + fill rects) for a level record (int[3] at
// rec+0x38: level, current, max; name string at rec+0x20).  `pos` (vec2)
// is advanced by the used height.
void LuaDialog_AddLevelProgress(u8p self, u8p rec, float* pos, float* bounds) {
    std::uint32_t font_a, font_b;
    float scale_a, scale_b;
    sub_1405f2ba0(&font_a, &scale_a, GB_G(float, 0x140c15694));
    sub_1405f2ba0(&font_b, &scale_b, GB_G(float, 0x140c15698));
    const std::int32_t* lv = F<const std::int32_t*>(rec, 0x38);
    std::int32_t level = lv[0];
    std::int32_t cur = lv[1];
    std::int32_t max = lv[2];
    const RawString* nsrc = F<const RawString*>(rec, 0x20);
    RawString name;
    name.p = name.buf;
    sub_1400883a0(&name, nsrc->p, nsrc->n);
    OnUnwind gName{[&] { sub_140acf650(&name); }};
    RawString xp;
    OnUnwind gXp{[&] { sub_140acf650(&xp); }};
    gXp.armed = false;
    std::uint8_t alloc_tmp;
    if (level > 99) {
        sub_140075c40(&xp, GB_GP(const char, 0x140c1533b), &alloc_tmp);  // "(MAX!)"
        gXp.armed = true;
    } else {
        RawString a, b, c, d, e;
        sub_140001520(&a, max);
        OnUnwind gA{[&] { sub_140acf650(&a); }};
        sub_140001520(&b, cur);
        OnUnwind gB{[&] { sub_140acf650(&b); }};
        RawString* r = static_cast<RawString*>(sub_140acf670(&b, 0, 0, GB_GP(const char, 0x140c15320), 1));  // "("
        StrMoveConstruct(&c, r);
        OnUnwind gC{[&] { sub_140acf650(&c); }};
        if (c.n == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140c15322));  // "basic_string::append"
        r = static_cast<RawString*>(sub_140ad2390(&c, GB_GP(const char, 0x140c15337), 1));  // "/"
        StrMoveConstruct(&d, r);
        OnUnwind gD{[&] { sub_140acf650(&d); }};
        sub_140077ea0(&e, &d, &a);
        OnUnwind gE{[&] { sub_140acf650(&e); }};
        if (e.n == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140c15322));
        r = static_cast<RawString*>(sub_140ad2390(&e, GB_GP(const char, 0x140c15339), 1));  // ")"
        StrMoveConstruct(&xp, r);
        gE.armed = false;
        gD.armed = false;
        gC.armed = false;
        gB.armed = false;
        gA.armed = false;
        StrFree(&e);
        sub_140acf650(&d);
        sub_140acf650(&c);
        sub_140acf650(&b);
        sub_140acf650(&a);
        gXp.armed = true;
    }
    RawString lvl;
    {
        RawString num;
        sub_140001520(&num, level);
        OnUnwind gNum{[&] { sub_140acf650(&num); }};
        RawString* r = static_cast<RawString*>(sub_140acf670(&num, 0, 0, GB_GP(const char, 0x140c15342), 6));  // "Level "
        StrMoveConstruct(&lvl, r);
        gNum.armed = false;
        StrFree(&num);
    }
    OnUnwind gLvl{[&] { sub_140acf650(&lvl); }};
    float out3[2];
    out3[1] = 0.0f;
    alignas(16) std::uint8_t st[0x50];
    F<std::uint64_t>(st, 0) = 0;
    F<std::uint64_t>(st, 8) = 0;
    std::memset(st + 0x10, 0, 0x40);
    sub_140252540(st);
    OnUnwind gSt{[&] { sub_14023a6f0(st); }};

    u8p app = static_cast<u8p>(sub_140008d50());
    void* font = sub_14062d8d0(font_a, app + 0x2c0);
    float out1[2] = {0.0f, 0.0f};
    sub_1405c8890(font, bounds, name.p, st, scale_a, out1);
    float x13 = out1[0];
    float x11 = out1[1];
    app = static_cast<u8p>(sub_140008d50());
    font = sub_14062d8d0(font_b, app + 0x2c0);
    float out2[2] = {0.0f, 0.0f};
    sub_1405c8890(font, bounds, xp.p, st, scale_b, out2);
    float x9 = out2[0];
    float x12 = out2[1];
    app = static_cast<u8p>(sub_140008d50());
    font = sub_14062d8d0(font_b, app + 0x2c0);
    out3[0] = 0.0f;
    sub_1405c8890(font, bounds, lvl.p, st, scale_b, out3);
    float x6 = out3[0];
    float sz[2];
    float x8, x7;
    {
        app = static_cast<u8p>(sub_140008d50());
        font = sub_14062d8d0(font_b, app + 0x2c0);
        float sc = scale_b;
        RawString t;
        sub_140075c40(&t, GB_GP(const char, 0x140c15349), &alloc_tmp);  // " "
        {
            OnUnwind gT{[&] { sub_140acf650(&t); }};
            sub_1405c8140(sz, font, &t, sc);
            gT.armed = false;
        }
        x8 = sz[0];
        StrFree(&t);
        app = static_cast<u8p>(sub_140008d50());
        font = sub_14062d8d0(font_b, app + 0x2c0);
        sc = scale_b;
        sub_140075c40(&t, GB_GP(const char, 0x140c1534b), &alloc_tmp);  // "XXXXXXXXXXXX"
        {
            OnUnwind gT{[&] { sub_140acf650(&t); }};
            sub_1405c8140(sz, font, &t, sc);
            gT.armed = false;
        }
        x7 = sz[0];
        StrFree(&t);
    }
    app = static_cast<u8p>(sub_140008d50());
    u8p fa = static_cast<u8p>(sub_14062d8d0(font_a, app + 0x2c0));
    float x0 = x9 + x7;
    float x2 = x8 + x8;
    float x10 = static_cast<float>(static_cast<std::int32_t>(F<std::int16_t>(fa, 0x12))) * scale_a;
    x11 = x11 + x12;
    x0 = x0 + x6;
    x0 = x0 + x2;
    float x1 = bounds[0] - x10;
    x0 = x0 > x13 ? x0 : x13;
    x0 = x0 + GB_G(float, 0x140c1569c);
    x1 = x1 < x0 ? x1 : x0;
    float lab_size[2] = {x1, x11};

    void* ents[3];
    const RawString* texts[3] = {&name, &xp, &lvl};
    const std::uint32_t fonts[3] = {font_a, font_b, font_b};
    const float* scales[3] = {&scale_a, &scale_b, &scale_b};
    const float one = GB_G(float, 0x140c15690);
    for (int i = 0; i < 3; ++i) {
        RawString s1;
        s1.p = s1.buf;
        sub_1400883a0(&s1, texts[i]->p, texts[i]->n);
        std::uint64_t pos_copy = F<std::uint64_t>(pos, 0);
        RawString t;
        std::uint8_t alloc2;
        {
            OnUnwind gS1{[&] { sub_140acf650(&s1); }};
            sub_140075c40(&t, GB_GP(const char, 0x140c15358), &alloc2);  // "label"
            float size_copy[2] = {lab_size[0], lab_size[1]};
            {
                OnUnwind gT{[&] { sub_140acf650(&t); }};
                ents[i] = sub_1405f6680(F<void*>(self, 0x248), t.p, t.n, &pos_copy, size_copy, &s1, one, 0);
                gT.armed = false;
            }
            gS1.armed = false;
        }
        StrFree(&t);
        StrFree(&s1);
        sub_1405f2600(ents[i], fonts[i], *scales[i]);
    }

    float ratio = one;
    if (level <= 99) ratio = static_cast<float>(cur) / static_cast<float>(max);
    float px = pos[0];
    float py = pos[1];
    float h1 = GB_G(float, 0x140c156a0) * x12;
    float th = GB_G(float, 0x140c156a4) * h1;
    float t = one < th ? th : one;
    float bpos[2] = {px, py};
    float bsize[2] = {x7, h1};
    void* outline = sub_1405f7010(F<void*>(self, 0x248), bpos, bsize, 0xff);
    float t2 = t + t;
    float fpos[2] = {px + t, py + t};
    float fsize[2] = {(x7 - t2) * ratio, h1 - t2};
    void* fill = sub_1405f7010(F<void*>(self, 0x248), fpos, fsize, 0xffffffffu);
    float v[2] = {px, py};
    sub_1405fab70(ents[0], v);
    float y = py + x10;
    v[1] = y;
    sub_1405fab70(ents[2], v);
    float xx = (x6 + x8) + px;
    float h4 = x12 * GB_G(float, 0x140c156a8);
    y = y + h4;
    v[0] = xx;
    v[1] = y;
    sub_1405fab70(outline, v);
    float ox = t + xx;
    float oy = t + y;
    v[0] = ox;
    v[1] = oy;
    sub_1405fab70(fill, v);
    float wx = x7 + x8;
    float wy = h4 + t;
    v[0] = wx + ox;
    v[1] = oy - wy;
    sub_1405fab70(ents[1], v);
    float s0[2], s2[2];
    sub_1405fa930(s0, ents[0]);
    float hy = s0[1];
    sub_1405fa930(s2, ents[2]);
    hy = hy + s2[1];
    hy = hy + pos[1];
    pos[1] = hy;
    gSt.armed = false;
    sub_14023a6f0(st);
    gLvl.armed = false;
    StrFree(&lvl);
    gXp.armed = false;
    StrFree(&xp);
    gName.armed = false;
    StrFree(&name);
}


// ===========================================================================
// 0x14029b230: add a labelled text-input row for a dialog element: label
// "label" with the element caption (rec->0x20 +0x20), a white box sized for
// inputLengthMax ('w' widths) and the "input_string|<name>" input entity
// configured through its InputTextRender component.  The input entity is
// appended to the vectors at +0x250 and +0x268; pos[1] advances by the row
// height.
void LuaDialog_AddTextInput(u8p self, u8p rec, float* pos, const float* bounds) {
    std::uint32_t font;
    float scale;
    sub_1405f2ba0(&font, &scale, GB_G(float, 0x140c156ac));
    const float ten = GB_G(float, 0x140c1569c);
    float y5 = pos[1] + GB_G(float, 0x140c156b0);
    float x = pos[0];
    u8p info = F<u8p>(rec, 0x20);
    RawString text;
    text.p = text.buf;
    x = x + ten;
    pos[1] = y5;
    sub_1400883a0(&text, F<const char*>(info, 0x20), F<std::uint64_t>(info, 0x28));
    float y = pos[1];
    y = y + sub_1405c47e0(GB_G(float, 0x140c156b0));
    RawString tmp;
    LocalLiteral(&tmp, "label", 5);
    void* label;
    {
        OnUnwind g1{[&] {
            sub_140acf650(&tmp);
            sub_140acf650(&text);
        }};
        label = sub_1405f63c0(F<void*>(self, 0x248), tmp.buf, 5, x, y, &text);
        g1.armed = false;
    }
    StrFree(&tmp);
    StrFree(&text);
    sub_1405f2600(label, font, scale);
    float sz[2];
    sub_1405fa930(sz, label);
    float lw = sz[0];
    std::int32_t maxlen = *F<std::int32_t*>(rec, 0x38);
    u8p app = static_cast<u8p>(sub_140008d50());
    void* fnt = sub_14062d8d0(font, app + 0x2c0);
    float cw;
    {
        F<std::uint16_t>(tmp.buf, 0) = 0x77;  // "w"
        tmp.p = tmp.buf;
        tmp.n = 1;
        float out[2];
        {
            OnUnwind g2{[&] { sub_140acf650(&tmp); }};
            sub_1405c8140(out, fnt, &tmp, scale);
            g2.armed = false;
        }
        cw = out[0];
        StrFree(&tmp);
    }
    float bx = lw + ten;
    float bw = static_cast<float>(*F<std::int32_t*>(rec, 0x38));
    float bmax = bounds[0];
    bx = bx + x;
    bw = bw * cw;
    float end = (bx + bw) + ten;
    if (end >= bmax) bw = (bmax - bx) - GB_G(float, 0x140c156ac);
    float box_w = bw + ten;
    float in_w = bw - ten;
    app = static_cast<u8p>(sub_140008d50());
    u8p f2 = static_cast<u8p>(sub_14062d8d0(font, app + 0x2c0));
    const float thirty = GB_G(float, 0x140c156b8);
    float h = static_cast<float>(static_cast<std::int32_t>(F<std::int16_t>(f2, 0x12)));
    h = h * scale;
    h = h * GB_G(float, 0x140c156b4);
    float bh = thirty < h ? h : thirty;
    float bpos[2] = {bx, pos[1]};
    float bsize[2] = {box_w, bh};
    u8p box = static_cast<u8p>(sub_1405f7010(F<void*>(self, 0x248), bpos, bsize, 0x9f7d27a0u));
    sub_1400f8280(box, GB_GP(const char, 0x140c1537e), 0xccb887ffu);  // "game/gui_box_white.rttex"
    info = F<u8p>(rec, 0x20);
    text.p = text.buf;
    sub_1400883a0(&text, F<const char*>(info, 0x40), F<std::uint64_t>(info, 0x48));
    info = F<u8p>(rec, 0x20);
    std::uint64_t nlen = F<std::uint64_t>(info, 8);
    const char* np = F<const char*>(info, 0);
    tmp.p = tmp.buf;
    tmp.buf[0] = 0;
    tmp.n = 0;
    void* input;
    {
        OnUnwind g3{[&] {
            sub_140acf650(&tmp);
            sub_140acf650(&text);
        }};
        sub_140ad2260(&tmp, nlen + 13);
        if (tmp.n + 0x800000000000000eull <= 0xc) sub_140b99a30(GB_GP(const char, 0x140c15322));  // "basic_string::append"
        sub_140ad2390(&tmp, GB_GP(const char, 0x140c15397), 13);                                  // "input_string|"
        if (0x7ffffffffffffffeull - tmp.n < nlen) sub_140b99a30(GB_GP(const char, 0x140c15322));
        sub_140ad2390(&tmp, np, nlen);
        input = sub_1405f69d0(box, tmp.p, tmp.n, GB_G(float, 0x140c156bc), 3.0f, &text, in_w, 0);
        g3.armed = false;
    }
    void* input_slot = input;
    StrFree(&tmp);
    StrFree(&text);
    sub_1405f2600(input, font, scale);
    LocalLiteral(&tmp, "InputTextRender", 15);
    u8p comp;
    {
        OnUnwind g4{[&] { sub_140acf650(&tmp); }};
        comp = static_cast<u8p>(sub_1405e98f0(input, &tmp));
        g4.armed = false;
    }
    StrFree(&tmp);
    u8p db = comp + 0x40;
    {
        tmp.p = tmp.buf;
        std::uint64_t len = 0x14;
        char* p = sub_140ad2550(&tmp, &len, 0);
        tmp.p = p;
        tmp.cap = len;
        F<std::uint32_t>(p, 0x10) = 0x64656465u;  // "eded"
        std::memcpy(p, GB_GP(const void, 0x140c156c0), 16);  // "truncateTextIfNe"
        tmp.p[len] = 0;
        tmp.n = len;
        SetIntVar(db, &tmp, 1);
    }
    LocalLiteral(&tmp, "borderColor", 11);
    SetIntVar(db, &tmp, 0);
    LocalLiteral(&tmp, "inputType", 9);
    SetIntVar(db, &tmp, 3);
    LocalLiteral(&tmp, "filtering", 9);
    SetIntVar(db, &tmp, 1);
    LocalLiteral(&tmp, "inputLengthMax", 14);
    SetIntVar(db, &tmp, static_cast<std::uint32_t>(maxlen));
    alignas(16) std::uint64_t zero2[2] = {0, 0};
    sub_1405f4700(input, zero2);
    void** e = F<void**>(self, 0x258);
    if (e == F<void**>(self, 0x260)) {
        sub_140120080(self + 0x250, &input_slot);
    } else {
        *e = input;
        F<void**>(self, 0x258) = e + 1;
    }
    e = F<void**>(self, 0x270);
    if (e == F<void**>(self, 0x278)) {
        sub_140120080(self + 0x268, &input_slot);
    } else {
        *e = input;
        F<void**>(self, 0x270) = e + 1;
    }
    pos[1] = bh + pos[1];
}


// ===========================================================================
// 0x14029bae0: create an "achieveIcon" entity (child of the page container
// +0x248) showing tile `icon` (column icon%16, row icon/16) of the
// achievement sheet "game/amorkolg.rttex" loaded through the cache path,
// at `pos`.  Row 7 icons are drawn at alpha 0.5.  Returns the entity or
// nullptr (logs "Error loading achievement icons").
void* LuaDialog_CreateAchievementIcon(u8p self, std::int32_t icon, const void* pos) {
    // Local file-load request: { u64; std::string; std::string; std::function }.
    alignas(16) std::uint8_t req[0x68];
    F<std::uint64_t>(req, 0) = 0x100000002ull;
    RawString* s1 = reinterpret_cast<RawString*>(req + 0x08);
    RawString* s2 = reinterpret_cast<RawString*>(req + 0x28);
    s1->p = s1->buf;
    s1->buf[0] = 0;
    s1->n = 0;
    s2->p = s2->buf;
    s2->buf[0] = 0;
    s2->n = 0;
    F<std::uint64_t>(req, 0x58) = 0;
    F<std::uint64_t>(req, 0x60) = 0;
    std::memset(req + 0x48, 0, 16);
    OnUnwind gReq{[&] { sub_14000dda0(req); }};
    RawString t50;
    sub_14030a6a0(&t50);
    StrMoveAssign(s1, &t50);
    StrFree(&t50);
    sub_14030a8b0(&t50);
    RawString t30;
    {
        OnUnwind g{[&] { sub_140acf650(&t50); }};
        if (t50.n + 0x8000000000000007ull <= 5) sub_140b99a30(GB_GP(const char, 0x140c15322));  // "basic_string::append"
        RawString* r = static_cast<RawString*>(sub_140ad2390(&t50, GB_GP(const char, 0x140c153a5), 6));  // "cache/"
        StrMoveConstruct(&t30, r);
        g.armed = false;
    }
    StrMoveAssign(s2, &t30);
    StrFree(&t30);
    StrFree(&t50);
    {
        using Mgr = void (*)(void*, void*, int);
        alignas(16) std::uint64_t old[4];
        std::memcpy(old, req + 0x48, 16);
        std::memset(req + 0x48, 0, 16);
        old[2] = F<std::uint64_t>(req, 0x58);
        old[3] = F<std::uint64_t>(req, 0x60);
        F<std::uint64_t>(req, 0x58) = GB_G(std::uint64_t, 0x140c156f0);  // &sub_1402b9080 (manager)
        F<void*>(req, 0x60) = reinterpret_cast<void*>(&sub_1402b9810);   // invoker
        Mgr m = reinterpret_cast<Mgr>(old[2]);
        if (m != nullptr) m(old, old, 3);
    }
    u8p app = static_cast<u8p>(sub_140008d50());
    u8p mgr = app + 0x810;
    t50.p = t50.buf;
    std::uint64_t len = 0x13;
    t50.p = sub_140ad2550(&t50, &len, 0);
    t50.cap = len;
    std::memcpy(t50.p, GB_GP(const void, 0x140c156e0), 16);  // "game/amorkolg.rt"
    F<std::uint32_t>(t50.p, 0xf) = 0x78657474u;              // "ttex"
    t50.p[len] = 0;
    t50.n = len;
    u8p tex;
    {
        OnUnwind g1{[&] { sub_140acf650(&t50); }};
        sub_1407926c0(&t30, &t50, req);
        {
            OnUnwind g2{[&] { sub_140acf650(&t30); }};
            tex = static_cast<u8p>(sub_1405d58c0(mgr, &t30, 0));
            g2.armed = false;
        }
        g1.armed = false;
    }
    StrFree(&t30);
    StrFree(&t50);
    u8p ent;
    if (tex == nullptr) {
        sub_140305160(GB_GP(const char, 0x140c153b0));  // "Error loading achievement icons"
        ent = nullptr;
    } else {
        std::int32_t w = F<std::int32_t>(tex, 0x24);
        u8p parent = F<u8p>(self, 0x248);
        std::int32_t tiles = w / 32;
        F<std::int32_t>(tex, 0x74) = tiles;
        F<std::int32_t>(tex, 0x78) = tiles;
        F<std::uint64_t>(tex, 0x7c) = 0x4200000042000000ull;
        ent = static_cast<u8p>(sub_140af2030(0xf8));
        {
            OnUnwind gDel{[&] { sub_140af1ff0(ent, 0xf8); }};
            LocalLiteral(&t50, "achieveIcon", 11);
            OnUnwind g1{[&] { sub_140acf650(&t50); }};
            sub_1405ea620(ent, &t50);
            gDel.armed = false;
            F<u8p>(ent, 0xd0) = parent;
            u8p nd = static_cast<u8p>(sub_140af2030(0x18));
            F<u8p>(nd, 0x10) = ent;
            sub_140ae6730(nd, parent + 0x48);
            g1.armed = false;
        }
        F<std::uint64_t>(parent, 0x58) += 1;
        StrFree(&t50);
        u8p comp = static_cast<u8p>(sub_140af2030(0x120));
        {
            OnUnwind g{[&] { sub_140af1ff0(comp, 0x120); }};
            sub_1406071a0(comp);
            g.armed = false;
        }
        sub_1405e92c0(ent, comp);
        if (F<std::uint8_t>(comp, 0xf8) != 0) {
            u8p old = F<u8p>(comp, 0xc8);
            F<std::uint8_t>(comp, 0xf8) = 0;
            if (old != nullptr) {
                auto del = GB_VCALL(void(void*), old, 0x8);
                if (reinterpret_cast<void*>(del) == reinterpret_cast<void*>(&sub_1405cda10)) {
                    F<std::uintptr_t>(old, 0) = GB_G(std::uintptr_t, 0x140d07e20) + 0x10;
                    sub_1405cd950(old);
                    sub_140af1ff0(old, 0x88);
                } else {
                    del(old);
                }
            }
        }
        F<u8p>(comp, 0xc8) = tex;
        F<std::uint8_t>(comp, 0xf8) = 0;
        sub_140607250(comp);
        sub_140607340(comp);
        sub_1405fab70(ent, pos);
        std::int32_t row = icon / 16;
        if (row == 7) {
            std::uint8_t alloc;
            sub_140075c40(&t50, GB_GP(const char, 0x140c153d0), &alloc);  // "alpha"
            {
                OnUnwind g{[&] { sub_140acf650(&t50); }};
                u8p var = static_cast<u8p>(sub_1405cfad0(ent + 0x78, &t50));
                u8p sig = F<u8p>(var, 0x40);
                F<std::uint32_t>(var, 0) = 1;
                F<std::uint32_t>(var, 0x10) = 0x3f000000u;  // 0.5f
                if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
                g.armed = false;
            }
            StrFree(&t50);
        }
        sub_1405ea280(ent, icon % 16, row);
    }
    gReq.armed = false;
    using Mgr = void (*)(void*, void*, int);
    Mgr m = F<Mgr>(req, 0x58);
    if (m != nullptr) m(req + 0x48, req + 0x48, 3);
    StrFree(s2);
    StrFree(s1);
    return ent;
}


// ===========================================================================
// 0x14029c600: add an achievement row: optional icon (rec->0x38[1], -1 =
// none) via 0x14029bae0, the title (rec->0x20 +0x00) and description
// (+0x20) labels, and for clickable rows (rec->0x38[2] != 0) the icon gets
// the name "<id>_button_", touch/button components and an OnButtonSelected
// slot bound to this dialog.  pos[1] advances by the used height.
void LuaDialog_AddAchievementRow(u8p self, u8p rec, float* pos, const float* bounds) {
    pos[1] = GB_G(float, 0x140c156b0) + pos[1];
    std::uint32_t font_a, font_b;
    float scale_a, scale_b;
    sub_1405f2ba0(&font_a, &scale_a, GB_G(float, 0x140c156ac));
    sub_1405f2ba0(&font_b, &scale_b, GB_G(float, 0x140c15698));
    RawString tmp;
    RawString title, desc;
    {
        u8p info = F<u8p>(rec, 0x20);
        tmp.p = tmp.buf;
        sub_1400883a0(&tmp, F<const char*>(info, 0), F<std::uint64_t>(info, 8));
        {
            OnUnwind g{[&] { sub_140acf650(&tmp); }};
            sub_14028cc60(&title, &tmp);
            g.armed = false;
        }
        StrFree(&tmp);
    }
    OnUnwind gTitle{[&] { sub_140acf650(&title); }};
    {
        u8p info = F<u8p>(rec, 0x20);
        tmp.p = tmp.buf;
        sub_1400883a0(&tmp, F<const char*>(info, 0x20), F<std::uint64_t>(info, 0x28));
        {
            OnUnwind g{[&] { sub_140acf650(&tmp); }};
            sub_14028cc60(&desc, &tmp);
            g.armed = false;
        }
        StrFree(&tmp);
    }
    OnUnwind gDesc{[&] { sub_140acf650(&desc); }};
    alignas(16) std::uint8_t st[0x50];
    F<std::uint64_t>(st, 0) = 0;
    F<std::uint64_t>(st, 8) = 0;
    std::memset(st + 0x10, 0, 0x40);
    sub_140252540(st);
    OnUnwind gSt{[&] { sub_14023a6f0(st); }};

    u8p app = static_cast<u8p>(sub_140008d50());
    void* font = sub_14062d8d0(font_a, app + 0x2c0);
    float o1[2] = {0.0f, 0.0f};
    sub_1405c8890(font, bounds, title.p, st, scale_a, o1);
    float x12 = o1[0];
    float x11 = o1[1];
    app = static_cast<u8p>(sub_140008d50());
    font = sub_14062d8d0(font_b, app + 0x2c0);
    float o2[2] = {0.0f, 0.0f};
    sub_1405c8890(font, bounds, desc.p, st, scale_b, o2);
    float x6 = o2[0];
    float x13 = o2[1];
    app = static_cast<u8p>(sub_140008d50());
    u8p fa = static_cast<u8p>(sub_14062d8d0(font_a, app + 0x2c0));
    float x7 = static_cast<float>(static_cast<std::int32_t>(F<std::int16_t>(fa, 0x12)));
    x7 = x7 * scale_a;
    app = static_cast<u8p>(sub_140008d50());
    u8p fb = static_cast<u8p>(sub_14062d8d0(font_b, app + 0x2c0));
    std::int16_t hb = F<std::int16_t>(fb, 0x12);
    float x14 = scale_b;
    const std::int32_t* info = F<const std::int32_t*>(rec, 0x38);
    float x9;
    std::int32_t align;
    if (info[0] == 5) {
        x9 = GB_G(float, 0x140c156d0) * bounds[0];
        align = 5;
    } else {
        x9 = GB_G(float, 0x140c1569c) + pos[0];
        align = 0;
    }
    float x8 = pos[1];
    float lpos[2] = {x9, x8};
    std::int32_t icon_id = info[1];
    u8p icon = nullptr;
    float lsize[2];
    {
        float m;
        if (icon_id == -1) {
            m = x6 > x12 ? x6 : x12;
            m = m + GB_G(float, 0x140c1569c);
        } else {
            float ip[2] = {lpos[0], lpos[1]};
            icon = static_cast<u8p>(sub_14029bae0(self, icon_id, ip));
            m = x6 > x12 ? x6 : x12;
            m = GB_G(float, 0x140c1569c) + m;
        }
        float avail = bounds[0] - x7;
        lsize[0] = avail < m ? avail : m;
        lsize[1] = x11 + x13;
    }
    void* lab[2];
    const RawString* texts[2] = {&title, &desc};
    const std::uint32_t fonts[2] = {font_a, font_b};
    const float* scales[2] = {&scale_a, &scale_b};
    for (int i = 0; i < 2; ++i) {
        tmp.p = tmp.buf;
        sub_1400883a0(&tmp, texts[i]->p, texts[i]->n);
        RawString nm;
        LocalLiteral(&nm, "label", 5);
        float sz[2] = {lsize[0], lsize[1]};
        float ps[2] = {lpos[0], lpos[1]};
        {
            OnUnwind gT{[&] { sub_140acf650(&tmp); }};
            OnUnwind gN{[&] { sub_140acf650(&nm); }};
            lab[i] = sub_1405f6680(F<void*>(self, 0x248), nm.buf, 5, ps, sz, &tmp, GB_G(float, 0x140c15690), 0);
            gN.armed = false;
            gT.armed = false;
        }
        StrFree(&nm);
        StrFree(&tmp);
        sub_1405f2600(lab[i], fonts[i], *scales[i]);
        sub_1405f2e60(lab[i], align);
    }
    if (icon != nullptr) {
        float sc[2];
        sc[0] = 1024.0f;
        float y = static_cast<float>(static_cast<std::int32_t>(hb));
        y = y * x14;
        y = y + x7;
        sc[1] = y;
        sub_1405f5c50(icon, sc, 1, 0);
        float isz[2];
        sub_1405fa930(isz, icon);
        float w = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
        w = w * GB_G(float, 0x140c156f8);
        std::int32_t wi = static_cast<std::int32_t>(w);
        float v = static_cast<float>(wi);
        v = v * GB_G(float, 0x140c156fc);
        v = v + isz[0];
        v = v + x9;
        float p[2] = {v, x8};
        sub_1405fab70(lab[0], p);
        x8 = x8 + x7;
        p[1] = x8;
        sub_1405fab70(lab[1], p);
        const std::int32_t* inf = F<const std::int32_t*>(rec, 0x38);
        if (inf[2] != 0) {
            RawString num;
            sub_140001520(&num, inf[1]);
            {
                OnUnwind gNum{[&] { sub_140acf650(&num); }};
                RawString* r = static_cast<RawString*>(sub_140acf670(&num, 0, 0, GB_GP(const char, 0x140c153d6), 8));  // "_button_"
                StrMoveConstruct(&tmp, r);
                {
                    OnUnwind gT{[&] { sub_140acf650(&tmp); }};
                    sub_140ad2440(icon + 0x28, &tmp);
                    gT.armed = false;
                }
                sub_140acf650(&tmp);
                gNum.armed = false;
            }
            sub_140acf650(&num);
            u8p c1 = static_cast<u8p>(sub_140af2030(0xd8));
            {
                OnUnwind g{[&] { sub_140af1ff0(c1, 0xd8); }};
                sub_1406160c0(c1);
                g.armed = false;
            }
            sub_1405e92c0(icon, c1);
            u8p c2 = static_cast<u8p>(sub_140af2030(0x128));
            {
                OnUnwind g{[&] { sub_140af1ff0(c2, 0x128); }};
                sub_1406026b0(c2);
                g.armed = false;
            }
            sub_1405e92c0(icon, c2);
            std::uint8_t alloc;
            sub_140075c40(&tmp, GB_GP(const char, 0x140c153df), &alloc);  // "OnButtonSelected"
            {
                OnUnwind gT{[&] { sub_140acf650(&tmp); }};
                u8p fn = static_cast<u8p>(sub_1405cff00(icon + 0x78, &tmp));
                struct {
                    void* f;
                    std::uint64_t z;
                    void* obj;
                } bind;
                bind.z = 0;
                bind.f = GB_G(void*, 0x140d04d40);
                bind.obj = self;
                alignas(16) std::uint8_t slot[0x40];
                sub_1402b9bc0(slot, &bind);
                {
                    OnUnwind gSlot{[&] { sub_1400040b0(slot); }};
                    void* conn[2];
                    sub_14008b3b0(conn, F<void*>(fn, 0x18), slot);
                    if (conn[1] != nullptr) sub_140001ae0(conn[1]);
                    gSlot.armed = false;
                }
                sub_1400040b0(slot);
                gT.armed = false;
            }
            sub_140acf650(&tmp);
        }
    }
    float s1[2], s2[2];
    sub_1405fa930(s1, lab[0]);
    float h = s1[1];
    sub_1405fa930(s2, lab[1]);
    h = h + s2[1];
    h = h + pos[1];
    pos[1] = h;
    gSt.armed = false;
    sub_14023a6f0(st);
    gDesc.armed = false;
    StrFree(&desc);
    gTitle.armed = false;
    StrFree(&title);
}


// ===========================================================================
// 0x14029d040: add an item / team-icon button for a dialog element whose
// rec->0x20 +0x60 holds the numeric id (-1: nothing).  id < -9 selects a
// team icon from "interface/flags/game_icons.rttex" (tile -10-id); ids in
// range of `items` (0x58-byte records) create an "item_icon" (framed when
// rec->0x20 +0x40 == "frame").  Named elements become "_button_<name>" /
// "input_checkicon|<name>" buttons (check icons also get checked/alpha and
// are pushed onto +0x268), optional count label (+0x80) and caption label
// (+0x20, or `override_text` when non-empty), "disabled" alpha, and the
// END_LIST layout rule.  pos (vec2) is updated.
void LuaDialog_AddItemButton(u8p self, u8p rec, float* pos, const float* bounds, u8p items,
                             const RawString* override_text) {
    std::int32_t id = sub_14077e310(F<const char*>(F<u8p>(rec, 0x20), 0x60));
    if (id == -1) return;
    std::uint32_t font_a, font_b;
    float scale_a, scale_b;
    sub_1405f2ba0(&font_a, &scale_a, GB_G(float, 0x140c15694));
    scale_a = GB_G(float, 0x140c15704) * scale_a;
    sub_1405f2ba0(&font_b, &scale_b, GB_G(float, 0x140c15698));
    u8p ent;
    void* ent_slot;
    RawString te0, tc0, ta0;
    if (id < -9) {
        alignas(16) std::uint8_t req[0x68];
        F<std::uint64_t>(req, 0) = 0x100000002ull;
        RawString* s1 = reinterpret_cast<RawString*>(req + 0x08);
        RawString* s2 = reinterpret_cast<RawString*>(req + 0x28);
        s1->p = s1->buf;
        s1->buf[0] = 0;
        s1->n = 0;
        s2->p = s2->buf;
        s2->buf[0] = 0;
        s2->n = 0;
        F<std::uint64_t>(req, 0x58) = 0;
        F<std::uint64_t>(req, 0x60) = 0;
        std::memset(req + 0x48, 0, 16);
        OnUnwind gReq{[&] { sub_14000dda0(req); }};
        sub_14030a6a0(&tc0);
        sub_140ad3540(s1, &tc0);
        sub_140acf650(&tc0);
        sub_14030a8b0(&tc0);
        {
            OnUnwind g{[&] { sub_140acf650(&tc0); }};
            void* r = sub_140ad0ee0(&tc0, GB_GP(const char, 0x140c153a5));  // "cache/"
            g.armed = false;
            sub_140ad27c0(&ta0, r);
        }
        sub_140ad3540(s2, &ta0);
        sub_140acf650(&ta0);
        sub_140acf650(&tc0);
        {
            using Mgr = void (*)(void*, void*, int);
            alignas(16) std::uint64_t old[4];
            std::memcpy(old, req + 0x48, 16);
            std::memset(req + 0x48, 0, 16);
            old[2] = F<std::uint64_t>(req, 0x58);
            old[3] = F<std::uint64_t>(req, 0x60);
            F<std::uint64_t>(req, 0x58) = GB_G(std::uint64_t, 0x140c15710);  // &sub_1402b90b0 (manager)
            F<void*>(req, 0x60) = reinterpret_cast<void*>(&sub_1402b9830);   // invoker
            Mgr m = reinterpret_cast<Mgr>(old[2]);
            if (m != nullptr) m(old, old, 3);
        }
        u8p app = static_cast<u8p>(sub_140008d50());
        u8p mgr = app + 0x810;
        std::uint8_t alloc;
        sub_140075c40(&tc0, GB_GP(const char, 0x140c15408), &alloc);  // "interface/flags/game_icons.rttex"
        u8p tex;
        {
            OnUnwind g1{[&] { sub_140acf650(&tc0); }};
            sub_1407926c0(&ta0, &tc0, req);
            {
                OnUnwind g2{[&] { sub_140acf650(&ta0); }};
                tex = static_cast<u8p>(sub_1405d58c0(mgr, &ta0, 0));
                g2.armed = false;
            }
            g1.armed = false;
        }
        sub_140acf650(&ta0);
        sub_140acf650(&tc0);
        if (tex == nullptr) {
            sub_140305160(GB_GP(const char, 0x140c15432));  // "Error loading team icons"
            gReq.armed = false;
            sub_14000dda0(req);
            return;
        }
        std::int32_t tiles = F<std::int32_t>(tex, 0x24) / 16;
        F<std::int32_t>(tex, 0x74) = tiles;
        F<std::int32_t>(tex, 0x78) = tiles;
        F<std::uint64_t>(tex, 0x7c) = 0x4180000041800000ull;
        sub_1405d73f0(tex);
        u8p parent = F<u8p>(self, 0x248);
        u8p e = static_cast<u8p>(sub_140af2030(0xf8));
        {
            OnUnwind gDel{[&] { sub_140af1ff0(e, 0xf8); }};
            sub_140075c40(&tc0, GB_GP(const char, 0x140c15429), &ta0);  // "teamIcon"
            OnUnwind g{[&] { sub_140acf650(&tc0); }};
            sub_1405ea620(e, &tc0);
            gDel.armed = false;
            ent = static_cast<u8p>(sub_1405e9280(parent, e));
            ent_slot = ent;
            g.armed = false;
        }
        sub_140acf650(&tc0);
        u8p comp = static_cast<u8p>(sub_140af2030(0x120));
        {
            OnUnwind g{[&] { sub_140af1ff0(comp, 0x120); }};
            sub_1406071a0(comp);
            g.armed = false;
        }
        sub_1405e92c0(ent, comp);
        if (F<std::uint8_t>(comp, 0xf8) != 0) {
            u8p old = F<u8p>(comp, 0xc8);
            F<std::uint8_t>(comp, 0xf8) = 0;
            if (old != nullptr) {
                auto del = GB_VCALL(void(void*), old, 0x8);
                if (reinterpret_cast<void*>(del) == reinterpret_cast<void*>(&sub_1405cda10)) {
                    F<std::uintptr_t>(old, 0) = GB_G(std::uintptr_t, 0x140d07e20) + 0x10;
                    sub_1405cd950(old);
                    sub_140af1ff0(old, 0x88);
                } else {
                    del(old);
                }
            }
        }
        F<u8p>(comp, 0xc8) = tex;
        F<std::uint8_t>(comp, 0xf8) = 0;
        if (F<std::int32_t>(tex, 0x18) != 2000000000 || F<std::uint64_t>(tex, 0x50) != 0) {
            LocalLiteral(&tc0, "size2d", 6);
            {
                OnUnwind g{[&] { sub_140acf650(&tc0); }};
                u8p var = static_cast<u8p>(sub_1405cfad0(F<u8p>(comp, 0x38) + 0x78, &tc0));
                const float* a = F<const float*>(comp, 0xa8);
                const float* b = reinterpret_cast<const float*>(F<u8p>(comp, 0xc8) + 0x7c);
                float a0 = a[0], a1 = a[1];
                float b0 = b[0], b1 = b[1];
                F<std::uint32_t>(var, 0) = 3;
                u8p sig = F<u8p>(var, 0x40);
                F<float>(var, 0x10) = a0 * b0;
                F<float>(var, 0x14) = a1 * b1;
                if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
                g.armed = false;
            }
            StrFree(&tc0);
        }
        sub_140607340(comp);
        sub_1405fab70(ent, pos);
        sub_1405ea280(ent, -10 - id, 0);
        gReq.armed = false;
        sub_14000dda0(req);
    } else {
        if (id < 0) return;
        std::int64_t span = static_cast<std::int64_t>(F<std::uint64_t>(items, 0x10) - F<std::uint64_t>(items, 0x8));
        std::uint64_t count = static_cast<std::uint64_t>(span >> 3) * 0xaf8af8af8af8af8bull;
        if (!(static_cast<std::uint64_t>(static_cast<std::uint32_t>(id)) < count)) return;
        std::int32_t frame = sub_140076850(F<u8p>(rec, 0x20) + 0x40, GB_GP(const char, 0x140c1544b)) ? 1 : 0;  // "frame"
        std::uint64_t pcopy = F<std::uint64_t>(pos, 0);
        sub_140075c40(&te0, GB_GP(const char, 0x140c15451), &ta0);  // "item_icon"
        {
            OnUnwind g{[&] { sub_140acf650(&te0); }};
            ent = static_cast<u8p>(sub_1402d2020(F<void*>(self, 0x248), te0.p, te0.n, items, id, &pcopy, frame));
            g.armed = false;
        }
        ent_slot = ent;
        sub_140acf650(&te0);
        if (ent == nullptr) return;
    }

    const std::int32_t* info = F<const std::int32_t*>(rec, 0x38);
    std::int32_t is_check = info[0];
    std::int32_t checked = info[1];
    u8p name = F<u8p>(rec, 0x20);
    u8p vars = ent + 0x78;
    bool do_vars = false;
    if (F<std::uint64_t>(name, 8) == 0) {
        if (is_check != 0) do_vars = true;
    } else {
        const char* prefix =
            is_check != 0 ? GB_GP(const char, 0x140c153f0) : GB_GP(const char, 0x140c153d6);  // "input_checkicon|" / "_button_"
        sub_140085a30(&te0, prefix, name);
        {
            OnUnwind g{[&] { sub_140acf650(&te0); }};
            sub_140ad2440(ent + 0x28, &te0);
            g.armed = false;
        }
        sub_140acf650(&te0);
        u8p c1 = static_cast<u8p>(sub_140af2030(0xd8));
        {
            OnUnwind g{[&] { sub_140af1ff0(c1, 0xd8); }};
            sub_1406160c0(c1);
            g.armed = false;
        }
        sub_1405e92c0(ent, c1);
        u8p c2 = static_cast<u8p>(sub_140af2030(0x128));
        {
            OnUnwind g{[&] { sub_140af1ff0(c2, 0x128); }};
            sub_1406026b0(c2);
            g.armed = false;
        }
        sub_1405e92c0(ent, c2);
        std::uint8_t alloc;
        if (is_check == 0) {
            sub_140075c40(&tc0, GB_GP(const char, 0x140c153df), &alloc);  // "OnButtonSelected"
            {
                OnUnwind gT{[&] { sub_140acf650(&tc0); }};
                u8p fn = static_cast<u8p>(sub_1405cff00(vars, &tc0));
                struct {
                    void* f;
                    std::uint64_t z;
                    void* obj;
                } bind;
                bind.z = 0;
                bind.f = GB_G(void*, 0x140d04d40);
                bind.obj = self;
                alignas(16) std::uint8_t slot[0x40];
                sub_1402b9bc0(slot, &bind);
                {
                    OnUnwind gSlot{[&] { sub_1400040b0(slot); }};
                    void* conn[2];
                    sub_14008b3b0(conn, F<void*>(fn, 0x18), slot);
                    if (conn[1] != nullptr) sub_140001ae0(conn[1]);
                    gSlot.armed = false;
                }
                sub_1400040b0(slot);
                gT.armed = false;
            }
            sub_140acf650(&tc0);
        } else {
            sub_140075c40(&ta0, GB_GP(const char, 0x140c153df), &alloc);  // "OnButtonSelected"
            {
                OnUnwind gA{[&] { sub_140acf650(&ta0); }};
                u8p fn = static_cast<u8p>(sub_1405cff00(vars, &ta0));
                alignas(16) std::uint8_t slot[0x40];
                std::memset(slot, 0, 0x20);
                alignas(16) std::uint64_t tfn[4];
                tfn[1] = GB_G(std::uint64_t, 0x140d04820);
                tfn[0] = GB_G(std::uint64_t, 0x140d09590) | 1;
                using BMgr = void (*)(void*, void*, int);
                auto destroy_fn = [](std::uint64_t vt, void* storage) {
                    if (vt != 0 && (vt & 1) == 0) {
                        BMgr m = *reinterpret_cast<BMgr*>(vt & ~1ull);
                        if (m != nullptr) m(storage, storage, 2);
                    }
                };
                {
                    OnUnwind g{[&] {
                        destroy_fn(tfn[0], &tfn[1]);
                        destroy_fn(F<std::uint64_t>(slot, 0x18), slot + 0x20);
                        sub_140078310(slot);
                    }};
                    sub_1400ab140(tfn, slot + 0x18);
                    g.armed = false;
                }
                destroy_fn(tfn[0], &tfn[1]);
                {
                    OnUnwind gSlot{[&] { sub_1400040b0(slot); }};
                    void* conn[2];
                    sub_14008b3b0(conn, F<void*>(fn, 0x18), slot);
                    if (conn[1] != nullptr) sub_140001ae0(conn[1]);
                    gSlot.armed = false;
                }
                sub_1400040b0(slot);
                gA.armed = false;
            }
            sub_140acf650(&ta0);
            do_vars = true;
        }
    }
    if (do_vars) {
        std::uint8_t alloc;
        sub_140075c40(&te0, GB_GP(const char, 0x140c1545b), &alloc);  // "checked"
        {
            OnUnwind g{[&] { sub_140acf650(&te0); }};
            u8p var = static_cast<u8p>(sub_1405cfad0(vars, &te0));
            u8p sig = F<u8p>(var, 0x40);
            F<std::uint32_t>(var, 0) = 5;
            F<std::uint32_t>(var, 0x10) = checked != 0 ? 1u : 0u;
            if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
            g.armed = false;
        }
        sub_140acf650(&te0);
        sub_140075c40(&te0, GB_GP(const char, 0x140c153d0), &alloc);  // "alpha"
        {
            OnUnwind g{[&] { sub_140acf650(&te0); }};
            u8p var = static_cast<u8p>(sub_1405cfad0(vars, &te0));
            float a = checked != 0 ? GB_G(float, 0x140c15690) : GB_G(float, 0x140c15700);
            u8p sig = F<u8p>(var, 0x40);
            F<std::uint32_t>(var, 0) = 1;
            F<float>(var, 0x10) = a;
            if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
            g.armed = false;
        }
        sub_140acf650(&te0);
        void** e = F<void**>(self, 0x270);
        if (F<void**>(self, 0x278) == e) {
            sub_140120080(self + 0x268, &ent_slot);
        } else {
            *e = ent;
            F<void**>(self, 0x270) = e + 1;
        }
    }

    // icon sizing
    u8p app = static_cast<u8p>(sub_140008d50());
    u8p fa = static_cast<u8p>(sub_14062d8d0(font_a, app + 0x2c0));
    float sc[2];
    sc[0] = 1024.0f;
    sc[1] = static_cast<float>(static_cast<std::int32_t>(F<std::int16_t>(fa, 0x12))) * scale_a;
    sub_1405f5c50(ent, sc, 1, 0);
    float isz[2];
    sub_1405fa930(isz, ent);
    u8p r15 = F<u8p>(rec, 0x20);
    if (F<std::uint64_t>(r15, 0x88) != 0) {
        std::int32_t cnt = sub_14077e310(F<const char*>(r15, 0x80));
        sub_140001520(&tc0, cnt);
        float y = isz[1] - sub_1405c47e0(GB_G(float, 0x140c15708));
        float x = isz[0] - sub_1405c4810(GB_G(float, 0x140c156b0));
        void* lab;
        {
            OnUnwind gC{[&] { sub_140acf650(&tc0); }};
            sub_140075c40(&te0, GB_GP(const char, 0x140c15463), &ta0);  // "Label"
            OnUnwind gE{[&] { sub_140acf650(&te0); }};
            lab = sub_1405f63c0(ent, te0.p, te0.n, x, y, &tc0);
            gE.armed = false;
            gC.armed = false;
        }
        sub_140acf650(&te0);
        sub_140acf650(&tc0);
        sub_1405f29c0(lab, 150);
        sub_1405f2600(lab, font_b, scale_b);
        sub_1405f2e60(lab, 7);
        r15 = F<u8p>(rec, 0x20);
    }
    u8p lab2;
    float lsx, lsy;
    if (F<std::uint64_t>(r15, 0x28) == 0) {
        lsy = 0.0f;
        lab2 = nullptr;
        lsx = 0.0f;
    } else {
        const char* sp;
        std::uint64_t sn;
        if (override_text->n != 0) {
            sn = override_text->n;
            ta0.p = ta0.buf;
            sp = override_text->p;
        } else {
            sn = F<std::uint64_t>(r15, 0x28);
            ta0.p = ta0.buf;
            sp = F<const char*>(r15, 0x20);
        }
        sub_1400883a0(&ta0, sp, sn);
        OnUnwind gA{[&] { sub_140acf650(&ta0); }};
        tc0.p = tc0.buf;
        sub_1400883a0(&tc0, ta0.p, ta0.n);
        float iw = isz[0];
        float x3;
        {
            OnUnwind gC{[&] { sub_140acf650(&tc0); }};
            float y7 = isz[1] + pos[1];
            x3 = GB_G(float, 0x140c156d0) * iw;
            x3 = x3 + pos[0];
            std::uint8_t alloc;
            sub_140075c40(&te0, GB_GP(const char, 0x140c15463), &alloc);  // "Label"
            OnUnwind gE{[&] { sub_140acf650(&te0); }};
            lab2 = static_cast<u8p>(sub_1405f63c0(F<void*>(self, 0x248), te0.p, te0.n, x3, y7, &tc0));
            gE.armed = false;
            gC.armed = false;
        }
        sub_140acf650(&te0);
        sub_140acf650(&tc0);
        sub_1405f29c0(lab2, 150);
        sub_1405f2600(lab2, font_b, scale_b);
        sub_1405f2fa0(lab2);
        float maxw = iw * GB_G(float, 0x140c15704);
        maxw = maxw - GB_G(float, 0x140c156b0);
        te0.p = te0.buf;
        sub_1400883a0(&te0, ta0.p, ta0.n);
        const float one = GB_G(float, 0x140c15690);
        float ratio;
        {
            OnUnwind gE{[&] { sub_140acf650(&te0); }};
            font_b = 0;
            scale_b = one;
            app = static_cast<u8p>(sub_140008d50());
            void* f = sub_14062d8d0(font_b, app + 0x2c0);
            float out[2];
            sub_1405c8140(out, f, &te0, scale_b);
            ratio = maxw / out[0];
            if (!(one >= ratio)) {
                font_b = 1;
                scale_b = one;
                app = static_cast<u8p>(sub_140008d50());
                f = sub_14062d8d0(font_b, app + 0x2c0);
                float out2[2];
                sub_1405c8140(out2, f, &te0, scale_b);
                maxw = maxw / out2[0];
                ratio = maxw;
            }
            gE.armed = false;
        }
        scale_b = ratio;
        sub_140acf650(&te0);
        sub_1405f2600(lab2, font_b, scale_b);
        float lsz[2];
        sub_1405fa930(lsz, lab2);
        lsx = lsz[0];
        lsy = lsz[1];
        if (override_text->n != 0) {
            std::uint8_t alloc;
            sub_140075c40(&tc0, GB_GP(const char, 0x140c15469), &alloc);  // "TextRender"
            {
                OnUnwind gC{[&] { sub_140acf650(&tc0); }};
                u8p comp = static_cast<u8p>(sub_1405e98f0(lab2, &tc0));
                sub_140075c40(&te0, GB_GP(const char, 0x140c15474), &alloc);  // "text"
                {
                    OnUnwind gE{[&] { sub_140acf650(&te0); }};
                    u8p var = static_cast<u8p>(sub_1405cfad0(comp + 0x40, &te0));
                    sub_140627e00(var, F<u8p>(rec, 0x20) + 0x20);
                    gE.armed = false;
                }
                gC.armed = false;
            }
            sub_140acf650(&te0);
            sub_140acf650(&tc0);
            sub_1405f2600(lab2, font_b, scale_b);
        }
        gA.armed = false;
        sub_140acf650(&ta0);
        r15 = F<u8p>(rec, 0x20);
    }
    if (sub_140076850(r15 + 0x40, GB_GP(const char, 0x140c15479))) {  // "disabled"
        std::uint8_t alloc;
        sub_140075c40(&te0, GB_GP(const char, 0x140c153d0), &alloc);  // "alpha"
        {
            OnUnwind g{[&] { sub_140acf650(&te0); }};
            u8p var = static_cast<u8p>(sub_1405cfad0(ent + 0x78, &te0));
            u8p sig = F<u8p>(var, 0x40);
            F<std::uint32_t>(var, 0) = 1;
            F<std::uint32_t>(var, 0x10) = 0x3e99999au;  // 0.3f
            if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
            g.armed = false;
        }
        sub_140acf650(&te0);
        r15 = F<u8p>(rec, 0x20);
    }
    std::uint64_t found = sub_140a3ac60(r15 + 0x20, GB_GP(const char, 0x140c15482), 0, 8);  // "END_LIST"
    float margin = sub_1405c4810(GB_G(float, 0x140c156ac));
    const float half = GB_G(float, 0x140c156d0);
    float px = pos[0];
    float isx = isz[0];
    float isy = isz[1];
    float py = pos[1];
    float bx = bounds[0];
    float hx = isx * half;
    float hl = half * lsx;
    float t5 = (hx + px) - hl;
    float x6 = px;
    if (0.0f > t5) x6 = px - t5;
    float avail = (bx - margin) - px;
    float w15 = isx * GB_G(float, 0x140c15704);
    float x7;
    float x2 = py;
    bool at_end;
    if (w15 > avail) {
        x6 = hl - hx;
        x7 = (isy + lsy) + py;
        if (found != ~0ull) {
            at_end = true;
        } else {
            x2 = (py + lsy) + isy;
            at_end = false;
        }
    } else if (found == ~0ull) {
        x7 = py;
        at_end = false;
    } else {
        x6 = hl - hx;
        x7 = (isy + lsy) + py;
        at_end = true;
    }
    float v[2];
    if (at_end) {
        float r = sub_1405c47e0(GB_G(float, 0x140c156bc));
        x2 = (py + lsy) + isy;
        float y0 = r + x7;
        float np[2] = {x6, y0};
        v[0] = x6;
        v[1] = x2;
        sub_1405fab70(ent, v);
        if (lab2 == nullptr) {
            std::memcpy(pos, np, 8);
            sub_1405eca70(ent);
        } else {
            v[0] = hx + x6;
            v[1] = x2 + isy;
            sub_1405fab70(lab2, v);
            std::memcpy(pos, np, 8);
            sub_1405eca70(ent);
            sub_1405eca70(lab2);
        }
        if (is_check != 0) F<std::uint64_t>(self, 0x270) -= 8;
        return;
    }
    float np[2] = {w15 + x6, x7};
    v[0] = x6;
    v[1] = x2;
    sub_1405fab70(ent, v);
    if (lab2 != nullptr) {
        v[0] = hx + x6;
        v[1] = x2 + isy;
        sub_1405fab70(lab2, v);
    }
    std::memcpy(pos, np, 8);
}

}  // namespace gt::ui

GB_HOOK(0x140299970, gt::ui::Record_Destroy99970)
GB_HOOK(0x14029b150, gt::ui::Record_Destroy9b150)
GB_HOOK(0x14029aed0, gt::ui::Record_Destroy9aed0)
GB_HOOK(0x14029ac90, gt::ui::Record_Destroy9ac90)
GB_HOOK(0x14029aaf0, gt::ui::DialogNode_SetSharedA)
GB_HOOK(0x14029a840, gt::ui::DialogNode_SetSharedB)
GB_HOOK(0x140299580, gt::ui::TransitionSettings_Init)
GB_HOOK(0x1402996d0, gt::ui::ConnectDialogFunction)
GB_HOOK(0x140297220, gt::ui::LuaDialog_PushPageLayer)
GB_HOOK(0x140297470, gt::ui::LuaDialog_FinishTransition)
GB_HOOK(0x1402979c0, gt::ui::LuaDialog_UpdateTransition)
GB_HOOK(0x140297e00, gt::ui::LuaDialog_Reset)
GB_HOOK(0x140298a90, gt::ui::LuaDialog_Destroy)
GB_HOOK(0x140299240, gt::ui::LuaDialog_AddTextBackground)
GB_HOOK(0x140299a20, gt::ui::LuaDialog_AddLevelProgress)
GB_HOOK(0x14029b230, gt::ui::LuaDialog_AddTextInput)
GB_HOOK(0x14029bae0, gt::ui::LuaDialog_CreateAchievementIcon)
GB_HOOK(0x14029c600, gt::ui::LuaDialog_AddAchievementRow)
GB_HOOK(0x14029d040, gt::ui::LuaDialog_AddItemButton)
