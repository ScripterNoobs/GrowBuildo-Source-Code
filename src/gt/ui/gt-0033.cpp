// Batch gt-0033 (work/batches.json index 32): gt-app functions at
// 0x14009a680..0x14009bfd0.  Almost all of them are std::function
// _M_invoke bodies of lambdas that capture the application object (first
// capture = App*), plus two option-request helpers.  Translated from
// rebuild-asm/text/chunks/1400906f0.asm (lines 10454-11990); Hex-Rays was used
// as a hint only (it dropped float register arguments of 0x14009a870.. and
// the std::function locals of 0x14009a8d0 / 0x14009b7d0, and mis-rendered the
// inlined AudioManagerSDL volume setter as JUMPOUT).
//
//   0x14009a680  "is GUI element <name> active" predicate
//   0x14009a8d0 / 0x14009a990  zoom by scale2d * k * value (0x1401d94c0)
//   0x14009aab0 / 0x14009ab90  play "audio/cant_place_tile.wav"
//   0x14009ac70  AudioManager::Play(copy of name, b, b, b, b)
//   0x14009adc0 / 0x14009af30  find GUI entity by name, set visible flag
//   0x14009b0a0  log "Toggling hide mode (admin only)"
//   0x14009b140  "FRIENDS" button alpha
//   0x14009b330  file-exists predicate (_stat64i32 == 0)
//   0x14009b370  build option request (string, string, flags, predicate)
//   0x14009b7d0 / 0x14009b8f0  AudioManager::SetMusicVol (inlined SDL impl)
//   0x14009ba30  AudioManager::KillMusic-like (slot 0x50, inlined default)
//   0x14009bac0 / 0x14009bb40  "save.dat" variant db save
//   0x14009bd00  per-id map update (three std::map<int,...>)
//
// App fields (opaque, by offset): +0xe00 i32 counter, +0xe04 u8, +0xe08 i32
// state, +0xe90 obj, +0x2220 obj, +0x3c28 entity, +0x3d38/+0x3e00/+0xed78
// std::map<int,...>, +0xb578, +0xb6e8, +0xbaa8, +0xbab8, +0xbd30, +0xbd70 u8,
// +0xc038, +0xc298, +0xc778, +0xc818, +0xc890, +0xc898, +0xc8a8, +0xd5a8
// variant db, +0xd648, +0xdc00, +0xdfa8, +0xe570 u8, +0xe640, +0xeb80,
// +0xebda u16, +0xebe8 i32, +0xec78, +0xedbc u8, +0xf160 u8, +0x10ec0 string.
#include <cstdint>
#include <cstring>
#include <new>
#include <string>
#include <utility>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {

using StdFunctionManager = bool (*)(void* dest, const void* src, int op);

// libstdc++ std::function: _Any_data (16 bytes), _M_manager, _M_invoker.
struct RawStdFunction {
    std::uint64_t storage[2];     // +0x00
    StdFunctionManager manager;   // +0x10
    void* invoker;                // +0x18
};
static_assert(sizeof(RawStdFunction) == 0x20);

// Local std::function whose manager is called with op 3 (destroy) on scope
// exit - both normally and on unwinding, like the original landing pads.
struct FnGuard {
    RawStdFunction* f;
    ~FnGuard() {
        if (f->manager != nullptr) f->manager(f, f, 3);
    }
};

// _Rb_tree_node<std::pair<const int, T>>
struct RbNode {
    std::int32_t color;     // +0x00
    std::uint8_t pad_4[4];
    RbNode* parent;         // +0x08
    RbNode* left;           // +0x10
    RbNode* right;          // +0x18
    std::int32_t key;       // +0x20
};
static_assert(offsetof(RbNode, left) == 0x10);
static_assert(offsetof(RbNode, right) == 0x18);
static_assert(offsetof(RbNode, key) == 0x20);

// Request block built by 0x14009b370 (destroyed by 0x14000dda0).
struct OptionRequest {
    std::uint8_t hdr[8];      // +0x00 (u32 2, u8 1, u8 +5, u8 +6, u8 0)
    std::string s1;           // +0x08
    std::string s2;           // +0x28
    RawStdFunction pred;      // +0x48 std::function<bool(const std::string&)>
    ~OptionRequest() {
        if (pred.manager != nullptr) pred.manager(&pred, &pred, 3);
    }
};
static_assert(offsetof(OptionRequest, s1) == 0x08);
static_assert(offsetof(OptionRequest, s2) == 0x28);
static_assert(offsetof(OptionRequest, pred) == 0x48);

// std::__cxx11::string raw view (GCC libstdc++ layout).
struct RawString {
    char* p;               // +0x00
    std::uint64_t n;       // +0x08
    union {
        char buf[16];      // +0x10 SSO buffer
        std::uint64_t cap; // +0x10 capacity when heap-allocated
    };
};
static_assert(sizeof(RawString) == sizeof(std::string));

// Storage for a std::string that is constructed by hand and destroyed on
// scope exit (normal and unwinding).
union StrHolder {
    std::string s;
    StrHolder() {}
    ~StrHolder() { s.~basic_string(); }
};

}  // namespace

extern "C" {
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
[[noreturn]] void sub_140b99940(const char* what);                        // std::__throw_logic_error
// runtime
void sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1, const char* s, std::uint64_t len2);
int _stat64i32(const char* path, void* buf);
void SDL_LockAudioDevice(std::uint32_t dev);
void SDL_UnlockAudioDevice(std::uint32_t dev);

// original code
std::uint8_t sub_140076850(const std::string* s, const char* lit);   // string == const char*
std::uint64_t sub_1400655e0(void* p, std::uint32_t flag);
std::uint64_t sub_1400ef470(void* p, float a, float b);
void* sub_1405fac10(void* out, void* entity);
void sub_1401d94c0(void* p, float value, std::uint32_t flag);
bool sub_14024bea0(void* dest, const void* src, int op);
void sub_14024e260();
std::uint64_t sub_1401f07e0(void* p, void* a2, void* a3, std::uint32_t a4, std::uint32_t a5,
                            std::uint32_t a6, std::uint32_t a7, void* a8);
void* sub_14030d300();                                             // GetAudioManager()
void sub_1405c0240();                                              // AudioManager::Play default
void* sub_1405e9310(void* parent, const std::string* name);
std::uint64_t sub_1405fad80(void* ent, std::uint32_t visible);
void sub_1405fb170(const std::string* msg);
std::uint64_t sub_1405f4f50(void* ent, float alpha);
std::uint64_t sub_1402f9540(void* p);
std::uint64_t sub_1402fa830(void* p);
void sub_1405fae20(void* p);
std::uint64_t sub_140089660(void* p);
std::uint64_t sub_14028d360(void* a, void* b, std::uint32_t c, std::uint32_t d);
std::uint64_t sub_140305160(const char* a, void* b);
std::uint64_t sub_140151ff0(void* a, std::uint32_t b, std::uint32_t c, void* d);
void sub_14030a6a0(std::string* out);
bool sub_1400981e0(void* dest, const void* src, int op);
void sub_14009b330();                                              // FileExists invoker (this batch)
void* sub_1407926c0(void* result, void* a3, OptionRequest* req);
void sub_1405c2820(void* a1, void* a3);
void sub_14030c660();
void sub_1400014c0();
bool sub_14030be90(void* dest, const void* src, int op);
void sub_14030bdb0(RawStdFunction* f, std::uint8_t* a, std::uint8_t* b, float* vol);
std::uint64_t sub_140134a70(void* p, std::uint32_t a, std::uint32_t b);
void sub_1405c0820();
void sub_1404b42f0();
void sub_1405d0660(void* db, const std::string* name, std::uint32_t flag);
std::uint64_t sub_140077860(void* p);
std::uint64_t sub_1403e9b30(void* p);
std::uint64_t sub_1403eedd0(void* p);
void sub_1405d7b90(void* db, const std::string* name);
std::uint64_t sub_14000f130(void* a1, std::uint32_t v);
std::uint64_t sub_14039eef0(void* p);
std::uint64_t sub_14042c250(void* app, std::uint32_t v);
RbNode* sub_140241830(void* map, RbNode* hint, void* key_tuple);  // map<int,T>::_M_emplace_hint_unique
std::uint32_t sub_14073e870(void* p);
void sub_14073e880(void* p, std::uint32_t v);
void sub_14077d410(void* p, const std::string* s);
[[noreturn]] void sub_140b99a80(const char* what);                // std::__throw_out_of_range
}

namespace gt::ui {

using AudioPlayFn = void (*)(void* am, std::string* name, std::uint32_t looping, std::uint32_t music,
                             std::uint32_t add_base_path, std::uint32_t force_streaming);

static inline char* App(void* const* closure) { return static_cast<char*>(*closure); }

// Inlined std::string(const char*) as emitted in 0x14009adc0 / 0x14009af30.
static void ConstructFromCStr(std::string* str, const char* src) {
    RawString* r = reinterpret_cast<RawString*>(str);
    r->p = r->buf;
    if (src == nullptr)
        sub_140b99940(GB_GP(const char, 0x140bc8058));  // "basic_string: construction from null is not valid"
    std::uint64_t len = std::strlen(src);
    std::uint64_t cap = len;
    char* d = r->buf;
    if (len > 0xf) {
        d = static_cast<char*>(sub_140ad2550(r, &cap, 0));
        r->p = d;
        r->cap = cap;
        std::memcpy(d, src, len);
        len = cap;
        d = r->p;
    } else if (len == 1) {
        r->buf[0] = src[0];
    } else if (len != 0) {
        std::memcpy(d, src, len);
    }
    d[len] = 0;
    r->n = len;
}

static inline std::uint64_t Load64(const char* p) {
    std::uint64_t v;
    std::memcpy(&v, p, 8);
    return v;
}

// 0x14009a680: lambda(const std::string& name) -> bool "is <name> shown".
bool IsGuiElementActive(void* const* closure, const std::string* name) {
    char* app = App(closure);
    std::uint64_t len = name->size();
    const char* d = name->data();
    if (len == 13) {
        if (Load64(d) == 0x44636972656e6547ull && Load64(d + 5) == 0x676f6c6169446369ull) {  // GenericDialog
            void** p = GB_FIELD(void**, app, 0xbd30);
            if (p != nullptr && *p != nullptr) return GB_FIELD(std::uint8_t, app, 0xbd70) ^ 1;
            return false;
        }
    } else if (len == 14) {
        if (Load64(d) == 0x6e6f4365726f7453ull && Load64(d + 6) == 0x72656e6961746e6full)  // StoreContainer
            return GB_FIELD(void*, app, 0xb6e8) != nullptr;
        if (Load64(d) == 0x49656c6f736e6f43ull && Load64(d + 6) == 0x47427475706e4965ull)  // ConsoleInputBG
            return GB_FIELD(void*, app, 0xc898) != nullptr;
    } else if (len == 15) {
        if (Load64(d) == 0x49656c6f736e6f43ull && Load64(d + 7) == 0x786f427475706e49ull)  // ConsoleInputBox
            return GB_FIELD(void*, app, 0xc898) != nullptr;
    }
    if (sub_140076850(name, GB_GP(const char, 0x140bc803b)) != 0) {  // "PauseMenu"
        void** p = GB_FIELD(void**, app, 0xbab8);
        if (p != nullptr) return *p != nullptr;
        return false;
    }
    if (sub_140076850(name, GB_GP(const char, 0x140bc8045)) != 0)  // "OptionsMenu"
        return GB_FIELD(void*, app, 0xd648) != nullptr;
    if (sub_140076850(name, GB_GP(const char, 0x140bc8051)) == 0)  // "GUI"
        return false;
    return ((GB_FIELD(std::int32_t, app, 0xe08) - 6) & ~2) == 0;
}

// 0x14009a850
std::uint64_t Invoke_9a850(void* const* closure) {
    char* second = static_cast<char*>(closure[1]);
    return sub_1400655e0(closure[0], GB_FIELD(std::uint8_t, second, 0x18c));
}

// 0x14009a870 / 0x14009a890 / 0x14009a8b0: lambda(const float& a, const float& b)
std::uint64_t Invoke_9a870(void* const* closure, const float* a, const float* b) {
    float fb = *b;
    float fa = *a;
    return sub_1400ef470(App(closure) + 0xe90, fa, fb);
}

// 0x14009a8d0 / 0x14009a990: lambda(const float& v): zoom by scale2d.x * k * v.
void ZoomByScale(void* const* closure, const float* value) {
    char* app = App(closure);
    float v = *value;
    char* target = app + 0x2220;
    RawStdFunction fn;
    sub_1405fac10(&fn, GB_FIELD(void*, app, 0x3c28));
    float s;
    std::memcpy(&s, &fn, 4);
    fn.storage[0] = reinterpret_cast<std::uint64_t>(target);
    s = s * GB_G(float, 0x140bca230);
    fn.storage[1] = 0;
    fn.manager = &sub_14024bea0;
    fn.invoker = reinterpret_cast<void*>(&sub_14024e260);
    FnGuard guard{&fn};
    s = s * v;
    sub_1401d94c0(target, s, 1);
}

// 0x14009aa50
std::uint64_t Invoke_9aa50(void* const* closure) {
    char* const* cap = static_cast<char* const*>(*closure);
    char* app = cap[0];
    return sub_1401f07e0(app + 0x2220, cap[2], app + 0xeb80,
                         *reinterpret_cast<const std::uint32_t*>(cap[3]),
                         *reinterpret_cast<const std::uint32_t*>(cap[4]),
                         *reinterpret_cast<const std::uint32_t*>(cap[5]), 0, cap[6]);
}

static void PlayCantPlaceTile() {
    void* am = sub_14030d300();
    AudioPlayFn play = GB_VCALL(void(void*, std::string*, std::uint32_t, std::uint32_t, std::uint32_t,
                                     std::uint32_t),
                                am, 0x20);
    std::string name("audio/cant_place_tile.wav");
    if (reinterpret_cast<void*>(play) != reinterpret_cast<void*>(&sub_1405c0240))
        play(am, &name, 0, 0, 1, 0);
}

// 0x14009aab0
void PlayCantPlaceTileSound(void* const* /*closure*/) { PlayCantPlaceTile(); }

// 0x14009ab90
void CountAndPlayCantPlaceTileSound(void* const* closure) {
    GB_FIELD(std::int32_t, App(closure), 0xe00) += 1;
    PlayCantPlaceTile();
}

// 0x14009ac70: lambda(std::string name, bool, bool, bool, bool) -> AudioManager::Play
void PlaySound(void* const* /*closure*/, const std::string* name, const std::uint8_t* looping,
               const std::uint8_t* music, const std::uint8_t* add_base_path,
               const std::uint8_t* force_streaming) {
    std::uint32_t b_music = *music;
    std::uint32_t b_looping = *looping;
    std::uint32_t b_force = *force_streaming;
    std::uint32_t b_base = *add_base_path;
    void* am = sub_14030d300();
    AudioPlayFn play = GB_VCALL(void(void*, std::string*, std::uint32_t, std::uint32_t, std::uint32_t,
                                     std::uint32_t),
                                am, 0x20);
    std::string copy(*name);
    if (reinterpret_cast<void*>(play) != reinterpret_cast<void*>(&sub_1405c0240))
        play(am, &copy, b_looping, b_music, b_base, b_force);
}

// 0x14009adc0 / 0x14009af30: lambda(const char* name, bool visible)
void SetGuiEntityVisible(void* const* closure, const char* const* name, const std::uint8_t* visible) {
    const char* n = *name;
    std::uint32_t vis = *visible;
    char* app = App(closure);
    StrHolder h;
    ConstructFromCStr(&h.s, n);
    std::string& s = h.s;
    void* ent = nullptr;
    void* c = GB_FIELD(void*, app, 0xc890);
    if (c != nullptr) ent = sub_1405e9310(c, &s);
    if (c == nullptr || ent == nullptr) {
        c = GB_FIELD(void*, app, 0xe640);
        if (c != nullptr) ent = sub_1405e9310(c, &s);
        if (c == nullptr || ent == nullptr) {
            ent = GB_FIELD(void*, app, 0xc298);
            if (ent != nullptr) ent = sub_1405e9310(ent, &s);
        }
    }
    sub_1405fad80(ent, vis);
}

// 0x14009b0a0
void LogToggleHideMode(void* /*closure*/) {
    std::string msg("Toggling hide mode (admin only)");
    sub_1405fb170(&msg);
}

// 0x14009b140
void UpdateFriendsButtonAlpha(void* const* closure) {
    char* app = App(closure);
    std::string key("FRIENDS");
    void* ent = nullptr;
    void* c = GB_FIELD(void*, app, 0xc890);
    if (c != nullptr) ent = sub_1405e9310(c, &key);
    if (ent == nullptr) {
        c = GB_FIELD(void*, app, 0xe640);
        if (c != nullptr) ent = sub_1405e9310(c, &key);
        if (ent == nullptr) {
            c = GB_FIELD(void*, app, 0xc298);
            if (c == nullptr) return;
            ent = sub_1405e9310(c, &key);
            if (ent == nullptr) return;
        }
    }
    if (GB_FIELD(std::uint8_t, app, 0xe04) != 0)
        sub_1405f4f50(ent, GB_G(float, 0x140bca280));
    else
        sub_1405f4f50(ent, GB_G(float, 0x140bca284));
}

// 0x14009b210
std::uint64_t Invoke_9b210(void* const* closure) { return sub_1402f9540(App(closure) + 0xc778); }

// 0x14009b220
std::uint64_t Invoke_9b220(void* const* closure) { return sub_1402fa830(App(closure) + 0xc778); }

// 0x14009b230
std::uint64_t Invoke_9b230(void* const* closure) {
    char* app = App(closure);
    void* p = GB_FIELD(void*, app, 0xc8a8);
    if (p == nullptr) return reinterpret_cast<std::uint64_t>(app);
    sub_1405fae20(p);
    return sub_140089660(GB_FIELD(void*, app, 0xc818));
}

// 0x14009b270
std::uint32_t Invoke_9b270(void* const* closure) {
    char* app = App(closure);
    GB_FIELD(std::int32_t, app, 0xebe8) = 18;
    sub_140089660(GB_FIELD(void*, app, 0xdfa8));
    GB_FIELD(std::uint16_t, app, 0xebda) = 18;
    return 18;
}

// 0x14009b2a0
std::uint64_t Invoke_9b2a0(void* const* closure) {
    char* app = App(closure);
    if (GB_FIELD(std::int32_t, app, 0xe08) != 6) return reinterpret_cast<std::uint64_t>(app);
    if (GB_FIELD(std::uint8_t, app, 0xedbc) == 0) return reinterpret_cast<std::uint64_t>(app);
    return sub_14028d360(app + 0xbaa8, app + 0xec78, GB_FIELD(std::uint8_t, app, 0xf160), 1);
}

// 0x14009b2e0
std::uint64_t Invoke_9b2e0(void* /*closure*/, void* const* arg) {
    return sub_140305160(GB_GP(const char, 0x140bc808a), *arg);
}

// 0x14009b2f0 / 0x14009b310
std::uint64_t Invoke_9b2f0(void* const* closure, const std::uint8_t* a, const std::uint8_t* b) {
    char* app = App(closure);
    std::uint32_t va = *a;
    std::uint32_t vb = *b;
    return sub_140151ff0(app + 0xdc00, va, vb, app + 0xc038);
}

// 0x14009b330: lambda(const std::string& path) -> bool (file exists).
bool FileExists(void* /*closure*/, const std::string* path) {
    std::uint64_t st[6] = {0, 0, 0, 0, 0, 0};  // struct _stat64i32 (48 bytes)
    return _stat64i32(*reinterpret_cast<const char* const*>(path), st) == 0;
}

// 0x14009b370: build the option request and hand it to 0x1407926c0.
void* BuildOptionRequest(void* result, void* const* closure, void* a3) {
    OptionRequest req;
    std::uint64_t h = 0x100000002ull;
    std::memcpy(req.hdr, &h, 8);
    req.pred.storage[0] = 0;
    req.pred.storage[1] = 0;
    req.pred.manager = nullptr;
    req.pred.invoker = nullptr;
    {
        alignas(std::string) unsigned char raw[sizeof(std::string)];
        std::string* tmp = reinterpret_cast<std::string*>(raw);
        sub_14030a6a0(tmp);
        req.s1 = std::move(*tmp);
        tmp->~basic_string();
    }
    char* app = static_cast<char*>(*closure);
    req.s2 = *reinterpret_cast<const std::string*>(app + 0x10ec0);
    req.hdr[6] = GB_FIELD(std::uint8_t, app, 0xe570);
    char* am = static_cast<char*>(sub_14030d300());
    RawStdFunction old = req.pred;
    req.pred.storage[0] = 0;
    req.pred.storage[1] = 0;
    req.hdr[5] = GB_FIELD(std::uint8_t, am, 0x90);
    req.pred.manager = &sub_1400981e0;
    req.pred.invoker = reinterpret_cast<void*>(&sub_14009b330);
    if (old.manager != nullptr) old.manager(&old, &old, 3);
    sub_1407926c0(result, a3, &req);
    return result;
}

// 0x14009b7b0
void* Invoke_9b7b0(void* a1, void* /*a2*/, void* a3) {
    sub_1405c2820(a1, a3);
    return a1;
}

// AudioManager::SetMusicVol(vol), with AudioManagerSDL's implementation
// (vtable slot 0xc8 == 0x14030c660) inlined by LTO.
static void SetMusicVol(float vol) {
    char* am = static_cast<char*>(sub_14030d300());
    void* slot = reinterpret_cast<void*>(GB_VCALL(void(void*, float), am, 0xc8));
    if (slot != reinterpret_cast<void*>(&sub_14030c660)) {
        if (slot == reinterpret_cast<void*>(&sub_1400014c0)) return;
        reinterpret_cast<void (*)(void*, float)>(slot)(am, vol);
        return;
    }
    if (GB_FIELD(std::uint32_t, am, 0xb8) == 0) {
        GB_FIELD(float, am, 0x60) = vol;
        return;
    }
    SDL_LockAudioDevice(GB_FIELD(std::uint32_t, am, 0xb8));
    RawStdFunction fn;
    fn.storage[1] = 0;
    fn.storage[0] = reinterpret_cast<std::uint64_t>(am);
    fn.manager = &sub_14030be90;
    fn.invoker = reinterpret_cast<void*>(&sub_14030bdb0);
    std::uint32_t dev = GB_FIELD(std::uint32_t, am, 0xb8);
    float f = GB_FIELD(float, am, 0xe8);
    if (dev == 0) {
        GB_FIELD(float, am, 0x60) = vol;
        return;
    }
    std::uint8_t arg_a = 0;
    std::uint8_t arg_b[4] = {0, 0, 0, 0};
    float scaled = f * vol;
    sub_14030bdb0(&fn, &arg_a, arg_b, &scaled);
    GB_FIELD(float, am, 0x60) = vol;
    SDL_UnlockAudioDevice(dev);
}

// 0x14009b7d0
void SetMusicVolume(void* /*closure*/, const float* vol) { SetMusicVol(*vol); }

// 0x14009b8f0
void SetMusicVolume2(void* /*closure*/, void* /*a2*/, const float* vol) { SetMusicVol(*vol); }

// 0x14009ba10
std::uint64_t Invoke_9ba10(void* const* closure) { return sub_140134a70(App(closure) + 0xdc00, 0, 2000); }

// 0x14009ba30: AudioManager slot 0x50 (default implementation 0x1405c0820 inlined).
void StopMusic(void* /*closure*/) {
    char* am = static_cast<char*>(sub_14030d300());
    void* const* vt = *reinterpret_cast<void* const* const*>(am);
    void* slot50 = vt[0x50 / 8];
    if (slot50 != reinterpret_cast<void*>(&sub_1405c0820)) {
        reinterpret_cast<void (*)(void*)>(slot50)(am);
        return;
    }
    void* handle = GB_FIELD(void*, am, 0x30);
    if (handle == nullptr) return;
    void* slot30 = vt[0x30 / 8];
    if (slot30 != reinterpret_cast<void*>(&sub_1404b42f0))
        reinterpret_cast<void (*)(void*, void*)>(slot30)(am, handle);
    GB_FIELD(void*, am, 0x30) = nullptr;
    sub_140acf670(am + 8, 0, GB_FIELD(std::uint64_t, am, 0x10), GB_GP(const char, 0x140bc808d), 0);
}

// 0x14009bac0 / 0x14009bb40
void SaveSaveDat(void* const* closure) {
    char* app = App(closure);
    std::string name("save.dat");
    sub_1405d0660(app + 0xd5a8, &name, 1);
}

// 0x14009bbc0
std::uint64_t Invoke_9bbc0(void* const* closure) { return sub_140077860(*closure); }
// 0x14009bbd0
std::uint64_t Invoke_9bbd0(void* const* closure) { return sub_1403e9b30(*closure); }
// 0x14009bbe0
std::uint64_t Invoke_9bbe0(void* const* closure) { return sub_1403eedd0(*closure); }

// 0x14009bbf0: lambda(std::string name) -> variant db op 0x1405d7b90
void Invoke_9bbf0(void* const* closure, const std::string* name) {
    char* db = App(closure) + 0xd5a8;
    std::string copy(*name);
    sub_1405d7b90(db, &copy);
}

// 0x14009bcd0
std::uint64_t Invoke_9bcd0(void* a1, const std::uint32_t* v) { return sub_14000f130(a1, *v); }
// 0x14009bce0
std::uint64_t Invoke_9bce0(void* const* closure) { return sub_14039eef0(App(closure) + 0xb578); }
// 0x14009bcf0
std::uint64_t Invoke_9bcf0(void* const* closure, const std::uint8_t* v) {
    std::uint32_t b = *v;
    return sub_14042c250(*closure, b);
}

// std::map<int,...>::lower_bound + "!(key < node.key)" check: returns the
// node with this key or the header.
static RbNode* MapFind(RbNode* header, std::int32_t key) {
    RbNode* res = header;
    for (RbNode* n = header->parent; n != nullptr;) {
        if (key <= n->key) {
            res = n;
            n = n->left;
        } else {
            n = n->right;
        }
    }
    if (res == header || key < res->key) return header;
    return res;
}

// operator[] on the map at app+0x3e00 (header +0x3e08).
static RbNode* MapIndex3e00(char* app, std::int32_t* key) {
    RbNode* header = reinterpret_cast<RbNode*>(app + 0x3e08);
    RbNode* res = header;
    for (RbNode* n = header->parent; n != nullptr;) {
        if (*key <= n->key) {
            res = n;
            n = n->left;
        } else {
            n = n->right;
        }
    }
    if (res == header || *key < res->key) {
        std::int32_t* tuple = key;
        res = sub_140241830(app + 0x3e00, res, &tuple);
    }
    return res;
}

// 0x14009bd00: lambda(int id, const std::string& text)
void UpdateEntryText(void* const* closure, const std::int32_t* id, const std::string* text) {
    std::int32_t key = *id;
    char* app = App(closure);
    if (GB_FIELD(std::uint8_t, app, 0xedbc) == 0) return;
    RbNode* h1 = reinterpret_cast<RbNode*>(app + 0xed78);
    if (h1->parent == nullptr) return;
    if (MapFind(h1, key) == h1) return;
    if (text->size() > 0xfff) return;

    RbNode* h2 = reinterpret_cast<RbNode*>(app + 0x3d38);
    if (h2->parent == nullptr || MapFind(h2, key) == h2) {
        RbNode* e = MapIndex3e00(app, &key);
        sub_14077d410(reinterpret_cast<char*>(e) + 0x24, text);
        return;
    }
    RbNode* e = MapIndex3e00(app, &key);
    // map<int, X*>::at(key) on app+0x3d38
    RbNode* n = h2->parent;
    if (n == nullptr) sub_140b99a80(GB_GP(const char, 0x140bc7fc0));  // "map::at"
    RbNode* res = h2;
    for (; n != nullptr;) {
        if (n->key < key) {
            n = n->right;
        } else {
            res = n;
            n = n->left;
        }
    }
    if (res == h2 || res->key > key) sub_140b99a80(GB_GP(const char, 0x140bc7fc0));
    char* obj = GB_FIELD(char*, GB_FIELD(char*, res, 0x28), 0x12b8);
    char* c1 = obj + 0xe4;
    GB_FIELD(std::uint32_t, e, 0x24) = sub_14073e870(c1);
    char* c2 = obj + 0xe8;
    GB_FIELD(std::uint32_t, e, 0x28) = sub_14073e870(c2);
    sub_14077d410(reinterpret_cast<char*>(e) + 0x24, text);
    sub_14073e880(c1, GB_FIELD(std::uint32_t, e, 0x24));
    sub_14073e880(c2, GB_FIELD(std::uint32_t, e, 0x28));
}

}  // namespace gt::ui

GB_HOOK(0x14009a680, gt::ui::IsGuiElementActive)
GB_HOOK(0x14009a850, gt::ui::Invoke_9a850)
GB_HOOK(0x14009a870, gt::ui::Invoke_9a870)
GB_HOOK(0x14009a890, gt::ui::Invoke_9a870)
GB_HOOK(0x14009a8b0, gt::ui::Invoke_9a870)
GB_HOOK(0x14009a8d0, gt::ui::ZoomByScale)
GB_HOOK(0x14009a990, gt::ui::ZoomByScale)
GB_HOOK(0x14009aa50, gt::ui::Invoke_9aa50)
GB_HOOK(0x14009aab0, gt::ui::PlayCantPlaceTileSound)
GB_HOOK(0x14009ab90, gt::ui::CountAndPlayCantPlaceTileSound)
GB_HOOK(0x14009ac70, gt::ui::PlaySound)
GB_HOOK(0x14009adc0, gt::ui::SetGuiEntityVisible)
GB_HOOK(0x14009af30, gt::ui::SetGuiEntityVisible)
GB_HOOK(0x14009b0a0, gt::ui::LogToggleHideMode)
GB_HOOK(0x14009b140, gt::ui::UpdateFriendsButtonAlpha)
GB_HOOK(0x14009b210, gt::ui::Invoke_9b210)
GB_HOOK(0x14009b220, gt::ui::Invoke_9b220)
GB_HOOK(0x14009b230, gt::ui::Invoke_9b230)
GB_HOOK(0x14009b270, gt::ui::Invoke_9b270)
GB_HOOK(0x14009b2a0, gt::ui::Invoke_9b2a0)
GB_HOOK(0x14009b2e0, gt::ui::Invoke_9b2e0)
GB_HOOK(0x14009b2f0, gt::ui::Invoke_9b2f0)
GB_HOOK(0x14009b310, gt::ui::Invoke_9b2f0)
GB_HOOK(0x14009b330, gt::ui::FileExists)
GB_HOOK(0x14009b370, gt::ui::BuildOptionRequest)
GB_HOOK(0x14009b7b0, gt::ui::Invoke_9b7b0)
GB_HOOK(0x14009b7d0, gt::ui::SetMusicVolume)
GB_HOOK(0x14009b8f0, gt::ui::SetMusicVolume2)
GB_HOOK(0x14009ba10, gt::ui::Invoke_9ba10)
GB_HOOK(0x14009ba30, gt::ui::StopMusic)
GB_HOOK(0x14009bac0, gt::ui::SaveSaveDat)
GB_HOOK(0x14009bb40, gt::ui::SaveSaveDat)
GB_HOOK(0x14009bbc0, gt::ui::Invoke_9bbc0)
GB_HOOK(0x14009bbd0, gt::ui::Invoke_9bbd0)
GB_HOOK(0x14009bbe0, gt::ui::Invoke_9bbe0)
GB_HOOK(0x14009bbf0, gt::ui::Invoke_9bbf0)
GB_HOOK(0x14009bcd0, gt::ui::Invoke_9bcd0)
GB_HOOK(0x14009bce0, gt::ui::Invoke_9bce0)
GB_HOOK(0x14009bcf0, gt::ui::Invoke_9bcf0)
GB_HOOK(0x14009bd00, gt::ui::UpdateEntryText)
