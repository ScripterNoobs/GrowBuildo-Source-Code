// Batch gt-0241 (work/batches.json index 240): gt-app functions at
// 0x140352640..0x1403564a9.  Mostly std::function invokers of the lambdas
// built in NativeWorldView::CrossfadeWorldMusic (world music / background SFX
// volume crossfade), the NativeLegalMenu scroll helpers and two boost::function
// managers (NativeLegalMenu bind_t, NativeRulesNotice::Begin lambda).
// Translated from the disassembly (objdump -M intel of out/base.exe);
// Hex-Rays was a hint only (it dropped float arguments passed in xmm1/xmm2 to
// several calls and mis-read the tail calls).
//
// Not converted (see work/manifest/batch_240.json): 0x140353a20
// (NativeWorldView::CrossfadeWorldMusic body, 5957 bytes) and 0x1403555c0
// (legal menu layout self-check, 2781 bytes).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                             // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                     // operator delete(void*, size_t)
[[noreturn]] void sub_140b99cb0();                                   // std::__throw_bad_function_call
char* sub_140ad2550(void* self, std::uint64_t* cap, std::uint64_t old);  // basic_string::_M_create
std::uint64_t sub_140acf670(void* self, std::uint64_t pos, std::uint64_t n1, const char* s,
                            std::uint64_t n2);                       // basic_string::_M_replace
void* sub_140af2120(std::uint64_t size);                             // __cxa_allocate_exception
void sub_140af2410(void* obj);                                       // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void* dtor); // __cxa_throw
void sub_140aa5ba0(void* self, const char* what);                    // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                      // std::logic_error::~logic_error
void sub_140abd5c0(void* self, const char* what);                    // std::runtime_error(const char*)
void sub_140abd840(void* self);                                      // std::runtime_error::~runtime_error
std::uint8_t sub_140a847f0(const void* self, const void* other);     // std::type_info::operator==
void* sub_140aec1b0(void* node);                                     // _Rb_tree_decrement

// imports (thunks / IAT of the original)
void* memcpy(void* d, const void* s, std::uint64_t n);
void* memset(void* d, int c, std::uint64_t n);
std::uint64_t strlen(const char* s);
int rand();
void SDL_LockAudioDevice(std::uint32_t dev);
void SDL_UnlockAudioDevice(std::uint32_t dev);
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

// original code
void* sub_14030d300();                                               // audio manager singleton
std::uint64_t sub_1405d4b90(void* p, std::uint32_t b);
std::uint64_t sub_1407a6670(void* a1, std::uint64_t a2, std::uint32_t a3, std::uint32_t a4,
                            std::uint64_t a5, std::uint64_t a6, std::uint32_t a7,
                            std::uint32_t a8, float a9, std::uint64_t a10, std::uint32_t a11,
                            std::uint32_t a12, std::uint64_t a13);
std::uint64_t sub_140088ca0(void* sig, void* variant);               // Variant changed signal
void sub_14030bdb0(void* functor, void* a, void* b, void* c);        // lambda invoker
void sub_140813590(void* p, float v);
void* sub_1405f6680(void* parent, void* name, std::uint64_t zero, float* pos, float* size,
                    void* text, float one, std::uint32_t zero2);
std::uint64_t sub_1405f2600(void* ent, std::uint32_t a, float b);
void sub_1405fa930(void* out_vec2, void* ent);
void sub_1405faaa0(void* out_vec2, void* ent);
void* sub_1405e98f0(void* ent, void* name);                          // child entity by name
void* sub_1405e9310(void* ent, void* name);                          // child entity by name (recursive)
void* sub_1405cfad0(void* vardb, void* name);                        // VariantDB::GetVar
void sub_1405f5300(void* ent, void* vec2);
void* sub_1405cff00(void* varfuncs, void* name);                     // GetFunction
void sub_1400ab140(void* src_fn, void* dst_fn);
void sub_140088600(void* slot, void* tracked_variant);
void sub_140088570(void* tracked_variant);
void sub_14009f950(void* out_conn, void* sig, void* lock, void* slot);
void sub_1400040b0(void* slot);
void sub_140078310(void* slot);                                      // slot tracked-vector dtor
std::uint64_t sub_1400f9500(void* p);
void sub_1400057b0(void* counted);                                   // sp_counted_base::release
void sub_1400111d0(void* app);                                       // App constructor
void* sub_140008d50();                                               // GetApp
std::uint32_t sub_1400eeb70();                                       // GetTick
void sub_140075c40(void* str, const char* s, void* alloc);           // string(const char*, alloc)
void sub_1405ec030(void* ent, void* fn_name, void* variant, void* arg_name);
}

namespace gt::audio {

namespace {

using gt::enet::RawString;

template <typename T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + off);
}

inline void StrDispose(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}
struct StrGuard {
    RawString* s;
    ~StrGuard() {
        if (s != nullptr) StrDispose(s);
    }
};

// Inlined std::string copy of (src, len) as emitted by the original: copies
// len + 1 bytes (including the source terminator).
inline void StrCopyN(RawString* s, const char* src, std::uint64_t len) {
    std::uint64_t n = len;
    char* dst = s->buf;
    s->p = dst;
    if (len > 15) {
        dst = sub_140ad2550(s, &n, 0);
        s->p = dst;
        s->cap = n;
    }
    if (n == 0) {
        *dst = *src;
    } else if (n + 1 != 0) {
        memcpy(dst, src, n + 1);
    }
    s->n = n;
}

inline void StrLiteral(RawString* s, const char* lit, std::uint64_t len) {
    s->p = s->buf;
    std::memcpy(s->buf, lit, len + 1);
    s->n = len;
}

struct ExcGuard {
    void* obj;
    ~ExcGuard() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

[[noreturn]] void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExcGuard g{e};
        sub_140abd5c0(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

inline bool IsFn(const void* fn, std::uint64_t va) {
    return fn == static_cast<const void*>(GB_GP(char, va));
}

// App singleton (0x140d04b70 holds the address of the App* slot).
inline std::uint8_t* GetAppInline() {
    std::uint8_t* app = *GB_G(std::uint8_t**, 0x140d04b70);
    if (app == nullptr) {
        app = static_cast<std::uint8_t*>(sub_140af2030(0x115f0));
        struct NewGuard {
            void* p;
            ~NewGuard() {
                if (p != nullptr) sub_140af1ff0(p, 0x115f0);
            }
        } g{app};
        sub_1400111d0(app);
        g.p = nullptr;
        *GB_G(std::uint8_t**, 0x140d04b70) = app;
    }
    return app;
}

// boost::detail::sp_counted_base release of the weak count (+0xc) with the
// devirtualized default destroy() (vtable slot 3) check.
inline void WeakRelease(std::uint8_t* cnt, const void* default_destroy) {
    if (__atomic_sub_fetch(&F<std::int32_t>(cnt, 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
        void** vt = F<void**>(cnt, 0);
        using Fn = void (*)(void*);
        if (vt[3] == default_destroy)
            reinterpret_cast<Fn>(vt[1])(cnt);
        else
            reinterpret_cast<Fn>(vt[3])(cnt);
    }
}

}  // namespace

// 0x140352640: invoker: tmp = fnA(arg) (std::function<std::string(..)> at
// closure+0x1e0), return fnB(tmp) (std::function at closure+0x1c0).
std::uint64_t CrossfadeInvokeStringPipe(void** functor, void* arg) {
    std::uint8_t* c = static_cast<std::uint8_t*>(*functor);
    if (F<void*>(c, 0x1f0) == nullptr) sub_140b99cb0();
    RawString tmp;
    reinterpret_cast<void (*)(RawString*, void*, void*)>(F<void*>(c, 0x1f8))(&tmp, c + 0x1e0, arg);
    StrGuard g{&tmp};
    if (F<void*>(c, 0x1d0) == nullptr) sub_140b99cb0();
    return reinterpret_cast<std::uint64_t (*)(void*, RawString*)>(F<void*>(c, 0x1d8))(c + 0x1c0, &tmp);
}

// 0x1403526d0: invoker returning a struct (hidden result pointer): forwards
// the fourth argument to the std::function at closure+0x218.
void* CrossfadeInvokeStructFwd(void* result, void** functor, void* /*a3*/, void* a4) {
    std::uint8_t* c = static_cast<std::uint8_t*>(*functor);
    if (F<void*>(c, 0x228) == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*, void*, void*)>(F<void*>(c, 0x230))(result, c + 0x218, a4);
    return result;
}

// 0x140352710: invoker forwarding all arguments (tail call) to the
// std::function at closure+0x1f8.
std::uint64_t CrossfadeInvokeForward(void** functor, std::uint64_t a2, std::uint64_t a3,
                                     std::uint64_t a4) {
    std::uint8_t* c = static_cast<std::uint8_t*>(*functor);
    if (F<void*>(c, 0x208) == nullptr) sub_140b99cb0();
    using Fn = std::uint64_t (*)(void*, std::uint64_t, std::uint64_t, std::uint64_t);
    return reinterpret_cast<Fn>(F<void*>(c, 0x210))(c + 0x1f8, a2, a3, a4);
}

// 0x140352740: if (*p) sub_1405d4b90(*p, *flag).
void InvokeFlagSetter(void* /*functor*/, void** p, const std::uint8_t* flag) {
    void* obj = *p;
    if (obj != nullptr) sub_1405d4b90(obj, *flag);
}

// 0x140352760: random int in [*lo, *hi) (returns *lo when equal).
std::int32_t RandomRange(void* /*functor*/, const std::int32_t* lo, const std::int32_t* hi) {
    std::int32_t h = *hi;
    std::int32_t l = *lo;
    if (h == l) return l;
    std::int32_t r = rand();
    return l + r % (h - l);
}

// 0x140352790: invoker forwarding a packed argument block to sub_1407a6670.
std::uint64_t InvokeArgsBlock(void** closure, std::uint8_t* args) {
    void* a1 = *static_cast<void**>(closure[0]);
    std::uint64_t a10;
    std::memcpy(&a10, args + 0x2c, 8);
    return sub_1407a6670(a1, F<std::uint64_t>(args, 0x0), F<std::uint32_t>(args, 0x8),
                         F<std::uint32_t>(args, 0xc), F<std::uint64_t>(args, 0x10),
                         F<std::uint64_t>(args, 0x18), F<std::uint32_t>(args, 0x20),
                         F<std::uint32_t>(args, 0x24), F<float>(args, 0x28), a10,
                         F<std::uint8_t>(args, 0x34), F<std::uint8_t>(args, 0x35),
                         reinterpret_cast<std::uint64_t>(closure[1]));
}

// 0x140352810: Variant (**closure) = 0.0f (type 1), fire the change signal.
std::uint64_t VariantSetFloatZero(void*** closure) {
    std::uint8_t* v = static_cast<std::uint8_t*>(**closure);
    std::uint8_t* sig = F<std::uint8_t*>(v, 0x40);
    F<std::uint32_t>(v, 0x0) = 1;
    F<std::uint32_t>(v, 0x10) = 0;
    if (sig == nullptr) return 0;
    return sub_140088ca0(F<void*>(sig, 0x8), v);
}

// 0x140352840: copy of map<uint32, std::string>(closure+0xf0)[100] or "".
RawString* MapStringAt100(RawString* out, void* /*functor*/, void** closure) {
    std::uint8_t* c = static_cast<std::uint8_t*>(*closure);
    std::uint8_t* header = c + 0xf0;
    std::uint8_t* x = F<std::uint8_t*>(c, 0xf8);
    if (x != nullptr) {
        std::uint8_t* y = header;
        do {
            if (F<std::uint32_t>(x, 0x20) > 0x63) {
                y = x;
                x = F<std::uint8_t*>(x, 0x10);
            } else {
                x = F<std::uint8_t*>(x, 0x18);
            }
        } while (x != nullptr);
        if (header != y && F<std::uint32_t>(y, 0x20) <= 0x64) {
            StrCopyN(out, F<const char*>(y, 0x28), F<std::uint64_t>(y, 0x30));
            return out;
        }
    }
    out->buf[0] = 0;
    out->p = out->buf;
    out->n = 0;
    return out;
}

// 0x140352980: audio manager virtual +0x20 (play/load with 4 flags) unless it
// is the default 0x1405c0240; the name is passed as a std::string copy.
void AudioCallWithFlags(void* /*a1*/, void* /*a2*/, const RawString* name, const std::int32_t* a4,
                        const std::int32_t* a5, const std::int32_t* a6, const std::int32_t* a7) {
    std::int32_t f4 = *a4;
    std::int32_t f7 = *a7;
    std::int32_t f6 = *a6;
    std::int32_t f5 = *a5;
    void* au = sub_14030d300();
    void* fn = F<void*>(*static_cast<void**>(au), 0x20);
    RawString tmp;
    StrCopyN(&tmp, name->p, name->n);
    StrGuard g{&tmp};
    if (!IsFn(fn, 0x1405c0240)) {
        using Fn = void (*)(void*, RawString*, std::uint32_t, std::uint32_t, std::uint32_t,
                            std::uint32_t);
        reinterpret_cast<Fn>(fn)(au, &tmp, f4 != 0, f5 != 0, f6 != 0, f7 != 0);
    }
}

// 0x140352af0: audio manager StopMusic (vtable +0x50), devirtualized for
// 0x1405c0820: kill the music channel (+0x30) via vtable +0x30 unless it is the
// nullsub 0x1404b42f0, clear it, and clear the last music file name (+0x8).
std::uint64_t AudioStopMusic() {
    std::uint8_t* au = static_cast<std::uint8_t*>(sub_14030d300());
    void** vt = F<void**>(au, 0);
    void* fn = vt[0x50 / 8];
    if (!IsFn(fn, 0x1405c0820)) return reinterpret_cast<std::uint64_t (*)(void*)>(fn)(au);
    void* ch = F<void*>(au, 0x30);
    if (ch == nullptr) return reinterpret_cast<std::uint64_t>(au);
    void* kill = vt[0x30 / 8];
    if (!IsFn(kill, 0x1404b42f0)) reinterpret_cast<void (*)(void*, void*)>(kill)(au, ch);
    F<void*>(au, 0x30) = nullptr;
    return sub_140acf670(au + 0x8, 0, F<std::uint64_t>(au, 0x10), GB_GP(const char, 0x140c2b4c0), 0);
}

// 0x140352b80: audio manager SetMusicVol (vtable +0xc8), devirtualized for
// 0x14030c660 (SDL backend: locked update of the playing music volume).
void AudioSetMusicVol(void* /*functor*/, void* /*a2*/, const float* pv) {
    float v = *pv;
    std::uint8_t* au = static_cast<std::uint8_t*>(sub_14030d300());
    void* fn = F<void*>(F<void*>(au, 0), 0xc8);
    if (!IsFn(fn, 0x14030c660)) {
        if (IsFn(fn, 0x1400014c0)) return;
        reinterpret_cast<void (*)(void*, float)>(fn)(au, v);
        return;
    }
    if (F<std::uint32_t>(au, 0xb8) == 0) {
        F<float>(au, 0x60) = v;
        return;
    }
    SDL_LockAudioDevice(F<std::uint32_t>(au, 0xb8));
    alignas(16) void* functor[4];
    functor[0] = au;
    functor[1] = nullptr;
    functor[2] = GB_G(void*, 0x140c2dba8);  // manager 0x14030be90
    functor[3] = GB_GP(char, 0x14030bdb0);
    std::uint32_t dev = F<std::uint32_t>(au, 0xb8);
    if (dev == 0) {
        F<float>(au, 0x60) = v;
        return;
    }
    std::uint8_t b;
    std::uint32_t u;
    float scaled = F<float>(au, 0xe8) * v;
    sub_14030bdb0(functor, &b, &u, &scaled);
    F<float>(au, 0x60) = v;
    SDL_UnlockAudioDevice(dev);
}

// 0x140352ca0: music crossfade "music_vol" variable reader.
std::uint64_t CrossfadeReadMusicVol(void*** closure, void* /*a2*/, const RawString* name) {
    if (name->n != 9) ThrowLogicError(GB_GP(const char, 0x140c2b4d0));
    std::uint64_t head;
    std::memcpy(&head, name->p, 8);
    if (head != 0x6f765f636973756dull || name->p[8] != 'l')
        ThrowLogicError(GB_GP(const char, 0x140c2b4d0));
    void** cap = *closure;
    std::uint8_t* src = static_cast<std::uint8_t*>(cap[1]);
    void** dst = static_cast<void**>(cap[0]);
    if (F<void*>(src, 0x248) == nullptr) sub_140b99cb0();
    *dst = reinterpret_cast<void* (*)(void*)>(F<void*>(src, 0x250))(src + 0x238);
    std::uint8_t* var = *static_cast<std::uint8_t**>(cap[0]);
    if (var == nullptr) ThrowLogicError(GB_GP(const char, 0x140c2b4f8));
    void* sig = F<void*>(var, 0x40);
    std::uint32_t v10 = F<std::uint32_t>(var, 0x10);
    std::uint8_t* out = static_cast<std::uint8_t*>(cap[2]);
    F<std::uint32_t>(out, 0x0) = F<std::uint32_t>(var, 0x0);
    F<std::uint32_t>(out, 0x4) = v10;
    F<std::uint8_t>(out, 0x8) = sig != nullptr;
    return reinterpret_cast<std::uint64_t>(out);
}

// 0x140352d90: is a background audio owner bound?
std::uint32_t CrossfadeHasBackgroundOwner(void** closure) {
    std::uint8_t* c = static_cast<std::uint8_t*>(*closure);
    std::uint8_t* p = F<std::uint8_t*>(c, 0x9a8);
    if (p != nullptr && F<void*>(p, 0xb98) != nullptr) return 1;
    if (F<void*>(c, 0x998) != nullptr) return 1;
    if (F<void*>(c, 0x9a0) != nullptr) return 1;
    std::uint8_t* q = F<std::uint8_t*>(c, 0x10b8);
    if (q == nullptr) return 0;
    std::uint8_t b = F<std::uint8_t>(q, 0x18c);
    if (b == 0) return b;
    ThrowRuntimeError(GB_GP(const char, 0x140c2b518));
}

namespace {
// Shared tail of 0x140352e40 for the two std::function-backed SFX owners.
inline void SetOwnerSfxVol(std::uint8_t* o, float scale, std::uint64_t mgr, std::uint64_t inv,
                           std::uint64_t fn_off, std::uint64_t cur, std::uint64_t flag,
                           std::uint64_t state, std::uint64_t chan) {
    if (F<void*>(o, mgr) == nullptr) sub_140b99cb0();
    float r = reinterpret_cast<float (*)(void*)>(F<void*>(o, inv))(o + fn_off);
    float x = r * scale;
    if (x == F<float>(o, cur)) return;
    F<float>(o, cur) = x;
    if (F<std::uint8_t>(o, flag) != 0) return;
    if ((F<std::uint32_t>(o, state) & 0xfffffffdu) != 0) return;
    if (F<void*>(o, chan) == nullptr) return;
    void* au = sub_14030d300();
    void* fn = F<void*>(F<void*>(au, 0), 0xa0);
    if (IsFn(fn, 0x14018f810)) return;
    reinterpret_cast<void (*)(void*, void*, float)>(fn)(au, F<void*>(o, chan), x);
}
}  // namespace

// 0x140352e40: background SFX volume setter (weather owner, then the two
// std::function-backed owners).
void CrossfadeSetBackgroundVol(void** closure, const float* pv) {
    std::uint8_t* c = static_cast<std::uint8_t*>(*closure);
    float v = *pv;
    std::uint8_t* p = F<std::uint8_t*>(c, 0x9a8);
    if (p != nullptr) {
        std::uint8_t* o = F<std::uint8_t*>(p, 0xb98);
        if (o != nullptr) {
            void* fn = F<void*>(F<void*>(o, 0), 0x68);
            if (IsFn(fn, 0x1408137e0)) {
                std::uint8_t* t = F<std::uint8_t*>(o, 0x10);
                std::uint32_t id = F<std::uint32_t>(F<std::uint8_t*>(o, 0x8), 0x10);
                void* vf = F<void*>(F<void*>(t, 0), 0xe8);
                reinterpret_cast<void (*)(void*, std::uint32_t, float)>(vf)(t, id, v);
                return;
            }
            if (IsFn(fn, 0x1408137c0)) {
                sub_140813590(F<void*>(F<std::uint8_t*>(o, 0x580), 0x8), v);
                return;
            }
            if (IsFn(fn, 0x1408137d0)) {
                sub_140813590(F<void*>(F<std::uint8_t*>(o, 0x320), 0x8), v);
                return;
            }
            reinterpret_cast<void (*)(void*, float)>(fn)(o, v);
            return;
        }
    }
    std::uint8_t* a = F<std::uint8_t*>(c, 0x998);
    if (a != nullptr) {
        float s = v * GB_G(float, 0x140c2dbb0);  // 0.25
        SetOwnerSfxVol(a, s, 0x268, 0x270, 0x258, 0x250, 0x24c, 0x248, 0x230);
        return;
    }
    std::uint8_t* b = F<std::uint8_t*>(c, 0x9a0);
    if (b == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140c2b548));
    float s = GB_G(float, 0x140c2dbb0) * v;  // 0.25
    SetOwnerSfxVol(b, s, 0x638, 0x640, 0x628, 0x600, 0x5fc, 0x5f8, 0x5e0);
}

// 0x140353100: create a text child under self+0x78 with a layout derived from
// the screen size (ints at the addresses held in 0x140d099a0 / 0x140d099b0).
std::uint64_t CreateScaledTextChild(std::uint8_t* self, const char* s, std::uint64_t len, float a4,
                                    float* out_y) {
    RawString text;
    StrCopyN(&text, s, len);
    StrGuard g_text{&text};
    std::uint64_t r;
    void* ent;
    {
        RawString empty;
        empty.p = empty.buf;
        empty.buf[0] = 0;
        empty.n = 0;
        StrGuard g_empty{&empty};
        float fa = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
        float fb = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
        const float* k2 = GB_GP(const float, 0x140c2dbc0);  // {434, 200}
        const float* d = GB_GP(const float, 0x140c2dbd0);   // {480, 320}
        float size[2];
        size[0] = static_cast<float>(static_cast<std::int32_t>(fa * k2[0])) / d[0];
        size[1] = static_cast<float>(static_cast<std::int32_t>(fb * k2[1])) / d[1];
        float pos[2];
        std::int32_t ix = static_cast<std::int32_t>(fa * GB_G(float, 0x140c2dbb4));  // 5.0
        pos[0] = static_cast<float>(ix) / d[0];
        pos[1] = a4;
        ent = sub_1405f6680(F<void*>(self, 0x78), &empty, 0, pos, size, &text, 1.0f, 0);
    }
    StrDispose(&text);
    g_text.s = nullptr;
    r = sub_1405f2600(ent, F<std::uint32_t>(self, 0xf0), F<float>(self, 0xf4));
    if (out_y != nullptr) {
        float v[2];
        sub_1405fa930(v, ent);
        *out_y = v[1];
        r = reinterpret_cast<std::uint64_t>(out_y);
    }
    return r;
}

// 0x140353330: connect "OnButtonSelected" of *pent to a boost::bind of the
// member at 0x140357a20 on *self (tracked through the object's weak_ptr).
void ConnectOnButtonSelected(void** self, void** pent) {
    std::uint8_t* ent = static_cast<std::uint8_t*>(*pent);
    RawString name;
    {
        std::uint64_t cap = 16;
        name.p = name.buf;
        name.p = sub_140ad2550(&name, &cap, 0);
        name.cap = cap;
        std::memcpy(name.p, GB_GP(const char, 0x140c2dbe0), 16);  // "OnButtonSelected"
        name.p[cap] = 0;
        name.n = cap;
    }
    StrGuard g_name{&name};
    std::uint8_t* fo = static_cast<std::uint8_t*>(sub_1405cff00(ent + 0x78, &name));
    void* obj = *self;

    // signals2::slot: tracked vector (+0x0..+0x18), boost::function (+0x18).
    alignas(16) std::uint8_t slot[0x40];
    std::memset(slot, 0, 0x20);
    struct SlotGuard {
        std::uint8_t* s;
        bool full;
        ~SlotGuard() {
            if (full) {
                sub_1400040b0(s);
                return;
            }
            std::uint64_t vt = F<std::uint64_t>(s, 0x18);
            if (vt != 0 && (vt & 1) == 0) {
                using Mgr = void (*)(void*, void*, int);
                Mgr m = *reinterpret_cast<Mgr*>(vt & ~1ull);
                if (m != nullptr) m(s + 0x20, s + 0x20, 2);
            }
            sub_140078310(s);
        }
    } g_slot{slot, false};
    {
        alignas(16) std::uint64_t fn[4];
        fn[1] = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x140357a20));
        fn[3] = reinterpret_cast<std::uint64_t>(obj);
        fn[2] = 0;
        fn[0] = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x140c2d960)) | 1;
        struct FnGuard {
            std::uint64_t* f;
            ~FnGuard() {
                std::uint64_t vt = f[0];
                if (vt != 0 && (vt & 1) == 0) {
                    using Mgr = void (*)(void*, void*, int);
                    Mgr m = *reinterpret_cast<Mgr*>(vt & ~1ull);
                    if (m != nullptr) m(f + 1, f + 1, 2);
                }
            }
        } g_fn{fn};
        sub_1400ab140(fn, slot + 0x18);
    }
    g_slot.full = true;
    if (obj != nullptr) {
        std::uint64_t w0 = F<std::uint64_t>(obj, 0x0);
        std::uint8_t* w1 = F<std::uint8_t*>(obj, 0x8);
        if (w1 != nullptr) __atomic_add_fetch(&F<std::int32_t>(w1, 0xc), 1, __ATOMIC_SEQ_CST);
        alignas(16) std::uint8_t var[0x18];
        F<std::uint32_t>(var, 0x0) = 0;
        F<std::uint64_t>(var, 0x8) = w0;
        F<std::uint8_t*>(var, 0x10) = w1;
        sub_140088600(slot, var);
        sub_140088570(var);
    }
    std::uint8_t* sig = F<std::uint8_t*>(fo, 0x18);
    // garbage_collecting_lock: auto_buffer<shared_ptr<void>, 10> + mutex.
    alignas(16) std::uint8_t lock[0xc0];
    F<std::uint64_t>(lock, 0xa0) = 10;
    F<std::uint8_t*>(lock, 0xa8) = lock;
    F<std::uint64_t>(lock, 0xb0) = 0;
    F<void*>(lock, 0xb8) = F<void*>(sig, 0x18);
    EnterCriticalSection(F<void*>(lock, 0xb8));
    alignas(16) std::uint8_t conn[0x10];
    sub_14009f950(conn, sig, lock, slot);
    LeaveCriticalSection(F<void*>(lock, 0xb8));
    std::uint8_t* buf = F<std::uint8_t*>(lock, 0xa8);
    if (buf != nullptr) {
        std::uint64_t size = F<std::uint64_t>(lock, 0xb0);
        if (size != 0) {
            std::uint8_t* lo = buf - 0x10;
            std::uint8_t* p = buf + (size - 1) * 0x10;
            const void* def_destroy = GB_G(void*, 0x140d05610);
            while (lo < p) {
                std::uint8_t* cnt = F<std::uint8_t*>(p, 0x8);
                if (cnt != nullptr &&
                    __atomic_sub_fetch(&F<std::int32_t>(cnt, 0x8), 1, __ATOMIC_SEQ_CST) == 0) {
                    reinterpret_cast<void (*)(void*)>(F<void**>(cnt, 0)[2])(cnt);
                    WeakRelease(cnt, def_destroy);
                }
                p -= 0x10;
            }
            buf = F<std::uint8_t*>(lock, 0xa8);
        }
        std::uint64_t cap = F<std::uint64_t>(lock, 0xa0);
        if (cap > 10) sub_140af1ff0(buf, cap << 4);
    }
    std::uint8_t* ccnt = F<std::uint8_t*>(conn, 0x8);
    if (ccnt != nullptr) WeakRelease(ccnt, GB_GP(char, 0x1400014a0));
}

// 0x140353700: boost::function manager for
// bind_t<void, mf1<void, NativeLegalMenu, VariantList*>, list2<value<NativeLegalMenu*>, arg<1>>>
// (stored locally, 24 bytes).
void Mgr_LegalMenuBind(void* in, void* out, std::uint32_t op) {
    const void* ti = GB_GP(char, 0x140c2d790);
    if (op != 4) {
        if (op <= 1) {
            std::memcpy(out, in, 0x18);
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            std::uint8_t eq = sub_140a847f0(*static_cast<void**>(out), ti);
            *static_cast<void**>(out) = eq != 0 ? in : nullptr;
            return;
        }
    }
    *static_cast<const void**>(out) = ti;
    F<std::uint16_t>(out, 0x8) = 0;
}

// 0x140353790: std::vector<uint8_t>::_M_fill_assign (zero-filled clone).
void VectorU8FillAssign(std::uint8_t** v, std::uint64_t n, const std::uint8_t* val) {
    std::uint8_t* b = v[0];
    if (static_cast<std::uint64_t>(v[2] - b) < n) {
        std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(n));
        std::uint8_t* e = p + n;
        p = static_cast<std::uint8_t*>(memset(p, 0, n));
        std::uint8_t* old_eos = v[2];
        std::uint8_t* old = v[0];
        v[1] = e;
        v[0] = p;
        v[2] = e;
        if (old != nullptr) sub_140af1ff0(old, static_cast<std::uint64_t>(old_eos - old));
        return;
    }
    std::uint8_t* f = v[1];
    std::uint64_t sz = static_cast<std::uint64_t>(f - b);
    if (sz < n) {
        int c = 0;
        if (sz != 0) {
            memset(b, 0, sz);
            f = v[1];
            c = *val;
        }
        std::uint64_t rest = n - sz;
        std::uint8_t* r = static_cast<std::uint8_t*>(memset(f, c, rest));
        v[1] = r + rest;
        return;
    }
    std::uint8_t* e = b;
    if (n != 0) {
        memset(b, 0, n);
        f = v[1];
        e = b + n;
    }
    if (e != f) v[1] = e;
}

namespace {
struct PtrPair {
    void* first;
    void* second;
};

// _Rb_tree<uint64 key at node+0x20>::_M_get_insert_unique_pos.
inline PtrPair* GetInsertUniquePosU64(PtrPair* out, std::uint8_t* tree, std::uint64_t k) {
    std::uint8_t* x = F<std::uint8_t*>(tree, 0x10);
    std::uint8_t* y;
    std::uint8_t* j;
    std::uint64_t jk;
    if (x == nullptr) {
        y = tree + 0x8;
    } else {
        bool comp;
        for (;;) {
            jk = F<std::uint64_t>(x, 0x20);
            comp = k < jk;
            std::uint8_t* nx = comp ? F<std::uint8_t*>(x, 0x10) : F<std::uint8_t*>(x, 0x18);
            if (nx == nullptr) break;
            x = nx;
        }
        y = x;
        if (!comp) {
            j = x;
            goto done;
        }
    }
    if (y == F<std::uint8_t*>(tree, 0x18)) {
        out->second = y;
        out->first = nullptr;
        return out;
    }
    j = static_cast<std::uint8_t*>(sub_140aec1b0(y));
    jk = F<std::uint64_t>(j, 0x20);
done:
    if (jk < k) {
        out->second = y;
        out->first = nullptr;
    } else {
        out->second = nullptr;
        out->first = j;
    }
    return out;
}
}  // namespace

// 0x1403538a0 / 0x140353960: two identical instantiations.
PtrPair* RbGetInsertUniquePos_a(PtrPair* out, std::uint8_t* tree, std::uint64_t k) {
    return GetInsertUniquePosU64(out, tree, k);
}
PtrPair* RbGetInsertUniquePos_b(PtrPair* out, std::uint8_t* tree, std::uint64_t k) {
    return GetInsertUniquePosU64(out, tree, k);
}

// 0x140355170: release the entity references of two {ptr, x} vectors and two
// single pointers.
std::uint64_t ReleaseEntityRefs(std::uint8_t* self) {
    for (void** p = F<void**>(self, 0x48), **e = F<void**>(self, 0x50); e != p; p += 2)
        sub_1400f9500(*p);
    sub_1400f9500(F<void*>(self, 0x60));
    for (void** p = F<void**>(self, 0x30), **e = F<void**>(self, 0x38); e != p; p += 2)
        sub_1400f9500(*p);
    return sub_1400f9500(F<void*>(self, 0x68));
}

// 0x1403551f0: NativeLegalMenu: set the "Scroll" child's scroll position
// (clamped to [0, 1]).
void LegalMenuSetScroll(std::uint8_t* self, float v) {
    if (F<void*>(self, 0x60) == nullptr) return;
    void* scroll;
    {
        RawString s;
        StrLiteral(&s, "Scroll", 6);
        StrGuard g{&s};
        scroll = sub_1405e98f0(F<void*>(self, 0x70), &s);
    }
    float one = GB_G(float, 0x140c2dbd8);  // 1.0
    F<std::uint64_t>(scroll, 0xe8) = 0;
    F<std::uint8_t>(scroll, 0x150) = 1;
    float c = one;
    if (one > v) c = (v > 0.0f) ? v : 0.0f;  // maxss(v, 0)
    alignas(8) float vec[2];
    F<std::uint32_t>(vec, 0) = 0;
    vec[1] = c;
    sub_1405f5300(F<void*>(self, 0x70), vec);
}

// 0x1403552e0: NativeLegalMenu: scroll so that the named child is centered.
void LegalMenuScrollTo(std::uint8_t** self, const char* name) {
    void* parent = F<void*>(*self, 0x78);
    void* child;
    {
        RawString s;
        std::uint64_t len = strlen(name);
        s.p = s.buf;
        if (len > 15) {
            std::uint64_t n = len;
            s.p = sub_140ad2550(&s, &n, 0);
            s.cap = n;
            memcpy(s.p, name, len);
            s.p[n] = 0;
            s.n = n;
        } else if (len == 1) {
            s.buf[1] = 0;
            s.n = 1;
            s.buf[0] = name[0];
        } else if (len == 0) {
            s.buf[0] = 0;
            s.n = 0;
        } else {
            memcpy(s.p, name, len);
            s.p[len] = 0;
            s.n = len;
        }
        StrGuard g{&s};
        child = sub_1405e9310(parent, &s);
    }
    float h;
    {
        RawString s1;
        StrLiteral(&s1, "Scroll", 6);
        StrGuard g1{&s1};
        std::uint8_t* scroll = static_cast<std::uint8_t*>(sub_1405e98f0(F<void*>(*self, 0x70), &s1));
        RawString s2;
        StrLiteral(&s2, "boundsRect", 10);
        StrGuard g2{&s2};
        std::uint8_t* var = static_cast<std::uint8_t*>(sub_1405cfad0(scroll + 0x40, &s2));
        if (F<std::uint32_t>(var, 0) != 0) {
            h = F<float>(var, 0x14);
        } else {
            void* sig = F<void*>(var, 0x40);
            F<std::uint32_t>(var, 0) = 8;
            std::memset(var + 0x10, 0, 16);
            if (sig != nullptr) {
                sub_140088ca0(F<void*>(sig, 0x8), var);
                h = F<float>(var, 0x14);
            } else {
                h = 0.0f;
            }
        }
    }
    std::uint8_t* menu = *self;
    float k = GB_G(float, 0x140c2dcf0);  // 0.5
    float a[2];
    sub_1405fa930(a, F<void*>(menu, 0x70));
    float t = k * a[1];
    float b[2];
    sub_1405faaa0(b, child);
    t = t - b[1];
    float c[2];
    sub_1405fa930(c, child);
    float u = k * c[1];
    t = t - u;
    t = t / h;
    LegalMenuSetScroll(menu, t);
}

// 0x1403560a0: boost::function manager for
// NativeRulesNotice::Begin(Entity*)::{lambda(Entity*)#1} (holds a shared_ptr).
void Mgr_RulesNoticeBeginLambda(void* in, void* out, std::uint32_t op) {
    const void* ti = GB_GP(char, 0x140c2d780);
    if (op != 4) {
        if (op <= 1) {
            std::memcpy(out, in, 16);
            std::uint8_t* cnt = F<std::uint8_t*>(in, 0x8);
            if (cnt != nullptr) {
                std::int32_t old = __atomic_fetch_add(&F<std::int32_t>(cnt, 0x8), 1, __ATOMIC_SEQ_CST);
                if (old == 0x7fffffff) __builtin_trap();
            }
            if (op != 1) return;
            void* c = F<void*>(in, 0x8);
            if (c == nullptr) return;
            sub_1400057b0(c);
            return;
        }
        if (op == 2) {
            void* c = F<void*>(out, 0x8);
            if (c == nullptr) return;
            sub_1400057b0(c);
            return;
        }
        if (op == 3) {
            std::uint8_t eq = sub_140a847f0(*static_cast<void**>(out), ti);
            *static_cast<void**>(out) = eq != 0 ? in : nullptr;
            return;
        }
    }
    *static_cast<const void**>(out) = ti;
    F<std::uint16_t>(out, 0x8) = 0;
}

// 0x140356180: !App->byte_1e4.
std::uint32_t AppNotFlag1e4() {
    std::uint8_t* app = GetAppInline();
    return static_cast<std::uint8_t>(F<std::uint8_t>(app, 0x1e4) ^ 1);
}

// 0x1403561f0: App dword +0x1d4 if *sel != 0 else +0x1cc.
std::uint32_t AppSelectDim(void* /*functor*/, const std::int32_t* sel) {
    std::uint8_t* app = *GB_G(std::uint8_t**, 0x140d04b70);
    std::int32_t s = *sel;
    if (app == nullptr) app = GetAppInline();
    if (s != 0) return F<std::uint32_t>(app, 0x1d4);
    return F<std::uint32_t>(app, 0x1cc);
}

// 0x140356280: NativeLegalMenu input forwarding (Variant key code).
void LegalMenuOnInput(std::uint8_t* self, std::uint8_t* v) {
    std::int32_t code;
    if (F<std::uint32_t>(v, 0) == 0) {
        std::uint8_t* sig = F<std::uint8_t*>(v, 0x40);
        F<std::uint32_t>(v, 0) = 1;
        F<std::uint32_t>(v, 0x10) = 0;
        if (sig == nullptr) {
            code = 0;
            goto check;
        }
        sub_140088ca0(F<void*>(sig, 0x8), v);
    }
    code = static_cast<std::int32_t>(F<float>(v, 0x10));
    if (code == 0x2e) return;
    if (code == 1) F<std::uint8_t>(self, 0xbc) = 0;
check:
    if (F<void*>(self, 0x60) == nullptr) return;
    if (F<std::uint8_t>(self, 0xb8) != 0) return;
    if (sub_1400eeb70() - F<std::uint32_t>(self, 0x9c) <= 0x1f3) return;
    void* target;
    if (code == 2) {
        if (F<std::uint8_t>(self, 0xbc) == 0) return;
        std::uint8_t* app = static_cast<std::uint8_t*>(sub_140008d50());
        if (F<std::uint8_t>(F<std::uint8_t*>(app, 0x9b8), 0x2) == 0) return;
        target = F<void*>(self, 0x68);
        if (target == nullptr) {
            target = F<void*>(self, 0x60);
        } else if (F<std::uint8_t>(self, 0xbb) != 0) {
            if (sub_1400eeb70() - F<std::uint32_t>(self, 0xa4) > 0x18f)
                target = F<void*>(self, 0x60);
            else
                target = F<void*>(self, 0x68);
        }
    } else {
        target = F<void*>(self, 0x68);
        if (code > 2 || target == nullptr) {
            target = F<void*>(self, 0x60);
        } else if (F<std::uint8_t>(self, 0xbb) != 0) {
            if (sub_1400eeb70() - F<std::uint32_t>(self, 0xa4) > 0x18f)
                target = F<void*>(self, 0x60);
            else
                target = F<void*>(self, 0x68);
        }
        if (code == 0) F<std::uint8_t>(self, 0xbc) = 1;
    }
    std::uint8_t alloc1, alloc2;
    RawString arg;
    sub_140075c40(&arg, GB_GP(const char, 0x140c2b6ca), &alloc1);  // "pos2d"
    StrGuard g1{&arg};
    RawString fn;
    sub_140075c40(&fn, GB_GP(const char, 0x140c2b6d0), &alloc2);  // "OnInput"
    StrGuard g2{&fn};
    sub_1405ec030(target, &fn, v, &arg);
}

}  // namespace gt::audio

GB_HOOK(0x140352640, gt::audio::CrossfadeInvokeStringPipe)
GB_HOOK(0x1403526d0, gt::audio::CrossfadeInvokeStructFwd)
GB_HOOK(0x140352710, gt::audio::CrossfadeInvokeForward)
GB_HOOK(0x140352740, gt::audio::InvokeFlagSetter)
GB_HOOK(0x140352760, gt::audio::RandomRange)
GB_HOOK(0x140352790, gt::audio::InvokeArgsBlock)
GB_HOOK(0x140352810, gt::audio::VariantSetFloatZero)
GB_HOOK(0x140352840, gt::audio::MapStringAt100)
GB_HOOK(0x140352980, gt::audio::AudioCallWithFlags)
GB_HOOK(0x140352af0, gt::audio::AudioStopMusic)
GB_HOOK(0x140352b80, gt::audio::AudioSetMusicVol)
GB_HOOK(0x140352ca0, gt::audio::CrossfadeReadMusicVol)
GB_HOOK(0x140352d90, gt::audio::CrossfadeHasBackgroundOwner)
GB_HOOK(0x140352e40, gt::audio::CrossfadeSetBackgroundVol)
GB_HOOK(0x140353100, gt::audio::CreateScaledTextChild)
GB_HOOK(0x140353330, gt::audio::ConnectOnButtonSelected)
GB_HOOK(0x140353700, gt::audio::Mgr_LegalMenuBind)
GB_HOOK(0x140353790, gt::audio::VectorU8FillAssign)
GB_HOOK(0x1403538a0, gt::audio::RbGetInsertUniquePos_a)
GB_HOOK(0x140353960, gt::audio::RbGetInsertUniquePos_b)
GB_HOOK(0x140355170, gt::audio::ReleaseEntityRefs)
GB_HOOK(0x1403551f0, gt::audio::LegalMenuSetScroll)
GB_HOOK(0x1403552e0, gt::audio::LegalMenuScrollTo)
GB_HOOK(0x1403560a0, gt::audio::Mgr_RulesNoticeBeginLambda)
GB_HOOK(0x140356180, gt::audio::AppNotFlag1e4)
GB_HOOK(0x1403561f0, gt::audio::AppSelectDim)
GB_HOOK(0x140356280, gt::audio::LegalMenuOnInput)
