// Batch pr-0223 (index 222): 13 functions 0x140308f40..0x140309697
// (classified proton-sdk-engine, subsystem "options / settings / save.dat").
//
// Translated from the disassembly (rebuild-asm chunks/140308f3b.asm), Hex-Rays
// used as a hint only.  No RTTI names; most are small std::function invokers /
// managers and lambdas (0x140309170 is the manager of main::{lambda()#2},
// typeinfo at 0x140c23348).
//
//   0x140308f40  SDL_CaptureMouse(SDL_FALSE) (tail call)
//   0x140308f50  this_thread::sleep_until-style: sleep (*deadline - now()) ns
//   0x140308ff0  destructor of the global std::string at 0x140dee8e0
//   0x140309020  forward (*a1, (u8)*a2, a3) to 0x14006bb20
//   0x140309030  forward *a1 to 0x14006d8d0
//   0x140309040  forward *a1 to 0x14006b440
//   0x140309050  copy a std::string, call vtable slot 0x20 (devirt. 0x1405c0240)
//   0x140309170  std::function manager, heap functor of 32 bytes
//   0x140309200  std::stoi(const char*) (__gnu_cxx::__stoa, base 10, no idx)
//   0x1403092a0  lambda: save "save.dat", timers, signals, vslot 0xf0
//   0x1403093d0  lambda: vslot 0xf8 of 0x14030d300(), signal at +0xb8
//   0x140309460  create directory tree from a UTF-8 std::string (bool)
//   0x140309620  vslot 0x50 wrapper, devirtualised body of 0x1405c0820
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

using gt::inventory::CxxString;

extern "C" {
__declspec(dllimport) int* __cdecl _errno(void);
__declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned cp, unsigned long flags, const char* mb,
                                                        int cbmb, wchar_t* wc, int ccwc);
__declspec(dllimport) int __stdcall SHCreateDirectoryExW(void* hwnd, const wchar_t* path, const void* sa);
__declspec(dllimport) unsigned long __stdcall GetFileAttributesW(const wchar_t* path);
__declspec(dllimport) unsigned long __stdcall GetTickCount(void);

std::int64_t SDL_CaptureMouse(int enabled);                         // thunk 0x1409c3ad0
std::int64_t SDL_PauseAudioDevice(std::uint32_t dev, int pause_on);   // thunk 0x1409c39c8
long strtol(const char* s, char** end, int base);                     // thunk 0x1409e1660
void* memcpy(void* d, const void* s, std::size_t n);                  // thunk 0x1409e1470

std::int64_t sub_140acb700(void);                                     // clock::now() count
std::int64_t sub_140aa6080(std::int64_t secs, std::int64_t nsecs);    // this_thread::__sleep_for
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
char* sub_140ad2550(CxxString* s, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void* sub_140acf670(CxxString* s, std::uint64_t pos, std::uint64_t len1, const char* str,
                    std::uint64_t len2);                              // string::_M_replace
std::int64_t sub_14006bb20(void* a, std::uint32_t b, std::uint64_t c);
std::int64_t sub_14006d8d0(void* a);
std::int64_t sub_14006b440(void* a);
std::int64_t sub_1405c0240(void);
[[noreturn]] void sub_140b999e0(const char* what);                    // std::__throw_invalid_argument
[[noreturn]] void sub_140b99a80(const char* what);                    // std::__throw_out_of_range
void sub_1405d0660(void* self, CxxString* name, int flag);
void sub_14008d190(void* sig, void* arg);                             // signal<...>::operator()
void* sub_14030d300(void);
void sub_14030c4a0(void* self);
void sub_14030be80(void* self);
void sub_1405b66f0(void* self);
void sub_1405b6700(void* self);
void sub_140453cb0(void* self);
void sub_1405c0820(void* self);
void sub_1404b42f0(void* self);
void sub_140ad3b00(void* ws, std::uint64_t n, std::uint32_t ch);      // wstring::_M_construct(n, c)
void sub_140ad6bb0(void* dst, const void* src);                       // wstring copy-construct
}

namespace proton {
namespace {

// std::wstring (__cxx11) layout.
struct CxxWString0223 {
    wchar_t* ptr;            // +0x00
    std::uint64_t length;    // +0x08
    union {
        wchar_t buf[8];      // +0x10
        std::uint64_t capacity;
    };
};
static_assert(offsetof(CxxWString0223, length) == 0x08);
static_assert(offsetof(CxxWString0223, buf) == 0x10);
static_assert(sizeof(CxxWString0223) == 0x20);

struct Str0223Guard {
    CxxString* s;
    ~Str0223Guard() {
        if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
    }
};

struct WStr0223Guard {
    CxxWString0223* s;
    ~WStr0223Guard() {
        if (s->ptr != s->buf) sub_140af1ff0(s->ptr, (s->capacity + 1) * 2);
    }
};

// _Save_errno of __gnu_cxx::__stoa.
struct SaveErrno0223 {
    int saved;
    SaveErrno0223() {
        saved = *_errno();
        *_errno() = 0;
    }
    ~SaveErrno0223() {
        if (*_errno() == 0) *_errno() = saved;
    }
};

}  // namespace

// 0x140308f40
std::int64_t CaptureMouseOff_140308f40() { return SDL_CaptureMouse(0); }

// 0x140308f50
std::int64_t SleepUntil_140308f50(const double* deadline) {
    std::int64_t now = sub_140acb700();
    double nowd = static_cast<double>(now);
    double d = *deadline;
    if (!(d > nowd)) return now;
    d = d - nowd;
    if (!(d > 0.0)) return now;
    if (d > GB_G(const double, 0x140c236c8)) return sub_140aa6080(0x7fffffffffffffffLL, 0);
    double giga = GB_G(const double, 0x140c236d0);  // 1e9
    std::int64_t secs = static_cast<std::int64_t>(d / giga);
    std::int64_t ns = static_cast<std::int64_t>(d - static_cast<double>(secs) * giga);
    if (ns > 999999999) ns = 999999999;
    return sub_140aa6080(secs, static_cast<std::int64_t>(static_cast<std::int32_t>(ns)));
}

// 0x140308ff0
void DestroyGlobalString_140308ff0() {
    CxxString& s = GB_G(CxxString, 0x140dee8e0);
    if (s.ptr != GB_GP(char, 0x140dee8f0)) sub_140af1ff0(s.ptr, s.capacity + 1);
}

// 0x140309020
std::int64_t Invoke_140309020(void** a1, const std::uint8_t* a2, std::uint64_t a3) {
    return sub_14006bb20(*a1, *a2, a3);
}

// 0x140309030
std::int64_t Invoke_140309030(void** a1) { return sub_14006d8d0(*a1); }

// 0x140309040
std::int64_t Invoke_140309040(void** a1) { return sub_14006b440(*a1); }

// 0x140309050
std::int64_t CallSlot20WithStringCopy_140309050(void* self, const CxxString* src) {
    using Fn = std::int64_t(void*, CxxString*, std::uint64_t, std::uint64_t, int, int);
    Fn* fn = GB_VCALL(Fn, self, 0x20);
    const char* sp = src->ptr;
    std::uint64_t len = src->length;
    CxxString tmp;
    tmp.ptr = tmp.buf;
    Str0223Guard guard{&tmp};
    char* dst = tmp.buf;
    if (len > 15) {
        dst = sub_140ad2550(&tmp, &len, 0);
        tmp.ptr = dst;
        tmp.capacity = len;
    }
    if (len == 0)
        *dst = *sp;
    else
        memcpy(dst, sp, len + 1);
    tmp.length = len;
    std::int64_t r = 0;
    if (reinterpret_cast<void*>(fn) != reinterpret_cast<void*>(&sub_1405c0240))
        r = fn(self, &tmp, 0, 0, 1, 0);
    return r;
}

// 0x140309170: std::function manager of main::{lambda()#2} (32-byte functor on the heap)
std::uint32_t LambdaManager_140309170(void** dest, void* const* src, int op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c23348);
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        const std::uint8_t* from = static_cast<const std::uint8_t*>(*src);
        std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(0x20));
        std::memcpy(p, from, 16);
        std::memcpy(p + 16, from + 16, 16);
        *dest = p;
    } else if (op == 3) {
        if (*dest != nullptr) sub_140af1ff0(*dest, 0x20);
    }
    return 0;
}

// 0x140309200: std::stoi
int Stoi_140309200(const char* str) {
    SaveErrno0223 guard;
    char* end;
    int r = static_cast<int>(strtol(str, &end, 10));
    if (str == end) sub_140b999e0(GB_GP(const char, 0x140c20429));
    if (*_errno() == 34) sub_140b99a80(GB_GP(const char, 0x140c20429));
    return r;
}

// 0x1403092a0
void SaveLambda_1403092a0(std::uint8_t** cap) {
    std::uint8_t* app = *cap;
    using V = void(void*);
    V* f40 = GB_VCALL(V, app, 0x40);
    if (reinterpret_cast<void*>(f40) != reinterpret_cast<void*>(&sub_140453cb0)) {
        f40(app);
        return;
    }
    {
        CxxString name;
        name.ptr = name.buf;
        std::memcpy(name.buf, "save.dat", 8);
        name.buf[8] = 0;
        name.length = 8;
        Str0223Guard guard{&name};
        sub_1405d0660(app + 0xd5a8, &name, 1);
    }
    if (GB_FIELD(std::uint8_t, app, 0x10ea6) != 0)
        GB_FIELD(std::uint32_t, app, 0xa84) = static_cast<std::uint32_t>(GetTickCount()) + 20000;
    if (GB_FIELD(std::uint8_t, app, 0x858) == 0) {
        GB_FIELD(std::uint8_t, app, 0x858) = 1;
        sub_14008d190(GB_FIELD(void*, app, 0x88), nullptr);
        sub_14008d190(GB_FIELD(void*, app, 0xa0), nullptr);
    }
    void* obj = sub_14030d300();
    V* ff0 = GB_VCALL(V, obj, 0xf0);
    if (reinterpret_cast<void*>(ff0) == reinterpret_cast<void*>(&sub_14030be80)) return;
    if (reinterpret_cast<void*>(ff0) == reinterpret_cast<void*>(&sub_1405b66f0)) return;
    ff0(obj);
}

// 0x1403093d0
void Lambda_1403093d0(std::uint8_t** cap) {
    std::uint8_t* app = *cap;
    std::uint8_t* obj = static_cast<std::uint8_t*>(sub_14030d300());
    using V = void(void*);
    V* ff8 = GB_VCALL(V, obj, 0xf8);
    if (reinterpret_cast<void*>(ff8) == reinterpret_cast<void*>(&sub_14030c4a0)) {
        std::uint32_t dev = GB_FIELD(std::uint32_t, obj, 0xb8);
        if (dev != 0) SDL_PauseAudioDevice(dev, 0);
    } else if (reinterpret_cast<void*>(ff8) != reinterpret_cast<void*>(&sub_1405b6700)) {
        ff8(obj);
    }
    if (GB_FIELD(std::uint8_t, app, 0x858) == 0) return;
    void* sig = GB_FIELD(void*, app, 0xb8);
    GB_FIELD(std::uint8_t, app, 0x858) = 0;
    sub_14008d190(sig, nullptr);
}

// 0x140309460: SHCreateDirectoryExW on the UTF-16 form of a UTF-8 path.
bool CreateDirectoryTree_140309460(const CxxString* path) {
    CxxWString0223 wpath;
    wpath.ptr = wpath.buf;
    WStr0223Guard wguard{&wpath};
    bool converted = false;
    if (path->length != 0) {
        int n = MultiByteToWideChar(0xfde9, 8, path->ptr, static_cast<int>(path->length), nullptr, 0);
        if (n > 0) {
            CxxWString0223 tmp;
            tmp.ptr = tmp.buf;
            WStr0223Guard tguard{&tmp};
            sub_140ad3b00(&tmp, static_cast<std::uint32_t>(n), 0);
            if (MultiByteToWideChar(0xfde9, 8, path->ptr, static_cast<int>(path->length), tmp.ptr, n) != 0) {
                sub_140ad6bb0(&wpath, &tmp);
                converted = true;
            }
        }
    }
    if (!converted) {
        wpath.ptr = wpath.buf;
        wpath.length = 0;
        wpath.buf[0] = 0;
    }
    if (wpath.length == 0) return false;
    int rc = SHCreateDirectoryExW(nullptr, wpath.ptr, nullptr);
    if (rc != 0 && rc != 0xb7 && rc != 0x50) return false;
    bool ok = false;  // original: low byte 0, upper bits unspecified
    unsigned long attrs = GetFileAttributesW(wpath.ptr);
    if (attrs != 0xffffffffUL) ok = ((attrs >> 4) & 1) != 0;
    return ok;
}

// 0x140309620
void Slot50_140309620(std::uint8_t* self) {
    using V = void(void*);
    V* f50 = GB_VCALL(V, self, 0x50);
    if (reinterpret_cast<void*>(f50) != reinterpret_cast<void*>(&sub_1405c0820)) {
        f50(self);
        return;
    }
    if (GB_FIELD(void*, self, 0x30) == nullptr) return;
    V* f30 = GB_VCALL(V, self, 0x30);
    if (reinterpret_cast<void*>(f30) != reinterpret_cast<void*>(&sub_1404b42f0)) f30(self);
    GB_FIELD(void*, self, 0x30) = nullptr;
    CxxString* s = &GB_FIELD(CxxString, self, 0x8);
    sub_140acf670(s, 0, s->length, GB_GP(const char, 0x140c2042e), 0);
}

}  // namespace proton

GB_HOOK(0x140308f40, proton::CaptureMouseOff_140308f40)
GB_HOOK(0x140308f50, proton::SleepUntil_140308f50)
GB_HOOK(0x140308ff0, proton::DestroyGlobalString_140308ff0)
GB_HOOK(0x140309020, proton::Invoke_140309020)
GB_HOOK(0x140309030, proton::Invoke_140309030)
GB_HOOK(0x140309040, proton::Invoke_140309040)
GB_HOOK(0x140309050, proton::CallSlot20WithStringCopy_140309050)
GB_HOOK(0x140309170, proton::LambdaManager_140309170)
GB_HOOK(0x140309200, proton::Stoi_140309200)
GB_HOOK(0x1403092a0, proton::SaveLambda_1403092a0)
GB_HOOK(0x1403093d0, proton::Lambda_1403093d0)
GB_HOOK(0x140309460, proton::CreateDirectoryTree_140309460)
GB_HOOK(0x140309620, proton::Slot50_140309620)
