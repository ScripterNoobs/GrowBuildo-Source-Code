// Batch pr-0361 (work/batches.json index 360): Proton SDK engine code at
// 0x1405bf1b0 .. 0x1405c2b81.  Translated from the disassembly
// (objdump of out/base.exe, rebuild-asm chunk 1405b92f0.asm lines 4904..)
// with the ida-full Hex-Rays output as a hint only (it drops the float
// arguments of 0x1405c0910 / 0x1405c1c30 and most LogMsg arguments).
//
// Upstream reference: third_party/proton/proton-cb6a6d9ea5/shared/BaseApp.cpp,
// util/MiscUtils.cpp, util/MathUtils.cpp, util/CRandom.cpp,
// FileSystem/FileManager.cpp.  The original was built with LTO, so many small
// upstream helpers are inlined (GameTimer::Reset, SetPrimaryScreenSize,
// AudioManagerSDL::Init/Suspend/Resume, GetSystemTimeAccurate, the rt* GL
// wrappers, deque::push_back, ...).  Devirtualised calls keep the original
// "compare vtable slot with the known implementation" shape.
//
//   0x1405bf1b0  BaseApp::CheckAutoScreenshotParms
//   0x1405bf710  BaseApp::Init
//   0x1405bfad0  BaseApp::~BaseApp (complete object destructor)
//   0x1405c0190  BaseApp deleting destructor (size 0xa58)
//   0x1405c01c0  BaseApp::Kill
//   0x1405c0240  virtual returning 0 (BaseApp slot, unidentified)
//   0x1405c0250  BaseApp::OnPreInitVideo (SetPrimaryScreenSize(1024, 768))
//   0x1405c0270  empty virtual
//   0x1405c0280  BaseApp::OnMemoryWarning
//   0x1405c0290  atexit destructor of the global RenderBatcher (g_globalBatcher)
//   0x1405c0330  deleting destructor of a 0xb8-byte object holding 4 strings
//   0x1405c03d0  BaseApp::OnEnterBackground
//   0x1405c0450  string setter (_M_assign of this+0x40)
//   0x1405c0460  string setter (_M_assign of this+0x98)
//   0x1405c0470  BaseApp::Update
//   0x1405c0540  atexit destructor of a static 8-element Variant array
//   0x1405c0640  AudioManagerSDL "is handle at +0x30 playing" helper
//   0x1405c0760  BaseApp::OnEnterForeground
//   0x1405c07f0  returns std::string("unknown")
//   0x1405c0820  stop handle at +0x30 and clear the string at +0x08
//   0x1405c0880  apply the manual-rotation orientation (rtRotatef)
//   0x1405c0910  GenerateSetPerspectiveFOV (constants folded, arg = aspect)
//   0x1405c0d20  BaseApp::OnScreenSizeChange
//   0x1405c0d60  LogError(const char*, ...)
//   0x1405c0e10  BaseApp::GetTouch
//   0x1405c0e40  GetAlignmentOffset
//   0x1405c0f30  TurnAngleToward_Degrees
//   0x1405c0fd0  CRandom::Random
//   0x1405c1300  StringTokenize
//   0x1405c14c0  FilterToValidAscii
//   0x1405c1780  FilterToNumbers
//   0x1405c18f0  std::deque<OSMessage>::_M_push_back_aux
//   0x1405c1c30  BaseApp::SetFPSLimit (static form, fps in xmm0)
//   0x1405c1e60  BaseApp::SetVideoMode (width, height, fullscreen)
//   0x1405c2060  OnFullscreenToggleRequest-style helper (screen size -> SetVideoMode)
//   0x1405c20c0  FileExists(const std::string&) (FileManager reverse search + fopen)
//   0x1405c2260  load-from-file helper (FileManager::Get + 0x1405d4c60)
//   0x1405c2480  identical LTO copy of 0x1405c2260
//   0x1405c26a0  SeparateStringSTL(const char*, int index, char delimiter)
//   0x1405c2820  audio file-name filter: "mp3" -> "ogg" when AudioManager +0x90 is set
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <bit>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../include_pending/batch_360_types.hpp"

using proton::b360::OSMessage;
using proton::b360::OSMessageDeque;
using proton::b360::Str;
using proton::b360::StrVec;

extern "C" {
// runtime (libstdc++ / libsupc++ in the original image)
void sub_140af1ff0(void* p, std::uint64_t size);                              // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                                      // operator new(size_t)
void sub_140af1fd0(void* p);                                                  // operator delete[]
void sub_140b80cc0(void* p);                                                  // if (p) delete[] p
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);    // string::_M_create
void sub_140ad2440(void* dst, const void* src);                               // string::_M_assign
void sub_140acf650(void* str);                                                // string::_M_dispose
void sub_1400883a0(void* str, const char* s, std::uint64_t n);                // string::_M_construct<true>
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1,
                    const char* s, std::uint64_t n2);                         // string::_M_replace
void sub_140ad25d0(void* str, std::uint64_t pos, std::uint64_t len1,
                   const char* s, std::uint64_t len2);                        // string::_M_mutate
std::uint64_t sub_140a3ac60(const void* str, const char* s, std::uint64_t pos,
                            std::uint64_t n);                                 // string::find(const char*, pos, n)
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                        // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99a30(const char* what);                            // std::__throw_length_error
void sub_14015d8b0(void* vec, void* str);                                     // vector<string>::push_back
void sub_1400776c0(void* vec);                                                // vector<string>::~vector
void sub_140b6d480(void* msg);                                                // OSMessage::~OSMessage
void* sub_1409e10c0();                                                        // __local_stdio_printf_options

// CRT / Win32 / GL / SDL imports
void* memcpy(void* d, const void* s, std::size_t n);
void* memmove(void* d, const void* s, std::size_t n);
void* memset(void* d, int c, std::size_t n);
std::size_t strlen(const char* s);
int atoi(const char* s);
void srand(unsigned int seed);
int tolower(int c);
void* fopen(const char* name, const char* mode);
int fclose(void* fp);
int __stdio_common_vsnprintf_s(unsigned long long options, char* buf, std::size_t size,
                               std::size_t count, const char* fmt, void* locale, va_list va);
__declspec(dllimport) int __stdcall QueryPerformanceCounter(std::int64_t* count);
__declspec(dllimport) int __stdcall GetSystemMetrics(int index);
__declspec(dllimport) const unsigned char* __stdcall glGetString(unsigned int name);
__declspec(dllimport) void __stdcall glGetIntegerv(unsigned int pname, int* params);
__declspec(dllimport) void __stdcall glMatrixMode(unsigned int mode);
__declspec(dllimport) void __stdcall glPopMatrix();
__declspec(dllimport) void __stdcall glLoadIdentity();
__declspec(dllimport) void __stdcall glLoadMatrixf(const float* m);
__declspec(dllimport) void __stdcall glDepthMask(unsigned char flag);
__declspec(dllimport) void __stdcall glEnable(unsigned int cap);
__declspec(dllimport) void __stdcall glCullFace(unsigned int mode);
__declspec(dllimport) void __stdcall glRotatef(float angle, float x, float y, float z);
std::uint32_t SDL_OpenAudioDevice(const char* device, int iscapture, const void* desired,
                                  void* obtained, int allowed_changes);
void SDL_PauseAudioDevice(std::uint32_t dev, int pause_on);
void SDL_LockAudioDevice(std::uint32_t dev);
void SDL_UnlockAudioDevice(std::uint32_t dev);

// original code
void sub_140305160(const char* fmt, ...);                 // LogMsg
std::uint8_t* sub_140008d50();                            // GetBaseApp
std::uint8_t* sub_14030d300();                            // GetAudioManager
std::uint32_t sub_1405d1760();                            // GetSystemTimeTick
void sub_1405bf1b0(void* app);                            // BaseApp::CheckAutoScreenshotParms
void sub_1405bfad0(void* app);                            // BaseApp::~BaseApp
void sub_140014ff0(void* app);                            // App::~App
void sub_1405c1c30(float fps);                            // BaseApp::SetFPSLimit
void sub_1405c1e60(int width, int height, bool fullscreen); // BaseApp::SetVideoMode
void sub_1405c18f0(void* deque, const void* msg);         // deque<OSMessage>::_M_push_back_aux
void sub_1405c0910(float aspect);                         // GenerateSetPerspectiveFOV
void sub_1405f07a0(void* p);
void sub_1405f0550(void* p);
void sub_1405d3fa0(void* p);
void sub_1405d3ca0(void* tree, void* node);               // _Rb_tree::_M_erase
void sub_1405c65d0(void* p);
void sub_14023a6f0(void* p);
void sub_140001a90(void* p);
void sub_14008d190(void* sig, void* arg);                 // signal(VariantList*)
void sub_140089660(void* sig);                            // signal()
void sub_1405d1960(void* timer);                          // GameTimer::Update
void sub_1405d8400(void* mm);                             // MessageManager::Update
void sub_1405e3160();
void sub_1405e1850();
void sub_1405e18c0(float angle);
void* sub_1406163e0(float* out_matrix, const float* angle);
void sub_1406162c0(float* m, const void* rhs);
std::uint8_t* sub_1405cee10(void* fm, void* name, std::int32_t* size, int b1, int b2);  // FileManager::Get
void sub_1405d4c60(void* p, void* data, int z);
}

namespace proton {

namespace {

constexpr std::uint64_t kNpos = ~0ull;

template <typename T>
inline T& At(void* base, std::int64_t off) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + off);
}

template <typename T>
inline T* VSlot(void* obj, std::size_t off) {
    return *reinterpret_cast<T**>(*reinterpret_cast<std::uint8_t**>(obj) + off);
}

inline bool IsFn(const void* fn, const void* orig) { return fn == orig; }

// Inline string release as written by the original (_M_dispose inlined).
inline void StrFree(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Unwind-only cleanups (the original landing pads).  release() disarms them
// on the normal path, which does its own inline cleanup.
struct DisposeOnUnwind {
    Str* s;
    ~DisposeOnUnwind() { if (s) sub_140acf650(s); }
    void release() { s = nullptr; }
};

// Copy of an std::string as inlined by the original (len+1 bytes copied
// including the terminator).
inline void StrCopyInline(Str* dst, const Str* src) {
    std::uint64_t len = src->n;
    dst->p = dst->buf;
    if (len > 15) {
        dst->p = sub_140ad2550(dst, &len, 0);
        dst->cap = len;
    }
    if (len == 0)
        dst->p[0] = src->p[0];
    else
        memcpy(dst->p, src->p, len + 1);
    dst->n = len;
}

// std::string::push_back as inlined by the original.
inline void StrPushBack(Str* s, char c) {
    std::uint64_t len = s->n;
    std::uint64_t cap = (s->p == s->buf) ? 15 : s->cap;
    if (cap < len + 1) sub_140ad25d0(s, len, 0, nullptr, 1);
    s->p[len] = c;
    s->p[len + 1] = 0;
    s->n = len + 1;
}

// OSMessage copy constructor as inlined into deque::push_back.
inline void OSMessageCopy(OSMessage* dst, const OSMessage* src) {
    *reinterpret_cast<std::uint64_t*>(dst) = *reinterpret_cast<const std::uint64_t*>(src);
    dst->s20.p = dst->s20.buf;
    memcpy(&dst->x, &src->x, 16);
    dst->f18 = src->f18;
    sub_1400883a0(&dst->s20, src->s20.p, src->s20.n);
    DisposeOnUnwind g20{&dst->s20};
    dst->i40 = src->i40;
    dst->b44 = src->b44;
    dst->s48.p = dst->s48.buf;
    sub_1400883a0(&dst->s48, src->s48.p, src->s48.n);
    DisposeOnUnwind g48{&dst->s48};
    dst->s68.p = dst->s68.buf;
    sub_1400883a0(&dst->s68, src->s68.p, src->s68.n);
    g48.release();
    g20.release();
}

inline void OSMessageDestroyStrings(OSMessage* m) {
    StrFree(&m->s68);
    StrFree(&m->s48);
    StrFree(&m->s20);
}

// local OSMessage destroyed by its out-of-line destructor on unwind only
struct OSMessageOnUnwind {
    OSMessage* m;
    ~OSMessageOnUnwind() { if (m) sub_140b6d480(m); }
};

// BaseApp::m_OSMessages.push_back(o) as inlined in SetFPSLimit/SetVideoMode
inline void PushOSMessage(const OSMessage* o) {
    std::uint8_t* app = sub_140008d50();
    OSMessageDeque* d = reinterpret_cast<OSMessageDeque*>(app + 0x7b8);
    OSMessage* cur = d->finish.cur;
    if (cur == d->finish.last - 1) {
        sub_1405c18f0(d, o);
    } else {
        OSMessageCopy(cur, o);
        d->finish.cur = d->finish.cur + 1;
    }
}

// m_gameTimer.Reset() inlined (GameTimer at BaseApp +0x1c0)
inline void GameTimerReset(std::uint8_t* self) {
    if (At<std::int32_t>(self, 0x244) != 0) {
        std::uint8_t* nodeEnd = At<std::uint8_t*>(self, 0x238) + 8;
        std::uint8_t** node = reinterpret_cast<std::uint8_t**>(At<std::uint8_t*>(self, 0x218) + 8);
        At<std::int32_t>(self, 0x240) = 0;
        std::uint64_t s0[2], s1[2];
        memcpy(s0, self + 0x200, 16);
        memcpy(s1, self + 0x210, 16);
        At<std::int32_t>(self, 0x1d8) = 0;
        At<std::uint64_t>(self, 0x1dc) = 0;
        At<std::uint64_t>(self, 0x1c8) = 0;
        At<std::uint64_t>(self, 0x1d0) = 0;
        for (; reinterpret_cast<std::uint8_t*>(node) < nodeEnd; ++node)
            sub_140af1ff0(*node, 0x200);
        At<std::uint8_t>(self, 0x1e4) = 0;
        memcpy(self + 0x220, s0, 16);
        memcpy(self + 0x230, s1, 16);
    } else {
        std::uint32_t t = sub_1405d1760();
        At<std::uint8_t>(self, 0x1e4) = 0;
        At<std::uint32_t>(self, 0x1cc) = t;
        At<std::uint32_t>(self, 0x1c8) = t;
        At<std::uint64_t>(self, 0x1dc) = 0;
        At<std::int32_t>(self, 0x1d0) = 0;
    }
    At<std::uint32_t>(self, 0x1ec) = 0x3f800000u;  // 1.0f
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1405bf1b0: BaseApp::CheckAutoScreenshotParms()
// layout: BaseApp +0x860 vector<string> m_commandLineParms, +0x9f1 bool
// m_autoScreenshotParmsChecked, +0x9f8 string m_autoScreenshotFile,
// +0xa18 int m_autoScreenshotAtMS, +0xa1c bool m_autoScreenshotQuit,
// +0xa40 int m_autoResizeAtMS, +0xa50 int m_autoReloadSurfacesAtMS.
// (This build has no g_autoScreenshotRespectFpsLimit store.)
void BaseApp_CheckAutoScreenshotParms(std::uint8_t* self)
{
    if (At<std::uint8_t>(self, 0x9f1) != 0) return;
    At<std::uint8_t>(self, 0x9f1) = 1;

    Str* parms = At<Str*>(self, 0x860);
    if (At<Str*>(self, 0x868) != parms) {
        std::uint32_t i = 0;
        do {
            // string parm = ToLowerCaseString(m_commandLineParms[i]);
            Str parm;
            StrCopyInline(&parm, &parms[i]);
            DisposeOnUnwind guard{&parm};
            for (std::uint32_t j = 0; j < parm.n; ++j)
                parm.p[j] = static_cast<char>(tolower(static_cast<signed char>(parm.p[j])));

            const std::uint32_t next = i + 1;
            const std::uint64_t len = parm.n;
            const char* s = parm.p;
            auto count = [&]() {
                return static_cast<std::uint64_t>(At<Str*>(self, 0x868) - At<Str*>(self, 0x860));
            };

            if (len == 15 && *reinterpret_cast<const std::uint64_t*>(s) == 0x7263736f7475612dull &&
                *reinterpret_cast<const std::uint64_t*>(s + 7) == 0x746f68736e656572ull) {
                // -autoscreenshot <file> <ms>
                if (static_cast<std::uint64_t>(i + 2) < count()) {
                    sub_140ad2440(self + 0x9f8, &At<Str*>(self, 0x860)[next]);
                    At<std::int32_t>(self, 0xa18) = atoi(At<Str*>(self, 0x860)[i + 2].p);
                }
            } else if (len == 9) {
                // -autoquit
                if (*reinterpret_cast<const std::uint64_t*>(s) == 0x6975716f7475612dull && s[8] == 't')
                    At<std::uint8_t>(self, 0xa1c) = 1;
            } else if (len == 18) {
                // -autoscreenshotfps <n>
                if (((*reinterpret_cast<const std::uint64_t*>(s) ^ 0x7263736f7475612dull) |
                     (*reinterpret_cast<const std::uint64_t*>(s + 8) ^ 0x66746f68736e6565ull)) == 0 &&
                    *reinterpret_cast<const std::uint16_t*>(s + 16) == 0x7370 &&
                    static_cast<std::uint64_t>(next) < count()) {
                    int fps = atoi(At<Str*>(self, 0x860)[next].p);
                    if (fps > 0) {
                        sub_1405c1c30(static_cast<float>(fps));
                        sub_140305160(GB_GP(const char, 0x140c8bee8), fps);
                    }
                }
            } else if (len == 11) {
                // -autoresize <ms>
                if (*reinterpret_cast<const std::uint64_t*>(s) == 0x7365726f7475612dull &&
                    *reinterpret_cast<const std::uint32_t*>(s + 7) == 0x657a6973u &&
                    static_cast<std::uint64_t>(next) < count()) {
                    int v = 1;
                    if (atoi(At<Str*>(self, 0x860)[next].p) > 0)
                        v = atoi(At<Str*>(self, 0x860)[next].p);
                    At<std::int32_t>(self, 0xa40) = v;
                }
            } else if (len == 19) {
                // -autoreloadsurfaces <ms>
                if (((*reinterpret_cast<const std::uint64_t*>(s) ^ 0x6c65726f7475612dull) |
                     (*reinterpret_cast<const std::uint64_t*>(s + 8) ^ 0x616672757364616full)) == 0 &&
                    *reinterpret_cast<const std::uint32_t*>(s + 15) == 0x73656361u &&
                    static_cast<std::uint64_t>(next) < count()) {
                    int v = 1;
                    if (atoi(At<Str*>(self, 0x860)[next].p) > 0)
                        v = atoi(At<Str*>(self, 0x860)[next].p);
                    At<std::int32_t>(self, 0xa50) = v;
                }
            }

            guard.release();
            StrFree(&parm);
            parms = At<Str*>(self, 0x860);
            i = next;
        } while (static_cast<std::uint64_t>(i) < static_cast<std::uint64_t>(At<Str*>(self, 0x868) - parms));
    }

    if (At<std::uint64_t>(self, 0xa00) != 0) {
        // m_gameTimer.SetLockedTimestepMS(16)
        At<std::int32_t>(self, 0x1d8) = 0;
        std::uint64_t s0[2], s1[2];
        memcpy(s0, self + 0x200, 16);
        At<std::uint64_t>(self, 0x1c8) = 0;
        At<std::uint64_t>(self, 0x1d0) = 0;
        memcpy(s1, self + 0x210, 16);
        At<std::uint64_t>(self, 0x240) = 0x1000000000ull;
        std::uint8_t* nodeEnd = At<std::uint8_t*>(self, 0x238) + 8;
        At<std::uint64_t>(self, 0x1dc) = 0;
        std::uint8_t** node = reinterpret_cast<std::uint8_t**>(s1[1] + 8);
        for (; reinterpret_cast<std::uint8_t*>(node) < nodeEnd; ++node)
            sub_140af1ff0(*node, 0x200);
        memcpy(self + 0x220, s0, 16);
        memcpy(self + 0x230, s1, 16);
        srand(31337);
        sub_140305160(GB_GP(const char, 0x140c8bf38));
    }
}

// ---------------------------------------------------------------------------
// 0x1405bf710: BaseApp::Init()
std::uint32_t BaseApp_Init(std::uint8_t* self)
{
    GameTimerReset(self);
    sub_1405bf1b0(self);

    // GetEntityRoot()->SetName("root")  (m_entityRoot name string at +0x8e0)
    {
        Str tmp;
        tmp.p = tmp.buf;
        memcpy(tmp.buf, "root", 5);
        tmp.n = 4;
        DisposeOnUnwind guard{&tmp};
        sub_140ad2440(self + 0x8e0, &tmp);
        guard.release();
        StrFree(&tmp);
    }

    if (At<std::uint8_t>(self, 0x1ba) != 0) {
        sub_140305160(GB_GP(const char, 0x140c8bf90));  // "Why are we initting more than once?"
        return 1;
    }
    At<std::uint8_t>(self, 0x1ba) = 1;

    sub_140305160(GB_GP(const char, 0x140c8bfba), GB_GP(const char, 0x140c8bfb4));  // "Proton SDK v%s", "1.0.0"
    const unsigned char* v = glGetString(0x1f02);
    sub_140305160(GB_GP(const char, 0x140c8bfd1), GB_GP(const char, 0x140c8bfc9), v);   // "Version"
    v = glGetString(0x1f00);
    sub_140305160(GB_GP(const char, 0x140c8bfd1), GB_GP(const char, 0x140c8bfdd), v);   // "Vendor"
    v = glGetString(0x1f01);
    sub_140305160(GB_GP(const char, 0x140c8bfd1), GB_GP(const char, 0x140c8bfe4), v);   // "Renderer"

    VSlot<void(void*)>(self, 0x70)(self);  // InitializeGLDefaults()
    sub_140305160(GB_GP(const char, 0x140c8bfed));  // "Initialized GL defaults"

    int depthbits;
    glGetIntegerv(0xd56, &depthbits);
    sub_140305160(GB_GP(const char, 0x140c8c005), depthbits);  // "GL depth buffer: %d bit"

    // GetAudioManager()->Init()
    sub_14030d300();
    std::uint8_t* am = sub_14030d300();
    auto init = VSlot<void(void*)>(am, 0x10);
    if (IsFn(reinterpret_cast<const void*>(init), GB_GP(const void, 0x14030c400))) {
        // AudioManagerSDL::Init inlined: open the device once
        if (At<std::uint32_t>(am, 0xb8) == 0) {
            std::uint64_t spec[4];
            spec[0] = 0x281200000ac44ull;  // freq 44100, AUDIO_F32, 2 channels
            spec[1] = 0x400;               // 1024 samples
            spec[2] = reinterpret_cast<std::uint64_t>(GB_G(void*, 0x140d049b0));  // callback
            spec[3] = reinterpret_cast<std::uint64_t>(am);                        // userdata
            std::uint32_t dev = SDL_OpenAudioDevice(nullptr, 0, spec, am + 0xc0, 0);
            At<std::uint32_t>(am, 0xb8) = dev;
            if (dev != 0) SDL_PauseAudioDevice(dev, 0);
        }
    } else {
        init(am);
    }
    sub_140305160(GB_GP(const char, 0x140c8c01d));  // "Initialized Audio"

    GameTimerReset(self);
    return 1;
}

// ---------------------------------------------------------------------------
// 0x1405bfad0: BaseApp::~BaseApp()
namespace {

inline void OSMessageDestroy(OSMessage* m) {
    StrFree(&m->s68);
    StrFree(&m->s48);
    StrFree(&m->s20);
}

inline void StrVecDestroyElements(std::uint8_t* self) {
    Str* b = At<Str*>(self, 0x860);
    Str* e = At<Str*>(self, 0x868);
    if (b != e) {
        for (Str* s = b; s != e; ++s) StrFree(s);
        At<Str*>(self, 0x868) = b;
    }
}

inline void ResetVtableAndRelease(std::uint8_t* self, std::int64_t off, std::uint8_t* vt) {
    void* p = At<void*>(self, off + 0x10);
    At<std::uint8_t*>(self, off) = vt + 0x10;
    if (p != nullptr) sub_140001a90(p);
}

}  // namespace

void BaseApp_Destructor(std::uint8_t* self)
{
    At<std::uint8_t*>(self, 0) = GB_G(std::uint8_t*, 0x140d07f80) + 0x10;
    sub_1405f07a0(self + 0x8b8);
    sub_1405d3fa0(self + 0x810);
    StrVecDestroyElements(self);  // m_commandLineParms.clear()
    StrFree(&At<Str>(self, 0x9f8));
    StrFree(&At<Str>(self, 0x9d0));
    {
        std::uint8_t* p = At<std::uint8_t*>(self, 0x9b8);  // m_touchTracker storage
        if (p != nullptr) sub_140af1ff0(p, At<std::uint8_t*>(self, 0x9c8) - p);
    }
    sub_1405f0550(self + 0x8b8);

    // ~vector<string> m_commandLineParms
    {
        Str* e = At<Str*>(self, 0x868);
        Str* b = At<Str*>(self, 0x860);
        if (e != b) {
            for (Str* s = b; s != e; ++s) StrFree(s);
            b = At<Str*>(self, 0x860);
        }
        if (b != nullptr)
            sub_140af1ff0(b, reinterpret_cast<std::uint8_t*>(At<Str*>(self, 0x870)) -
                                 reinterpret_cast<std::uint8_t*>(b));
    }

    // member at +0x810 (vtable reset, then its map<string,...> at +0x818)
    At<std::uint8_t*>(self, 0x810) = GB_G(std::uint8_t*, 0x140d07e90) + 0x10;
    sub_1405d3fa0(self + 0x810);
    for (std::uint8_t* x = At<std::uint8_t*>(self, 0x828); x != nullptr;) {
        std::uint8_t* y = x;
        sub_1405d3ca0(self + 0x818, At<void*>(x, 0x18));
        x = At<std::uint8_t*>(x, 0x10);
        Str* key = &At<Str>(y, 0x20);
        if (key->p != reinterpret_cast<char*>(y + 0x30)) sub_140af1ff0(key->p, key->cap + 1);
        sub_140af1ff0(y, 0x48);
    }

    // ~deque<OSMessage> m_OSMessages (+0x7b8)
    {
        OSMessageDeque* d = reinterpret_cast<OSMessageDeque*>(self + 0x7b8);
        OSMessage* startLast = d->start.last;
        OSMessage** finNode = d->finish.node;
        OSMessage* finCur = d->finish.cur;
        OSMessage* finFirst = d->finish.first;
        OSMessage** startNode = d->start.node;
        OSMessage* cur = d->start.cur;
        for (OSMessage** n = startNode + 1; n < finNode; ++n)
            for (OSMessage* m = *n; m != *n + 3; ++m) OSMessageDestroy(m);
        if (finNode != startNode) {
            for (; cur != startLast; ++cur) OSMessageDestroy(cur);
            for (; finFirst != finCur; ++finFirst) OSMessageDestroy(finFirst);
        } else {
            for (; finCur != cur; ++cur) OSMessageDestroy(cur);
        }
        if (d->map != nullptr) {
            OSMessage** end = d->finish.node + 1;
            for (OSMessage** n = d->start.node; n < end; ++n) sub_140af1ff0(*n, 0x198);
            sub_140af1ff0(d->map, d->map_size * 8);
        }
    }

    // three 0x1a8-byte members at +0x610, +0x468, +0x2c0 (reverse order)
    for (std::uint8_t* p = self + 0x610; p != self + 0x118;) {
        std::uint8_t* q = p;
        p -= 0x1a8;
        sub_1405c65d0(q);
    }

    At<std::uint8_t*>(self, 0x248) = GB_G(std::uint8_t*, 0x140d07f90) + 0x10;
    sub_14023a6f0(self + 0x270);
    std::uint8_t* vtB = GB_G(std::uint8_t*, 0x140d08c20);
    ResetVtableAndRelease(self, 0x250, vtB);

    // ~GameTimer (+0x1c0): deque<...> with 0x200-byte nodes
    At<std::uint8_t*>(self, 0x1c0) = GB_G(std::uint8_t*, 0x140d07fb0) + 0x10;
    if (At<void*>(self, 0x1f0) != nullptr) {
        std::uint8_t* end = At<std::uint8_t*>(self, 0x238) + 8;
        for (std::uint8_t** n = At<std::uint8_t**>(self, 0x218); reinterpret_cast<std::uint8_t*>(n) < end; ++n)
            sub_140af1ff0(*n, 0x200);
        sub_140af1ff0(At<void*>(self, 0x1f0), At<std::uint64_t>(self, 0x1f8) * 8);
    }

    // signal members, destroyed in reverse declaration order
    std::uint8_t* vtA = GB_G(std::uint8_t*, 0x140d08a80);
    ResetVtableAndRelease(self, 0x1a0, vtA);
    ResetVtableAndRelease(self, 0x188, vtA);
    ResetVtableAndRelease(self, 0x170, vtB);
    ResetVtableAndRelease(self, 0x158, vtB);
    ResetVtableAndRelease(self, 0x140, vtB);
    for (std::int64_t off = 0x128; off >= 0x08; off -= 0x18)
        ResetVtableAndRelease(self, off, vtA);
}

// 0x1405c0190: BaseApp deleting destructor
void BaseApp_DeletingDestructor(std::uint8_t* self)
{
    sub_1405bfad0(self);
    sub_140af1ff0(self, 0xa58);
}

// 0x1405c01c0: BaseApp::Kill() { g_isBaseAppInitted = false; delete this; }
void BaseApp_Kill(std::uint8_t* self)
{
    *GB_G(std::uint8_t*, 0x140d09940) = 0;
    auto del = VSlot<void(void*)>(self, 0x8);
    if (IsFn(reinterpret_cast<const void*>(del), GB_GP(const void, 0x140015c90))) {
        sub_140014ff0(self);              // App::~App
        sub_140af1ff0(self, 0x115f0);
        return;
    }
    if (IsFn(reinterpret_cast<const void*>(del), GB_GP(const void, 0x1405c0190))) {
        sub_1405bfad0(self);
        sub_140af1ff0(self, 0xa58);
        return;
    }
    del(self);
}

// 0x1405c0240: virtual that returns 0/false
std::uint32_t BaseApp_ReturnFalse(void*) { return 0; }

// 0x1405c0250: BaseApp::OnPreInitVideo() { SetPrimaryScreenSize(1024, 768); return true; }
std::uint32_t BaseApp_OnPreInitVideo(void*)
{
    *GB_G(std::int32_t*, 0x140d049f0) = 0x400;
    *GB_G(std::int32_t*, 0x140d04a00) = 0x300;
    return 1;
}

// 0x1405c0270: empty virtual (converted, not hooked: entry too small to patch)
void BaseApp_Empty_1405c0270(void*) {}

// 0x1405c0280: BaseApp::OnMemoryWarning()
void BaseApp_OnMemoryWarning(void*)
{
    sub_140305160(GB_GP(const char, 0x140c8c5a0));  // "Got memory warning"
}

// 0x1405c0290: atexit destructor of the global RenderBatcher behind refptr 0x140d09930
void RenderBatcher_GlobalDtor()
{
    std::uint8_t* o = GB_G(std::uint8_t*, 0x140d09930);
    std::uint8_t* map = At<std::uint8_t*>(o, 0x28);
    At<std::uint8_t*>(o, 0) = GB_G(std::uint8_t*, 0x140d07e40) + 0x10;
    if (map != nullptr) {
        std::uint8_t* end = At<std::uint8_t*>(o, 0x70) + 8;
        for (std::uint8_t** n = At<std::uint8_t**>(o, 0x50); reinterpret_cast<std::uint8_t*>(n) < end; ++n)
            sub_140af1ff0(*n, 0x200);
        sub_140af1ff0(At<void*>(o, 0x28), At<std::uint64_t>(o, 0x30) * 8);
    }
    std::uint8_t* v = At<std::uint8_t*>(o, 0x10);
    if (v != nullptr) sub_140af1ff0(v, At<std::uint8_t*>(o, 0x20) - v);
}

// 0x1405c0330: deleting destructor of a 0xb8-byte object with strings at
// +0x98, +0x70, +0x40, +0x08
void FourStrings_DeletingDtor(std::uint8_t* self)
{
    StrFree(&At<Str>(self, 0x98));
    StrFree(&At<Str>(self, 0x70));
    StrFree(&At<Str>(self, 0x40));
    StrFree(&At<Str>(self, 0x08));
    sub_140af1ff0(self, 0xb8);
}

// 0x1405c03d0: BaseApp::OnEnterBackground()
void BaseApp_OnEnterBackground(std::uint8_t* self)
{
    if (At<std::uint8_t>(self, 0x858) == 0) {  // m_bIsInBackground
        At<std::uint8_t>(self, 0x858) = 1;
        sub_14008d190(At<void*>(self, 0x88), nullptr);  // m_sig_pre_enterbackground(NULL)
        sub_14008d190(At<void*>(self, 0xa0), nullptr);  // m_sig_enterbackground(NULL)
    }
    std::uint8_t* am = sub_14030d300();
    auto suspend = VSlot<void(void*)>(am, 0xf0);
    if (IsFn(reinterpret_cast<const void*>(suspend), GB_GP(const void, 0x14030be80)) ||
        IsFn(reinterpret_cast<const void*>(suspend), GB_GP(const void, 0x1405b66f0)))
        return;
    suspend(am);
}

// 0x1405c0450 / 0x1405c0460: string setters
void StringSetter_40(std::uint8_t* self, const void* s) { sub_140ad2440(self + 0x40, s); }
void StringSetter_98(std::uint8_t* self, const void* s) { sub_140ad2440(self + 0x98, s); }

// 0x1405c0470: BaseApp::Update()
void BaseApp_Update(std::uint8_t* self)
{
    if (At<std::uint64_t>(self, 0xa00) != 0) {
        // m_autoScreenshotUpdateStampMS = GetSystemTimeAccurate()
        QueryPerformanceCounter(GB_GP(std::int64_t, 0x140df0810));
        std::int64_t ms = (GB_G(std::int64_t, 0x140df0810) - GB_G(std::int64_t, 0x140df0808)) * 1000 /
                          GB_G(std::int64_t, 0x140df0800);
        GB_G(std::int64_t, 0x140df0818) = ms;
        At<double>(self, 0xa30) = static_cast<double>(static_cast<std::uint32_t>(ms));
    }
    sub_1405d1960(self + 0x1c0);                 // m_gameTimer.Update()
    sub_1405d8400(GB_G(void*, 0x140d04a50));     // GetMessageManager()->Update()
    sub_14030d300();
    std::uint8_t* am = sub_14030d300();
    auto update = VSlot<void(void*)>(am, 0x58);
    if (!IsFn(reinterpret_cast<const void*>(update), GB_GP(const void, 0x140308e60)))
        update(am);
    sub_14008d190(At<void*>(self, 0x58), nullptr);  // m_sig_update(NULL)
}

// 0x1405c0540: atexit destructor of a static array of 8 Variants (0x48 bytes
// each, 0x140df0840..0x140df0a80): signal object at +0x40, string at +0x20.
void VariantArray_StaticDtor()
{
    std::uint8_t* rbx = GB_GP(std::uint8_t, 0x140df0a80);
    std::uint8_t* end = rbx - 0x240;
    std::uint8_t* sigVt = GB_G(std::uint8_t*, 0x140d08a90) + 0x10;
    do {
        std::uint8_t* obj = At<std::uint8_t*>(rbx, -8);
        rbx -= 0x48;
        if (obj != nullptr) {
            auto del = VSlot<void(void*)>(obj, 0x8);
            if (IsFn(reinterpret_cast<const void*>(del), GB_GP(const void, 0x14010ba20))) {
                // inlined deleting destructor: release shared count at +0x10
                std::uint8_t* cnt = At<std::uint8_t*>(obj, 0x10);
                At<std::uint8_t*>(obj, 0) = sigVt;
                if (cnt != nullptr &&
                    __atomic_sub_fetch(&At<std::int32_t>(cnt, 0x8), 1, __ATOMIC_ACQ_REL) == 0) {
                    VSlot<void(void*)>(cnt, 0x10)(cnt);  // dispose()
                    if (__atomic_sub_fetch(&At<std::int32_t>(cnt, 0xc), 1, __ATOMIC_ACQ_REL) == 0) {
                        auto destroy = VSlot<void(void*)>(cnt, 0x18);
                        if (IsFn(reinterpret_cast<const void*>(destroy), GB_GP(const void, 0x1400014a0)))
                            VSlot<void(void*)>(cnt, 0x8)(cnt);
                        else
                            destroy(cnt);
                    }
                }
                sub_140af1ff0(obj, 0x18);
            } else {
                del(obj);
            }
        }
        Str* s = &At<Str>(rbx, 0x20);
        if (s->p != reinterpret_cast<char*>(rbx + 0x30)) sub_140af1ff0(s->p, s->cap + 1);
    } while (rbx != end);
}

// 0x1405c0640: AudioManager helper: is the handle stored at +0x30 playing?
// Devirtualised slot 0x90 (IsPlaying(handle)); AudioManagerSDL version
// inlined (SDL device id at +0xb8, playing list 0x28-byte entries at +0xf0).
std::uint64_t AudioManager_IsHandle30Playing(std::uint8_t* self)
{
    std::uint64_t h = At<std::uint64_t>(self, 0x30);
    if (h == 0) return 0;
    auto isPlaying = VSlot<std::uint64_t(void*, std::uint64_t)>(self, 0x90);
    if (IsFn(reinterpret_cast<const void*>(isPlaying), GB_GP(const void, 0x14030c570))) {
        if (At<std::uint32_t>(self, 0xb8) == 0) return 0;
        SDL_LockAudioDevice(At<std::uint32_t>(self, 0xb8));
        std::uint8_t* end = At<std::uint8_t*>(self, 0xf8);
        std::uint8_t* it = At<std::uint8_t*>(self, 0xf0);
        for (; it != end; it += 0x28)
            if (h == At<std::uint64_t>(it, 0)) break;
        bool found = it != end;
        SDL_UnlockAudioDevice(At<std::uint32_t>(self, 0xb8));
        return found ? 1 : 0;
    }
    if (IsFn(reinterpret_cast<const void*>(isPlaying), GB_GP(const void, 0x1400014b0))) return 0;
    return isPlaying(self, h);
}

// 0x1405c0760: BaseApp::OnEnterForeground()
void BaseApp_OnEnterForeground(std::uint8_t* self)
{
    std::uint8_t* am = sub_14030d300();
    auto resume = VSlot<void(void*)>(am, 0xf8);
    if (IsFn(reinterpret_cast<const void*>(resume), GB_GP(const void, 0x14030c4a0))) {
        std::uint32_t dev = At<std::uint32_t>(am, 0xb8);
        if (dev != 0) SDL_PauseAudioDevice(dev, 0);
    } else if (!IsFn(reinterpret_cast<const void*>(resume), GB_GP(const void, 0x1405b6700))) {
        resume(am);
    }
    if (At<std::uint8_t>(self, 0x858) != 0) {
        void* sig = At<void*>(self, 0xb8);
        At<std::uint8_t>(self, 0x858) = 0;
        sub_14008d190(sig, nullptr);  // m_sig_enterforeground(NULL)
    }
}

// 0x1405c07f0: return std::string("unknown")
Str* ReturnUnknownString(Str* result)
{
    memcpy(result->buf, "unknown", 8);
    result->p = result->buf;
    result->n = 7;
    return result;
}

// 0x1405c0820: stop the handle at +0x30 (virtual slot 0x30) and clear the
// string at +0x08
void StopHandle30AndClear(std::uint8_t* self)
{
    std::uint64_t h = At<std::uint64_t>(self, 0x30);
    if (h == 0) return;
    auto stop = VSlot<void(void*, std::uint64_t)>(self, 0x30);
    if (!IsFn(reinterpret_cast<const void*>(stop), GB_GP(const void, 0x1404b42f0)))
        stop(self, h);
    At<std::uint64_t>(self, 0x30) = 0;
    sub_140acf670(self + 0x8, 0, At<std::uint64_t>(self, 0x10), GB_GP(const char, 0x140c8c5b3), 0);
}

// 0x1405c0880: if (GetBaseApp()->GetManualRotationMode()) rtRotatef(orientation angle, 0, 0, 1)
void ApplyManualRotation()
{
    std::uint8_t* app = sub_140008d50();
    if (At<std::uint8_t>(app, 0x808) == 0) return;
    float angle = 0.0f;
    std::uint32_t o = *GB_G(std::uint32_t*, 0x140d09960) - 2;
    if (o <= 2) angle = GB_G(float*, 0x140d04440)[o];
    if (*GB_G(std::uint8_t*, 0x140d098c0) != 0) {
        sub_1405e18c0(angle);
        return;
    }
    glRotatef(angle, 0.0f, 0.0f, 1.0f);
}

// ---------------------------------------------------------------------------
// 0x1405c0910: GenerateSetPerspectiveFOV(C_APP_FOV, aspect, 0.1, 500) with the
// constants folded; rt* matrix wrappers inlined (GLES-emulation flag byte
// behind refptr 0x140d098c0, cached matrix stacks behind refptr 0x140d04970:
// per mode 0x804 bytes = 32 matrices + depth int at +0x804, mode at +0x100c).
namespace {

inline std::uint8_t* GlState() { return GB_G(std::uint8_t*, 0x140d04970); }

inline void PopCachedMatrix(std::uint8_t* st, std::int32_t mode)
{
    std::int32_t& depth = At<std::int32_t>(st, static_cast<std::int64_t>(mode) * 0x804 + 0x804);
    if (depth > 0) depth = depth - 1;
}

}  // namespace

void GenerateSetPerspectiveFOV(float aspect)
{
    std::uint8_t* gles = GB_G(std::uint8_t*, 0x140d098c0);
    if (*GB_G(std::uint8_t*, 0x140d09950) == 0) {
        sub_1405e3160();
        gles = GB_G(std::uint8_t*, 0x140d098c0);
        if (*gles != 0) {
            std::uint8_t* st = GlState();
            PopCachedMatrix(st, 1);
            At<std::int32_t>(st, 0x100c) = 0;
            PopCachedMatrix(st, 0);
        } else {
            glMatrixMode(0x1701);
            if (*gles != 0) {
                std::uint8_t* st = GlState();
                PopCachedMatrix(st, At<std::int32_t>(st, 0x100c));
                At<std::int32_t>(st, 0x100c) = 0;
                PopCachedMatrix(st, 0);
            } else {
                glPopMatrix();
                if (*gles != 0) {
                    std::uint8_t* st = GlState();
                    At<std::int32_t>(st, 0x100c) = 0;
                    PopCachedMatrix(st, 0);
                } else {
                    glMatrixMode(0x1700);
                    if (*gles != 0) {
                        std::uint8_t* st = GlState();
                        PopCachedMatrix(st, At<std::int32_t>(st, 0x100c));
                    } else {
                        glPopMatrix();
                    }
                }
            }
        }
        glDepthMask(1);
        glEnable(0xb71);
        glCullFace(0x405);
        if (*gles != 0)
            sub_1405e1850();
        else
            glLoadIdentity();
        *GB_G(std::uint8_t*, 0x140d09950) = 1;
    } else {
        gles = GB_G(std::uint8_t*, 0x140d098c0);
    }

    // rtMatrixMode(GL_PROJECTION); rtLoadIdentity();
    if (*gles != 0) {
        At<std::int32_t>(GlState(), 0x100c) = 1;
        sub_1405e1850();
    } else {
        glMatrixMode(0x1701);
        if (*gles != 0)
            sub_1405e1850();
        else
            glLoadIdentity();
    }

    alignas(16) float m[16] = {};
    m[0] = 1.0f;
    m[5] = 1.0f;
    m[10] = 1.0f;
    m[15] = 1.0f;
    std::uint8_t* app = sub_140008d50();
    if (At<std::uint8_t>(app, 0x808) != 0) {
        float rad = 0.0f;
        std::uint32_t o = *GB_G(std::uint32_t*, 0x140d09960) - 2;
        if (o <= 2) rad = (3.1415927f * GB_G(float*, 0x140d04440)[o]) / 180.0f;
        float tmp = rad;
        alignas(16) float rot[16];
        sub_1406163e0(rot, &tmp);
        memcpy(m, rot, sizeof(m));
    }

    const float v6 = aspect * std::bit_cast<float>(0xbd29a971u);  // * -0.041421358f
    const float d = (-v6) - v6;
    alignas(16) std::uint32_t proj[16] = {};
    proj[10] = 0xbf800d1cu;
    proj[11] = 0xbf800000u;  // -1.0f
    proj[5] = 0x401a8279u;
    proj[14] = 0xbe4cd74au;
    proj[0] = std::bit_cast<std::uint32_t>(0.2f / d);
    proj[8] = std::bit_cast<std::uint32_t>((v6 - v6) / d);
    sub_1406162c0(m, proj);  // m *= proj

    app = sub_140008d50();
    memcpy(app + 0x878, m, sizeof(m));  // BaseApp projection matrix copy

    // rtLoadMatrixf(m); rtMatrixMode(GL_MODELVIEW);
    if (*gles != 0) {
        std::uint8_t* st = GlState();
        std::int64_t base = static_cast<std::int64_t>(At<std::int32_t>(st, 0x100c)) * 0x804;
        std::int64_t depth = static_cast<std::int64_t>(At<std::int32_t>(st, base + 0x804));
        memcpy(st + base + depth * 64 + 4, m, sizeof(m));
        At<std::int32_t>(st, 0x100c) = 0;
        return;
    }
    glLoadMatrixf(m);
    if (*gles != 0) {
        At<std::int32_t>(GlState(), 0x100c) = 0;
        return;
    }
    glMatrixMode(0x1700);
}

// 0x1405c0d20: BaseApp::OnScreenSizeChange()
void BaseApp_OnScreenSizeChange(std::uint8_t* self)
{
    float a = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0)) /
              static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    sub_1405c0910(a);
    sub_140089660(At<void*>(self, 0x148));  // m_sig_onScreenSizeChanged()
}

// 0x1405c0d60: LogError(const char* traceStr, ...)
void LogError(const char* traceStr, ...)
{
    char buffer[4096];
    va_list argsVA;
    va_start(argsVA, traceStr);
    memset(buffer, 0, 0x1000);
    unsigned long long* opts = static_cast<unsigned long long*>(sub_1409e10c0());
    __stdio_common_vsnprintf_s(*opts, buffer, 0x1000, 0x1000, traceStr, nullptr, argsVA);
    sub_140305160(GB_GP(const char, 0x140c8c5b4), buffer);  // "ERROR: %s"
    At<std::uint8_t>(sub_140008d50(), 0x1b8) = 1;           // SetConsoleVisible(true)
}

// 0x1405c0e10: BaseApp::GetTouch(int index) (TouchTrackInfo is 0x28 bytes)
std::uint8_t* BaseApp_GetTouch(std::uint8_t* self, std::int32_t index)
{
    std::uint8_t* b = At<std::uint8_t*>(self, 0x9b8);
    if (index > 11) return b + 0x1b8;
    return b + static_cast<std::int64_t>(index) * 40;
}

// 0x1405c0e40: CL_Vec2f GetAlignmentOffset(const CL_Vec2f& vSize, eAlignment alignment)
float* GetAlignmentOffset(float* result, const float* v, std::uint32_t alignment)
{
    switch (alignment) {
    case 1:
        result[0] = v[0] * 0.5f;
        result[1] = v[1] * 0.5f;
        break;
    case 2:
        result[0] = 0.5f * v[0];
        result[1] = v[1];
        break;
    case 3:
        result[1] = 0.0f;
        result[0] = v[0];
        break;
    case 4:
        result[0] = 0.0f;
        result[1] = v[1];
        break;
    case 5:
        result[1] = 0.0f;
        result[0] = 0.5f * v[0];
        break;
    case 6:
        result[0] = 0.0f;
        result[1] = 0.5f * v[1];
        break;
    case 7:
        *reinterpret_cast<std::uint64_t*>(result) = *reinterpret_cast<const std::uint64_t*>(v);
        break;
    case 8: {
        float y = 0.5f * v[1];
        result[0] = v[0];
        result[1] = y;
        break;
    }
    default:
        *reinterpret_cast<std::uint64_t*>(result) = 0;
        break;
    }
    return result;
}

// 0x1405c0f30: void TurnAngleToward_Degrees(float* angle, float target, float amount)
void TurnAngleToward_Degrees(float* angle, float target, float amount)
{
    float cur = *angle;
    float diff = __builtin_fabsf(target - cur);
    float step = (diff < amount) ? diff : amount;
    if (180.0f > diff) {
        if (target > cur)
            *angle = cur + step;
        else
            *angle = cur - step;
        return;
    }
    if (cur > target) {
        float a = cur + step;
        while (a >= 360.0f) a = a - 360.0f;
        *angle = a;
    } else {
        float a = cur - step;
        if (0.0f > a) a = a + 360.0f;
        *angle = a;
    }
}

// 0x1405c0fd0: unsigned int CRandom::Random(unsigned int n)  (MT19937)
// layout: CRandom +0x0 seed, +0x4 mt[624], +0x9c4 int mti
std::uint32_t CRandom_Random(std::uint8_t* self, std::uint32_t n)
{
    std::uint32_t* mt = reinterpret_cast<std::uint32_t*>(self + 4);
    std::int32_t& mti = At<std::int32_t>(self, 0x9c4);
    const std::uint32_t* mag01 = GB_GP(const std::uint32_t, 0x140c8cbc0);
    std::uint32_t y;
    if (mti > 623) {
        if (mti == 625) {
            mt[0] = 4357;
            std::uint32_t s = 4357;
            for (int i = 1; i < 624; ++i) {
                s *= 69069u;
                mt[i] = s;
            }
            At<std::uint32_t>(self, 0) = 4357;
        }
        int kk;
        for (kk = 0; kk < 227; ++kk) {
            y = (mt[kk] & 0x80000000u) | (mt[kk + 1] & 0x7fffffffu);
            mt[kk] = mt[kk + 397] ^ (y >> 1) ^ mag01[y & 1];
        }
        for (; kk < 623; ++kk) {
            y = (mt[kk] & 0x80000000u) | (mt[kk + 1] & 0x7fffffffu);
            mt[kk] = mt[kk - 227] ^ (y >> 1) ^ mag01[y & 1];
        }
        y = (mt[623] & 0x80000000u) | (mt[0] & 0x7fffffffu);
        mt[623] = mt[396] ^ (y >> 1) ^ mag01[y & 1];
        y = mt[0];
        mti = 1;
    } else {
        y = mt[mti];
        mti = mti + 1;
    }
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680u;
    y ^= (y << 15) & 0xefc60000u;
    y ^= y >> 18;
    return y % n;
}

// ---------------------------------------------------------------------------
// 0x1405c1300: vector<string> StringTokenize(const string& str, const string& delimiter)
StrVec* StringTokenize(StrVec* result, const Str* str, const Str* delim)
{
    result->begin = nullptr;
    result->end = nullptr;
    result->cap_end = nullptr;
    if (str->n == 0) return result;

    struct VecOnUnwind {
        StrVec* v;
        ~VecOnUnwind() { if (v) sub_1400776c0(v); }
    } vguard{result};

    std::uint64_t dn = delim->n;
    std::uint64_t pos = 0;
    for (;;) {
        std::uint64_t found = sub_140a3ac60(str, delim->p, pos, dn);
        std::uint64_t size = str->n;
        std::uint64_t cnt = found - pos;
        if (found == kNpos) cnt = kNpos;
        if (size < pos)
            sub_140b99ad0(GB_GP(const char, 0x140c8c600), GB_GP(const char, 0x140c8c5e4), pos, size);
        std::uint64_t n = size - pos;
        const char* src = str->p + pos;
        if (n > cnt) n = cnt;

        Str t;
        t.p = t.buf;
        std::uint64_t len = n;
        DisposeOnUnwind tguard{&t};
        if (n > 15) {
            t.p = sub_140ad2550(&t, &len, 0);
            t.cap = len;
            memcpy(t.p, src, n);
        } else if (n == 1) {
            t.buf[0] = *src;
        } else if (n != 0) {
            memcpy(t.buf, src, n);
        }
        t.p[len] = 0;
        t.n = len;
        sub_14015d8b0(result, &t);
        tguard.release();
        StrFree(&t);

        dn = delim->n;
        std::uint64_t np;
        bool ovf = __builtin_add_overflow(found, dn, &np);
        if (found == kNpos) break;
        pos = ovf ? kNpos : np;
    }
    vguard.v = nullptr;
    return result;
}

// 0x1405c14c0: string FilterToValidAscii(const string& input, bool bStrict)
Str* FilterToValidAscii(Str* result, const Str* input, bool bStrict)
{
    result->buf[0] = 0;
    result->n = 0;
    result->p = result->buf;
    std::uint64_t len = input->n;
    if (len == 0) return result;

    DisposeOnUnwind guard{result};
    std::uint32_t i = 0;
    for (;;) {
        std::uint8_t c = static_cast<std::uint8_t>(input->p[i]);
        if (c & 0x80) {
            // utf8 sequence_length: skip the rest of a multibyte sequence
            if ((c >> 5) == 6) {
                i += 2;
                if (i >= len) break;
                continue;
            }
            if ((c >> 4) == 0xe)
                i = i + 3 - 1;
            else if ((c >> 3) == 0x1e)
                i = i + 4 - 1;
        } else {
            bool ok;
            if (bStrict) {
                if (static_cast<std::int8_t>(c) > 90)
                    ok = static_cast<std::uint8_t>(c - 97) <= 25;
                else if (static_cast<std::int8_t>(c) <= 44)
                    ok = false;
                else
                    ok = ((0x3ffffff01ffbull >> (c - 45)) & 1) != 0;
            } else {
                ok = static_cast<std::uint8_t>(c - 32) <= 0x5e;
            }
            if (ok) {
                StrPushBack(result, static_cast<char>(c));
                len = input->n;
            }
        }
        i = i + 1;
        if (i >= len) break;
    }
    guard.release();
    return result;
}

// 0x1405c1780: string FilterToNumbers(const string& input, bool bAllowNegative)
Str* FilterToNumbers(Str* result, const Str* input, bool bAllowNegative)
{
    result->buf[0] = 0;
    result->p = result->buf;
    result->n = 0;
    std::uint64_t len = input->n;
    if (len == 0) return result;

    DisposeOnUnwind guard{result};
    std::uint32_t i = 0;
    for (;;) {
        std::int8_t c = static_cast<std::int8_t>(input->p[i]);
        std::uint8_t u = static_cast<std::uint8_t>(c);
        if (c < 0) {
            if ((u >> 5) == 6) {
                i += 2;
                if (i >= len) break;
                continue;
            }
            if ((u >> 4) == 0xe)
                i = i + 3 - 1;
            else if ((u >> 3) == 0x1e)
                i = i + 4 - 1;
        } else if (c <= 47) {
            if (c == 45 && i == 0 && bAllowNegative) {
                StrPushBack(result, c);
                len = input->n;
            }
        } else if (c <= 57) {
            StrPushBack(result, c);
            len = input->n;
        }
        i = i + 1;
        if (i >= len) break;
    }
    guard.release();
    return result;
}

// ---------------------------------------------------------------------------
// 0x1405c18f0: std::deque<OSMessage>::_M_push_back_aux(const OSMessage&)
namespace {

inline void CopyNodePtrs(OSMessage** dst, OSMessage** src, std::int64_t bytes)
{
    if (bytes > 8)
        memmove(dst, src, static_cast<std::size_t>(bytes));
    else if (bytes == 8)
        *dst = *src;
}

}  // namespace

void OSMessageDeque_PushBackAux(OSMessageDeque* d, const OSMessage* m)
{
    OSMessage** finNode = d->finish.node;
    OSMessage** startNode = d->start.node;
    std::int64_t nodeBytes = reinterpret_cast<std::uint8_t*>(finNode) - reinterpret_cast<std::uint8_t*>(startNode);
    std::int64_t nodes = nodeBytes >> 3;
    std::int64_t size = (d->finish.cur - d->finish.first) + 3 * (nodes - (finNode != nullptr ? 1 : 0)) +
                        (d->start.last - d->start.cur);
    if (size == 0xf0f0f0f0f0f0f0ll)
        sub_140b99a30(GB_GP(const char, 0x140c8c638));  // "cannot create std::deque larger than max_size()"

    // _M_reserve_map_at_back(1)
    std::uint64_t mapSize = d->map_size;
    OSMessage** map = d->map;
    if (mapSize - static_cast<std::uint64_t>(finNode - map) <= 1) {
        // _M_reallocate_map(1, false)
        std::uint64_t newNumNodes = static_cast<std::uint64_t>(nodes) + 2;
        std::int64_t copyBytes = reinterpret_cast<std::uint8_t*>(finNode + 1) - reinterpret_cast<std::uint8_t*>(startNode);
        OSMessage** newStart;
        if (2 * newNumNodes < mapSize) {
            newStart = map + ((mapSize - newNumNodes) >> 1);
            CopyNodePtrs(newStart, startNode, copyBytes);  // copy / copy_backward, same bytes
        } else {
            std::uint64_t newMapSize = mapSize + (mapSize != 0 ? mapSize : 1) + 2;
            OSMessage** newMap = static_cast<OSMessage**>(sub_140af2030(newMapSize * 8));
            newStart = newMap + ((newMapSize - 2 - static_cast<std::uint64_t>(nodes)) >> 1);
            CopyNodePtrs(newStart, startNode, copyBytes);
            sub_140af1ff0(map, mapSize * 8);
            d->map = newMap;
            d->map_size = newMapSize;
        }
        OSMessage* first = *newStart;
        d->start.first = first;
        OSMessage** newFin = reinterpret_cast<OSMessage**>(reinterpret_cast<std::uint8_t*>(newStart) + nodeBytes);
        d->start.last = first + 3;
        OSMessage* ffirst = *newFin;
        d->start.node = newStart;
        d->finish.first = ffirst;
        d->finish.node = newFin;
        d->finish.last = ffirst + 3;
        finNode = newFin;
    }

    OSMessage* node = static_cast<OSMessage*>(sub_140af2030(0x198));
    finNode[1] = node;
    try {
        OSMessageCopy(d->finish.cur, m);
    } catch (...) {
        sub_140af1ff0(d->finish.node[1], 0x198);
        throw;
    }
    OSMessage** nn = d->finish.node + 1;
    OSMessage* f = *nn;
    d->finish.node = nn;
    d->finish.first = f;
    d->finish.last = f + 3;
    d->finish.cur = f;
}

// 0x1405c1c30: BaseApp::SetFPSLimit(float fps)  (this unused, fps in xmm0)
void BaseApp_SetFPSLimit(float fps)
{
    if (!(fps >= 0.0f)) return;
    OSMessage o;
    o.s20.buf[0] = 0;
    o.s20.p = o.s20.buf;
    o.s20.n = 0;
    o.s48.p = o.s48.buf;
    o.s48.buf[0] = 0;
    o.s48.n = 0;
    o.s68.p = o.s68.buf;
    o.s68.buf[0] = 0;
    o.s68.n = 0;
    o.type = 4;  // MESSAGE_SET_FPS_LIMIT
    o.x = fps;
    OSMessageOnUnwind g{&o};
    PushOSMessage(&o);
    g.m = nullptr;
    OSMessageDestroyStrings(&o);
}

// 0x1405c1e60: BaseApp::SetVideoMode(int width, int height, bool bFullScreen)
void BaseApp_SetVideoMode(int width, int height, bool bFullScreen)
{
    OSMessage o;
    o.s20.buf[0] = 0;
    o.s20.p = o.s20.buf;
    o.s48.p = o.s48.buf;
    o.s48.buf[0] = 0;
    o.s20.n = 0;
    o.s48.n = 0;
    o.s68.p = o.s68.buf;
    o.s68.buf[0] = 0;
    o.s68.n = 0;
    o.type = 7;  // MESSAGE_SET_VIDEO_MODE
    o.b44 = bFullScreen;
    o.f18 = 0.0f;
    o.x = static_cast<float>(width);
    o.y = static_cast<float>(height);
    OSMessageOnUnwind g{&o};
    PushOSMessage(&o);
    g.m = nullptr;
    OSMessageDestroyStrings(&o);
}

// 0x1405c2060: remember the primary screen size, then switch to a
// fullscreen video mode of the desktop size.
void BaseApp_ToggleFullscreenDesktop()
{
    GB_G(std::int32_t, 0x140df082c) = *GB_G(std::int32_t*, 0x140d049f0);
    GB_G(std::int32_t, 0x140df0828) = *GB_G(std::int32_t*, 0x140d04a00);
    sub_140008d50();
    int h = GetSystemMetrics(1);  // SM_CYSCREEN
    int w = GetSystemMetrics(0);  // SM_CXSCREEN
    sub_1405c1e60(w, h, true);
}

// 0x1405c20c0: bool FileExists(const string& fName)
// FileManager (global behind refptr 0x140d04a20): list<FileSystem*> at +0x8,
// searched in reverse; FileSystem::FileExists(string) is vtable slot 0x20.
std::uint32_t FileExists(const Str* name)
{
    Str f;
    f.p = f.buf;
    sub_1400883a0(&f, name->p, name->n);
    DisposeOnUnwind fguard{&f};

    std::uint8_t* fm = GB_G(std::uint8_t*, 0x140d04a20);
    std::uint8_t* it = fm + 8;  // list sentinel
    std::uint32_t r;
    if (At<std::uint8_t*>(fm, 8) != it) {
        do {
            std::uint8_t* fs = At<std::uint8_t*>(At<std::uint8_t*>(it, 8), 0x10);
            auto exists = VSlot<std::uint32_t(void*, void*)>(fs, 0x20);
            Str t;
            StrCopyInline(&t, &f);
            DisposeOnUnwind tguard{&t};
            r = exists(fs, &t);
            tguard.release();
            StrFree(&t);
            if (static_cast<std::uint8_t>(r) != 0) goto done;
            it = At<std::uint8_t*>(it, 8);
        } while (it != At<std::uint8_t*>(fm, 8));
    }
    {
        void* fp = fopen(f.p, GB_GP(const char, 0x140c8c668));  // "rb"
        if (fp != nullptr) {
            fclose(fp);
            r = 1;
        } else {
            r = 0;
        }
    }
done:
    fguard.release();
    StrFree(&f);
    return r;
}

// 0x1405c2260 / 0x1405c2480: if the object has a file name (+0x188), the
// marker +0xd8 == 2000000000 and nothing loaded at +0x110, load the file
// with FileManager::Get and hand the data at the computed offset to
// 0x1405d4c60(this+0xc0, ..., 0).
namespace {

inline void LoadFromFileHelper(std::uint8_t* self)
{
    std::uint64_t len = At<std::uint64_t>(self, 0x190);
    if (len == 0) return;
    if (At<std::int32_t>(self, 0xd8) != 2000000000) return;
    if (At<std::uint64_t>(self, 0x110) != 0) return;

    std::uint8_t* data = nullptr;
    struct DataOnUnwind {
        std::uint8_t** p;
        ~DataOnUnwind() { if (p) sub_140b80cc0(*p); }
    } dguard{&data};

    Str s;
    s.p = s.buf;
    sub_1400883a0(&s, At<char*>(self, 0x188), len);
    {
        DisposeOnUnwind sguard{&s};
        if (data != nullptr) sub_140af1fd0(data);
        data = nullptr;
        std::int32_t size = 0;
        Str s2;
        s2.p = s2.buf;
        sub_1400883a0(&s2, s.p, s.n);
        DisposeOnUnwind s2guard{&s2};
        std::uint8_t* r = sub_1405cee10(GB_G(void*, 0x140d04a20), &s2, &size, 1, 1);
        data = r;
        s2guard.release();
        StrFree(&s2);
        sguard.release();
        StrFree(&s);
    }
    if (data == nullptr) return;

    std::int32_t d12 = *reinterpret_cast<std::int16_t*>(data + 0x12);
    std::int32_t d14 = *reinterpret_cast<std::int16_t*>(data + 0x14);
    std::int64_t off = static_cast<std::int64_t>(d14 - d12) * 32 +
                       static_cast<std::int64_t>(*reinterpret_cast<std::int16_t*>(data + 0x1a)) * 6 + 0x98 +
                       static_cast<std::int64_t>(
                           static_cast<std::int32_t>(*reinterpret_cast<std::int16_t*>(self + 0x20)) << 3);
    sub_1405d4c60(self + 0xc0, data + off, 0);
    dguard.p = nullptr;
    if (data != nullptr) sub_140af1fd0(data);
}

}  // namespace

void LoadFromFileHelper_1405c2260(std::uint8_t* self) { LoadFromFileHelper(self); }
void LoadFromFileHelper_1405c2480(std::uint8_t* self) { LoadFromFileHelper(self); }

// 0x1405c26a0: string SeparateStringSTL(const char* input, int index, char delimiter)
Str* SeparateStringSTL(Str* result, const char* input, std::int32_t index, char delimiter)
{
    char buf[4048];
    std::uint8_t ch = static_cast<std::uint8_t>(input[0]);
    std::int32_t c = 0;
    std::uint32_t j = 0;
    bool found = false;
    if (ch != 0) {
        std::uint64_t len = strlen(input);
        std::uint64_t pos = 0;
        std::uint64_t prev = 0;  // rcx: position of the current character
        for (;;) {
            if (static_cast<std::uint8_t>(delimiter) != ch) {
                buf[j] = static_cast<char>(ch);
                j = j + 1;
                prev = static_cast<std::uint32_t>(pos + 1);
                ch = static_cast<std::uint8_t>(input[prev]);
                pos = prev;
                if (ch == 0) break;
            } else {
                if (index == c) {
                    found = true;
                    break;
                }
                c = c + 1;
                bool lt = prev < len;
                prev = static_cast<std::uint32_t>(pos + 1);
                ch = static_cast<std::uint8_t>(input[prev]);
                if (lt) j = 0;
                pos = prev;
                if (ch == 0) break;
            }
        }
    }
    buf[j] = 0;
    char* local = result->buf;
    if (!found && index > c) {
        result->p = local;
        result->buf[0] = 0;
        result->n = 0;
        return result;
    }
    result->p = local;
    std::uint64_t n = strlen(buf);
    std::uint64_t cap = n;
    if (n > 15) {
        local = sub_140ad2550(result, &cap, 0);
        result->p = local;
        result->cap = cap;
        memcpy(local, buf, n);
        n = cap;
        local = result->p;
    } else if (n == 1) {
        result->buf[0] = buf[0];
    } else if (n != 0) {
        memcpy(local, buf, n);
        n = cap;
        local = result->p;
    }
    local[n] = 0;
    result->n = n;
    return result;
}

// 0x1405c2820: audio file-name filter.  When the AudioManager flag at +0x90 is
// set, every "mp3" in the name is replaced by "ogg"; otherwise a plain copy.
Str* AudioManager_FilterFileName(Str* result, const Str* in)
{
    sub_14030d300();
    std::uint8_t* am = sub_14030d300();
    std::uint64_t n = in->n;
    if (At<std::uint8_t>(am, 0x90) == 0) {
        result->p = result->buf;
        sub_1400883a0(result, in->p, n);
        return result;
    }

    Str s;
    s.p = s.buf;
    sub_1400883a0(&s, in->p, n);
    DisposeOnUnwind sguard{&s};
    Str to;  // "ogg"
    to.p = to.buf;
    to.buf[0] = 'o';
    to.buf[1] = 'g';
    to.buf[2] = 'g';
    to.buf[3] = 0;
    to.n = 3;
    DisposeOnUnwind toguard{&to};
    Str from;  // "mp3"
    from.p = from.buf;
    from.buf[0] = 'm';
    from.buf[1] = 'p';
    from.buf[2] = '3';
    from.buf[3] = 0;
    from.n = 3;
    DisposeOnUnwind fromguard{&from};

    const char* fp = from.buf;
    std::uint64_t fn = 3;
    std::uint64_t pos = 0;
    for (;;) {
        std::uint64_t f = sub_140a3ac60(&s, fp, pos, fn);
        if (f == kNpos) break;
        std::uint64_t size = s.n;
        std::uint64_t cnt = size - f;
        if (cnt > 3) cnt = 3;
        if (size < f)
            sub_140b99ad0(GB_GP(const char, 0x140c8c600), GB_GP(const char, 0x140c8c66b), f, size);
        sub_140acf670(&s, f, cnt, to.p, to.n);
        fn = from.n;
        fp = from.p;
        pos = f + 3;
    }
    fromguard.release();
    StrFree(&from);
    toguard.release();
    StrFree(&to);

    // return std::move(s)
    sguard.release();
    std::uint64_t len = s.n;
    result->p = result->buf;
    if (s.p == s.buf) {
        memcpy(result->buf, s.buf, len + 1);
    } else {
        result->p = s.p;
        result->cap = s.cap;
    }
    result->n = len;
    return result;
}

}  // namespace proton

GB_HOOK(0x1405bf1b0, proton::BaseApp_CheckAutoScreenshotParms)
GB_HOOK(0x1405bf710, proton::BaseApp_Init)
GB_HOOK(0x1405bfad0, proton::BaseApp_Destructor)
GB_HOOK(0x1405c0190, proton::BaseApp_DeletingDestructor)
GB_HOOK(0x1405c01c0, proton::BaseApp_Kill)
GB_HOOK(0x1405c0240, proton::BaseApp_ReturnFalse)
GB_HOOK(0x1405c0250, proton::BaseApp_OnPreInitVideo)
// 0x1405c0270 not hooked: single `ret` entry, only 2 bytes before the next function.
GB_HOOK(0x1405c0280, proton::BaseApp_OnMemoryWarning)
GB_HOOK(0x1405c0290, proton::RenderBatcher_GlobalDtor)
GB_HOOK(0x1405c0330, proton::FourStrings_DeletingDtor)
GB_HOOK(0x1405c03d0, proton::BaseApp_OnEnterBackground)
GB_HOOK(0x1405c0450, proton::StringSetter_40)
GB_HOOK(0x1405c0460, proton::StringSetter_98)
GB_HOOK(0x1405c0470, proton::BaseApp_Update)
GB_HOOK(0x1405c0540, proton::VariantArray_StaticDtor)
GB_HOOK(0x1405c0640, proton::AudioManager_IsHandle30Playing)
GB_HOOK(0x1405c0760, proton::BaseApp_OnEnterForeground)
GB_HOOK(0x1405c07f0, proton::ReturnUnknownString)
GB_HOOK(0x1405c0820, proton::StopHandle30AndClear)
GB_HOOK(0x1405c0880, proton::ApplyManualRotation)
GB_HOOK(0x1405c0910, proton::GenerateSetPerspectiveFOV)
GB_HOOK(0x1405c0d20, proton::BaseApp_OnScreenSizeChange)
GB_HOOK(0x1405c0d60, proton::LogError)
GB_HOOK(0x1405c0e10, proton::BaseApp_GetTouch)
GB_HOOK(0x1405c0e40, proton::GetAlignmentOffset)
GB_HOOK(0x1405c0f30, proton::TurnAngleToward_Degrees)
GB_HOOK(0x1405c0fd0, proton::CRandom_Random)
GB_HOOK(0x1405c1300, proton::StringTokenize)
GB_HOOK(0x1405c14c0, proton::FilterToValidAscii)
GB_HOOK(0x1405c1780, proton::FilterToNumbers)
GB_HOOK(0x1405c18f0, proton::OSMessageDeque_PushBackAux)
GB_HOOK(0x1405c1c30, proton::BaseApp_SetFPSLimit)
GB_HOOK(0x1405c1e60, proton::BaseApp_SetVideoMode)
GB_HOOK(0x1405c2060, proton::BaseApp_ToggleFullscreenDesktop)
GB_HOOK(0x1405c20c0, proton::FileExists)
GB_HOOK(0x1405c2260, proton::LoadFromFileHelper_1405c2260)
GB_HOOK(0x1405c2480, proton::LoadFromFileHelper_1405c2480)
GB_HOOK(0x1405c26a0, proton::SeparateStringSTL)
GB_HOOK(0x1405c2820, proton::AudioManager_FilterFileName)
