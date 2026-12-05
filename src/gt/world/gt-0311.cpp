// Batch gt-0311 (work/batches.json index 310, 0x14049d860 .. 0x14049e943).
// Translated from rebuild-asm/text/chunks/140492e00.asm (lines 9625..10800)
// and out/cache/text.dis, with the ida-full Hex-Rays output as a guide.
// Landing pads follow the LSDA call-site tables
// (gb-analysis-scratch/b258/lsda.py, b310/).
//
//   0x14049d860  forwarder: sub_14049bb00(a1, *a2, a4), returns a1.
//   0x14049d880  for every node of a std::map at (**a1)+0x58: release the
//                three objects' Surfaces (+0xc0); the Surface::Kill virtual
//                (0x1405cd8e0) is devirtualised/inlined like the original.
//   0x14049dba0  for every node: sub_140494a90 for the three layers, inside
//                try { } catch (const std::exception& e) -> string at
//                (**a1)+0x1a8 .assign(e.what()).
//   0x14049dd00  empty function.
//   0x14049dd10  ~vector<{u64; vector<>}> (element stride 0x20).
//   0x14049dd90  operator delete(p, 0x18).
//   0x14049dda0  ++counter 0x140defcc0; if (!ok) throw std::runtime_error(msg).
//   0x14049de10  reads the GL viewport back (GL_RGBA/GL_UNSIGNED_BYTE) and
//                counts pixels with any of R/G/B > 0x28.
//   0x14049df30  deleter of an "asset core" owner (0x120 bytes): stops its
//                worker (0x90 bytes), destroys members, frees.
//   0x14049e5b0  one-shot reset of the same owner ("asset core is not
//                reentrant" logic_error).
#include <cstddef>
#include <cstdint>
#include <exception>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_310_types.hpp"

// catch (const std::exception&) in 0x14049dba0: same linkonce replica of
// __cxxabiv1::__class_type_info's vtable as src/gt/testharness/gt-0239.cpp
// (slots point at the ORIGINAL members); libsupc++ compares type_info by name,
// so the handler matches the original std::exception typeinfo 0x140ba6cc0
// used by the original LSDA (type table entry -> 0x140b9bd68 -> 0x140ba6cc0).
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

using gt::world::b310::AssetEntry48;
using gt::world::b310::AssetEntry58;
using gt::world::b310::AssetOwner;
using gt::world::b310::AssetWorker;
using gt::world::b310::RawString;
using gt::world::b310::RawVec;
using gt::world::b310::VecHolder20;

extern "C" {
// runtime / CRT
void* sub_140af2030(std::uint64_t n);                                     // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t n);                             // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                  // __cxa_allocate_exception
void sub_140af2410(void* obj);                                            // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140abd5c0(void* self, const char* what);                        // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* self);                                           // std::runtime_error::~runtime_error
void sub_140aa5ba0(void* self, const char* what);                        // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* self);                                           // std::logic_error::~logic_error
[[noreturn]] void sub_140b99a30(const char* what);                        // std::__throw_length_error
[[noreturn]] void sub_140b99eb0(int err);                                 // std::__throw_system_error
[[noreturn]] void sub_140b99670();                                        // std::terminate
void* sub_140aec260(void* node);                                          // _Rb_tree_increment
void sub_140ad1160(void* str, const char* s);                             // basic_string::assign(const char*)
void sub_140acf650(void* str);                                            // basic_string::_M_dispose
void sub_140ace5a0(void* thread);                                         // std::thread::join
void sub_1400057b0(void* ctrl);                                           // _Sp_counted_base::_M_release
void* gb_memcpy310(void* d, const void* s, std::uint64_t n) __asm__("memcpy");   // import thunk 0x1409e1470
void* gb_memset310(void* d, int c, std::uint64_t n) __asm__("memset");           // import thunk 0x1409e1248
int gb_mutex_lock310(void* m) __asm__("pthread_mutex_lock");                     // thunk 0x1409e17c0
int gb_mutex_unlock310(void* m) __asm__("pthread_mutex_unlock");                 // thunk 0x1409e17b8
int gb_mutex_destroy310(void* m) __asm__("pthread_mutex_destroy");               // thunk 0x1409e17d0
__declspec(dllimport) void __stdcall glDeleteTextures(int n, const unsigned* textures);
__declspec(dllimport) void __stdcall glGetIntegerv(unsigned pname, int* params);
__declspec(dllimport) void __stdcall glReadPixels(int x, int y, int width, int height,
                                                  unsigned format, unsigned type, void* pixels);
// original code
void sub_1400111d0(void* app);                                            // application object constructor
void sub_14049bb00(void* a1, void* a2, void* a3);
void sub_140494a90(void* a1, void* a2, void* a3);
void sub_14064db60(void* core);
}

namespace gt::world {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;

template <class T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<u8*>(base) + off);
}

constexpr u32 kNoTextureLoaded = 2000000000u;  // 0x77359400

// Frees an allocation if the constructor running on it unwinds.
struct DeleteGuard {
    void* p;
    u64 size;
    ~DeleteGuard() {
        if (p != nullptr) sub_140af1ff0(p, size);
    }
};

struct ExceptionAllocGuard {
    void* obj;
    ~ExceptionAllocGuard() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

// Lazily constructed application singleton (*[0x140d04b70] == 0x140dec030,
// 0x115f0 bytes).
inline u8* App() {
    u8* app = static_cast<u8*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) {
        app = static_cast<u8*>(sub_140af2030(0x115f0));
        {
            DeleteGuard g{app, 0x115f0};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(void**, 0x140d04b70) = app;
    }
    return app;
}

inline void StrDispose(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

// Inlined basic_string::operator=(basic_string&&).
inline void StrMoveAssign(RawString* d, RawString* s) {
    if (s->ptr == s->buf) {
        if (d != s) {
            u64 n = s->len;
            if (n != 0) {
                if (n == 1)
                    d->ptr[0] = s->buf[0];
                else
                    gb_memcpy310(d->ptr, s->ptr, n);
            }
            d->len = n;
            d->ptr[n] = 0;
        }
    } else {
        char* old = nullptr;
        u64 old_cap = 0;
        if (d->ptr != d->buf) {
            old = d->ptr;
            old_cap = d->cap;
        }
        d->ptr = s->ptr;
        d->len = s->len;
        d->cap = s->cap;
        if (old != nullptr) {
            s->ptr = old;
            s->cap = old_cap;
        } else {
            s->ptr = s->buf;
        }
    }
    s->len = 0;
    s->ptr[0] = 0;
}

// Temporary default-constructed state (stack +0x20..+0x78 in the original).
struct WorkerState {
    i32 state;
    u8 unknown_04[4];
    RawString s1;
    RawString s2;
    i32 value;
    u8 unknown_4c[4];
    u64 extra;
};

// Inlined worker stop: set stop flag, join, reset the shared state under the
// mutex and bump the generation counter.
inline void WorkerStop(AssetWorker* w) {
    __atomic_exchange_n(&w->stop_80, static_cast<u8>(1), __ATOMIC_SEQ_CST);
    if (w->thread_88 != nullptr) sub_140ace5a0(&w->thread_88);
    int err = gb_mutex_lock310(&w->mutex_20);
    if (err != 0) sub_140b99eb0(err);
    u64 gen = w->generation_78;
    WorkerState tmp;
    tmp.state = 0;
    tmp.s1.ptr = tmp.s1.buf;
    tmp.s1.len = 0;
    tmp.s1.buf[0] = 0;
    tmp.s2.ptr = tmp.s2.buf;
    tmp.s2.len = 0;
    tmp.s2.buf[0] = 0;
    tmp.value = 0;
    tmp.extra = 0;
    w->state_28 = 0;
    StrMoveAssign(&w->str_30, &tmp.s1);
    StrMoveAssign(&w->str_50, &tmp.s2);
    w->value_70 = tmp.value;
    StrDispose(&tmp.s2);
    StrDispose(&tmp.s1);
    w->generation_78 = gen + 1;
    gb_mutex_unlock310(&w->mutex_20);
}

// Inlined Surface::Kill (0x1405cd8e0) when the vtable slot +0x38 is the
// original one, otherwise the virtual call.
inline void KillSurfaceOf(u8* obj) {
    u8* surf = obj + 0xc0;
    using KillFn = void (*)(void*);
    KillFn fn = (*reinterpret_cast<KillFn* const*>(surf))[7];
    if (reinterpret_cast<void*>(fn) != static_cast<void*>(GB_GP(char, 0x1405cd8e0))) {
        fn(surf);
        return;
    }
    u32 fbo = F<u32>(obj, 0xfc);
    if (fbo != 0) {
        u32 tmp = fbo;
        using DelFn = void (*)(int, const unsigned*);
        GB_G(DelFn, 0x140ded880)(1, &tmp);  // GL function pointer (via .refptr 0x140d04940)
        F<u32>(obj, 0xfc) = 0;
    }
    if (F<u32>(obj, 0xd8) != kNoTextureLoaded) {
        glDeleteTextures(1, &F<unsigned>(obj, 0xd8));
        F<u32>(obj, 0xd8) = kNoTextureLoaded;
        u8* app = App();
        F<i32>(app, 0x850) -= F<i32>(obj, 0x104);
        F<u32>(obj, 0x104) = 0;
    }
}

}  // namespace

// 0x14049d860
void* sub_14049d860(void* a1, void** a2, void* a3, void* a4) {
    (void)a3;
    sub_14049bb00(a1, *a2, a4);
    return a1;
}

// 0x14049d880
void ReleaseLayerSurfaces(u8*** a1) {
    u8* obj = **a1;
    u8* header = obj + 0x58;
    u8* node = F<u8*>(obj, 0x68);
    while (node != header) {
        KillSurfaceOf(F<u8*>(node, 0x28));
        KillSurfaceOf(F<u8*>(node, 0x30));
        KillSurfaceOf(F<u8*>(node, 0x38));
        node = static_cast<u8*>(sub_140aec260(node));
    }
}

// 0x14049dba0
void UpdateLayers(u8*** a1) {
    u8* obj = **a1;
    u8* header = obj + 0x58;
    u8* node = F<u8*>(obj, 0x68);
    if (node == header) return;
    try {
        do {
            for (i64 i = 0; i != 3; ++i) {
                u8* app = App();
                i64 s = (i != 2) ? i : 0;
                u64 off = static_cast<u32>(static_cast<u32>(-s) & 0x1a8u);
                sub_140494a90(F<void*>(node, 0x28 + i * 8), F<void*>(node, 0x40 + i * 16),
                              app + off + 0x2c0);
            }
            node = static_cast<u8*>(sub_140aec260(node));
        } while (header != node);
    } catch (const std::exception& e) {
        sub_140ad1160(**a1 + 0x1a8, e.what());
    }
}

// 0x14049dd00
void EmptyCallback() {}

// 0x14049dd10
void DestroyVecHolder20(RawVec<VecHolder20>* v) {
    VecHolder20* end = v->end;
    for (VecHolder20* it = v->begin; end != it; ++it) {
        u8* b = it->vec_begin_08;
        if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(it->vec_eos_18 - b));
    }
    VecHolder20* b = v->begin;
    if (b != nullptr)
        sub_140af1ff0(b, static_cast<u64>(reinterpret_cast<u8*>(v->eos) - reinterpret_cast<u8*>(b)));
}

// 0x14049dd90
void Delete18(void* p) { sub_140af1ff0(p, 0x18); }

// 0x14049dda0
void CheckOrThrowRuntime(u8 ok, const char* msg) {
    GB_G(u32, 0x140defcc0) += 1;
    if (ok != 0) return;
    void* exc = sub_140af2120(16);
    {
        ExceptionAllocGuard g{exc};
        sub_140abd5c0(exc, msg);
        g.obj = nullptr;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a80), &sub_140abd840);
}

// 0x14049de10
u32 CountBrightViewportPixels() {
    alignas(16) int vp[4] = {0, 0, 0, 0};
    glGetIntegerv(0xba2, vp);  // GL_VIEWPORT
    i64 w = vp[2];
    i64 h = vp[3];
    u64 n = static_cast<u64>(w * h) << 2;
    if (static_cast<i64>(n) < 0)
        sub_140b99a30(GB_GP(const char, 0x140c64260));  // "cannot create std::vector larger than max_size()"
    u8* p = nullptr;
    if (n != 0) {
        p = static_cast<u8*>(sub_140af2030(n));
        p[0] = 0;
        gb_memset310(p + 1, 0, n - 1);
    }
    {
        DeleteGuard g{p, n};
        glReadPixels(0, 0, static_cast<int>(w), static_cast<int>(h), 0x1908, 0x1401, p);  // GL_RGBA, GL_UNSIGNED_BYTE
        g.p = nullptr;
    }
    u32 cnt = 0;
    if (n != 0) {
        for (u64 i = 0; i < n; i += 4) {
            if (p[i] > 0x28 || p[i + 1] > 0x28 || p[i + 2] > 0x28) ++cnt;
        }
    } else if (p == nullptr) {
        return cnt;
    }
    sub_140af1ff0(p, n);
    return cnt;
}

namespace {

inline void WorkerStopNoexcept(AssetWorker* w) noexcept { WorkerStop(w); }

// Member destructors of AssetOwner (noexcept destructor context: the original
// has no call-site entries for these calls, so an exception terminates).
inline void DestroyOwnerMembers(AssetOwner* o) noexcept {
    {
        AssetEntry58* end = o->vec_f8.end;
        for (AssetEntry58* it = o->vec_f8.begin; end != it; ++it) {
            if (it->vec_begin_40 != nullptr)
                sub_140af1ff0(it->vec_begin_40, static_cast<u64>(it->vec_eos_50 - it->vec_begin_40));
            StrDispose(&it->str_20);
            StrDispose(&it->str_00);
        }
        AssetEntry58* b = o->vec_f8.begin;
        if (b != nullptr)
            sub_140af1ff0(b, static_cast<u64>(reinterpret_cast<u8*>(o->vec_f8.eos) -
                                              reinterpret_cast<u8*>(b)));
    }
    {
        AssetEntry48* end = o->vec_e0.end;
        for (AssetEntry48* it = o->vec_e0.begin; end != it; ++it) {
            StrDispose(&it->str_20);
            StrDispose(&it->str_00);
        }
        AssetEntry48* b = o->vec_e0.begin;
        if (b != nullptr)
            sub_140af1ff0(b, static_cast<u64>(reinterpret_cast<u8*>(o->vec_e0.eos) -
                                              reinterpret_cast<u8*>(b)));
    }
    StrDispose(&o->str_c0);
    StrDispose(&o->str_a0);
    StrDispose(&o->str_80);
    StrDispose(&o->str_60);
    StrDispose(&o->str_40);
    StrDispose(&o->str_20);
    WorkerStop(o->worker_10);
    AssetWorker* w = o->worker_10;
    if (w != nullptr) {
        if (w->thread_88 != nullptr) sub_140b99670();  // ~thread() on a joinable thread
        sub_140acf650(&w->str_50);
        sub_140acf650(&w->str_30);
        gb_mutex_destroy310(&w->mutex_20);
        sub_140acf650(&w->str_00);
        sub_140af1ff0(w, 0x90);
    }
}

}  // namespace

// 0x14049df30
void DeleteAssetOwner(AssetOwner** a1) {
    WorkerStopNoexcept((*a1)->worker_10);
    AssetOwner* o = *a1;
    if (o == nullptr) return;
    DestroyOwnerMembers(o);
    if (o->sp_ctrl_08 != nullptr) sub_1400057b0(o->sp_ctrl_08);
    sub_140af1ff0(o, 0x120);
}

// 0x14049e5b0
void ResetAssetOwner(AssetOwner** a1) {
    AssetOwner* o = *a1;
    if (o->flag_11a != 0) return;
    o->flag_11a = 1;
    WorkerStop(o->worker_10);
    u8* core = *o->core_ref_00;
    if (core[0x191] != 0) {
        core[0x192] = 1;
        void* exc = sub_140af2120(16);
        {
            ExceptionAllocGuard g{exc};
            sub_140aa5ba0(exc, GB_GP(const char, 0x140c64291));  // "asset core is not reentrant"
            g.obj = nullptr;
        }
        sub_140af2760(exc, GB_G(void*, 0x140d06a10), &sub_140aa5e20);
    }
    u16 one = 1;
    __builtin_memcpy(core + 0x191, &one, 2);
    sub_14064db60(core);
    AssetEntry48* b48 = o->vec_e0.begin;
    AssetEntry48* e48 = o->vec_e0.end;
    core[0x191] = 0;
    if (b48 != e48) {
        for (AssetEntry48* it = b48; e48 != it; ++it) {
            StrDispose(&it->str_20);
            StrDispose(&it->str_00);
        }
        o->vec_e0.end = b48;
    }
    AssetEntry58* b58 = o->vec_f8.begin;
    AssetEntry58* e58 = o->vec_f8.end;
    if (b58 != e58) {
        for (AssetEntry58* it = b58; e58 != it; ++it) {
            if (it->vec_begin_40 != nullptr)
                sub_140af1ff0(it->vec_begin_40, static_cast<u64>(it->vec_eos_50 - it->vec_begin_40));
            StrDispose(&it->str_20);
            StrDispose(&it->str_00);
        }
        o->vec_f8.end = b58;
    }
    char* s = o->str_c0.ptr;
    o->flag_118 = 1;
    s[0] = 0;
    o->str_c0.len = 0;
}

}  // namespace gt::world

GB_HOOK(0x14049d860, gt::world::sub_14049d860)
GB_HOOK(0x14049d880, gt::world::ReleaseLayerSurfaces)
GB_HOOK(0x14049dba0, gt::world::UpdateLayers)
// 0x14049dd00 not hooked: 1-byte `ret` with only 2 bytes before the next function.
GB_HOOK(0x14049dd10, gt::world::DestroyVecHolder20)
GB_HOOK(0x14049dd90, gt::world::Delete18)
GB_HOOK(0x14049dda0, gt::world::CheckOrThrowRuntime)
GB_HOOK(0x14049de10, gt::world::CountBrightViewportPixels)
GB_HOOK(0x14049df30, gt::world::DeleteAssetOwner)
GB_HOOK(0x14049e5b0, gt::world::ResetAssetOwner)
