// Batch gt-0042 (index 41): gt-app functions 0x1400aa4a0..0x1400ada2c,
// translated from the original disassembly (out/cache/text.dis) with the
// ida-full Hex-Rays output as a guide.
//
// Most functions are std::function managers / invokers of lambdas inside
// App::PunchWorld(CL_Vec2<float>, bool) (typeinfo names from RTTI), plus
// libstdc++ / boost container code instantiated by LTO:
//
//   0x1400aa4a0, 0x1400aa4e0  std::function _M_manager, functor stored locally (8 bytes)
//   0x1400aa520               invoker: forwards a captured CL_Vec2<float> to 0x140754e00
//   0x1400aa550               invoker: refreshes App+0x190 from the singleton 0x140008d50
//                             ("Native reply producer" GT_VERIFY_REPLY_WATCH log)
//   0x1400aa650               invoker: PunchWorld lambda(unsigned int)#3
//   0x1400aa7a0, 0x1400aa830, 0x1400aa8d0  std::function _M_manager, heap functor
//                             (lambda(unsigned)#3 32 B, lambda()#19 56 B, lambda()#21 32 B)
//   0x1400aa960               invoker of lambda()#19 -> 0x1401f07e0
//   0x1400aa9d0               plays "audio/cant_place_tile.wav"
//   0x1400aaab0               "(Not allowed to use consumables here!)" talk bubble
//   0x1400aac10               devirtualised audio-object bool setter (+0x68), SDL lock
//   0x1400aaca0, 0x1400aad50  background-audio owner lookups (throw std::runtime_error)
//   0x1400aaf90, 0x1400ab140  boost::function<...>::swap (function_buffer 24 bytes)
//   0x1400ab650               destructor of an object with three std::string at +8/+0x28/+0x48
//   0x1400ab2f0 ... 0x1400ad880 (23x)  _Rb_tree::_M_erase, node size 0x38, trivially
//                             destructible value (the binary unrolls the recursion).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                        // operator new(size_t)
void* sub_140af2120(std::uint64_t size);                        // __cxa_allocate_exception
void sub_140af2410(void* ex);                                   // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140abd5c0(void* self, const char* what);               // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* self);                                 // std::runtime_error::~runtime_error
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                                  // string::_M_dispose
char* getenv(const char* name) noexcept;                        // import thunk 0x1409e1638
void SDL_LockAudioDevice(std::uint32_t dev);                    // import thunk 0x1409c39d8
void SDL_UnlockAudioDevice(std::uint32_t dev);                  // import thunk 0x1409c3968

std::uint64_t sub_140754e00(void* self, float x, float y, void* out);
void* sub_140008d50();                                          // singleton getter (0x115f0 bytes)
std::uint64_t sub_140305160(const char* fmt, ...);              // log
void* sub_140755220(void* result, void* p, std::uint32_t a, std::uint32_t b, std::uint32_t c);
void* sub_14073e980(void* result, void* src);
bool sub_1405bd990(void* self, void* p, void* vec, std::uint32_t flag);
std::uint64_t sub_1401f07e0(void* self, void* p, void* q, std::uint32_t a, std::uint32_t b,
                            std::uint32_t c, std::uint32_t d, void* e);
void* sub_14030d300();                                          // audio manager singleton
void* sub_14077db10(void* self, std::uint32_t tile, std::uint32_t x, std::uint32_t y, void* text,
                    std::uint32_t a6, std::uint32_t a7, std::uint32_t a8, std::uint32_t a9);
void sub_140628ce0(void* self);
}

namespace {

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

struct StrDisposeGuard {  // landing pad: out-of-line _M_dispose
    Str* s;
    ~StrDisposeGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

inline void StrDestroyInline(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140abd5c0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

using FnManager = std::uint64_t (*)(void* dest, void* src, std::int32_t op);

struct StdFunction {  // std::function<...>: _Any_data + manager + invoker
    std::uint8_t data[16];
    FnManager manager;
    void* invoker;
};
static_assert(sizeof(StdFunction) == 0x20);

struct StdFunctionGuard {  // ~std::function
    StdFunction* f;
    ~StdFunctionGuard() {
        if (f->manager != nullptr) f->manager(f, f, 3);
    }
};

// std::function _M_manager for a locally stored 8-byte functor.
inline std::uint64_t LocalManager8(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// std::function _M_manager for a heap-stored functor of N bytes.
template <std::uint64_t N>
inline std::uint64_t HeapManager(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        void* from = *src;
        void* p = sub_140af2030(N);
        std::memcpy(p, from, N);
        *dest = p;
    } else if (op == 3) {
        if (*dest != nullptr) sub_140af1ff0(*dest, N);
    }
    return 0;
}

// Result object of 0x140755220 (0x68-byte stack slot); only the fields used here.
struct alignas(16) Result755220 {
    std::uint8_t unknown_00[0x38];
    std::uint8_t* kind_ptr;     // +0x38
    std::uint8_t* vec_begin;    // +0x40
    std::uint8_t* vec_end;      // +0x48
    std::uint8_t* vec_cap;      // +0x50
    std::uint8_t unknown_58[0x10];
};
static_assert(offsetof(Result755220, kind_ptr) == 0x38);
static_assert(offsetof(Result755220, vec_begin) == 0x40);
static_assert(offsetof(Result755220, vec_cap) == 0x50);

struct Vec {
    std::uint8_t* begin;
    std::uint8_t* end;
    std::uint8_t* cap;
};

struct ResultVecGuard {
    Result755220* r;
    ~ResultVecGuard() {
        if (r->vec_begin != nullptr)
            sub_140af1ff0(r->vec_begin, static_cast<std::uint64_t>(r->vec_cap - r->vec_begin));
    }
};

struct VecGuard {
    std::uint8_t* b;
    std::uint8_t* c;
    ~VecGuard() {
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(c - b));
    }
};

// boost::function<...> (vtable pointer with bit 0 = trivially copyable, 24-byte buffer).
struct BoostFunctionBuffer {
    std::uint8_t data[24];
};
struct BoostFunction {
    std::uintptr_t vtable;          // +0x00
    BoostFunctionBuffer functor;    // +0x08
};
static_assert(offsetof(BoostFunction, functor) == 0x08);
static_assert(sizeof(BoostFunction) == 0x20);

using BoostManager = void (*)(const BoostFunctionBuffer* in, BoostFunctionBuffer* out, std::int32_t op);

inline void BoostClear(BoostFunction* f) {
    if (f->vtable != 0) {
        if ((f->vtable & 1) == 0) {
            BoostManager m = *reinterpret_cast<BoostManager*>(f->vtable & ~static_cast<std::uintptr_t>(1));
            if (m != nullptr) m(&f->functor, &f->functor, 2);  // destroy_functor_tag
        }
        f->vtable = 0;
    }
}

struct BoostFunctionGuard {  // ~function()
    BoostFunction* f;
    ~BoostFunctionGuard() { BoostClear(f); }
};

inline void BoostMoveAssign(BoostFunction* self, BoostFunction* f) {
    if (f == self) return;
    try {
        if (f->vtable != 0) {
            self->vtable = f->vtable;
            if ((self->vtable & 1) != 0) {
                std::memcpy(self->functor.data, f->functor.data, sizeof(BoostFunctionBuffer));
            } else {
                BoostManager m = *reinterpret_cast<BoostManager*>(self->vtable & ~static_cast<std::uintptr_t>(1));
                m(&f->functor, &self->functor, 1);  // move_functor_tag
            }
            f->vtable = 0;
        } else {
            BoostClear(self);
        }
    } catch (...) {
        self->vtable = 0;
        throw;
    }
}

inline void BoostSwap(BoostFunction* self, BoostFunction* other) {
    if (other == self) return;
    BoostFunction tmp;
    tmp.vtable = 0;
    BoostFunctionGuard g{&tmp};
    BoostMoveAssign(&tmp, self);
    BoostMoveAssign(self, other);
    BoostMoveAssign(other, &tmp);
}

// _Rb_tree node with a trivially destructible value, 0x38 bytes.
struct RbNode56 {
    std::int32_t color;
    std::uint8_t unknown_04[4];
    RbNode56* parent;   // +0x08
    RbNode56* left;     // +0x10
    RbNode56* right;    // +0x18
    std::uint8_t value[0x18];
};
static_assert(offsetof(RbNode56, left) == 0x10);
static_assert(offsetof(RbNode56, right) == 0x18);
static_assert(sizeof(RbNode56) == 0x38);

void RbErase56(RbNode56* x) {
    while (x != nullptr) {
        RbErase56(x->right);
        RbNode56* y = x->left;
        sub_140af1ff0(x, 0x38);
        x = y;
    }
}

}  // namespace

namespace gt::world {

// --- std::function managers ------------------------------------------------------------

std::uint64_t FunctionManager_1400aa4a0(void** dest, void** src, std::int32_t op) {
    return LocalManager8(dest, src, op, GB_GP(void, 0x140bcd580));
}

std::uint64_t FunctionManager_1400aa4e0(void** dest, void** src, std::int32_t op) {
    return LocalManager8(dest, src, op, GB_GP(void, 0x140bcd570));
}

// typeinfo for App::PunchWorld(CL_Vec2<float>,bool)::{lambda(unsigned int)#3}
std::uint64_t PunchWorldLambdaU3Manager(void** dest, void** src, std::int32_t op) {
    return HeapManager<32>(dest, src, op, GB_GP(void, 0x140bcd630));
}

// typeinfo for App::PunchWorld(CL_Vec2<float>,bool)::{lambda()#19}
std::uint64_t PunchWorldLambda19Manager(void** dest, void** src, std::int32_t op) {
    return HeapManager<56>(dest, src, op, GB_GP(void, 0x140bcd600));
}

// typeinfo for App::PunchWorld(CL_Vec2<float>,bool)::{lambda()#21}
std::uint64_t PunchWorldLambda21Manager(void** dest, void** src, std::int32_t op) {
    return HeapManager<32>(dest, src, op, GB_GP(void, 0x140bcd5e0));
}

// --- invokers --------------------------------------------------------------------------

struct Vec2f {
    float x;
    float y;
};

// closure: { self, const CL_Vec2<float>* }
std::uint64_t Invoke_1400aa520(void** closure) {
    std::uint8_t out[12];
    const Vec2f* v = static_cast<const Vec2f*>(closure[1]);
    return sub_140754e00(closure[0], v->x, v->y, out);
}

// closure: { App*, const std::uint32_t* item }
std::uint64_t Invoke_1400aa550(void** closure) {
    std::uint8_t* app = static_cast<std::uint8_t*>(closure[0]);
    std::uint32_t before = GB_FIELD(std::uint32_t, app, 0x190);
    {
        StdFunction fn;
        std::memset(fn.data, 0, sizeof(fn.data));
        fn.manager = GB_G(FnManager, 0x140bcd660);   // 0x140097ce0
        fn.invoker = GB_GP(void, 0x1400a0840);
        StdFunctionGuard g{&fn};
        if (before == 0) {
            std::uint8_t* s = static_cast<std::uint8_t*>(sub_140008d50());
            std::uint32_t v;
            if (GB_FIELD(std::uint8_t, s, 0x1e4) != 0)
                v = GB_FIELD(std::uint32_t, s, 0x1cc);
            else
                v = GB_FIELD(std::uint32_t, s, 0x1d4);
            GB_FIELD(std::uint32_t, app, 0x190) = v;
        }
    }
    char* env = getenv(GB_GP(const char, 0x140bcd020));  // "GT_VERIFY_REPLY_WATCH"
    if (env == nullptr) return 0;
    std::uint8_t* app2 = static_cast<std::uint8_t*>(closure[0]);
    std::uint32_t item = *static_cast<const std::uint32_t*>(closure[1]);
    return sub_140305160(GB_GP(const char, 0x140bcd038),  // "Native reply producer: item%u before%u after%u"
                         item, before, GB_FIELD(std::uint32_t, app2, 0x190));
}

// PunchWorld lambda(unsigned int)#3; closure: { App*, p, const uint32*, const uint32* }
void PunchWorldLambdaU3(void*** any, const std::uint32_t* arg) {
    void** cap = *any;
    std::uint8_t* app = static_cast<std::uint8_t*>(cap[0]);
    Result755220 r;
    sub_140755220(&r, cap[1], *static_cast<const std::uint32_t*>(cap[2]),
                  *static_cast<const std::uint32_t*>(cap[3]), *arg);
    ResultVecGuard gr{&r};
    if (GB_FIELD(std::uint8_t, app, 0x10ea6) != 0 && GB_FIELD(std::int32_t, app, 0xe628) == 6) {
        Vec v;
        sub_14073e980(&v, &r);
        bool ok;
        {
            VecGuard gv{v.begin, v.cap};
            ok = sub_1405bd990(app + 0xeb40, GB_FIELD(void*, app, 0xeb48), &v, 1);
        }
        if (ok && *r.kind_ptr == 3) ++GB_FIELD(std::int32_t, app, 0xe030);
    }
}

// PunchWorld lambda()#19 invoker; heap closure: { App*, ?, p, u32*, u32*, u32*, p }
std::uint64_t PunchWorldLambda19(void*** any) {
    void** cap = *any;
    std::uint8_t* app = static_cast<std::uint8_t*>(cap[0]);
    return sub_1401f07e0(app + 0x2220, cap[2], app + 0xeb80,
                         *static_cast<const std::uint32_t*>(cap[3]),
                         *static_cast<const std::uint32_t*>(cap[4]),
                         *static_cast<const std::uint32_t*>(cap[5]), 0, cap[6]);
}

void PlayCantPlaceTileSound() {
    void* audio = sub_14030d300();
    using PlayFn = void (*)(void*, Str*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    PlayFn play = GB_VCALL(void(void*, Str*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t), audio, 0x20);
    Str s;
    s.p = s.buf;
    std::uint64_t n = 25;
    s.p = sub_140ad2550(&s, &n, 0);
    s.cap = n;
    std::memcpy(s.p, "audio/cant_place_tile.wav", 25);
    s.p[n] = 0;
    s.len = n;
    {
        StrDisposeGuard g{&s};
        if (reinterpret_cast<void*>(play) != GB_GP(void, 0x1405c0240)) play(audio, &s, 0, 0, 1, 0);
        g.s = nullptr;
    }
    StrDestroyInline(&s);
}

// heap closure: { App*, tilemap*, const uint32* y, const uint32* x }
void ConsumableNotAllowedBubble(void*** any) {
    void** cap = *any;
    std::uint8_t* app = static_cast<std::uint8_t*>(cap[0]);
    Str s;
    s.p = s.buf;
    std::uint64_t n = 38;
    s.p = sub_140ad2550(&s, &n, 0);
    s.cap = n;
    std::memcpy(s.p, "(Not allowed to use consumables here!)", 38);
    s.p[n] = 0;
    s.len = n;
    {
        StrDisposeGuard g{&s};
        std::uint8_t* map = static_cast<std::uint8_t*>(cap[1]);
        std::uint32_t w = GB_FIELD(std::uint32_t, map, 0x38);
        if (w != 0) {
            std::uint32_t idx = w * *static_cast<const std::uint32_t*>(cap[2]) +
                                *static_cast<const std::uint32_t*>(cap[3]);
            std::uint64_t count =
                static_cast<std::uint64_t>(
                    static_cast<std::int64_t>(GB_FIELD(std::uint8_t*, map, 0x70) - GB_FIELD(std::uint8_t*, map, 0x68)) >> 3) *
                0xef7bdef7bdef7bdfull;
            if (static_cast<std::uint64_t>(idx) < count) {
                std::uint8_t* single = static_cast<std::uint8_t*>(sub_140008d50());
                std::uint32_t a8 = GB_FIELD(std::uint32_t, single, 0x1cc);
                std::uint32_t width = GB_FIELD(std::uint32_t, map, 0x38);
                std::uint32_t qx = idx % width;
                std::uint32_t qy = idx / width;
                sub_14077db10(app + 0x4040, static_cast<std::uint16_t>(idx), static_cast<std::uint8_t>(qx),
                              static_cast<std::uint8_t>(qy), &s, 0, 1, a8, 2);
            }
        }
        g.s = nullptr;
    }
    StrDestroyInline(&s);
}

// invoker (ignores the functor): (Obj*& obj, bool& v) -> obj->vslot_0xe8(v), devirtualised
void SetAudioFlag68(void* /*any*/, void** objref, const std::uint8_t* value) {
    std::uint32_t v = *value;
    std::uint8_t* obj = static_cast<std::uint8_t*>(*objref);
    using SetFn = void (*)(void*, std::uint32_t);
    SetFn fn = GB_VCALL(void(void*, std::uint32_t), obj, 0xe8);
    if (reinterpret_cast<void*>(fn) == GB_GP(void, 0x14030c4d0)) {
        if (GB_FIELD(std::uint32_t, obj, 0xb8) != 0) {
            SDL_LockAudioDevice(GB_FIELD(std::uint32_t, obj, 0xb8));
            std::uint32_t dev = GB_FIELD(std::uint32_t, obj, 0xb8);
            GB_FIELD(std::uint8_t, obj, 0x68) = static_cast<std::uint8_t>(v);
            if (dev != 0) SDL_UnlockAudioDevice(dev);
            return;
        }
    } else if (reinterpret_cast<void*>(fn) != GB_GP(void, 0x1400014d0)) {
        fn(obj, v);
        return;
    }
    GB_FIELD(std::uint8_t, obj, 0x68) = static_cast<std::uint8_t>(v);
}

void* BackgroundAudioOwnerCheck(void** closure) {
    std::uint8_t* app = static_cast<std::uint8_t*>(closure[0]);
    std::uint8_t* d = GB_FIELD(std::uint8_t*, app, 0x9a8);
    if (d != nullptr && GB_FIELD(void*, d, 0xb98) != nullptr) return app;
    if (GB_FIELD(void*, app, 0x998) != nullptr) return app;
    if (GB_FIELD(void*, app, 0x9a0) != nullptr) return app;
    std::uint8_t* w = GB_FIELD(std::uint8_t*, app, 0x10b8);
    if (w != nullptr && GB_FIELD(std::uint8_t, w, 0x18c) != 0)
        ThrowRuntimeError(GB_GP(const char, 0x140bcd068));  // "unrecovered weather background audio owner"
    return nullptr;
}

namespace {
inline void ResetBgAudio(std::uint8_t* o, std::uint32_t flag_off, std::uint32_t cnt_off, std::uint32_t sub_off) {
    if (GB_FIELD(std::uint8_t, o, flag_off) != 0) {
        GB_FIELD(std::uint32_t, o, cnt_off) = 0;
        sub_140628ce0(o + sub_off);
        GB_FIELD(std::uint8_t, o, flag_off) = 0;
    }
}
}  // namespace

void BackgroundAudioDisable(void** closure) {
    std::uint8_t* app = static_cast<std::uint8_t*>(closure[0]);
    std::uint8_t* d = GB_FIELD(std::uint8_t*, app, 0x9a8);
    std::uint8_t* c;
    if (d != nullptr && (c = GB_FIELD(std::uint8_t*, d, 0xb98)) != nullptr) {
        using VFn = void (*)(void*);
        VFn f = GB_VCALL(void(void*), c, 0x60);
        std::uint8_t* r8;
        if (reinterpret_cast<void*>(f) == GB_GP(void, 0x14080f380)) {
            r8 = GB_FIELD(std::uint8_t*, GB_FIELD(std::uint8_t*, c, 0x320), 0x8);
        } else if (reinterpret_cast<void*>(f) == GB_GP(void, 0x14080f2f0)) {
            r8 = GB_FIELD(std::uint8_t*, GB_FIELD(std::uint8_t*, c, 0x580), 0x8);
        } else if (reinterpret_cast<void*>(f) == GB_GP(void, 0x1408108f0)) {
            void* x = GB_FIELD(void*, c, 0x10);
            std::uint8_t* y = GB_FIELD(std::uint8_t*, c, 0x8);
            GB_VCALL(void(void*, std::uint32_t), x, 0x178)(x, GB_FIELD(std::uint32_t, y, 0x10));
            return;
        } else {
            f(c);
            return;
        }
        std::uint8_t* a = GB_FIELD(std::uint8_t*, r8, 0x28);
        if (GB_FIELD(void*, a, 0x150) != nullptr) {
            std::uint8_t b = 0;
            using BoolInvoker = void (*)(void*, std::uint8_t*);  // std::function<void(bool)> at a+0x140
            GB_FIELD(BoolInvoker, a, 0x158)(a + 0x140, &b);
        }
        std::uint8_t* q = GB_FIELD(std::uint8_t*, r8, 0x40);
        using SFn = void (*)(void*, std::uint32_t);
        SFn g = GB_VCALL(void(void*, std::uint32_t), q, 0x10);
        if (reinterpret_cast<void*>(g) != GB_GP(void, 0x14080f520)) {
            g(q, 0);
            return;
        }
        ResetBgAudio(q, 0xb4, 0xb0, 0x8);
        return;
    }
    std::uint8_t* e = GB_FIELD(std::uint8_t*, app, 0x998);
    if (e != nullptr) {
        ResetBgAudio(e, 0x24c, 0x248, 0x1a0);
        return;
    }
    std::uint8_t* e2 = GB_FIELD(std::uint8_t*, app, 0x9a0);
    if (e2 == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140bcd098));  // "background audio enable owner unavailable"
    ResetBgAudio(e2, 0x5fc, 0x5f8, 0x550);
}

// --- boost::function swap --------------------------------------------------------------

void BoostFunctionSwap_1400aaf90(BoostFunction* self, BoostFunction* other) { BoostSwap(self, other); }
void BoostFunctionSwap_1400ab140(BoostFunction* self, BoostFunction* other) { BoostSwap(self, other); }

// --- three-string object destructor ----------------------------------------------------

void ThreeStringDtor_1400ab650(std::uint8_t* self) {
    StrDestroyInline(reinterpret_cast<Str*>(self + 0x48));
    StrDestroyInline(reinterpret_cast<Str*>(self + 0x28));
    StrDestroyInline(reinterpret_cast<Str*>(self + 0x08));
}

// --- _Rb_tree::_M_erase instantiations (node 0x38) -------------------------------------

#define GB_RB_ERASE(VA) \
    void RbTreeErase56_##VA(void* x) { RbErase56(static_cast<RbNode56*>(x)); }
GB_RB_ERASE(1400ab2f0)
GB_RB_ERASE(1400ab4a0)
GB_RB_ERASE(1400ab6c0)
GB_RB_ERASE(1400ab870)
GB_RB_ERASE(1400aba20)
GB_RB_ERASE(1400abbd0)
GB_RB_ERASE(1400abd80)
GB_RB_ERASE(1400abf30)
GB_RB_ERASE(1400ac0e0)
GB_RB_ERASE(1400ac290)
GB_RB_ERASE(1400ac440)
GB_RB_ERASE(1400ac5f0)
GB_RB_ERASE(1400ac7a0)
GB_RB_ERASE(1400ac950)
GB_RB_ERASE(1400acb00)
GB_RB_ERASE(1400accb0)
GB_RB_ERASE(1400ace60)
GB_RB_ERASE(1400ad010)
GB_RB_ERASE(1400ad1c0)
GB_RB_ERASE(1400ad370)
GB_RB_ERASE(1400ad520)
GB_RB_ERASE(1400ad6d0)
GB_RB_ERASE(1400ad880)
#undef GB_RB_ERASE

}  // namespace gt::world

GB_HOOK(0x1400aa4a0, gt::world::FunctionManager_1400aa4a0)
GB_HOOK(0x1400aa4e0, gt::world::FunctionManager_1400aa4e0)
GB_HOOK(0x1400aa520, gt::world::Invoke_1400aa520)
GB_HOOK(0x1400aa550, gt::world::Invoke_1400aa550)
GB_HOOK(0x1400aa650, gt::world::PunchWorldLambdaU3)
GB_HOOK(0x1400aa7a0, gt::world::PunchWorldLambdaU3Manager)
GB_HOOK(0x1400aa830, gt::world::PunchWorldLambda19Manager)
GB_HOOK(0x1400aa8d0, gt::world::PunchWorldLambda21Manager)
GB_HOOK(0x1400aa960, gt::world::PunchWorldLambda19)
GB_HOOK(0x1400aa9d0, gt::world::PlayCantPlaceTileSound)
GB_HOOK(0x1400aaab0, gt::world::ConsumableNotAllowedBubble)
GB_HOOK(0x1400aac10, gt::world::SetAudioFlag68)
GB_HOOK(0x1400aaca0, gt::world::BackgroundAudioOwnerCheck)
GB_HOOK(0x1400aad50, gt::world::BackgroundAudioDisable)
GB_HOOK(0x1400aaf90, gt::world::BoostFunctionSwap_1400aaf90)
GB_HOOK(0x1400ab140, gt::world::BoostFunctionSwap_1400ab140)
GB_HOOK(0x1400ab650, gt::world::ThreeStringDtor_1400ab650)
GB_HOOK(0x1400ab2f0, gt::world::RbTreeErase56_1400ab2f0)
GB_HOOK(0x1400ab4a0, gt::world::RbTreeErase56_1400ab4a0)
GB_HOOK(0x1400ab6c0, gt::world::RbTreeErase56_1400ab6c0)
GB_HOOK(0x1400ab870, gt::world::RbTreeErase56_1400ab870)
GB_HOOK(0x1400aba20, gt::world::RbTreeErase56_1400aba20)
GB_HOOK(0x1400abbd0, gt::world::RbTreeErase56_1400abbd0)
GB_HOOK(0x1400abd80, gt::world::RbTreeErase56_1400abd80)
GB_HOOK(0x1400abf30, gt::world::RbTreeErase56_1400abf30)
GB_HOOK(0x1400ac0e0, gt::world::RbTreeErase56_1400ac0e0)
GB_HOOK(0x1400ac290, gt::world::RbTreeErase56_1400ac290)
GB_HOOK(0x1400ac440, gt::world::RbTreeErase56_1400ac440)
GB_HOOK(0x1400ac5f0, gt::world::RbTreeErase56_1400ac5f0)
GB_HOOK(0x1400ac7a0, gt::world::RbTreeErase56_1400ac7a0)
GB_HOOK(0x1400ac950, gt::world::RbTreeErase56_1400ac950)
GB_HOOK(0x1400acb00, gt::world::RbTreeErase56_1400acb00)
GB_HOOK(0x1400accb0, gt::world::RbTreeErase56_1400accb0)
GB_HOOK(0x1400ace60, gt::world::RbTreeErase56_1400ace60)
GB_HOOK(0x1400ad010, gt::world::RbTreeErase56_1400ad010)
GB_HOOK(0x1400ad1c0, gt::world::RbTreeErase56_1400ad1c0)
GB_HOOK(0x1400ad370, gt::world::RbTreeErase56_1400ad370)
GB_HOOK(0x1400ad520, gt::world::RbTreeErase56_1400ad520)
GB_HOOK(0x1400ad6d0, gt::world::RbTreeErase56_1400ad6d0)
GB_HOOK(0x1400ad880, gt::world::RbTreeErase56_1400ad880)
