// Batch gt-0226 (work/batches.json index 225): gt-app functions at
// 0x14030a6a0..0x14030c400.
//   0x14030a6a0  static std::string = <base dir> + "assets/", returned by copy
//   0x14030a8b0  user-data directory: $GT_USERDATA_DIR, else
//                CSIDL_LOCAL_APPDATA + "/Growbuildo/", else <base> + "userdata/"
//   0x14030b350  primary MAC address string ($GT_VERIFY_DUMMY_MAC override,
//                else GetAdaptersAddresses, ethernet/wifi, lowest IfIndex)
//   0x14030b980  logs "Native identity availability and stability ..."
//   0x14030ba30  delete a file given as UTF-8 std::string (optionally
//                prefixed with the user-data directory)
//   0x14030bd80.. NativeAudio std::function managers / invokers (lambda
//                typeinfo strings next to the managers), qsort comparators,
//                stb_vorbis imdct_step3_inner_r_loop constprop clones
//                (k1 = 8 and 16), small deleting destructors, audio_open.
// Translated from text/chunks/140308f3b.asm (lines 1511-2990) and
// out/cache/text.dis; Hex-Rays used as a hint only.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/libswap.h>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>  // gt::inventory::CxxString (std::string layout)
#include <gt/types_platform.hpp>   // ByteVector, CxxWString

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                 // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                         // operator delete(void*, size_t)
int sub_140af2500(void* guard);                                          // __cxa_guard_acquire
void sub_140af2630(void* guard);                                         // __cxa_guard_release
void sub_140af2480(void* guard);                                         // __cxa_guard_abort
[[noreturn]] void sub_140b99a30(const char* what);                       // std::__throw_length_error
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);         // string::_M_append
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
void sub_140ad25d0(void* str, std::uint64_t pos, std::uint64_t len1,
                   const char* s, std::uint64_t len2);                   // string::_M_mutate
void sub_140ad2730(void* str, char c);                                   // string::push_back
void sub_140acf650(void* str);                                           // string::~string
wchar_t* sub_140ad68f0(void* wstr, std::uint64_t* cap, std::uint64_t old);  // wstring::_M_create
void sub_140ad3b00(void* wstr, std::uint64_t n, wchar_t c);             // wstring::resize
void sub_140075c40(void* str, const char* s, void* alloc);              // string(const char*, alloc)
bool sub_140089620(const void* a, const void* b);                       // operator==(string, string)
int sub_1409d5840(char* buf, std::uint64_t n, const char* fmt, ...);    // snprintf
void sub_140001460(void (*fn)());                                        // atexit
char* getenv(const char* name) noexcept;                                 // thunk 0x1409e1638
std::uint64_t strlen(const char* s) noexcept;                           // thunk 0x1409e1260
std::uint64_t wcslen(const wchar_t* s) noexcept;                        // thunk 0x1409e12a8
void* memcpy(void* d, const void* s, std::uint64_t n) noexcept;         // thunk 0x1409e1470
void* memset(void* d, int c, std::uint64_t n) noexcept;                 // thunk 0x1409e1248
unsigned long GetAdaptersAddresses(unsigned long family, unsigned long flags, void* reserved,
                                   void* addresses, unsigned long* size);  // thunk 0x1409c3af8
std::uint32_t SDL_OpenAudioDevice(const char* device, int iscapture, const void* desired,
                                  void* obtained, int allowed_changes);  // thunk 0x1409c39d0
void SDL_PauseAudioDevice(std::uint32_t dev, int pause_on);              // thunk 0x1409c39c8
__declspec(dllimport) long __stdcall SHGetFolderPathW(void* hwnd, int csidl, void* token,
                                                      unsigned long flags, wchar_t* path);
__declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int cp, unsigned long flags,
                                                        const char* s, int n, wchar_t* w, int wn);
__declspec(dllimport) int __stdcall DeleteFileW(const wchar_t* name);

// original code
void sub_140156570(void* vec, std::uint64_t n);          // std::vector<uint8_t>::resize
void sub_14030a0b0(void* out_str);                    // base directory (std::string, by hidden ptr)
void sub_140309d40(void* out_str, const void* wstr);  // std::wstring -> UTF-8 std::string
bool sub_140308d20(const char* mac);                  // "XX:XX:XX:XX:XX:XX" validity check
void sub_14030b350(void* out_str);                    // this batch (entry, see §6)
void sub_14030a8b0(void* out_str);                    // this batch
std::uint64_t sub_140305160(const char* fmt, ...);    // logger
void sub_140308ff0();                                 // atexit dtor of the assets string
void sub_140316d30(void* userdata, std::uint8_t* stream, int len);  // SDL audio callback
}

namespace gt::platform {

namespace {
using gt::inventory::CxxString;

constexpr std::uint64_t kStrMax = 0x7ffffffffffffffeull;

inline const char* S(std::uint64_t va) { return GB_GP(const char, va); }
inline const char* AppendError() { return S(0x140c20450); }  // "basic_string::append"

inline void DisposeStr(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}
inline void DisposeWStr(CxxWString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity * 2 + 2);
}
inline void SetEmpty(CxxString* s) {
    s->buf[0] = 0;
    s->ptr = s->buf;
    s->length = 0;
}

// Local std::string whose destructor runs on every exit (landing pads of the
// original call the out-of-line ~basic_string on these objects).
struct Str {
    CxxString s;
    Str() { SetEmpty(&s); }
    ~Str() { DisposeStr(&s); }
    Str(const Str&) = delete;
    Str& operator=(const Str&) = delete;
};
struct WStr {
    CxxWString s;
    WStr() {
        s.ptr = s.buf;
        s.length = 0;
        s.buf[0] = 0;
    }
    ~WStr() { DisposeWStr(&s); }
    WStr(const WStr&) = delete;
    WStr& operator=(const WStr&) = delete;
};

// Inlined basic_string(basic_string&&) into raw storage d; source reset.
inline void MoveConstruct(CxxString* d, CxxString* s) {
    d->ptr = d->buf;
    if (s->ptr == s->buf) {
        std::uint32_t n = static_cast<std::uint32_t>(s->length + 1);
        for (std::uint32_t i = 0; i < n; ++i) d->buf[i] = s->buf[i];
    } else {
        d->ptr = s->ptr;
        d->capacity = s->capacity;
    }
    d->length = s->length;
    s->ptr = s->buf;
    s->buf[0] = 0;
    s->length = 0;
}

// Inlined basic_string(const char* s, size_t len) into raw storage d.
inline void ConstructN(CxxString* d, const char* src, std::uint64_t len) {
    d->ptr = d->buf;
    std::uint64_t n = len;
    char* p = d->buf;
    if (n > 15) {
        p = sub_140ad2550(d, &n, 0);
        d->ptr = p;
        d->capacity = n;
        memcpy(p, src, len);
    } else if (n == 1) {
        p[0] = src[0];
    } else if (n != 0) {
        memcpy(p, src, len);
    }
    d->ptr[n] = 0;
    d->length = n;
}

// Inlined basic_string::operator=(basic_string&&).
inline void MoveAssign(CxxString* d, CxxString* s) {
    char* dp = d->ptr;
    if (dp == d->buf || s->ptr == s->buf) {
        if (s->ptr == s->buf) {
            std::uint64_t n = s->length;
            if (n != 0) {
                if (n == 1) {
                    dp[0] = s->buf[0];
                } else {
                    memcpy(dp, s->buf, n);
                }
                n = s->length;
                dp = d->ptr;
            }
            dp[n] = 0;
            d->length = n;
            s->ptr[0] = 0;
            DisposeStr(s);
            return;
        }
        // d local, s heap: steal.
        d->ptr = s->ptr;
        d->length = s->length;
        d->capacity = s->capacity;
        s->ptr = s->buf;
    } else {
        // both heap: swap buffers.
        std::uint64_t old_cap = d->capacity;
        d->ptr = s->ptr;
        d->length = s->length;
        d->capacity = s->capacity;
        if (dp != nullptr) {
            s->ptr = dp;
            s->capacity = old_cap;
        } else {
            s->ptr = s->buf;
        }
    }
    s->ptr[0] = 0;
    DisposeStr(s);
}

struct GuardAbort {
    void* guard;
    bool armed;
    ~GuardAbort() {
        if (armed) sub_140af2480(guard);
    }
};

}  // namespace

// 0x14030a6a0: function-local static std::string (base dir + "assets/"),
// returned by value.
CxxString* GetAssetsDir(CxxString* result) {
    std::uint8_t* guard = GB_GP(std::uint8_t, 0x140dee8c0);
    CxxString* st = GB_GP(CxxString, 0x140dee8e0);
    if (__atomic_load_n(guard, __ATOMIC_ACQUIRE) == 0 && sub_140af2500(guard) != 0) {
        GuardAbort ga{guard, true};
        Str tmp;
        sub_14030a0b0(&tmp.s);
        if (kStrMax - tmp.s.length < 7) sub_140b99a30(AppendError());
        CxxString* r = static_cast<CxxString*>(sub_140ad2390(&tmp.s, S(0x140c20465), 7));  // "assets/"
        MoveConstruct(st, r);
        sub_140001460(sub_140308ff0);
        sub_140af2630(guard);
        ga.armed = false;
    }
    // inlined basic_string(const basic_string&)
    std::uint64_t len = st->length;
    char* d = result->buf;
    result->ptr = d;
    const char* src = st->ptr;
    if (len <= 15) {
        if (len != 0) {
            memcpy(d, src, len + 1);
        } else {
            d[0] = src[0];
        }
        result->length = len;
        return result;
    }
    d = sub_140ad2550(result, &len, 0);
    result->ptr = d;
    result->capacity = len;
    if (len == 0) {
        d[0] = src[0];
        result->length = len;
        return result;
    }
    if (len + 1 == 0) {
        result->length = ~0ull;
        return result;
    }
    memcpy(d, src, len + 1);
    result->length = len;
    return result;
}

// 0x14030a8b0: user data directory ("/" separators, trailing "/").
CxxString* GetUserDataDir(CxxString* result) {
    const char* env = getenv(S(0x140c2046d));  // "GT_USERDATA_DIR"
    if (env != nullptr && *env != 0) {
        Str p;
        char alloc;
        sub_140075c40(&p.s, env, &alloc);
        for (char* c = p.s.ptr; c != p.s.ptr + p.s.length; ++c) {
            if (*c == '\\') *c = '/';
        }
        if (p.s.length != 0 && p.s.ptr[p.s.length - 1] != '/') sub_140ad2730(&p.s, '/');
        MoveConstruct(result, &p.s);
        return result;
    }

    wchar_t path[260];
    memset(path, 0, 0x208);
    if (SHGetFolderPathW(nullptr, 0x801c, nullptr, 0, path) >= 0) {
        WStr w;
        // inlined basic_wstring(const wchar_t*)
        std::uint64_t bytes = wcslen(path) * 2;
        std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::int64_t>(bytes) >> 1);
        if (bytes > 0xe) {
            w.s.ptr = sub_140ad68f0(&w.s, &n, 0);
            w.s.capacity = n;
            memcpy(w.s.ptr, path, bytes);
        } else if (n == 1) {
            w.s.ptr[0] = path[0];
        } else if (n != 0) {
            memcpy(w.s.ptr, path, bytes);
        }
        w.s.ptr[n] = 0;
        w.s.length = n;

        Str s;
        sub_140309d40(&s.s, &w.s);
        for (char* c = s.s.ptr; c != s.s.ptr + s.s.length; ++c) {
            if (*c == '\\') *c = '/';
        }
        std::uint64_t len = s.s.length;
        if (len != 0 && s.s.ptr[len - 1] != '/') {
            // inlined push_back('/')
            std::uint64_t cap = s.s.ptr == s.s.buf ? 15 : s.s.capacity;
            if (cap < len + 1) sub_140ad25d0(&s.s, len, 0, nullptr, 1);
            s.s.ptr[len] = '/';
            s.s.ptr[len + 1] = 0;
            s.s.length = len + 1;
        }
        Str t;
        MoveConstruct(&t.s, &s.s);
        if (kStrMax - t.s.length < 11) sub_140b99a30(AppendError());
        CxxString* r = static_cast<CxxString*>(sub_140ad2390(&t.s, S(0x140c2047d), 11));  // "Growbuildo/"
        MoveConstruct(result, r);
        return result;
    }

    Str b;
    sub_14030a0b0(&b.s);
    if (kStrMax - b.s.length < 9) sub_140b99a30(AppendError());
    CxxString* r = static_cast<CxxString*>(sub_140ad2390(&b.s, S(0x140c20489), 9));  // "userdata/"
    MoveConstruct(result, r);
    return result;
}

namespace {
// Owns the GetAdaptersAddresses buffer while exceptions can propagate.
struct VecGuard {
    ByteVector* v;
    bool armed;
    ~VecGuard() {
        if (armed && v->begin != nullptr) sub_140af1ff0(v->begin, v->cap - v->begin);
    }
};

// IP_ADAPTER_ADDRESSES fields (iphlpapi.h): IfIndex +0x04, Next +0x08,
// PhysicalAddress[8] +0x50, PhysicalAddressLength +0x58, IfType +0x64.
inline void FormatMac(char* out, const std::uint8_t* a) {
    sub_1409d5840(out, 18, S(0x140c204a7),  // "%02X:%02X:%02X:%02X:%02X:%02X"
                  static_cast<unsigned>(a[0x50]), static_cast<unsigned>(a[0x51]),
                  static_cast<unsigned>(a[0x52]), static_cast<unsigned>(a[0x53]),
                  static_cast<unsigned>(a[0x54]), static_cast<unsigned>(a[0x55]));
}
}  // namespace

// 0x14030b350: MAC address of the ethernet/wifi adapter with the lowest
// IfIndex whose formatted address passes 0x140308d20; empty if none.
CxxString* GetPrimaryMacAddress(CxxString* result) {
    const char* env = getenv(S(0x140c20493));  // "GT_VERIFY_DUMMY_MAC"
    if (env != nullptr) {
        CxxString t;
        ConstructN(&t, env, strlen(env));
        if (t.length == 17) {
            bool ok = sub_140308d20(t.ptr);
            sub_140af1ff0(t.ptr, t.capacity + 1);
            if (ok) {
                sub_140075c40(result, env, &t);
                return result;
            }
        } else {
            DisposeStr(&t);
        }
    }

    unsigned long size = 0x4000;
    int tries = 3;
    ByteVector v;
    v.begin = static_cast<std::uint8_t*>(sub_140af2030(0x4000));
    v.begin[0] = 0;
    v.cap = v.begin + 0x4000;
    memset(v.begin + 1, 0, 0x3fff);
    v.end = v.cap;
    VecGuard g{&v, true};
    unsigned long rc;
    for (;;) {
        rc = GetAdaptersAddresses(0, 14, nullptr, v.begin, &size);
        if (rc != 111) break;  // ERROR_BUFFER_OVERFLOW
        sub_140156570(&v, size);
        if (--tries == 0) break;
    }
    if (rc != 0) {
        SetEmpty(result);
        g.armed = false;
        if (v.begin != nullptr) sub_140af1ff0(v.begin, v.cap - v.begin);
        return result;
    }
    if (v.begin == nullptr) {
        g.armed = false;
        SetEmpty(result);
        return result;
    }

    std::uint8_t* best = nullptr;
    for (std::uint8_t* cur = v.begin; cur != nullptr; cur = GB_FIELD(std::uint8_t*, cur, 0x8)) {
        if (GB_FIELD(std::uint32_t, cur, 0x58) != 6) continue;
        std::uint32_t type = GB_FIELD(std::uint32_t, cur, 0x64);
        if (type != 6 && type != 71) continue;
        char buf[32];
        FormatMac(buf, cur);
        CxxString s;
        ConstructN(&s, buf, strlen(buf));
        if (s.length == 17) {
            bool ok = sub_140308d20(s.ptr);
            sub_140af1ff0(s.ptr, s.capacity + 1);
            if (ok) {
                if (best == nullptr) {
                    best = cur;
                } else if (GB_FIELD(std::uint32_t, cur, 0x4) < GB_FIELD(std::uint32_t, best, 0x4)) {
                    best = cur;
                }
            }
        } else {
            DisposeStr(&s);
        }
    }

    if (best != nullptr) {
        char buf2[32];
        char alloc[32];
        FormatMac(buf2, best);
        sub_140075c40(result, buf2, alloc);
    } else {
        SetEmpty(result);
    }
    g.armed = false;
    sub_140af1ff0(v.begin, v.cap - v.begin);
    return result;
}

// 0x14030b980: true when the MAC address is valid and stable across two
// queries; logs the outcome (identity itself is not logged).
bool LogNativeIdentityStability() {
    Str s1;
    sub_14030b350(&s1.s);
    bool stable;
    const char* word;
    if (s1.s.length == 17 && sub_140308d20(s1.s.ptr)) {
        CxxString s2;
        sub_14030b350(&s2);
        stable = sub_140089620(&s2, &s1.s);
        sub_140acf650(&s2);
        word = stable ? S(0x140c204c5) : S(0x140c204ca);
    } else {
        stable = false;
        word = S(0x140c204ca);
    }
    // "Native identity availability and stability (identity omitted): %s"
    sub_140305160(S(0x140c204d0), word);
    return stable;
}

// 0x14030ba30: delete the file named by a UTF-8 path; with in_userdata the
// path is first replaced by <user data dir> + path.
void DeleteFileUtf8(CxxString* path, bool in_userdata) {
    if (in_userdata) {
        Str dir;
        sub_14030a8b0(&dir.s);
        if (kStrMax - dir.s.length < path->length) sub_140b99a30(AppendError());
        CxxString* r = static_cast<CxxString*>(sub_140ad2390(&dir.s, path->ptr, path->length));
        CxxString tmp;
        MoveConstruct(&tmp, r);
        MoveAssign(path, &tmp);
    }
    if (path->length == 0) return;
    int n = MultiByteToWideChar(0xfde9, 8, path->ptr, static_cast<int>(path->length), nullptr, 0);
    if (n <= 0) return;
    WStr w;
    sub_140ad3b00(&w.s, static_cast<std::uint32_t>(n), 0);
    if (MultiByteToWideChar(0xfde9, 8, path->ptr, static_cast<int>(path->length), w.s.ptr, n) == 0) {
        return;
    }
    if (w.s.length != 0) DeleteFileW(w.s.ptr);
}

}  // namespace gt::platform

namespace gt::audio {

namespace {
inline bool ManagerEmpty(void** dest, void* src, int op, const void* ti) {
    if (op == 0) {
        *dest = const_cast<void*>(ti);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}
inline bool Manager8(void** dest, void** src, int op, const void* ti) {
    if (op == 0) {
        *dest = const_cast<void*>(ti);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return false;
}
}  // namespace

// std::function<void(const std::string&)> manager of
// NativeAudio::KillCachedSounds(bool,bool,int,int,bool)::{lambda(std::string const&)#1}
bool KillCachedSounds_Lambda1Str_Manager(void** dest, void* src, int op) {
    return ManagerEmpty(dest, src, op, GB_GP(const void, 0x140c24120));
}

// Sound entries: std::vector of 40-byte records at NativeAudio+0xf0/+0xf8;
// +0x00 u64 id, +0x21 u8 flag, +0x24 float volume.
// 0x14030bdb0: invoker of NativeAudio::SetMusicVol(float)::{lambda(bool,unsigned,float)#1}
void SetMusicVol_Lambda1_Invoke(void** data, bool* /*all*/, std::uint32_t* /*id*/, float* vol) {
    std::uint8_t* self = static_cast<std::uint8_t*>(data[0]);
    std::uint8_t* it = GB_FIELD(std::uint8_t*, self, 0xf0);
    std::uint8_t* end = GB_FIELD(std::uint8_t*, self, 0xf8);
    if (it == end) return;
    float v = *vol;
    do {
        if (it[0x21] != 0) GB_FIELD(float, it, 0x24) = v;
        it += 0x28;
    } while (end != it);
}

// 0x14030be00: invoker of NativeAudio::SetVol(unsigned long long,float)::{lambda(bool,unsigned,float)#1}
void SetVol_Lambda1_Invoke(void** data, bool* all, std::uint32_t* id, float* vol) {
    std::uint8_t* self = static_cast<std::uint8_t*>(data[0]);
    std::uint8_t* it = GB_FIELD(std::uint8_t*, self, 0xf0);
    std::uint8_t* end = GB_FIELD(std::uint8_t*, self, 0xf8);
    if (it == end) return;
    float v = *vol;
    if (*all) {
        do {
            if (it[0x21] != 0) GB_FIELD(float, it, 0x24) = v;
            it += 0x28;
        } while (end != it);
    } else {
        std::uint64_t key = *id;
        do {
            if (GB_FIELD(std::uint64_t, it, 0) == key) GB_FIELD(float, it, 0x24) = v;
            it += 0x28;
        } while (end != it);
    }
}

// 0x14030be80 / 0x14030bf90: empty functions.
void Nullsub_14030be80() {}
void Nullsub_14030bf90() {}

bool SetMusicVol_Lambda1_Manager(void** dest, void** src, int op) {
    return Manager8(dest, src, op, GB_GP(const void, 0x140c24140));
}
bool SetVol_Lambda1_Manager(void** dest, void** src, int op) {
    return Manager8(dest, src, op, GB_GP(const void, 0x140c24130));
}
// NativeAudio::KillCachedSounds(bool,bool,int,int,bool)::{lambda(unsigned long long)#1}
bool KillCachedSounds_Lambda1U64_Manager(void** dest, void** src, int op) {
    return Manager8(dest, src, op, GB_GP(const void, 0x140c24110));
}
// NativeAudio::KillCachedSounds(bool,bool,int,int,bool)::{lambda()#1}
bool KillCachedSounds_Lambda1Void_Manager(void** dest, void** src, int op) {
    return Manager8(dest, src, op, GB_GP(const void, 0x140c24100));
}

// 0x14030bfa0 / 0x14030bfc0: qsort-style three-way compares.
int CompareU32(const std::uint32_t* a, const std::uint32_t* b) {
    std::uint32_t x = *a;
    std::uint32_t y = *b;
    if (x < y) return -1;
    return y < x;
}
int CompareU16(const std::uint16_t* a, const std::uint16_t* b) {
    std::uint16_t x = *a;
    std::uint16_t y = *b;
    if (x < y) return -1;
    return y < x;
}

// stb_vorbis imdct_step3_inner_r_loop(lim, e, d0, k_off, A, k1) with k1
// constant-propagated.
template <int K1>
inline void ImdctStep3InnerRLoop(int lim, float* e, int d0, int k_off, float* A) {
    float* e0 = e + d0;
    float* e2 = e0 + k_off;
    for (int i = lim >> 2; i > 0; --i) {
        float k00_20 = e0[-0] - e2[-0];
        float k01_21 = e0[-1] - e2[-1];
        e0[-0] += e2[-0];
        e0[-1] += e2[-1];
        e2[-0] = (k00_20)*A[0] - (k01_21)*A[1];
        e2[-1] = (k01_21)*A[0] + (k00_20)*A[1];
        A += K1;

        k00_20 = e0[-2] - e2[-2];
        k01_21 = e0[-3] - e2[-3];
        e0[-2] += e2[-2];
        e0[-3] += e2[-3];
        e2[-2] = (k00_20)*A[0] - (k01_21)*A[1];
        e2[-3] = (k01_21)*A[0] + (k00_20)*A[1];
        A += K1;

        k00_20 = e0[-4] - e2[-4];
        k01_21 = e0[-5] - e2[-5];
        e0[-4] += e2[-4];
        e0[-5] += e2[-5];
        e2[-4] = (k00_20)*A[0] - (k01_21)*A[1];
        e2[-5] = (k01_21)*A[0] + (k00_20)*A[1];
        A += K1;

        k00_20 = e0[-6] - e2[-6];
        k01_21 = e0[-7] - e2[-7];
        e0[-6] += e2[-6];
        e0[-7] += e2[-7];
        e2[-6] = (k00_20)*A[0] - (k01_21)*A[1];
        e2[-7] = (k01_21)*A[0] + (k00_20)*A[1];
        A += K1;

        e0 -= 8;
        e2 -= 8;
    }
}

void ImdctStep3InnerRLoop_k8(int lim, float* e, int d0, int k_off, float* A) {
    ImdctStep3InnerRLoop<8>(lim, e, d0, k_off, A);
}
void ImdctStep3InnerRLoop_k16(int lim, float* e, int d0, int k_off, float* A) {
    ImdctStep3InnerRLoop<16>(lim, e, d0, k_off, A);
}

// 0x14030c3b0 / 0x14030c3c0: deleting destructors of 0x28-byte objects.
void Delete28_14030c3b0(void* p) { sub_140af1ff0(p, 0x28); }
void Delete28_14030c3c0(void* p) { sub_140af1ff0(p, 0x28); }

// 0x14030c3d0: frees a vector buffer held at +0x10 (begin) / +0x20 (cap).
void FreeVectorAt10(void* o) {
    std::uint8_t* b = GB_FIELD(std::uint8_t*, o, 0x10);
    if (b != nullptr) sub_140af1ff0(b, GB_FIELD(std::uint8_t*, o, 0x20) - b);
}

// 0x14030c400 audio_open: opens the SDL audio device once (44100 Hz,
// AUDIO_F32LSB, stereo, 1024 samples) and unpauses it.
// self+0xb8 u32 device id, self+0xc0 obtained SDL_AudioSpec.
bool AudioOpen(void* self) {
    if (GB_FIELD(std::uint32_t, self, 0xb8) != 0) return true;
    struct {
        std::uint64_t freq_format_channels;  // freq 44100, format 0x8120, channels 2
        std::uint64_t samples;               // samples 1024, padding 0, size 0
        void* callback;
        void* userdata;
    } spec;
    spec.userdata = self;
    spec.freq_format_channels = 0x281200000ac44ull;
    spec.callback = reinterpret_cast<void*>(&sub_140316d30);
    spec.samples = 0x400;
    std::uint32_t dev = SDL_OpenAudioDevice(nullptr, 0, &spec,
                                            static_cast<std::uint8_t*>(self) + 0xc0, 0);
    GB_FIELD(std::uint32_t, self, 0xb8) = dev;
    if (dev != 0) {
        SDL_PauseAudioDevice(dev, 0);
        dev = GB_FIELD(std::uint32_t, self, 0xb8);
    }
    return dev != 0;
}

}  // namespace gt::audio

GB_HOOK(0x14030a6a0, gt::platform::GetAssetsDir)
GB_HOOK(0x14030a8b0, gt::platform::GetUserDataDir)
GB_HOOK(0x14030b350, gt::platform::GetPrimaryMacAddress)
GB_HOOK(0x14030b980, gt::platform::LogNativeIdentityStability)
GB_HOOK(0x14030ba30, gt::platform::DeleteFileUtf8)
GB_HOOK(0x14030bd80, gt::audio::KillCachedSounds_Lambda1Str_Manager)
GB_HOOK(0x14030bdb0, gt::audio::SetMusicVol_Lambda1_Invoke)
GB_HOOK(0x14030be00, gt::audio::SetVol_Lambda1_Invoke)
GB_HOOK(0x14030be90, gt::audio::SetMusicVol_Lambda1_Manager)
GB_HOOK(0x14030bed0, gt::audio::SetVol_Lambda1_Manager)
GB_HOOK(0x14030bf10, gt::audio::KillCachedSounds_Lambda1U64_Manager)
GB_HOOK(0x14030bf50, gt::audio::KillCachedSounds_Lambda1Void_Manager)
GB_HOOK(0x14030bfa0, gt::audio::CompareU32)
GB_HOOK(0x14030bfc0, gt::audio::CompareU16)
// stb_vorbis imdct_step3_iter0_loop / imdct_step3_inner_r_loop.constprop (k1=16):
// owned by the stb_vorbis swap (src/thirdparty_glue/stb_vorbis_hooks.cpp) when enabled.
#if !GB_STB_VORBIS_SWAP
GB_HOOK(0x14030bfe0, gt::audio::ImdctStep3InnerRLoop_k8)
GB_HOOK(0x14030c1c0, gt::audio::ImdctStep3InnerRLoop_k16)
#endif
GB_HOOK(0x14030c3b0, gt::audio::Delete28_14030c3b0)
GB_HOOK(0x14030c3c0, gt::audio::Delete28_14030c3c0)
GB_HOOK(0x14030c3d0, gt::audio::FreeVectorAt10)
GB_HOOK(0x14030c400, gt::audio::AudioOpen)
