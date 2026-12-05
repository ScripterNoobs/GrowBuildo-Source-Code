// pr-0064 (batch index 63): proton-sdk-engine origin, no matching upstream file.
//
// 0x140110cd0 (17400 bytes): one step of the Options-screen input self test
//   ("Options input verification failed: %s" / "Keyboard Controls
//   verification: %s").  Called repeatedly; returns 0 (keep going), 1 (all
//   checks passed) or -1 (a check failed, the reason was logged).
//
//   State (self = options screen object):
//     +0x5b0  knob sub-step (0..0x48), +0x5ac  main step (0..0x1f),
//     +0x5b4  keyboard-controls sub-step, +0x574 last step tick,
//     +0x5d8  current pointer position (Vec2f), +0x5e0 scroll position at press.
//
// Translation notes (checked against the disassembly, Hex-Rays had 119 warnings):
//  * std::string temporaries are the original out-of-line instances
//    (ctor 0x140075c40, _M_dispose 0x140acf650); disposal points follow the
//    binary.  The Str slots below dispose on unwinding like the landing pads.
//  * Variant::GetFloat/GetUINT32/Set are inlined in the binary (type at +0,
//    value at +0x10, onChanged signal at +0x40) and are inlined here too.
//  * All float comparisons follow the comiss/ucomiss + ja/jae/jbe/jp
//    patterns (NaN behaviour), double compares use cvtss2sd as in the binary.
//  * Vec2 sums keep the addps lane order and the explicit "+ 0.0f" of the
//    zero upper lane (it turns -0.0 into +0.0).
//  * The closures at rsp+0x58/+0x60/+0x70 are rebuilt with the same layout:
//    {self}, {self}, {self, &c58, &c60, &byte54}.
#include <bit>
#include <cmath>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

using gt::inventory::CxxString;
using gt::inventory::Vec2f;

extern "C" {
std::uint32_t sub_1400eeb70();                                   // GetTick (ms)
void* sub_140008d50();                                           // GetApp()
void sub_140acf650(void* str);                                   // std::string::_M_dispose
void sub_140075c40(void* str, const char* text);                 // std::string(const char*)
void* sub_1405cfad0(void* db, void* key);                        // VariantDB::GetVar
void* sub_1405cf650(void* db, void* key);                        // VariantDB::GetVarIfExists
void* sub_1405cff00(void* db, void* key);                        // VariantDB::GetFunction
void sub_140088ca0(void* sigImpl, void* variant);                // Variant onChanged signal
void sub_1405c0d60(const char* fmt, ...);                        // LogError
void sub_140305160(const char* msg);                             // LogMsg
Vec2f* sub_1405faaa0(Vec2f* out, void* ent);                     // GetPos2DEntity
Vec2f* sub_1405fa930(Vec2f* out, void* ent);                     // GetSize2DEntity
Vec2f* sub_1405f56d0(Vec2f* out, void* ent);                     // scroll position
void* sub_1405e9310(void* ent, void* name);                      // GetEntityByName
void* sub_1405e98f0(void* ent, void* name);                      // GetComponentByName
void sub_14008d190(void* sig, void* params);                     // FunctionObject signal call
void* sub_1400eeb20(void* variant);                              // Variant::GetEntity
std::uint32_t sub_140001f40(void* variant);                      // Variant::GetUINT32 (outlined)
void sub_140102c90(void* self, float value);
void sub_14010b650(void* closure, void* ent);
Vec2f* sub_14010b5b0(Vec2f* out, void* closure, void* ent);
std::int64_t sub_14010b830(void* closure);
void sub_1400fed50(Vec2f* pos);                                  // pointer press
void sub_1400fecc0(Vec2f* pos);                                  // pointer release
void sub_1400f8fa0(int kind, Vec2f* pos);                        // pointer move
void sub_1405d3270(int type, float x, float y, int finger);
void sub_140071a60(void* app, float wheel);
std::uint8_t sub_140621c50();
float sub_140616260(float x, float y);                           // vector length
void sub_14006b440(void* app);
void sub_1401044c0(void* self, void* name);
void sub_14010ec90(void* self);
void sub_140ad1160(void* str, const char* text);                 // std::string::assign(const char*)
void sub_14010f7b0(void* self, void* text);
void sub_1400fa230();
std::uint8_t sub_140076850(void* str, const char* text);         // operator==(string, const char*)
std::uint8_t sub_140089620(void* a, void* b);                    // operator==(string, string)
void sub_140627e00(void* variant, void* str);                    // Variant::Set(std::string)
void* sub_140101df0(void* outStr, void* self);
void sub_1401098f0(void* self, int arg);
void sub_1405f1340(void* ent);
void sub_1405cf450(void* db);                                    // VariantDB::VariantDB
std::uint8_t sub_1405d0ce0(void* db, void* fileName);            // VariantDB::Load
void sub_1405d7700(void* db);                                    // VariantDB::~VariantDB
std::uint32_t sub_1402e5240(void* db);
void* sub_140001770(void* outStr, std::uint32_t value);          // std::to_string(unsigned)
void* sub_140ad1580(void* str, std::uint64_t pos, const char*);  // std::string::insert
void* sub_140ad27c0(void* dst, void* src);                       // std::string(std::string&&)
void* sub_140ad0ee0(void* str, const char* text);                // std::string::append
void sub_140073d70(void* app, int key);
void sub_14006c660(void* app, int key, int flags);
void* sub_14030d300();
void sub_140101db0(void* self);
std::uint8_t sub_1405f62e0(void* ent);
std::uint8_t sub_140102950(void* self);
void sub_140102a00(void* self, std::uint8_t a, int b);
std::uint32_t sub_140110bd0(void* selfRef);
void* sub_140322750(void* outStr, void* bindings);
void sub_140ad3540(void* dst, void* src);                        // std::string move-assign
void sub_140332850(void* ent);
void sub_140108e60(void* self);
std::uint8_t sub_140332ca0(void* ctx);
void* sub_140327f20(void* outStr, int index);
void sub_140071a80(void* app, int key, int down, int arg);
void sub_14006ccd0(void* app, int key, int arg);
std::uint64_t sub_140a3ac60(void* str, const char* text, std::uint64_t pos, std::uint64_t n);
std::uint8_t sub_140322310(void* bindings, std::uint32_t action, int key, int mods);
void sub_140328170(void* self);
void* sub_140326730(void* outBindings, void* str);
void sub_1400f92e0(void* bindings);
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);           // std::__throw_out_of_range_fmt
}

namespace {

// std::string stack slot; dispose() mirrors the explicit _M_dispose calls,
// the destructor only runs for slots still live during unwinding.
struct Str {
    CxxString s;
    bool live = false;
    void make(const char* text) { sub_140075c40(&s, text); live = true; }
    void adopt() { live = true; }
    void dispose() { live = false; sub_140acf650(&s); }
    ~Str() { if (live) sub_140acf650(&s); }
};

// VariantDB stack slot.
struct DbSlot {
    alignas(16) unsigned char bytes[0x100];
    bool live = false;
    void make() { sub_1405cf450(bytes); live = true; }
    void destroy() { live = false; sub_1405d7700(bytes); }
    ~DbSlot() { if (live) sub_1405d7700(bytes); }
};

inline char* P(void* base, std::uintptr_t off) { return GB_FIELD(char*, base, off); }

// Inlined Variant::GetFloat()
inline float VGetFloat(void* v) {
    if (GB_FIELD(std::int32_t, v, 0x0) == 0) {
        void* sig = GB_FIELD(void*, v, 0x40);
        GB_FIELD(std::int32_t, v, 0x0) = 1;
        GB_FIELD(std::int32_t, v, 0x10) = 0;
        if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
    }
    return GB_FIELD(float, v, 0x10);
}

// Inlined Variant::GetUINT32()
inline std::uint32_t VGetU32(void* v) {
    if (GB_FIELD(std::int32_t, v, 0x0) == 0) {
        void* sig = GB_FIELD(void*, v, 0x40);
        GB_FIELD(std::int32_t, v, 0x0) = 5;
        GB_FIELD(std::int32_t, v, 0x10) = 0;
        if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
    }
    return GB_FIELD(std::uint32_t, v, 0x10);
}

// Inlined Variant::Set(float)
inline void VSetFloat(void* v, float f) {
    void* sig = GB_FIELD(void*, v, 0x40);
    GB_FIELD(std::int32_t, v, 0x0) = 1;
    GB_FIELD(float, v, 0x10) = f;
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
}

// Inlined Variant::Set(uint32)
inline void VSetU32(void* v, std::uint32_t u) {
    void* sig = GB_FIELD(void*, v, 0x40);
    GB_FIELD(std::int32_t, v, 0x0) = 5;
    GB_FIELD(std::uint32_t, v, 0x10) = u;
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
}

inline Vec2f Pos(void* e) { Vec2f v; sub_1405faaa0(&v, e); return v; }
inline Vec2f Size(void* e) { Vec2f v; sub_1405fa930(&v, e); return v; }
inline Vec2f Scroll(void* e) { Vec2f v; sub_1405f56d0(&v, e); return v; }

// GetApp()->m_touchState (+0x9b8)
inline char* TouchState() { return P(sub_140008d50(), 0x9b8); }

inline std::int32_t Fail(const char* why) {
    sub_1405c0d60("Options input verification failed: %s", why);
    return -1;
}
inline std::int32_t FailKb(const char* why) {
    sub_1405c0d60("Keyboard Controls verification: %s", why);
    return -1;
}

}  // namespace

namespace proton {

// 0x140110cd0
std::int32_t OptionsScreen_InputVerificationStep(char* self) {
    Str s90, sb0, sd0, s130;
    DbSlot db;
    alignas(16) unsigned char bindings[0x168];
    void* c58;
    void* c60;
    unsigned char b54;
    void* ctx70[4];
    void* ctxB0[2];
    Vec2f t;

    // knob-step registers
    int n, q, g, ebp, qq;
    char* comp;
    void* slider;
    float target;

    if (GB_FIELD(std::uint32_t, self, 0x5ac) == 0) {
        if (sub_1400eeb70() - GB_FIELD(std::uint32_t, self, 0x560) <= 0x257u) return 0;
        if ((GB_FIELD(std::uint32_t, self, 0x5ac) | GB_FIELD(std::uint32_t, self, 0x5b0)) == 0)
            goto start;
    }
    {
        std::uint32_t dt = sub_1400eeb70() - GB_FIELD(std::uint32_t, self, 0x574);
        std::uint32_t limit = (GB_FIELD(std::int32_t, self, 0x5b0) <= 0x47) ? 60u : 160u;
        if (dt < limit) return 0;
    }
start:
    {
        std::uint32_t now = sub_1400eeb70();
        c60 = self;
        n = GB_FIELD(std::int32_t, self, 0x5b0);
        GB_FIELD(std::uint32_t, self, 0x574) = now;
        c58 = self;
        ctx70[0] = self;
        ctx70[1] = &c58;
        ctx70[2] = &c60;
        ctx70[3] = &b54;
    }
    if (n == 0) {
        if (GB_FIELD(std::uint32_t, self, 0x5ac) == 0) goto initial_checks;
        comp = P(self, 0x520);
        ebp = 0;
        g = 0;
        slider = P(comp, 0x38);
        qq = 0;
        goto knob_release;
    }
dispatch:
    if (n > 0x47) {
        if (n == 0x48) goto last_release;
        goto main_switch;
    }
    // ---- knob drag sequence: 4 sliders x 2 endpoints x (grab, drag, release)
    q = n / 3;
    g = q / 6;
    comp = P(self, 0x520 + static_cast<std::intptr_t>(g) * 8);
    ebp = (q % 6) / 3;
    slider = P(comp, 0x38);
    target = (ebp == 0) ? 0.25f : 0.75f;
    {
        int r = n % 3;
        if (r == 0) {
            qq = q;
            if (q != 0 && GB_FIELD(std::uint8_t, TouchState(), 0x2) != 0)
                return Fail("slider release left pointer down");
            goto knob_release;
        }
        if (r == 1) goto knob_grab;
    }
    // drag: value must follow the pointer delta
    {
        s130.make("progress");
        void* var = sub_1405cfad0(comp + 0x40, &s130);
        float val = VGetFloat(var);
        s130.dispose();
        if (std::fabs(val - target) > 0.001f)
            return Fail("endpoint knob drag did not follow pointer delta");
        if (g == 3) {
            std::int32_t fps = static_cast<std::int32_t>(sub_140001f40(P(self, 0x120)));
            std::int32_t want = static_cast<std::int32_t>(
                GB_FNP(long(float), 0x1409e1548)(210.0f * target + 30.0f));  // lroundf
            std::int32_t d = fps - want;
            std::int32_t nd = -d;
            if (nd >= 0) d = nd;
            if (d > 1) return Fail("Target FPS knob did not update preference");
        }
        Vec2f p = Pos(P(self, 0x190));
        if (sub_140616260(p.x - GB_FIELD(float, self, 0x5e0), p.y - GB_FIELD(float, self, 0x5e4)) > 0.01f)
            return Fail("endpoint knob drag scrolled the page");
        t = GB_FIELD(Vec2f, self, 0x5d8);
        sub_1400fecc0(&t);
        GB_FIELD(std::int32_t, self, 0x5b0) += 1;
        return 0;
    }
knob_grab:
    {
        s130.make("progress");
        void* var = sub_1405cfad0(comp + 0x40, &s130);
        float val = VGetFloat(var);
        s130.dispose();
        if (std::fabs(val - static_cast<float>(ebp)) > 0.001f) return Fail("grabbing knob jumped its value");
        if (slider != GB_FIELD(void*, TouchState(), 0x18))
            return Fail("visible endpoint knob did not capture press");
        Vec2f sz = Size(slider);
        float x = sz.x * ((ebp != 0) ? -0.25f : 0.25f);
        float y = GB_FIELD(float, self, 0x5dc) - 30.0f;
        x = x + GB_FIELD(float, self, 0x5d8);
        GB_FIELD(float, self, 0x5d8) = x;
        GB_FIELD(float, self, 0x5dc) = y;
        t.x = x;
        t.y = y;
        sub_1400f8fa0(2, &t);
        GB_FIELD(std::int32_t, self, 0x5b0) += 1;
        return 0;
    }
knob_release:
    {
        sub_14010b650(&c58, slider);
        s130.make("progress");
        VSetFloat(sub_1405cfad0(comp + 0x40, &s130), static_cast<float>(ebp));
        s130.dispose();
        if (g == 3) {
            std::uint32_t fps = sub_140001f40(P(self, 0x120));
            std::uint32_t want = (static_cast<std::uint32_t>(ebp) < 1u) ? 30u : 240u;
            if (want != fps) return Fail("Target FPS endpoint did not apply");
        }
        int m = qq % 3;
        s130.make("sliderButton");
        void* knob = sub_1400eeb20(sub_1405cfad0(static_cast<char*>(slider) + 0x78, &s130));
        s130.dispose();
        Vec2f sz = Size(knob);
        float ox, oy;
        if (m == 2) {
            oy = 0.4f * sz.y;
            ox = 0.0f;
        } else if (m == 1) {
            ox = 0.4f * sz.x;
            if (ebp == 0) ox = -ox;
            oy = 0.0f;
        } else {
            ox = 0.0f;
            oy = 0.0f;
        }
        Vec2f p68 = Pos(knob);
        Vec2f p90 = Pos(slider);
        Vec2f pb0 = Pos(P(self, 0x190));
        Vec2f pd0 = Pos(P(self, 0x188));
        GB_FIELD(float, self, 0x5d8) = (((pb0.x + pd0.x) + p90.x) + p68.x) + ox;
        GB_FIELD(float, self, 0x5dc) = (((pb0.y + pd0.y) + p90.y) + p68.y) + oy;
        GB_FIELD(Vec2f, self, 0x5e0) = Pos(P(self, 0x190));
        t = GB_FIELD(Vec2f, self, 0x5d8);
        sub_1400fed50(&t);
        GB_FIELD(std::int32_t, self, 0x5b0) += 1;
        return 0;
    }
last_release:
    {
        if (GB_FIELD(std::uint8_t, TouchState(), 0x2) != 0) return Fail("last slider release left pointer down");
        s130.make("progress");
        float d = std::fabs(VGetFloat(sub_1405cfad0(P(self, 0x538) + 0x40, &s130)) - 0.75f);
        s130.dispose();
        if (d > 0.001f) return Fail("slider release changed the dragged value");
        for (std::uintptr_t off = 0x520; off != 0x538; off += 8) {
            char* c = P(self, off);
            s130.make("progress");
            VSetFloat(sub_1405cfad0(c + 0x40, &s130), 1.0f);
            s130.dispose();
        }
        {
            void* var = P(self, 0x120);
            void* sig = GB_FIELD(void*, var, 0x40);
            GB_FIELD(std::int32_t, var, 0x0) = 5;
            GB_FIELD(std::uint32_t, var, 0x10) = 0;
            if (sig != nullptr) {
                sub_140088ca0(GB_FIELD(void*, sig, 0x8), var);
                var = P(self, 0x120);
            }
            if (sub_140001f40(var) != 30) return Fail("Target FPS lower bound did not clamp");
        }
        {
            void* var = P(self, 0x120);
            void* sig = GB_FIELD(void*, var, 0x40);
            GB_FIELD(std::int32_t, var, 0x0) = 5;
            GB_FIELD(std::uint32_t, var, 0x10) = 999;
            if (sig != nullptr) {
                sub_140088ca0(GB_FIELD(void*, sig, 0x8), var);
                var = P(self, 0x120);
            }
            if (sub_140001f40(var) != 240) return Fail("Target FPS upper bound did not clamp");
        }
        {
            char* c = P(self, 0x538);
            s130.make("progress");
            VSetFloat(sub_1405cfad0(c + 0x40, &s130), std::bit_cast<float>(0x3e124925u));
            s130.dispose();
        }
        if (sub_140001f40(P(self, 0x120)) != 60) return Fail("Target FPS did not restore default");
        sub_140102c90(self, 0.0f);
        GB_FIELD(std::int32_t, self, 0x5b0) += 1;
        sub_140305160("Options knobs: all four sliders, min/max, center/outer/lower grabs and "
                      "offset-preserving drag: PASS");
        goto main_switch;
    }
initial_checks:
    if (sub_140621c50() != 0) {
        sd0.make("touch");
        std::uint32_t touch = VGetU32(sub_1405cfad0(self + 0xc8, &sd0));
        if (touch != 0) {
            sd0.dispose();
            return Fail("desktop touch-size slider must start hidden");
        }
        s130.make(GB_G(const char*, 0x140d055d0));  // "touch_movement_scale"
        void* e = sub_1405e9310(P(self, 0x190), &s130);
        if (e != nullptr) {
            s130.dispose();
            sd0.dispose();
            return Fail("desktop touch-size slider must start hidden");
        }
        s130.dispose();
        sd0.dispose();
    }
    {
        static constexpr float kWheel[7] = {-120.0f, -15.0f, -1.0f, 0.0f, 1.0f, 15.0f, 120.0f};
        sub_140102c90(self, 0.5f);
        Vec2f p0 = Scroll(P(self, 0x188));
        float x0 = p0.x;
        for (int i = 0; i < 7; ++i) {
            float w = kWheel[i];
            sub_140071a60(sub_140008d50(), w);
            Vec2f p = Scroll(P(self, 0x188));
            if (!(x0 == p.x) || !(p.y == p0.y)) return Fail("newer SDK wheel moved Options content");
        }
        sub_140102c90(self, 0.0f);
        n = GB_FIELD(std::int32_t, self, 0x5b0);
        goto dispatch;
    }

main_switch:
    switch (GB_FIELD(std::uint32_t, self, 0x5ac)) {
    case 0x0:
    case 0xf: {
        sub_140008d50();
        int* w = GB_G(int*, 0x140d099a0);
        sub_1405d3270(3, static_cast<float>(*w) * 0.9f, 100.0f, 0);
        sub_140008d50();
        sub_1405d3270(3, static_cast<float>(*w) * 0.9f, 400.0f, 0);
        goto next;
    }
    case 0x1: {
        Vec2f p = Pos(P(self, 0x190));
        if (static_cast<double>(std::fabs(p.y)) > 0.01) return Fail("idle cursor moved content");
        void* b = P(P(self, 0x520), 0x38);
        float hx = 0.25f * Size(b).x;
        Vec2f pd0 = Pos(b);
        Vec2f p130 = Pos(P(self, 0x188));
        t.x = (p130.x + pd0.x) + hx;
        t.y = (p130.y + pd0.y) + 0.0f;
        sub_1400fed50(&t);
        goto next;
    }
    case 0x2: {
        s130.make("sfx_vol");
        float d = std::fabs(VGetFloat(sub_1405cfad0(self + 0xc8, &s130)) - 1.0f);
        s130.dispose();
        if (d > 0.001f) return Fail("track press snapped the knob");
        void* k = P(P(self, 0x520), 0x38);
        if (k == GB_FIELD(void*, TouchState(), 0x18)) return Fail("track press captured a slider drag");
        {
            float sx = Size(k).x;
            Vec2f pb0 = Pos(k);
            Vec2f pd0 = Pos(P(self, 0x188));
            t.x = (pd0.x + pb0.x) + sx;
            t.y = (pd0.y + pb0.y) + 0.0f;
            sub_1400f8fa0(2, &t);
        }
        {
            float ox = 0.75f * Size(k).x;
            Vec2f pd0 = Pos(k);
            Vec2f p130 = Pos(P(self, 0x188));
            t.x = (p130.x + pd0.x) + ox;
            t.y = (p130.y + pd0.y) + 0.0f;
            sub_1400f8fa0(2, &t);
        }
        goto next;
    }
    case 0x3: {
        char* vdb = self + 0xc8;
        s130.make("sfx_vol");
        float d = std::fabs(VGetFloat(sub_1405cfad0(vdb, &s130)) - 1.0f);
        s130.dispose();
        if (d > 0.001f) return Fail("drag starting on track changed volume");
        t = GB_FIELD(Vec2f, TouchState(), 0x4);
        sub_1400fecc0(&t);
        {
            char* c = P(self, 0x528);
            s130.make("progress");
            VSetFloat(sub_1405cfad0(c + 0x40, &s130), 0.4f);
            s130.dispose();
        }
        {
            char* c = P(self, 0x530);
            s130.make("progress");
            VSetFloat(sub_1405cfad0(c + 0x40, &s130), 0.6f);
            s130.dispose();
        }
        {
            char* c = P(self, 0x538);
            s130.make("progress");
            VSetFloat(sub_1405cfad0(c + 0x40, &s130), std::bit_cast<float>(0x3f0af8b0u));
            s130.dispose();
        }
        if (sub_140001f40(P(self, 0x120)) != 0x90) return Fail("Target FPS value/label did not update");
        {
            sd0.make("TextRender");
            void* c = sub_1405e98f0(P(self, 0x540), &sd0);
            s130.make("text");
            void* var = sub_1405cfad0(static_cast<char*>(c) + 0x40, &s130);
            std::uint8_t eq = sub_140076850(static_cast<char*>(var) + 0x20, "Target FPS: 144");
            s130.dispose();
            sd0.dispose();
            if (eq == 0) return Fail("Target FPS value/label did not update");
        }
        {
            std::uint8_t shown = GB_FIELD(std::uint8_t, sub_140008d50(), 0x1b9);
            sub_140073d70(sub_140008d50(), 0x66);
            sub_14006c660(sub_140008d50(), 0x66, 0x40);
            sub_140073d70(sub_140008d50(), 0x66);
            sub_14006c660(sub_140008d50(), 0x66, 0x40);
            if (GB_FIELD(std::uint8_t, sub_140008d50(), 0x1b9) != shown)
                return Fail("FPS display toggle did not restore visibility");
        }
        {
            // walk the app's deque of 0x88-byte records (3 per 0x198 buffer)
            char* app = static_cast<char*>(sub_140008d50());
            char* cur = P(app, 0x7c8);
            char* fin = P(app, 0x7e8);
            if (fin == cur) return Fail("FPS display toggle overrode Target FPS");
            char* last = P(app, 0x7d8);
            char* node = P(app, 0x7e0);
            float f = 0.0f;
            for (;;) {
                if (GB_FIELD(std::int32_t, cur, 0x0) == 4) f = GB_FIELD(float, cur, 0x8);
                cur += 0x88;
                if (cur == last) {
                    cur = P(node, 0x8);
                    if (fin == cur) break;
                    node += 8;
                    last = cur + 0x198;
                    continue;
                }
                if (fin == cur) break;
            }
            if (!(f == 144.0f)) return Fail("FPS display toggle overrode Target FPS");
        }
        {
            void* o = sub_14030d300();
            auto fn = GB_VCALL(float(void*), o, 0xe0);
            float v;
            if (reinterpret_cast<void*>(fn) == GB_GP(void, 0x1400f63c0))
                v = GB_FIELD(float, o, 0x60);
            else
                v = fn(o);
            if (std::fabs(v - 0.4f) > 0.001f) return Fail("music/detail callbacks did not apply values");
        }
        {
            s130.make("graphic_detail");
            float v = VGetFloat(sub_1405cfad0(vdb, &s130));
            if (std::fabs(v - 0.6f) > 0.001f) {
                s130.dispose();
                return Fail("music/detail callbacks did not apply values");
            }
            s130.dispose();
        }
        goto next;
    }
    case 0x4: {
        s130.make("sfx_vol");
        float d = std::fabs(VGetFloat(sub_1405cfad0(self + 0xc8, &s130)) - 1.0f);
        s130.dispose();
        if (d > 0.001f) return Fail("track release snapped the knob");
        Vec2f p = Pos(P(self, 0x190));
        if (static_cast<double>(std::fabs(p.y)) > 0.01) return Fail("slider dragged the page");
        s130.make("check_rememberZoom");
        void* e = sub_1405e9310(P(self, 0x190), &s130);
        s130.dispose();
        sub_14010b650(&c58, e);
        s130.make("checked");
        GB_FIELD(std::uint32_t, self, 0x5a8) = VGetU32(sub_1405cfad0(static_cast<char*>(e) + 0x78, &s130));
        s130.dispose();
        sub_14010b5b0(&t, &c60, e);
        sub_1400fed50(&t);
        goto next;
    }
    case 0x5: {
        s130.make("check_rememberZoom");
        void* e = sub_1405e9310(P(self, 0x190), &s130);
        s130.dispose();
        char* edb = static_cast<char*>(e) + 0x78;
        s130.make("checked");
        std::uint32_t checked = VGetU32(sub_1405cfad0(edb, &s130));
        std::uint32_t before = GB_FIELD(std::uint32_t, self, 0x5a8);
        s130.dispose();
        if (before != checked) return Fail("checkbox activated on press");
        s130.make("alpha");
        double d = static_cast<double>(std::fabs(VGetFloat(sub_1405cfad0(edb, &s130)) - 0.5f));
        s130.dispose();
        if (d > 0.01) return Fail("held checkbox did not dim");
        sub_14010b5b0(&t, &c60, e);
        sub_1400fecc0(&t);
        goto next;
    }
    case 0x6: {
        s130.make("rememberZoom");
        std::uint32_t checked = VGetU32(sub_1405cfad0(self + 0xc8, &s130));
        std::uint32_t before = GB_FIELD(std::uint32_t, self, 0x5a8);
        s130.dispose();
        if (before == checked) return Fail("checkbox did not activate on release");
        s130.make("support");
        void* e = sub_1405e9310(P(self, 0x190), &s130);
        s130.dispose();
        sub_14010b650(&c58, e);
        sub_14010b5b0(&t, &c60, e);
        sub_1400fed50(&t);
        goto next;
    }
    case 0x7: {
        if (P(self, 0x170) != nullptr) return Fail("support activated on press");
        s130.make("support");
        void* e = sub_1405e9310(P(self, 0x190), &s130);
        Vec2f p;
        sub_14010b5b0(&p, &c60, e);
        sub_1400fecc0(&p);
        s130.dispose();
        goto next;
    }
    case 0x8: {
        if (P(self, 0x170) == nullptr) return Fail("support release did not open popup");
        sb0.make("color");
        std::uint32_t color = VGetU32(sub_1405cfad0(P(self, 0x1a0) + 0x78, &sb0));
        if (color == 0x9f7d27a0u) {
            sd0.make("RectRender");
            void* c = sub_1405e98f0(P(self, 0x1a0), &sd0);
            s130.make("borderColor");
            std::uint32_t border = VGetU32(sub_1405cfad0(static_cast<char*>(c) + 0x40, &s130));
            if (border == 0xccb887ffu) {
                s130.dispose();
                sd0.dispose();
                sb0.dispose();
                GB_FIELD(std::int32_t, self, 0x5ac) += 1;
                return 0;
            }
            s130.dispose();
            sd0.dispose();
        }
        sb0.dispose();
        return Fail("popup colors differ");
    }
    case 0x9: {
        s130.make("button1");
        void* e = sub_1405e9310(P(self, 0x1a0), &s130);
        s130.dispose();
        Vec2f sz = Size(e);
        float hx = sz.x * 0.5f;
        float hy = sz.y * 0.5f;
        Vec2f pd0 = Pos(e);
        Vec2f p130 = Pos(P(self, 0x1a0));
        t.x = (pd0.x + p130.x) + hx;
        t.y = (pd0.y + p130.y) + hy;
        sub_1400fed50(&t);
        goto next;
    }
    case 0xa: {
        if (GB_FIELD(std::uint8_t, self, 0x57e) == 0) return Fail("Cancel did not activate on press");
        t = GB_FIELD(Vec2f, TouchState(), 0x4);
        sub_1400fecc0(&t);
        s130.make("support");
        sub_1401044c0(self, &s130);
        s130.dispose();
        if (P(self, 0x170) == nullptr || GB_FIELD(std::uint8_t, self, 0x57e) != 0 ||
            P(self, 0xb0) == P(self, 0xb8))
            return Fail("new popup during previous fade");
        s130.make("button1");
        void* e = sub_1405e9310(P(self, 0x1a0), &s130);
        s130.dispose();
        {
            Vec2f sz = Size(e);
            float hx = sz.x * 0.5f;
            float hy = sz.y * 0.5f;
            Vec2f pd0 = Pos(e);
            Vec2f p130 = Pos(P(self, 0x1a0));
            t.x = (p130.x + pd0.x) + hx;
            t.y = (p130.y + pd0.y) + hy;
            sub_1400fed50(&t);
        }
        {
            Vec2f sz = Size(e);
            float hx = sz.x * 0.5f;
            float hy = sz.y * 0.5f;
            Vec2f pd0 = Pos(e);
            Vec2f p130 = Pos(P(self, 0x1a0));
            t.x = (pd0.x + p130.x) + hx;
            t.y = (pd0.y + p130.y) + hy;
            sub_1400fecc0(&t);
        }
        goto next;
    }
    case 0xb: {
        if (P(self, 0x170) != nullptr) return 0;
        if (P(self, 0xb8) != P(self, 0xb0)) return 0;
        s130.make("7");
        void* e = sub_1405e9310(P(self, 0x190), &s130);
        s130.dispose();
        sub_14010b650(&c58, e);
        sub_14010b5b0(&t, &c60, e);
        sub_1400fed50(&t);
        sub_14010b5b0(&t, &c60, e);
        sub_1400fecc0(&t);
        goto next;
    }
    case 0xc: {
        sd0.make("skinColor");
        std::uint32_t skin = VGetU32(sub_1405cfad0(self + 0xc8, &sd0));
        char* vbeg = P(self, 0x548);
        std::int64_t bytes = P(self, 0x550) - vbeg;
        if (bytes <= 0x1c)
            sub_140b99ad0("vector::_M_range_check: __n (which is %zu) >= this->size() (which is %zu)",
                          static_cast<std::uint64_t>(7), static_cast<std::uint64_t>(bytes >> 2));
        if (GB_FIELD(std::uint32_t, vbeg, 0x1c) == skin) {
            s130.make("SkinSelected");
            void* e = sub_1405e9310(P(self, 0x190), &s130);
            if (e != nullptr) {
                s130.dispose();
                sd0.dispose();
                sub_140102c90(self, 0.0f);
                Vec2f sz = Size(P(self, 0x188));
                float ox = sz.x * 0.9f;
                float oy = sz.y * 0.8f;
                Vec2f p = Pos(P(self, 0x188));
                t.x = ox + p.x;
                t.y = oy + p.y;
                sub_1400fed50(&t);
                goto next;
            }
            s130.dispose();
        }
        sd0.dispose();
        return Fail("skin selection or marker failed");
    }
    case 0xd: {
        Vec2f sz = Size(P(self, 0x188));
        float ox = sz.x * 0.9f;
        float oy = sz.y * 0.2f;
        Vec2f p = Pos(P(self, 0x188));
        t.x = ox + p.x;
        t.y = oy + p.y;
        sub_1400f8fa0(2, &t);
        goto next;
    }
    case 0xe: {
        Vec2f p = Scroll(P(self, 0x188));
        if (0.0f >= p.y) return Fail("held drag did not scroll");
        sub_14006b440(sub_140008d50());
        sub_140102c90(self, 0.0f);
        goto next;
    }
    case 0x10: {
        Vec2f p = Pos(P(self, 0x190));
        if (static_cast<double>(std::fabs(p.y)) > 0.01) return Fail("idle cursor moved content after drag");
        s130.make("Parental");
        void* e = sub_1405e9310(P(self, 0x190), &s130);
        s130.dispose();
        sub_14010b5b0(&t, &c60, e);
        sub_1400fed50(&t);
        sub_14010b5b0(&t, &c60, e);
        sub_1400fecc0(&t);
        goto next;
    }
    case 0x11: {
        if (P(self, 0x178) == nullptr) return Fail("Personal Settings did not open");
        if (sub_1400eeb70() - GB_FIELD(std::uint32_t, self, 0x56c) <= 0x257u) return 0;
        sd0.make("pass1");
        void* e = sub_1405e9310(P(self, 0x1b8), &sd0);
        s130.make("InputTextRender");
        void* c = sub_1405e98f0(e, &s130);
        s130.dispose();
        sd0.dispose();
        s130.make("ActivateKeyboard");
        void* fn = sub_1405cff00(static_cast<char*>(c) + 0x40, &s130);
        sub_14008d190(P(fn, 0x18), nullptr);
        s130.dispose();
        s130.make("test-password");
        sub_14010f7b0(self, &s130);
        s130.dispose();
        goto next;
    }
    case 0x12: {
        sub_1400fa230();
        sb0.make("pass1");
        void* e = sub_1405e9310(P(self, 0x1b8), &sb0);
        sd0.make("InputTextRender");
        void* c = sub_1405e98f0(e, &sd0);
        s130.make("text");
        void* var = sub_1405cfad0(static_cast<char*>(c) + 0x40, &s130);
        std::uint8_t eq = sub_140076850(static_cast<char*>(var) + 0x20, "test-password");
        s130.dispose();
        sd0.dispose();
        sb0.dispose();
        if (eq == 0) return Fail("native text input did not reach password field");
        sub_140ad1160(self + 0x588, "OK");
        sub_14010ec90(self);
        if (P(self, 0x178) == nullptr) return Fail("mismatched password was saved");
        s130.make("pass2");
        void* e2 = sub_1405e9310(P(self, 0x1b8), &s130);
        s130.dispose();
        sd0.make("InputTextRender");
        void* c2 = sub_1405e98f0(e2, &sd0);
        s130.make("ActivateKeyboard");
        void* fn = sub_1405cff00(static_cast<char*>(c2) + 0x40, &s130);
        sub_14008d190(P(fn, 0x18), nullptr);
        s130.dispose();
        sd0.dispose();
        s130.make("test-password");
        sub_14010f7b0(self, &s130);
        s130.dispose();
        sub_1400fa230();
        sub_140ad1160(self + 0x588, "OK");
        sub_14010ec90(self);
        goto next;
    }
    case 0x13: {
        if (P(self, 0x178) != nullptr) return Fail("matching password was not saved");
        sub_140101df0(&s130.s, self);
        s130.adopt();
        if (sub_140076850(&s130.s, "test-password") == 0) {
            s130.dispose();
            return Fail("matching password was not saved");
        }
        s130.dispose();
        sub_1401098f0(self, 1);
        sub_1405f1340(P(self, 0x168));
        goto next;
    }
    case 0x14: {
        if (sub_1400eeb70() - GB_FIELD(std::uint32_t, self, 0x56c) <= 0x257u) return 0;
        {
            s90.make("pass1");
            void* e = sub_1405e9310(P(self, 0x1b8), &s90);
            sb0.make("InputTextRender");
            void* c = sub_1405e98f0(e, &sb0);
            sd0.make("text");
            void* var = sub_1405cfad0(static_cast<char*>(c) + 0x40, &sd0);
            s130.make("wrong");
            sub_140627e00(var, &s130);
            s130.dispose();
            sd0.dispose();
            sb0.dispose();
            s90.dispose();
        }
        sub_140ad1160(self + 0x588, "OK");
        sub_14010ec90(self);
        if (P(self, 0x178) == nullptr || GB_FIELD(std::uint8_t, self, 0x580) == 0)
            return Fail("wrong password was accepted");
        {
            s90.make("pass1");
            void* e = sub_1405e9310(P(self, 0x1b8), &s90);
            sb0.make("InputTextRender");
            void* c = sub_1405e98f0(e, &sb0);
            sd0.make("text");
            void* var = sub_1405cfad0(static_cast<char*>(c) + 0x40, &sd0);
            s130.make("test-password");
            sub_140627e00(var, &s130);
            s130.dispose();
            sd0.dispose();
            sb0.dispose();
            s90.dispose();
        }
        sub_140ad1160(self + 0x588, "OK");
        sub_14010ec90(self);
        if (P(self, 0x178) == nullptr || GB_FIELD(std::uint8_t, self, 0x580) != 0)
            return Fail("correct password did not open settings");
        goto next;
    }
    case 0x15: {
        if (sub_1400eeb70() - GB_FIELD(std::uint32_t, self, 0x56c) <= 0x257u) return 0;
        sd0.make("check_swear");
        void* e = sub_1405e9310(P(self, 0x1b8), &sd0);
        s130.make("checked");
        VSetU32(sub_1405cfad0(static_cast<char*>(e) + 0x78, &s130), 0);
        s130.dispose();
        sd0.dispose();
        sub_140ad1160(self + 0x588, "Back");
        sub_14010ec90(self);
        s130.make("swearFilter");
        std::uint32_t swear = VGetU32(sub_1405cfad0(self + 0xc8, &s130));
        s130.dispose();
        if (swear != 1) return Fail("Cancel saved a personal checkbox change");
        goto next;
    }
    case 0x16: {
        if (P(self, 0x180) != nullptr) return 0;
        if (sub_140621c50() != 0) goto keyboard_controls;
        goto after_keyboard;
    }
    case 0x17: {
        if (sub_1400eeb70() - GB_FIELD(std::uint32_t, self, 0x578) <= 0x31fu) return 0;
        if (P(self, 0x168) == nullptr) return Fail("touch controls did not rebuild Options");
        char* vdb = self + 0xc8;
        s130.make("touch");
        std::uint32_t touch = VGetU32(sub_1405cfad0(vdb, &s130));
        if (touch != 1) {
            s130.dispose();
            return Fail("touch controls did not rebuild Options");
        }
        s130.dispose();
        Vec2f sp = Scroll(P(self, 0x188));
        if (sp.y != 0.0f) return Fail("rebuild retained stale scroll state");
        if (sub_140001f40(P(self, 0x120)) != 0x90) return Fail("rebuild lost Target FPS");
        {
            s130.make("progress");
            float v = VGetFloat(sub_1405cfad0(P(self, 0x538) + 0x40, &s130));
            if (std::fabs(v - std::bit_cast<float>(0x3f0af8b0u)) > 0.001f) {
                s130.dispose();
                return Fail("rebuild lost Target FPS");
            }
            s130.dispose();
        }
        s130.make(GB_G(const char*, 0x140d055d0));  // "touch_movement_scale"
        void* scale = sub_1405e9310(P(self, 0x190), &s130);
        s130.dispose();
        s130.make("check_touch");
        void* chkTouch = sub_1405e9310(P(self, 0x190), &s130);
        s130.dispose();
        s130.make("check_enter");
        void* chkEnter = sub_1405e9310(P(self, 0x190), &s130);
        s130.dispose();
        if (scale == nullptr || chkTouch == nullptr || chkEnter == nullptr)
            return Fail("enabled desktop touch-size slider placement or default was incorrect");
        {
            float sy = Pos(scale).y;
            if (Pos(chkTouch).y >= sy)
                return Fail("enabled desktop touch-size slider placement or default was incorrect");
            float sy2 = Pos(scale).y;
            if (sy2 >= Pos(chkEnter).y)
                return Fail("enabled desktop touch-size slider placement or default was incorrect");
        }
        if (sub_1402e5240(vdb) != 100)
            return Fail("enabled desktop touch-size slider placement or default was incorrect");
        sub_14010b650(&c58, scale);
        s130.make("sliderButton");
        void* knob = sub_1400eeb20(sub_1405cfad0(static_cast<char*>(scale) + 0x78, &s130));
        s130.dispose();
        {
            Vec2f p90 = Pos(knob);
            Vec2f pb0 = Pos(scale);
            Vec2f pd0 = Pos(P(self, 0x190));
            Vec2f p130 = Pos(P(self, 0x188));
            float x = ((p130.x + pd0.x) + pb0.x) + p90.x;
            float y = ((p130.y + pd0.y) + pb0.y) + p90.y;
            GB_FIELD(float, self, 0x5d8) = x;
            GB_FIELD(float, self, 0x5dc) = y;
            t.x = x;
            t.y = y;
            sub_1400fed50(&t);
        }
        goto next;
    }
    case 0x18: {
        s130.make(GB_G(const char*, 0x140d055d0));  // "touch_movement_scale"
        void* scale = sub_1405e9310(P(self, 0x190), &s130);
        s130.dispose();
        if (scale == nullptr || scale != GB_FIELD(void*, TouchState(), 0x18))
            return Fail("touch-size slider did not capture its knob");
        sd0.make("Slider");
        void* c = sub_1405e98f0(scale, &sd0);
        s130.make("progress");
        float v = VGetFloat(sub_1405cfad0(static_cast<char*>(c) + 0x40, &s130));
        s130.dispose();
        sd0.dispose();
        float sx = Size(scale).x;
        float y = GB_FIELD(float, self, 0x5dc);
        float x = (0.8f - v) * sx;
        x = x + GB_FIELD(float, self, 0x5d8);
        GB_FIELD(float, self, 0x5d8) = x;
        t.x = x;
        t.y = y;
        sub_1400f8fa0(2, &t);
        goto next;
    }
    case 0x19: {
        s130.make("touch_movement_scale_label");
        void* label = sub_1405e9310(P(self, 0x190), &s130);
        s130.dispose();
        // expected = ("Touch control size: " + std::to_string(115)) + "%"
        sub_140001770(&s130.s, 0x73);
        s130.adopt();
        void* r1 = sub_140ad1580(&s130.s, 0, "Touch control size: ");
        sub_140ad27c0(&sd0.s, r1);
        sd0.adopt();
        void* r2 = sub_140ad0ee0(&sd0.s, "%");
        sub_140ad27c0(&sb0.s, r2);
        sb0.adopt();
        sd0.dispose();
        s130.dispose();
        if (sub_1402e5240(self + 0xc8) == 0x73 && label != nullptr) {
            sd0.make("TextRender");
            void* c = sub_1405e98f0(label, &sd0);
            s130.make("text");
            void* var = sub_1405cfad0(static_cast<char*>(c) + 0x40, &s130);
            if (sub_140089620(static_cast<char*>(var) + 0x20, &sb0.s) != 0) {
                s130.dispose();
                sd0.dispose();
                t = GB_FIELD(Vec2f, self, 0x5d8);
                sub_1400fecc0(&t);
                sb0.dispose();
                goto next;
            }
            s130.dispose();
            sd0.dispose();
        }
        sub_1405c0d60("Options input verification failed: %s",
                      "touch-size drag did not update the preference and label");
        sb0.dispose();
        return -1;
    }
    case 0x1a: {
        db.make();
        if (sub_1405d0ce0(db.bytes, self + 0x128) != 0 && sub_1402e5240(db.bytes) == 0x73) {
            sub_14010b830(ctx70);
            db.destroy();
            goto next;
        }
        sub_1405c0d60("Options input verification failed: %s",
                      "touch-size slider release did not persist the new value");
        db.destroy();
        return -1;
    }
    case 0x1b: {
        if (sub_1400eeb70() - GB_FIELD(std::uint32_t, self, 0x578) <= 0x31fu) return 0;
        if (P(self, 0x168) == nullptr)
            return Fail("disabling touch controls did not hide and retain the chosen size");
        char* vdb = self + 0xc8;
        sd0.make("touch");
        std::uint32_t touch = VGetU32(sub_1405cfad0(vdb, &sd0));
        if (touch == 0) {
            s130.make(GB_G(const char*, 0x140d055d0));  // "touch_movement_scale"
            void* scale = sub_1405e9310(P(self, 0x190), &s130);
            if (scale == nullptr && sub_1402e5240(vdb) == 0x73) {
                s130.dispose();
                sd0.dispose();
                sub_14010b830(ctx70);
                goto next;
            }
            s130.dispose();
        }
        sd0.dispose();
        return Fail("disabling touch controls did not hide and retain the chosen size");
    }
    case 0x1c: {
        if (sub_1400eeb70() - GB_FIELD(std::uint32_t, self, 0x578) <= 0x31fu) return 0;
        if (P(self, 0x168) == nullptr) return Fail("reenabling touch controls did not rebuild Options");
        s130.make(GB_G(const char*, 0x140d055d0));  // "touch_movement_scale"
        void* scale = sub_1405e9310(P(self, 0x190), &s130);
        s130.dispose();
        if (scale != nullptr) {
            sb0.make("touch");
            std::uint32_t touch = VGetU32(sub_1405cfad0(self + 0xc8, &sb0));
            if (touch == 1) {
                sd0.make("Slider");
                void* c = sub_1405e98f0(scale, &sd0);
                s130.make("progress");
                float v = VGetFloat(sub_1405cfad0(static_cast<char*>(c) + 0x40, &s130));
                if (!(std::fabs(v - 0.8f) > 0.001f)) {
                    s130.dispose();
                    sd0.dispose();
                    sb0.dispose();
                    sub_140305160("Options touch control size: hidden, enabled, dragged, persisted, "
                                  "disabled, and restored: PASS");
                    sub_140102c90(self, 0.0f);
                    Vec2f sz = Size(P(self, 0x198));
                    float hx = sz.x * 0.5f;
                    float hy = sz.y * 0.5f;
                    Vec2f p = Pos(P(self, 0x198));
                    t.x = hx + p.x;
                    t.y = hy + p.y;
                    sub_1400fed50(&t);
                    goto next;
                }
                s130.dispose();
                sd0.dispose();
            }
            sb0.dispose();
        }
        return Fail("reopened touch-size slider did not restore the chosen size");
    }
    case 0x1d: {
        if (GB_FIELD(std::uint8_t, self, 0x57c) == 0) return Fail("Back did not activate on press");
        t = GB_FIELD(Vec2f, TouchState(), 0x4);
        sub_1400fecc0(&t);
        goto next;
    }
    case 0x1e: {
        if (P(self, 0x168) != nullptr) return 0;
        sub_140305160("Options idle motion, slider drag, checkbox/link release, popup Cancel press/colors, "
                      "skin marker, scroll drag, password text/confirmation/verify, persistence, touch "
                      "rebuild and Back press: PASS");
        GB_FIELD(std::int32_t, self, 0x5ac) += 1;
        return 1;
    }
    case 0x1f:
        return 1;
    default:
        goto next;
    }

keyboard_controls:
    {
        void* app = sub_140008d50();
        ctxB0[0] = self;
        ctxB0[1] = app;
        switch (GB_FIELD(std::uint32_t, self, 0x5b4)) {
        case 0: {
            sub_140322750(&s130.s, self + 0x1c0);
            s130.adopt();
            sub_140ad3540(self + 0x5b8, &s130.s);
            s130.dispose();
            s130.make("keyboard_controls");
            sub_140332850(sub_1405e9310(P(self, 0x190), &s130));
            s130.dispose();
            sub_140108e60(self);
            void* editor = P(self, 0x500);
            if (editor != nullptr) {
                Vec2f p = Pos(editor);
                if (!(p.y >= 0.0f) && sub_140332ca0(ctxB0) != 0) goto kb_next;
            }
            return FailKb("entry did not start a vertical slide with modal input blocked");
        }
        case 1: {
            if (P(self, 0x500) == nullptr || GB_FIELD(std::uint8_t, self, 0x51d) != 0 ||
                GB_FIELD(std::int32_t, self, 0x4f8) != 0)
                return 0;
            if (sub_1400eeb70() - GB_FIELD(std::uint32_t, self, 0x518) <= 0x1f3u) return 0;
            sub_140327f20(&s130.s, 0);
            s130.adopt();
            sub_140332850(sub_1405e9310(P(self, 0x500), &s130));
            s130.dispose();
            sub_140071a80(app, 100, 0, 0);
            sub_14006ccd0(app, 100, 0);
            if (GB_FIELD(std::uint8_t, self, 0x4b8) == 0 ||
                sub_140a3ac60(self + 0x4d8, "Move Right", 0, 10) == ~static_cast<std::uint64_t>(0))
                return FailKb("capture did not name the conflicting action");
            s130.make("reassign");
            sub_140332850(sub_1405e9310(P(self, 0x500), &s130));
            s130.dispose();
            char* staged = self + 0x330;
            if (sub_140322310(staged, 0, 100, 0) == 0 || sub_140322310(staged, 1, 100, 0) != 0)
                return FailKb("confirmed reassignment did not move the key");
            sub_140327f20(&s130.s, 1);
            s130.adopt();
            sub_140332850(sub_1405e9310(P(self, 0x500), &s130));
            s130.dispose();
            sub_140071a80(app, 0x400000e1, 1, 0);
            if (sub_140322310(staged, 0, 0x400000e1, 0) != 0)
                return FailKb("standalone modifier was captured before release");
            sub_14006ccd0(app, 0x400000e1, 0);
            if (sub_140322310(staged, 0, 0x400000e1, 0) == 0)
                return FailKb("standalone modifier was not captured on release");
            s130.make("cancel");
            sub_140332850(sub_1405e9310(P(self, 0x500), &s130));
            s130.dispose();
            sub_140108e60(self);
            if (GB_FIELD(std::uint8_t, self, 0x51d) != 0 && sub_140332ca0(ctxB0) != 0) {
                sub_140322750(&s130.s, self + 0x1c0);
                s130.adopt();
                std::uint8_t same = sub_140089620(&s130.s, self + 0x5b8);
                s130.dispose();
                if (same != 0) goto kb_next;
            }
            return FailKb("cancel did not block input during its slide or changed active bindings");
        }
        case 2: {
            if (GB_FIELD(std::uint8_t, self, 0x51c) != 0 || P(self, 0x500) != nullptr) return 0;
            s130.make("keyboard_controls");
            sub_140332850(sub_1405e9310(P(self, 0x190), &s130));
            s130.dispose();
            sub_140108e60(self);
            if (P(self, 0x500) != nullptr) goto kb_next;
            return FailKb("could not reopen the editor");
        }
        case 3: {
            if (P(self, 0x500) == nullptr || GB_FIELD(std::uint8_t, self, 0x51d) != 0 ||
                GB_FIELD(std::int32_t, self, 0x4f8) != 0)
                return 0;
            if (sub_1400eeb70() - GB_FIELD(std::uint32_t, self, 0x518) <= 0x1f3u) return 0;
            s130.make("quick1");
            sub_140332850(sub_1405e9310(P(self, 0x500), &s130));
            s130.dispose();
            sub_140327f20(&s130.s, 0);
            s130.adopt();
            sub_140332850(sub_1405e9310(P(self, 0x500), &s130));
            s130.dispose();
            sub_140071a80(app, 0x400000e1, 1, 0);
            if (P(self, 0x500) != nullptr && GB_FIELD(std::uint8_t, self, 0x51d) == 0 &&
                GB_FIELD(std::uint8_t, self, 0x4a0) != 0) {
                // cancel the running capture (inlined): clear flags and the
                // captured-name std::string at +0x4d8
                char* namePtr = P(self, 0x4d8);
                GB_FIELD(std::uint8_t, self, 0x4a0) = 0;
                GB_FIELD(std::uint8_t, self, 0x4b0) = 0;
                *namePtr = 0;
                GB_FIELD(std::uint64_t, self, 0x4e0) = 0;
                sub_140328170(self);
            }
            sub_14006ccd0(app, 0x400000e1, 0);
            if (GB_FIELD(std::uint8_t, self, 0x4a0) != 0 || GB_FIELD(std::uint64_t, self, 0x4e0) != 0)
                return FailKb("canceled capture accepted a release");
            sub_140327f20(&s130.s, 0);
            s130.adopt();
            sub_140332850(sub_1405e9310(P(self, 0x500), &s130));
            s130.dispose();
            sub_140071a80(app, 0x400000e1, 1, 0);
            sub_140071a80(app, 0x4000003f, 1, 0);
            sub_14006ccd0(app, 0x4000003f, 1);
            sub_14006ccd0(app, 0x400000e1, 0);
            if (sub_140322310(self + 0x330, 6, 0x4000003f, 3) == 0)
                return FailKb("modifier chord was not staged");
            s130.make("apply");
            sub_140332850(sub_1405e9310(P(self, 0x500), &s130));
            s130.dispose();
            sub_140108e60(self);
            if (GB_FIELD(std::uint8_t, self, 0x51d) != 0 && sub_140332ca0(ctxB0) != 0 &&
                sub_140322310(self + 0x1c0, 6, 0x4000003f, 3) != 0)
                goto kb_next;
            return FailKb("apply did not block input during its slide or update active bindings");
        }
        case 4: {
            if (GB_FIELD(std::uint8_t, self, 0x51c) != 0 || P(self, 0x500) != nullptr) return 0;
            std::int32_t result;
            db.make();
            if (sub_1405d0ce0(db.bytes, self + 0x128) == 0) {
                FailKb("could not reload preferences");
                result = -1;
            } else {
                const char* key = GB_G(const char*, 0x140d04a40);  // "desktop_hotkeys"
                s130.make(key);
                void* var = sub_1405cf650(db.bytes, &s130);
                s130.dispose();
                bool ok = false;
                if (var != nullptr && GB_FIELD(std::int32_t, var, 0x0) == 2) {
                    sub_140326730(bindings, static_cast<char*>(var) + 0x20);
                    std::uint8_t has = sub_140322310(bindings, 6, 0x4000003f, 3);
                    sub_1400f92e0(bindings);
                    ok = has != 0;
                }
                if (!ok) {
                    FailKb("applied shortcut did not reload");
                    result = -1;
                } else {
                    // active bindings (15 vectors at +0x1c0) = parse(+0x5b8), move-assigned
                    sub_140326730(bindings, self + 0x5b8);
                    char* src = reinterpret_cast<char*>(bindings);
                    char* dst = self + 0x1c0;
                    char* end = self + 0x328;
                    do {
                        std::uint64_t a = GB_FIELD(std::uint64_t, src, 0x0);
                        std::uint64_t b = GB_FIELD(std::uint64_t, src, 0x8);
                        std::uint64_t c = GB_FIELD(std::uint64_t, src, 0x10);
                        GB_FIELD(std::uint64_t, src, 0x0) = 0;
                        GB_FIELD(std::uint64_t, src, 0x8) = 0;
                        char* old = P(dst, 0x0);
                        char* oldCap = P(dst, 0x10);
                        GB_FIELD(std::uint64_t, src, 0x10) = 0;
                        GB_FIELD(std::uint64_t, dst, 0x10) = c;
                        GB_FIELD(std::uint64_t, dst, 0x0) = a;
                        GB_FIELD(std::uint64_t, dst, 0x8) = b;
                        if (old != nullptr) sub_140af1ff0(old, static_cast<std::uint64_t>(oldCap - old));
                        dst += 0x18;
                        src += 0x18;
                    } while (dst != end);
                    sub_1400f92e0(bindings);
                    s130.make(key);
                    sub_140627e00(sub_1405cfad0(self + 0xc8, &s130), self + 0x5b8);
                    s130.dispose();
                    sub_140101db0(self);
                    sub_140305160("Keyboard Controls verification PASS (transitions, input isolation, "
                                  "conflict, reassignment, cancel, modifier capture and persistence)");
                    result = 1;
                }
            }
            db.destroy();
            if (result != 1) return -1;
            goto after_keyboard;
        }
        default:
            goto kb_next;
        }
    kb_next:
        GB_FIELD(std::int32_t, self, 0x5b4) += 1;
        return 0;
    }

after_keyboard:
    if (P(self, 0xa0) != nullptr) {
        s130.make("check_fullscreen");
        void* e = sub_1405e9310(P(self, 0x190), &s130);
        s130.dispose();
        if (e == nullptr || sub_1405f62e0(e) != 0 || sub_140102950(self) != 0)
            return Fail("fullscreen must default to windowed");
        void* selfRef = self;
        sub_140102a00(self, 1, 1);
        if (sub_1405f62e0(e) == 0 || sub_140110bd0(&selfRef) != 1)
            return Fail("fullscreen confirmation did not save");
        sub_140102a00(self, 0, 0);
        if (sub_1405f62e0(e) != 0 || sub_140102950(self) == 0 || sub_140110bd0(&selfRef) != 1)
            return Fail("unconfirmed fullscreen changed the saved value");
        sub_140102a00(self, 0, 1);
        if (sub_140102950(self) != 0 || sub_140110bd0(&selfRef) != 0)
            return Fail("windowed confirmation did not save");
        sub_140305160("Options fullscreen: confirmed modes save and transient changes preserve the "
                      "preference: PASS");
    }
    sub_140101db0(self);
    db.make();
    {
        std::uint8_t loaded = sub_1405d0ce0(db.bytes, self + 0x128);
        if (loaded != 0) {
            s90.make("sfx_vol");
            float v = VGetFloat(sub_1405cfad0(db.bytes, &s90));
            if (!(std::fabs(v - 1.0f) > 0.001f)) {
                sb0.make("skinColor");
                void* var = sub_1405cfad0(db.bytes, &sb0);
                if (GB_FIELD(std::int32_t, var, 0x0) == 0) {
                    void* sig = GB_FIELD(void*, var, 0x40);
                    GB_FIELD(std::int32_t, var, 0x0) = 5;
                    GB_FIELD(std::uint32_t, var, 0x10) = 0;
                    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), var);
                }
                char* vbeg = P(self, 0x548);
                std::int64_t bytes = P(self, 0x550) - vbeg;
                std::uint32_t skin = GB_FIELD(std::uint32_t, var, 0x10);
                if (bytes <= 0x1c)
                    sub_140b99ad0("vector::_M_range_check: __n (which is %zu) >= this->size() (which is %zu)",
                                  static_cast<std::uint64_t>(7), static_cast<std::uint64_t>(bytes >> 2));
                if (skin == GB_FIELD(std::uint32_t, vbeg, 0x1c)) {
                    sd0.make("target_fps");
                    std::uint32_t fps = VGetU32(sub_1405cfad0(db.bytes, &sd0));
                    loaded = (fps != 0x90) ? 1 : 0;
                    sd0.dispose();
                }
                sb0.dispose();
                s90.dispose();
                if (loaded == 0) {
                    sub_14010b830(ctx70);
                    db.destroy();
                    goto next;
                }
            } else {
                s90.dispose();
            }
        }
    }
    sub_1405c0d60("Options input verification failed: %s", "saved values did not reload");
    db.destroy();
    return -1;

next:
    GB_FIELD(std::int32_t, self, 0x5ac) += 1;
    return 0;
}

}  // namespace proton

GB_HOOK(0x140110cd0, proton::OptionsScreen_InputVerificationStep)
