// Batch gt-0350 (work/batches.json index 349): 0x140584610 .. 0x14058510b.
//
//   0x140584610  native Lua dialog render pass of the dialog render component
//                (same component as ClientLuaDialogRenderComponent_gt-0352.cpp):
//                locks the component's weak_ptr (+0x98/+0xa0), checks the
//                visibility predicate std::function<bool()> (+0x178 of the
//                dialog at +0x1f0) and the opacity std::function<float()>
//                (+0x1d8), throws std::invalid_argument("native dialog opacity
//                must be finite") for a non-finite opacity, draws the dialog
//                items through 0x140582870 (once unclipped, once inside a GL
//                scissor box built from the GL viewport), and draws a
//                scrollbar track/thumb (0x1405c56b0) when the content zoom
//                (+0x1d0) exceeds 1.0.  std::exception / anything else is
//                reported via 0x1405803e0 ("nonstandard native dialog
//                rendering failure").
//   0x140585030  lambda: locks the weak_ptr and clears the pending image fields
//                (+0x90/+0xa0/+0x98) of record [index] (owner+0x200, stride 0xb0).
//
// Translated from rebuild-asm/text/chunks/140579270.asm (lines 9491..10060),
// Hex-Rays only as a guide; try range / landing pads from the LSDA
// (gb-analysis-scratch/b349/lsda.py): the try block starts at the predicate
// call (0x1405847c1); the scissor restore object is live only from the second
// item-render call (landing pad 0x140584f89 -> 0x140b80c40).
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <cstring>
#include <exception>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_349_types.hpp"

// catch (const std::exception&): same linkonce replica of
// __cxxabiv1::__class_type_info's vtable as src/gt/testharness/gt-0239.cpp
// (slots point at the ORIGINAL members, original vtable at 0x140d10e70);
// libsupc++ compares type_info by name, so the handler matches the original
// std::exception typeinfo (0x140ba6cc0) used by the original LSDA.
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

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
void sub_140ac6080(void* exc, const char* what);                      // std::invalid_argument(const char*)
void sub_140ac61e0(void* exc);                                        // ~invalid_argument()
void sub_1400057b0(void* ctrl);                  // _Sp_counted_base::_M_release
void sub_140077ce0(void* ctrl);                  // _Sp_counted_base::_M_release_last_use_cold

// game / Proton
bool sub_1406bda60(void* p, std::uint64_t v) noexcept;  // (no call-site entry in the LSDA)
double* sub_1405faaa0(void* out, void* ent);
float* sub_140001db0(void* vlist);                      // VariantList[0] vec2
double* sub_1405fa930(void* out, void* ent);
void* sub_140008d50();                                  // GetApp
int sub_1405bf190();
double sub_14058da70();                                 // dialog UI scale
char sub_140582870(void* ctx, std::uint64_t first, std::uint64_t last, float* origin, float* size,
                   void* clip);                         // draw dialog items [first, last)
void sub_14049fd00(void* obj);
void sub_1402c9270(void* obj);
double* sub_1406b1f10(double* out, void* layout, void* obj, double x, double y, double scale);
void sub_1405e3160();
void sub_1405c56b0(void* rect, std::uint32_t color);    // fill rect
void sub_1405803e0(void* dialog, const char* what) noexcept;  // report rendering failure
}

namespace gt::dialogs {
namespace {

using u8 = std::uint8_t;
using i32 = std::int32_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

using GlIsEnabledFn = unsigned char (*)(u32);
using GlGetIntegervFn = void (*)(u32, i32*);
using GlCapFn = void (*)(u32);
using GlScissorFn = void (*)(i32, i32, i32, i32);

// Releases the locked shared reference on every exit (tail jmp 0x1400057b0 /
// landing pad 0x140585014).
struct SharedRelease {
    void* ctrl;
    ~SharedRelease() { sub_1400057b0(ctrl); }
};

struct ScissorState {
    unsigned char enabled;
    i32 box[4];
};

// GL scissor restore (inlined at 0x140584e8e, out-of-line 0x140b80c40).
struct ScissorRestore {
    ScissorState* s;
    ~ScissorRestore() {
        GB_G(GlScissorFn, 0x140df4ec8)(s->box[0], s->box[1], s->box[2], s->box[3]);
        if (s->enabled != 0)
            GB_G(GlCapFn, 0x140df4e08)(0xc11);
        else
            GB_G(GlCapFn, 0x140df4de8)(0xc11);
    }
};

inline u64 ItemCount(const u8* self, std::ptrdiff_t begin_off) {
    std::int64_t bytes = GB_FIELD(std::int64_t, self, begin_off + 8) - GB_FIELD(std::int64_t, self, begin_off);
    return static_cast<u64>(bytes >> 5) * 0xf0f0f0f0f0f0f0f1ull;  // / 0x220
}

inline float MinSs(float a, float b) { return a < b ? a : b; }  // minss a, b

inline u32 PackColor(u32 a, u32 orv, u32 orlow) {
    u32 c = a | orv;
    u32 lo = (a & 0xff00ffu) | orlow;
    return ((c >> 24) << 8) + lo + ((c >> 8) << 24);
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x140584610
void sub_140584610(u8* self, void* vlist) {
    u8* ctrl = GB_FIELD(u8*, self, 0xa0);
    GB_FIELD(u64, self, 0x228) += 1;
    GB_FIELD(u64, self, 0x220) = 0;
    if (ctrl == nullptr) return;
    i32* use = reinterpret_cast<i32*>(ctrl + 0x8);
    i32 cur = __atomic_load_n(use, __ATOMIC_RELAXED);
    for (;;) {
        if (cur == 0) return;
        if (__atomic_compare_exchange_n(use, &cur, cur + 1, false, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) break;
    }
    if (cur == 0x7fffffff) __builtin_trap();  // ud2
    SharedRelease release{ctrl};

    if (__atomic_load_n(use, __ATOMIC_RELAXED) == 0) return;
    void* target = GB_FIELD(void*, self, 0x98);
    if (vlist == nullptr || target == nullptr) return;
    if (!sub_1406bda60(target, GB_FIELD(u64, self, 0xa8))) return;
    u8* dlg = GB_FIELD(u8*, self, 0x1f0);
    if (GB_FIELD(u8, dlg, 0x218) != 0) return;

    try {
        if (GB_FIELD(u64, dlg, 0x188) != 0) {
            using PredFn = bool (*)(void*);
            if (!GB_FIELD(PredFn, dlg, 0x190)(dlg + 0x178)) return;
            dlg = GB_FIELD(u8*, self, 0x1f0);
        }
        float opacity;
        if (GB_FIELD(u64, dlg, 0x1e8) == 0) {
            opacity = 1.0f;
        } else {
            using OpacityFn = float (*)(void*);
            float r = GB_FIELD(OpacityFn, dlg, 0x1f0)(dlg + 0x1d8);
            if (!(std::fabs(r) <= 3.4028234663852886e+38f)) {
                void* exc = sub_140af2120(0x10);
                try {
                    sub_140ac6080(exc, GB_GP(const char, 0x140c83c98));  // "native dialog opacity must be finite"
                } catch (...) {
                    sub_140af2410(exc);
                    throw;
                }
                sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
            }
            if (1.0f > r) {
                if (!(r > 0.0f)) return;
                opacity = r;
            } else {
                opacity = 1.0f;
            }
        }

        alignas(16) float opac_slot = opacity;  // rsp+0x5c
        alignas(16) float base[4] = {};         // rsp+0x110
        sub_1405faaa0(base, GB_FIELD(void*, self, 0x38));
        const float* vp = sub_140001db0(vlist);
        alignas(16) float pos[2];               // rsp+0x70
        pos[0] = base[0] + vp[0];
        pos[1] = base[1] + vp[1];
        alignas(16) float org[4];               // rsp+0x78
        sub_1405fa930(org, GB_FIELD(void*, self, 0x38));

        u8* app = static_cast<u8*>(sub_140008d50());
        u32 tick_u;
        if (sub_1405bf190() != 0)
            tick_u = GB_FIELD(u32, app, 0x1d4);
        else
            tick_u = GB_FIELD(u32, app, 0x1cc);
        u64 tick = tick_u;                                    // rsp+0x68
        u32 dt = tick_u - GB_FIELD(u32, self, 0x218);         // rsp+0x58
        double scale;                                         // rsp+0x60
        if (GB_FIELD(double, self, 0x1a0) > 0.0)
            scale = sub_14058da70();
        else
            scale = 1.0;

        b349::DialogDrawContext ctx;                          // rsp+0xd0
        ctx.self = self;
        ctx.layout = self + 0xf8;
        ctx.scale = &scale;
        ctx.opacity = &opac_slot;
        ctx.dt = &dt;
        ctx.origin2 = org;
        ctx.pos = pos;
        ctx.tick = &tick;
        sub_140582870(&ctx, 0, ItemCount(self, 0x100), pos, org, nullptr);

        if (GB_FIELD(u8, self, 0x1a8) == 0) return;

        double oy = static_cast<double>(org[1]);
        double ox = static_cast<double>(org[0]);
        double sc = scale;
        alignas(16) double box[4];                            // rsp+0xb0
        {
            alignas(16) u8 obj[0x220];                        // rsp+0x110
            sub_14049fd00(obj);
            std::memcpy(obj + 0x88, self + 0x1b0, 0x10);
            std::memcpy(obj + 0x98, self + 0x1c0, 0x10);
            try {
                sub_1406b1f10(box, self + 0xf8, obj, ox, oy, sc);
            } catch (...) {
                sub_1402c9270(obj);
                throw;
            }
            sub_1402c9270(obj);
        }

        float left = pos[0] + static_cast<float>(box[0]);
        float width = static_cast<float>(box[2]);
        double zoom = GB_FIELD(double, self, 0x1d0);
        float height = static_cast<float>(box[3]);
        float top = pos[1] + static_cast<float>(box[1]);
        float bottom = top + height;
        float right = left + width;
        alignas(16) float clip[4] = {left, top, right, bottom};  // rsp+0x80
        sub_1405e3160();

        ScissorState st;                                      // rsp+0x110
        st.enabled = 0;
        std::memset(st.box, 0, sizeof(st.box));
        st.enabled = GB_G(GlIsEnabledFn, 0x140df4e58)(0xc11);
        GlGetIntegervFn get_iv = GB_G(GlGetIntegervFn, 0x140df4e38);
        get_iv(0xc10, st.box);
        alignas(16) i32 view[4] = {0, 0, 0, 0};               // rsp+0xa0
        get_iv(0xba2, view);
        double sx = static_cast<double>(view[2]) /
                    static_cast<double>(static_cast<float>(*GB_G(i32*, 0x140d099a0)));
        double sy = static_cast<double>(view[3]) /
                    static_cast<double>(static_cast<float>(*GB_G(i32*, 0x140d099b0)));
        i32 x0 = view[0];
        i32 sx0 = x0 + static_cast<i32>(std::floor(static_cast<double>(left) * sx));
        i32 sx1 = x0 + static_cast<i32>(std::ceil(static_cast<double>(right) * sx));
        i32 ybase = view[3] + view[1];
        i32 sy0 = ybase - static_cast<i32>(std::ceil(static_cast<double>(bottom) * sy));
        i32 sy1 = ybase - static_cast<i32>(std::floor(static_cast<double>(top) * sy));
        if (st.enabled != 0) {
            if (sx0 < st.box[0]) sx0 = st.box[0];
            if (sx1 > st.box[0] + st.box[2]) sx1 = st.box[0] + st.box[2];
            if (sy0 < st.box[1]) sy0 = st.box[1];
            i32 lim = st.box[1] + st.box[3];
            if (sy1 <= lim) lim = sy1;
            sy1 = lim;
        }
        GB_G(GlCapFn, 0x140df4e08)(0xc11);
        i32 h = sy1 - sy0;
        if (h < 0) h = 0;
        i32 w = sx1 - sx0;
        if (w < 0) w = 0;
        float scaled_h = static_cast<float>(zoom) * height;
        GB_G(GlScissorFn, 0x140df4ec8)(sx0, sy0, w, h);

        {
            ScissorRestore restore{&st};
            float scroll = (scaled_h - height) * GB_FIELD(float, self, 0x230);
            alignas(16) float size[2] = {width, scaled_h};             // rsp+0x90
            alignas(16) float offs[2] = {left, top - scroll};          // rsp+0xa0
            sub_140582870(&ctx, ItemCount(self, 0x100), ItemCount(self, 0x1d8), offs, size, clip);
            sub_1405e3160();

            if (GB_FIELD(double, self, 0x1d0) > 1.0) {
                float span_h = bottom - top;
                float span_w = right - left;
                float c3 = static_cast<float>(3.0 * scale);
                float c6 = static_cast<float>(scale * 6.0);
                float inset = MinSs(MinSs(span_h, span_w) * 0.1f, c3);
                float r_in = right - inset;
                float b_in = bottom - inset;
                float t_in = inset + top;
                float bar_w = MinSs(span_w * 0.1f, c6);
                float track_c = 176.0f * opac_slot + 0.5f;
                float bar_x = r_in - bar_w;
                alignas(16) float track[4] = {bar_x, t_in, r_in, b_in};   // rsp+0x90
                u32 a1 = static_cast<u32>(static_cast<std::int64_t>(track_c));
                sub_1405c56b0(track, PackColor(a1, 0x345e6800u, 0x5e0000u));

                float thumb_c = 221.0f * opac_slot + 0.5f;
                float track_h = b_in - t_in;
                u32 a2 = static_cast<u32>(static_cast<std::int64_t>(thumb_c));
                float thumb_h = static_cast<float>(static_cast<double>(track_h) / GB_FIELD(double, self, 0x1d0));
                float thumb_y = (track_h - thumb_h) * GB_FIELD(float, self, 0x230) + t_in;
                alignas(16) float thumb[4] = {bar_x, thumb_y, r_in, thumb_h + thumb_y};  // rsp+0xa0
                sub_1405c56b0(thumb, PackColor(a2, 0x87b5bd00u, 0xb50000u));
            }
        }
    } catch (const std::exception& e) {
        void* d = GB_FIELD(void*, self, 0x1f0);
        sub_1405803e0(d, e.what());
    } catch (...) {
        // "nonstandard native dialog rendering failure"
        sub_1405803e0(GB_FIELD(void*, self, 0x1f0), GB_GP(const char, 0x140c83cf8));
    }
}

// ---------------------------------------------------------------------------
// 0x140585030: lambda - clear the pending image fields of record [index]
void sub_140585030(b349::DialogRecordClosure* c) {
    u8* ctrl = c->ctrl;
    if (ctrl == nullptr) return;
    i32* use = reinterpret_cast<i32*>(ctrl + 0x8);
    i32 cur = __atomic_load_n(use, __ATOMIC_RELAXED);
    for (;;) {
        if (cur == 0) return;
        if (__atomic_compare_exchange_n(use, &cur, cur + 1, false, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) break;
    }
    if (cur == 0x7fffffff) __builtin_trap();  // ud2

    if (__atomic_load_n(use, __ATOMIC_RELAXED) != 0) {
        u8* owner = c->owner;
        if (owner != nullptr) {
            u8* recs = GB_FIELD(u8*, owner, 0x200);
            GB_FIELD(u64, recs + c->index * 0xb0, 0x90) = 0;
            GB_FIELD(u64, recs + c->index * 0xb0, 0xa0) = 0;
            GB_FIELD(u64, recs + c->index * 0xb0, 0x98) = 0;
        }
    }
    // _Sp_counted_base::_M_release (inlined)
    if (GB_FIELD(u64, ctrl, 0x8) == 0x100000001ull) {
        GB_FIELD(u64, ctrl, 0x8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);  // _M_dispose
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);  // _M_destroy
    } else if (__atomic_sub_fetch(use, 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

}  // namespace gt::dialogs

GB_HOOK(0x140584610, gt::dialogs::sub_140584610)
GB_HOOK(0x140585030, gt::dialogs::sub_140585030)
