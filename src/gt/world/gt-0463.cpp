// Batch gt-0463 (index 462): 0x1407a3110 .. 0x1407a7250.
//
// Render-object update / destruction helpers of the world renderer, the
// particle-emission accessors (std::function owners that throw
// std::invalid_argument-like exceptions via 0x140ac6080 when unbound),
// camera sprite submission and a few red-black tree helpers.
//
// Exceptions: every "owner unavailable" path is
//   e = __cxa_allocate_exception(16); ctor 0x140ac6080(e, msg);
//   __cxa_throw(e, *(void**)0x140d06aa0, 0x140ac61e0)
// with __cxa_free_exception(e) if the constructor throws.  The message
// pointers are the original literals.
//
// std::function layout (GCC): _Any_data +0x00, _M_manager +0x10,
// _M_invoker +0x18 (invoked with the std::function itself as first arg).
// std::map node: color +0x00, parent +0x08, left +0x10, right +0x18,
// key +0x20, value +0x28; header node is embedded in the owner.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_462_types.hpp"

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void sub_140af1fd0(void* p);                                     // operator delete(void*)
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
[[noreturn]] void sub_140b99cb0();                               // std::__throw_bad_function_call
void sub_140ac6080(void* e, const char* what);                   // exception ctor (const char*)
void sub_140ac61e0(void* e);                                     // its destructor
void sub_140acf650(void* str);                                   // std::string::_M_dispose
void** sub_1409d19a0(void* control);                             // __emutls_get_address
void sub_140aecde0(bool insert_left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
double gb462_sin(double x) __asm__("sin");                       // import thunk 0x1409e1568
float gb462_sinf(float x) __asm__("sinf");                       // import thunk 0x1409e1570
float gb462_cosf(float x) __asm__("cosf");                       // import thunk 0x1409e14f0
// game code
std::uint32_t sub_14073e870(const void* p);                      // returns *(u32*)p
void sub_14079ce00(void* p, std::uint32_t id, std::uint32_t bits);
void sub_14079d290(void* self, void* dst);
void sub_14079d940(void* self, void* owner);
void sub_140361330(void* dst, void* src);
void sub_14037ac80(void* out_pair, void* tree, void* hint, std::uint64_t key);  // _M_get_insert_hint_unique_pos
void sub_14009e270(void* node);                                  // subtree erase (0x28-byte nodes)
void sub_140244d90(void* node);                                  // subtree erase (0x30-byte nodes)
void sub_1407926c0(void* out_str, void* key, void* params);
void sub_140787fe0(float h, float s, float v, std::int32_t* o1, std::int32_t* o2, std::int32_t* o3);
std::uint32_t sub_1407b2550(void* fn);                           // std::function invoker (address only)
// this batch (called through the original entries)
void* sub_1407a3390(void* self, void* owner);
bool sub_1407a3450(void* fn);
void* sub_1407a34c0(void* fn);
void sub_1407a4460(void* self, void* owner);
void sub_1407a45a0(void* self, void* owner, std::uint8_t flag);
void sub_1407a48d0(void* self, void* owner, std::uint16_t sheet, std::int32_t size, std::uint8_t app_check,
                   std::uint8_t update_flags);
std::uint32_t sub_1407a4ad0(void* owner);
float sub_1407a5010(std::uint32_t divisor, void* fn);
void sub_1407a5100(void* self, void* owner);
void sub_1407a5db0(void* ctx, std::uint32_t id);
}

namespace gt::world {

namespace {

using gt::enet::RawStdFunction;
using gt::enet::RawString;
using gt::enet::StdFunctionManager;

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

inline float BitsToF(std::uint32_t v) {
    float f;
    std::memcpy(&f, &v, 4);
    return f;
}
inline std::uint32_t FToBits(float f) {
    std::uint32_t v;
    std::memcpy(&v, &f, 4);
    return v;
}

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// throw <0x140ac6080 exception>(msg)
[[noreturn]] void ThrowMsg(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExFreeGuard g{e};
        sub_140ac6080(e, msg);
        g.p = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

#define GB462_MSG(VA) GB_GP(const char, VA)

// std::map<uint32_t, ...>::lower_bound (header returned when nothing found).
inline char* LowerBoundU32(char* header, char* root, std::uint32_t k) {
    char* y = header;
    char* x = root;
    while (x != nullptr) {
        if (F<std::uint32_t>(x, 0x20) < k) {
            x = F<char*>(x, 0x18);
        } else {
            y = x;
            x = F<char*>(x, 0x10);
        }
    }
    return y;
}

// std::map<uint64_t/pointer, ...>::lower_bound.
inline char* LowerBoundU64(char* header, char* root, std::uint64_t k) {
    char* y = header;
    char* x = root;
    while (x != nullptr) {
        if (F<std::uint64_t>(x, 0x20) < k) {
            x = F<char*>(x, 0x18);
        } else {
            y = x;
            x = F<char*>(x, 0x10);
        }
    }
    return y;
}

// map<u32, T*> lookup: value at +0x28 of the node, nullptr when absent.
inline void* FindU32Value(char* header, char* root, std::uint32_t k) {
    if (root == nullptr) return nullptr;
    char* y = LowerBoundU32(header, root, k);
    if (y == header || k < F<std::uint32_t>(y, 0x20)) return nullptr;
    return F<void*>(y, 0x28);
}

inline void* InvokeFn(void* fn) {
    return reinterpret_cast<void* (*)(void*)>(F<void*>(fn, 0x18))(fn);
}

inline void DeleteVector(char* self, std::uintptr_t begin_off, std::uintptr_t cap_off) {
    char* p = F<char*>(self, begin_off);
    if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(F<char*>(self, cap_off) - p));
}

// Five std::vector members of a render object (+0xc8/+0xe0/+0x120/+0x138/+0x150),
// destroyed in reverse declaration order.
inline void DestroyRenderVectors(char* self) {
    DeleteVector(self, 0x150, 0x160);
    DeleteVector(self, 0x138, 0x148);
    DeleteVector(self, 0x120, 0x130);
    DeleteVector(self, 0xe0, 0xf0);
    DeleteVector(self, 0xc8, 0xd8);
}

// Original float -> int -> float quantisation with explicit saturation:
// NaN -> 0, >= 2^31 -> 2^31, <= -2^31 -> -2^31, else (float)(int)v.
inline float QuantizeF(float v) {
    if (__builtin_isnan(v)) return 0.0f;
    if (v >= 2147483648.0f) return 2147483648.0f;
    if (-2147483648.0f >= v) return -2147483648.0f;
    return static_cast<float>(static_cast<std::int32_t>(v));
}

// sin(2*pi*rem/div) evaluated like the original (float divide, double sin).
inline float PulseValue(std::uint32_t v, std::uint32_t div) {
    std::uint32_t rem = v % div;
    float q = static_cast<float>(static_cast<std::int32_t>(rem)) / static_cast<float>(static_cast<std::int32_t>(div));
    double d = static_cast<double>(q) * 3.141592653589793;
    d = d + d;
    return static_cast<float>(gb462_sin(d));
}

// Thread-local "current pulse source" slot (emutls control 0x140b9c9a0):
// set to the address of a local holding the std::function for the duration
// of the call and restored on every exit path.
struct TlsSlotScope {
    void** slot;
    void* saved;
    ~TlsSlotScope() { *slot = saved; }
};

struct StdFunctionDestroyGuard {
    RawStdFunction* f;
    ~StdFunctionDestroyGuard() {
        if (f->manager != nullptr) f->manager(f, f, 3);
    }
};

// _Rb_tree<..., 0x30-byte node>: clone one node (value 16 bytes at +0x20).
inline char* CloneNode30(const char* x) {
    char* n = static_cast<char*>(sub_140af2030(0x30));
    std::uint8_t tmp[16];
    std::memcpy(tmp, x + 0x20, 16);
    std::memcpy(n + 0x20, tmp, 16);
    F<std::uint32_t>(n, 0x00) = F<std::uint32_t>(x, 0x00);
    F<char*>(n, 0x18) = nullptr;
    F<char*>(n, 0x10) = nullptr;
    return n;
}

}  // namespace

// 0x1407a3110 / 0x1407a31b0 / 0x1407a3250 / 0x1407a32f0: identical
// destructors of the vector members of four render-object types.
void RenderVectors_Destroy_3110(char* self) { DestroyRenderVectors(self); }
void RenderVectors_Destroy_31b0(char* self) { DestroyRenderVectors(self); }
void RenderVectors_Destroy_3250(char* self) { DestroyRenderVectors(self); }
void RenderVectors_Destroy_32f0(char* self) { DestroyRenderVectors(self); }

// 0x1407a3390: owner->renderers[self->id] (map<u32,T*> at owner+0x108).
void* RenderUpdateOwner(char* self, char* owner) {
    void* v = FindU32Value(owner + 0x108, F<char*>(owner, 0x110), F<std::uint32_t>(self, 0x8));
    if (v == nullptr) ThrowMsg(GB462_MSG(0x140caf800));  // "Render update owner unavailable"
    return v;
}

// 0x1407a3450: app getter (std::function) ->value_8 > 32.
bool RenderUpdateAppCheck(char* fn) {
    if (F<void*>(fn, 0x10) == nullptr) ThrowMsg(GB462_MSG(0x140caf820));  // "Render update app owner unavailable"
    char* app = static_cast<char*>(InvokeFn(fn));
    return F<std::int32_t>(app, 0x8) > 32;
}

// 0x1407a34c0: camera getter (std::function), non-null result required.
void* CameraOwner(char* fn) {
    if (F<void*>(fn, 0x10) != nullptr) {
        void* cam = InvokeFn(fn);
        if (cam != nullptr) return cam;
    }
    ThrowMsg(GB462_MSG(0x140caf844));  // "Camera owner unavailable"
}

// 0x1407a3530: collision GameLogic getter (std::function).
void* CollisionGameLogic(char* fn) {
    if (F<void*>(fn, 0x10) == nullptr) ThrowMsg(GB462_MSG(0x140caf860));  // "Collision GameLogic owner unavailable"
    return InvokeFn(fn);
}

// 0x1407a3590: &map<u64,T>[key].second (map at m+0x28), key must be non-zero.
void* CollisionLocalPlayerFields(std::uint64_t key, char* m) {
    char* root = F<char*>(m, 0x30);
    if (root != nullptr) {
        char* header = m + 0x28;
        char* y = LowerBoundU64(header, root, key);
        if (header != y && key >= F<std::uint64_t>(y, 0x20) && key != 0) return y + 0x28;
    }
    ThrowMsg(GB462_MSG(0x140caf888));  // "Collision local player fields unavailable"
}

// 0x1407a3650: copy emitter settings fields (byte-wise, through the
// optional redirect pointer at +0x160) into `out`, then copy the 0x80-byte
// animation frame block between the two frame owners.
void* EmitterSettingsCopy(char* self, char* out, char* ctx) {
    static constexpr std::uint32_t kWords[24][2] = {
        {0x3c, 0x68}, {0x40, 0x6c}, {0x44, 0x70}, {0x48, 0x74}, {0x4c, 0x78}, {0x58, 0x84},
        {0x5c, 0x88}, {0xa0, 0xcc}, {0xa4, 0xd0}, {0xac, 0xd8}, {0xb0, 0xdc}, {0xb4, 0xe0},
        {0xb8, 0xe4}, {0xbc, 0xe8}, {0xc0, 0xec}, {0x68, 0x94}, {0x6c, 0x98}, {0x88, 0xb4},
        {0x8c, 0xb8}, {0x90, 0xbc}, {0x94, 0xc0}, {0x7c, 0xa8}, {0x80, 0xac}, {0x84, 0xb0}};
    static constexpr std::uint16_t kBytes[78][2] = {
        {0x54, 0x80},   {0x64, 0x90},   {0x74, 0xa0},   {0x9c, 0xc8},   {0xa8, 0xd4},   {0xc4, 0xf0},
        {0xc8, 0xf4},   {0xc9, 0xf5},   {0xca, 0xf6},   {0xcb, 0xf7},   {0xcc, 0xf8},   {0xcd, 0xf9},
        {0xce, 0xfa},   {0xcf, 0xfb},   {0xd0, 0xfc},   {0xd1, 0xfd},   {0x118, 0x144}, {0x119, 0x145},
        {0x11a, 0x146}, {0x11b, 0x147}, {0x11c, 0x148}, {0x11d, 0x149}, {0x120, 0x14c}, {0x121, 0x14d},
        {0x122, 0x14e}, {0x123, 0x14f}, {0x124, 0x150}, {0x125, 0x151}, {0x126, 0x152}, {0x127, 0x153},
        {0x128, 0x154}, {0x129, 0x155}, {0x12a, 0x156}, {0x12b, 0x157}, {0x12c, 0x158}, {0x104, 0x130},
        {0x105, 0x131}, {0x106, 0x132}, {0x107, 0x133}, {0xd4, 0x100},  {0xd5, 0x101},  {0xd6, 0x102},
        {0xd7, 0x103},  {0xd2, 0xfe},   {0xd3, 0xff},   {0xd8, 0x104},  {0xdc, 0x108},  {0xdd, 0x109},
        {0xde, 0x10a},  {0xdf, 0x10b},  {0xe0, 0x10c},  {0xe1, 0x10d},  {0xe2, 0x10e},  {0xe3, 0x10f},
        {0xe4, 0x110},  {0xe8, 0x114},  {0xe9, 0x115},  {0xea, 0x116},  {0xeb, 0x117},  {0xec, 0x118},
        {0xf0, 0x11c},  {0xf1, 0x11d},  {0xf2, 0x11e},  {0xf3, 0x11f},  {0xf4, 0x120},  {0xf5, 0x121},
        {0xf6, 0x122},  {0xf7, 0x123},  {0xf8, 0x124},  {0xf9, 0x125},  {0xfa, 0x126},  {0xfb, 0x127},
        {0xfc, 0x128},  {0xfd, 0x129},  {0xfe, 0x12a},  {0xff, 0x12b},  {0x12d, 0x159}, {0x100, 0x12c}};
    auto src = [self]() -> char* {
        char* s = F<char*>(self, 0x160);
        return s != nullptr ? s : self;
    };
    for (const auto& w : kWords) {
        std::uint32_t dst = w[0];
        std::uint32_t from = w[1];
        out[dst] = src()[from];
        out[static_cast<std::uint32_t>(dst + 1)] = src()[static_cast<std::uint32_t>(from + 1)];
        out[static_cast<std::uint32_t>(dst + 2)] = src()[static_cast<std::uint32_t>(from + 2)];
        out[static_cast<std::uint32_t>(dst + 3)] = src()[static_cast<std::uint32_t>(from + 3)];
    }
    for (const auto& b : kBytes) out[b[0]] = src()[b[1]];

    char* base = src();
    char* root = F<char*>(ctx, 0x50);
    if (root != nullptr) {
        char* header = ctx + 0x48;
        std::uint32_t k1 = F<std::uint32_t>(base, 0xa4);
        char* y1 = LowerBoundU32(header, root, k1);
        if (header != y1 && k1 < F<std::uint32_t>(y1, 0x20)) y1 = header;
        std::uint32_t k2 = sub_14073e870(out + 0x78);
        char* y2 = LowerBoundU32(header, root, k2);
        if (header != y2 && k2 >= F<std::uint32_t>(y2, 0x20) && header != y1) {
            char* from = F<char*>(y1, 0x28);
            if (from != nullptr) {
                char* to = F<char*>(y2, 0x28);
                if (to != nullptr) {
                    std::uint8_t tmp[0x80];
                    std::memcpy(tmp, from, 0x80);
                    std::memcpy(to, tmp, 0x80);
                    return to;
                }
            }
        }
    }
    ThrowMsg(GB462_MSG(0x140caf8b8));  // "Emitter settings animation-frame owner unavailable"
}

// 0x1407a4170: float RNG std::function<float(float,float)> at +0x230.
float EmissionFloatRng(char* self, float lo, float hi) {
    if (F<void*>(self, 0x240) == nullptr) ThrowMsg(GB462_MSG(0x140caf8f0));  // "Emission float RNG unavailable"
    float a = lo;
    float b = hi;
    return reinterpret_cast<float (*)(void*, float*, float*)>(F<void*>(self, 0x248))(self + 0x230, &a, &b);
}

// 0x1407a4200: integer RNG std::function<int(int)> at +0x3f8.
std::uint32_t EmissionIntRng(char* self, std::int32_t n) {
    if (F<void*>(self, 0x408) == nullptr) ThrowMsg(GB462_MSG(0x140caf910));  // "Emission integer RNG unavailable"
    std::int32_t a = n;
    return reinterpret_cast<std::uint32_t (*)(void*, std::int32_t*)>(F<void*>(self, 0x410))(self + 0x3f8, &a);
}

// 0x1407a4280: range RNG std::function<int(int,int)> at +0x418.
std::uint32_t EmissionRangeRng(char* self, std::int32_t lo, std::int32_t hi) {
    if (F<void*>(self, 0x428) == nullptr) ThrowMsg(GB462_MSG(0x140caf938));  // "Emission range RNG unavailable"
    std::int32_t a = lo;
    std::int32_t b = hi;
    return reinterpret_cast<std::uint32_t (*)(void*, std::int32_t*, std::int32_t*)>(F<void*>(self, 0x430))(
        self + 0x418, &a, &b);
}

// 0x1407a4300: (*closure)->frames[obj->frame_id] (map<u32,T*> at +0x258).
void* EmissionFrameOwner(char** closure, char* obj) {
    char* d = *closure;
    void* v = FindU32Value(d + 0x258, F<char*>(d, 0x260), F<std::uint32_t>(obj, 0x78));
    if (v == nullptr) ThrowMsg(GB462_MSG(0x140caf958));  // "Emission frame owner unavailable"
    return v;
}

// 0x1407a43d0: smoothing binding std::function<void(int,bool)> at +0x4d8.
void EmissionSmoothing(char* self, std::int32_t v) {
    if (F<void*>(self, 0x4e8) == nullptr) ThrowMsg(GB462_MSG(0x140caf980));  // "Emission smoothing binding unavailable"
    std::int32_t a = v;
    std::uint8_t flag = 0;
    reinterpret_cast<void (*)(void*, std::int32_t*, std::uint8_t*)>(F<void*>(self, 0x4f0))(self + 0x4d8, &a, &flag);
}

// 0x1407a4460: render object virtual initializer, dispatched on the type
// word at +0x00 (0x51c904 none, 0x51d240 generic, 0x51d524 unbound).
void RenderObjectInit(char* self, char* owner) {
    std::uint32_t type = F<std::uint32_t>(self, 0x0);
    if (type == 0x51c904) return;
    if (type == 0x51d240) {
        sub_14079d290(self, owner + 0x40);
        return;
    }
    if (sub_14073e870(self) == 0x51d524) {
        if (type != 0x51d524) ThrowMsg(GB462_MSG(0x140caf9a8));  // "Unbound render object virtual initializer"
        F<std::uint8_t>(self, 0x70) = 0;
        return;
    }
    char* header = owner + 0x188;
    char* root = F<char*>(owner, 0x190);
    if (root != nullptr) {
        std::uint64_t key = reinterpret_cast<std::uint64_t>(self);
        char* y = LowerBoundU64(header, root, key);
        if (header != y && key >= F<std::uint64_t>(y, 0x20)) {
            void* view = F<void*>(y, 0x28);
            if (view != nullptr) {
                sub_14079d940(view, owner);
                return;
            }
        }
    }
    ThrowMsg(GB462_MSG(0x140caf9d8));  // "Specialized render field view unavailable"
}

// 0x1407a45a0: build the 2x4 sprite transform at +0x3c..+0x5b (+0x5c = 1.0f)
// from the owner's offsets (+0xbc..+0xc8) and the scale words at +0x64/+0x68.
void RenderUpdateTransform(char* self, char* owner, std::uint8_t centered) {
    const char* o = static_cast<const char*>(sub_1407a3390(self, owner));
    float s = BitsToF(sub_14073e870(self + 0x64));
    float t = BitsToF(sub_14073e870(self + 0x68));
    float o_bc = F<float>(o, 0xbc);
    float o_c4 = F<float>(o, 0xc4);
    float o_c0 = F<float>(o, 0xc0);
    float o_c8 = F<float>(o, 0xc8);
    float tx;
    float ty;
    float sx;
    float sy;
    if (centered != 0) {
        ty = (o_c0 - 30.0f) * t + o_c8;
        tx = (o_bc - 2.0f) * s + o_c4;
        sx = s * 1.1f;
        sy = t * 1.1f;
    } else {
        tx = s * o_bc + o_c4;
        ty = t * o_c0 + o_c8;
        sx = 1.0f;
        sy = 1.0f;
    }
    float m0 = gb462_cosf(0.0f) * sx;
    float m1 = -(gb462_sinf(0.0f) * sy);
    float m3 = sx * gb462_sinf(0.0f);
    float m4 = gb462_cosf(0.0f) * sy;
    F<std::uint32_t>(self, 0x5c) = 0x3f800000u;
    F<float>(self, 0x3c) = m0;
    F<float>(self, 0x40) = m1;
    F<float>(self, 0x44) = 0.0f;
    F<float>(self, 0x48) = m3;
    F<float>(self, 0x4c) = m4;
    F<float>(self, 0x50) = 0.0f;
    F<float>(self, 0x54) = tx;
    F<float>(self, 0x58) = ty;
}

// 0x1407a48d0: (re)initialise a sheet-backed render object.
void RenderUpdateSheet(char* self, char* owner, std::uint16_t sheet, std::int32_t size, std::uint8_t app_check,
                       std::uint8_t update_flags) {
    if (app_check != 0) {
        if (F<void*>(owner, 0x10) == nullptr) ThrowMsg(GB462_MSG(0x140caf820));  // "Render update app owner unavailable"
        char* app = static_cast<char*>(InvokeFn(owner));
        if (!(F<std::int32_t>(app, 0x8) > 32)) return;
    }
    if (sub_14073e870(self + 0x60) == 0) {
        if (F<void*>(owner, 0x50) == nullptr) ThrowMsg(GB462_MSG(0x140cafa08));  // "Render update sheet owner unavailable"
        std::uint16_t key = sheet;
        std::uint8_t zero = 0;
        std::uint32_t id = reinterpret_cast<std::uint32_t (*)(void*, std::uint16_t*, std::uint8_t*)>(
            F<void*>(owner, 0x58))(owner + 0x40, &key, &zero);
        sub_14079ce00(self, 0x60, id);
        if (F<void*>(owner, 0x90) == nullptr) ThrowMsg(GB462_MSG(0x140cafa30));  // "Render update surface setup unavailable"
        std::uint32_t a = id;
        std::int32_t w = size;
        std::int32_t h = size;
        reinterpret_cast<void (*)(void*, std::uint32_t*, std::int32_t*, std::int32_t*)>(F<void*>(owner, 0x98))(
            owner + 0x80, &a, &w, &h);
        sub_1407a4460(self, owner);
        if (update_flags != 0) {
            char* o = static_cast<char*>(sub_1407a3390(self, owner));
            std::uint32_t extra = sub_14073e870(self + 0x74);
            std::uint32_t cur;
            if (F<void*>(o, 0xf0) != nullptr)
                cur = reinterpret_cast<std::uint32_t (*)(void*)>(F<void*>(o, 0xf8))(o + 0xe0);
            else
                cur = F<std::uint32_t>(o, 0xd8);
            cur |= extra;
            F<std::uint32_t>(o, 0xd8) = cur;
            if (F<void*>(o, 0x110) != nullptr) {
                std::uint32_t v = cur;
                reinterpret_cast<void (*)(void*, std::uint32_t*)>(F<void*>(o, 0x118))(o + 0x100, &v);
            }
        }
    }
    sub_1407a45a0(self, owner, static_cast<std::uint8_t>(app_check ^ 1));
}

// 0x1407a4ad0: world hue (degrees) -> packed RGBA (0xRRGGBBff via HSV).
std::uint32_t RenderWorldHueColor(char* owner) {
    if (F<void*>(owner, 0x200) == nullptr) ThrowMsg(GB462_MSG(0x140cafa58));  // "Render update world hue owner unavailable"
    float h = reinterpret_cast<float (*)(void*)>(F<void*>(owner, 0x208))(owner + 0x1f0);
    while (h >= 360.0f) {
        float n = h - 360.0f;
        if (h == n) ThrowMsg(GB462_MSG(0x140cafa88));  // "Render hue wrapping does not progress"
        h = n;
    }
    std::int32_t c3c;
    std::int32_t c38;
    std::int32_t c34;
    sub_140787fe0(h, 1.0f, 1.0f, &c3c, &c38, &c34);
    std::uint32_t r = (static_cast<std::uint32_t>(c38) << 16) + (static_cast<std::uint32_t>(c3c) << 8);
    r += static_cast<std::uint32_t>(c34) << 24;
    r |= 0xffu;
    return r;
}

// 0x1407a4bd0: std::function invoker of a lambda capturing an emitter:
// runs its std::function at +0x20, then returns its std::function at +0x160.
std::uint32_t EmitterPulseSourceInvoke(char** functor) {
    char* e = *functor;
    if (F<void*>(e, 0x30) == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*)>(F<void*>(e, 0x38))(e + 0x20);
    e = *functor;
    if (F<void*>(e, 0x170) == nullptr) sub_140b99cb0();
    return reinterpret_cast<std::uint32_t (*)(void*)>(F<void*>(e, 0x178))(e + 0x160);
}

// 0x1407a4c20: _Rb_tree::_M_erase for 0xb0-byte nodes owning a pointer at +0x28.
void EraseTreeB0(char* x) {
    while (x != nullptr) {
        EraseTreeB0(F<char*>(x, 0x18));
        void* owned = F<void*>(x, 0x28);
        char* left = F<char*>(x, 0x10);
        if (owned != nullptr) sub_140af1fd0(owned);
        sub_140af1ff0(x, 0xb0);
        x = left;
    }
}

// 0x1407a4eb0: resolve a resource path through the application and store
// the resource loader's result at out+0x148.
void EmissionResourceLoad(char** closure, char* out, void* key) {
    char* d = *closure;
    if (F<void*>(d, 0x448) == nullptr || F<void*>(d, 0x468) == nullptr)
        ThrowMsg(GB462_MSG(0x140cafab0));  // "Emission resource/application getter unavailable"
    char* res = static_cast<char*>(reinterpret_cast<void* (*)(void*)>(F<void*>(d, 0x450))(d + 0x438));
    d = *closure;
    if (F<void*>(d, 0x468) == nullptr) sub_140b99cb0();
    char* app = static_cast<char*>(reinterpret_cast<void* (*)(void*)>(F<void*>(d, 0x470))(d + 0x458));
    if (F<void*>(res, 0x10) == nullptr || F<void*>(app, 0x68) == nullptr)
        ThrowMsg(GB462_MSG(0x140cafae8));  // "Emission file/resource backing unavailable"
    RawString path;
    sub_1407926c0(&path, key, app + 0x10);
    struct Guard {
        RawString* s;
        ~Guard() {
            if (s != nullptr) sub_140acf650(s);
        }
    } g{&path};
    std::uint8_t flag = 0;
    if (F<void*>(res, 0x10) == nullptr) sub_140b99cb0();
    std::uint32_t r = reinterpret_cast<std::uint32_t (*)(void*, RawString*, std::uint8_t*)>(F<void*>(res, 0x18))(
        res, &path, &flag);
    F<std::uint32_t>(out, 0x148) = r;
    g.s = nullptr;
    if (path.p != path.buf) sub_140af1ff0(path.p, path.cap + 1);
}

// 0x1407a5010: sin(2*pi*(source() % divisor)/divisor) with the source
// std::function published in the TLS slot while it runs.
float RenderPulse(std::uint32_t divisor, RawStdFunction* source) {
    if (divisor == 0) {
        if (source->manager == nullptr) sub_140b99cb0();
        reinterpret_cast<std::uint32_t (*)(void*)>(source->invoker)(source);
        ThrowMsg(GB462_MSG(0x140cafb18));  // "Render pulse has a zero divisor"
    }
    void* local = source;
    void** slot = sub_1409d19a0(GB_GP(void, 0x140b9c9a0));
    TlsSlotScope scope{slot, *slot};
    *slot = &local;
    if (source->manager == nullptr) sub_140b99cb0();
    std::uint32_t v = reinterpret_cast<std::uint32_t (*)(void*)>(source->invoker)(source);
    return PulseValue(v, divisor);
}

// 0x1407a5100: per-frame animation update of a render object.
void RenderObjectAnimate(char* self, char* owner) {
    if (sub_14073e870(self + 0x60) == 0) sub_1407a4460(self, owner);
    std::uint32_t f = sub_14073e870(self + 0xa0);
    if ((f & 0x1) != 0) {
        std::uint32_t frame;
        if ((f & 0x2) != 0) {
            std::uint32_t mul = sub_14073e870(self + 0xac);
            std::int64_t cnt = (F<char*>(self, 0xc0) - F<char*>(self, 0xb8)) >> 3;
            std::uint32_t div = mul * static_cast<std::uint32_t>(cnt) - 1;
            if (F<void*>(owner, 0x1e0) == nullptr) ThrowMsg(GB462_MSG(0x140cafb38));  // "Render update game timing owner unavailable"
            float p = sub_1407a5010(div, owner + 0x1d0);
            std::uint32_t n = static_cast<std::uint32_t>((F<char*>(self, 0xc0) - F<char*>(self, 0xb8)) >> 3);
            float v = (p * 0.5f + 0.5f) * static_cast<float>(static_cast<std::int64_t>(n));
            std::int32_t r;
            if (__builtin_isnan(v))
                r = 0;
            else if (v >= 2147483648.0f)
                r = 0x7fffffff;
            else if (-2147483648.0f >= v)
                r = static_cast<std::int32_t>(0x80000000u);
            else
                r = static_cast<std::int32_t>(v);
            frame = static_cast<std::uint32_t>(r) - (static_cast<std::uint32_t>(r) == n ? 1u : 0u);
        } else {
            if (F<void*>(owner, 0x1c0) == nullptr) ThrowMsg(GB462_MSG(0x140cafb68));  // "Render update active timing owner unavailable"
            std::uint32_t t = reinterpret_cast<std::uint32_t (*)(void*)>(F<void*>(owner, 0x1c8))(owner + 0x1b0);
            std::uint32_t mul = sub_14073e870(self + 0xac);
            std::uint32_t n = static_cast<std::uint32_t>((F<char*>(self, 0xc0) - F<char*>(self, 0xb8)) >> 3);
            if (mul == 0 || n == 0) ThrowMsg(GB462_MSG(0x140cafb98));  // "Render animation has a zero divisor"
            frame = t / mul % n;
        }
        sub_14079ce00(self, 0x90, frame);
        f = sub_14073e870(self + 0xa0);
    }
    if ((f & 0x20) != 0) {
        std::uint32_t frame;
        if ((f & 0x40) != 0) {
            std::uint32_t mul = sub_14073e870(self + 0xac);
            std::int64_t cnt = (F<char*>(self, 0xd8) - F<char*>(self, 0xd0)) >> 3;
            std::uint32_t div = mul * static_cast<std::uint32_t>(cnt) - 1;
            if (F<void*>(owner, 0x1e0) == nullptr) ThrowMsg(GB462_MSG(0x140cafb38));  // "Render update game timing owner unavailable"
            float p = sub_1407a5010(div, owner + 0x1d0);
            std::uint32_t n = static_cast<std::uint32_t>((F<char*>(self, 0xd8) - F<char*>(self, 0xd0)) >> 3);
            float v = (p * 0.5f + 0.5f) * static_cast<float>(static_cast<std::int64_t>(n));
            std::int32_t r;
            if (__builtin_isnan(v))
                r = 0;
            else if (v >= 2147483648.0f)
                r = 0x7fffffff;
            else if (-2147483648.0f >= v)
                r = static_cast<std::int32_t>(0x80000000u);
            else
                r = static_cast<std::int32_t>(v);
            frame = static_cast<std::uint32_t>(r) - (static_cast<std::uint32_t>(r) == n ? 1u : 0u);
        } else {
            if (F<void*>(owner, 0x1c0) == nullptr) ThrowMsg(GB462_MSG(0x140cafb68));  // "Render update active timing owner unavailable"
            std::uint32_t t = reinterpret_cast<std::uint32_t (*)(void*)>(F<void*>(owner, 0x1c8))(owner + 0x1b0);
            std::uint32_t mul = sub_14073e870(self + 0xac);
            std::uint32_t n = static_cast<std::uint32_t>((F<char*>(self, 0xd8) - F<char*>(self, 0xd0)) >> 3);
            if (mul == 0 || n == 0) ThrowMsg(GB462_MSG(0x140cafb98));  // "Render animation has a zero divisor"
            frame = t / mul % n;
        }
        sub_14079ce00(self, 0x94, frame);
        f = sub_14073e870(self + 0xa0);
    }
    if ((f & 0x400) != 0) {
        std::uint32_t c = sub_1407a4ad0(owner);
        sub_14079ce00(self, 0xa4, c);
        f = sub_14073e870(self + 0xa0);
    }
    if ((f & 0x800) != 0) {
        std::uint32_t c = sub_1407a4ad0(owner);
        sub_14079ce00(self, 0xa8, c);
    }
}

// 0x1407a5530: animate, then apply the tint flags of object type 0x148e.
void RenderObjectAnimateTinted(char* self, char* owner) {
    sub_1407a5100(self, owner);
    if (F<std::uint32_t>(self, 0x10) != 0x148e) return;
    char* o = static_cast<char*>(sub_1407a3390(self, owner));
    std::int32_t flags = F<std::int32_t>(o, 0xd4);
    if ((flags & 0x10000000) != 0) sub_14079ce00(self, 0xa4, 0xff40ffffu);
    if ((flags & 0x20000000) != 0) sub_14079ce00(self, 0xa4, 0xff407fffu);
    if ((flags & 0x40000000) != 0) sub_14079ce00(self, 0xa4, 0x7fffffffu);
    if (flags < 0) sub_14079ce00(self, 0xa4, 0x7fff40ffu);
}

// 0x1407a55f0: register the object in owner's map<obj*,obj*> (+0x180) and
// run the updater selected by `kind`.
void RenderObjectBindUpdater(char* self, char* owner, std::uint32_t kind) {
    char* header = owner + 0x188;
    char* root = F<char*>(owner, 0x190);
    std::uint64_t key = reinterpret_cast<std::uint64_t>(self);
    char* it = header;
    if (root != nullptr) it = LowerBoundU64(header, root, key);
    if (header == it || key < F<std::uint64_t>(it, 0x20)) {
        char* node = static_cast<char*>(sub_140af2030(0x30));
        F<std::uint64_t>(node, 0x20) = key;
        F<char*>(node, 0x28) = nullptr;
        b462::InsertPos pos;
        sub_14037ac80(&pos, owner + 0x180, it, key);
        if (pos.second != nullptr) {
            bool left = pos.first != nullptr || header == pos.second;
            if (!left) left = key < F<std::uint64_t>(pos.second, 0x20);
            sub_140aecde0(left, node, pos.second, header);
            F<std::uint64_t>(owner, 0x1a8) += 1;
            it = node;
        } else {
            sub_140af1ff0(node, 0x30);
            it = pos.first;
        }
    }
    F<char*>(it, 0x28) = self;

    switch (kind) {
    case 0x4560cc:
        sub_1407a48d0(self, owner, 0x1450, 0x20, 1, 0);
        return;
    case 0x45527c:
        sub_1407a48d0(self, owner, 0x13e0, 0x20, 1, 1);
        return;
    case 0x4568ec:
        sub_1407a48d0(self, owner, 0x139c, 0x40, 0, 0);
        return;
    case 0x45dda0:
        sub_1407a48d0(self, owner, 0x1456, 0x20, 1, 1);
        return;
    case 0x45ec64:
        return;
    case 0x459f48:
    case 0x458840:
        if (!sub_1407a3450(owner)) return;
        [[fallthrough]];
    case 0x459514:
    case 0x45e988:
    case 0x45ace4:
    case 0x458630:
    case 0x45743c:
    case 0x45795c:
        if (!sub_1407a3450(owner)) return;
        sub_1407a45a0(self, owner, 0);
        return;
    case 0x45b314:
    case 0x45a4e8:
    case 0x457e5c:
    case 0x458d54: {
        if (!sub_1407a3450(owner)) return;
        if (F<void*>(owner, 0x1e0) == nullptr) ThrowMsg(GB462_MSG(0x140cafb38));  // "Render update game timing owner unavailable"
        float p = sub_1407a5010(2000, owner + 0x1d0);
        std::uint32_t pb = FToBits(p);
        std::uint32_t cur78 = sub_14073e870(self + 0x78);
        if (!(BitsToF(pb) == BitsToF(cur78))) {
            sub_14079ce00(self, 0x7c, cur78);
        } else {
            std::uint32_t cur7c = sub_14073e870(self + 0x7c);
            if (BitsToF(pb) == BitsToF(cur7c)) {
                sub_1407a45a0(self, owner, 0);
                return;
            }
        }
        sub_14079ce00(self, 0x78, pb);
        sub_1407a45a0(self, owner, 0);
        return;
    }
    case 0x45f9f8: {
        char* pose = self + 0x110;
        char* o = static_cast<char*>(sub_1407a3390(self, owner));
        if (F<std::uint8_t>(o, 0x120) == 0) {
            if (0.0f >= F<float>(o, 0xd0)) {
                pose = self + 0x140;
            } else {
                std::uint8_t flying;
                if (F<void*>(owner, 0x170) != nullptr) {
                    std::uint32_t id = F<std::uint32_t>(o, 0xdc);
                    flying = reinterpret_cast<std::uint8_t (*)(void*, std::uint32_t*)>(F<void*>(owner, 0x178))(
                        owner + 0x160, &id);
                } else {
                    char* av_root = F<char*>(owner, 0x140);
                    char* av_header = owner + 0x138;
                    std::uint32_t id = F<std::uint32_t>(o, 0xdc);
                    char* y = av_header;
                    if (av_root != nullptr) y = LowerBoundU32(av_header, av_root, id);
                    if (av_root == nullptr || av_header == y || id < F<std::uint32_t>(y, 0x20))
                        ThrowMsg(GB462_MSG(0x140cafbc0));  // "Wing render avatar owner unavailable"
                    flying = F<std::uint8_t>(y, 0x24);
                }
                if (flying != 0) pose = self + 0x128;
            }
        }
        sub_140361330(self + 0xb8, pose);
        sub_1407a5100(self, owner);
        return;
    }
    default:
        ThrowMsg(GB462_MSG(0x140cafbe5));  // "Unbound render object updater"
    }
}

// 0x1407a5b10: pulse (period 500) driven by the emitter's game timing.
float EmissionGameTimingPulse(char* self) {
    if (F<void*>(self, 0x30) == nullptr || F<void*>(self, 0x170) == nullptr)
        ThrowMsg(GB462_MSG(0x140cafc08));  // "Emission game timing unavailable"
    RawStdFunction fn;
    fn.storage[0] = reinterpret_cast<std::uint64_t>(self);
    fn.storage[1] = 0;
    fn.manager = GB_G(StdFunctionManager, 0x140cb0a68);
    fn.invoker = reinterpret_cast<void*>(&sub_1407b2550);
    StdFunctionDestroyGuard g{&fn};
    return sub_1407a5010(500, &fn);
}

// 0x1407a5c00: like 0x1407a5010 without the zero-divisor check.
float RenderPulseUnchecked(std::uint32_t divisor, RawStdFunction* source) {
    void* local = source;
    void** slot = sub_1409d19a0(GB_GP(void, 0x140b9c9a0));
    TlsSlotScope scope{slot, *slot};
    *slot = &local;
    if (source->manager == nullptr) sub_140b99cb0();
    std::uint32_t v = reinterpret_cast<std::uint32_t (*)(void*)>(source->invoker)(source);
    return PulseValue(v, divisor);
}

// 0x1407a5c90: pulse with a fixed 1000 period.
float RenderPulse1000(RawStdFunction* source) {
    void* local = source;
    void** slot = sub_1409d19a0(GB_GP(void, 0x140b9c9a0));
    TlsSlotScope scope{slot, *slot};
    *slot = &local;
    if (source->manager == nullptr) sub_140b99cb0();
    std::uint32_t v = reinterpret_cast<std::uint32_t (*)(void*)>(source->invoker)(source);
    std::uint32_t rem = v % 1000u;
    float q = static_cast<float>(static_cast<std::int32_t>(rem)) / 1000.0f;
    double d = static_cast<double>(q) * 3.141592653589793;
    d = d + d;
    return static_cast<float>(gb462_sin(d));
}

// 0x1407a5d20: pulse of an explicit value.
float RenderCustomPulse(std::uint32_t divisor, std::uint32_t value) {
    if (divisor == 0) ThrowMsg(GB462_MSG(0x140cafc30));  // "Render custom pulse has a zero divisor"
    return PulseValue(value, divisor);
}

// 0x1407a5db0: release one allocation id through ctx's std::function at +0x08.
void RenderDestructorRelease(char* ctx, std::uint32_t id) {
    if (F<void*>(ctx, 0x18) == nullptr) ThrowMsg(GB462_MSG(0x140cafc58));  // "Render destructor allocation owner unavailable"
    std::uint32_t a = id;
    reinterpret_cast<void (*)(void*, std::uint32_t*)>(F<void*>(ctx, 0x20))(ctx + 0x8, &a);
}

// 0x1407a5e20: render object destructor chain, dispatched on the type tag.
void RenderObjectDestruct(std::uint32_t tag, char* obj, char* ctx) {
    std::uint32_t own_id = F<std::uint32_t>(ctx, 0x0);
    bool release_after = false;
    switch (tag) {
    case 0x4531c0: case 0x454f94: case 0x4560a0: case 0x4568c0: case 0x4573f8:
    case 0x457918: case 0x457e44: case 0x4585ec: case 0x458d3c: case 0x4594d0:
    case 0x45a4d0: case 0x45aca0: case 0x45b2fc: case 0x45dd6c:
        return;
    case 0x4531c4:
        goto release;
    case 0x454f98: case 0x4560a4: case 0x4568c4: case 0x4573fc: case 0x45791c:
    case 0x457e48: case 0x4585f0: case 0x45882c: case 0x458d40: case 0x4594d4:
    case 0x459f34: case 0x45a4d4: case 0x45aca4: case 0x45aee0: case 0x45b300:
    case 0x45dd70:
        RenderObjectDestruct(0x4531c0, obj, ctx);
        goto release;
    case 0x45ec4c:
        RenderObjectDestruct(0x45e918, obj, ctx);
        goto release;
    case 0x45e91c: case 0x45f53c:
        RenderObjectDestruct(0x45b848, obj, ctx);
        goto release;
    case 0x45b848: case 0x45e918: case 0x45ec48: case 0x45f538:
        release_after = false;
        goto group;
    case 0x45b894:
        release_after = true;
        goto group;
    case 0x45f764:
        release_after = false;
        goto wing;
    case 0x45f7c0:
        release_after = true;
        goto wing;
    default:
        ThrowMsg(GB462_MSG(0x140cafcb0));  // "Unbound render destructor entry"
    }

group: {
    sub_14079ce00(obj, 0x0, 0x51d240);
    std::uint32_t a = sub_14073e870(obj + 0x84);
    if (a != 0) sub_1407a5db0(ctx, a);
    std::uint32_t b = sub_14073e870(obj + 0x78);
    if (b != 0) sub_1407a5db0(ctx, b);
    RenderObjectDestruct(0x4531c0, obj, ctx);
    if (!release_after) return;
    goto release;
}

wing: {
    char* root = F<char*>(ctx, 0x38);
    char* header = ctx + 0x30;
    std::uint64_t key = reinterpret_cast<std::uint64_t>(obj);
    char* w = nullptr;
    if (root != nullptr) {
        char* y = LowerBoundU64(header, root, key);
        if (header != y && key >= F<std::uint64_t>(y, 0x20)) w = F<char*>(y, 0x28);
    }
    if (w == nullptr) ThrowMsg(GB462_MSG(0x140cafc88));  // "WingHat destructor storage unavailable"
    sub_14079ce00(obj, 0x0, 0x51d5b8);
    std::uint32_t a = sub_14073e870(w + 0x100);
    if (a != 0) sub_1407a5db0(ctx, a);
    std::uint32_t b = sub_14073e870(w + 0xf4);
    if (b != 0) sub_1407a5db0(ctx, b);
    std::uint32_t c = sub_14073e870(w + 0xe8);
    if (c != 0) sub_1407a5db0(ctx, c);
    RenderObjectDestruct(0x45b848, obj, ctx);
    if (!release_after) return;
    goto release;
}

release: {
    if (F<void*>(ctx, 0x18) == nullptr) ThrowMsg(GB462_MSG(0x140cafc58));  // "Render destructor allocation owner unavailable"
    std::uint32_t id = own_id;
    reinterpret_cast<void (*)(void*, std::uint32_t*)>(F<void*>(ctx, 0x20))(ctx + 0x8, &id);
}
}

// 0x1407a6360: notify the shutdown tree owner and clear the cache entry's
// inner map (0x28-byte nodes).  Returns the inner map header.
void* RenderShutdownCacheClear(char* self, std::uint32_t key) {
    char* entry = static_cast<char*>(FindU32Value(self + 0x10, F<char*>(self, 0x18), key));
    if (entry == nullptr) ThrowMsg(GB462_MSG(0x140cafcd0));  // "Render shutdown cache storage unavailable"
    if (F<void*>(self, 0xb8) == nullptr) ThrowMsg(GB462_MSG(0x140cafd00));  // "Render shutdown tree owner unavailable"
    std::uint32_t k = key;
    std::uint32_t v = F<std::uint32_t>(entry, 0x8);
    reinterpret_cast<void (*)(void*, std::uint32_t*, std::uint32_t*)>(F<void*>(self, 0xc0))(self + 0xa8, &k, &v);
    char* x = F<char*>(entry, 0x28);
    while (x != nullptr) {
        sub_14009e270(F<char*>(x, 0x18));
        char* left = F<char*>(x, 0x10);
        sub_140af1ff0(x, 0x28);
        x = left;
    }
    char* header = entry + 0x20;
    F<char*>(entry, 0x28) = nullptr;
    F<char*>(entry, 0x30) = header;
    F<char*>(entry, 0x38) = header;
    F<std::uint64_t>(entry, 0x40) = 0;
    return header;
}

// 0x1407a64a0: _Rb_tree::_M_copy for 0x30-byte nodes (16-byte value).
char* CopyTree30(const char* x, char* parent) {
    char* top = CloneNode30(x);
    F<char*>(top, 0x08) = parent;
    try {
        if (F<char*>(x, 0x18) != nullptr) F<char*>(top, 0x18) = CopyTree30(F<char*>(x, 0x18), top);
        char* p = top;
        x = F<char*>(x, 0x10);
        while (x != nullptr) {
            char* y = CloneNode30(x);
            F<char*>(p, 0x10) = y;
            F<char*>(y, 0x08) = p;
            if (F<char*>(x, 0x18) != nullptr) F<char*>(y, 0x18) = CopyTree30(F<char*>(x, 0x18), y);
            p = y;
            x = F<char*>(x, 0x10);
        }
    } catch (...) {
        sub_140244d90(top);
        throw;
    }
    return top;
}

// 0x1407a65a0: world position -> quantised view coordinates
// (view: origin +0x00, scale +0x08, offset +0x10).  Two floats in / out.
std::uint64_t ViewQuantize(const float* view, std::uint64_t xy) {
    float x = BitsToF(static_cast<std::uint32_t>(xy));
    float y = BitsToF(static_cast<std::uint32_t>(xy >> 32));
    float fx = ((x - view[0]) + view[4]) * view[2];
    float fy = ((y - view[1]) + view[5]) * view[3];
    float qx = QuantizeF(fx);
    float qy = QuantizeF(fy);
    return static_cast<std::uint64_t>(FToBits(qx)) | (static_cast<std::uint64_t>(FToBits(qy)) << 32);
}

namespace {

// Shared head of the three camera sprite submitters.
inline void FillCameraSpritePos(b462::CameraSpriteDraw* s, void* cam, std::uint64_t pos, std::uint64_t scale) {
    float px = BitsToF(static_cast<std::uint32_t>(pos));
    float py = BitsToF(static_cast<std::uint32_t>(pos >> 32));
    float sx = BitsToF(static_cast<std::uint32_t>(scale));
    float sy = BitsToF(static_cast<std::uint32_t>(scale >> 32));
    const float* m = static_cast<const float*>(sub_1407a34c0(cam));
    float m0 = m[0];
    float m1 = m[1];
    float m2 = m[2];
    float m3 = m[3];
    float m4 = m[4];
    float m5 = m[5];
    float dy = py - m1;
    const float* c2 = static_cast<const float*>(sub_1407a34c0(cam));
    float dx = px - m0;
    float w = sx * c2[2];
    dy = dy + m5;
    const float* c3 = static_cast<const float*>(sub_1407a34c0(cam));
    dx = dx + m4;
    float h = sy * c3[3];
    float fy = m3 * dy;
    float fx = m2 * dx;
    s->x = QuantizeF(fx);
    s->y = QuantizeF(fy);
    s->w = w;
    s->h = h;
}

inline const float* CameraSpriteSource(void* cam) {
    if (F<void*>(cam, 0x10) != nullptr) {
        const float* n = static_cast<const float*>(InvokeFn(cam));
        if (n != nullptr) return n;
    }
    ThrowMsg(GB462_MSG(0x140caf844));  // "Camera owner unavailable"
}

inline std::uint64_t SubmitCameraSprite(void* cam, b462::CameraSpriteDraw* s) {
    if (F<void*>(cam, 0x30) == nullptr) ThrowMsg(GB462_MSG(0x140cafd28));  // "Camera sprite owner unavailable"
    return reinterpret_cast<std::uint64_t (*)(void*, b462::CameraSpriteDraw*)>(F<void*>(cam, 0x38))(
        static_cast<char*>(cam) + 0x20, s);
}

}  // namespace

// 0x1407a6670: camera sprite submit (first argument unused by the original).
std::uint64_t CameraSpriteDraw6670(void* unused, std::uint64_t ctx, std::int32_t a, std::int32_t b, std::uint64_t pos,
                                   std::uint64_t scale, std::uint32_t v20, std::uint32_t v24, std::uint32_t v28,
                                   std::uint64_t mul, std::uint32_t v34, std::uint32_t v38, void* cam) {
    (void)unused;
    b462::CameraSpriteDraw s;
    s.ctx = ctx;
    s.a = a;
    s.b = b;
    FillCameraSpritePos(&s, cam, pos, scale);
    const float* n = CameraSpriteSource(cam);
    float n2 = n[2];
    float n3 = n[3];
    s.value_20 = v20;
    s.value_24 = v24;
    s.value_28 = v28;
    s.value_2c = BitsToF(static_cast<std::uint32_t>(mul)) * n2;
    s.value_30 = BitsToF(static_cast<std::uint32_t>(mul >> 32)) * n3;
    s.value_34 = v34;
    s.value_38 = v38;
    return SubmitCameraSprite(cam, &s);
}

// 0x1407a6a30: camera sprite submit, value_38 = 0.
std::uint64_t CameraSpriteDraw6a30(std::uint64_t ctx, std::int32_t a, std::int32_t b, std::uint64_t pos,
                                   std::uint64_t scale, std::uint32_t v20, std::uint32_t v24, std::uint32_t v28,
                                   std::uint64_t mul, std::uint32_t v34, void* cam) {
    b462::CameraSpriteDraw s;
    s.ctx = ctx;
    s.a = a;
    s.b = b;
    FillCameraSpritePos(&s, cam, pos, scale);
    const float* n = CameraSpriteSource(cam);
    float n2 = n[2];
    float n3 = n[3];
    s.value_20 = v20;
    s.value_24 = v24;
    s.value_28 = v28;
    s.value_2c = BitsToF(static_cast<std::uint32_t>(mul)) * n2;
    s.value_30 = BitsToF(static_cast<std::uint32_t>(mul >> 32)) * n3;
    s.value_34 = v34;
    s.value_38 = 0;
    return SubmitCameraSprite(cam, &s);
}

// 0x1407a6de0: camera sprite submit, value_20 = 1.
std::uint64_t CameraSpriteDraw6de0(std::uint64_t ctx, std::int32_t a, std::int32_t b, std::uint64_t pos,
                                   std::uint64_t scale, std::uint32_t v24, std::uint32_t v28, std::uint64_t mul,
                                   std::uint32_t v34, std::uint32_t v38, void* cam) {
    b462::CameraSpriteDraw s;
    s.ctx = ctx;
    s.a = a;
    s.b = b;
    FillCameraSpritePos(&s, cam, pos, scale);
    const float* n = CameraSpriteSource(cam);
    float n2 = n[2];
    float n3 = n[3];
    s.value_20 = 1;
    s.value_24 = v24;
    s.value_28 = v28;
    s.value_2c = BitsToF(static_cast<std::uint32_t>(mul)) * n2;
    s.value_30 = BitsToF(static_cast<std::uint32_t>(mul >> 32)) * n3;
    s.value_34 = v34;
    s.value_38 = v38;
    return SubmitCameraSprite(cam, &s);
}

// 0x1407a7190: owner->accessory_renderers[self->id] (map<u32,T*> at +0x88).
void* AccessoryRendererOwner(char* self, char* owner) {
    void* v = FindU32Value(owner + 0x88, F<char*>(owner, 0x90), F<std::uint32_t>(self, 0x8));
    if (v == nullptr) ThrowMsg(GB462_MSG(0x140cafd48));  // "Accessory renderer owner unavailable"
    return v;
}

// 0x1407a7250: &items[index] of a 0x118-byte element vector, validated
// against the owner's current begin pointer.
char* AccessoryMetadataAt(char* vec, char* begin, std::uint32_t index) {
    if (vec != nullptr && F<char*>(vec, 0x8) == begin) {
        std::uint64_t n = static_cast<std::uint64_t>((F<char*>(vec, 0x10) - begin) >> 3) * 0xaf8af8af8af8af8bull;
        if (static_cast<std::uint64_t>(index) < n) return begin + static_cast<std::uint64_t>(index) * 0x118;
    }
    ThrowMsg(GB462_MSG(0x140cafd70));  // "Accessory metadata storage unavailable or invalidated"
}

}  // namespace gt::world

GB_HOOK(0x1407a3110, gt::world::RenderVectors_Destroy_3110)
GB_HOOK(0x1407a31b0, gt::world::RenderVectors_Destroy_31b0)
GB_HOOK(0x1407a3250, gt::world::RenderVectors_Destroy_3250)
GB_HOOK(0x1407a32f0, gt::world::RenderVectors_Destroy_32f0)
GB_HOOK(0x1407a3390, gt::world::RenderUpdateOwner)
GB_HOOK(0x1407a3450, gt::world::RenderUpdateAppCheck)
GB_HOOK(0x1407a34c0, gt::world::CameraOwner)
GB_HOOK(0x1407a3530, gt::world::CollisionGameLogic)
GB_HOOK(0x1407a3590, gt::world::CollisionLocalPlayerFields)
GB_HOOK(0x1407a3650, gt::world::EmitterSettingsCopy)
GB_HOOK(0x1407a4170, gt::world::EmissionFloatRng)
GB_HOOK(0x1407a4200, gt::world::EmissionIntRng)
GB_HOOK(0x1407a4280, gt::world::EmissionRangeRng)
GB_HOOK(0x1407a4300, gt::world::EmissionFrameOwner)
GB_HOOK(0x1407a43d0, gt::world::EmissionSmoothing)
GB_HOOK(0x1407a4460, gt::world::RenderObjectInit)
GB_HOOK(0x1407a45a0, gt::world::RenderUpdateTransform)
GB_HOOK(0x1407a48d0, gt::world::RenderUpdateSheet)
GB_HOOK(0x1407a4ad0, gt::world::RenderWorldHueColor)
GB_HOOK(0x1407a4bd0, gt::world::EmitterPulseSourceInvoke)
GB_HOOK(0x1407a4c20, gt::world::EraseTreeB0)
GB_HOOK(0x1407a4eb0, gt::world::EmissionResourceLoad)
GB_HOOK(0x1407a5010, gt::world::RenderPulse)
GB_HOOK(0x1407a5100, gt::world::RenderObjectAnimate)
GB_HOOK(0x1407a5530, gt::world::RenderObjectAnimateTinted)
GB_HOOK(0x1407a55f0, gt::world::RenderObjectBindUpdater)
GB_HOOK(0x1407a5b10, gt::world::EmissionGameTimingPulse)
GB_HOOK(0x1407a5c00, gt::world::RenderPulseUnchecked)
GB_HOOK(0x1407a5c90, gt::world::RenderPulse1000)
GB_HOOK(0x1407a5d20, gt::world::RenderCustomPulse)
GB_HOOK(0x1407a5db0, gt::world::RenderDestructorRelease)
GB_HOOK(0x1407a5e20, gt::world::RenderObjectDestruct)
GB_HOOK(0x1407a6360, gt::world::RenderShutdownCacheClear)
GB_HOOK(0x1407a64a0, gt::world::CopyTree30)
GB_HOOK(0x1407a65a0, gt::world::ViewQuantize)
GB_HOOK(0x1407a6670, gt::world::CameraSpriteDraw6670)
GB_HOOK(0x1407a6a30, gt::world::CameraSpriteDraw6a30)
GB_HOOK(0x1407a6de0, gt::world::CameraSpriteDraw6de0)
GB_HOOK(0x1407a7190, gt::world::AccessoryRendererOwner)
GB_HOOK(0x1407a7250, gt::world::AccessoryMetadataAt)
