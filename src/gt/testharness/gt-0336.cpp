// Batch gt-0336 (index 335): gt-app functions at 0x140534440 .. 0x140535310.
//
// Pre-conversion pass. Translated from text/chunks/140529990.asm, the objdump
// of out/base.exe and the ida-full Hex-Rays output.  The functions belong to
// the App / NativeWorldView offline verification harness (typeinfo objects
// returned by the std::function managers name the lambdas:
// NativeWorldView::VerifyLuaMotionNative()::{lambda()#1},
// App::VerifyLuaInputCaptureNative()::{lambda()#1..#3},
// App::VerifyLuaFlappy()::{lambda(std::string const&)#1/#2}), a map-node
// eraser, a pixel readback helper, the native sprite-scene sky check and the
// App "enter game after item, asset and Lua readiness" step.
//
// Landing pads are reproduced with RAII guards / try-catch in the original
// order.  The large App object and the harness closures are reached through
// observed offsets (no struct owner yet).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_335_types.hpp"

using gt::b335::ExcGuard;
using gt::b335::Fn;
using gt::b335::FnManager;
using gt::b335::RawString;
using gt::b335::StrDtorGuard;
using gt::b335::U8Vec;

extern "C" {
// original code
std::uint64_t sub_140534560(void* node);                                   // self (recursive)
void sub_1405e3160();
std::uint64_t sub_1404d03b0(void* scene, std::int32_t a, std::int32_t b, float w, float h, std::int32_t c);
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s, std::uint64_t n2);  // string::_M_replace
std::int64_t sub_140a3ac60(const void* str, const char* s, std::uint64_t pos, std::uint64_t n);      // string::find
bool sub_140a847f0(const void* a, const void* b);                          // type_info::operator==
std::int32_t sub_1409d58b0(const char* str, const char* fmt, ...);         // sscanf
void sub_14067c9e0(void* p, RawString* s);
std::uint64_t sub_14067eac0(void* p, void* q);
void sub_14006c750(void* p, std::int32_t key);
std::uint64_t sub_14006d8d0(void* p);
std::uint64_t sub_14006b440(void* p);
void sub_14008b790(void* p);
void sub_140075c40(RawString* s, const char* cstr, void* alloc);           // string(const char*, const alloc&)
U8Vec* sub_14073e8b0(U8Vec* out, std::int32_t kind, RawString* s);
std::uint8_t sub_1405bd990(void* self, void* p, U8Vec* vec, std::int32_t flag);
void sub_140305160(const char* fmt, ...);
}

namespace gt::testharness {

namespace {

template <class T>
inline T& F(const void* base, std::int64_t off) {
    return *reinterpret_cast<T*>(const_cast<char*>(static_cast<const char*>(base)) + off);
}

using GlClearColor = void (*)(float, float, float, float);
using GlClear = void (*)(std::uint32_t);
using GlGetIntegerv = void (*)(std::uint32_t, std::int32_t*);
using GlReadPixels = void (*)(std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::uint32_t,
                              std::uint32_t, void*);

inline const std::int32_t* ScreenW() { return GB_G(const std::int32_t*, 0x140d099a0); }
inline const std::int32_t* ScreenH() { return GB_G(const std::int32_t*, 0x140d099b0); }

// Global harness counter block (pointer stored at 0x140d04ac0).
inline char* FlappyStats() { return GB_G(char*, 0x140d04ac0); }

}  // namespace

// 0x140534440: manager of NativeWorldView::VerifyLuaMotionNative()::{lambda()#1}
// (empty, locally stored functor).
std::uint64_t MotionLambda1_Manager(void** dst, void* src, std::int32_t op) {
    if (op == 0) {
        *dst = GB_GP(char, 0x140c7b7a0);  // typeinfo
        return 0;
    }
    if (op == 1) *dst = src;
    return 0;
}

// 0x140534470: returns 0.
std::uint64_t ReturnZero_534470() { return 0; }

// 0x140534480: empty function.
void Nullsub_534480() {}

// 0x140534490: increments the captured int counter, returns its address.
std::int32_t* IncCounter_534490(std::int32_t** any) {
    std::int32_t* p = *any;
    *p += 1;
    return p;
}

// 0x1405344a0 / 0x1405344e0 / 0x140534520: managers of
// App::VerifyLuaInputCaptureNative()::{lambda()#1,#2,#3} (one pointer capture,
// locally stored).
static inline std::uint64_t PtrLambdaManager(void** dst, void** src, std::int32_t op, std::uint64_t ti_va_off) {
    (void)ti_va_off;
    if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        *dst = *src;
    }
    return 0;
}

std::uint64_t InputCaptureLambda0_Manager(void** dst, void** src, std::int32_t op) {
    if (op == 0) {
        *dst = GB_GP(char, 0x140c7b778);
        return 0;
    }
    return PtrLambdaManager(dst, src, op, 0);
}

std::uint64_t InputCaptureLambda1_Manager(void** dst, void** src, std::int32_t op) {
    if (op == 0) {
        *dst = GB_GP(char, 0x140c7b768);
        return 0;
    }
    return PtrLambdaManager(dst, src, op, 0);
}

std::uint64_t InputCaptureLambda2_Manager(void** dst, void** src, std::int32_t op) {
    if (op == 0) {
        *dst = GB_GP(char, 0x140c7b758);
        return 0;
    }
    return PtrLambdaManager(dst, src, op, 0);
}

// 0x140534560: std::_Rb_tree::_M_erase for 0x38-byte nodes whose value needs
// no destruction (right +0x18 recursed first, node freed, then left +0x10).
// The original unrolls the recursion eight levels deep; the order of the
// recursive calls and deallocations is the same.
void EraseTree38(char* x) {
    while (x != nullptr) {
        EraseTree38(F<char*>(x, 0x18));
        char* y = F<char*>(x, 0x10);
        sub_140af1ff0(x, 0x38);
        x = y;
    }
}

// 0x140534710: initialises a 0x58-byte record (kind byte 0x0e).
char* InitRecord_534710(char* r, std::int32_t a, std::int32_t b, std::int32_t c, float d, float e) {
    std::memset(r, 0, 16);
    std::memset(r + 0x20, 0, 16);
    F<std::int32_t>(r, 0x4) = a;
    F<std::int32_t>(r, 0x8) = b;
    if (a < 0) b = 2;
    F<std::uint64_t>(r, 0x30) = 0;
    F<char*>(r, 0x38) = r;
    F<float>(r, 0x10) = static_cast<float>(c);
    F<std::uint64_t>(r, 0x40) = 0;
    F<float>(r, 0x18) = d;
    F<std::uint64_t>(r, 0x48) = 0;
    F<std::uint64_t>(r, 0x50) = 0;
    F<std::uint8_t>(r, 0x0) = 0x0e;
    F<std::int32_t>(r, 0x14) = b;
    F<float>(r, 0x1c) = e;
    return r;
}

// 0x140534780: operator delete(p, 0x18).
void Delete18_534780(void* p) { sub_140af1ff0(p, 0x18); }

// 0x140534790: frees the 0x20-byte holder at +0x10 and the 0xe8-byte object
// it points to (std::string at +0x18 of that object).
void FreeHolder_534790(char* self) {
    char* h = F<char*>(self, 0x10);
    if (h == nullptr) return;
    char* o = F<char*>(h, 0);
    if (o != nullptr) {
        if (F<char*>(o, 0x18) != o + 0x28) sub_140af1ff0(F<char*>(o, 0x18), F<std::uint64_t>(o, 0x28) + 1);
        sub_140af1ff0(o, 0xe8);
    }
    sub_140af1ff0(h, 0x20);
}

// 0x140534810: operator delete(p, 0x18).
void Delete18_534810(void* p) { sub_140af1ff0(p, 0x18); }

namespace {
// Cleanup pad of the clone: destroy the half-built copy and free it.
struct CloneGuard {
    Fn* f;
    ~CloneGuard() {
        if (f != nullptr) {
            if (f->manager != nullptr) f->manager(f, f, 3);
            sub_140af1ff0(f, 0x20);
        }
    }
};
}  // namespace

// 0x140534820: manager of App::VerifyLuaFlappy()::{lambda(std::string const&)#1}
// (heap-stored functor holding a std::function<void()>).
std::uint64_t FlappyLambda1_Manager(Fn** dst, Fn** src, std::int32_t op) {
    if (op == 0) {
        *dst = reinterpret_cast<Fn*>(GB_GP(char, 0x140c7b830));
        return 0;
    }
    switch (op) {
        case 1:
            *dst = *src;
            break;
        case 2: {
            Fn* from = *src;
            Fn* copy = static_cast<Fn*>(sub_140af2030(0x20));
            copy->manager = nullptr;
            copy->invoker = nullptr;
            copy->storage[0] = 0;
            copy->storage[1] = 0;
            if (from->manager != nullptr) {
                CloneGuard g{copy};
                from->manager(copy, from, 2);
                g.f = nullptr;
                copy->manager = from->manager;
                copy->invoker = from->invoker;
            }
            *dst = copy;
            break;
        }
        case 3: {
            Fn* f = *dst;
            if (f != nullptr) {
                if (f->manager != nullptr) f->manager(f, f, 3);
                sub_140af1ff0(f, 0x20);
            }
            break;
        }
        default:
            break;
    }
    return 0;
}

// 0x140534940: invoker of App::VerifyLuaFlappy()::{lambda(std::string const&)#1}:
// runs the wrapped std::function (when set) and counts "World `w... entered."
// console lines (with / without "World `wLUA").
void FlappyLambda1_Invoke(Fn** any, const RawString* line) {
    Fn* f = *any;
    if (f->manager != nullptr) reinterpret_cast<void (*)(Fn*)>(f->invoker)(f);
    if (sub_140a3ac60(line, GB_GP(const char, 0x140c792c0), 0, 8) == -1) return;    // "World `w"
    if (sub_140a3ac60(line, GB_GP(const char, 0x140c792c9), 0, 9) == -1) return;    // " entered."
    std::int64_t r = sub_140a3ac60(line, GB_GP(const char, 0x140c792d3), 0, 11);     // "World `wLUA"
    char* g = FlappyStats();
    if (r == -1)
        F<std::int32_t>(g, 0x64) += 1;
    else
        F<std::int32_t>(g, 0x60) += 1;
}

// 0x1405349e0: invoker of App::VerifyLuaFlappy()::{lambda(std::string const&)#2}:
// parses the game-over dialog.
void FlappyLambda2_Invoke(void* any, const RawString* line) {
    (void)any;
    if (sub_140a3ac60(line, GB_GP(const char, 0x140c792df), 0, 25) == -1) return;  // "add_button|restart|Retry|"
    std::int64_t r = sub_140a3ac60(line, GB_GP(const char, 0x140c792f9), 0, 23);   // "add_button|leave|Leave|"
    char* g = FlappyStats();
    F<std::uint8_t>(g, 0x57) = r != -1;
    r = sub_140a3ac60(line, GB_GP(const char, 0x140c79318), 0, 56);  // "The game is over, ..."
    F<std::uint8_t>(g, 0x58) = r != -1;
    r = sub_140a3ac60(line, GB_GP(const char, 0x140c79351), 0, 19);  // "Rewards collected: "
    std::uint32_t rewards = 0;
    std::int32_t v;
    if (r == -1) {
        v = -1;
    } else if (sub_1409d58b0(line->ptr + r, GB_GP(const char, 0x140c79365), &rewards) != 1) {  // "...: %u"
        v = -1;
    } else {
        v = static_cast<std::int32_t>(rewards);
    }
    F<std::int32_t>(g, 0x4c) = v;
}

// 0x140534ab0: manager of App::VerifyLuaFlappy()::{lambda(std::string const&)#2}
// (empty functor; op 3 = target query by typeinfo, op >= 4 = typeinfo report).
void FlappyLambda2_Manager(void* self, char* arg, std::uint32_t op) {
    if (op != 4) {
        if (op <= 1 || op == 2) return;
        if (op == 3) {
            bool same = sub_140a847f0(F<void*>(arg, 0), GB_GP(char, 0x140c7b820));
            F<void*>(arg, 0) = same ? self : nullptr;
            return;
        }
    }
    F<void*>(arg, 0) = GB_GP(char, 0x140c7b820);
    F<std::uint16_t>(arg, 8) = 0;
}

// 0x140534b20 / 0x140534b80: count a check; throw std::runtime_error(msg)
// when it failed.
void CountCheck_534b20(std::int32_t* counter, bool ok, const char* msg) {
    *counter += 1;
    if (ok) return;
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140abd5c0(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

void CountCheck_534b80(std::int32_t* counter, bool ok, const char* msg) {
    *counter += 1;
    if (ok) return;
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140abd5c0(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

namespace {
// Cleanup pad of the scene draw: clears the "busy" flag on unwind.
struct BusyGuard {
    char* scene;
    ~BusyGuard() {
        if (scene != nullptr) F<std::uint8_t>(scene, 0x91) = 0;
    }
};
}  // namespace

// 0x140534be0: clears the frame and draws the native sprite scene; checks that
// the opaque viewport sky draws before the native item.
// closure: +0 -> int* counter holder, +8 -> scene holder.
void SkyBeforeNativeItem_534be0(char* closure) {
    sub_1405e3160();
    GB_G(GlClearColor, 0x140df4da8)(0.0f, 0.0f, 0.0f, 1.0f);
    GB_G(GlClear, 0x140df4da0)(0x4000);
    std::int32_t** counter = F<std::int32_t**>(closure, 0);
    std::int32_t hi = *ScreenH();
    float w = static_cast<float>(*ScreenW());
    char* scene = *F<char**>(closure, 8);
    if (F<std::uint8_t>(scene, 0x91) != 0) {
        void* e = sub_140af2120(0x10);
        {
            ExcGuard g{e};
            sub_140aa5ba0(e, GB_GP(const char, 0x140c79380));  // "native sprite scene is not reentrant"
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    F<std::uint8_t>(scene, 0x91) = 1;
    std::uint64_t r;
    float h = static_cast<float>(hi);
    if (!(0.0f >= w) && !(0.0f >= h) && !(w > 65536.0f) && !(h > 65536.0f)) {
        BusyGuard g{scene};
        r = sub_1404d03b0(scene, 1, 0, w, h, -1);
        g.scene = nullptr;
    } else {
        // vector<{std::string, ...}> (stride 0x50) at +0x40 is cleared.
        char* b = F<char*>(scene, 0x40);
        char* e = F<char*>(scene, 0x48);
        F<std::uint8_t>(scene, 0x90) = 1;
        F<std::uint8_t>(scene, 0x88) = 0;
        if (b != e) {
            for (char* p = b; p != e; p += 0x50) {
                if (F<char*>(p, 0) != p + 0x10) sub_140af1ff0(F<char*>(p, 0), F<std::uint64_t>(p, 0x10) + 1);
            }
            F<char*>(scene, 0x48) = b;
        }
        try {
            sub_140acf670(scene + 0x98, 0, F<std::uint64_t>(scene, 0xa0), GB_GP(const char, 0x140c793a8), 30);
        } catch (...) {
            // "invalid native sprite viewport": assignment failure is swallowed.
        }
        r = 0;
    }
    std::int32_t* c = *counter;
    F<std::uint8_t>(scene, 0x91) = 0;
    *c += 1;
    if (r == 1) {
        sub_1405e3160();
        return;
    }
    void* ex = sub_140af2120(0x10);
    {
        ExcGuard g{ex};
        sub_140abd5c0(ex, GB_GP(const char, 0x140c793c8));  // "opaque viewport sky draws before the native item"
        g.e = nullptr;
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

namespace {
// Cleanup pad of the readback: frees the result vector on unwind.
struct VecGuard {
    U8Vec* v;
    ~VecGuard() {
        if (v != nullptr && v->b != nullptr)
            sub_140af1ff0(v->b, static_cast<std::uint64_t>(v->c - v->b));
    }
};
}  // namespace

// 0x140534de0: reads an 80x80 (screen units) RGBA block around (x, y)
// from the GL viewport into a new std::vector<unsigned char>.
U8Vec* ReadPixelsAround_534de0(U8Vec* out, float x, float y) {
    alignas(16) std::int32_t vp[4] = {0, 0, 0, 0};
    GB_G(GlGetIntegerv, 0x140df4e38)(0xba2, vp);  // GL_VIEWPORT
    float sw = static_cast<float>(*ScreenW());
    std::int32_t px = static_cast<std::int32_t>(((x - 40.0f) * static_cast<float>(vp[2])) / sw);
    float sh = static_cast<float>(*ScreenH());
    std::int32_t py = static_cast<std::int32_t>((((sh - y) - 40.0f) * static_cast<float>(vp[3])) / sh);
    std::int32_t w = static_cast<std::int32_t>(static_cast<float>(vp[2] * 80) / sw);
    if (w <= 0) w = 1;
    std::int32_t h = static_cast<std::int32_t>(static_cast<float>(vp[3] * 80) / sh);
    if (h <= 0) h = 1;
    std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::uint32_t>(w)) *
                      static_cast<std::uint64_t>(static_cast<std::uint32_t>(h));
    n <<= 2;
    if (static_cast<std::int64_t>(n) < 0) {
        VecGuard g{out};
        sub_140b99a30(GB_GP(const char, 0x140c79400));  // "cannot create std::vector larger than max_size()"
    }
    std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(n));
    std::uint8_t* end = p + n;
    out->b = p;
    out->c = end;
    p[0] = 0;
    std::memset(p + 1, 0, n - 1);  // original: call 0x1409e1248 (memset import thunk)
    out->e = end;
    {
        VecGuard g{out};
        GB_G(GlReadPixels, 0x140df4eb0)(vp[0] + px, vp[1] + py, w, h, 0x1908, 0x1401, p);  // GL_RGBA, GL_UNSIGNED_BYTE
        g.v = nullptr;
    }
    return out;
}

// 0x140534f80: forwards *any to sub_14006d8d0.
std::uint64_t Forward_534f80(void** any) { return sub_14006d8d0(*any); }

// 0x140534f90: App::VerifyLuaInputCaptureNative() step lambda: loads the
// "test.input_capture" scene, releases the probe keys, resets the 12 touch
// slots and the pressed-key map and starts the capture.
// closure: +0 -> app holder, +8 input object, +0x10 -> int, +0x18 argument.
std::uint64_t InputCaptureReset_534f90(void** closure) {
    void* app = *static_cast<void**>(closure[0]);
    RawString s;
    std::uint64_t cap = 18;
    s.ptr = s.buf;
    s.ptr = sub_140ad2550(&s, &cap, 0);
    s.cap = cap;
    std::memcpy(s.ptr, "test.input_capture", 18);
    s.ptr[cap] = 0;
    s.len = cap;
    {
        StrDtorGuard g{&s};
        sub_14067c9e0(app, &s);
        g.s = nullptr;
    }
    if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.cap + 1);

    const std::int32_t* keys = GB_GP(const std::int32_t, 0x140c7b790);
    const std::int32_t* keys_end = GB_GP(const std::int32_t, 0x140c7b7a0);
    for (const std::int32_t* k = keys; k != keys_end; ++k) {
        sub_14006c750(closure[1], *k);
    }

    char* in = static_cast<char*>(closure[1]);
    char* slots = F<char*>(in, 0x9b8);
    for (int i = 0; i < 12; ++i) {
        char* s0 = slots + i * 0x28;
        F<std::uint16_t>(s0, 0) = 0;
        F<std::uint8_t>(s0, 2) = 0;
        F<float>(s0, 4) = -1.0f;
        F<float>(s0, 8) = -1.0f;
        F<float>(s0, 0xc) = -1.0f;
        F<float>(s0, 0x10) = -1.0f;
        std::memset(s0 + 0x18, 0, 16);
        F<std::uint8_t>(in, 0x113e0 + i) = 0;
        F<std::uint8_t>(in, 0x11448 + i) = 0;
    }
    sub_14006d8d0(in);

    char* cur = static_cast<char*>(closure[1]);
    char* m = cur;
    char* node = F<char*>(m, 0x113c0);
    if (node != nullptr) {
        do {
            sub_14008b790(F<void*>(node, 0x18));
            char* next = F<char*>(node, 0x10);
            sub_140af1ff0(node, 0x28);
            node = next;
        } while (node != nullptr);
        cur = static_cast<char*>(closure[1]);
    }
    F<std::uint64_t>(m, 0x113c0) = 0;
    F<char*>(m, 0x113c8) = m + 0x113b8;
    F<char*>(m, 0x113d0) = m + 0x113b8;
    const std::int32_t* src = static_cast<const std::int32_t*>(closure[2]);
    F<std::uint64_t>(m, 0x113d8) = 0;
    std::int32_t v = *src;
    F<std::uint8_t>(cur, 0x113ad) = 0;
    F<std::uint8_t>(cur, 0xedbc) = 0;
    F<std::int32_t>(cur, 0xe08) = v;
    return sub_14067eac0(*static_cast<void**>(closure[0]), closure[3]);
}

// 0x140535300: forwards *any to sub_14006b440.
std::uint64_t Forward_535300(void** any) { return sub_14006b440(*any); }

namespace {
// Readiness predicate repeated twice by App::TryEnterGame.
inline bool EnterGameReady(const char* a) {
    if (F<std::uint8_t>(a, 0x8e0) == 0) return false;
    if (F<std::uint8_t>(a, 0x8e8) != 0) return false;
    if (F<std::uint64_t>(a, 0x938) != F<std::uint64_t>(a, 0x8d8)) return false;
    if (F<std::uint8_t>(a, 0x8e1) == 0) return false;
    if (F<std::uint8_t>(a, 0x8e2) == 0) return false;
    if (F<std::uint8_t>(a, 0x8e3) == 0) return false;
    if (F<std::uint8_t>(a, 0x8e7) != 0) return false;
    if (F<std::uint8_t>(a, 0x8e4) != 0) {
        if (F<std::uint8_t>(a, 0x8e5) == 0) return false;
        if (F<std::uint8_t>(a, 0x8e6) == 0) return false;
        if (F<std::uint64_t>(a, 0x8f8) == 0) return false;
    }
    return true;
}

// Cleanup pad: frees the packet vector (saved begin / end of storage).
struct RawVecGuard {
    std::uint8_t* b;
    std::uint8_t* c;
    bool armed;
    ~RawVecGuard() {
        if (armed && b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(c - b));
    }
};
}  // namespace

// 0x140535310: App: sends "action|enter_game\n" once items, assets and Lua are
// ready, then switches to state 6.
void TryEnterGame_535310(char* app) {
    char* p = F<char*>(app, 0x898);
    if (p != nullptr && F<std::uint8_t>(F<char*>(p, 0), 0x1c8) == 0) return;
    p = F<char*>(app, 0x8c8);
    if (p != nullptr && F<std::uint8_t>(F<char*>(p, 0), 0x118) == 0) return;
    if (F<std::uint8_t>(app, 0x32a6) == 0) return;
    if (F<std::uint8_t>(app, 0x32a2) != 0) return;
    if (F<std::uint8_t>(app, 0x32a7) != 0) return;
    std::int32_t st = F<std::int32_t>(app, 0xa28);
    if (st != 5 && st != 10) return;
    if (!EnterGameReady(app)) return;

    RawString str;
    char alloc_tag;
    sub_140075c40(&str, GB_GP(const char, 0x140c79431), &alloc_tag);  // "action|enter_game\n"
    StrDtorGuard sg{&str};
    U8Vec vec;
    sub_14073e8b0(&vec, 2, &str);
    std::uint8_t* vb = vec.b;
    std::uint8_t* vc = vec.c;
    std::uint8_t ok;
    {
        RawVecGuard vg{vb, vc, true};
        ok = sub_1405bd990(app + 0xf40, F<void*>(app, 0xf48), &vec, 1);
        vg.armed = false;
    }
    if (ok != 0 && EnterGameReady(app)) {
        F<std::uint8_t>(app, 0x8e7) = 1;
        if (vb != nullptr) sub_140af1ff0(vb, static_cast<std::uint64_t>(vc - vb));
        sg.s = nullptr;
        sub_140acf650(&str);
        F<std::int32_t>(app, 0xa28) = 6;
        sub_140305160(GB_GP(const char, 0x140c79448));  // "Entering game after item, asset and Lua readiness"
        return;
    }
    if (vb != nullptr) sub_140af1ff0(vb, static_cast<std::uint64_t>(vc - vb));
    sg.s = nullptr;
    sub_140acf650(&str);
}

}  // namespace gt::testharness

GB_HOOK(0x140534440, gt::testharness::MotionLambda1_Manager)
GB_HOOK(0x140534470, gt::testharness::ReturnZero_534470)
// 0x140534480 not hooked: 1-byte entry (ret), next function follows within 5 bytes
GB_HOOK(0x140534490, gt::testharness::IncCounter_534490)
GB_HOOK(0x1405344a0, gt::testharness::InputCaptureLambda0_Manager)
GB_HOOK(0x1405344e0, gt::testharness::InputCaptureLambda1_Manager)
GB_HOOK(0x140534520, gt::testharness::InputCaptureLambda2_Manager)
GB_HOOK(0x140534560, gt::testharness::EraseTree38)
GB_HOOK(0x140534710, gt::testharness::InitRecord_534710)
GB_HOOK(0x140534780, gt::testharness::Delete18_534780)
GB_HOOK(0x140534790, gt::testharness::FreeHolder_534790)
GB_HOOK(0x140534810, gt::testharness::Delete18_534810)
GB_HOOK(0x140534820, gt::testharness::FlappyLambda1_Manager)
GB_HOOK(0x140534940, gt::testharness::FlappyLambda1_Invoke)
GB_HOOK(0x1405349e0, gt::testharness::FlappyLambda2_Invoke)
GB_HOOK(0x140534ab0, gt::testharness::FlappyLambda2_Manager)
GB_HOOK(0x140534b20, gt::testharness::CountCheck_534b20)
GB_HOOK(0x140534b80, gt::testharness::CountCheck_534b80)
GB_HOOK(0x140534be0, gt::testharness::SkyBeforeNativeItem_534be0)
GB_HOOK(0x140534de0, gt::testharness::ReadPixelsAround_534de0)
GB_HOOK(0x140534f80, gt::testharness::Forward_534f80)
GB_HOOK(0x140534f90, gt::testharness::InputCaptureReset_534f90)
GB_HOOK(0x140535300, gt::testharness::Forward_535300)
GB_HOOK(0x140535310, gt::testharness::TryEnterGame_535310)
