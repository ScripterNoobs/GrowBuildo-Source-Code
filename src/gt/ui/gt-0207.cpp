// Batch gt-0207 (work/batches.json index 206): gt-app functions
// 0x1402c6260..0x1402cc0cf, translated from rebuild-asm/text/chunks/1402c2ec0.asm
// (objdump in out/cache/text.dis) with the ida-full Hex-Rays output as a guide.
//
// Recurring inlined library code (kept inline here, exactly as in the binary):
//  * libstdc++ std::shared_ptr control block (_Sp_counted_base): vptr, use
//    count (+8), weak count (+0xc).  Lock (weak_ptr::lock) = CAS increment
//    unless 0, trap on INT_MAX; release = 64-bit fast path 0x100000001 ->
//    dispose/destroy, else atomic decrement -> sub_140077ce0
//    (_M_release_last_use_cold).  sub_1400057b0 is the out-of-line _M_release.
//  * boost::detail::sp_counted_base: release = dec +8 -> dispose (+0x10),
//    dec +0xc -> destroy (+0x18; when it is the default sub_1400014a0 the
//    binary calls the deleting destructor +8 directly).  sub_140001a90 is the
//    out-of-line release.
//  * boost::signals2 scoped_connection disconnect with garbage_collecting_lock
//    (auto_buffer<shared_ptr<void>, store_n_objects<10>>, 160 inline bytes).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                   // operator new(size_t)
void sub_140077ce0(void* cb);                              // _Sp_counted_base::_M_release_last_use_cold
void sub_1400057b0(void* cb);                              // _Sp_counted_base::_M_release
void sub_140001a90(void* cb);                              // boost sp_counted_base::release
void sub_1400014a0(void* cb);                              // boost sp_counted_base::destroy (default)
void sub_140006e40(void* conn);                            // scoped_connection disconnect/dtor helper
void sub_1400888e0(void* body, void* gc_lock);             // connection_body nolock_disconnect part
void* sub_140008d50();                                     // App singleton getter
void sub_140293ad0(void* obj);
std::uint8_t sub_1402939b0(void* obj);
void sub_140088ca0(void* p, void* arg);
std::uint8_t sub_1406bda60(void* p, std::uint64_t key);
void sub_1405ed160(void* self);                            // base destructor
std::uint64_t sub_1405d4b90(void* tex, std::uint8_t linear);
std::uint8_t sub_140a847f0(const void* ti, const void* other);  // std::type_info::operator==
void sub_140299970(void* obj);
void sub_1402bb0e0(void* dst, void* src);
void sub_140ae6750(void* node);                            // _List_node_base::_M_unhook
void sub_1405f0550(void* obj);
std::uint32_t sub_1400eeb70();
std::uint8_t sub_1400041d0(void* app);
void sub_140190230(void* dst, void* src);                  // weak_ptr copy (weak count +1)
void sub_1402bbcc0(void* functor);
void sub_1402bbd90(void* functor);
std::uint8_t sub_1406c1290(void* target, std::uint64_t key, void* a3, void* a4, void* fn5, void* fn6);
void sub_14008a950(void* dst_cb, void* src_cb);            // __shared_count operator=
void* sub_1402af2d0(void* self, std::uint8_t a, std::uint8_t b, std::uint8_t c);
void sub_14008c2e0(void* cb);                              // _M_weak_release
void* sub_1405cfad0(void* db, void* name);                 // VariantDB::GetVar(const std::string&)
void* sub_1405faaa0(float* out, void* ent);                // entity pos2d
void* sub_1405fa930(float* out, void* ent);                // entity size2d
void* sub_1405fac10(float* out, void* ent);                // entity scale2d
void sub_140075c40(void* str, const char* s, void* alloc); // std::string(const char*)
std::uint32_t sub_1405c4590(std::uint32_t color, std::uint32_t mod, float alpha);
void sub_14083d080(void* entry);
std::int32_t sub_14073eba0(void* entry, std::int32_t what);
void* sub_1401d0620(void* table, void* key);
void sub_140788c90(void* out_vec, void* obj, std::uint32_t index, float x, float y, float scale,
                   std::int32_t color, std::int32_t a6, std::int32_t flags, std::uint32_t mapped,
                   std::int32_t count_arg, float app_f, std::uint32_t special, std::int32_t found);
void* sub_1402c4920(void* obj, void* elem);
void sub_1405e01a0(void* tex, float x, float y, std::int32_t sub, std::int32_t v8, float* scale2,
                   std::int32_t v20, std::int32_t v18, std::int32_t z9, void* off, std::uint32_t b1c,
                   std::int32_t z12, std::uint64_t z13, void* extra);
void sub_1405d4650(void* special, float x, float y, float* scale2, std::int32_t v20, std::int32_t v18,
                   std::int32_t z7, float* xy, std::uint64_t z9);
void sub_1402c3af0(void* closure);
void sub_140001bd0(void* gc_lock);                         // garbage_collecting_lock dtor
void sub_140b6df20(void* gc_lock);                         // its auto_buffer dtor
void sub_140088500(void* variant);                         // void_shared_ptr_variant dtor
void sub_1400bd3b0(void* buffer, std::uint64_t size, std::uint64_t n);  // auto_buffer destroy_back_n
[[noreturn]] void sub_140b99880();                         // std::__throw_bad_array_new_length
[[noreturn]] void sub_140b99840();                         // std::__throw_bad_alloc
void sub_1400b83f0(void* ab, void* buffer, std::uint64_t cap);  // auto_buffer deallocate
void sub_140077da0(void* gc_lock, void* body);             // garbage_collecting_lock ctor
void sub_1402c74d0(void* obj, std::uint32_t index, float* pos, float scale, std::int32_t color,
                   std::int32_t a6, std::int32_t flags, std::int32_t a8, std::int32_t count_arg);
}

namespace gt::ui {
namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// ---- libstdc++ _Sp_counted_base -------------------------------------------
inline i32* UseCount(void* cb) { return &F<i32>(cb, 0x8); }

// weak_ptr::lock(): true when the use count was incremented.
inline bool SpLock(void* cb) {
    i32 count = __atomic_load_n(UseCount(cb), __ATOMIC_RELAXED);
    do {
        if (count == 0) return false;
    } while (!__atomic_compare_exchange_n(UseCount(cb), &count, count + 1, true, __ATOMIC_ACQ_REL,
                                          __ATOMIC_RELAXED));
    if (count == 0x7fffffff) __builtin_trap();
    return true;
}

// inline _M_release()
inline void SpRelease(void* cb) {
    if (F<u64>(cb, 0x8) == 0x100000001ull) {
        F<u64>(cb, 0x8) = 0;
        GB_VCALL(void(void*), cb, 0x10)(cb);
        GB_VCALL(void(void*), cb, 0x18)(cb);
    } else if (__atomic_sub_fetch(UseCount(cb), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(cb);
    }
}

// shared_ptr produced by weak_ptr::lock(); releases on every exit path (the
// original's landing pads call sub_1400057b0 and resume).
struct SpLockGuard {
    void* cb;
    ~SpLockGuard() {
        if (cb) SpRelease(cb);
    }
};

// ---- boost::detail::sp_counted_base ---------------------------------------
inline void BoostDestroy(void* cb, const void* default_destroy) {
    void* destroy = GB_FIELD(void*, *reinterpret_cast<void**>(cb), 0x18);
    if (destroy == default_destroy)
        GB_VCALL(void(void*), cb, 0x8)(cb);
    else
        reinterpret_cast<void (*)(void*)>(destroy)(cb);
}
inline const void* DefaultDestroy() { return reinterpret_cast<const void*>(&sub_1400014a0); }

inline void BoostWeakRelease(void* cb) {
    if (__atomic_sub_fetch(&F<i32>(cb, 0xc), 1, __ATOMIC_ACQ_REL) == 0) BoostDestroy(cb, DefaultDestroy());
}

// atomic_conditional_increment on the use count (no overflow trap).
inline bool BoostLock(void* cb) {
    i32 count = __atomic_load_n(UseCount(cb), __ATOMIC_RELAXED);
    do {
        if (count == 0) return false;
    } while (!__atomic_compare_exchange_n(UseCount(cb), &count, count + 1, true, __ATOMIC_ACQ_REL,
                                          __ATOMIC_RELAXED));
    return count != 0;
}

// garbage_collecting_lock<connection_body_base> on the stack
struct GcLock {
    u8 storage[160];
    u64 capacity;
    u8* buffer;
    u64 size;
    void* mutex;
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, mutex) == 0xb8);

// Inlined "if (shared_ptr<connection_body_base> body = weak.lock()) body->disconnect();"
// followed by the weak_ptr destructor.  weak count at `self + weak_off`, body
// pointer at `self + body_off`.  `inline_release` selects the inline release
// sequence used by 0x1402caf60 instead of the call to sub_140001a90 (same
// semantics).
inline void ScopedDisconnect(void* self, std::uintptr_t body_off, std::uintptr_t weak_off,
                             bool inline_release) {
    void* cb = F<void*>(self, weak_off);
    if (!cb) return;
    if (BoostLock(cb)) {
        void* body = F<void*>(self, body_off);
        if (!body) {
            sub_140001a90(cb);
        } else {
            GcLock lock;
            lock.mutex = body;
            lock.buffer = lock.storage;
            lock.capacity = 10;
            lock.size = 0;
            GB_VCALL(void(void*), body, 0x18)(body);  // lock()
            if (F<u8>(body, 0x18) != 0) {
                F<u8>(body, 0x18) = 0;
                sub_1400888e0(body, &lock);
            }
            GB_VCALL(void(void*), lock.mutex, 0x20)(lock.mutex);  // unlock()
            u8* buf = lock.buffer;
            if (buf) {
                if (lock.size != 0) {
                    u8* first = buf - 16;
                    u8* it = buf + (lock.size - 1) * 16;
                    if (first < it) {
                        do {
                            void* ecb = F<void*>(it, 0x8);
                            if (ecb && __atomic_sub_fetch(UseCount(ecb), 1, __ATOMIC_ACQ_REL) == 0) {
                                GB_VCALL(void(void*), ecb, 0x10)(ecb);
                                if (__atomic_sub_fetch(&F<i32>(ecb, 0xc), 1, __ATOMIC_ACQ_REL) == 0)
                                    BoostDestroy(ecb, GB_G(const void*, 0x140d05610));
                            }
                            it -= 16;
                        } while (first < it);
                        buf = lock.buffer;
                    }
                }
                if (lock.capacity > 10) sub_140af1ff0(buf, lock.capacity << 4);
            }
            if (inline_release) {
                if (__atomic_sub_fetch(UseCount(cb), 1, __ATOMIC_ACQ_REL) == 0) {
                    GB_VCALL(void(void*), cb, 0x10)(cb);
                    BoostWeakRelease(cb);
                }
            } else {
                sub_140001a90(cb);
            }
        }
    }
    void* wcb = F<void*>(self, weak_off);
    if (wcb) BoostWeakRelease(wcb);
}

inline void SetVtable(void* self, u64 refptr_va) {
    F<void*>(self, 0) = GB_G(char*, refptr_va) + 0x10;
}

// std::string member destructor (SSO buffer at +0x10)
inline void StrDtor(void* self, std::uintptr_t off) {
    char* p = F<char*>(self, off);
    if (p != reinterpret_cast<char*>(self) + off + 0x10) sub_140af1ff0(p, F<u64>(self, off + 0x10) + 1);
}

}  // namespace

// 0x1402cb550: std::function invoker body of a lambda whose captures live at
// *closure (C = capture block):
//   +0x00 owner object, +0x08 target, +0x10/+0x?? weak_ptr control block,
//   +0x18 world-ish object, +0x20/+0x28 weak_ptr<bool>{ptr, cb},
//   +0x30 expected id, +0x38/+0x40 weak_ptr pair, +0x48 key, +0x50, +0x70,
//   +0x90 flag.
namespace {
// std::function<...> object on the stack: _Any_data (16 bytes), manager, invoker.
struct StdFn {
    void* d0;
    void* d1;
    void* manager;
    void* invoker;
};
static_assert(sizeof(StdFn) == 0x20);
struct StdFnGuard {
    StdFn* f;
    ~StdFnGuard() {
        if (f->manager) reinterpret_cast<void (*)(void*, void*, i32)>(f->manager)(f, f, 3);
    }
};
struct WeakReleaseGuard {
    void* cb;
    ~WeakReleaseGuard() { sub_14008c2e0(cb); }
};
struct SpReleaseCallGuard {
    void* cb;
    ~SpReleaseCallGuard() { sub_1400057b0(cb); }
};
inline void WeakAddRef(void* cb) {
    if (__atomic_add_fetch(&F<i32>(cb, 0xc), 1, __ATOMIC_ACQ_REL) == 0) __builtin_trap();
}
}  // namespace

void sub_1402cb550(void** closure) {
    u8* c = static_cast<u8*>(closure[0]);
    void* cb = F<void*>(c, 0x28);
    if (!cb) return;
    if (!SpLock(cb)) return;
    if (*UseCount(cb) == 0 || F<u8*>(c, 0x20) == nullptr) {
        sub_1400057b0(cb);
        return;
    }
    u8 alive = *F<u8*>(c, 0x20);
    sub_1400057b0(cb);
    if (!alive) return;
    u8* w = F<u8*>(c, 0x18);
    u64* cur = F<u64*>(w, 0x1f8);
    if (!cur) return;
    u64 id = *cur;
    if (id != F<u64>(c, 0x30)) return;
    if (id == 0) return;
    if (F<u8>(w, 0x238) != 0) return;
    if (F<u64>(w, 0x2b8) != 0) return;
    if (F<u8>(w, 0x1f1) != 0) return;
    if (F<u64>(w, 0x1c8) != 0) return;
    u32 now = sub_1400eeb70();
    u8* w2 = F<u8*>(c, 0x18);
    if (now - F<u32>(w2, 0x478) < F<u32>(w2, 0x480)) return;
    if (F<u32>(w2, 0x2c8) != 0) {
        u32 now2 = sub_1400eeb70();
        if (now2 - F<u32>(F<u8*>(c, 0x18), 0x2c8) <= 0x18f) return;
    }
    if (sub_1400041d0(sub_140008d50())) return;
    void* cb2 = F<void*>(c, 0x10);
    if (!cb2) return;
    if (!SpLock(cb2)) return;
    SpReleaseCallGuard g2{cb2};
    if (*UseCount(cb2) == 0) return;
    void* target = F<void*>(c, 0x8);
    if (!target) return;
    if (F<u8>(c, 0x90) == 0) {
        StdFn fa{};
        StdFnGuard ga{&fa};
        StdFn fb{};
        StdFnGuard gb{&fb};
        void** p = static_cast<void**>(sub_140af2030(16));
        p[0] = F<void*>(c, 0x38);
        sub_140190230(p + 1, c + 0x40);
        fb.d0 = p;
        fb.manager = GB_G(void*, 0x140c19c00);
        fb.invoker = reinterpret_cast<void*>(&sub_1402bbcc0);
        sub_1406c1290(target, F<u64>(c, 0x48), c + 0x50, c + 0x70, &fb, &fa);
        return;
    }
    u8* owner = F<u8*>(c, 0);
    if (F<void*>(owner, 0x198) != nullptr &&
        !reinterpret_cast<u8 (*)(void*)>(F<void*>(owner, 0x1a0))(owner + 0x188))
        return;
    // std::shared_ptr<bool> sp = std::make_shared<bool>(false);
    u8* blk = static_cast<u8*>(sub_140af2030(0x18));
    F<u64>(blk, 0x8) = 0x100000001ull;
    u8* value = blk + 0x10;
    *value = 0;
    void* sp[2];
    sp[1] = blk;
    F<void*>(blk, 0) = GB_G(char*, 0x140d09120) + 0x10;
    sp[0] = value;
    SpReleaseCallGuard gsp{blk};
    WeakAddRef(blk);  // weak_ptr<bool> w = sp
    WeakReleaseGuard gw{blk};
    WeakAddRef(blk);  // lambda capture copy
    u8 ok;
    {
        WeakReleaseGuard gl{blk};
        StdFn fa;
        fa.manager = nullptr;
        fa.invoker = nullptr;
        fa.d0 = nullptr;
        fa.d1 = nullptr;
        void** pa = static_cast<void**>(sub_140af2030(16));
        pa[0] = value;
        pa[1] = blk;
        WeakAddRef(blk);
        fa.d0 = pa;
        StdFnGuard ga{&fa};
        fa.manager = GB_G(void*, 0x140c19c08);
        fa.invoker = reinterpret_cast<void*>(&sub_1402bbd90);
        StdFn fb;
        fb.manager = nullptr;
        fb.invoker = nullptr;
        fb.d0 = nullptr;
        fb.d1 = nullptr;
        u64* pb = static_cast<u64*>(sub_140af2030(16));
        u64 wp0 = F<u64>(c, 0x38);
        u64 wcb = F<u64>(c, 0x40);
        pb[0] = wp0;
        pb[1] = wcb;
        if (wcb) WeakAddRef(reinterpret_cast<void*>(wcb));
        fb.d0 = pb;
        StdFnGuard gb{&fb};
        fb.manager = GB_G(void*, 0x140c19c00);
        fb.invoker = reinterpret_cast<void*>(&sub_1402bbcc0);
        ok = sub_1406c1290(target, F<u64>(c, 0x48), c + 0x50, c + 0x70, &fb, &fa);
    }
    if (ok) {
        u8* o = F<u8*>(c, 0);
        F<void*>(o, 0x178) = value;
        sub_14008a950(o + 0x180, &sp[1]);
        sub_1402af2d0(F<void*>(c, 0), 0, 0, 0);
        u8* o2 = F<u8*>(c, 0);
        u64* cur2 = F<u64*>(o2, 0x1f8);
        if (cur2 && *cur2 != 0) ok = F<u8>(o2, 0x238);
        *value = ok;
    }
}


// ---- 0x1402c8030 -----------------------------------------------------------
namespace {
// std::string on the stack (GCC __cxx11 layout); destroyed inline like the
// original's normal paths (its landing pads use sub_140acf650).
struct LocalStr {
    char* p;
    u64 len;
    char buf[16];
    LocalStr() = default;
    LocalStr(const LocalStr&) = delete;
    ~LocalStr() {
        if (p != buf) sub_140af1ff0(p, *reinterpret_cast<u64*>(buf) + 1);
    }
};
static_assert(sizeof(LocalStr) == 0x20);

inline void InitShort(LocalStr& s, const char* lit, u64 n) {
    s.p = s.buf;
    for (u64 i = 0; i < n; ++i) s.buf[i] = lit[i];
    s.buf[n] = 0;
    s.len = n;
}

// Variant (Proton): type at +0, value at +0x10, sig_onchanged at +0x40.
inline void* GetVar(void* db, LocalStr* name) { return sub_1405cfad0(db, name); }

// Variant::GetUINT32()-style accessor used inline: type 0 -> becomes `type`
// (value cleared, change signal fired); returns the 32-bit value.
inline u32 VarU32(void* v, u32 type) {
    if (F<u32>(v, 0) == 0) {
        F<u32>(v, 0) = type;
        F<u32>(v, 0x10) = 0;
        void* sig = F<void*>(v, 0x40);
        if (!sig) return 0;
        sub_140088ca0(F<void*>(sig, 0x8), v);
    }
    return F<u32>(v, 0x10);
}
inline float VarFloat(void* v) {
    if (F<u32>(v, 0) == 0) {
        F<u32>(v, 0) = 1;
        F<u32>(v, 0x10) = 0;
        void* sig = F<void*>(v, 0x40);
        if (!sig) return 0.0f;
        sub_140088ca0(F<void*>(sig, 0x8), v);
    }
    return F<float>(v, 0x10);
}
}  // namespace

// Draw callback: reads "visible", "alpha", "colorMod", "color" and "rotation"
// from the entity's VariantDB (+0x78 of entity self+0x38) and renders via
// sub_1402c74d0.  ev: Variant holding a CL_Vec2f offset (type 3).
void sub_1402c8030(void* self, void* ev) {
    u8* ent = F<u8*>(self, 0x38);
    if (F<u32>(ev, 0) == 0) {
        void* sig = F<void*>(ev, 0x40);
        F<u32>(ev, 0) = 3;
        F<u64>(ev, 0x10) = 0;
        if (sig) sub_140088ca0(F<void*>(sig, 0x8), ev);
    }
    float pos[2];
    sub_1405faaa0(pos, ent);
    void* db = ent + 0x78;
    float ev_y = F<float>(ev, 0x14);
    float ev_x = F<float>(ev, 0x10);
    float pos_y = pos[1];
    float pos_x = pos[0];
    float alpha;
    {
        LocalStr s_visible;
        InitShort(s_visible, "visible", 7);
        void* v = GetVar(db, &s_visible);
        if (VarU32(v, 5) == 0) return;
        LocalStr s_alpha;
        InitShort(s_alpha, "alpha", 5);
        v = GetVar(db, &s_alpha);
        alpha = VarFloat(v);
    }
    if (GB_G(const float, 0x140c19bc0) >= alpha) return;  // 0.01f
    u32 color_mod;
    u32 color;
    {
        LocalStr s70;
        u8 a70;
        sub_140075c40(&s70, GB_GP(const char, 0x140c18bef), &a70);  // "alpha"
        alpha = VarFloat(GetVar(db, &s70));
        LocalStr s90;
        u8 a90;
        sub_140075c40(&s90, GB_GP(const char, 0x140c18bf5), &a90);  // "colorMod"
        color_mod = VarU32(GetVar(db, &s90), 5);
        LocalStr sb0;
        u8 ab0;
        sub_140075c40(&sb0, GB_GP(const char, 0x140c18bfe), &ab0);  // "color"
        color = VarU32(GetVar(db, &sb0), 5);
    }
    u32 final_color = sub_1405c4590(color, color_mod, alpha);
    if (static_cast<u8>(final_color) == 0) return;
    float y = ev_y + pos_y;
    float size[2];
    sub_1405fa930(size, ent);
    if (!(y >= -size[1])) {
        LocalStr s_rot;
        sub_140075c40(&s_rot, GB_GP(const char, 0x140c18c04), &size);  // "rotation"
        void* v = GetVar(db, &s_rot);
        if (F<u32>(v, 0) == 0) {
            void* sig = F<void*>(v, 0x40);
            F<u32>(v, 0) = 1;
            F<u32>(v, 0x10) = 0;
            if (!sig) return;
            sub_140088ca0(F<void*>(sig, 0x8), v);
        }
        if (F<float>(v, 0x10) == 0.0f) return;
    }
    float p[2] = {pos_x + ev_x, y};
    float scale2[2];
    sub_1405fac10(scale2, ent);
    float scale = scale2[0];
    if (F<u8>(self, 0xa4) != 0) {
        float s = scale * GB_G(const float, 0x140c19be0);  // 0.8f
        float k = s * GB_G(const float, 0x140c19b10);      // 32.0f
        float sz[2];
        sub_1405fa930(sz, ent);
        const float* half = GB_GP(const float, 0x140c19bf0);  // {0.5f, 0.5f}
        float nx = (sz[0] - k) * half[0] + p[0];
        float ny = (sz[1] - k) * half[1] + p[1];
        u8* list = F<u8*>(self, 0x98);
        u64 idx = F<u32>(self, 0xa0);
        u8* begin = F<u8*>(list, 0x8);
        u64 count = static_cast<u64>((F<u8*>(list, 0x10) - begin) >> 3) * 0xaf8af8af8af8af8bull;
        p[0] = nx;
        p[1] = ny;
        scale = s;
        if (idx < count) sub_14083d080(begin + idx * 0x118);
    }
    float arg[2] = {p[0], p[1]};
    sub_1402c74d0(F<void*>(self, 0x98), F<u32>(self, 0xa0), arg, scale, static_cast<i32>(final_color), -1, 2,
                  F<i32>(self, 0xa8), 0);
}


// ---- 0x1402c74d0 -----------------------------------------------------------
namespace {
// Closure of the "draw the item count label once" lambda (operator() is
// sub_1402c3af0); the binary inlines the same body at the special elements.
struct CountLabelClosure {
    u8* drawn;
    void* obj;
    u32* index;
    float* pos;
    float* scale;
    i32* flags;
    i32* count_arg;
};
static_assert(sizeof(CountLabelClosure) == 0x38);

// Render element produced by sub_140788c90 (stride 0x28).
struct RenderElem {
    i32 type;       // +0x00
    i32 sub;        // +0x04
    i32 v8;         // +0x08
    float x;        // +0x0c
    float y;        // +0x10
    float s;        // +0x14
    i32 v18;        // +0x18
    u8 b1c;         // +0x1c
    u8 pad1d[3];
    i32 v20;        // +0x20
    u8 pad24[4];
};
static_assert(sizeof(RenderElem) == 0x28);
static_assert(offsetof(RenderElem, v20) == 0x20);

struct ElemVector {
    RenderElem* begin;
    RenderElem* end;
    RenderElem* cap;
    ~ElemVector() {
        if (begin) sub_140af1ff0(begin, reinterpret_cast<u8*>(cap) - reinterpret_cast<u8*>(begin));
    }
};

inline u64 EntryCount(void* obj) {
    u8* b = F<u8*>(obj, 0x8);
    return static_cast<u64>((F<u8*>(obj, 0x10) - b) >> 3) * 0xaf8af8af8af8af8bull;  // / 280
}

inline bool IsCountLabelElem(const RenderElem* e) {
    if (e->type == 0x12) return e->sub == 0x14;
    if (e->type == 0x12de) return e->sub == 7;
    return false;
}

inline void DrawGenericElem(void* obj, RenderElem* e) {
    void* tex = sub_1402c4920(obj, e);
    if (!tex) return;
    if (F<i32>(tex, 0x18) == 2000000000 && F<u64>(tex, 0x50) == 0) return;
    u64 extra[2] = {0, 0};
    u64 off = 0;
    float sv[2] = {e->s, e->s};
    sub_1405e01a0(tex, e->x, e->y, e->sub, e->v8, sv, e->v20, e->v18, 0, &off, e->b1c, 0, 0, extra);
}
}  // namespace

// Renders an inventory/trade slot entry `index` of `obj` (vector of 280-byte
// entries at +8) at *pos with `scale`.  Shared body of 0x1402c74d0 and
// 0x1402c8710 (the latter fixes a6 = -1, flags = 2, a8 = 0).
namespace {
inline void DrawSlotImpl(void* obj, u32 index, float* pos, float scale, i32 color, i32 a6, i32 flags,
                         i32 a8, i32 count_arg) {
    u8 drawn = 0;
    CountLabelClosure closure{&drawn, obj, &index, pos, &scale, &flags, &count_arg};
    u8* app = static_cast<u8*>(sub_140008d50());
    u8 is_4a = 0;
    if (static_cast<u64>(index) < EntryCount(obj))
        is_4a = sub_14073eba0(F<u8*>(obj, 0x8) + static_cast<u64>(index) * 0x118, 4) == 0x4a;
    u8* node = F<u8*>(app, 0xed80);
    float app_f = F<float>(app, 0x32e8);
    void* special = nullptr;
    u32 mapped = 0;
    u8 have_special = 0;
    i32 found = 0;
    if (node) {
        u8* header = app + 0xed78;
        i32 key = F<i32>(app, 0xedb8);
        u8* cand = header;
        do {
            u8* l = F<u8*>(node, 0x10);
            u8* r = F<u8*>(node, 0x18);
            if (key > F<i32>(node, 0x20)) {
                node = r;
            } else {
                cand = node;
                node = l;
            }
        } while (node);
        if (cand != header && F<i32>(cand, 0x20) <= key) {
            mapped = F<u32>(cand, 0x30);
            found = 1;
            if (is_4a) {
                special = sub_1401d0620(app + 0x2220, cand + 0x28);
                have_special = special != nullptr;
            }
        }
    }
    if (a8 != 0) mapped = static_cast<u32>(a8);
    ElemVector elems;
    drawn = 0;
    sub_140788c90(&elems, obj, index, pos[0], pos[1], scale, color, a6, flags, mapped, count_arg, app_f,
                  have_special, found);
    RenderElem* it = elems.begin;
    RenderElem* end = elems.end;
    if (it != end) {
        if (special) {
            do {
                if (IsCountLabelElem(it)) sub_1402c3af0(&closure);
                if (it->type == -4) {
                    float sv[2] = {it->s, it->s};
                    float xy[2] = {it->x, it->y};
                    sub_1405d4650(special, it->x, it->y, sv, it->v20, it->v18, 0, xy, 0);
                } else {
                    DrawGenericElem(obj, it);
                }
                ++it;
            } while (it != end);
        } else {
            do {
                if (IsCountLabelElem(it)) sub_1402c3af0(&closure);
                if (it->type != -4) DrawGenericElem(obj, it);
                ++it;
            } while (it != end);
        }
    }
    if (elems.begin)
        sub_140af1ff0(elems.begin, reinterpret_cast<u8*>(elems.cap) - reinterpret_cast<u8*>(elems.begin));
    elems.begin = nullptr;
    sub_1402c3af0(&closure);
}
}  // namespace

void sub_1402c74d0(void* obj, u32 index, float* pos, float scale, i32 color, i32 a6, i32 flags,
                   i32 a8, i32 count_arg) {
    DrawSlotImpl(obj, index, pos, scale, color, a6, flags, a8, count_arg);
}

// 0x1402c8710: same as 0x1402c74d0 with a6 = -1, flags = 2 (count label
// suppressed), no mapped-value override.
void sub_1402c8710(void* obj, u32 index, float* pos, float scale, i32 color, i32 count_arg) {
    DrawSlotImpl(obj, index, pos, scale, color, -1, 2, 0, count_arg);
}


// ---- 0x1402ca190 -----------------------------------------------------------
// boost::signals2::detail::slot_call_iterator_t<...>::lock_next_callable()
// with the slot_call_iterator_cache (tracked_ptrs auto_buffer<void_shared_ptr_variant,
// store_n_objects<10>> at cache+8: capacity +0xf8, buffer +0x100, size +0x108;
// connected_slot_count +0x118, disconnected_slot_count +0x11c, active_slot +0x120)
// and connection_body::nolock_grab_tracked_objects inlined.
namespace {
// boost::variant<shared_ptr<void>, foreign_void_shared_ptr> (and the tracked
// weak variant with three alternatives): which (backup-encoded) + storage.
struct SpVariant {
    i32 which;
    u32 pad;
    void* p0;
    void* p1;
};
static_assert(sizeof(SpVariant) == 0x18);
inline i32 Which(i32 w) { return w ^ (w >> 31); }
inline bool IsFirst(i32 w) { return w == (w >> 31); }

// boost sp_counted_base::release (inline form; destroy compared with `dflt`)
inline void BoostReleaseCmp(void* cb, const void* dflt) {
    if (__atomic_sub_fetch(UseCount(cb), 1, __ATOMIC_ACQ_REL) == 0) {
        GB_VCALL(void(void*), cb, 0x10)(cb);
        if (__atomic_sub_fetch(&F<i32>(cb, 0xc), 1, __ATOMIC_ACQ_REL) == 0) BoostDestroy(cb, dflt);
    }
}

// variant copy-construct used by auto_buffer push_back / reallocation
inline void VariantCopy(SpVariant* d, const SpVariant* s) {
    if (IsFirst(s->which)) {
        d->p0 = s->p0;
        void* pn = s->p1;
        i32 w = 0;
        d->p1 = pn;
        if (pn) {
            __atomic_add_fetch(UseCount(pn), 1, __ATOMIC_ACQ_REL);
            w = Which(s->which);
        }
        d->which = w;
    } else {
        d->p0 = GB_VCALL(void*(void*), s->p0, 0x10)(s->p0);  // clone()
        d->which = Which(s->which);
    }
}

struct GcLockGuard {
    GcLock* lock;
    int state;  // 0 nothing, 1 buffer only, 2 locked
    ~GcLockGuard() {
        if (state == 2)
            sub_140001bd0(lock);
        else if (state == 1 && lock->buffer)
            sub_140b6df20(lock);
    }
};
struct VariantGuard {
    SpVariant* v;
    ~VariantGuard() {
        if (v) sub_140088500(v);
    }
};
struct ForeignTmpGuard {
    void* p;
    ~ForeignTmpGuard() {
        if (p) GB_VCALL(void(void*), p, 0x8)(p);
    }
};
}  // namespace

void sub_1402ca190(void* self) {
    u8*& iter = F<u8*>(self, 0x0);
    u8*& callable = F<u8*>(self, 0x18);
    if (callable == iter) return;
    GcLock lock;
    GcLockGuard lg{&lock, 0};
    if (iter != F<u8*>(self, 0x8)) {
        for (;;) {
            {
                u8* cache = F<u8*>(self, 0x10);
                u64 n = F<u64>(cache, 0x108);
                if (n) {
                    sub_1400bd3b0(F<void*>(cache, 0x100), n, n);
                    F<u64>(cache, 0x108) -= n;
                }
            }
            u8* body0 = F<u8*>(iter, 0x10);
            lock.capacity = 10;
            lock.size = 0;
            lock.buffer = lock.storage;
            lock.mutex = body0;
            lg.state = 1;
            GB_VCALL(void(void*), body0, 0x18)(body0);  // lock()
            lg.state = 2;
            u8* c = F<u8*>(self, 0x10);
            u8* b = F<u8*>(iter, 0x10);
            u8** vec = F<u8**>(b, 0x20);
            if (vec && vec[0] != vec[1]) {
                SpVariant* t = reinterpret_cast<SpVariant*>(vec[0]);
                for (;;) {
                    SpVariant locked;
                    i32 w = Which(t->which);
                    if (w == 1) {
                        void* pn = t->p1;
                        void* px = nullptr;
                        if (pn) {
                            if (BoostLock(pn))
                                px = t->p0;
                            else
                                pn = nullptr;
                        }
                        locked.p0 = px;
                        locked.p1 = pn;
                        locked.which = 0;
                    } else if (w == 2) {
                        void* impl = t->p0;
                        ForeignTmpGuard tmp{nullptr};
                        GB_VCALL(void(void**, void*), impl, 0x10)(&tmp.p, impl);  // lock()
                        locked.p0 = GB_VCALL(void*(void*), tmp.p, 0x10)(tmp.p);  // clone()
                        locked.which = 1;
                    } else {
                        locked.which = 0;
                        locked.p0 = nullptr;
                        locked.p1 = nullptr;
                    }
                    VariantGuard vg{&locked};
                    // expired_weak_ptr_visitor
                    u8 expired;
                    w = Which(t->which);
                    if (w == 2) {
                        expired = GB_VCALL(u8(void*), t->p0, 0x18)(t->p0);
                    } else {
                        void* pn = t->p1;
                        expired = !pn || *UseCount(pn) == 0;
                    }
                    if (expired) {
                        if (F<u8>(b, 0x18) != 0) {
                            F<u8>(b, 0x18) = 0;
                            sub_1400888e0(b, &lock);
                        }
                        vg.v = nullptr;
                        if (IsFirst(locked.which)) {
                            if (locked.p1) sub_140001a90(locked.p1);
                        } else if (locked.p0) {
                            GB_VCALL(void(void*), locked.p0, 0x8)(locked.p0);
                        }
                        break;
                    }
                    // cache->tracked_ptrs.push_back(locked)
                    u64 size = F<u64>(c, 0x108);
                    SpVariant* buf;
                    if (size == F<u64>(c, 0xf8)) {
                        u64 nc = size + 1;
                        if (size < nc) {
                            u64 q = size * 4;
                            if (q >= nc) nc = q;
                            SpVariant* nb = reinterpret_cast<SpVariant*>(c + 8);
                            if (nc > 10) {
                                if (nc > 0x555555555555555ull) {
                                    if (nc > 0xaaaaaaaaaaaaaaaull) sub_140b99880();
                                    sub_140b99840();
                                }
                                nb = static_cast<SpVariant*>(sub_140af2030(nc * 0x18));
                            }
                            SpVariant* o = F<SpVariant*>(c, 0x100);
                            SpVariant* oe = o + size;
                            SpVariant* d = nb;
                            if (o != oe) {
                                try {
                                    for (; o != oe; ++o, ++d) VariantCopy(d, o);
                                } catch (...) {
                                    for (SpVariant* x = nb; x != d; ++x) sub_140088500(x);
                                    sub_1400b83f0(c + 8, nb, nc);
                                    throw;
                                }
                                size = F<u64>(c, 0x108);
                            }
                            SpVariant* old = F<SpVariant*>(c, 0x100);
                            if (old) {
                                if (size) {
                                    SpVariant* x = old + (size - 1);
                                    SpVariant* stop = old - 1;
                                    if (stop < x) {
                                        do {
                                            if (IsFirst(x->which)) {
                                                if (x->p1) BoostReleaseCmp(x->p1, DefaultDestroy());
                                            } else if (x->p0) {
                                                GB_VCALL(void(void*), x->p0, 0x8)(x->p0);
                                            }
                                            --x;
                                        } while (stop < x);
                                        old = F<SpVariant*>(c, 0x100);
                                    }
                                }
                                u64 cap = F<u64>(c, 0xf8);
                                if (cap > 10) sub_140af1ff0(old, cap * 0x18);
                                size = F<u64>(c, 0x108);
                            }
                            F<SpVariant*>(c, 0x100) = nb;
                            F<u64>(c, 0xf8) = nc;
                            buf = nb;
                        } else {
                            buf = F<SpVariant*>(c, 0x100);
                        }
                    } else {
                        buf = F<SpVariant*>(c, 0x100);
                    }
                    SpVariant* dst = buf + size;
                    i32 nw;
                    if (IsFirst(locked.which)) {
                        dst->p0 = locked.p0;
                        void* pn = locked.p1;
                        nw = 0;
                        dst->p1 = pn;
                        if (pn) {
                            __atomic_add_fetch(UseCount(pn), 1, __ATOMIC_ACQ_REL);
                            size = F<u64>(c, 0x108);
                            nw = Which(locked.which);
                        }
                    } else {
                        dst->p0 = GB_VCALL(void*(void*), locked.p0, 0x10)(locked.p0);
                        size = F<u64>(c, 0x108);
                        nw = Which(locked.which);
                    }
                    dst->which = nw;
                    F<u64>(c, 0x108) = size + 1;
                    vg.v = nullptr;
                    if (IsFirst(locked.which)) {
                        if (locked.p1) BoostReleaseCmp(locked.p1, GB_G(const void*, 0x140d05610));
                    } else if (locked.p0) {
                        GB_VCALL(void(void*), locked.p0, 0x8)(locked.p0);
                    }
                    ++t;
                    if (reinterpret_cast<u8*>(t) == F<u8**>(b, 0x20)[1]) break;
                }
            }
            c = F<u8*>(self, 0x10);
            b = F<u8*>(iter, 0x10);
            bool advance;
            if (F<u8>(b, 0x18) == 0) {
                F<i32>(c, 0x11c) += 1;
                advance = true;
            } else {
                F<i32>(c, 0x118) += 1;
                void* blk = F<void*>(b, 0x10);
                advance = blk && *UseCount(blk) != 0;
            }
            if (!advance) {
                // set_callable_iter(lock, iter)
                u8* cur = iter;
                callable = cur;
                u8* cache = F<u8*>(self, 0x10);
                u8* slot = (cur == F<u8*>(self, 0x8)) ? nullptr : F<u8*>(cur, 0x10);
                if (F<void*>(cache, 0x120)) sub_1400888e0(F<void*>(cache, 0x120), &lock);
                F<u8*>(cache, 0x120) = slot;
                if (slot) F<i32>(slot, 0x1c) += 1;
                lg.state = 0;
                sub_140001bd0(&lock);
                // when iter == end the trailing block returns too (callable == end)
                return;
            }
            lg.state = 0;
            sub_140001bd0(&lock);
            iter = F<u8*>(iter, 0);
            if (iter == F<u8*>(self, 0x8)) {
                if (callable == iter) return;
                break;
            }
        }
    }
    // iter == end: release the previously callable slot
    sub_140077da0(&lock, F<u8*>(callable, 0x10));
    lg.state = 2;
    callable = F<u8*>(self, 0x8);
    u8* cache = F<u8*>(self, 0x10);
    if (F<void*>(cache, 0x120)) sub_1400888e0(F<void*>(cache, 0x120), &lock);
    F<void*>(cache, 0x120) = nullptr;
    lg.state = 0;
    sub_140001bd0(&lock);
}

//@@BIG_FUNCTIONS@@

// 0x1402c9270: destructor body of a struct with nine std::string members, a
// std::shared_ptr control block at +0x1b0 and a std::vector at +0x1b8.
void sub_1402c9270(void* self) {
    void* vb = F<void*>(self, 0x1b8);
    if (vb) sub_140af1ff0(vb, F<u64>(self, 0x1c8) - reinterpret_cast<u64>(vb));
    void* cb = F<void*>(self, 0x1b0);
    if (cb) SpRelease(cb);
    StrDtor(self, 0x180);
    StrDtor(self, 0x160);
    StrDtor(self, 0x130);
    StrDtor(self, 0x108);
    StrDtor(self, 0xd0);
    StrDtor(self, 0x60);
    StrDtor(self, 0x40);
    StrDtor(self, 0x20);
    StrDtor(self, 0x0);
}

// 0x1402c9420: weak_ptr<T>{obj,cb} lock; if alive: obj+0x100 = 0, obj+0x108 = 0 (u16).
void sub_1402c9420(void** wp) {
    void* cb = wp[1];
    if (!cb) return;
    if (!SpLock(cb)) return;
    if (*UseCount(cb) != 0) {
        void* obj = wp[0];
        if (obj) {
            F<u64>(obj, 0x100) = 0;
            F<u16>(obj, 0x108) = 0;
        }
    }
    SpRelease(cb);
}

// 0x1402c94d0 / 0x1402c9dd0: weak lock; if alive call sub_140293ad0(obj).
namespace {
inline void LockedCall293ad0(void** wp) {
    void* cb = wp[1];
    if (!cb) return;
    if (!SpLock(cb)) return;
    SpLockGuard g{cb};
    if (*UseCount(cb) != 0) {
        void* obj = wp[0];
        if (obj) sub_140293ad0(obj);
    }
}
}  // namespace
void sub_1402c94d0(void** wp) { LockedCall293ad0(wp); }
void sub_1402c9dd0(void** wp) { LockedCall293ad0(wp); }

namespace {
// Shared prologue of the event handlers below: event+0x90 state; when 0 it is
// set to 5, +0xa0 cleared and the event dispatched to its owner
// (sub_140088ca0(owner->+8, &event->state)); returns event+0xa0.
inline u32 EventIndex(void* ev) {
    if (F<u32>(ev, 0x90) == 0) {
        void* owner = F<void*>(ev, 0xd0);
        F<u32>(ev, 0x90) = 5;
        F<u32>(ev, 0xa0) = 0;
        if (owner) sub_140088ca0(F<void*>(owner, 0x8), &F<u32>(ev, 0x90));
    }
    return F<u32>(ev, 0xa0);
}

// entry of the 12-element (stride 40) table at App+0x9b8; index > 11 -> entry 11
inline u8* SlotEntry(void* obj) {
    u8* table = F<u8*>(sub_140008d50(), 0x9b8);
    i32 idx = F<i32>(obj, 0x10c);
    if (idx <= 11) return table + static_cast<std::int64_t>(idx) * 40;
    return table + 0x1b8;
}

inline u8 CallStdFn(void* obj, std::uintptr_t storage_off) {
    return reinterpret_cast<u8 (*)(void*)>(F<void*>(obj, storage_off + 0x18))(
        reinterpret_cast<u8*>(obj) + storage_off);
}
}  // namespace

// 0x1402c9590
void sub_1402c9590(void** wp, void* ev) {
    void* cb = wp[1];
    if (!cb) return;
    if (!SpLock(cb)) return;
    SpLockGuard g{cb};
    if (*UseCount(cb) == 0) return;
    void* obj = wp[0];
    if (!obj) return;
    F<u32>(obj, 0x10c) = 12;
    F<u16>(obj, 0x108) = 0;
    if (!ev || F<u64>(obj, 0x100) == 0) return;
    u32 idx;
    if (F<u32>(ev, 0x90) != 0) {
        idx = F<u32>(ev, 0xa0);
        if (idx > 0xb) return;
    } else {
        void* owner = F<void*>(ev, 0xd0);
        F<u32>(ev, 0x90) = 5;
        F<u32>(ev, 0xa0) = 0;
        if (owner) {
            sub_140088ca0(F<void*>(owner, 0x8), &F<u32>(ev, 0x90));
            idx = F<u32>(ev, 0xa0);
            if (idx > 0xb) return;
        } else {
            idx = 0;
        }
    }
    u8* table = F<u8*>(sub_140008d50(), 0x9b8);
    if (table[static_cast<u64>(idx) * 40] != 0) return;
    if (sub_1402939b0(obj) && F<void*>(obj, 0xd0) != nullptr && CallStdFn(obj, 0xc0)) {
        F<u8>(obj, 0x108) = 1;
        F<u32>(obj, 0x10c) = idx;
    } else {
        F<u8>(obj, 0x108) = 0;
    }
}

// 0x1402c97a0
void sub_1402c97a0(void** wp, void* ev) {
    void* cb = wp[1];
    if (!cb) return;
    if (!SpLock(cb)) return;
    SpLockGuard g{cb};
    if (*UseCount(cb) == 0) return;
    void* obj = wp[0];
    if (!obj) return;
    if (!ev || F<u8>(obj, 0x108) == 0) return;
    u32 idx = EventIndex(ev);
    if (F<u32>(obj, 0x10c) != idx) return;
    u8* e = SlotEntry(obj);
    u64 v = F<u64>(obj, 0x100);
    if (e[0] != 0) {
        if (F<u64>(e, 0x18) != v) F<u8>(obj, 0x108) = 0;
    } else {
        F<u64>(e, 0x18) = v;
        e[0] = 1;
    }
}

// 0x1402c9980
void sub_1402c9980(void** wp, void* ev) {
    void* cb = wp[1];
    if (!cb) return;
    if (!SpLock(cb)) return;
    SpLockGuard g{cb};
    if (*UseCount(cb) == 0) return;
    void* obj = wp[0];
    if (!obj) return;
    if (ev && F<u8>(obj, 0x108) != 0) {
        u32 idx = EventIndex(ev);
        if (F<u32>(obj, 0x10c) == idx && sub_1402939b0(obj) && F<void*>(obj, 0xd0) != nullptr) {
            u8 r = CallStdFn(obj, 0xc0);
            if (r) {
                F<u8>(obj, 0x109) = 1;
                u8* e = SlotEntry(obj);
                if (e[0] != 0) r = F<u64>(e, 0x18) == F<u64>(obj, 0x100);
                F<u8>(obj, 0x109) = r;
                return;
            }
        }
    }
    F<u8>(obj, 0x109) = 0;
}

// 0x1402c9ba0
void sub_1402c9ba0(void** wp, void* arg) {
    void* cb = wp[1];
    if (!cb) return;
    if (!SpLock(cb)) return;
    SpLockGuard g{cb};
    if (*UseCount(cb) == 0) return;
    void* obj = wp[0];
    if (!obj) return;
    if (F<u8>(obj, 0x108) == 0) {
        F<u32>(obj, 0x10c) = 12;
        F<u16>(obj, 0x108) = 0;
        return;
    }
    u8 flag = F<u8>(obj, 0x109);
    F<u32>(obj, 0x10c) = 12;
    F<u16>(obj, 0x108) = 0;
    if (!arg || !flag) return;
    void* cb2 = F<void*>(obj, 0x8);
    if (!cb2) return;
    if (!SpLock(cb2)) return;
    bool ok;
    {
        SpLockGuard g2{cb2};
        ok = *UseCount(cb2) != 0 && F<void*>(obj, 0) != nullptr &&
             sub_1406bda60(F<void*>(obj, 0), F<u64>(obj, 0x10)) && F<void*>(obj, 0xb0) != nullptr &&
             CallStdFn(obj, 0xa0);
        g2.cb = nullptr;
        sub_1400057b0(cb2);
    }
    if (!ok) return;
    if (F<void*>(obj, 0xd0) == nullptr) return;
    if (!CallStdFn(obj, 0xc0)) return;
    if (F<void*>(obj, 0xf0) == nullptr) return;
    void* a = arg;
    reinterpret_cast<void (*)(void*, void**)>(F<void*>(obj, 0xf8))(reinterpret_cast<u8*>(obj) + 0xe0, &a);
}

// 0x1402c9e90: weak lock; if alive *obj = 0 (u64).
void sub_1402c9e90(void** wp) {
    void* cb = wp[1];
    if (!cb) return;
    if (!SpLock(cb)) return;
    if (*UseCount(cb) != 0) {
        void* obj = wp[0];
        if (obj) F<u64>(obj, 0) = 0;
    }
    SpRelease(cb);
}

// 0x1402c9f30 / 0x1402c9fd0 / 0x1402ca060 / 0x1402ca100: destructors (complete
// and deleting, size 0xa8) of two classes with a shared_ptr control block at
// +0xa0 on top of the base destructed by sub_1405ed160.
namespace {
inline void Dtor_a0(void* self, u64 vt_refptr) {
    SetVtable(self, vt_refptr);
    void* cb = F<void*>(self, 0xa0);
    if (cb) SpRelease(cb);
    sub_1405ed160(self);
}
}  // namespace
void sub_1402c9f30(void* self) { Dtor_a0(self, 0x140d07fd0); }
void sub_1402c9fd0(void* self) {
    Dtor_a0(self, 0x140d07fd0);
    sub_140af1ff0(self, 0xa8);
}
void sub_1402ca060(void* self) { Dtor_a0(self, 0x140d07fc0); }
void sub_1402ca100(void* self) {
    Dtor_a0(self, 0x140d07fc0);
    sub_140af1ff0(self, 0xa8);
}

// 0x1402caa40: destructor (vtable [0x140d081c0]+0x10): scoped_connection at
// +0xb8/+0xc0, connection at +0xa8/+0xb0, base.
void sub_1402caa40(void* self) noexcept {
    SetVtable(self, 0x140d081c0);
    ScopedDisconnect(self, 0xb8, 0xc0, false);
    sub_140006e40(reinterpret_cast<u8*>(self) + 0xa8);
    void* wcb = F<void*>(self, 0xb0);
    if (wcb) BoostWeakRelease(wcb);
    sub_1405ed160(self);
}

// 0x1402cacc0: deleting destructor (size 0xc8) of a sibling class.
void sub_1402cacc0(void* self) noexcept {
    SetVtable(self, 0x140d081c0);
    sub_140006e40(reinterpret_cast<u8*>(self) + 0xb8);
    void* wcb = F<void*>(self, 0xc0);
    if (wcb) BoostWeakRelease(wcb);
    ScopedDisconnect(self, 0xa8, 0xb0, false);
    sub_1405ed160(self);
    sub_140af1ff0(self, 0xc8);
}

// 0x1402caf60 / 0x1402cb1e0: destructor / deleting destructor (size 0xd0),
// vtable [0x140d080e0]+0x10, scoped_connection at +0xa8/+0xb0.
void sub_1402caf60(void* self) noexcept {
    SetVtable(self, 0x140d080e0);
    ScopedDisconnect(self, 0xa8, 0xb0, true);
    sub_1405ed160(self);
}
void sub_1402cb1e0(void* self) noexcept {
    SetVtable(self, 0x140d080e0);
    ScopedDisconnect(self, 0xa8, 0xb0, false);
    sub_1405ed160(self);
    sub_140af1ff0(self, 0xd0);
}

// 0x1402cb420: boost::function functor_manager::manage for the heap-stored
// NativeGenericDialog::Build(...)::{lambda(VariantList*)#3} (0x98 bytes).
void sub_1402cb420(void** in, void** out, i32 op) {
    const void* ti = GB_GP(const void, 0x140c199d0);
    switch (op) {
    case 0: {
        void* src = in[0];
        void* p = sub_140af2030(0x98);
        try {
            sub_1402bb0e0(p, src);
        } catch (...) {
            sub_140af1ff0(p, 0x98);
            throw;
        }
        out[0] = p;
        return;
    }
    case 1:
        out[0] = in[0];
        in[0] = nullptr;
        return;
    case 2: {
        void* p = out[0];
        if (p) {
            sub_140299970(p);
            sub_140af1ff0(p, 0x98);
        }
        out[0] = nullptr;
        return;
    }
    case 3:
        if (sub_140a847f0(out[0], ti)) {
            out[0] = in[0];
            return;
        }
        out[0] = nullptr;
        return;
    default:
        out[0] = const_cast<void*>(ti);
        F<u16>(out, 0x8) = 0;
        return;
    }
}

// 0x1402cba60: destructor body (two strings, two vectors of shared_ptr,
// shared_ptr at +0x48, +0x38, an owned object at *(+0x10), boost shared count
// at +0x18).
namespace {
inline void SpVectorDtor(void* self, std::uintptr_t voff) {
    u8* end = F<u8*>(self, voff + 8);
    u8* it = F<u8*>(self, voff);
    if (end != it) {
        do {
            void* cb = F<void*>(it, 0x8);
            if (!cb) {
                it += 16;
                continue;
            }
            if (F<u64>(cb, 0x8) != 0x100000001ull) {
                if (__atomic_sub_fetch(UseCount(cb), 1, __ATOMIC_ACQ_REL) == 0) sub_140077ce0(cb);
                it += 16;
                continue;
            }
            F<u64>(cb, 0x8) = 0;
            it += 16;
            GB_VCALL(void(void*), cb, 0x10)(cb);
            GB_VCALL(void(void*), cb, 0x18)(cb);
        } while (end != it);
        it = F<u8*>(self, voff);
    }
    if (it) sub_140af1ff0(it, F<u64>(self, voff + 0x10) - reinterpret_cast<u64>(it));
}

inline void BoostReleaseInline(void* bcb) {
    if (__atomic_sub_fetch(UseCount(bcb), 1, __ATOMIC_ACQ_REL) == 0) {
        GB_VCALL(void(void*), bcb, 0x10)(bcb);
        BoostWeakRelease(bcb);
    }
}
}  // namespace

void sub_1402cba60(void* self) {
    StrDtor(self, 0xc8);
    StrDtor(self, 0xa8);
    SpVectorDtor(self, 0x68);
    SpVectorDtor(self, 0x50);
    void* cb48 = F<void*>(self, 0x48);
    if (cb48) SpRelease(cb48);
    void* cb38 = F<void*>(self, 0x38);
    if (cb38) sub_1400057b0(cb38);
    void** holder = F<void**>(self, 0x10);
    if (holder) {
        void* obj = holder[0];
        if (obj) {
            u8* list_owner = F<u8*>(obj, 0xd0);
            if (list_owner) {
                u8* head = list_owner + 0x48;
                u8* node = F<u8*>(list_owner, 0x48);
                while (node != head) {
                    if (F<void*>(node, 0x10) == obj) {
                        F<u64>(list_owner, 0x58) -= 1;
                        sub_140ae6750(node);
                        sub_140af1ff0(node, 0x18);
                        break;
                    }
                    node = F<u8*>(node, 0);
                }
            }
            F<void*>(obj, 0xd0) = nullptr;
            sub_1405f0550(obj);
            sub_140af1ff0(obj, 0xf8);
        }
    }
    void* bcb = F<void*>(self, 0x18);
    F<u64>(self, 0x10) = 0;
    F<u64>(self, 0x18) = 0;
    if (!bcb) return;
    BoostReleaseInline(bcb);
    bcb = F<void*>(self, 0x18);
    if (bcb) BoostReleaseInline(bcb);
}

// 0x1402cbd80..0x1402cbf30: std::function _M_manager for locally stored,
// trivially copyable lambdas (EnsureTileSheets(gt::ItemDatabase const&) and
// friends): op 0 -> typeinfo, op 1 -> functor pointer, others no-op; returns false.
namespace {
template <u64 kTypeInfo>
inline u64 LocalManager(void** dest, void* src, i32 op) {
    if (op == 0) {
        dest[0] = GB_GP(void, kTypeInfo);
        return 0;
    }
    if (op == 1) dest[0] = src;
    return 0;
}
}  // namespace
u64 sub_1402cbd80(void** d, void* s, i32 op) { return LocalManager<0x140c1acf0>(d, s, op); }
u64 sub_1402cbdb0(void** d, void* s, i32 op) { return LocalManager<0x140c1ace0>(d, s, op); }
u64 sub_1402cbde0(void** d, void* s, i32 op) { return LocalManager<0x140c1acd0>(d, s, op); }
u64 sub_1402cbe10(void** d, void* s, i32 op) { return LocalManager<0x140c1acc0>(d, s, op); }
u64 sub_1402cbe40(void** d, void* s, i32 op) { return LocalManager<0x140c1acb0>(d, s, op); }
u64 sub_1402cbe70(void** d, void* s, i32 op) { return LocalManager<0x140c1aca0>(d, s, op); }
u64 sub_1402cbea0(void** d, void* s, i32 op) { return LocalManager<0x140c1ac90>(d, s, op); }
u64 sub_1402cbed0(void** d, void* s, i32 op) { return LocalManager<0x140c1ac80>(d, s, op); }
u64 sub_1402cbf00(void** d, void* s, i32 op) { return LocalManager<0x140c1ac70>(d, s, op); }
u64 sub_1402cbf30(void** d, void* s, i32 op) { return LocalManager<0x140c1ac60>(d, s, op); }

// 0x1402cbf60 / 0x1402cbf80: std::function invoker for a stored
// pointer-to-member-function {ptr, adj} bound to object [+0x10] (Itanium ABI,
// virtual when ptr & 1); tail call.
namespace {
inline u64 InvokePmf(u64* f) {
    u64 fn = f[0];
    u8* obj = reinterpret_cast<u8*>(f[2] + f[1]);
    if (fn & 1) fn = F<u64>(F<u8*>(obj, 0) + fn - 1, 0);
    return reinterpret_cast<u64 (*)(void*)>(fn)(obj);
}
}  // namespace
u64 sub_1402cbf60(u64* f) { return InvokePmf(f); }
u64 sub_1402cbf80(u64* f) { return InvokePmf(f); }

// 0x1402cbfa0: std::function invoker forwarding to sub_1405d4b90(*a, *b).
u64 sub_1402cbfa0(void* /*functor*/, void** a, u8* b) { return sub_1405d4b90(*a, *b); }

// 0x1402cbfb0: delete the global object (0x100 bytes) referenced through the
// pointer slot 0x140d04a10: vector at +0xe8, seven std::function members.
void sub_1402cbfb0() {
    u8* obj = *GB_G(u8**, 0x140d04a10);
    if (!obj) return;
    void* vb = F<void*>(obj, 0xe8);
    if (vb) sub_140af1ff0(vb, F<u64>(obj, 0xf8) - reinterpret_cast<u64>(vb));
    for (std::uintptr_t off = 0xc8;; off -= 0x20) {
        void* mgr = F<void*>(obj, off + 0x10);
        if (mgr) reinterpret_cast<void (*)(void*, void*, i32)>(mgr)(obj + off, obj + off, 3);
        if (off == 0x8) break;
    }
    sub_140af1ff0(obj, 0x100);
}

// 0x1402cc0c0: destructor: vtable 0x140c1ad10, then base sub_1405ed160.
void sub_1402cc0c0(void* self) {
    F<void*>(self, 0) = GB_GP(void, 0x140c1ad10);
    sub_1405ed160(self);
}

}  // namespace gt::ui

//@@BIG_HOOKS@@
GB_HOOK(0x1402ca190, gt::ui::sub_1402ca190)
GB_HOOK(0x1402c8710, gt::ui::sub_1402c8710)
GB_HOOK(0x1402c74d0, gt::ui::sub_1402c74d0)
GB_HOOK(0x1402c8030, gt::ui::sub_1402c8030)
GB_HOOK(0x1402cb550, gt::ui::sub_1402cb550)
GB_HOOK(0x1402c9270, gt::ui::sub_1402c9270)
GB_HOOK(0x1402c9420, gt::ui::sub_1402c9420)
GB_HOOK(0x1402c94d0, gt::ui::sub_1402c94d0)
GB_HOOK(0x1402c9590, gt::ui::sub_1402c9590)
GB_HOOK(0x1402c97a0, gt::ui::sub_1402c97a0)
GB_HOOK(0x1402c9980, gt::ui::sub_1402c9980)
GB_HOOK(0x1402c9ba0, gt::ui::sub_1402c9ba0)
GB_HOOK(0x1402c9dd0, gt::ui::sub_1402c9dd0)
GB_HOOK(0x1402c9e90, gt::ui::sub_1402c9e90)
GB_HOOK(0x1402c9f30, gt::ui::sub_1402c9f30)
GB_HOOK(0x1402c9fd0, gt::ui::sub_1402c9fd0)
GB_HOOK(0x1402ca060, gt::ui::sub_1402ca060)
GB_HOOK(0x1402ca100, gt::ui::sub_1402ca100)
GB_HOOK(0x1402caa40, gt::ui::sub_1402caa40)
GB_HOOK(0x1402cacc0, gt::ui::sub_1402cacc0)
GB_HOOK(0x1402caf60, gt::ui::sub_1402caf60)
GB_HOOK(0x1402cb1e0, gt::ui::sub_1402cb1e0)
GB_HOOK(0x1402cb420, gt::ui::sub_1402cb420)
GB_HOOK(0x1402cba60, gt::ui::sub_1402cba60)
GB_HOOK(0x1402cbd80, gt::ui::sub_1402cbd80)
GB_HOOK(0x1402cbdb0, gt::ui::sub_1402cbdb0)
GB_HOOK(0x1402cbde0, gt::ui::sub_1402cbde0)
GB_HOOK(0x1402cbe10, gt::ui::sub_1402cbe10)
GB_HOOK(0x1402cbe40, gt::ui::sub_1402cbe40)
GB_HOOK(0x1402cbe70, gt::ui::sub_1402cbe70)
GB_HOOK(0x1402cbea0, gt::ui::sub_1402cbea0)
GB_HOOK(0x1402cbed0, gt::ui::sub_1402cbed0)
GB_HOOK(0x1402cbf00, gt::ui::sub_1402cbf00)
GB_HOOK(0x1402cbf30, gt::ui::sub_1402cbf30)
GB_HOOK(0x1402cbf60, gt::ui::sub_1402cbf60)
GB_HOOK(0x1402cbf80, gt::ui::sub_1402cbf80)
GB_HOOK(0x1402cbfa0, gt::ui::sub_1402cbfa0)
GB_HOOK(0x1402cbfb0, gt::ui::sub_1402cbfb0)
GB_HOOK(0x1402cc0c0, gt::ui::sub_1402cc0c0)
