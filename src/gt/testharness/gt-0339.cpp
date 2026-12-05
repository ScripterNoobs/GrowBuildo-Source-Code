// Batch gt-0339 (work/batches.json index 338): 0x140541540 .. 0x14054b4f0.
//
// Lua verification / native self-test helpers:
//   0x140541540  find the "Dungeons" world-menu button action record and copy it
//   0x1405418d0  register the world-menu "Dungeons" button and click it
//   0x140542020  feed the current viewport into the two native sprite scenes
//   0x140542100  native sprite scene viewport refresh (reentrancy guarded)
//   0x140542290  native Lua dungeon: release held keys / pending touch
//   0x140542340  native Lua dungeon FAIL report (+ failure pose)
//   0x140542500  native Lua dungeon phase report
//   0x1405425d0  release the held dungeon key
//   0x140542600  steer the local avatar towards a target x with arrow keys
//   0x1405427c0  click an action record's screen position
//   0x140542900  check that every action record sits at its expected position
//   0x140542bf0  dungeon demo: (re)enter "DUNGEONDEMO" / request exit
//   0x140542d60  walk to the nearest action record and click it
//   0x140545c10  stop a worker (std::function body) and drop the instance hooks
//   0x140545fb0  native Lua instance "ready" predicate
//   0x140546210  gated wrapper of 0x140545fb0
//   0x140546230  deferred "enter instance" callback (weak_ptr locked)
//   0x1405464c0  destructor of a large verification-state object
//   0x140547c20  run every native self-test and AND their results
//   0x14054a780  atexit: free a vector buffer of a static object
//   0x14054a7b0  atexit: two static std::strings
//   0x14054a810  LUA_LASER_GUI_* report
//   0x14054a8a0  build "<dir>/<name>.<ext>" string
//   0x14054ad40  LUA_LASER_GUI_FAIL report
//   0x14054ad80  laser demo: (re)enter "LASERDEMO" / request exit
//   0x14054aec0  TouchDrag-enabled rectangle of an entity (with touchPadding)
//   0x14054b2b0  LUA_INSTANCE_CONSOLE_GATE report
//
// Deferred (see manifest): 0x140542ff0, 0x140546840, 0x140547e90, 0x1405499c0
// (large self-test fixture bodies), 0x14054b4f0 (constructs a std::ifstream
// in place through the original VTT/vtables).
//
// Translated from the disassembly (out/cache/text.dis) and LSDA call-site
// tables; Hex-Rays used as a hint only (it lost several register arguments,
// e.g. the x/y floats of 0x140061ac0 and the app+0x2220 arguments in
// 0x140547c20, and rendered the refptr globals 0x140d099a0/0x140d099b0 as
// direct ints).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_338_types.hpp"

using gt::testharness::b338::RawString;
using gt::testharness::b338::V2;

extern "C" {
// CRT / platform imports (original import thunks)
void* __acrt_iob_func(unsigned idx);
int fflush(void* f);
char* getenv(const char* name);
int pthread_mutex_lock(void* m);
int pthread_mutex_unlock(void* m);
void* SDL_GetKeyboardFocus();

// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                             // operator delete(void*, size_t)
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                                               // string::_M_dispose
void sub_140ad2440(void* dst, const void* src);                             // string::_M_assign
void sub_140ad2260(void* str, std::uint64_t n);                             // string::reserve
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);             // string::_M_append
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s, std::uint64_t n2);  // _M_replace
void sub_140075c40(void* str, const char* s, void* alloc);                  // string(const char*, alloc)
[[noreturn]] void sub_140b99a30(const char* msg);                           // __throw_length_error
[[noreturn]] void sub_140b99eb0(int err);                                    // __throw_system_error
void* sub_140af2120(std::uint64_t size);                                     // __cxa_allocate_exception
void sub_140af2410(void* ex);                                                // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);            // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);                            // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                              // ~logic_error
void sub_1400057b0(void* ctrl);                                              // _Sp_counted_base::_M_release
void sub_140077ce0(void* ctrl);                                              // _M_release_last_use
void sub_140ace5a0(void* thr);                                               // std::thread::join

// original code
void sub_140305160(const char* fmt, ...);
void sub_1405c0d60(const char* fmt, ...);
void sub_14006c750(void* app, std::uint32_t key);   // key up
void sub_140072850(void* app, std::uint32_t key);   // key down
void sub_14006c8d0(void* app);
std::uint64_t sub_1405d3270(int phase, float x, float y, int flags);
std::uint32_t sub_140579270(void* p, std::uint64_t key, float* out_x, float* out_y);
void sub_140061ac0(void* app, float x, float y);
void sub_1400ed0b0(void* app, float x, float y);
void sub_140678810(void* out_vec, void* lua, const RawString* scope);
void sub_1403d7cd0(void* vec);
void sub_1403d7940(void* obj);
void sub_14067dc70(void* out, void* lua, const RawString* package);
std::uint32_t sub_140674890(void* lua, const RawString* name, std::uint64_t handle, void* record);
void sub_1404d2550(void* scene, void* params);
void sub_1404b5c60(void* scene, void* params);
std::uint64_t sub_1404d03b0(void* scene, std::int32_t a, std::int32_t b, float w, float h, std::int32_t c);
std::uint32_t sub_1405f3040(void* entity);
void sub_1405fa930(V2* out, void* entity);
void sub_1405c0e40(V2* out, const V2* in, std::uint32_t align);
void sub_1405faaa0(V2* out, void* entity);
std::uint64_t sub_1407a65a0(void* xf, std::uint64_t xy);
void sub_1400022a0(void* p);
void sub_140184b70(void* p, void* str);
std::uint32_t sub_140675a20(void* obj);
void sub_14063dbf0(void* p, void* functions);
std::uint8_t sub_140061dd0(void* app);
std::uint8_t sub_1402ad230(void* p);
std::uint8_t sub_1402f7930(void* p);
void sub_1403a6260(void* app, std::uint32_t flag);
std::uint32_t sub_1404a7550(void* a, void* b);
std::uint32_t sub_140545fb0(void* app);
std::uint32_t sub_140546840(void* p);
std::uint32_t sub_1405979f0();
std::uint8_t sub_14053d730(void* app);
std::uint32_t sub_1405309e0(void* p);
std::uint8_t sub_140539c80(void* p);
std::uint32_t sub_1405b0cd0();
std::uint8_t sub_140517ed0();
std::uint8_t sub_1401a2c10(void* p);
std::uint8_t sub_14051f130(void* p);
std::uint8_t sub_14052ebd0(void* p);
std::uint8_t sub_1405246d0(void* p);
std::uint8_t sub_1404d2970();
std::uint8_t sub_1404d3a10();
std::uint8_t sub_1404ec6b0();
std::uint8_t sub_1404c6210();
std::uint8_t sub_1405139e0();
std::uint8_t sub_1404bcae0();
std::uint8_t sub_1404b09f0();
std::uint32_t sub_1404b80c0(void* p);
void* sub_1405e98f0(void* entity, void* name);
void* sub_1405cfad0(void* db, void* name);
void sub_140088ca0(void* sig, void* variant);
std::uint32_t sub_1405427c0(void* ctx, void* record);
void* sub_140008d50();
}

namespace gt::testharness {

namespace {

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

inline void* P(const void* base, std::uintptr_t off) {
    return reinterpret_cast<std::uint8_t*>(const_cast<void*>(base)) + off;
}

// Inline std::string destructor.
inline void StrDispose(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}
inline void StrDisposeAt(void* base, std::uintptr_t off) {
    StrDispose(static_cast<RawString*>(P(base, off)));
}
inline void StrInitEmpty(RawString* s) {
    s->ptr = s->buf;
    s->buf[0] = 0;
    s->len = 0;
}

// Global key state of the native Lua dungeon driver.
inline std::uint32_t& HeldKey() { return GB_G(std::uint32_t, 0x140deff38); }

// std::_Sp_counted_base use count increment (lock xadd + overflow trap).
inline void SpAddRef(void* ctrl) {
    std::int32_t old = __atomic_fetch_add(&F<std::int32_t>(ctrl, 8), 1, __ATOMIC_SEQ_CST);
    if (old == 0x7fffffff) __builtin_trap();
}

// Inline std::_Sp_counted_base::_M_release (fast path for use==weak==1).
inline void SpReleaseInline(void* ctrl) {
    if (F<std::uint64_t>(ctrl, 8) == 0x100000001ull) {
        F<std::uint64_t>(ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(&F<std::int32_t>(ctrl, 8), 1, __ATOMIC_SEQ_CST) == 0) {
        sub_140077ce0(ctrl);
    }
}

struct CtrlReleaseGuard {  // out-of-line _M_release on unwind
    void* c;
    ~CtrlReleaseGuard() {
        if (c != nullptr) sub_1400057b0(c);
    }
};

struct StrGuard {  // out-of-line _M_dispose on unwind
    RawString* s;
    ~StrGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

inline int FlushStdout() { return fflush(__acrt_iob_func(1)); }

}  // namespace

// ---------------------------------------------------------------------------
// 0x140541540: look up the world-menu action records of the Lua scope
// "world_menu.actions" and copy the "Dungeons" button of the demo package.
std::uint32_t FindDungeonsMenuAction(void** lua_holder, std::uint8_t* out) {
    void* lua = *lua_holder;
    if (lua == nullptr) return 0;

    std::uint64_t vec[3];  // std::vector<ActionRecord>
    {
        RawString key;
        key.ptr = key.buf;
        std::uint64_t n = 0x12;
        key.ptr = static_cast<char*>(sub_140ad2550(&key, &n, 0));
        key.cap = n;
        std::memcpy(key.ptr, "world_menu.actions", 18);
        key.ptr[n] = 0;
        key.len = n;
        {
            StrGuard g{&key};
            sub_140678810(vec, lua, &key);
            g.s = nullptr;
        }
        StrDispose(&key);
    }

    struct VecGuard {
        void* v;
        ~VecGuard() {
            if (v != nullptr) sub_1403d7cd0(v);
        }
    } vg{vec};

    std::uint8_t* rec = reinterpret_cast<std::uint8_t*>(vec[0]);
    std::uint8_t* end = reinterpret_cast<std::uint8_t*>(vec[1]);
    const char* demo = GB_GP(const char, 0x140c7bcfb);  // "example.world_menu"
    for (; rec != end; rec += 0x198) {
        const char* env = getenv(GB_GP(const char, 0x140c7bd0e));  // "GT_VERIFY_LUA_MANIFESTLESS"
        std::uint64_t len = 0x12;
        const char* pkg = demo;
        if (env != nullptr && env[0] == '1' && env[1] == 0) {
            len = 0x15;
            pkg = GB_GP(const char, 0x140c7bce5);  // "local.world_menu_demo"
        }
        if (F<std::uint64_t>(rec, 0x20) != len) continue;
        if (std::memcmp(F<const char*>(rec, 0x18), pkg, len) != 0) continue;
        if (F<std::uint64_t>(rec, 0x40) != 6) continue;
        const std::uint8_t* kind = F<const std::uint8_t*>(rec, 0x38);
        if (*reinterpret_cast<const std::uint32_t*>(kind) != 0x74747562u) continue;      // "butt"
        if (*reinterpret_cast<const std::uint16_t*>(kind + 4) != 0x6e6f) continue;      // "on"
        if (F<std::uint64_t>(rec, 0x80) != 8) continue;
        if (*F<const std::uint64_t*>(rec, 0x78) != 0x736e6f65676e7544ull) continue;  // "Dungeons"

        F<std::uint64_t>(out, 0x00) = F<std::uint64_t>(rec, 0x00);
        F<std::uint64_t>(out, 0x08) = F<std::uint64_t>(rec, 0x08);
        F<std::uint64_t>(out, 0x10) = F<std::uint64_t>(rec, 0x10);
        sub_140ad2440(out + 0x18, rec + 0x18);
        sub_140ad2440(out + 0x38, rec + 0x38);
        sub_140ad2440(out + 0x58, rec + 0x58);
        sub_140ad2440(out + 0x78, rec + 0x78);
        sub_140ad2440(out + 0x98, rec + 0x98);
        sub_140ad2440(out + 0xb8, rec + 0xb8);
        sub_140ad2440(out + 0xd8, rec + 0xd8);
        std::uint32_t d150 = F<std::uint32_t>(rec, 0x150);
        std::memcpy(out + 0xf8, rec + 0xf8, 0x30);
        F<std::uint64_t>(out, 0x128) = F<std::uint64_t>(rec, 0x128);
        F<std::uint64_t>(out, 0x130) = F<std::uint64_t>(rec, 0x130);
        F<std::uint64_t>(out, 0x138) = F<std::uint64_t>(rec, 0x138);
        F<std::uint64_t>(out, 0x140) = F<std::uint64_t>(rec, 0x140);
        std::uint64_t q148 = F<std::uint64_t>(rec, 0x148);
        F<std::uint32_t>(out, 0x150) = d150;
        std::uint32_t d154 = F<std::uint32_t>(rec, 0x154);
        F<std::uint64_t>(out, 0x148) = q148;
        F<std::uint32_t>(out, 0x154) = d154;
        F<std::uint32_t>(out, 0x158) = F<std::uint32_t>(rec, 0x158);
        F<std::uint8_t>(out, 0x15c) = F<std::uint8_t>(rec, 0x15c);
        F<std::uint8_t>(out, 0x15d) = F<std::uint8_t>(rec, 0x15d);
        F<std::uint8_t>(out, 0x15e) = F<std::uint8_t>(rec, 0x15e);
        F<std::uint8_t>(out, 0x15f) = F<std::uint8_t>(rec, 0x15f);
        sub_140ad2440(out + 0x160, rec + 0x160);
        void* dst_ctrl = F<void*>(out, 0x190);
        F<std::uint64_t>(out, 0x180) = F<std::uint64_t>(rec, 0x180);
        F<std::uint64_t>(out, 0x188) = F<std::uint64_t>(rec, 0x188);
        void* src_ctrl = F<void*>(rec, 0x190);
        if (src_ctrl != dst_ctrl) {
            if (src_ctrl != nullptr) {
                SpAddRef(src_ctrl);
                dst_ctrl = F<void*>(out, 0x190);
            }
            if (dst_ctrl != nullptr) sub_1400057b0(dst_ctrl);
            F<void*>(out, 0x190) = src_ctrl;
        }
        vg.v = nullptr;
        sub_1403d7cd0(vec);
        return 1;
    }
    vg.v = nullptr;
    sub_1403d7cd0(vec);
    return 0;
}

// ---------------------------------------------------------------------------
// 0x1405418d0: register the "Dungeons" world-menu button for the demo
// package and, when it maps to an on-screen position, click it.
std::uint32_t ClickDungeonsMenuButton(void** ctx, std::uint64_t handle) {
    alignas(16) std::uint8_t rec[0x198];  // ActionRecord (stack 0xb0..0x248)
    RawString s70;                        // empty package string
    RawString name;                       // menu package name
    alignas(16) std::uint8_t o50[0x20];

    F<std::uint64_t>(rec, 0x00) = 0;
    F<std::uint64_t>(rec, 0x08) = 0;
    F<std::uint64_t>(rec, 0x10) = 0;
    RawString* r18 = static_cast<RawString*>(P(rec, 0x18));
    RawString* r38 = static_cast<RawString*>(P(rec, 0x38));
    RawString* r58 = static_cast<RawString*>(P(rec, 0x58));
    RawString* r78 = static_cast<RawString*>(P(rec, 0x78));
    RawString* r98 = static_cast<RawString*>(P(rec, 0x98));
    RawString* rb8 = static_cast<RawString*>(P(rec, 0xb8));
    RawString* rd8 = static_cast<RawString*>(P(rec, 0xd8));
    RawString* r160 = static_cast<RawString*>(P(rec, 0x160));
    StrInitEmpty(r18);
    r38->ptr = r38->buf;
    std::memcpy(r38->buf, "button", 7);
    r38->len = 6;
    r58->ptr = r58->buf;

    // Unwind stages: 1 = strings +0x38/+0x18, 2 = sub-object +0x38 and +0x18.
    struct RecGuard {
        std::uint8_t* rec;
        int stage;
        ~RecGuard() {
            if (stage == 1) {
                sub_140acf650(rec + 0x38);
                sub_140acf650(rec + 0x18);
            } else if (stage == 2) {
                sub_1403d7940(rec + 0x38);
                sub_140acf650(rec + 0x18);
            }
        }
    } rg{rec, 1};

    {
        std::uint64_t n = 0x12;
        r58->ptr = static_cast<char*>(sub_140ad2550(r58, &n, 0));
        r58->cap = n;
        std::memcpy(r58->ptr, "world_menu.actions", 18);
        r58->ptr[n] = 0;
        r58->len = n;
    }
    std::memcpy(rec + 0x110, GB_GP(const void, 0x140c7cf80), 16);
    F<std::uint64_t>(rec, 0x120) = GB_G(std::uint64_t, 0x140c7cf90);
    F<std::uint64_t>(rec, 0x128) = 0;
    StrInitEmpty(r78);
    r98->ptr = r98->buf;
    std::memcpy(r98->buf, "plain", 6);
    r98->len = 5;
    rb8->ptr = rb8->buf;
    std::memcpy(rb8->buf, "left", 5);
    rb8->len = 4;
    StrInitEmpty(rd8);
    F<std::uint8_t>(rec, 0xf8) = 0;
    F<std::uint64_t>(rec, 0x100) = 0;
    F<std::uint64_t>(rec, 0x108) = 0;
    std::memcpy(rec + 0x130, GB_GP(const void, 0x140c7cfa0), 16);
    void* lua = ctx[1];
    F<std::uint64_t>(rec, 0x150) = 0xffffffff00000000ull;
    F<std::uint64_t>(rec, 0x158) = 0x1014b6e91e8ull;
    r160->ptr = r160->buf;
    std::memcpy(r160->buf, "small", 6);
    r160->len = 5;
    F<std::uint64_t>(rec, 0x180) = 0;
    StrInitEmpty(&s70);
    F<std::uint64_t>(rec, 0x140) = GB_G(std::uint64_t, 0x140c7cfb0);
    F<std::uint64_t>(rec, 0x148) = 0;
    F<std::uint64_t>(rec, 0x188) = 0;
    F<std::uint64_t>(rec, 0x190) = 0;
    rg.stage = 2;

    std::uint32_t result;
    {
        StrGuard g70{&s70};
        sub_14067dc70(o50, lua, &s70);
        result = o50[0];
        if (static_cast<std::uint8_t>(result) == 0) {
            g70.s = nullptr;
            rg.stage = 0;
            goto dispose_tail;
        }
        {
            const char* env = getenv(GB_GP(const char, 0x140c7bd0e));  // "GT_VERIFY_LUA_MANIFESTLESS"
            const char* src = GB_GP(const char, 0x140c7bcfb);         // "example.world_menu"
            std::uint64_t n = 0x12;
            if (env != nullptr && env[0] == '1' && env[1] == 0) {
                n = 0x15;
                src = GB_GP(const char, 0x140c7bce5);  // "local.world_menu_demo"
            }
            name.ptr = name.buf;
            std::uint64_t len = n;
            name.ptr = static_cast<char*>(sub_140ad2550(&name, &len, 0));
            name.cap = len;
            std::memcpy(name.ptr, src, n);
            name.ptr[len] = 0;
            name.len = len;
        }
        {
            StrGuard gname{&name};
            std::uint32_t r = sub_140674890(lua, &name, handle, rec);
            if (static_cast<std::uint8_t>(r) != 0) {
                result = r;
                if (F<std::uint8_t>(rec, 0x15c) != 0)
                    result = static_cast<std::uint32_t>(F<std::uint8_t>(rec, 0x15d)) ^ 1u;
            }
            gname.s = nullptr;
        }
        StrDispose(&name);
        g70.s = nullptr;
        StrDispose(&s70);
    }

    if (static_cast<std::uint8_t>(result) != 0) {
        result = 0;
    } else {
        void* app = ctx[0];
        float x = 0.0f;
        float y = 0.0f;
        std::uint32_t r = sub_140579270(F<void*>(app, 0x112f8), handle, &x, &y);
        if (static_cast<std::uint8_t>(r) == 0) {
            result = r;
        } else if (0.0f > x) {
        } else if (0.0f > y) {
        } else if (x >= static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0))) {
        } else if (!(y >= static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)))) {
            sub_140061ac0(ctx[0], x, y);
            sub_1400ed0b0(ctx[0], x, y);
            result = static_cast<std::uint8_t>(r);
        }
    }
    {
        void* ctrl = F<void*>(rec, 0x190);
        if (ctrl != nullptr) sub_1400057b0(ctrl);
    }
    StrDispose(r160);
    rg.stage = 0;

dispose_tail:
    StrDispose(rd8);
    StrDispose(rb8);
    StrDispose(r98);
    StrDispose(r78);
    StrDispose(r58);
    StrDispose(r38);
    StrDispose(r18);
    return result;
}

// ---------------------------------------------------------------------------
// 0x140542020: pass the current viewport to the native sprite scenes.
void UpdateNativeSpriteViewports(std::uint8_t* app) {
    struct Params {
        float r[4];
        std::uint64_t z[3];
    };
    void* scene = F<void*>(app, 0x11300);
    if (scene != nullptr) {
        if (F<std::uint8_t>(app, 0xedbc) == 0) return;
        Params p;
        p.r[0] = F<float>(app, 0x3cc0);
        p.r[1] = F<float>(app, 0x3cc4);
        p.r[2] = F<float>(app, 0x3ca0);
        p.r[3] = F<float>(app, 0x3ca0);
        p.z[0] = 0;
        p.z[1] = 0;
        p.z[2] = 0;
        sub_1404d2550(scene, &p);
    }
    void* scene2 = F<void*>(app, 0x11308);
    if (scene2 == nullptr) return;
    if (F<std::uint8_t>(app, 0xedbc) == 0) return;
    Params p;
    p.r[0] = F<float>(app, 0x3cc0);
    p.r[1] = F<float>(app, 0x3cc4);
    p.r[2] = F<float>(app, 0x3ca0);
    p.r[3] = F<float>(app, 0x3ca0);
    p.z[0] = 0;
    p.z[1] = 0;
    p.z[2] = 0;
    sub_1404b5c60(scene2, &p);
}

// ---------------------------------------------------------------------------
// 0x140542100: refresh the native sprite scene for the current screen size.
void RefreshNativeSpriteScene(std::uint8_t* app) {
    void** holder = F<void**>(app, 0x11300);
    if (holder == nullptr) return;
    std::uint8_t* s = static_cast<std::uint8_t*>(*holder);
    std::int32_t hi = *GB_G(std::int32_t*, 0x140d099b0);
    float w = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
    if (F<std::uint8_t>(s, 0x91) != 0) {
        void* ex = sub_140af2120(16);
        ExFreeGuard g{ex};
        sub_140aa5ba0(ex, GB_GP(const char, 0x140c7bd70));  // "native sprite scene is not reentrant"
        g.p = nullptr;
        sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    F<std::uint8_t>(s, 0x91) = 1;
    float h = static_cast<float>(hi);
    if (!(0.0f >= w) && !(0.0f >= h) && !(w > 65536.0f) && !(h > 65536.0f)) {
        struct BusyReset {
            std::uint8_t* s;
            ~BusyReset() {
                if (s != nullptr) F<std::uint8_t>(s, 0x91) = 0;
            }
        } br{s};
        sub_1404d03b0(s, 1, 0, w, h, 0);
        br.s = nullptr;
    } else {
        std::uint8_t* b = F<std::uint8_t*>(s, 0x40);
        std::uint8_t* e = F<std::uint8_t*>(s, 0x48);
        F<std::uint8_t>(s, 0x90) = 1;
        F<std::uint8_t>(s, 0x88) = 0;
        if (b != e) {
            for (std::uint8_t* it = b; it != e; it += 0x50) StrDispose(reinterpret_cast<RawString*>(it));
            F<std::uint8_t*>(s, 0x48) = b;
        }
        try {
            sub_140acf670(s + 0x98, 0, F<std::uint64_t>(s, 0xa0), GB_GP(const char, 0x140c7bd98), 0x1e);
        } catch (...) {
        }
    }
    F<std::uint8_t>(s, 0x91) = 0;
}

// Shared prologue of 0x140542290 / 0x140542340.
namespace {
inline void DungeonReleaseInput(void* app) {
    std::uint32_t key = HeldKey();
    if (key != 0) {
        sub_14006c750(app, key);
        HeldKey() = 0;
    }
    if (GB_G(std::uint8_t, 0x140deff3f) != 0) {
        sub_14006c8d0(app);
        GB_G(std::uint8_t, 0x140deff3f) = 0;
    }
    if (GB_G(std::uint8_t, 0x140deff3d) != 0) {
        F<std::uint8_t>(app, 0x11448) = 0;
        sub_1405d3270(1, GB_G(float, 0x140deff44), GB_G(float, 0x140deff48), 0);
        GB_G(std::uint8_t, 0x140deff3d) = 0;
    }
}
}  // namespace

// 0x140542290
void DungeonReleaseHeldInput(void** app_holder) {
    DungeonReleaseInput(*app_holder);
    GB_G(std::uint8_t, 0x140deff3e) = 0;
}

// ---------------------------------------------------------------------------
// 0x140542340: native Lua dungeon failure report.
int DungeonReportFailure(void** ctx, const char** reason) {
    void** app_holder = static_cast<void**>(ctx[0]);
    DungeonReleaseInput(*app_holder);
    GB_G(std::uint8_t, 0x140deff3e) = 0;
    sub_1405c0d60(GB_GP(const char, 0x140c7bdb8), GB_G(std::uint32_t, 0x140deff10), *reason);
    std::uint8_t* app = static_cast<std::uint8_t*>(ctx[1]);
    std::uint8_t* node = F<std::uint8_t*>(app, 0xed80);
    if (node != nullptr) {
        std::uint8_t* header = app + 0xed78;
        std::int32_t key = F<std::int32_t>(app, 0xedb8);
        std::uint8_t* lb = header;
        do {
            std::uint8_t* l = F<std::uint8_t*>(node, 0x10);
            std::uint8_t* r = F<std::uint8_t*>(node, 0x18);
            if (key > F<std::int32_t>(node, 0x20)) {
                node = r;
            } else {
                lb = node;
                node = l;
            }
        } while (node != nullptr);
        if (header != lb && key >= F<std::int32_t>(lb, 0x20)) {
            double x = static_cast<double>(F<float>(lb, 0x50));
            sub_140305160(GB_GP(const char, 0x140c7bde0), F<const char*>(app, 0xec78), key, x,
                          static_cast<double>(F<float>(lb, 0x54)), static_cast<double>(F<float>(lb, 0xf8)),
                          static_cast<double>(F<float>(lb, 0xfc)),
                          static_cast<std::uint32_t>(F<std::uint8_t>(lb, 0x2f1)), F<std::uint64_t>(app, 0xed98));
        }
    }
    return FlushStdout();
}

// ---------------------------------------------------------------------------
// 0x140542500: native Lua dungeon phase report.
int DungeonReportPhase(void** session, std::uint64_t* connection, std::uint8_t* app, std::uint8_t* world,
                       std::uint8_t* avatars, std::uint32_t phase) {
    GB_G(std::uint64_t, 0x140deff00) = 0;
    GB_G(std::uint32_t, 0x140deff10) = phase;
    GB_G(void*, 0x140defe88) = *session;
    std::uint64_t nodes = static_cast<std::uint64_t>(
        (F<std::int64_t>(world, 0x4d0) - F<std::int64_t>(world, 0x4c8)) >> 3) * 0xfafafafafafafafbull;
    sub_140305160(GB_GP(const char, 0x140c7be50), phase, *connection,
                  static_cast<std::uint64_t>(F<std::uint32_t>(app, 0x10e30)), F<std::uint64_t>(world, 0x510),
                  F<std::uint64_t>(world, 0x518), F<std::uint64_t>(avatars, 0x168), nodes,
                  F<double>(world, 0x520), F<const char*>(world, 0x78));
    return FlushStdout();
}

// ---------------------------------------------------------------------------
// 0x1405425d0
void DungeonReleaseHeldKey(void** app_holder) {
    std::uint32_t key = HeldKey();
    if (key != 0) {
        sub_14006c750(*app_holder, key);
        HeldKey() = 0;
    }
}

// ---------------------------------------------------------------------------
// 0x140542600: hold left/right until the avatar is within 10 units of
// target_x; returns 1 once it stands still there.
namespace {
inline void DungeonPressKey(void** holder, std::uint32_t key) {
    std::uint32_t cur = HeldKey();
    if (cur == key) return;
    if (cur == 0) {
        HeldKey() = key;
        sub_140072850(*holder, key);
    } else {
        sub_14006c750(*holder, cur);
        HeldKey() = key;
        sub_140072850(*holder, key);
    }
}
}  // namespace

std::uint32_t DungeonSteerTo(void** ctx, float target_x) {
    void** holder = static_cast<void**>(ctx[2]);
    std::uint32_t cur = HeldKey();
    if (*static_cast<std::uint8_t*>(ctx[0]) == 0 || *static_cast<std::uint8_t*>(ctx[1]) == 0) {
        if (cur != 0) {
            sub_14006c750(*holder, cur);
            HeldKey() = 0;
        }
        return 0;
    }
    float d = target_x - F<float>(*static_cast<void**>(ctx[3]), 0x50);
    if (d > 10.0f) {
        DungeonPressKey(holder, 0x4000004f);
        return 0;
    }
    if (-10.0f > d) {
        DungeonPressKey(holder, 0x40000050);
        return 0;
    }
    if (cur != 0) {
        sub_14006c750(*holder, cur);
        HeldKey() = 0;
    }
    if (!(10.0f >= __builtin_fabsf(d))) return 0;
    std::uint8_t* av = *static_cast<std::uint8_t**>(ctx[3]);
    std::uint32_t r = F<std::uint8_t>(av, 0x2f1);
    if (r == 0) return 0;
    if (!(0.0f == F<float>(av, 0xf8))) return 0;
    return (0.0f == F<float>(av, 0xfc)) ? 1u : 0u;
}

// ---------------------------------------------------------------------------
// 0x1405427c0: click the screen position of an action record.
std::uint32_t ClickActionRecord(void** ctx, std::uint8_t* record) {
    std::uint32_t r = *static_cast<std::uint8_t*>(ctx[0]);
    if (r == 0) return r;
    std::uint64_t key = F<std::uint64_t>(record, 0);
    if (key == 0) return 0;
    r = F<std::uint8_t>(record, 0x15d);
    if (r == 0) return r;
    r = F<std::uint8_t>(record, 0x15c);
    if (r == 0) return r;
    float x = 0.0f;
    float y = 0.0f;
    r = sub_140579270(F<void*>(ctx[1], 0x112f8), key, &x, &y);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    if (0.0f > x) return 0;
    if (0.0f > y) return 0;
    if (x >= static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0))) return 0;
    if (y >= static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0))) return 0;
    std::uint8_t saved = static_cast<std::uint8_t>(r);
    void* app = ctx[1];
    std::uint64_t rkey = F<std::uint64_t>(record, 0);
    GB_G(std::uint32_t, 0x140deff20) = F<std::uint32_t>(app, 0xe030);
    GB_G(float, 0x140deff44) = x;
    GB_G(float, 0x140deff48) = y;
    GB_G(std::uint8_t, 0x140deff41) = F<std::uint64_t>(ctx[2], 0x330) == rkey;
    std::uint64_t pending = *static_cast<std::uint64_t*>(ctx[3]);
    GB_G(std::uint32_t, 0x140deff24) += 1;
    GB_G(std::uint8_t, 0x140deff3d) = 1;
    GB_G(std::uint64_t, 0x140deff08) = pending;
    sub_140061ac0(app, x, y);
    return saved;
}

// ---------------------------------------------------------------------------
// 0x140542900: verify that every action record is drawn at its layout
// position (within 0.1 px).
std::uint32_t VerifyActionRecordPositions(void** ctx) {
    std::uint8_t* world = static_cast<std::uint8_t*>(ctx[0]);
    std::uint8_t* end = F<std::uint8_t*>(world, 0x4d0);
    std::uint8_t* begin = F<std::uint8_t*>(world, 0x4c8);
    if (end == begin) return 0;
    std::uint32_t result = *static_cast<std::uint8_t*>(ctx[1]);
    if (static_cast<std::uint8_t>(result) == 0) return result;
    std::uint8_t* layout = **static_cast<std::uint8_t***>(ctx[2]);
    alignas(16) std::uint8_t lay[0x50];
    std::memcpy(lay, layout + 0x198, 0x50);
    result = layout[0x198];
    if (static_cast<std::uint8_t>(result) == 0) return result;
    std::uint8_t* app = static_cast<std::uint8_t*>(ctx[3]);
    if (F<std::uint64_t>(lay, 8) != static_cast<std::uint64_t>(F<std::uint32_t>(app, 0x10e30))) return 0;

    std::uint8_t* ent = F<std::uint8_t*>(app, 0xc890);
    float dy = 0.0f;
    float dx = 0.0f;
    struct Xf {
        float f[4];
        std::uint64_t z;
    } xf;
    double scale = F<double>(lay, 0x20);
    xf.f[0] = static_cast<float>(F<double>(lay, 0x10));
    xf.f[1] = static_cast<float>(F<double>(lay, 0x18));
    xf.f[2] = static_cast<float>(F<double>(lay, 0x20));
    xf.f[3] = static_cast<float>(F<double>(lay, 0x20));
    xf.z = 0;
    if (ent != nullptr) {
        do {
            std::uint32_t align = sub_1405f3040(ent);
            V2 size;
            sub_1405fa930(&size, ent);
            V2 off;
            sub_1405c0e40(&off, &size, align);
            V2 pos;
            sub_1405faaa0(&pos, ent);
            ent = F<std::uint8_t*>(ent, 0xd0);
            dx = dx + (pos.x - off.x);
            dy = dy + (pos.y - off.y);
        } while (ent != nullptr);
        begin = F<std::uint8_t*>(world, 0x4c8);
        end = F<std::uint8_t*>(world, 0x4d0);
        if (begin == end) return result;
        app = static_cast<std::uint8_t*>(ctx[3]);
    }
    for (std::uint8_t* rec = begin;;) {
        float sx = 0.0f;
        float sy = 0.0f;
        result = sub_140579270(F<void*>(app, 0x112f8), F<std::uint64_t>(rec, 0), &sx, &sy);
        if (static_cast<std::uint8_t>(result) == 0) return 0;
        if (F<std::uint8_t>(rec, 0x15f) != 0) {
            V2 lp;
            lp.x = static_cast<float>(F<double>(rec, 0x128));
            lp.y = static_cast<float>(F<double>(rec, 0x130));
            std::uint64_t packed;
            std::memcpy(&packed, &lp, 8);
            std::uint64_t t = sub_1407a65a0(&xf, packed);
            float tx;
            float ty;
            std::uint32_t lo = static_cast<std::uint32_t>(t);
            std::uint32_t hi = static_cast<std::uint32_t>(t >> 32);
            std::memcpy(&tx, &lo, 4);
            std::memcpy(&ty, &hi, 4);
            float ex = static_cast<float>(F<double>(rec, 0x138) * scale * 0.5);
            ex = ex + tx;
            ex = ex + dx;
            if (__builtin_fabsf(sx - ex) > 0.1f) return 0;
            float ey = static_cast<float>(0.5 * (scale * F<double>(rec, 0x140)));
            ey = ey + ty;
            ey = ey + dy;
            if (__builtin_fabsf(sy - ey) > 0.1f) return 0;
        }
        rec += 0x198;
        if (rec == end) return result;
        app = static_cast<std::uint8_t*>(ctx[3]);
    }
}

// ---------------------------------------------------------------------------
// Shared body of 0x140542bf0 (DUNGEONDEMO) / 0x14054ad80 (LASERDEMO).
namespace {
inline void EnterDemoWorld(std::uint8_t* app, const char* world_name) {
    RawString s;
    std::uint8_t alloc;
    sub_140075c40(&s, world_name, &alloc);
    {
        StrGuard g{&s};
        sub_140184b70(app + 0x11020, &s);
    }
}
}  // namespace

// 0x140542bf0
std::uint32_t DungeonDemoDriveWorld(void** ctx) {
    std::uint32_t r = F<std::uint8_t>(ctx[0], 0x49);
    if (r == 0) return r;
    r = F<std::uint8_t>(ctx[1], 0xf);
    if (r == 0) return r;
    r = *static_cast<std::uint8_t*>(ctx[2]);
    if (r != 0) return r;
    std::uint8_t* app = static_cast<std::uint8_t*>(ctx[3]);
    std::int32_t state = F<std::int32_t>(app, 0xe08);
    if (state == 6) {
        if (F<std::uint8_t>(ctx[4], 0x18c) == 0) return r;
        if (GB_G(std::uint8_t, 0x140deff3c) != 0) return r;
        std::uint32_t key = HeldKey();
        if (key != 0) {
            sub_14006c750(*static_cast<void**>(ctx[5]), key);
            HeldKey() = 0;
            app = static_cast<std::uint8_t*>(ctx[3]);
        }
        sub_1400022a0(app + 0xdc00);
        GB_G(std::uint8_t, 0x140deff3c) = 1;
        return 0;
    }
    if (state != 5) return r;
    if (F<std::uint64_t>(app, 0x110a8) == 0) return r;
    if (F<std::uint8_t>(app, 0x1125c) != 0) return r;
    if (static_cast<std::uint32_t>(F<std::int32_t>(app, 0x1cc) - F<std::int32_t>(app, 0xd2f8)) <= 0x2bb) return 0;
    if (*static_cast<std::uint64_t*>(ctx[6]) - GB_G(std::uint64_t, 0x140defe90) <= 0xbb7) return 0;
    EnterDemoWorld(app, GB_GP(const char, 0x140c7becd));  // "DUNGEONDEMO"
    std::uint64_t now = *static_cast<std::uint64_t*>(ctx[6]);
    GB_G(std::uint8_t, 0x140deff3c) = 0;
    GB_G(std::uint64_t, 0x140defe90) = now;
    return 0;
}

// ---------------------------------------------------------------------------
// 0x140542d60: walk towards the nearest action record and click it.
void DungeonWalkToNearestAction(void** ctx) {
    std::uint8_t* world = static_cast<std::uint8_t*>(ctx[1]);
    if (*static_cast<std::uint8_t*>(ctx[0]) == 0 || F<std::uint8_t>(world, 0x48d) == 0 ||
        F<std::uint8_t*>(world, 0x4e8) == F<std::uint8_t*>(world, 0x4e0)) {
        std::uint32_t key = HeldKey();
        if (key != 0) {
            sub_14006c750(*static_cast<void**>(ctx[2]), key);
            HeldKey() = 0;
        }
        return;
    }
    std::uint8_t* end = F<std::uint8_t*>(world, 0x4e8);
    std::uint8_t* rec = F<std::uint8_t*>(world, 0x4e0);
    double ax = static_cast<double>(F<float>(*static_cast<void**>(ctx[3]), 0x50));
    double best = 1.7976931348623157e308;
    std::uint8_t* nearest = nullptr;
    do {
        double v = __builtin_fabs(F<double>(rec, 0x138) * 0.5 + F<double>(rec, 0x128) - ax);
        if (best > v) nearest = rec;
        best = (v < best) ? v : best;
        rec += 0x198;
    } while (rec != end);
    double cx = 0.5 * F<double>(nearest, 0x138) + F<double>(nearest, 0x128);
    double off = (cx >= ax) ? -54.0 : 54.0;

    void** sub = static_cast<void**>(ctx[4]);
    std::uint32_t cur = HeldKey();
    void** holder = static_cast<void**>(sub[2]);
    bool release = true;
    if (*static_cast<std::uint8_t*>(sub[0]) != 0 && *static_cast<std::uint8_t*>(sub[1]) != 0) {
        float d = static_cast<float>(off + cx) - F<float>(*static_cast<void**>(sub[3]), 0x50);
        if (d > 10.0f) {
            release = false;
            if (cur != 0x4000004f) {
                if (cur != 0) sub_14006c750(*holder, cur);
                HeldKey() = 0x4000004f;
                sub_140072850(*holder, 0x4000004f);
            }
        } else if (-10.0f > d) {
            release = false;
            if (cur != 0x40000050) {
                if (cur != 0) sub_14006c750(*holder, cur);
                HeldKey() = 0x40000050;
                sub_140072850(*holder, 0x40000050);
            }
        }
    }
    if (release && cur != 0) {
        sub_14006c750(*holder, cur);
        HeldKey() = 0;
    }
    if (!(68.0 >= best)) return;
    if (*static_cast<std::uint64_t*>(ctx[5]) - GB_G(std::uint64_t, 0x140defe98) <= 0x289) return;
    if (static_cast<std::uint8_t>(sub_1405427c0(ctx[6], static_cast<std::uint8_t*>(ctx[1]) + 0x330)) != 0)
        GB_G(std::uint64_t, 0x140defe98) = *static_cast<std::uint64_t*>(ctx[5]);
}

// ---------------------------------------------------------------------------
// 0x140545c10: stop the worker, reset its shared state and drop the
// instance hooks (std::function body; self+0x10 owner, self+0x18 ctrl).
void StopVerificationWorker(std::uint8_t* self) {
    std::uint8_t* w = F<std::uint8_t*>(F<void*>(self, 0x10), 0xf8);
    __atomic_exchange_n(&F<std::uint8_t>(w, 0x80), static_cast<std::uint8_t>(1), __ATOMIC_SEQ_CST);
    if (F<std::uint64_t>(w, 0x88) != 0) sub_140ace5a0(w + 0x88);
    void* mutex = w + 0x20;
    int err = pthread_mutex_lock(mutex);
    if (err != 0) sub_140b99eb0(err);
    std::uint64_t gen = F<std::uint64_t>(w, 0x78);
    // state = {} (move-assigned from a value-initialised temporary)
    F<std::int32_t>(w, 0x28) = 0;
    RawString* a = static_cast<RawString*>(P(w, 0x30));
    a->ptr[0] = 0;
    a->len = 0;
    RawString* b = static_cast<RawString*>(P(w, 0x50));
    b->ptr[0] = 0;
    b->len = 0;
    F<std::int32_t>(w, 0x70) = 0;
    F<std::uint64_t>(w, 0x78) = gen + 1;
    pthread_mutex_unlock(mutex);

    void** cur = GB_G(void**, 0x140d04f10);
    if (*cur == self + 0x10) {
        *cur = nullptr;
        *GB_G(void**, 0x140d04f50) = nullptr;
        *GB_G(void**, 0x140d04ea0) = nullptr;
    }
    // three empty std::function objects (0x20 each)
    alignas(16) std::uint64_t fn[12] = {};
    sub_14063dbf0(F<void*>(F<void*>(self, 0x10), 0x10), fn);
    using Mgr = void (*)(void*, void*, int);
    if (fn[10] != 0) reinterpret_cast<Mgr>(fn[10])(&fn[8], &fn[8], 3);
    if (fn[6] != 0) reinterpret_cast<Mgr>(fn[6])(&fn[4], &fn[4], 3);
    if (fn[2] != 0) reinterpret_cast<Mgr>(fn[2])(&fn[0], &fn[0], 3);
    void* ctrl = F<void*>(self, 0x18);
    if (ctrl != nullptr) SpReleaseInline(ctrl);
}

// ---------------------------------------------------------------------------
// 0x140545fb0: native Lua instance readiness.
std::uint32_t NativeLuaInstanceReady(std::uint8_t* app) {
    void* ctrl = F<void*>(app, 0xe4b0);
    void* px = F<void*>(app, 0xe4a8);
    std::uint32_t r;
    if (ctrl != nullptr) SpAddRef(ctrl);
    void** inst = F<void**>(app, 0xe490);
    if (inst == nullptr) {
        if (px == nullptr) {
            if (ctrl == nullptr) return 0;
            r = 0;
        } else {
            r = sub_140675a20(px);
        }
    } else {
        std::uint8_t* obj = static_cast<std::uint8_t*>(*inst);
        void* ctrl2 = F<void*>(obj, 0x140);
        void*** p2 = F<void***>(obj, 0x138);
        if (ctrl2 == nullptr) {
            if (px != nullptr) {
                r = sub_140675a20(px);
                if (static_cast<std::uint8_t>(r) == 0 && p2 != nullptr) {
                    std::uint8_t* q = static_cast<std::uint8_t*>(**p2);
                    if (q != nullptr) r = F<std::uint8_t>(q, 0x98);
                }
            } else {
                r = 0;
                if (p2 != nullptr) {
                    std::uint8_t* q = static_cast<std::uint8_t*>(**p2);
                    if (q != nullptr) r = F<std::uint8_t>(q, 0x98);
                }
            }
        } else {
            SpAddRef(ctrl2);
            bool done = false;
            if (px != nullptr) {
                r = sub_140675a20(px);
                done = static_cast<std::uint8_t>(r) != 0;
            }
            if (!done) {
                r = 0;
                if (p2 != nullptr) {
                    std::uint8_t* q = static_cast<std::uint8_t*>(**p2);
                    if (q != nullptr) r = F<std::uint8_t>(q, 0x98);
                }
            }
            if (F<std::uint64_t>(ctrl2, 8) == 0x100000001ull) {
                std::uint8_t keep = static_cast<std::uint8_t>(r);
                F<std::uint64_t>(ctrl2, 8) = 0;
                GB_VCALL(void(void*), ctrl2, 0x10)(ctrl2);
                GB_VCALL(void(void*), ctrl2, 0x18)(ctrl2);
                r = keep;
            } else if (__atomic_sub_fetch(&F<std::int32_t>(ctrl2, 8), 1, __ATOMIC_SEQ_CST) == 0) {
                std::uint8_t keep = static_cast<std::uint8_t>(r);
                sub_140077ce0(ctrl2);
                r = keep;
            }
        }
    }
    if (ctrl != nullptr) {
        if (F<std::uint64_t>(ctrl, 8) == 0x100000001ull) {
            std::uint8_t keep = static_cast<std::uint8_t>(r);
            F<std::uint64_t>(ctrl, 8) = 0;
            GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
            GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
            return keep;
        }
        if (__atomic_sub_fetch(&F<std::int32_t>(ctrl, 8), 1, __ATOMIC_SEQ_CST) == 0) {
            std::uint8_t keep = static_cast<std::uint8_t>(r);
            sub_140077ce0(ctrl);
            return keep;
        }
    }
    return r;
}

// 0x140546210
std::uint32_t NativeLuaInstanceReadyGated(std::uint8_t* app) {
    if (F<std::int32_t>(app, 0xe08) == 6 && F<std::uint8_t>(app, 0xedbc) != 0) return sub_140545fb0(app);
    return 0;
}

// ---------------------------------------------------------------------------
// 0x140546230: deferred callback capturing {app, instance handle, weak ctrl}.
void DeferredEnterInstance(void** self) {
    void** cap = static_cast<void**>(*self);
    void* wctrl = cap[2];
    if (wctrl == nullptr) return;
    std::int32_t* uc = &F<std::int32_t>(wctrl, 8);
    std::int32_t old = *uc;
    for (;;) {
        if (old == 0) return;
        if (__atomic_compare_exchange_n(uc, &old, old + 1, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) break;
    }
    if (old == 0x7fffffff) __builtin_trap();

    CtrlReleaseGuard g_outer{wctrl};
    if (*uc == 0) return;
    std::uint64_t handle = reinterpret_cast<std::uint64_t>(cap[1]);
    if (handle == 0) return;
    std::uint8_t* app = static_cast<std::uint8_t*>(cap[0]);
    void* ictrl = F<void*>(app, 0xe4b0);
    std::uint64_t ipx = F<std::uint64_t>(app, 0xe4a8);
    if (ictrl != nullptr) SpAddRef(ictrl);
    CtrlReleaseGuard g_inner{ictrl};
    if (ipx != handle) return;
    app = static_cast<std::uint8_t*>(cap[0]);
    if (F<std::int32_t>(app, 0xe08) != 6 || F<std::uint8_t>(app, 0xedbc) == 0 ||
        F<std::uint64_t>(app, 0xc890) == 0 || F<std::uint64_t>(app, 0xc8b8) == 0)
        return;
    if (static_cast<std::uint8_t>(sub_140545fb0(app)) != 0) return;
    if (sub_140061dd0(cap[0]) != 0) return;
    if (SDL_GetKeyboardFocus() == nullptr) return;
    std::uint8_t* a = static_cast<std::uint8_t*>(cap[0]);
    if (sub_1402ad230(a + 0xbb38) != 0) return;
    void** p = F<void**>(a, 0xbab8);
    if (p != nullptr && *p != nullptr) return;
    if (F<std::uint64_t>(a, 0xd648) != 0) return;
    if (F<std::uint64_t>(a, 0xb6e8) != 0) return;
    if (F<std::uint64_t>(a, 0xb980) != 0) return;
    std::uint8_t* q = F<std::uint8_t*>(a, 0xba28);
    if (q != nullptr && F<std::uint8_t>(q, 0x1b9) != 0) return;
    if (F<std::uint64_t>(a, 0xba30) != 0) return;
    if (F<std::uint64_t>(a, 0xc590) != 0) return;
    if (sub_1402f7930(a + 0xc778) != 0) return;
    if (F<std::uint8_t>(a, 0x1e4) != 0) return;
    std::uint8_t busy = F<std::uint8_t>(a, 0xe6a0);
    if (ictrl != nullptr) {
        g_inner.c = nullptr;
        sub_1400057b0(ictrl);
    }
    if (busy != 0) return;
    sub_1403a6260(cap[0], 1);
}

// ---------------------------------------------------------------------------
// 0x1405464c0: destructor of the verification-state object.
void VerificationStateDestroy(std::uint8_t* o) {
    StrDisposeAt(o, 0x528);
    sub_1403d7cd0(o + 0x4f8);
    sub_1403d7cd0(o + 0x4e0);
    sub_1403d7cd0(o + 0x4c8);
    if (void* c = F<void*>(o, 0x4c0)) SpReleaseInline(c);
    StrDisposeAt(o, 0x490);
    StrDisposeAt(o, 0x408);
    StrDisposeAt(o, 0x3e8);
    StrDisposeAt(o, 0x3c8);
    StrDisposeAt(o, 0x3a8);
    StrDisposeAt(o, 0x388);
    StrDisposeAt(o, 0x368);
    StrDisposeAt(o, 0x348);
    if (void* c = F<void*>(o, 0x328)) SpReleaseInline(c);
    StrDisposeAt(o, 0x2f8);
    StrDisposeAt(o, 0x270);
    StrDisposeAt(o, 0x250);
    StrDisposeAt(o, 0x230);
    StrDisposeAt(o, 0x210);
    StrDisposeAt(o, 0x1f0);
    StrDisposeAt(o, 0x1d0);
    StrDisposeAt(o, 0x1b0);
    sub_1403d7940(o + 0x38);
    StrDisposeAt(o, 0x18);
}

// ---------------------------------------------------------------------------
// 0x140547c20: run every native self-test; all of them are always executed.
std::uint32_t RunNativeSelfTests(std::uint8_t* app) {
    std::uint32_t r0 = sub_140546840(app + 0xdc00);
    void* ctrl_a = nullptr;
    std::uint64_t pa[2];
    void** inst = F<void**>(app, 0xe490);
    if (inst != nullptr) {
        std::uint8_t* obj = static_cast<std::uint8_t*>(*inst);
        pa[0] = F<std::uint64_t>(obj, 0x168);
        ctrl_a = F<void*>(obj, 0x170);
        if (ctrl_a != nullptr) SpAddRef(ctrl_a);
    } else {
        pa[0] = 0;
    }
    CtrlReleaseGuard ga{ctrl_a};
    std::uint64_t pb[2];
    pb[0] = F<std::uint64_t>(app, 0xe498);
    void* ctrl_b = F<void*>(app, 0xe4a0);
    std::uint32_t r1;
    if (ctrl_b != nullptr) {
        SpAddRef(ctrl_b);
        CtrlReleaseGuard gb{ctrl_b};
        pb[1] = reinterpret_cast<std::uint64_t>(ctrl_b);
        pa[1] = reinterpret_cast<std::uint64_t>(ctrl_a);
        r1 = sub_1404a7550(pb, pa);
        gb.c = nullptr;
        sub_1400057b0(ctrl_b);
    } else {
        pa[1] = reinterpret_cast<std::uint64_t>(ctrl_a);
        pb[1] = 0;
        r1 = sub_1404a7550(pb, pa);
    }
    ga.c = nullptr;
    if (ctrl_a != nullptr) sub_1400057b0(ctrl_a);

    std::uint32_t r2 = sub_1405979f0();
    std::uint8_t r3 = sub_14053d730(app);
    std::uint32_t r4 = sub_1405309e0(app + 0x2220);
    std::uint8_t r5 = sub_140539c80(app + 0x2220);
    std::uint32_t r6 = sub_1405b0cd0();
    std::uint8_t b24 = sub_140517ed0();
    std::uint8_t b25 = sub_1401a2c10(app + 0x2220);
    std::uint8_t b26 = sub_14051f130(app + 0x2220);
    std::uint8_t b27 = sub_14052ebd0(app + 0x2220);
    std::uint8_t b28 = sub_1405246d0(app + 0x2220);
    std::uint8_t b29 = sub_1404d2970();
    std::uint8_t b2a = sub_1404d3a10();
    std::uint8_t b2b = sub_1404ec6b0();
    std::uint8_t b2c = sub_1404c6210();
    std::uint8_t b2d = sub_1405139e0();
    std::uint8_t b2e = sub_1404bcae0();
    std::uint8_t b2f = sub_1404b09f0();
    std::uint32_t r7 = sub_1404b80c0(app + 0x2220);

    auto low_and = [](std::uint32_t full, std::uint32_t other) -> std::uint32_t {
        return (full & 0xffffff00u) | ((full & other) & 0xffu);
    };
    std::uint32_t v = low_and(r0, r1);
    if (static_cast<std::uint8_t>(v) == 0) return v;
    v = low_and(r2, r3);
    if (static_cast<std::uint8_t>(v) == 0) return v;
    v = low_and(r4, r5);
    if (static_cast<std::uint8_t>(v) == 0) return v;
    v = low_and(r6, b24);
    if (static_cast<std::uint8_t>(v) == 0) return v;
    v = static_cast<std::uint8_t>(b25 & b26);
    if (v == 0) return v;
    v = static_cast<std::uint8_t>(b27 & b28);
    if (v == 0) return v;
    v = static_cast<std::uint8_t>(b29 & b2a);
    if (v == 0) return v;
    std::uint32_t d = static_cast<std::uint8_t>(b2d & b2e & b2f) & r7;
    std::uint32_t e = static_cast<std::uint8_t>(b2b & b2c);
    return e != 0 ? d : e;
}

// ---------------------------------------------------------------------------
// 0x14054a780: atexit destructor (vector buffer of the object behind the
// refptr 0x140d04aa0).
void StaticVectorDtor() {
    std::uint8_t* o = GB_G(std::uint8_t*, 0x140d04aa0);
    void* b = F<void*>(o, 0xe0);
    if (b == nullptr) return;
    sub_140af1ff0(b, F<std::uint64_t>(o, 0xf0) - reinterpret_cast<std::uint64_t>(b));
}

// 0x14054a7b0: atexit destructor of the two laser-GUI static strings.
void LaserGuiStringsDtor() {
    StrDispose(GB_GP(RawString, 0x140df0280));
    StrDispose(GB_GP(RawString, 0x140df0260));
}

// ---------------------------------------------------------------------------
// 0x14054a810: LUA_LASER_GUI_<tag> report.
int LaserGuiReport(std::uint8_t* conn, std::uint8_t* app, std::uint64_t* scope, std::uint64_t* nodes,
                   std::uint64_t* visible, std::uint8_t* avatars, const char* tag) {
    sub_140305160(GB_GP(const char, 0x140c7d0e0), tag, GB_G(const char*, 0x140df0260), F<std::uint64_t>(conn, 0),
                  static_cast<std::uint64_t>(F<std::uint32_t>(app, 0x10e30)), *scope, *nodes, *visible,
                  F<std::uint64_t>(avatars, 0x168), GB_G(std::uint32_t, 0x140df02dc),
                  static_cast<std::uint32_t>(F<std::uint8_t>(conn, 0x4c)));
    return FlushStdout();
}

// ---------------------------------------------------------------------------
// 0x14054a8a0: result = <dir> + "/" + name + "." + ext, dir from the static
// string at 0x140defff0.
RawString* BuildPath(RawString* result, const RawString* name, const RawString* ext) {
    std::uint64_t dlen = GB_G(std::uint64_t, 0x140defff8);
    const char* dptr = GB_G(const char*, 0x140defff0);
    const char* kErr = GB_GP(const char, 0x140c7d158);  // "basic_string::append"

    // Moves the contents of rvalue `src` into fresh string `dst` (inline
    // basic_string move constructor; SSO copied in len+1 bytes).
    auto move_into = [](RawString* dst, RawString* src) {
        dst->ptr = dst->buf;
        if (src->ptr != src->buf) {
            dst->ptr = src->ptr;
            dst->cap = src->cap;
        } else {
            std::memcpy(dst->buf, src->buf, static_cast<std::uint32_t>(src->len + 1) & 0x3fu);
        }
        dst->len = src->len;
        src->ptr = src->buf;
        src->buf[0] = 0;
        src->len = 0;
    };

    RawString s1;
    StrInitEmpty(&s1);
    StrGuard g1{&s1};
    sub_140ad2260(&s1, dlen + 1);
    if (0x7ffffffffffffffeull - s1.len < dlen) sub_140b99a30(kErr);
    sub_140ad2390(&s1, dptr, dlen);
    if (s1.len == 0x7ffffffffffffffeull) sub_140b99a30(kErr);
    sub_140ad2390(&s1, GB_GP(const char, 0x140c7d16d), 1);  // "/"
    if (0x7ffffffffffffffeull - s1.len < name->len) sub_140b99a30(kErr);
    RawString* t = static_cast<RawString*>(sub_140ad2390(&s1, name->ptr, name->len));
    RawString s2;
    move_into(&s2, t);
    StrGuard g2{&s2};
    if (s2.len == 0x7ffffffffffffffeull) sub_140b99a30(kErr);
    t = static_cast<RawString*>(sub_140ad2390(&s2, GB_GP(const char, 0x140c7d16f), 1));  // "."
    RawString s3;
    move_into(&s3, t);
    StrGuard g3{&s3};
    if (0x7ffffffffffffffeull - s3.len < ext->len) sub_140b99a30(kErr);
    t = static_cast<RawString*>(sub_140ad2390(&s3, ext->ptr, ext->len));
    result->ptr = result->buf;
    if (t->ptr != t->buf) {
        result->ptr = t->ptr;
        result->cap = t->cap;
    } else {
        std::memcpy(result->buf, t->buf, t->len + 1);
    }
    result->len = t->len;
    t->ptr = t->buf;
    t->buf[0] = 0;
    t->len = 0;
    g3.s = nullptr;
    StrDispose(&s3);
    g2.s = nullptr;
    StrDispose(&s2);
    g1.s = nullptr;
    StrDispose(&s1);
    return result;
}

// ---------------------------------------------------------------------------
// 0x14054ad40: LUA_LASER_GUI_FAIL report.
int LaserGuiReportFailure(const char* reason) {
    sub_1405c0d60(GB_GP(const char, 0x140c7d178), GB_G(const char*, 0x140df0260), GB_G(std::uint32_t, 0x140df02d8),
                  reason);
    return FlushStdout();
}

// ---------------------------------------------------------------------------
// 0x14054ad80: laser demo world driver.
std::uint32_t LaserDemoDriveWorld(void** ctx) {
    std::uint32_t r = F<std::uint8_t>(ctx[0], 0x49);
    if (r == 0) return r;
    r = F<std::uint8_t>(ctx[1], 0xf);
    if (r == 0) return r;
    r = *static_cast<std::uint8_t*>(ctx[2]);
    if (r != 0) return r;
    std::uint8_t* app = static_cast<std::uint8_t*>(ctx[3]);
    std::int32_t state = F<std::int32_t>(app, 0xe08);
    if (state == 6) {
        if (F<std::uint8_t>(ctx[4], 0x18c) == 0) return r;
        if (GB_G(std::uint8_t, 0x140df0301) != 0) return r;
        sub_1400022a0(app + 0xdc00);
        GB_G(std::uint8_t, 0x140df0301) = 1;
        return r;
    }
    if (state != 5) return r;
    if (F<std::uint64_t>(app, 0x110a8) == 0) return r;
    if (F<std::uint8_t>(app, 0x1125c) != 0) return r;
    if (static_cast<std::uint32_t>(F<std::int32_t>(app, 0x1cc) - F<std::int32_t>(app, 0xd2f8)) <= 0x2bb) return 0;
    if (*static_cast<std::uint64_t*>(ctx[5]) - GB_G(std::uint64_t, 0x140df02a8) <= 0xbb7) return 0;
    EnterDemoWorld(app, GB_GP(const char, 0x140c7d19f));  // "LASERDEMO"
    std::uint64_t now = *static_cast<std::uint64_t*>(ctx[5]);
    GB_G(std::uint8_t, 0x140df0301) = 0;
    GB_G(std::uint64_t, 0x140df02a8) = now;
    return 0;
}

// ---------------------------------------------------------------------------
// 0x14054aec0: screen rectangle of an enabled TouchDrag entity (sum of the
// parent chain offsets, widened by its "touchPadding" rect).
std::uint32_t GetTouchDragRect(std::uint8_t* ent, float* rect) {
    if (ent == nullptr) return 0;
    RawString s;
    s.ptr = s.buf;
    std::memcpy(s.buf, "TouchDrag", 10);
    s.len = 9;
    void* comp;
    {
        StrGuard g{&s};
        comp = sub_1405e98f0(ent, &s);
        g.s = nullptr;
    }
    StrDispose(&s);
    if (comp == nullptr) return 0;
    std::uint8_t* vars = static_cast<std::uint8_t*>(comp) + 0x40;

    s.ptr = s.buf;
    std::memcpy(s.buf, "disabled", 9);
    s.len = 8;
    {
        StrGuard g{&s};
        std::uint8_t* v = static_cast<std::uint8_t*>(sub_1405cfad0(vars, &s));
        bool disabled;
        if (F<std::int32_t>(v, 0) != 0) {
            disabled = F<std::int32_t>(v, 0x10) != 0;
        } else {
            F<std::int32_t>(v, 0) = 5;
            F<std::int32_t>(v, 0x10) = 0;
            void* sig = F<void*>(v, 0x40);
            if (sig != nullptr) {
                sub_140088ca0(F<void*>(sig, 8), v);
                disabled = F<std::int32_t>(v, 0x10) != 0;
            } else {
                disabled = false;
            }
        }
        g.s = nullptr;
        StrDispose(&s);
        if (disabled) return 0;
    }

    {
        s.ptr = s.buf;
        std::uint64_t n = 0x15;
        s.ptr = static_cast<char*>(sub_140ad2550(&s, &n, 0));
        s.cap = n;
        std::memcpy(s.ptr, "limitedToThisFingerID", 21);
        s.ptr[n] = 0;
        s.len = n;
    }
    std::int32_t finger;
    {
        StrGuard g{&s};
        std::uint8_t* v = static_cast<std::uint8_t*>(sub_1405cfad0(vars, &s));
        bool known = true;
        if (F<std::int32_t>(v, 0) == 0) {
            F<std::int32_t>(v, 0) = 5;
            F<std::int32_t>(v, 0x10) = 0;
            void* sig = F<void*>(v, 0x40);
            if (sig == nullptr) {
                known = false;
            } else {
                sub_140088ca0(F<void*>(sig, 8), v);
            }
        }
        g.s = nullptr;
        if (known) {
            finger = F<std::int32_t>(v, 0x10);
            StrDispose(&s);
            if (static_cast<std::uint32_t>(finger - 1) <= 0xfffffffdu) return 0;
        } else {
            StrDispose(&s);
        }
    }

    V2 size;
    sub_1405fa930(&size, ent);
    std::uint32_t align = sub_1405f3040(ent);
    V2 off;
    sub_1405c0e40(&off, &size, align);
    V2 pos;
    sub_1405faaa0(&pos, ent);
    std::uint8_t* p = F<std::uint8_t*>(ent, 0xd0);
    float y = pos.y - off.y;
    float x = pos.x - off.x;
    while (p != nullptr) {
        std::uint32_t a2 = sub_1405f3040(p);
        V2 sz2;
        sub_1405fa930(&sz2, p);
        V2 o2;
        sub_1405c0e40(&o2, &sz2, a2);
        V2 p2;
        sub_1405faaa0(&p2, p);
        p = F<std::uint8_t*>(p, 0xd0);
        x = x + (p2.x - o2.x);
        y = y + (p2.y - o2.y);
    }
    rect[0] = x;
    rect[1] = y;
    rect[2] = size.x + x;
    rect[3] = size.y + y;

    std::uint8_t alloc;
    sub_140075c40(&s, GB_GP(const char, 0x140c7d1a9), &alloc);  // "touchPadding"
    StrGuard g{&s};
    std::uint8_t* v = static_cast<std::uint8_t*>(sub_1405cfad0(ent + 0x78, &s));
    float pl, pt, pr, pb;
    bool read = true;
    if (F<std::int32_t>(v, 0) == 0) {
        void* sig = F<void*>(v, 0x40);
        F<std::int32_t>(v, 0) = 8;
        F<std::uint64_t>(v, 0x10) = 0;
        F<std::uint64_t>(v, 0x18) = 0;
        if (sig == nullptr) {
            pl = pt = pr = pb = 0.0f;
            read = false;
        } else {
            sub_140088ca0(F<void*>(sig, 8), v);
        }
    }
    if (read) {
        pl = F<float>(v, 0x10);
        pt = F<float>(v, 0x14);
        pr = F<float>(v, 0x18);
        pb = F<float>(v, 0x1c);
    }
    float r0 = rect[0], r1 = rect[1], r2 = rect[2], r3 = rect[3];
    rect[0] = r0 - pl;
    rect[1] = r1 - pt;
    rect[2] = pr + r2;
    rect[3] = pb + r3;
    g.s = nullptr;
    StrDispose(&s);
    return 1;
}

// ---------------------------------------------------------------------------
// 0x14054b2b0: LUA_INSTANCE_CONSOLE_GATE report (first 32 calls only).
int InstanceConsoleGateReport(std::uint64_t* ids, std::uint64_t view, float* xy, std::uint8_t* gate) {
    std::uint32_t n = GB_G(std::uint32_t, 0x140df0220);
    if (n > 0x1f) return static_cast<int>(n);
    std::uint32_t record = n + 1;
    GB_G(std::uint32_t, 0x140df0220) = record;
    std::uint8_t* app = static_cast<std::uint8_t*>(sub_140008d50());
    std::uint32_t tick = F<std::uint32_t>(app, 0x1cc);
    const char* state;
    const char* blocker;
    if (F<std::uint64_t>(gate, 0x30) != 0) {
        blocker = F<const char*>(gate, 0x28);
        state = GB_GP(const char, 0x140c7d1c1);  // "blocked"
    } else {
        blocker = GB_GP(const char, 0x140c7d1b6);  // "none"
        state = GB_GP(const char, 0x140c7d1bb);    // "clear"
    }
    sub_140305160(GB_GP(const char, 0x140c7d1d0), GB_G(const char*, 0x140deff90), GB_G(const char*, 0x140deffd0),
                  state, blocker, ids[0], view, ids[2], static_cast<double>(xy[0]), static_cast<double>(xy[1]),
                  static_cast<std::uint32_t>(F<std::uint8_t>(gate, 0x20)), static_cast<double>(F<float>(gate, 0x0)),
                  static_cast<double>(F<float>(gate, 0x4)), static_cast<double>(F<float>(gate, 0x8)),
                  static_cast<double>(F<float>(gate, 0xc)), static_cast<std::uint32_t>(F<std::uint8_t>(gate, 0x21)),
                  static_cast<double>(F<float>(gate, 0x10)), static_cast<double>(F<float>(gate, 0x14)),
                  static_cast<double>(F<float>(gate, 0x18)), static_cast<double>(F<float>(gate, 0x1c)), tick, record);
    return FlushStdout();
}

}  // namespace gt::testharness

GB_HOOK(0x140541540, gt::testharness::FindDungeonsMenuAction)
GB_HOOK(0x1405418d0, gt::testharness::ClickDungeonsMenuButton)
GB_HOOK(0x140542020, gt::testharness::UpdateNativeSpriteViewports)
GB_HOOK(0x140542100, gt::testharness::RefreshNativeSpriteScene)
GB_HOOK(0x140542290, gt::testharness::DungeonReleaseHeldInput)
GB_HOOK(0x140542340, gt::testharness::DungeonReportFailure)
GB_HOOK(0x140542500, gt::testharness::DungeonReportPhase)
GB_HOOK(0x1405425d0, gt::testharness::DungeonReleaseHeldKey)
GB_HOOK(0x140542600, gt::testharness::DungeonSteerTo)
GB_HOOK(0x1405427c0, gt::testharness::ClickActionRecord)
GB_HOOK(0x140542900, gt::testharness::VerifyActionRecordPositions)
GB_HOOK(0x140542bf0, gt::testharness::DungeonDemoDriveWorld)
GB_HOOK(0x140542d60, gt::testharness::DungeonWalkToNearestAction)
GB_HOOK(0x140545c10, gt::testharness::StopVerificationWorker)
GB_HOOK(0x140545fb0, gt::testharness::NativeLuaInstanceReady)
GB_HOOK(0x140546210, gt::testharness::NativeLuaInstanceReadyGated)
GB_HOOK(0x140546230, gt::testharness::DeferredEnterInstance)
GB_HOOK(0x1405464c0, gt::testharness::VerificationStateDestroy)
GB_HOOK(0x140547c20, gt::testharness::RunNativeSelfTests)
GB_HOOK(0x14054a780, gt::testharness::StaticVectorDtor)
GB_HOOK(0x14054a7b0, gt::testharness::LaserGuiStringsDtor)
GB_HOOK(0x14054a810, gt::testharness::LaserGuiReport)
GB_HOOK(0x14054a8a0, gt::testharness::BuildPath)
GB_HOOK(0x14054ad40, gt::testharness::LaserGuiReportFailure)
GB_HOOK(0x14054ad80, gt::testharness::LaserDemoDriveWorld)
GB_HOOK(0x14054aec0, gt::testharness::GetTouchDragRect)
GB_HOOK(0x14054b2b0, gt::testharness::InstanceConsoleGateReport)
