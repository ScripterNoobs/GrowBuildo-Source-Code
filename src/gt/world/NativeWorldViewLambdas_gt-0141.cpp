// Batch gt-0141 (index 140): NativeWorldView / NativeWorldFish std::function
// support code at 0x1402541e0..0x140255e3d (text/chunks/14024e4c0.asm).
//
// * 0x1402541e0..0x140254790: small lambdas reading the lazily created
//   0x115f0-byte singleton behind the .refptr slot 0x140d04b70 (the same object
//   sub_140008d50 returns; constructor sub_1400111d0).  Its +0x1e4 byte selects
//   between the int fields +0x1cc and +0x1d4.  The original constructs the
//   singleton inline with a landing pad that does operator delete(p, 0x115f0)
//   and resumes - reproduced with an armed RAII guard.
// * 0x140254840: NativeWorldFish draw lambda; 0x140255390: NativeWorldFish
//   update lambda.  Both fill a std::map<key, unique_ptr<Obj(0xd0)>> at
//   owner+0x178 around the work and clear it again on exit; on unwind the
//   original calls sub_140b95420(owner) (the out-of-line copy of that clear).
//   The "provider" object's virtuals are devirtualized against the default
//   implementations which look up a std::function by name
//   (sub_1407c3660(table, name)) and invoke it.
// * 0x1402557c0..0x140255e00: _Function_handler _M_invoke / _M_manager
//   instances (typeinfo names from the image; see comments).
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                               // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                       // operator delete(void*, size_t)
void sub_1400111d0(void* self);                                        // singleton constructor (0x115f0 bytes)
char* sub_140008d50();                                                 // singleton getter (App)
char* sub_14030d300();                                                 // function-local static getter
std::uint32_t sub_1405c4590(std::uint32_t a, std::uint32_t b, float t);  // colour lerp
void sub_1407c30d0(void* tree, void* node);                            // _Rb_tree::_M_erase
void sub_1401d02e0(void* obj);                                         // default deleting dtor (0xd0 object)
void* sub_1407c3660(void* table, const char* name);                    // std::function lookup by name
[[noreturn]] void sub_140b99cb0();                                     // std::__throw_bad_function_call
void sub_140b95420(void* owner);                                       // clear owner map (+0x148/+0x170/+0x178)
void* sub_140af2120(std::uint64_t size);                               // __cxa_allocate_exception
void sub_140aa5ba0(void* self, const char* what);                      // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* self);                                        // std::logic_error::~logic_error
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140af2410(void* obj);                                         // __cxa_free_exception
void* sub_140793310(void* db, std::uint32_t id);                       // item database lookup
std::int32_t sub_14073eba0(void* item, std::int32_t field);
std::uint16_t sub_14073ead0(void* item, std::int32_t field);
std::int32_t sub_140781900(std::uint32_t id);
void sub_14083ec00(void* ctx);
void sub_14083d260(void* elem, void* provider, float dt);
// default implementations of the provider's virtuals (compared against the vtable)
void sub_1407c37f0();
void sub_1407c38c0();
void sub_1407c3820();
void sub_1407bdd40();
void sub_1407c3ae0();
void sub_1407bcee0();
void sub_1407c3790();
void sub_1407c37c0();
}

namespace gt::world {

namespace {

template <typename T>
inline T& F(void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(base) + off);
}

inline void* VSlot(void* obj, std::uintptr_t off) {
    return *reinterpret_cast<void**>(*reinterpret_cast<char**>(obj) + off);
}

template <typename Fn>
inline bool IsFn(void* slot, Fn* fn) {
    return slot == reinterpret_cast<void*>(fn);
}

// libstdc++ std::function layout: functor storage 16, manager +0x10, invoker +0x18
struct StdFunction {
    void* functor[2];
    void* manager;
    void* invoker;
};
static_assert(sizeof(StdFunction) == 0x20);

inline StdFunction* Lookup(void* provider, std::uintptr_t table_off, std::uint64_t name_va_rel) {
    return static_cast<StdFunction*>(sub_1407c3660(static_cast<char*>(provider) + table_off,
                                                   ::gb_image_base + name_va_rel));
}
#define GB_STR_REL(VA) (static_cast<std::uint64_t>(VA) - GB_IMAGE_BASE)

struct NewGuard {
    void* p;
    ~NewGuard() {
        if (p) sub_140af1ff0(p, 0x115f0);
    }
};

// refptr 0x140d04b70 -> singleton pointer (0x140dec030)
inline char** SingletonSlot() { return GB_G(char**, 0x140d04b70); }

inline char* LazySingleton() {
    char* s = *SingletonSlot();
    if (s == nullptr) {
        s = static_cast<char*>(sub_140af2030(0x115f0));
        {
            NewGuard g{s};
            sub_1400111d0(s);
            g.p = nullptr;
        }
        *SingletonSlot() = s;
    }
    return s;
}

inline std::int32_t Cvtt(float f) { return _mm_cvtt_ss2si(_mm_set_ss(f)); }

inline std::uint32_t FBits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}
inline float BitsF(std::uint32_t u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}
inline float FAbs(float f) { return BitsF(FBits(f) & 0x7fffffffu); }

// Inlined SSE2 floorf as emitted in the original.
inline float FloorInline(float x) {
    float ax = FAbs(x);
    if (8388608.0f > ax) {
        float t = static_cast<float>(Cvtt(x));
        float one = !(t <= x) ? 1.0f : 0.0f;  // cmpnless
        t = t - one;
        return BitsF(FBits(t) | (FBits(x) & 0x80000000u));
    }
    return x;
}

// rand48 step on the state behind refptr 0x140d04bc0
inline std::uint64_t Rand48Step() {
    std::uint64_t* st = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t v = (*st * 0x5deece66dull + 0xb) & 0xffffffffffffull;
    *st = v;
    return v >> 17;
}

// layout: owner +0x148 u64, +0x170 u64, +0x178 std::map (header +0x180, root
// +0x188, leftmost +0x190, rightmost +0x198, count +0x1a0); node 0x30 bytes:
// +0x10 left, +0x18 right, +0x28 owned object (virtual deleting dtor slot +8).
// Object 0xd0: vector +0x70/+0x80, strings +0x50/+0x30/+0x10 (SSO buf +0x10 after).
inline void EraseOwnedTree(char* owner) {
    void* node = F<void*>(owner, 0x188);
    while (node != nullptr) {
        void* cur = node;
        sub_1407c30d0(owner + 0x178, F<void*>(cur, 0x18));
        void* obj = F<void*>(cur, 0x28);
        node = F<void*>(cur, 0x10);
        if (obj != nullptr) {
            void* fn = VSlot(obj, 8);
            if (IsFn(fn, &sub_1401d02e0)) {
                char* o = static_cast<char*>(obj);
                char* v = F<char*>(o, 0x70);
                if (v != nullptr) sub_140af1ff0(v, static_cast<std::uint64_t>(F<char*>(o, 0x80) - v));
                if (F<char*>(o, 0x50) != o + 0x60) sub_140af1ff0(F<char*>(o, 0x50), F<std::uint64_t>(o, 0x60) + 1);
                if (F<char*>(o, 0x30) != o + 0x40) sub_140af1ff0(F<char*>(o, 0x30), F<std::uint64_t>(o, 0x40) + 1);
                if (F<char*>(o, 0x10) != o + 0x20) sub_140af1ff0(F<char*>(o, 0x10), F<std::uint64_t>(o, 0x20) + 1);
                sub_140af1ff0(o, 0xd0);
            } else {
                reinterpret_cast<void (*)(void*)>(fn)(obj);
            }
        }
        sub_140af1ff0(cur, 0x30);
    }
}

inline void ResetTreeHeader(char* owner) {
    F<void*>(owner, 0x188) = nullptr;
    F<void*>(owner, 0x190) = owner + 0x180;
    F<void*>(owner, 0x198) = owner + 0x180;
    F<std::uint64_t>(owner, 0x1a0) = 0;
}

// Landing pad of both NativeWorldFish lambdas: sub_140b95420(owner) on unwind.
struct OwnerClearGuard {
    char* owner;
    ~OwnerClearGuard() {
        if (owner) sub_140b95420(owner);
    }
};

struct ExceptionAllocGuard {
    void* obj;
    ~ExceptionAllocGuard() {
        if (obj) sub_140af2410(obj);
    }
};

[[noreturn]] __attribute__((noinline)) void ThrowLogicError(const char* what) {
    void* exc = sub_140af2120(16);
    {
        ExceptionAllocGuard g{exc};
        sub_140aa5ba0(exc, what);
        g.obj = nullptr;
    }
    // typeinfo for std::logic_error through .refptr 0x140d06a10
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), &sub_140aa5e20);
}

inline bool ManagerPtr(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) { *dest = ti; return false; }
    if (op == 1) { *dest = src; return false; }
    if (op == 2) { *dest = *src; }
    return false;
}
inline bool ManagerPair(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) { *dest = ti; return false; }
    if (op == 1) { *dest = src; return false; }
    if (op == 2) { std::memcpy(dest, src, 16); }
    return false;
}
inline bool ManagerEmpty(void** dest, void* src, std::int32_t op, void* ti) {
    if (op == 0) { *dest = ti; return false; }
    if (op == 1) { *dest = src; }
    return false;
}

}  // namespace

// ---------------------------------------------------------------------------
// Singleton lambdas
// ---------------------------------------------------------------------------

// 0x1402541e0: *(int*)*functor = S->+0x1cc; returns *functor.
void* sub_1402541e0(void* const* functor) {
    char* s = LazySingleton();
    void* out = *functor;
    *static_cast<std::int32_t*>(out) = F<std::int32_t>(s, 0x1cc);
    return out;
}

// 0x140254260 (and identical 0x1402542f0, 0x140254400, 0x140254490, 0x140254520):
// S->+0x1e4 ? App()->+0x1cc : App()->+0x1d4
std::uint32_t sub_140254260() {
    char* s = LazySingleton();
    if (F<std::uint8_t>(s, 0x1e4) != 0) return F<std::uint32_t>(sub_140008d50(), 0x1cc);
    return F<std::uint32_t>(sub_140008d50(), 0x1d4);
}
std::uint32_t sub_1402542f0() {
    char* s = LazySingleton();
    if (F<std::uint8_t>(s, 0x1e4) != 0) return F<std::uint32_t>(sub_140008d50(), 0x1cc);
    return F<std::uint32_t>(sub_140008d50(), 0x1d4);
}
std::uint32_t sub_140254400() {
    char* s = LazySingleton();
    if (F<std::uint8_t>(s, 0x1e4) != 0) return F<std::uint32_t>(sub_140008d50(), 0x1cc);
    return F<std::uint32_t>(sub_140008d50(), 0x1d4);
}
std::uint32_t sub_140254490() {
    char* s = LazySingleton();
    if (F<std::uint8_t>(s, 0x1e4) != 0) return F<std::uint32_t>(sub_140008d50(), 0x1cc);
    return F<std::uint32_t>(sub_140008d50(), 0x1d4);
}
std::uint32_t sub_140254520() {
    char* s = LazySingleton();
    if (F<std::uint8_t>(s, 0x1e4) != 0) return F<std::uint32_t>(sub_140008d50(), 0x1cc);
    return F<std::uint32_t>(sub_140008d50(), 0x1d4);
}

// 0x140254380 / 0x1402545b0: S->+0x1e4 ? S->+0x1cc : S->+0x1d4
std::uint32_t sub_140254380() {
    char* s = LazySingleton();
    if (F<std::uint8_t>(s, 0x1e4) != 0) return F<std::uint32_t>(s, 0x1cc);
    return F<std::uint32_t>(s, 0x1d4);
}
std::uint32_t sub_1402545b0() {
    char* s = LazySingleton();
    if (F<std::uint8_t>(s, 0x1e4) != 0) return F<std::uint32_t>(s, 0x1cc);
    return F<std::uint32_t>(s, 0x1d4);
}

// 0x140254630: ensure the singleton exists; rax = address of the singleton slot.
char** sub_140254630() {
    if (*SingletonSlot() == nullptr) {
        char* s = static_cast<char*>(sub_140af2030(0x115f0));
        {
            NewGuard g{s};
            sub_1400111d0(s);
            g.p = nullptr;
        }
        *SingletonSlot() = s;
    }
    return SingletonSlot();
}

// 0x140254690: !S->+0x1e4
std::uint32_t sub_140254690() {
    char* s = LazySingleton();
    return static_cast<std::uint8_t>(F<std::uint8_t>(s, 0x1e4) ^ 1);
}

// 0x140254700: *arg ? S->+0x1d4 : S->+0x1cc
std::uint32_t sub_140254700(void* /*functor*/, const std::int32_t* arg) {
    std::int32_t v = *arg;
    char* s = LazySingleton();
    if (v != 0) return F<std::uint32_t>(s, 0x1d4);
    return F<std::uint32_t>(s, 0x1cc);
}

// 0x140254790: copies singleton/App settings into (*functor)->+0x1900 and
// returns that object + 0x140.
char* sub_140254790(void* const* functor) {
    char* dst = F<char*>(*functor, 0x1900);
    char* s = LazySingleton();
    F<std::int32_t>(dst, 0x1a8) = F<std::int32_t>(s, 0x1cc);
    F<std::uint8_t>(dst, 0x146) = F<std::uint8_t>(sub_140008d50(), 0xe570);
    F<std::int32_t>(dst, 0x138) = F<std::int32_t>(sub_140008d50(), 0xe598);
    F<std::uint8_t>(dst, 0x145) = F<std::uint8_t>(sub_14030d300(), 0x90);
    return dst + 0x140;
}

// ---------------------------------------------------------------------------
// NativeWorldFish
// ---------------------------------------------------------------------------
// layout: fish context +0x00 provider*, +0x08/+0x10 vector<FishEntry(0x38)>,
//         +0x2c u32 tick deadline
// layout: FishEntry +0x00 u64, +0x08 float x, +0x0c float y, +0x18 float scale,
//         +0x1c float rotation, +0x24 u8 active, +0x25 u8 glow, +0x28 int,
//         +0x2c u32 item id
// layout: provider vtable +0x20 Rand, +0x28 GetTick, +0x30 GetApp()+0x180,
//         +0x38 GetApp()+0xa20, +0x50 item info, +0x58 GetTileSheetManager,
//         +0x60 SetBlendingMode, +0x68 GetCamera, +0x70 Draw, +0x78 SinPulseByMS;
//         std::function tables +0x08, +0x28, +0x48, +0x68, +0x88, +0xa8, +0xe8,
//         std::function<int()> +0x128, item database +0x170

struct FishItemInfo {  // returned by provider slot +0x50 through a hidden pointer
    std::uint8_t found;
    std::uint8_t pad_1[3];
    std::int32_t kind;
    std::uint16_t frames;  // low byte: frame x, high byte: frame y
    std::uint8_t pad_a[2];
};
static_assert(sizeof(FishItemInfo) == 12);

struct Vec2Bits {
    float x, y;
};

using DrawFn = void (*)(void* self, std::uint32_t surface, std::uint32_t frame_x, std::uint32_t frame_y,
                        std::uint64_t entry_q0, Vec2Bits scale, std::int32_t one, std::uint32_t color,
                        float rotation, std::uint64_t zero, std::int32_t flip, std::int32_t zero2);

namespace {

inline float FishSinPulse(void* prov, std::int32_t ms) {
    void* slot = VSlot(prov, 0x78);
    if (IsFn(slot, &sub_1407c3ae0)) {
        StdFunction* f = Lookup(prov, 0xe8, GB_STR_REL(0x140bf87b8));  // "SinPulseByMS"
        std::int32_t arg = ms;
        if (f->manager == nullptr) sub_140b99cb0();
        return reinterpret_cast<float (*)(void*, std::int32_t*)>(f->invoker)(f, &arg);
    }
    return reinterpret_cast<float (*)(void*, std::int32_t)>(slot)(prov, ms);
}

inline void FishSetBlend(void* prov, std::uint32_t surface, std::int32_t mode) {
    void* slot = VSlot(prov, 0x60);
    if (slot == GB_G(void*, 0x140d05000)) {  // .refptr to sub_1407c3870
        StdFunction* f = Lookup(prov, 0x88, GB_STR_REL(0x140bf87c5));  // "SurfaceAnim::SetBlendingMode"
        std::uint32_t a = surface;
        std::int32_t b = mode;
        if (f->manager == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*, std::uint32_t*, std::int32_t*)>(f->invoker)(f, &a, &b);
        return;
    }
    reinterpret_cast<void (*)(void*, std::uint32_t, std::int32_t)>(slot)(prov, surface, mode);
}

// 30 - |v| clamped at 0 (NaN kept), + add; NaN -> 0 else trunc * 100
inline std::int32_t FishPulsePeriod(float v, float add) {
    float t1 = 30.0f - FAbs(v);
    float m = !(t1 < 0.0f) ? t1 : 0.0f;
    float t = m + add;
    if (t != t) return 0;
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(Cvtt(t)) * 100u);
}

}  // namespace

// 0x140254840: NativeWorldFish draw lambda.
// capture: +0 u64 -> owner+0x148, +8 u64 -> owner+0x170
// args:    +0 owner, +8 fish context
void* NativeWorldFish_Draw(const std::uint64_t* cap, void* const* args) {
    char* owner = static_cast<char*>(args[0]);
    F<std::uint64_t>(owner, 0x170) = cap[1];
    F<std::uint64_t>(owner, 0x148) = cap[0];
    EraseOwnedTree(owner);
    char* ctx = static_cast<char*>(args[1]);
    ResetTreeHeader(owner);

    {
        OwnerClearGuard guard{owner};

        void* prov0 = F<void*>(ctx, 0);
        float zoom;
        void* s38 = VSlot(prov0, 0x38);
        if (IsFn(s38, &sub_1407c37f0)) {
            StdFunction* f = Lookup(prov0, 0x48, GB_STR_REL(0x140bf873e));  // "GetApp()+0xa20"
            if (f->manager == nullptr) sub_140b99cb0();
            zoom = reinterpret_cast<float (*)(void*)>(f->invoker)(f);
        } else {
            zoom = reinterpret_cast<float (*)(void*)>(s38)(prov0);
        }
        float v = zoom * 100.0f;
        if (!(v != v)) {
            std::int64_t bytes = F<std::int64_t>(ctx, 0x10) - F<std::int64_t>(ctx, 8);
            std::uint32_t count =
                static_cast<std::uint32_t>(static_cast<std::uint64_t>(bytes >> 3) * 0x6db6db6db6db6db7ull);
            std::int32_t n = static_cast<std::int32_t>(count);
            bool skip = false;
            if (!(v >= 2147483648.0f)) {
                if (-2147483648.0f >= v) {
                    skip = true;
                } else {
                    n = Cvtt(v);
                    if (n > static_cast<std::int32_t>(count)) n = static_cast<std::int32_t>(count);
                }
            }
            if (!skip && n > 0) {
                std::uint64_t end = static_cast<std::uint64_t>(static_cast<std::uint32_t>(n)) * 0x38;
                for (std::uint64_t off = 0; off != end; off += 0x38) {
                    char* e = F<char*>(ctx, 8) + off;
                    if (F<std::uint8_t>(e, 0x24) == 0) continue;
                    void* prov = F<void*>(ctx, 0);

                    // GetCamera
                    void* s68 = VSlot(prov, 0x68);
                    if (IsFn(s68, &sub_1407c38c0)) {
                        StdFunction* f = Lookup(prov, 0xa8, GB_STR_REL(0x140bf874d));  // "GetCamera"
                        if (f->manager == nullptr) sub_140b99cb0();
                        void* cam = reinterpret_cast<void* (*)(void*)>(f->invoker)(f);
                        if (cam == nullptr)
                            ThrowLogicError(GB_GP(const char, 0x140bf8758));  // "NativeWorldFish: camera unavailable"
                    } else {
                        reinterpret_cast<void* (*)(void*, std::uint64_t)>(s68)(prov, F<std::uint64_t>(e, 0));
                    }

                    // GetTileSheetManager -> surface id
                    std::uint32_t item_id = F<std::uint32_t>(e, 0x2c);
                    std::uint32_t surface;
                    void* s58 = VSlot(prov, 0x58);
                    if (IsFn(s58, &sub_1407c3820)) {
                        StdFunction* f = Lookup(prov, 0x68, GB_STR_REL(0x140bf877c));  // "GetTileSheetManager"
                        std::uint16_t id16 = static_cast<std::uint16_t>(item_id);
                        std::uint8_t flag = 0;
                        if (f->manager == nullptr) sub_140b99cb0();
                        surface = reinterpret_cast<std::uint32_t (*)(void*, std::uint16_t*, std::uint8_t*)>(
                            f->invoker)(f, &id16, &flag);
                    } else {
                        surface = reinterpret_cast<std::uint32_t (*)(void*, std::uint32_t, std::int32_t)>(s58)(
                            prov, static_cast<std::uint16_t>(item_id), 0);
                    }

                    // item info
                    FishItemInfo info;
                    std::uint32_t id2 = F<std::uint32_t>(e, 0x2c);
                    void* s50 = VSlot(prov, 0x50);
                    if (IsFn(s50, &sub_1407bdd40)) {
                        void* db = F<void*>(prov, 0x170);
                        if (db == nullptr)
                            ThrowLogicError(GB_GP(const char, 0x140bf8790));  // "NativeWorldFish: no item database bound"
                        void* item = sub_140793310(db, id2);
                        if (item == nullptr) continue;
                        info.kind = sub_14073eba0(item, 0x1c);
                        info.frames = sub_14073ead0(item, 0x24);
                        if (surface == 0) continue;
                    } else {
                        reinterpret_cast<void (*)(FishItemInfo*, void*, std::uint32_t)>(s50)(&info, prov, id2);
                        if (surface == 0) continue;
                        if (info.found == 0) continue;
                    }

                    // pulses
                    float p1 = FishSinPulse(prov, FishPulsePeriod(F<float>(e, 0x08), 10.0f));
                    float p2 = FishSinPulse(prov, FishPulsePeriod(F<float>(e, 0x0c), 5.0f));

                    std::uint32_t flag = 0;
                    if (info.kind == 0x20) {
                        float t = 160.0f - FAbs(F<float>(e, 0x08));
                        std::int32_t ms;
                        if (t != t || -2147483648.0f >= t) {
                            ms = 20;
                        } else {
                            ms = static_cast<std::int32_t>(static_cast<std::uint32_t>(Cvtt(t)) * 3u);
                            if (ms > 400) ms = 400;
                            if (ms < 20) ms = 20;
                        }
                        float r = FishSinPulse(prov, ms);
                        flag = (r > 0.0f) ? 1u : 0u;
                    }

                    float scale = F<float>(e, 0x18);
                    p2 = p2 * 0.03f;
                    p1 = p1 * 0.03f;
                    p2 = p2 + 1.0f;
                    p1 = p1 + 1.0f;
                    p2 = p2 * scale;
                    p1 = p1 * scale;
                    std::int32_t lim = sub_140781900(F<std::uint32_t>(e, 0x2c));
                    std::uint16_t frames = info.frames;
                    std::uint32_t frame_x = static_cast<std::uint32_t>(frames & 0xff) + flag;
                    std::uint32_t frame_y = static_cast<std::uint32_t>(frames >> 8);
                    Vec2Bits sc{p1, p2};

                    if (!(lim > F<std::int32_t>(e, 0x28)) && F<std::uint8_t>(e, 0x25) != 0) {
                        FishSetBlend(prov, surface, 1);

                        std::int32_t rnd;
                        void* s20 = VSlot(prov, 0x20);
                        if (IsFn(s20, &sub_1407bcee0)) {
                            if (F<void*>(prov, 0x138) == nullptr) {
                                rnd = static_cast<std::int32_t>(Rand48Step());
                            } else {
                                rnd = reinterpret_cast<std::int32_t (*)(void*)>(F<void*>(prov, 0x140))(
                                    static_cast<char*>(prov) + 0x128);
                            }
                        } else {
                            rnd = reinterpret_cast<std::int32_t (*)(void*)>(s20)(prov);
                        }

                        float x = F<float>(e, 0x08);
                        float k = static_cast<float>(rnd);
                        k = k * 4.6566128730773926e-10f;
                        k = k * 0.1f;
                        k = k + 0.0f;
                        k = k + 1.0f;
                        Vec2Bits big{k * p1, k * p2};
                        float rot = F<float>(e, 0x1c);
                        rot = (x < 0.0f) ? -rot : rot;
                        std::int32_t flip = (0.0f > x) ? 1 : 0;
                        reinterpret_cast<DrawFn>(VSlot(prov, 0x70))(prov, surface, frame_x, frame_y,
                                                                     F<std::uint64_t>(e, 0), big, 1, 0xffff80u,
                                                                     rot, 0, flip, 0);
                        FishSetBlend(prov, surface, 2);
                    }

                    float x = F<float>(e, 0x08);
                    std::int32_t flip = (0.0f > x) ? 1 : 0;
                    float rot = F<float>(e, 0x1c);
                    rot = (x < 0.0f) ? -rot : rot;
                    reinterpret_cast<DrawFn>(VSlot(prov, 0x70))(prov, surface, frame_x, frame_y,
                                                                 F<std::uint64_t>(e, 0), sc, 1, 0xffffffffu, rot,
                                                                 0, flip, 0);
                }
            }
        }
        guard.owner = nullptr;
    }

    F<std::uint64_t>(owner, 0x148) = 0;
    F<std::uint64_t>(owner, 0x170) = 0;
    EraseOwnedTree(owner);
    ResetTreeHeader(owner);
    return owner + 0x180;
}

// 0x140255390: NativeWorldFish update lambda.
// capture: +0 u64 -> owner+0x148, +8 u64* -> *p -> owner+0x170
void NativeWorldFish_Update(const std::uint64_t* cap, void* const* args) {
    char* owner = static_cast<char*>(args[0]);
    F<std::uint64_t>(owner, 0x170) = *reinterpret_cast<const std::uint64_t*>(cap[1]);
    F<std::uint64_t>(owner, 0x148) = cap[0];
    EraseOwnedTree(owner);
    char* ctx = static_cast<char*>(args[1]);
    ResetTreeHeader(owner);

    {
        OwnerClearGuard guard{owner};

        if (F<std::uint32_t>(ctx, 0x2c) != 0) {
            void* prov = F<void*>(ctx, 0);
            std::uint32_t tick;
            void* s28 = VSlot(prov, 0x28);
            if (IsFn(s28, &sub_1407c3790)) {
                StdFunction* f = Lookup(prov, 0x08, GB_STR_REL(0x140bf87e2));  // "GetTick"
                if (f->manager == nullptr) sub_140b99cb0();
                tick = reinterpret_cast<std::uint32_t (*)(void*)>(f->invoker)(f);
            } else {
                tick = reinterpret_cast<std::uint32_t (*)(void*)>(s28)(prov);
            }
            if (tick >= F<std::uint32_t>(ctx, 0x2c)) {
                F<std::uint32_t>(ctx, 0x2c) = 0;
                sub_14083ec00(ctx);
            }
        }

        char* begin = F<char*>(ctx, 8);
        if (F<char*>(ctx, 0x10) != begin) {
            auto get_ms = [ctx]() -> std::int32_t {
                void* prov = F<void*>(ctx, 0);
                void* s30 = VSlot(prov, 0x30);
                if (IsFn(s30, &sub_1407c37c0)) {
                    StdFunction* f = Lookup(prov, 0x28, GB_STR_REL(0x140bf87ea));  // "GetApp()+0x180"
                    if (f->manager == nullptr) sub_140b99cb0();
                    return reinterpret_cast<std::int32_t (*)(void*)>(f->invoker)(f);
                }
                return reinterpret_cast<std::int32_t (*)(void*)>(s30)(prov);
            };
            std::int32_t ms = get_ms();
            if (F<std::uint8_t>(begin, 0x24) != 0)
                sub_14083d260(begin, F<void*>(ctx, 0), static_cast<float>(ms) / 1000.0f);
            begin = F<char*>(ctx, 8);
            std::int64_t bytes = F<char*>(ctx, 0x10) - begin;
            if (bytes > 0x38) {
                std::uint64_t i = 1;
                for (;;) {
                    ms = get_ms();
                    char* e = begin + i * 0x38;
                    if (F<std::uint8_t>(e, 0x24) != 0)
                        sub_14083d260(e, F<void*>(ctx, 0), static_cast<float>(ms) / 1000.0f);
                    begin = F<char*>(ctx, 8);
                    ++i;
                    std::uint64_t cnt = static_cast<std::uint64_t>((F<char*>(ctx, 0x10) - begin) >> 3) *
                                        0x6db6db6db6db6db7ull;
                    if (i >= cnt) break;
                }
            }
        }
        guard.owner = nullptr;
    }

    F<std::uint64_t>(owner, 0x148) = 0;
    F<std::uint64_t>(owner, 0x170) = 0;
    EraseOwnedTree(owner);
    ResetTreeHeader(owner);
}

// ---------------------------------------------------------------------------
// _Function_handler instances
// ---------------------------------------------------------------------------

// 0x1402557c0: _M_invoke wrapping the colour lerp sub_1405c4590(a, b, t).
std::uint32_t sub_1402557c0(void* /*functor*/, const std::uint32_t* a, const std::uint32_t* b, const float* t) {
    return sub_1405c4590(*a, *b, *t);
}

// 0x140255800: NativeWorldView::Surface(std::string const&,int,int)::{lambda(std::string const&)#1}
bool sub_140255800(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c014c0));
}

// 0x140255830: rand48 step, returns state >> 17.
std::uint64_t sub_140255830() { return Rand48Step(); }

// 0x140255860: NativeWorldView::UpdateLuaAvatarPresentation(gt::WorldState const&)::{lambda()#1}
bool sub_140255860(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c014b0));
}

// 0x140255890: NativeWorldView::VerifyLuaTilesNative()::{lambda(gt::UpdatePacket const&)#1}
bool sub_140255890(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c014a0));
}

// 0x1402558c0: lambda returning 10000.
std::int32_t sub_1402558c0() { return 10000; }

// 0x1402558d0: VerifyLuaTilesNative()::{lambda(float)#1}::operator()(float)::{lambda()#1}
bool sub_1402558d0(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c01490));
}

// 0x140255900: VerifyLuaTilesNative()::{lambda(float)#1}::operator()(float)::{lambda(gt::UpdatePacket const&)#1}
bool sub_140255900(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c01480));
}

// 0x140255940: NativeWorldView::MoveActor(...)::{lambda()#1}
bool sub_140255940(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c01470));
}

// 0x140255980: _M_invoke of a floor lambda (inlined floorf).
float sub_140255980(void* /*functor*/, const float* x) { return FloorInline(*x); }

// 0x1402559d0: NativeWorldView::MoveActor(...)::{lambda(float)#1}
bool sub_1402559d0(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c01460));
}

// 0x140255a00: _M_invoke: counts calls in **functor, then filters a record.
// layout: rec +0x00 ptr (+0xc8 int kind, +0x1a u8 flags), rec +0x0c u8
std::int32_t sub_140255a00(void* const* functor, void* /*arg1*/, void* const* rec) {
    std::int32_t* counter = static_cast<std::int32_t*>(*functor);
    char* p = static_cast<char*>(rec[0]);
    *counter += 1;
    std::int32_t kind = F<std::int32_t>(p, 0xc8);
    if (kind == 2 || kind == 7) return 0;
    if (kind != 5) return 1;
    std::uint8_t b = F<std::uint8_t>(const_cast<void**>(rec), 0x0c);
    if ((F<std::uint8_t>(p, 0x1a) & 0x20) != 0) return b != 0 ? 1 : 0;
    return b == 0 ? 1 : 0;
}

// 0x140255a60: manager, typeinfo 0x140c01440
bool sub_140255a60(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c01440));
}

// 0x140255aa0: manager, typeinfo 0x140c01430
bool sub_140255aa0(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c01430));
}

// 0x140255ae0: _M_invoke returning a 16-byte float rect through the hidden
// result pointer.  layout: obj +0x9b8 float[4], +0x9c8 u64, +0x9d0 float[2],
// +0x1a80 float, +0x1aa0/+0x1aa4 float; ints behind .refptr 0x140d099a0/0x140d099b0.
float* sub_140255ae0(float* out, void* const* functor) {
    char* d = static_cast<char*>(*functor);
    float x5 = F<float>(d, 0x1aa0);
    float x4 = F<float>(d, 0x1aa4);
    F<std::uint64_t>(d, 0x9c8) = 0;
    float a = F<float>(d, 0x1a80);
    std::int32_t iy = *GB_G(const std::int32_t*, 0x140d099b0);
    F<float>(d, 0x9b8) = x5;
    F<float>(d, 0x9bc) = x4;
    F<float>(d, 0x9c0) = a;
    F<float>(d, 0x9c4) = a;
    std::int32_t ix = *GB_G(const std::int32_t*, 0x140d099a0);
    float q0 = static_cast<float>(ix) / a;
    float q1 = static_cast<float>(iy) / a;
    F<float>(d, 0x9d0) = q0;
    F<float>(d, 0x9d4) = q1;
    float r1 = q1 + x4;
    float r0 = q0 + x5;
    out[0] = x5;
    out[1] = x4;
    out[2] = r0;
    out[3] = r1;
    return out;
}

// 0x140255b80: NativeWorldView::UpdateRemoteMotion(...)::{lambda()#1}
bool sub_140255b80(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c01410));
}

// 0x140255bc0: manager (empty lambda), typeinfo 0x140c01400
bool sub_140255bc0(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c01400));
}

// 0x140255bf0: manager (empty lambda), typeinfo 0x140c013f0
bool sub_140255bf0(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c013f0));
}

// 0x140255c20: _M_invoke: ++**functor, then inlined floorf(*x).
float sub_140255c20(void* const* functor, const float* x) {
    float v = *x;
    *static_cast<std::int32_t*>(*functor) += 1;
    return FloorInline(v);
}

// 0x140255c80: NativeWorldView::ProcessSpecialAvatarTiles(...)::{lambda(float)#1}
bool sub_140255c80(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c013c0));
}

// 0x140255cc0: NativeWorldView::ProcessSpecialAvatarTiles(...)::{lambda()#1} (16-byte functor)
bool sub_140255cc0(void** dest, void** src, std::int32_t op) {
    return ManagerPair(dest, src, op, GB_GP(void, 0x140c013b0));
}

// 0x140255d00: manager, typeinfo via .refptr 0x140d07210
bool sub_140255d00(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_G(void*, 0x140d07210));
}

// 0x140255d40: ProcessSpecialAvatarTiles(...)::{lambda(gt::NetAvatarConstructOwner&)#1}
bool sub_140255d40(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140c013a0));
}

// 0x140255d80: manager, typeinfo via .refptr 0x140d07d10
bool sub_140255d80(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_G(void*, 0x140d07d10));
}

// 0x140255dc0: manager (16-byte functor), typeinfo via .refptr 0x140d07ce0
bool sub_140255dc0(void** dest, void** src, std::int32_t op) {
    return ManagerPair(dest, src, op, GB_G(void*, 0x140d07ce0));
}

// 0x140255e00: manager (16-byte functor), typeinfo via .refptr 0x140d07cf0
bool sub_140255e00(void** dest, void** src, std::int32_t op) {
    return ManagerPair(dest, src, op, GB_G(void*, 0x140d07cf0));
}

}  // namespace gt::world

GB_HOOK(0x1402541e0, gt::world::sub_1402541e0)
GB_HOOK(0x140254260, gt::world::sub_140254260)
GB_HOOK(0x1402542f0, gt::world::sub_1402542f0)
GB_HOOK(0x140254380, gt::world::sub_140254380)
GB_HOOK(0x140254400, gt::world::sub_140254400)
GB_HOOK(0x140254490, gt::world::sub_140254490)
GB_HOOK(0x140254520, gt::world::sub_140254520)
GB_HOOK(0x1402545b0, gt::world::sub_1402545b0)
GB_HOOK(0x140254630, gt::world::sub_140254630)
GB_HOOK(0x140254690, gt::world::sub_140254690)
GB_HOOK(0x140254700, gt::world::sub_140254700)
GB_HOOK(0x140254790, gt::world::sub_140254790)
GB_HOOK(0x140254840, gt::world::NativeWorldFish_Draw)
GB_HOOK(0x140255390, gt::world::NativeWorldFish_Update)
GB_HOOK(0x1402557c0, gt::world::sub_1402557c0)
GB_HOOK(0x140255800, gt::world::sub_140255800)
GB_HOOK(0x140255830, gt::world::sub_140255830)
GB_HOOK(0x140255860, gt::world::sub_140255860)
GB_HOOK(0x140255890, gt::world::sub_140255890)
GB_HOOK(0x1402558c0, gt::world::sub_1402558c0)
GB_HOOK(0x1402558d0, gt::world::sub_1402558d0)
GB_HOOK(0x140255900, gt::world::sub_140255900)
GB_HOOK(0x140255940, gt::world::sub_140255940)
GB_HOOK(0x140255980, gt::world::sub_140255980)
GB_HOOK(0x1402559d0, gt::world::sub_1402559d0)
GB_HOOK(0x140255a00, gt::world::sub_140255a00)
GB_HOOK(0x140255a60, gt::world::sub_140255a60)
GB_HOOK(0x140255aa0, gt::world::sub_140255aa0)
GB_HOOK(0x140255ae0, gt::world::sub_140255ae0)
GB_HOOK(0x140255b80, gt::world::sub_140255b80)
GB_HOOK(0x140255bc0, gt::world::sub_140255bc0)
GB_HOOK(0x140255bf0, gt::world::sub_140255bf0)
GB_HOOK(0x140255c20, gt::world::sub_140255c20)
GB_HOOK(0x140255c80, gt::world::sub_140255c80)
GB_HOOK(0x140255cc0, gt::world::sub_140255cc0)
GB_HOOK(0x140255d00, gt::world::sub_140255d00)
GB_HOOK(0x140255d40, gt::world::sub_140255d40)
GB_HOOK(0x140255d80, gt::world::sub_140255d80)
GB_HOOK(0x140255dc0, gt::world::sub_140255dc0)
GB_HOOK(0x140255e00, gt::world::sub_140255e00)
