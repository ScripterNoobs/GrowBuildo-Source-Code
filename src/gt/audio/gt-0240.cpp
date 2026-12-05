// Batch gt-0240 (work/batches.json index 239): gt-app functions at
// 0x140351690..0x140352639, mostly std::function managers/invokers of the
// lambdas created in NativeWorldView::CrossfadeWorldMusic(gt::WorldState&,
// gt::ItemDatabase const&) (names from the typeinfo objects they return).
// Translated from rebuild-asm/text/chunks/14034a660.asm (lines 5477-6500);
// Hex-Rays was used only as a hint (it dropped the size argument of the
// sized operator delete tail calls and the xmm1/xmm2 arguments of the call to
// 0x1405e01a0 in 0x1403524b0).
//
// std::function _M_manager protocol (libstdc++): op 0 = __get_type_info,
// 1 = __get_functor_ptr, 2 = __clone_functor, 3 = __destroy_functor.
// Locally stored, trivially copyable functors: managers whose op 2 copies
// nothing are for empty lambdas (Hex-Rays "inferred" 45-byte variants).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
[[noreturn]] void sub_140b99cb0();                        // std::__throw_bad_function_call

// original code
std::uint8_t sub_140754f10(void* a, std::uint64_t b, void* c);
std::uint64_t sub_1405e01a0(void* tile_map, double xy, double yy, int tile_x, int tile_y,
                            const void* vec_18, int v20, int v24, float v28,
                            const void* vec_sum, int flag_34, int flag_38,
                            std::uint64_t zero, void* zero16);
}

namespace gt::audio {

namespace {

// Manager for an empty, locally stored lambda: get_type_info / get_functor_ptr.
inline std::uint64_t ManageEmpty(void** dest, void* src, int op, const void* ti) {
    if (op == 0) {
        *dest = const_cast<void*>(ti);
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

// Manager for a locally stored 8-byte trivially copyable lambda.
inline std::uint64_t ManageLocal8(void** dest, void** src, int op, const void* ti) {
    if (op == 0) {
        *dest = const_cast<void*>(ti);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

}  // namespace

// 0x140351690: manager, typeinfo pointer loaded from the data slot 0x140d078f0.
std::uint64_t sub_140351690(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d078f0);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// 0x1403516d0: destroy the 65 std::function<> objects (stride 0x20) at
// +0x7e0 .. +0x0, last to first.  Returns the last rax (manager result or 0).
std::uint64_t sub_1403516d0(std::uint8_t* self) {
    using Manager = std::uint64_t (*)(void*, void*, int);
    std::uint64_t r = 0;
    for (int off = 0x7e0; off >= 0; off -= 0x20) {
        Manager m = GB_FIELD(Manager, self, off + 0x10);
        r = reinterpret_cast<std::uint64_t>(m);
        if (m != nullptr) r = m(self + off, self + off, 3);
    }
    return r;
}

// CrossfadeWorldMusic lambda managers (empty functors).
std::uint64_t Mgr_LambdaVoid5(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(const char, 0x140c2d9c0)); }      // 0x140351e50
std::uint32_t Return3() { return 3; }                                                                       // 0x140351e80
std::uint64_t Mgr_LambdaULLFloat1(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(const char, 0x140c2d9d0)); }  // 0x140351e90
std::uint64_t Mgr_LambdaULLStr4U1(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(const char, 0x140c2daa0)); }  // 0x140351ec0
std::uint64_t Mgr_LambdaULL5(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(const char, 0x140c2d9e0)); }       // 0x140351ef0
std::uint64_t Mgr_LambdaVoid4(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(const char, 0x140c2d9f0)); }      // 0x140351f20
std::uint32_t Return5() { return 5; }                                                                                     // 0x140351f50
std::uint64_t Mgr_LambdaInt1(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(const char, 0x140c2da00)); }       // 0x140351f60
std::uint64_t Mgr_LambdaULL4(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(const char, 0x140c2da10)); }       // 0x140351f90
std::uint64_t Mgr_LambdaVoid3(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(const char, 0x140c2da20)); }      // 0x140351fc0
std::uint32_t Return4() { return 4; }                                                                                     // 0x140351ff0
std::uint64_t Mgr_LambdaULL3(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(const char, 0x140c2da90)); }       // 0x140352000
std::uint64_t Mgr_LambdaVoid2(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(const char, 0x140c2da40)); }      // 0x140352030
std::uint32_t Return6() { return 6; }                                                                                     // 0x140352060
std::uint64_t Mgr_LambdaULLFloatFloat1(void** d, void** s, int op) { return ManageLocal8(d, s, op, GB_GP(const char, 0x140c2da80)); }  // 0x140352070

// 0x1403520b0: 2 * (**self != self[1] + 0x148).
std::uint64_t sub_1403520b0(void** self) {
    std::uint64_t cur = *static_cast<std::uint64_t*>(self[0]);
    std::uint64_t ref = reinterpret_cast<std::uint64_t>(self[1]) + 0x148;
    return static_cast<std::uint64_t>(cur != ref) * 2;
}

std::uint64_t Mgr_LambdaVoid1(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(const char, 0x140c2da70)); }      // 0x1403520d0
std::uint32_t Return1() { return 1; }                                                                                     // 0x140352100
std::uint64_t Mgr_LambdaULL1(void** d, void** s, int op) { return ManageLocal8(d, s, op, GB_GP(const char, 0x140c2da60)); }     // 0x140352110

// 0x140352150: manager for a locally stored 16-byte lambda (unsigned long long)#2.
std::uint64_t Mgr_LambdaULL2(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140c2da50);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 16);
    }
    return 0;
}

// 0x140352190 (gb_bound_point_distance): distance between the point (+0x50,+0x54)
// of **self and (*px, *py).
float BoundPointDistance(void*** self, void* /*unused*/, const float* px, const float* py) {
    std::uint8_t* obj = static_cast<std::uint8_t*>(**self);
    float dx = GB_FIELD(float, obj, 0x50) - *px;
    float dy = GB_FIELD(float, obj, 0x54) - *py;
    return __builtin_sqrtf(dx * dx + dy * dy);
}

std::uint64_t Mgr_LambdaULLInt1(void** d, void** s, int op) { return ManageLocal8(d, s, op, GB_GP(const char, 0x140c2da30)); }      // 0x1403521c0
std::uint64_t Mgr_LambdaULLStr1(void** d, void** s, int op) { return ManageLocal8(d, s, op, GB_GP(const char, 0x140c2d9b0)); }      // 0x140352200
std::uint64_t Mgr_LambdaRenderVariant1(void** d, void** s, int op) { return ManageLocal8(d, s, op, GB_GP(const char, 0x140c2d990)); }  // 0x140352240
std::uint64_t Mgr_LambdaVoid6(void** d, void** s, int op) { return ManageLocal8(d, s, op, GB_GP(const char, 0x140c2d980)); }        // 0x140352280
std::uint64_t Mgr_LambdaFloat1(void** d, void** s, int op) { return ManageLocal8(d, s, op, GB_GP(const char, 0x140c2d970)); }       // 0x1403522c0
// NativeLegalMenu::OpenPopup(Link const&)::{lambda(Entity*)#1} manager.
std::uint64_t Mgr_LegalMenuOpenPopupEntity1(void** d, void** s, int op) { return ManageLocal8(d, s, op, GB_GP(const char, 0x140c2d7a0)); }  // 0x140352300

// 0x140352340: bound member-function-pointer call: {ptr, adj, obj}; obj += adj;
// virtual when ptr is odd (vtable offset + 1).  Tail call in the original:
// rdx and r9 pass through unchanged, r8 = rcx = the adjusted object.
std::uint64_t BoundMemFnCall(std::uint64_t* self, std::uint64_t a2, std::uint64_t /*a3*/, std::uint64_t a4) {
    using Fn = std::uint64_t (*)(void*, std::uint64_t, void*, std::uint64_t);
    std::uint64_t fn = self[0];
    std::uint8_t* obj = reinterpret_cast<std::uint8_t*>(self[1] + self[2]);
    if (fn & 1) fn = *reinterpret_cast<std::uint64_t*>(*reinterpret_cast<std::uint64_t*>(obj) + fn - 1);
    return reinterpret_cast<Fn>(fn)(obj, a2, obj, a4);
}

// 0x140352360: **self = 0, returns *self.
std::uint64_t* ClearPointee(std::uint64_t** self) {
    std::uint64_t* p = *self;
    *p = 0;
    return p;
}

// 0x140352370 / 0x140352380: bare `ret` (1-2 bytes before the next entry, not
// patchable, so not hooked).
void Nullsub_140352370() {}
void Nullsub_140352380() {}

// 0x140352390: bounds-checked element of a vector<T> (sizeof(T) == 0x118)
// whose begin/end live at +0x8/+0x10 of *self; index read as i32.
void* VectorElem118(std::uint8_t** self, void* /*unused*/, const std::uint32_t* index) {
    std::uint32_t idx = *index;
    if (static_cast<std::int32_t>(idx) < 0) return nullptr;
    std::uint8_t* vec = *self;
    std::uint8_t* begin = GB_FIELD(std::uint8_t*, vec, 0x8);
    std::uint8_t* end = GB_FIELD(std::uint8_t*, vec, 0x10);
    std::int64_t diff = reinterpret_cast<std::int64_t>(end) - reinterpret_cast<std::int64_t>(begin);
    std::uint64_t count = static_cast<std::uint64_t>(diff >> 3) * 0xAF8AF8AF8AF8AF8Bull;
    if (static_cast<std::uint64_t>(idx) >= count) return nullptr;
    return begin + static_cast<std::uint64_t>(idx) * 0x118;
}

// 0x1403523e0 / 0x1403523f0: operator delete(p, 0x18) (tail call).
void Delete18_a(void* p) { sub_140af1ff0(p, 0x18); }
void Delete18_b(void* p) { sub_140af1ff0(p, 0x18); }

// 0x140352400: manager for the heap-stored 24-byte lambda
// (unsigned long long, std::string const&)#2.
std::uint64_t Mgr_LambdaULLStr2(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140c2d9a0);
        return 0;
    }
    switch (op) {
    case 1:
        *dest = *src;
        break;
    case 2: {
        std::uint8_t* from = static_cast<std::uint8_t*>(*src);
        std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(24));
        std::memcpy(p, from, 16);
        std::memcpy(p + 16, from + 16, 8);
        *dest = p;
        break;
    }
    case 3:
        if (*dest != nullptr) sub_140af1ff0(*dest, 24);
        break;
    default:
        break;
    }
    return 0;
}

// 0x140352490: invoker: sub_140754f10(arg, *captured, arg2) -> bool.
std::uint64_t Invoke_140754f10(std::uint64_t* self, void* a2, void* a3) {
    return sub_140754f10(a2, *self, a3);
}

// 0x1403524b0: invoker: forwards a tile request to 0x1405e01a0 and counts
// outcomes in the captured stats object (+0xc0 null map, +0xc4 out of range,
// +0xd0 dispatched).
std::uint64_t Invoke_1405e01a0(std::uint8_t** self, std::uint8_t* req) {
    std::uint8_t* map = GB_FIELD(std::uint8_t*, req, 0x0);
    if (map == nullptr) {
        GB_FIELD(std::int32_t, *self, 0xc0) += 1;
        return reinterpret_cast<std::uint64_t>(*self);
    }
    std::int32_t tx = GB_FIELD(std::int32_t, req, 0x8);
    std::int32_t ty;
    if (tx < 0 || (ty = GB_FIELD(std::int32_t, req, 0xc)) < 0 ||
        tx >= GB_FIELD(std::int32_t, map, 0x74) || ty >= GB_FIELD(std::int32_t, map, 0x78)) {
        GB_FIELD(std::int32_t, *self, 0xc4) += 1;
        ty = GB_FIELD(std::int32_t, req, 0xc);
        tx = GB_FIELD(std::int32_t, req, 0x8);
    }
    std::int32_t f38 = GB_FIELD(std::int32_t, req, 0x38);
    std::int32_t f34 = GB_FIELD(std::int32_t, req, 0x34);
    std::uint64_t xy_bits;
    std::memcpy(&xy_bits, req + 0x10, 8);
    std::uint64_t v18;
    std::memcpy(&v18, req + 0x18, 8);
    float f28 = GB_FIELD(float, req, 0x28);
    std::int32_t f24 = GB_FIELD(std::int32_t, req, 0x24);
    float s0 = GB_FIELD(float, req, 0x2c) + GB_FIELD(float, req, 0x10);
    float s1 = GB_FIELD(float, req, 0x30) + GB_FIELD(float, req, 0x14);
    std::int32_t f20 = GB_FIELD(std::int32_t, req, 0x20);

    // xmm1 = {x, y} (movq), xmm2 = {y, y} (shufps 0xe5).
    std::uint32_t y_bits = static_cast<std::uint32_t>(xy_bits >> 32);
    std::uint64_t yy_bits = (static_cast<std::uint64_t>(y_bits) << 32) | y_bits;
    double xy, yy;
    std::memcpy(&xy, &xy_bits, 8);
    std::memcpy(&yy, &yy_bits, 8);

    alignas(16) std::uint64_t zero16[2] = {0, 0};
    float sum[2] = {s0, s1};
    std::uint64_t vec18 = v18;
    sub_1405e01a0(map, xy, yy, tx, ty, &vec18, f20, f24, f28, sum,
                  f34 != 0 ? 1 : 0, f38 != 0 ? 1 : 0, 0, zero16);
    GB_FIELD(std::int32_t, *self, 0xd0) += 1;
    return reinterpret_cast<std::uint64_t>(*self);
}

// 0x1403525f0: invoker: calls the std::function<R(u16, u8)> stored at
// +0x1a0 of the captured object with copies of the two arguments.
std::uint64_t Invoke_Fn1a0(std::uint8_t** self, const std::uint16_t* a, const std::uint8_t* b) {
    using Invoker = std::uint64_t (*)(void*, std::uint16_t*, std::uint8_t*);
    std::uint8_t vb = *b;
    std::uint16_t va = *a;
    std::uint8_t* obj = *self;
    if (GB_FIELD(void*, obj, 0x1b0) == nullptr) sub_140b99cb0();
    return GB_FIELD(Invoker, obj, 0x1b8)(obj + 0x1a0, &va, &vb);
}

}  // namespace gt::audio

GB_HOOK(0x140351690, gt::audio::sub_140351690)
GB_HOOK(0x1403516d0, gt::audio::sub_1403516d0)
GB_HOOK(0x140351e50, gt::audio::Mgr_LambdaVoid5)
GB_HOOK(0x140351e80, gt::audio::Return3)
GB_HOOK(0x140351e90, gt::audio::Mgr_LambdaULLFloat1)
GB_HOOK(0x140351ec0, gt::audio::Mgr_LambdaULLStr4U1)
GB_HOOK(0x140351ef0, gt::audio::Mgr_LambdaULL5)
GB_HOOK(0x140351f20, gt::audio::Mgr_LambdaVoid4)
GB_HOOK(0x140351f50, gt::audio::Return5)
GB_HOOK(0x140351f60, gt::audio::Mgr_LambdaInt1)
GB_HOOK(0x140351f90, gt::audio::Mgr_LambdaULL4)
GB_HOOK(0x140351fc0, gt::audio::Mgr_LambdaVoid3)
GB_HOOK(0x140351ff0, gt::audio::Return4)
GB_HOOK(0x140352000, gt::audio::Mgr_LambdaULL3)
GB_HOOK(0x140352030, gt::audio::Mgr_LambdaVoid2)
GB_HOOK(0x140352060, gt::audio::Return6)
GB_HOOK(0x140352070, gt::audio::Mgr_LambdaULLFloatFloat1)
GB_HOOK(0x1403520b0, gt::audio::sub_1403520b0)
GB_HOOK(0x1403520d0, gt::audio::Mgr_LambdaVoid1)
GB_HOOK(0x140352100, gt::audio::Return1)
GB_HOOK(0x140352110, gt::audio::Mgr_LambdaULL1)
GB_HOOK(0x140352150, gt::audio::Mgr_LambdaULL2)
GB_HOOK(0x140352190, gt::audio::BoundPointDistance)
GB_HOOK(0x1403521c0, gt::audio::Mgr_LambdaULLInt1)
GB_HOOK(0x140352200, gt::audio::Mgr_LambdaULLStr1)
GB_HOOK(0x140352240, gt::audio::Mgr_LambdaRenderVariant1)
GB_HOOK(0x140352280, gt::audio::Mgr_LambdaVoid6)
GB_HOOK(0x1403522c0, gt::audio::Mgr_LambdaFloat1)
GB_HOOK(0x140352300, gt::audio::Mgr_LegalMenuOpenPopupEntity1)
GB_HOOK(0x140352340, gt::audio::BoundMemFnCall)
GB_HOOK(0x140352360, gt::audio::ClearPointee)
GB_HOOK(0x140352390, gt::audio::VectorElem118)
GB_HOOK(0x1403523e0, gt::audio::Delete18_a)
GB_HOOK(0x1403523f0, gt::audio::Delete18_b)
GB_HOOK(0x140352400, gt::audio::Mgr_LambdaULLStr2)
GB_HOOK(0x140352490, gt::audio::Invoke_140754f10)
GB_HOOK(0x1403524b0, gt::audio::Invoke_1405e01a0)
GB_HOOK(0x1403525f0, gt::audio::Invoke_Fn1a0)
