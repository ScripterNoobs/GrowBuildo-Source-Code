// Batch gt-0018 (work/batches.json index 17, test/verification harness, gt-app).
//   0x14005efc0  online Connect/Cancel hold-release verification step machine
//   0x14005f2d0  centred caption drawing helper (measure, shadow, text)
//   0x14005f470  submit the connection form: build LoginConfig, move it, 0x14012d5c0
// 0x140056990 (34 KB world-entry verification driver) is not converted here,
// see work/manifest/batch_17.json.
//
// App fields used (opaque, by offset):
//   +0x1cc   u32 elapsed ms           +0xe08   i32 menu/connection state
//   +0xdaf8  connection form object   +0xdb30  form widget root (ptr)
//   +0xdb84  i32 (0x1400eeb70 result) +0xdb9c  u8 form initialised
//   +0xdbe8  u8                       +0xdc00  connection controller
//   +0x11424 u32 step index           +0x11428 u32 time of last step
// Translated from the disassembly (rebuild-asm/text/chunks/140056990.asm);
// Hex-Rays dropped the xmm1/xmm2 pointer coordinates of 0x140061ac0 /
// 0x1400ed0b0 and the float arguments of the draw calls.
#include <cstdint>
#include <utility>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_verify.hpp>

// ---- original callees -----------------------------------------------------
extern "C" void sub_140061ac0(void* app, float y, float x);   // pointer release at (xmm1, xmm2)
extern "C" void sub_1400ed0b0(void* app, float y, float x);   // pointer press at (xmm1, xmm2)
extern "C" float sub_1405c47e0(float v);
extern "C" float sub_1405c4810(float v);
extern "C" std::int32_t sub_140154fe0(void* ctl);
extern "C" bool sub_1401540f0(void* ctl);
extern "C" void sub_1401549b0(void* out_string, void* ctl);    // returns std::string by hidden pointer
extern "C" bool sub_140119a40(void* form);
extern "C" void sub_1405c0d60(const char* fmt, ...);           // verification failure log
extern "C" void sub_140305160(const char* fmt, ...);           // log
// std::__cxx11::basic_string<char>::find(const char*, size_type, size_type) const
extern "C" std::int64_t sub_140a3ac60(const void* self, const char* s, std::uint64_t pos,
                                      std::uint64_t n);
// std::__cxx11::basic_string<char>::_M_dispose()
extern "C" void sub_140acf650(void* self);

extern "C" void sub_1405c79c0(void* ctx, float* out_rect, const char* text, std::uint64_t len,
                              float scale);
extern "C" void sub_1405cae20(void* ctx, float y, float x, const void* text, float scale,
                              std::int32_t value_150, void* p0, void* p1);
extern "C" std::uint64_t sub_1405c8e10(void* ctx, float y, float x, const void* text, float scale,
                                       void* p0);

extern "C" void sub_14011d390(void* form, bool flag);
extern "C" gt::LoginConfig sub_14011c7d0(void* form);          // hidden-pointer return
extern "C" void sub_14011c0f0(void* form);
extern "C" void sub_14011cde0(void* form);
extern "C" std::int32_t sub_1400eeb70();
extern "C" void sub_1405f1340(void* root);
extern "C" void sub_1405ed760(void* root, bool flag);
extern "C" void sub_14012d5c0(void* ctl, gt::LoginConfig* config, bool flag);

namespace gt::verify {

namespace {
template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// Context-resolver hook at 0x140dec448..0x140dec460: before every draw call
// the original publishes (kind 3, object) and lets an optional callback
// substitute the object.
using ResolveFn = void* (*)(std::int32_t, void*, std::int32_t, void*);

inline void* ResolveDrawContext(void* object) {
    ResolveFn fn = GB_G(ResolveFn, 0x140dec450);
    GB_G(void*, 0x140dec460) = object;
    GB_G(std::int32_t, 0x140dec458) = 3;
    if (fn != nullptr) {
        void* r = fn(0, object, 3, GB_G(void*, 0x140dec448));
        if (r != nullptr) return r;
    }
    return object;
}
}  // namespace

// 0x14005efc0 (774 bytes).  Returns 0 = running, 1 = passed, -1 = failed
// (eax only), or the non-1 result of 0x140154fe0 in step 3.
std::int32_t sub_14005efc0(void* app) {
    std::uint32_t now = F<std::uint32_t>(app, 0x1cc);
    if (now <= 0x257) return 0;
    std::uint32_t since = now - F<std::uint32_t>(app, 0x11428);
    if (since <= 0x63) return 0;
    std::uint32_t step = F<std::uint32_t>(app, 0x11424);
    if (since <= 0x257 && step == 5) return 0;
    F<std::uint32_t>(app, 0x11428) = now;

    // Pointer position computed before dispatch (xmm2 / xmm1 of the original).
    float x = static_cast<float>(static_cast<std::int32_t>(
                  static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)) * 640.0f)) /
              768.0f;
    float y = static_cast<float>(static_cast<std::int32_t>(
                  static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0)) * 610.0f)) *
              0.0009765625f;

    void* ctl = static_cast<char*>(app) + 0xdc00;
    switch (step) {
        case 0:
            F<std::uint8_t>(app, 0xdbe8) = 0;
            sub_140061ac0(app, y, x);
            F<std::uint32_t>(app, 0x11424) += 1;
            return static_cast<std::int32_t>(step);
        case 1:
            if (F<std::int32_t>(app, 0xe08) == 3) {
                sub_1400ed0b0(app, y, x);
                F<std::uint32_t>(app, 0x11424) += 1;
                return 0;
            }
            sub_1405c0d60("Connect activated before pointer release");
            return -1;
        case 2:
            if (F<std::int32_t>(app, 0xe08) == 4 && sub_1401540f0(ctl)) {
                sub_140305160("Online hold/release into real Connect discovery: PASS");
                F<std::uint32_t>(app, 0x11424) += 1;
                return 0;
            }
            sub_1405c0d60("Connect release did not open connection page");
            return -1;
        case 3: {
            std::int32_t r = sub_140154fe0(ctl);
            if (r != 1) return r;
            float sx = sub_1405c47e0(640.0f);
            float sy = sub_1405c4810(110.0f);
            sub_140061ac0(app, sy, sx);
            F<std::uint32_t>(app, 0x11424) += 1;
            return 0;
        }
        case 4:
            if (F<std::int32_t>(app, 0xe08) == 4) {
                float sx = sub_1405c47e0(640.0f);
                float sy = sub_1405c4810(110.0f);
                sub_1400ed0b0(app, sy, sx);
                F<std::uint32_t>(app, 0x11424) += 1;
                return 0;
            }
            sub_1405c0d60("Failed connection Cancel activated before release");
            return -1;
        default: {
            if (F<std::int32_t>(app, 0xe08) != 3) {
                sub_1405c0d60("Unavailable connection Cancel did not restore Online");
                return -1;
            }
            alignas(8) unsigned char tree[0x20];  // std::string
            sub_1401549b0(tree, ctl);
            std::int64_t pos = sub_140a3ac60(tree, "root_x", 0, 6);
            sub_140acf650(tree);
            if (pos != -1) {
                sub_1405c0d60("Cancelled connection tree was not cleaned up");
                return -1;
            }
            if (sub_140119a40(static_cast<char*>(app) + 0xdaf8)) {
                sub_140305160(
                    "Unavailable connection Cancel hold/release, cleanup and return to Online: PASS");
                return 1;
            }
            return -1;
        }
    }
}

// 0x14005f2d0 (412 bytes): measure the text (std::string at r8: data, length),
// then draw it centred in a 1024-wide area: shadow at +2,+2 with value 150,
// then the text.  The last draw call's rax is this function's result.
std::uint64_t sub_14005f2d0(void* app, float y, const std::uint64_t* text, float scale) {
    void* obj = static_cast<char*>(app) + 0x2c0;
    float rect[4];
    void* ctx = ResolveDrawContext(obj);
    sub_1405c79c0(ctx, rect, reinterpret_cast<const char*>(text[0]), text[1], scale);
    float left = (1024.0f - (rect[2] - rect[0])) * 0.5f;
    ctx = ResolveDrawContext(obj);
    sub_1405cae20(ctx, 2.0f + left, y + 2.0f, text, scale, 150, nullptr, nullptr);
    ctx = ResolveDrawContext(obj);
    return sub_1405c8e10(ctx, left, y, text, scale, nullptr);
}

// 0x14005f470 (6805 bytes, mostly the inlined LoginConfig move constructor and
// destructors).  No landing pads in the original.
void sub_14005f470(void* app, bool flag) {
    void* form = static_cast<char*>(app) + 0xdaf8;
    if (F<std::int32_t>(app, 0xe08) != 3) {
        F<std::int32_t>(app, 0xe08) = 3;
        sub_14011d390(form, false);
    }
    LoginConfig config = sub_14011c7d0(form);
    if (F<void*>(app, 0xdb30) != nullptr && F<std::uint8_t>(app, 0xdb9c) == 0) {
        sub_14011c0f0(form);
        sub_14011cde0(form);
        F<std::uint8_t>(app, 0xdb9c) = 1;
        F<std::int32_t>(app, 0xdb84) = sub_1400eeb70();
        sub_1405f1340(F<void*>(app, 0xdb30));
        sub_1405ed760(F<void*>(app, 0xdb30), false);
    }
    F<std::int32_t>(app, 0xe08) = 4;
    LoginConfig moved(std::move(config));
    sub_14012d5c0(static_cast<char*>(app) + 0xdc00, &moved, flag);
}

}  // namespace gt::verify

GB_HOOK(0x14005efc0, gt::verify::sub_14005efc0)
GB_HOOK(0x14005f2d0, gt::verify::sub_14005f2d0)
GB_HOOK(0x14005f470, gt::verify::sub_14005f470)
