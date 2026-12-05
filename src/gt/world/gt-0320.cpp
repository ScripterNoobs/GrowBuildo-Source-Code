// Batch gt-0320 (work/batches.json index 319, 0x1404ccf50 .. 0x1404d7747).
// Translated from the objdump of out/base.exe (Intel syntax,
// gb-analysis-scratch/b319/b319.asm) with the ida-full Hex-Rays output as a
// guide.  Landing pads and handler types follow the LSDA call-site/action
// tables (gb-analysis-scratch/b319/lsda2.py).
//
// Native sprite scene / native texture backend of the client Lua bridge:
//   0x1404cdc70  member destructor: vector<POD> +0x00, vector<{string; vector}> +0x18.
//   0x1404cdd10  ~vector<0x230-byte element with strings at +0x28/+0x60>.
//   0x1404ce9e0  scene usable: !scene->invalid && !(**scene->model).failed.
//   0x1404cea00  vector<16-byte POD>::_M_assign_aux(first, last).
//   0x1404ceb20  graphics-callback lambda: lock two weak_ptrs, run
//                sub_14064ce90 under try/catch, clear backend "needs restore".
//   0x1404ced10  graphics-callback lambda: lock weak_ptr, mark "needs restore".
//   0x1404cedb0  _Sp_counted_ptr<asset core>::_M_dispose (core 0x198 bytes).
//   0x1404cf0f0  create NativeSpriteScene (0xb8 bytes) from asset/model shared_ptrs.
//   0x1404d0230  bounded native frame advance (asset step) under try/catch.
//   0x1404d2550  Lua lambda: draw scene with a camera (validated floats).
//   0x1404d2740  Lua lambda: draw scene, default 320x180 viewport.
//   0x1404d27f0  Lua lambda: draw scene with a validated viewport.
//   0x1404d6d60  std::function manager of a 16-byte local functor.
#include <cstddef>
#include <cstdint>
#include <exception>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_319_types.hpp"

// catch (const std::exception&) needs the COMDAT typeinfo for std::exception,
// whose vtable is __cxxabiv1::__class_type_info's: same linkonce replica as
// src/gt/testharness/gt-0239.cpp (slots point at the ORIGINAL members);
// libsupc++ compares type_info by name, so the handler matches the original
// std::exception typeinfo 0x140ba6cc0 used by the original LSDAs.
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

using gt::world::b319::NativeSpriteScene;
using gt::world::b319::RawString;
using gt::world::b319::SpCtrl;
using gt::world::b319::SpriteEntry50;

extern "C" {
// runtime / CRT
void* sub_140af2030(std::uint64_t n);                                     // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t n) noexcept;                    // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                  // __cxa_allocate_exception
void sub_140af2410(void* obj) noexcept;                                   // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140aa5ba0(void* self, const char* what);                        // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* self);                                           // std::logic_error::~logic_error
void sub_140ac6080(void* self, const char* what);                        // std::invalid_argument::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                           // std::invalid_argument::~invalid_argument
[[noreturn]] void sub_140b99a30(const char* what);                        // std::__throw_length_error
void sub_140acf650(void* str) noexcept;                                   // basic_string::_M_dispose
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1,
                    const char* s, std::uint64_t n2);                     // basic_string::_M_replace
void sub_1400057b0(void* ctrl) noexcept;                                  // _Sp_counted_base::_M_release
void sub_140077ce0(void* ctrl) noexcept;                                  // _Sp_counted_base::_M_release_last_use
void* gb_memcpy319(void* d, const void* s, std::uint64_t n) __asm__("memcpy");    // import thunk 0x1409e1470
void* gb_memmove319(void* d, const void* s, std::uint64_t n) __asm__("memmove");  // import thunk 0x1409e1478
// original code
void sub_140b7fd32(void* backend, const char* msg);   // backend->failed = 1; backend->error.assign(msg)
void sub_140b7fde0(void* vec);                        // ~vector<SpriteEntry50> (cold)
void sub_14064ce90(void* core);
void sub_14064f770(void* core, int a2);
void sub_14064d680(void* node);
void sub_14064d2d0(void* node);
void sub_14064d7b0(void* node);
void sub_14064ebc0(void* node);
void sub_140648050(void* out, void* holder);
void sub_140648920(void* out, void* core, std::uint64_t a3, std::uint64_t a4);
void sub_140645c80(void* core);
void sub_140493710(int ok, const char* what);
std::uint64_t sub_1404d03b0(NativeSpriteScene* scene, int mode, const float* camera,
                            float width, float height, int viewport);
void sub_1405c4ab0();
void sub_1405e3160();
bool sub_1405e0f60();
bool sub_1405e1e60();
void sub_140b7fcf0(std::int32_t* saved);                // GL texture-state restore guard dtor
void sub_140abd5c0(void* self, const char* what);       // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* self);                         // std::runtime_error::~runtime_error
}

namespace gt::world {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;

template <class T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<u8*>(base) + off);
}

constexpr float kFltMax = 3.4028234663852886e+38f;  // 0x140c6bc50

inline float AbsF(float v) { return __builtin_fabsf(v); }   // andps 0x140c6bc40

inline void StrDispose(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

// Inlined shared_ptr copy: lock xadd use,1; overflow -> ud2.
inline void SpAddRefCopy(SpCtrl* c) {
    if (__atomic_fetch_add(&c->use, 1, __ATOMIC_ACQ_REL) == 0x7fffffff) __builtin_trap();
}

// Inlined weak_ptr::lock() (_M_add_ref_lock_nothrow): false when expired.
inline bool SpWeakLock(SpCtrl* c) {
    i32 v = __atomic_load_n(&c->use, __ATOMIC_RELAXED);
    do {
        if (v == 0) return false;
    } while (!__atomic_compare_exchange_n(&c->use, &v, v + 1, true, __ATOMIC_ACQ_REL,
                                          __ATOMIC_RELAXED));
    if (v == 0x7fffffff) __builtin_trap();
    return true;
}

inline i32 SpUseCount(SpCtrl* c) { return __atomic_load_n(&c->use, __ATOMIC_RELAXED); }

// Inlined _Sp_counted_base::_M_release (both counts 1 -> dispose+destroy).
inline void SpReleaseInline(SpCtrl* c) {
    u64* both = reinterpret_cast<u64*>(&c->use);
    if (__atomic_load_n(both, __ATOMIC_RELAXED) == 0x100000001ull) {
        __atomic_store_n(both, 0ull, __ATOMIC_RELAXED);
        reinterpret_cast<void (*)(SpCtrl*)>(c->vtbl[2])(c);
        reinterpret_cast<void (*)(SpCtrl*)>(c->vtbl[3])(c);
    } else if (__atomic_sub_fetch(&c->use, 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(c);
    }
}

// Landing-pad releases use the out-of-line _M_release.
struct SpReleaseGuard {
    SpCtrl* c;
    ~SpReleaseGuard() {
        if (c != nullptr) sub_1400057b0(c);
    }
};

struct ExceptionAllocGuard {
    void* obj;
    ~ExceptionAllocGuard() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

[[noreturn]] void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExceptionAllocGuard g{e};
        sub_140aa5ba0(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), sub_140aa5e20);  // typeinfo std::logic_error
}

[[noreturn]] void ThrowInvalidArgument(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExceptionAllocGuard g{e};
        sub_140ac6080(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), sub_140ac61e0);  // typeinfo std::invalid_argument
}

// Handler bodies are not covered by any LSDA call-site entry in the original
// (a throw there terminates).
void ReportException(void* backend, const std::exception& e) noexcept {
    sub_140b7fd32(backend, e.what());
}
void ReportMessage(void* backend, const char* msg) noexcept { sub_140b7fd32(backend, msg); }

// Inlined failure path of the scene lambdas: drop the entries, mark the scene
// invalid and store the message; a throw of the string assignment is swallowed
// (catch (...) around the _M_replace call only).
void SceneFail(NativeSpriteScene* s, const char* msg, u64 n) {
    SpriteEntry50* begin = s->entries_begin;
    SpriteEntry50* end = s->entries_end;
    s->invalid_90 = 1;
    s->flag_88 = 0;
    if (begin != end) {
        SpriteEntry50* it = begin;
        do {
            StrDispose(&it->name);
            ++it;
        } while (end != it);
        s->entries_end = begin;
    }
    try {
        sub_140acf670(&s->error_98, 0, s->error_98.len, msg, n);
    } catch (...) {
    }
}

// Busy flag reset of the scene lambdas (normal and unwinding paths).
struct SceneBusyReset {
    NativeSpriteScene* s;
    ~SceneBusyReset() { s->busy_91 = 0; }
};

}  // namespace

// 0x1404cdc70: member destruction of {vector<POD> +0x00; vector<{string;
// vector<POD>} (0x40)> +0x18}.
void sub_1404cdc70(void* self) {
    u8* end = F<u8*>(self, 0x20);
    u8* it = F<u8*>(self, 0x18);
    if (end != it) {
        do {
            void* p = F<void*>(it, 0x20);
            if (p != nullptr) sub_140af1ff0(p, F<u8*>(it, 0x30) - static_cast<u8*>(p));
            char* s = F<char*>(it, 0x00);
            if (s != reinterpret_cast<char*>(it + 0x10)) sub_140af1ff0(s, F<u64>(it, 0x10) + 1);
            it += 0x40;
        } while (end != it);
        it = F<u8*>(self, 0x18);
    }
    if (it != nullptr) sub_140af1ff0(it, F<u8*>(self, 0x28) - it);
    u8* p = F<u8*>(self, 0x00);
    if (p != nullptr) sub_140af1ff0(p, F<u8*>(self, 0x10) - p);
}

// 0x1404cdd10: ~vector<element 0x230 bytes; strings at +0x28 and +0x60>.
void sub_1404cdd10(void* vec) {
    u8* end = F<u8*>(vec, 0x08);
    u8* it = F<u8*>(vec, 0x00);
    if (end != it) {
        do {
            char* s = F<char*>(it, 0x60);
            if (s != reinterpret_cast<char*>(it + 0x70)) sub_140af1ff0(s, F<u64>(it, 0x70) + 1);
            s = F<char*>(it, 0x28);
            if (s != reinterpret_cast<char*>(it + 0x38)) sub_140af1ff0(s, F<u64>(it, 0x38) + 1);
            it += 0x230;
        } while (end != it);
        it = F<u8*>(vec, 0x00);
    }
    if (it != nullptr) sub_140af1ff0(it, F<u8*>(vec, 0x10) - it);
}

// 0x1404ce9e0: closure {NativeSpriteScene*}: scene valid and model not failed.
u32 sub_1404ce9e0(NativeSpriteScene** closure) {
    NativeSpriteScene* s = *closure;
    if (s->invalid_90 != 0) return 0;
    // layout: sprite model +0x00 -> backend; backend +0x38 failed flag
    u8* backend = *static_cast<u8**>(s->model_10);
    return static_cast<u32>(F<u8>(backend, 0x38)) ^ 1u;
}

// 0x1404cea00: std::vector<16-byte trivially copyable>::_M_assign_aux(first, last).
void sub_1404cea00(void* vec, const u8* first, const u8* last) {
    u8* begin = F<u8*>(vec, 0x00);
    u64 cap_bytes = F<u8*>(vec, 0x10) - begin;
    u64 n = static_cast<u64>(last - first);
    if (cap_bytes < n) {
        if (n > 0x7ffffffffffffff0ull)
            sub_140b99a30(GB_GP(const char, 0x140c6a8d0));  // "cannot create std::vector larger than max_size()"
        u8* p = static_cast<u8*>(sub_140af2030(n));
        gb_memcpy319(p, first, n);
        if (begin != nullptr) sub_140af1ff0(begin, cap_bytes);
        F<u8*>(vec, 0x00) = p;
        F<u8*>(vec, 0x08) = p + n;
        F<u8*>(vec, 0x10) = p + n;
        return;
    }
    u8* end = F<u8*>(vec, 0x08);
    std::int64_t size_bytes = end - begin;
    if (static_cast<u64>(size_bytes) < n) {
        const u8* mid = first + size_bytes;
        if (size_bytes > 16) {
            gb_memmove319(begin, first, static_cast<u64>(size_bytes));
            end = F<u8*>(vec, 0x08);
        } else if (size_bytes == 16) {
            __builtin_memcpy(begin, first, 16);
        }
        std::int64_t rest = last - mid;
        u8* new_end = end;
        if (rest > 0) new_end = static_cast<u8*>(gb_memcpy319(end, mid, static_cast<u64>(rest))) + rest;
        F<u8*>(vec, 0x08) = new_end;
        return;
    }
    u8* new_end = begin;
    if (static_cast<std::int64_t>(n) > 16) {
        new_end = begin + n;
        gb_memmove319(begin, first, n);
    } else if (n == 16) {
        __builtin_memcpy(begin, first, 16);
        new_end = begin + 16;
    }
    if (F<u8*>(vec, 0x08) != new_end) F<u8*>(vec, 0x08) = new_end;
}

// 0x1404ceb20: closure {X*}; X: weak_ptr<core> {+0x00,+0x08}, weak_ptr<backend>
// {+0x10,+0x18}.  Lock the backend; if the core is alive run sub_14064ce90 on
// it; afterwards clear backend+0x39.  Exceptions of sub_14064ce90 are stored
// in the backend (std::exception::what() or the fixed restore message) and
// skip the flag reset.
void sub_1404ceb20(void** closure) {
    u8* x = static_cast<u8*>(closure[0]);
    SpCtrl* cb = F<SpCtrl*>(x, 0x18);
    if (cb == nullptr) return;
    if (!SpWeakLock(cb)) return;
    u8* backend;
    if (SpUseCount(cb) == 0 || (backend = F<u8*>(x, 0x10)) == nullptr) {
        sub_1400057b0(cb);
        return;
    }
    {
        SpReleaseGuard gb{cb};   // landing pad of __cxa_end_catch
        try {
            SpCtrl* ca = F<SpCtrl*>(x, 0x08);
            if (ca != nullptr && SpWeakLock(ca)) {
                if (SpUseCount(ca) != 0 && F<void*>(x, 0x00) != nullptr) {
                    SpReleaseGuard ga{ca};
                    sub_14064ce90(F<void*>(x, 0x00));
                    ga.c = nullptr;
                }
                SpReleaseInline(ca);
            }
            backend[0x39] = 0;
        } catch (const std::exception& e) {
            ReportException(backend, e);
        } catch (...) {
            ReportMessage(backend, GB_GP(const char, 0x140c6a908));  // "nonstandard Lua texture unload failure"
        }
        gb.c = nullptr;
    }
    SpReleaseInline(cb);
}

// 0x1404ced10: closure {weak_ptr<backend>}: if alive and not failed, mark the
// backend "needs restore" (+0x39).
void sub_1404ced10(void** closure) {
    SpCtrl* c = static_cast<SpCtrl*>(closure[1]);
    if (c == nullptr) return;
    if (!SpWeakLock(c)) return;
    if (SpUseCount(c) != 0) {
        u8* backend = static_cast<u8*>(closure[0]);
        if (backend != nullptr && backend[0x38] == 0) backend[0x39] = 1;
    }
    SpReleaseInline(c);
}

// 0x1404cedb0: _Sp_counted_ptr<asset core*>::_M_dispose -> delete core (0x198).
void sub_1404cedb0(void* counted) {
    u8* core = F<u8*>(counted, 0x10);
    if (core == nullptr) return;
    sub_14064f770(core, 0);
    // vector<{T*; shared_ctrl*; ...}> (stride 0x40) at +0x130
    u8* end = F<u8*>(core, 0x138);
    u8* it = F<u8*>(core, 0x130);
    if (end != it) {
        do {
            SpCtrl* c = F<SpCtrl*>(it, 0x08);
            it += 0x40;
            if (c != nullptr) SpReleaseInline(c);
        } while (end != it);
        it = F<u8*>(core, 0x130);
    }
    if (it != nullptr) sub_140af1ff0(it, F<u8*>(core, 0x140) - it);
    // _Rb_tree::_M_erase of the map at +0x100 (root +0x110), node 0x90
    for (u8* node = F<u8*>(core, 0x110); node != nullptr;) {
        sub_14064d680(F<void*>(node, 0x18));
        u8* vend = F<u8*>(node, 0x80);
        u8* v = F<u8*>(node, 0x78);
        u8* next = F<u8*>(node, 0x10);
        if (vend != v) {
            do {
                void* p = F<void*>(v, 0x20);
                if (p != nullptr) sub_140af1ff0(p, F<u8*>(v, 0x30) - static_cast<u8*>(p));
                char* s = F<char*>(v, 0x00);
                if (s != reinterpret_cast<char*>(v + 0x10)) sub_140af1ff0(s, F<u64>(v, 0x10) + 1);
                v += 0x40;
            } while (vend != v);
            v = F<u8*>(node, 0x78);
        }
        if (v != nullptr) sub_140af1ff0(v, F<u8*>(node, 0x88) - v);
        void* p = F<void*>(node, 0x60);
        if (p != nullptr) sub_140af1ff0(p, F<u8*>(node, 0x70) - static_cast<u8*>(p));
        SpCtrl* c = F<SpCtrl*>(node, 0x50);
        if (c != nullptr) sub_1400057b0(c);
        char* s = F<char*>(node, 0x28);
        if (s != reinterpret_cast<char*>(node + 0x38)) sub_140af1ff0(s, F<u64>(node, 0x38) + 1);
        sub_140af1ff0(node, 0x90);
        node = next;
    }
    // _Rb_tree::_M_erase of the map at +0xd0 (root +0xe0), node 0x58
    for (u8* node = F<u8*>(core, 0xe0); node != nullptr;) {
        sub_14064d2d0(F<void*>(node, 0x18));
        SpCtrl* c = F<SpCtrl*>(node, 0x50);
        u8* next = F<u8*>(node, 0x10);
        if (c != nullptr) sub_1400057b0(c);
        char* s = F<char*>(node, 0x28);
        if (s != reinterpret_cast<char*>(node + 0x38)) sub_140af1ff0(s, F<u64>(node, 0x38) + 1);
        sub_140af1ff0(node, 0x58);
        node = next;
    }
    u8* obj = F<u8*>(core, 0xc8);
    if (obj != nullptr) {
        sub_14064d7b0(F<void*>(obj, 0x30));
        sub_140af1ff0(obj, 0x58);
    }
    static constexpr u64 kHolderOffs[2] = {0xc0, 0xb8};
    for (u64 off : kHolderOffs) {
        u8* holder = F<u8*>(core, off);
        if (holder == nullptr) continue;
        for (u8* node = F<u8*>(holder, 0x48); node != nullptr;) {
            sub_14064ebc0(F<void*>(node, 0x18));
            void* sub = F<void*>(node, 0x50);
            u8* next = F<u8*>(node, 0x10);
            sub_14064d7b0(sub);
            sub_140acf650(node + 0x20);
            sub_140af1ff0(node, 0x78);
            node = next;
        }
        sub_140af1ff0(holder, 0x78);
    }
    auto* mgr20 = F<void (*)(void*, void*, int)>(core, 0x30);
    if (mgr20 != nullptr) mgr20(core + 0x20, core + 0x20, 3);
    auto* mgr00 = F<void (*)(void*, void*, int)>(core, 0x10);
    if (mgr00 != nullptr) mgr00(core, core, 3);
    sub_140af1ff0(core, 0x198);
}

namespace {

// Unwinding cleanup of a partly constructed NativeSpriteScene (0x1404cf28f).
struct SceneCtorGuard {
    NativeSpriteScene* s;
    ~SceneCtorGuard() {
        if (s == nullptr) return;
        sub_140acf650(&s->error_98);
        sub_140b7fde0(&s->entries_begin);
        if (s->fn_20.manager != nullptr) s->fn_20.manager(&s->fn_20, &s->fn_20, 3);
        if (s->model_ctrl_18 != nullptr) sub_1400057b0(s->model_ctrl_18);
        if (s->asset_ctrl_08 != nullptr) sub_1400057b0(s->asset_ctrl_08);
        sub_140af1ff0(s, 0xb8);
    }
};

}  // namespace

// 0x1404cf0f0: *out = new NativeSpriteScene(move(asset), move(model)).
// The model's asset owner (+0x10) must be the backend's owner (+0x00).
void sub_1404cf0f0(NativeSpriteScene** out, u64* asset_sp, u64* model_sp) {
    auto* s = static_cast<NativeSpriteScene*>(sub_140af2030(0xb8));
    u64 m0 = model_sp[0];
    u64 m1 = model_sp[1];
    model_sp[0] = 0;
    model_sp[1] = 0;
    u64 a0 = asset_sp[0];
    u64 a1 = asset_sp[1];
    s->fn_20.manager = nullptr;
    s->fn_20.invoker = nullptr;
    s->entries_cap = nullptr;
    s->flag_88 = 0;
    s->asset_00 = reinterpret_cast<void*>(a0);
    s->asset_ctrl_08 = reinterpret_cast<SpCtrl*>(a1);
    s->model_10 = reinterpret_cast<void*>(m0);
    s->model_ctrl_18 = reinterpret_cast<SpCtrl*>(m1);
    __builtin_memset(s->fn_20.storage, 0, 16);
    s->entries_begin = nullptr;
    s->entries_end = nullptr;
    __builtin_memset(s->unknown_58, 0, sizeof s->unknown_58);
    s->invalid_90 = 0;
    s->busy_91 = 0;
    s->error_98.ptr = s->error_98.buf;
    s->error_98.buf[0] = 0;
    s->error_98.len = 0;
    asset_sp[0] = 0;
    asset_sp[1] = 0;
    SceneCtorGuard guard{s};
    if (a0 == 0 || m0 == 0)
        ThrowInvalidArgument(GB_GP(const char, 0x140c6a950));  // "sprite scene requires matching model/native asset owner"
    // layout: sprite model +0x10/+0x18 shared_ptr<asset owner>
    void* owner = F<void*>(reinterpret_cast<void*>(m0), 0x10);
    SpCtrl* oc = F<SpCtrl*>(reinterpret_cast<void*>(m0), 0x18);
    if (oc != nullptr) SpAddRefCopy(oc);
    // layout: native asset +0x00 -> core; core +0x00/+0x08 shared_ptr<owner>,
    // +0x88 busy, +0x89 reentry detected
    u8* core = *static_cast<u8**>(s->asset_00);
    if (core[0x88] != 0) {
        core[0x89] = 1;
        SpReleaseGuard g{oc};
        ThrowLogicError(GB_GP(const char, 0x140c6a92f));  // "sprite model is not reentrant"
    }
    SpCtrl* cc = F<SpCtrl*>(core, 0x08);
    void* core_owner = F<void*>(core, 0x00);
    if (cc != nullptr) {
        SpAddRefCopy(cc);
        if (owner != core_owner) {
            sub_1400057b0(cc);
            if (oc != nullptr) sub_1400057b0(oc);
            ThrowInvalidArgument(GB_GP(const char, 0x140c6a950));
        }
        sub_1400057b0(cc);
        if (oc != nullptr) sub_1400057b0(oc);
    } else {
        if (owner != core_owner) {
            if (oc != nullptr) sub_1400057b0(oc);
            ThrowInvalidArgument(GB_GP(const char, 0x140c6a950));
        }
        if (oc != nullptr) sub_1400057b0(oc);
    }
    guard.s = nullptr;
    *out = s;
}

namespace {

// Asset core step-busy flag (+0x191) reset (normal and unwinding paths).
struct CoreStepReset {
    u8* core;
    ~CoreStepReset() { core[0x191] = 0; }
};

}  // namespace

// 0x1404d0230: closure {backend*, ?, core holder*}: advance the native asset
// frame to `frame` once the backend needs a restore.
u32 sub_1404d0230(void** closure, u64 frame) {
    u8* backend = static_cast<u8*>(closure[0]);
    u32 r = 0;
    if (backend[0x38] != 0) return r;
    r = backend[0x39];
    if (static_cast<u8>(r) == 0) return r;
    try {
        alignas(16) u8 state[0xc0];
        sub_140648050(state, closure[2]);
        u8 ok = state[0x68];
        if (ok == 0) return r;
        u8* core = *static_cast<u8**>(closure[2]);
        sub_140645c80(core);
        F<u16>(core, 0x191) = 1;
        {
            CoreStepReset reset{core};
            sub_140493710(1, GB_GP(const char, 0x140c6a988));  // "invalid asset step budget"
            if (core[0x190] != 0) ok = frame >= F<u64>(core, 0x188);
            sub_140493710(ok, GB_GP(const char, 0x140c6a9a8));  // "asset frame identity decreased"
            r = core[0x190];
            if (static_cast<u8>(r) != 0 && frame == F<u64>(core, 0x188)) {
                if (core[0x193] != 0) r = 0;
            } else {
                core[0x190] = 1;
                F<u64>(core, 0x188) = frame;
                alignas(16) u8 step[0x20];
                sub_140648920(step, core, 2, 0x1000000);
                r = step[0];
            }
        }
        return r;
    } catch (const std::exception& e) {
        ReportException(closure[0], e);
        return 0;
    } catch (...) {
        ReportMessage(closure[0], GB_GP(const char, 0x140c6a9c8));  // "nonstandard Lua texture restore failure"
        return 0;
    }
}

// 0x1404d2550: closure {scene*}; draw with a camera {x, y, w, h, x2, y2}.
u64 sub_1404d2550(NativeSpriteScene** closure, const float* cam) {
    NativeSpriteScene* s = *closure;
    if (s->busy_91 != 0)
        ThrowLogicError(GB_GP(const char, 0x140c6a7b0));  // "native sprite scene is not reentrant"
    float c0 = cam[0];
    s->busy_91 = 1;
    SceneBusyReset reset{s};
    float w, h;
    if (!(kFltMax >= AbsF(c0)) || !(kFltMax >= AbsF(cam[1])) || !(kFltMax >= AbsF(cam[4])) ||
        !(kFltMax >= AbsF(cam[5])) || (w = cam[2], !(kFltMax >= AbsF(w))) ||
        (h = cam[3], !(kFltMax >= AbsF(h))) || !(w > 0.0f) || !(h > 0.0f) ||
        !(64.0f >= w) || !(64.0f >= h)) {
        SceneFail(s, GB_GP(const char, 0x140c6aa47), 0x1c);  // "invalid native sprite camera"
        return 0;
    }
    return sub_1404d03b0(s, 0, cam, 0.0f, 0.0f, 0);
}

// 0x1404d2740: closure {scene*}; draw with the default 320x180 viewport.
u64 sub_1404d2740(NativeSpriteScene** closure) {
    NativeSpriteScene* s = *closure;
    if (s->busy_91 != 0)
        ThrowLogicError(GB_GP(const char, 0x140c6a7b0));  // "native sprite scene is not reentrant"
    s->busy_91 = 1;
    SceneBusyReset reset{s};
    return sub_1404d03b0(s, 1, nullptr, 320.0f, 180.0f, 0);
}

// 0x1404d27f0: closure {scene*}; draw with a validated viewport (0, 65536].
u64 sub_1404d27f0(NativeSpriteScene** closure, float width, float height) {
    NativeSpriteScene* s = *closure;
    if (s->busy_91 != 0)
        ThrowLogicError(GB_GP(const char, 0x140c6a7b0));  // "native sprite scene is not reentrant"
    s->busy_91 = 1;
    SceneBusyReset reset{s};
    if (!(kFltMax >= AbsF(width)) || !(kFltMax >= AbsF(height)) || 0.0f >= width ||
        0.0f >= height || width > 65536.0f || height > 65536.0f) {
        SceneFail(s, GB_GP(const char, 0x140c6aa68), 0x1e);  // "invalid native sprite viewport"
        return 0;
    }
    return sub_1404d03b0(s, 1, nullptr, width, height, 1);
}

// 0x1404d6d60: std::function _M_manager of a locally stored 16-byte functor.
u32 sub_1404d6d60(void** dest, void* src, i32 op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c6c6f8);  // typeinfo of the functor
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        __builtin_memcpy(dest, src, 16);
    }
    return 0;
}


// ---------------------------------------------------------------------------
// Second pass (batch index 319): 0x1404ccf50, 0x1404d6da0, 0x1404d6db0,
// 0x1404d6dc0.  Translated from the objdump of out/base.exe.
// ---------------------------------------------------------------------------
namespace {

using GlEnumFn = void (*)(u32);
using GlEnum2Fn = void (*)(u32, u32);
using GlPixelStoreiFn = void (*)(u32, i32);
using GlGetIntegervFn = void (*)(u32, i32*);
using GlGetErrorFn = u32 (*)();
using GlColor4fFn = void (*)(float, float, float, float);
using GlPointerFn = void (*)(i32, u32, i32, const void*);
using GlDrawArraysFn = void (*)(u32, i32, i32);

// OPENGL32 IAT slots.
inline void GlEnable(u32 c) { GB_G(GlEnumFn, 0x140df4e08)(c); }
inline void GlDisable(u32 c) { GB_G(GlEnumFn, 0x140df4de8)(c); }
inline void GlEnableClientState(u32 c) { GB_G(GlEnumFn, 0x140df4e10)(c); }
inline void GlDisableClientState(u32 c) { GB_G(GlEnumFn, 0x140df4df0)(c); }
inline void GlBindTexture(u32 t, u32 id) { GB_G(GlEnum2Fn, 0x140df4d90)(t, id); }
inline void GlBlendFunc(u32 s, u32 d) { GB_G(GlEnum2Fn, 0x140df4d98)(s, d); }
inline void GlPixelStorei(u32 p, i32 v) { GB_G(GlPixelStoreiFn, 0x140df4e98)(p, v); }
inline void GlGetIntegerv(u32 p, i32* v) { GB_G(GlGetIntegervFn, 0x140df4e38)(p, v); }
inline u32 GlGetError() { return GB_G(GlGetErrorFn, 0x140df4e28)(); }
inline void GlColor4f(float r, float g, float b, float a) { GB_G(GlColor4fFn, 0x140df4db0)(r, g, b, a); }
inline void GlVertexPointer(i32 n, u32 t, i32 s, const void* p) { GB_G(GlPointerFn, 0x140df4ef8)(n, t, s, p); }
inline void GlTexCoordPointer(i32 n, u32 t, i32 s, const void* p) { GB_G(GlPointerFn, 0x140df4ed0)(n, t, s, p); }
inline void GlDrawArrays(u32 m, i32 f, i32 c) { GB_G(GlDrawArraysFn, 0x140df4df8)(m, f, c); }
// Extension entry points loaded at runtime: the pointers at 0x140d099d0
// (glActiveTexture) and 0x140d099e0 (glClientActiveTexture) point at the
// function-pointer variables.
inline void GlActiveTexture(u32 t) { (*GB_G(GlEnumFn*, 0x140d099d0))(t); }
inline void GlClientActiveTexture(u32 t) { (*GB_G(GlEnumFn*, 0x140d099e0))(t); }

// Deferred-GL recording flag (byte behind the pointer at 0x140d098c0) and
// the recorded fixed-function state block (pointer at 0x140d04970).
inline bool GlRecording() { return *GB_G(u8*, 0x140d098c0) != 0; }
inline u8* GlRecordState() { return GB_G(u8*, 0x140d04970); }

inline void RecordColor(float r, float g, float b, float a) {
    u8* st = GlRecordState();
    F<float>(st, 0x1010) = r;
    F<float>(st, 0x1014) = g;
    F<float>(st, 0x1018) = b;
    F<float>(st, 0x101c) = a;
}

// Saved {GL_TEXTURE_BINDING_2D, GL_UNPACK_ALIGNMENT, GL_ACTIVE_TEXTURE,
// GL_CLIENT_ACTIVE_TEXTURE}; the landing pad restores it through the
// original out-of-line guard destructor 0x140b7fcf0.
struct GlTextureStateGuard {
    i32* saved;
    ~GlTextureStateGuard() {
        if (saved != nullptr) sub_140b7fcf0(saved);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExceptionAllocGuard g{e};
        sub_140abd5c0(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), sub_140abd840);  // typeinfo std::runtime_error
}

// minsd / maxsd operand semantics (second operand on NaN).
inline double MinSd(double a, double b) { return a < b ? a : b; }
inline double MaxSd(double a, double b) { return a > b ? a : b; }

// Inlined intersection area of two {x, y, w, h} float rectangles in double.
inline double OverlapArea(const float* a, const float* b) {
    double xe = MinSd(static_cast<double>(a[2]) + static_cast<double>(a[0]),
                      static_cast<double>(b[2]) + static_cast<double>(b[0]));
    double xs = a[0] > b[0] ? static_cast<double>(a[0]) : static_cast<double>(b[0]);
    double xo = MaxSd(xe - xs, 0.0);
    double ye = MinSd(static_cast<double>(a[3]) + static_cast<double>(a[1]),
                      static_cast<double>(b[3]) + static_cast<double>(b[1]));
    double ys = a[1] > b[1] ? static_cast<double>(a[1]) : static_cast<double>(b[1]);
    double yo = MaxSd(ye - ys, 0.0);
    return yo * xo;
}

}  // namespace

// 0x1404ccf50: draw one textured quad from the native texture backend.
// self -> backend {std::map<u64, texture> header at +0x08, failed +0x38,
// ready +0x39}; texture node: key +0x20, GL name +0x28, source w/h
// +0x2c/+0x30, padded (GPU) w/h +0x34/+0x38.  src = {x, y, w, h} pixels,
// quad = 4 x {x, y}, color = RGBA packed high to low.  Returns the ready
// byte (0 when the token is unknown or the backend failed).
u32 sub_1404ccf50(void** self, u64 token, const u32* src, const float* quad, u32 color,
                  u8 keep_u, u8 keep_v) {
    u8* backend = static_cast<u8*>(*self);
    u8* header = backend + 0x08;
    u8* node = F<u8*>(backend, 0x10);
    if (node == nullptr) return 0;
    u8* found = header;
    do {
        u8* left = F<u8*>(node, 0x10);
        u8* right = F<u8*>(node, 0x18);
        if (F<u64>(node, 0x20) < token) {
            node = right;
        } else {
            found = node;
            node = left;
        }
    } while (node != nullptr);
    if (found == header || token < F<u64>(found, 0x20)) return 0;
    if (F<u8>(backend, 0x38) != 0) return 0;
    u32 ready = F<u8>(backend, 0x39);
    if (ready == 0) return ready;

    const char* rect_msg = GB_GP(const char, 0x140c6a7d8);  // "native sprite source rectangle exceeds texture"
    u32 sw = src[2];
    if (sw == 0) ThrowInvalidArgument(rect_msg);
    u32 sh = src[3];
    if (sh == 0) ThrowInvalidArgument(rect_msg);
    u32 sx = src[0];
    u32 tw = F<u32>(found, 0x2c);
    if (sx >= tw) ThrowInvalidArgument(rect_msg);
    u32 sy = src[1];
    u32 th = F<u32>(found, 0x30);
    if (sy >= th) ThrowInvalidArgument(rect_msg);
    if (tw - sx < sw || th - sy < sh) ThrowInvalidArgument(rect_msg);

    for (int i = 0; i < 8; ++i) {
        float a = AbsF(quad[i]);
        if (!(kFltMax >= a) || a > 100000000.0f)  // 0x140c6bc54
            ThrowInvalidArgument(GB_GP(const char, 0x140c6a808));  // "native sprite vertex exceeds finite range"
    }

    if ((color & 0xff) == 0) return ready;

    float pw = static_cast<float>(F<u32>(found, 0x34));
    float u0 = static_cast<float>(sx) / pw;
    float u1 = static_cast<float>(sw + sx) / pw;
    float ph = static_cast<float>(F<u32>(found, 0x38));
    float v0 = static_cast<float>(sy) / ph;
    float v1 = static_cast<float>(sh + sy) / ph;
    if (keep_u == 0) {
        float t = u1;
        u1 = u0;
        u0 = t;
    }
    if (keep_v == 0) {
        float t = v1;
        v1 = v0;
        v0 = t;
    }

    alignas(16) i32 saved[4] = {0, 4, 0x84c0, 0x84c0};  // 0x140c6bc60
    alignas(16) float tex[8] = {u1, v1, u0, v1, u0, v0, u1, v0};
    alignas(16) float pos[12] = {quad[0], quad[1], 0.0f, quad[2], quad[3], 0.0f,
                                 quad[4], quad[5], 0.0f, quad[6], quad[7], 0.0f};

    GlGetIntegerv(0x84e0, &saved[2]);  // GL_ACTIVE_TEXTURE
    GlActiveTexture(0x84c0);
    GlGetIntegerv(0x84e1, &saved[3]);  // GL_CLIENT_ACTIVE_TEXTURE
    GlClientActiveTexture(0x84c0);
    GlGetIntegerv(0x8069, &saved[0]);  // GL_TEXTURE_BINDING_2D
    GlGetIntegerv(0xcf5, &saved[1]);   // GL_UNPACK_ALIGNMENT
    GlPixelStorei(0xcf5, 1);

    GlTextureStateGuard guard{saved};
    if (*GB_G(u8*, 0x140d09950) != 0) sub_1405c4ab0();
    sub_1405e3160();

    if (GlRecording()) F<u8>(GlRecordState(), 0x1080) = 1; else GlEnable(0xde1);
    if (GlRecording()) F<u8>(GlRecordState(), 0x1020) = 1; else GlEnableClientState(0x8074);
    if (GlRecording()) F<u8>(GlRecordState(), 0x1038) = 1; else GlEnableClientState(0x8078);
    if (GlRecording()) F<u8>(GlRecordState(), 0x1050) = 0; else GlDisableClientState(0x8076);
    if (GlRecording()) F<u8>(GlRecordState(), 0x1068) = 0; else GlDisableClientState(0x8075);

    GlBindTexture(0xde1, F<u32>(found, 0x28));
    GlEnable(0xbe2);
    GlBlendFunc(0x302, 0x303);

    // (c * 65536 + 127) / 255 per channel (0x80808081 multiply-high, >> 7),
    // then * 2^-16 (0x140c6bc70).
    const float k = 1.52587890625e-05f;
    float cr = static_cast<float>(static_cast<i32>((((color >> 24) << 16) + 0x7fu) / 255u)) * k;
    float cg = static_cast<float>(static_cast<i32>(((color & 0xff0000u) + 0x7fu) / 255u)) * k;
    float cb = static_cast<float>(static_cast<i32>(((((color >> 8) & 0xffu) << 16) + 0x7fu) / 255u)) * k;
    float ca = static_cast<float>(static_cast<i32>((((color & 0xffu) << 16) + 0x7fu) / 255u)) * k;

    if (GlRecording()) RecordColor(cr, cg, cb, ca); else GlColor4f(cr, cg, cb, ca);
    if (GlRecording()) {
        u8* st = GlRecordState();
        F<i32>(st, 0x1024) = 3;
        F<u64>(st, 0x1028) = 0x1406;
        F<void*>(st, 0x1030) = pos;
    } else {
        GlVertexPointer(3, 0x1406, 0, pos);
    }
    if (GlRecording()) {
        u8* st = GlRecordState();
        F<i32>(st, 0x103c) = 2;
        F<u64>(st, 0x1040) = 0x1406;
        F<void*>(st, 0x1048) = tex;
    } else {
        GlTexCoordPointer(2, 0x1406, 0, tex);
    }
    if (GlRecording()) {
        if (sub_1405e0f60() && sub_1405e1e60()) GlDrawArrays(6, 0, 4);
    } else {
        GlDrawArrays(6, 0, 4);
    }
    if (GlRecording()) RecordColor(1.0f, 1.0f, 1.0f, 1.0f); else GlColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    GlDisable(0xbe2);
    if (GlGetError() != 0)
        ThrowRuntimeError(GB_GP(const char, 0x140c6a838));  // "native Lua textured quad draw failed"
    guard.saved = nullptr;

    GlPixelStorei(0xcf5, saved[1]);
    GlBindTexture(0xde1, static_cast<u32>(saved[0]));
    GlClientActiveTexture(static_cast<u32>(saved[3]));
    GlActiveTexture(static_cast<u32>(saved[2]));
    return ready;
}

// 0x1404d6da0 / 0x1404d6db0: empty functions (referenced from data only).
// Not hooked: --check reports only 1-2 bytes before the next function.
void sub_1404d6da0() {}
void sub_1404d6db0() {}

// 0x1404d6dc0: validate four {x, y, w, h} rectangles against the bounds in
// p (p[0] max x, p[1] max y, p[2] min x when p[6] < 0; when p[6] >= 0
// rectangle 3 is offset by p[5] and resized to p[3] x p[4]): every rectangle
// finite, non-empty and inside the bounds, no pairwise overlap, and (when
// ref is given and p[6] >= 0) no pairwise intersection area of the input
// rectangles larger than that of the reference rectangles.  Callers use only
// the low byte of the result.
bool sub_1404d6dc0(const float* rects, const float* p, const float* ref) {
    alignas(16) float c[16];
    __builtin_memcpy(c, rects, sizeof(c));
    const float mode = p[6];
    if (mode >= 0.0f) {
        float off = p[5];
        c[12] = c[12] + off;
        c[13] = off + c[13];
        c[14] = p[3];
        c[15] = p[4];
    }
    const float max_x = p[0];
    const float max_y = p[1];
    for (int i = 0; i < 4; ++i) {
        float min_x = (0.0f > mode) ? p[2] : 0.0f;
        const float* r = &c[4 * i];
        float x = r[0];
        float y = r[1];
        float w = r[2];
        float h = r[3];
        if (!(kFltMax >= AbsF(x)) || !(kFltMax >= AbsF(y)) || !(kFltMax >= AbsF(w)) ||
            !(kFltMax >= AbsF(h)))
            return false;
        if (!(w > 0.0f) || !(h > 0.0f)) return false;
        if (!(x >= min_x) || !(y >= 0.0f)) return false;
        float xr = w + x;
        if (!(max_x >= xr)) return false;
        float yb = h + y;
        if (!(max_y >= yb)) return false;
        if (i == 0) continue;
        const bool use_area = (ref != nullptr) && (mode >= 0.0f);
        for (int j = 0; j < i; ++j) {
            const float* o = &c[4 * j];
            if (o[0] + o[2] > x && xr > o[0] && o[1] + o[3] > y && yb > o[1]) return false;
            if (use_area &&
                OverlapArea(&rects[4 * j], &rects[4 * i]) > OverlapArea(&ref[4 * j], &ref[4 * i]))
                return false;
        }
    }
    return true;
}

}  // namespace gt::world

GB_HOOK(0x1404cdc70, gt::world::sub_1404cdc70)
GB_HOOK(0x1404cdd10, gt::world::sub_1404cdd10)
GB_HOOK(0x1404ce9e0, gt::world::sub_1404ce9e0)
GB_HOOK(0x1404cea00, gt::world::sub_1404cea00)
GB_HOOK(0x1404ceb20, gt::world::sub_1404ceb20)
GB_HOOK(0x1404ced10, gt::world::sub_1404ced10)
GB_HOOK(0x1404cedb0, gt::world::sub_1404cedb0)
GB_HOOK(0x1404cf0f0, gt::world::sub_1404cf0f0)
GB_HOOK(0x1404d0230, gt::world::sub_1404d0230)
GB_HOOK(0x1404d2550, gt::world::sub_1404d2550)
GB_HOOK(0x1404d2740, gt::world::sub_1404d2740)
GB_HOOK(0x1404d27f0, gt::world::sub_1404d27f0)
GB_HOOK(0x1404d6d60, gt::world::sub_1404d6d60)
GB_HOOK(0x1404ccf50, gt::world::sub_1404ccf50)
GB_HOOK(0x1404d6dc0, gt::world::sub_1404d6dc0)
