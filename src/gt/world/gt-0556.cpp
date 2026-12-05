// Batch gt-0556 (index 555): gt-app functions at 0x140b800a0..0x140b81582.
// Mostly native rendering self-test helpers (OpenGL clear/readback checks,
// costume/portrait/fishing presentation checks), std::function copy/assign,
// container destructors (vectors of std::string records, shared_ptr
// vectors, map node erase), exception-throwing cold helpers and two
// tile-update callbacks.  Translated from text/chunks/140b7ded0.asm with the
// ida-full Hex-Rays output as a hint.
//
// std::string (GCC __cxx11): ptr +0x00, length +0x08, local buffer /
// capacity +0x10.  std::function: _Any_data +0x00, _M_manager +0x10,
// _M_invoker +0x18 (manager ops: 2 clone, 3 destroy).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// OpenGL imports (original IAT slots)
__declspec(dllimport) void __stdcall glClearColor(float r, float g, float b, float a);
__declspec(dllimport) void __stdcall glClear(unsigned int mask);
__declspec(dllimport) void __stdcall glDepthMask(unsigned char flag);
__declspec(dllimport) unsigned int __stdcall glGetError();
__declspec(dllimport) void __stdcall glGetIntegerv(unsigned int pname, int* params);
__declspec(dllimport) void __stdcall glReadPixels(int x, int y, int w, int h, unsigned int format,
                                                  unsigned int type, void* pixels);
__declspec(dllimport) void __stdcall glBindTexture(unsigned int target, unsigned int tex);
__declspec(dllimport) void __stdcall glScissor(int x, int y, int w, int h);
__declspec(dllimport) void __stdcall glEnable(unsigned int cap);
__declspec(dllimport) void __stdcall glDisable(unsigned int cap);

// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                               // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                       // operator delete(void*, size_t)
void sub_140af1fd0(void* p);                                           // operator delete (jmp stub)
void* sub_140af2120(std::uint64_t size);                               // __cxa_allocate_exception
void sub_140af2410(void* e);                                           // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);        // __cxa_throw
void sub_140abd5c0(void* e, const char* what);                         // std::runtime_error(const char*)
void sub_140abd840(void* e);                                           // std::runtime_error::~runtime_error
void sub_140ae88d0(void* e);                                           // std::bad_alloc::~bad_alloc
void* sub_140ac9ac0();                                                 // error category accessor
void sub_140a98d00(void* e, const void* what, const void* ec);         // filesystem_error(string, error_code)
void sub_140a990c0(void* e);                                           // filesystem_error::~filesystem_error
[[noreturn]] void sub_140b99a30(const char* what);                     // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                                     // std::__throw_bad_function_call
[[noreturn]] void sub_140b99eb0(int err);                              // std::__throw_system_error
int sub_1409e17c0(void* m) __asm__("pthread_mutex_lock");             // pthread_mutex_lock (import thunk)
void sub_1409e1690(float a, float* s, float* c);                       // sincosf
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old); // string::_M_create
void sub_1400883a0(void* str, const char* p, std::uint64_t n);         // string::_M_construct
void sub_140ad27c0(void* dst, void* src);                              // string(string&&)
void sub_140acf650(void* str);                                         // string::_M_dispose
void sub_140075c40(void* str, const char* s, void* alloc);             // std::string(const char*, const allocator&)
void sub_1400057b0(void* cb);                                          // _Sp_counted_base::_M_release
void sub_140077ce0(void* cb);                                          // _Sp_counted_base::_M_release_last_use_cold
void sub_1400014a0();                                                  // boost sp_counted_base::destroy (default)

// engine / app
void sub_1405e3160();
void sub_1405c4eb0();
void sub_1401c0dc0(void* a, void* b, void* c, void* d, std::int32_t flag);
std::uint64_t sub_1405284a0(void* checker, std::int32_t ok, const char* what);
void* sub_1401d0950(void* p);
std::uint64_t sub_1407a65a0(void* p, std::uint64_t packed_xy);
std::uint32_t sub_1407ca770(void* p, std::uint32_t id);
void sub_1405bc1b0(void* p);
void sub_140633600(void* p);
void sub_140633530(void* p);
void sub_1406336a0(void* p);
void sub_140933030(void* p);
void sub_1409335e0(void* p);
void sub_14064d7b0(void* node);
void sub_1406474b0(void* a, void* b, std::uint64_t c);
void sub_140645fe0(void* a, void* b, std::uint64_t c);
void sub_140b800f0(void* dst, void* src);
}

namespace gt::world {
namespace {

template <class T>
inline T& At(void* p, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p) + off);
}
template <class T>
inline const T& At(const void* p, std::uint64_t off) {
    return *reinterpret_cast<const T*>(static_cast<const char*>(p) + off);
}

// Inline std::string destructor: free the heap buffer (capacity + 1).
inline void StrDispose(void* s) {
    char* ptr = At<char*>(s, 0);
    if (ptr != static_cast<char*>(s) + 0x10) sub_140af1ff0(ptr, At<std::uint64_t>(s, 0x10) + 1);
}

// Inline std::vector storage release.
inline void VecFree(void* v) {
    char* b = At<char*>(v, 0);
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(At<char*>(v, 0x10) - b));
}

// Frees an allocated exception object if construction throws.
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// Destroys a std::string temporary on scope exit.
struct StrGuard {
    void* s;
    ~StrGuard() { sub_140acf650(s); }
};

// GCC std::_Sp_counted_base::_M_release (combined use/weak fast path).
inline void SpRelease(void* cb) {
    std::uint64_t* both = reinterpret_cast<std::uint64_t*>(static_cast<char*>(cb) + 8);
    if (__atomic_load_n(both, __ATOMIC_RELAXED) == 0x100000001ull) {
        *both = 0;
        GB_VCALL(void(void*), cb, 0x10)(cb);
        GB_VCALL(void(void*), cb, 0x18)(cb);
    } else if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(static_cast<char*>(cb) + 8), 1,
                                  __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(cb);
    }
}

// boost::detail::sp_counted_base::release with the default destroy()
// devirtualised to the deleting destructor.
inline void BoostRelease(void* cb) {
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(static_cast<char*>(cb) + 8), 1, __ATOMIC_ACQ_REL) !=
        0)
        return;
    GB_VCALL(void(void*), cb, 0x10)(cb);
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(static_cast<char*>(cb) + 0xc), 1, __ATOMIC_ACQ_REL) !=
        0)
        return;
    void** vt = At<void**>(cb, 0);
    if (vt[3] == reinterpret_cast<void*>(&sub_1400014a0))
        reinterpret_cast<void (*)(void*)>(vt[1])(cb);
    else
        reinterpret_cast<void (*)(void*)>(vt[3])(cb);
}

inline float BitsToFloat(std::uint32_t b) {
    float f;
    std::memcpy(&f, &b, 4);
    return f;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x140b800a0: throws std::runtime_error("opacity callback test").
[[noreturn]] void ThrowOpacityCallbackTest() {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140abd5c0(e, GB_GP(const char, 0x140c73186));
        g.e = nullptr;
    }
    sub_140af2760(e, GB_GP(void, 0x140ba6bd8), reinterpret_cast<void*>(&sub_140abd840));
}

// 0x140b800f0: std::function copy constructor.
void Function_Copy(void* self, void* other) {
    std::memset(self, 0, 0x18);
    At<std::uint64_t>(self, 0x18) = 0;
    using Manager = std::uint64_t (*)(void*, void*, int);
    Manager m = At<Manager>(other, 0x10);
    if (m != nullptr) {
        struct CloneGuard {
            void* f;
            bool armed;
            ~CloneGuard() {
                if (armed) {
                    Manager mm = At<Manager>(f, 0x10);
                    if (mm != nullptr) mm(f, f, 3);
                }
            }
        } g{self, true};
        m(self, other, 2);
        g.armed = false;
        std::memcpy(static_cast<char*>(self) + 0x10, static_cast<char*>(other) + 0x10, 16);
    }
}

// 0x140b80158: std::function copy assignment: function(other).swap(*this).
void Function_Assign(void* self, void* other) {
    alignas(16) std::uint8_t tmp[32];
    sub_140b800f0(tmp, other);
    std::uint8_t old[32];
    std::memcpy(old, self, 32);
    std::memcpy(self, tmp, 32);
    std::memcpy(tmp, old, 32);
    using Manager = std::uint64_t (*)(void*, void*, int);
    Manager m = At<Manager>(tmp, 0x10);
    if (m != nullptr) m(tmp, tmp, 3);
}

// 0x140b801ad: throws std::runtime_error("unexpected placement inventory consumption").
[[noreturn]] void ThrowUnexpectedPlacementConsumption() {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140abd5c0(e, GB_GP(const char, 0x140c76d00));
        g.e = nullptr;
    }
    sub_140af2760(e, GB_GP(void, 0x140ba6bd8), reinterpret_cast<void*>(&sub_140abd840));
}

// 0x140b801fa: fishing presentation render check.
std::uint64_t FishingPresentationGlCheck(void** c) {
    sub_1405e3160();
    glClearColor(0.25f, 0.3f, 0.35f, 1.0f);
    glDepthMask(1);
    glClear(0x4100);
    glDepthMask(0);
    sub_1401c0dc0(c[0], c[1], c[2], c[3], 0);
    sub_1405e3160();
    void** checker = static_cast<void**>(c[4]);
    unsigned int err = glGetError();
    // "native fishing presentation OpenGL error"
    return sub_1405284a0(*checker, err == 0 ? 1 : 0, GB_GP(const char, 0x140c76e48));
}

// 0x140b80290: costume + avatar layer render check.
std::uint64_t CostumeLayerGlCheck(void** c) {
    sub_1405e3160();
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(0x4000);
    sub_1405c4eb0();
    sub_1401c0dc0(c[0], c[1], c[2], c[3], 0);
    sub_1401c0dc0(c[0], c[1], c[4], c[3], 0);
    sub_1405e3160();
    void** checker = static_cast<void**>(c[5]);
    unsigned int err = glGetError();
    // "costume and native avatar layers share a valid graphics pass"
    return sub_1405284a0(*checker, err == 0 ? 1 : 0, GB_GP(const char, 0x140c76e78));
}

// 0x140b80322: read back one RGBA pixel at a world position.
std::uint32_t ReadPixelAtWorld(void* view, float x, float y) {
    std::uint32_t xb, yb;
    std::memcpy(&xb, &x, 4);
    std::memcpy(&yb, &y, 4);
    std::uint64_t packed = static_cast<std::uint64_t>(xb) | (static_cast<std::uint64_t>(yb) << 32);
    void* p = sub_1401d0950(view);
    std::uint64_t s = sub_1407a65a0(p, packed);
    alignas(16) std::int32_t vp[4] = {0, 0, 0, 0};
    glGetIntegerv(0xba2, vp);
    std::uint32_t pixels = 0;
    float sx = BitsToFloat(static_cast<std::uint32_t>(s));
    float sy = BitsToFloat(static_cast<std::uint32_t>(s >> 32));
    std::int32_t py = vp[1] + vp[3] - 1 -
                      static_cast<std::int32_t>(static_cast<float>(vp[3]) * sy /
                                                static_cast<float>(GB_G(std::int32_t, 0x140dec2bc)));
    std::int32_t px = static_cast<std::int32_t>(static_cast<float>(vp[2]) * sx /
                                                static_cast<float>(GB_G(std::int32_t, 0x140dec2b8))) +
                      vp[0];
    glReadPixels(px, py, 1, 1, 0x1908, 0x1401, &pixels);
    return pixels;
}

// 0x140b803f2: read back the pixel on a circle (radius 24 around 103,116)
// at the given angle offset (degrees) plus the renderer value 0xe58.
std::uint32_t ReadPixelOnCircle(void** c, float angle) {
    float base = BitsToFloat(sub_1407ca770(At<void*>(c[0], 0x1470), 0xe58));
    float s, co;
    sub_1409e1690(BitsToFloat(0x3c8efa35u) * (angle + base), &s, &co);
    float x = 24.0f * s + 103.0f;
    float y = 116.0f - co * 24.0f;
    return ReadPixelAtWorld(*static_cast<void**>(c[1]), x, y);
}

// 0x140b8047a: destructor of a record holding a vector at +0x38 and a
// vector<56-byte {..., std::string at +0x18}> at +0x20.
void RecordVectors_Destroy(void* self) {
    VecFree(static_cast<char*>(self) + 0x38);
    char* end = At<char*>(self, 0x28);
    for (char* it = At<char*>(self, 0x20); end != it; it += 0x38) StrDispose(it + 0x18);
    VecFree(static_cast<char*>(self) + 0x20);
}

// 0x140b804ee: vector<56-byte record>::push_back(const record&); the record
// is {i32 +0, 16 bytes +4, i32 +0x14, std::string +0x18}.
void Record56Vector_PushBack(void* vec, const void* src) {
    char* fin = At<char*>(vec, 8);
    if (fin != At<char*>(vec, 0x10)) {
        std::uint64_t len = At<std::uint64_t>(src, 0x20);
        At<std::int32_t>(fin, 0) = At<std::int32_t>(src, 0);
        At<std::int32_t>(fin, 0x14) = At<std::int32_t>(src, 0x14);
        char* dst = fin + 0x28;
        At<char*>(fin, 0x18) = dst;
        const char* sp = At<const char*>(src, 0x18);
        std::memcpy(fin + 4, static_cast<const char*>(src) + 4, 16);
        if (len > 0xf) {
            dst = sub_140ad2550(fin + 0x18, &len, 0);
            At<char*>(fin, 0x18) = dst;
            At<std::uint64_t>(fin, 0x28) = len;
        }
        if (len == 0) {
            *dst = *sp;
        } else if (len + 1 != 0) {
            std::memcpy(dst, sp, len + 1);
        }
        At<std::uint64_t>(fin, 0x20) = len;
        At<char*>(vec, 8) += 0x38;
        return;
    }
    char* old_begin = At<char*>(vec, 0);
    std::int64_t off = fin - old_begin;
    std::uint64_t n = static_cast<std::uint64_t>((off >> 3) * 0x6db6db6db6db6db7ll);
    if (n == 0x249249249249249ull) sub_140b99a30(GB_GP(const char, 0x140c76ef0));
    std::uint64_t grow = n != 0 ? n : 1;
    std::uint64_t cap = n + grow;
    if (cap > 0x249249249249249ull) cap = 0x249249249249249ull;
    std::uint64_t bytes = cap * 0x38;
    char* mem = static_cast<char*>(sub_140af2030(bytes));
    char* e = mem + off;
    At<std::int32_t>(e, 0) = At<std::int32_t>(src, 0);
    std::memcpy(e + 4, static_cast<const char*>(src) + 4, 16);
    At<std::int32_t>(e, 0x14) = At<std::int32_t>(src, 0x14);
    At<char*>(e, 0x18) = e + 0x28;
    {
        struct MemGuard {
            void* p;
            std::uint64_t n;
            bool armed;
            ~MemGuard() {
                if (armed) sub_140af1ff0(p, n);
            }
        } g{mem, bytes, true};
        sub_1400883a0(e + 0x18, At<const char*>(src, 0x18), At<std::uint64_t>(src, 0x20));
        g.armed = false;
    }
    char* d = mem;
    if (fin != old_begin) {
        char* s = old_begin;
        do {
            std::int32_t a = At<std::int32_t>(s, 0);
            char* ds = d + 0x18;
            d += 0x38;
            At<std::int32_t>(d - 0x38, 0) = a;
            std::int32_t b = At<std::int32_t>(s, 0x14);
            std::memcpy(d - 0x34, s + 4, 16);
            At<std::int32_t>(d - 0x24, 0) = b;
            sub_140ad27c0(ds, s + 0x18);
            char* ss = s + 0x18;
            s += 0x38;
            sub_140acf650(ss);
        } while (fin != s);
    }
    char* new_fin = d + 0x38;
    if (old_begin != nullptr) sub_140af1ff0(old_begin, static_cast<std::uint64_t>(At<char*>(vec, 0x10) - old_begin));
    At<char*>(vec, 0) = mem;
    At<char*>(vec, 8) = new_fin;
    At<char*>(vec, 0x10) = mem + bytes;
}

// 0x140b80aa0: restore a saved texture binding / GL state triple.
void RestoreTextureState(const std::uint32_t* s) {
    glBindTexture(0xde1, s[1]);
    using U32Fn = void (*)(std::uint32_t);
    GB_G(U32Fn, 0x140ded7f8)(s[2]);
    GB_G(U32Fn, 0x140ded7f0)(s[0]);
}

// 0x140b80ad4 / 0x140b80e30 / 0x140b80f4a: vector<64-byte {string, string}> destructor.
void StringPairVector_Destroy(void* vec) {
    char* end = At<char*>(vec, 8);
    for (char* it = At<char*>(vec, 0); end != it; it += 0x40) {
        StrDispose(it + 0x20);
        StrDispose(it);
    }
    VecFree(vec);
}

// 0x140b80b4a: unique_ptr<unique_ptr<X>>::reset(p) with X (0xb8 bytes)
// destroyed inline.
void OwnerPtr_Reset(void** self, void* p) {
    void** old = static_cast<void**>(*self);
    *self = p;
    if (old == nullptr) return;
    char* x = static_cast<char*>(*old);
    if (x != nullptr) {
        StrDispose(x + 0x98);
        char* end = At<char*>(x, 0x48);
        for (char* it = At<char*>(x, 0x40); end != it; it += 0x50) StrDispose(it);
        VecFree(x + 0x40);
        using Manager = std::uint64_t (*)(void*, void*, int);
        Manager m = At<Manager>(x, 0x30);
        if (m != nullptr) m(x + 0x20, x + 0x20, 3);
        void* c18 = At<void*>(x, 0x18);
        if (c18 != nullptr) sub_1400057b0(c18);
        void* c8 = At<void*>(x, 0x8);
        if (c8 != nullptr) sub_1400057b0(c8);
        sub_140af1ff0(x, 0xb8);
    }
    sub_140af1ff0(old, 8);
}

// 0x140b80c40: apply a saved scissor state {bool enabled, x, y, w, h}.
void ApplyScissorState(const void* s) {
    glScissor(At<std::int32_t>(s, 4), At<std::int32_t>(s, 8),
              At<std::int32_t>(s, 0xc), At<std::int32_t>(s, 0x10));
    if (*static_cast<const std::uint8_t*>(s) != 0)
        glEnable(0xc11);
    else
        glDisable(0xc11);
}

// 0x140b80c80
void HandleWithName_Destroy(void* self) {
    void* h = At<void*>(self, 0);
    if (h != nullptr) sub_1405bc1b0(h);
    StrDispose(static_cast<char*>(self) + 0x20);
}

// 0x140b80cc0
void DeleteIfNotNull(void* p) {
    if (p != nullptr) sub_140af1fd0(p);
}

// 0x140b80cd0: std::mutex::lock.
void Mutex_Lock(void* m) {
    int r = sub_1409e17c0(m);
    if (r != 0) sub_140b99eb0(r);
}

// 0x140b80cf0: delete a 40-byte object holding two boost shared_counts.
void TwoBoostCounts_Delete(void* p) {
    if (p == nullptr) return;
    void* a = At<void*>(p, 0x20);
    if (a != nullptr) BoostRelease(a);
    void* b = At<void*>(p, 0x8);
    if (b != nullptr) BoostRelease(b);
    sub_140af1ff0(p, 0x28);
}

// 0x140b80da0: vector<96-byte {string, string, string}> destructor.
void StringTripleVector_Destroy(void* vec) {
    char* end = At<char*>(vec, 8);
    for (char* it = At<char*>(vec, 0); end != it; it += 0x60) {
        StrDispose(it + 0x40);
        StrDispose(it + 0x20);
        StrDispose(it);
    }
    VecFree(vec);
}

// 0x140b80ea6 / 0x140b8107a: destroy range [first, *last) of 64-byte {string, string}.
void StringPairRange_Destroy(void** r) {
    char** lastp = static_cast<char**>(r[1]);
    if (lastp == nullptr) return;
    char* last = *lastp;
    for (char* it = static_cast<char*>(r[0]); last != it;) {
        sub_140acf650(it + 0x20);
        char* s = it;
        it += 0x40;
        sub_140acf650(s);
    }
}

// 0x140b80ee2 / 0x140b80f16: std::__throw_bad_alloc.
[[noreturn]] void ThrowBadAlloc() {
    void* e = sub_140af2120(8);
    At<void*>(e, 0) = GB_GP(char, 0x140d14a20) + 0x10;
    sub_140af2760(e, GB_GP(void, 0x140ba6b70), reinterpret_cast<void*>(&sub_140ae88d0));
}

// 0x140b80fc0: {string +0, string +0x20, string +0x40} destructor.
void StringTriple_Destroy(void* self) {
    StrDispose(static_cast<char*>(self) + 0x40);
    StrDispose(static_cast<char*>(self) + 0x20);
    StrDispose(self);
}

// 0x140b81020: {string +0, string +0x20, vector +0x40} destructor.
void StringsAndVector_Destroy(void* self) {
    VecFree(static_cast<char*>(self) + 0x40);
    StrDispose(static_cast<char*>(self) + 0x20);
    StrDispose(self);
}

// 0x140b810b5: throws std::filesystem::filesystem_error(
//   "Cannot convert character sequence", error_code(42, category)).
[[noreturn]] void ThrowCannotConvertCharacterSequence() {
    void* e = sub_140af2120(0x30);
    {
        ExcGuard g{e};
        void* cat = sub_140ac9ac0();
        {
            alignas(8) std::uint8_t what[32];
            char alloc;
            sub_140075c40(what, GB_GP(const char, 0x140c92568), &alloc);
            StrGuard sg{what};
            struct {
                std::uint64_t value;
                void* cat;
            } ec{0x2a, cat};
            sub_140a98d00(e, what, &ec);
        }
        g.e = nullptr;
    }
    sub_140af2760(e, GB_GP(void, 0x140ba6ab0), reinterpret_cast<void*>(&sub_140a990c0));
}

// 0x140b81150: unique_ptr<unique_ptr<Y>> destructor (Y is 0x868 bytes).
void NestedOwner_Destroy(void** self) {
    void** p = static_cast<void**>(*self);
    if (p == nullptr) return;
    sub_140933030(*p);
    void* q = *p;
    if (q != nullptr) {
        sub_1409335e0(q);
        sub_140af1ff0(q, 0x868);
    }
    sub_140af1ff0(p, 8);
}

// 0x140b8119e: destroy range [first, *last) of 56-byte variants (index byte +0x30).
void Variant56Range_Destroy(void** r) {
    char** lastp = static_cast<char**>(r[1]);
    if (lastp == nullptr) return;
    char* last = *lastp;
    for (char* it = static_cast<char*>(r[0]); last != it; it += 0x38)
        if (At<std::uint8_t>(it, 0x30) != 0xff) sub_140633600(it);
}

// 0x140b811e0: record {string +0x10, variant storage +0x30, index byte +0x60}.
void VariantRecord_Destroy(void* self) {
    std::int64_t t = At<std::int8_t>(self, 0x60);
    if (static_cast<std::uint8_t>(t) != 0xff && static_cast<std::uint64_t>(t) > 3) {
        if (t == 5)
            sub_140633530(static_cast<char*>(self) + 0x30);
        else if (t == 6)
            sub_1406336a0(At<void*>(self, 0x40));
        else
            StrDispose(static_cast<char*>(self) + 0x30);
    }
    StrDispose(static_cast<char*>(self) + 0x10);
}

// 0x140b81258: destroy range [first, *last) of 72-byte {string, string}.
void StringPair72Range_Destroy(void** r) {
    char** lastp = static_cast<char**>(r[1]);
    if (lastp == nullptr) return;
    char* last = *lastp;
    for (char* it = static_cast<char*>(r[0]); last != it;) {
        sub_140acf650(it + 0x20);
        char* s = it;
        it += 0x48;
        sub_140acf650(s);
    }
}

// 0x140b812a0: invoke the std::function at +0x20 with (ptr, int); a thrown
// exception is swallowed and counted at +0x180 (saturating).
std::uint8_t InvokeCallbackCounted(void* self, void* ptr, std::int32_t value) {
    if (ptr == nullptr) return 1;
    void* arg = ptr;
    std::int32_t v = value;
    try {
        if (At<void*>(self, 0x30) == nullptr) sub_140b99cb0();
        using Invoker = void (*)(void*, void**, std::int32_t*);
        At<Invoker>(self, 0x38)(static_cast<char*>(self) + 0x20, &arg, &v);
        return 1;
    } catch (...) {
        std::uint64_t n = At<std::uint64_t>(self, 0x180);
        if (n != ~0ull) At<std::uint64_t>(self, 0x180) = n + 1;
    }
    return 0;
}

// 0x140b81304: vector<64-byte {.., shared_ptr ctrl at +8}> destructor.
void SharedPtrVector_Destroy(void* vec) {
    char* end = At<char*>(vec, 8);
    for (char* it = At<char*>(vec, 0); end != it; it += 0x40) {
        void* cb = At<void*>(it, 8);
        if (cb != nullptr) SpRelease(cb);
    }
    VecFree(vec);
}

// 0x140b81394: delete a 0x58-byte object owning a std::map whose 0x50-byte
// nodes hold {string +0x20, shared_ptr ctrl +0x48}.
void MapOwner_Delete(void* self) {
    char* x = At<char*>(self, 0x30);
    while (x != nullptr) {
        char* node = x;
        sub_14064d7b0(At<void*>(x, 0x18));
        void* cb = At<void*>(node, 0x48);
        x = At<char*>(x, 0x10);
        if (cb != nullptr) SpRelease(cb);
        StrDispose(node + 0x20);
        sub_140af1ff0(node, 0x50);
    }
    sub_140af1ff0(self, 0x58);
}

// 0x140b81450: flush a pending tile update (+0x108) through *ctx.
void FlushPendingTileUpdate(void** ctx, void* tile) {
    std::uint64_t pending = At<std::uint64_t>(tile, 0x108);
    if (pending == 0) return;
    void* target = ctx[0];
    void* data = static_cast<char*>(tile) + 0x28;
    if (At<std::int32_t>(tile, 0x48) != 0)
        sub_1406474b0(target, data, pending);
    else
        sub_140645fe0(target, data, pending);
    At<std::uint64_t>(tile, 0x108) = 0;
}

// 0x140b8148c: destroys the strings at +0x190, +0x130, +0x110, +0x60, +0x28.
void FiveStrings_Destroy(void* self) {
    char* b = static_cast<char*>(self);
    StrDispose(b + 0x190);
    StrDispose(b + 0x130);
    StrDispose(b + 0x110);
    StrDispose(b + 0x60);
    StrDispose(b + 0x28);
}

// 0x140b81540: as 0x140b81450 with the target at ctx+0x10 (null-checked).
void FlushPendingTileUpdate2(void* ctx, void* tile) {
    std::uint64_t pending = At<std::uint64_t>(tile, 0x108);
    if (pending == 0) return;
    void* target = At<void*>(ctx, 0x10);
    if (target == nullptr) return;
    void* data = static_cast<char*>(tile) + 0x28;
    if (At<std::int32_t>(tile, 0x48) != 0)
        sub_1406474b0(target, data, pending);
    else
        sub_140645fe0(target, data, pending);
    At<std::uint64_t>(tile, 0x108) = 0;
}

}  // namespace gt::world

GB_HOOK(0x140b800a0, gt::world::ThrowOpacityCallbackTest)
GB_HOOK(0x140b800f0, gt::world::Function_Copy)
GB_HOOK(0x140b80158, gt::world::Function_Assign)
GB_HOOK(0x140b801ad, gt::world::ThrowUnexpectedPlacementConsumption)
GB_HOOK(0x140b801fa, gt::world::FishingPresentationGlCheck)
GB_HOOK(0x140b80290, gt::world::CostumeLayerGlCheck)
GB_HOOK(0x140b80322, gt::world::ReadPixelAtWorld)
GB_HOOK(0x140b803f2, gt::world::ReadPixelOnCircle)
GB_HOOK(0x140b8047a, gt::world::RecordVectors_Destroy)
GB_HOOK(0x140b804ee, gt::world::Record56Vector_PushBack)
GB_HOOK(0x140b80aa0, gt::world::RestoreTextureState)
GB_HOOK(0x140b80ad4, gt::world::StringPairVector_Destroy)
GB_HOOK(0x140b80b4a, gt::world::OwnerPtr_Reset)
GB_HOOK(0x140b80c40, gt::world::ApplyScissorState)
GB_HOOK(0x140b80c80, gt::world::HandleWithName_Destroy)
GB_HOOK(0x140b80cc0, gt::world::DeleteIfNotNull)
GB_HOOK(0x140b80cd0, gt::world::Mutex_Lock)
GB_HOOK(0x140b80cf0, gt::world::TwoBoostCounts_Delete)
GB_HOOK(0x140b80da0, gt::world::StringTripleVector_Destroy)
GB_HOOK(0x140b80e30, gt::world::StringPairVector_Destroy)
GB_HOOK(0x140b80ea6, gt::world::StringPairRange_Destroy)
GB_HOOK(0x140b80ee2, gt::world::ThrowBadAlloc)
GB_HOOK(0x140b80f16, gt::world::ThrowBadAlloc)
GB_HOOK(0x140b80f4a, gt::world::StringPairVector_Destroy)
GB_HOOK(0x140b80fc0, gt::world::StringTriple_Destroy)
GB_HOOK(0x140b81020, gt::world::StringsAndVector_Destroy)
GB_HOOK(0x140b8107a, gt::world::StringPairRange_Destroy)
GB_HOOK(0x140b810b5, gt::world::ThrowCannotConvertCharacterSequence)
GB_HOOK(0x140b81150, gt::world::NestedOwner_Destroy)
GB_HOOK(0x140b8119e, gt::world::Variant56Range_Destroy)
GB_HOOK(0x140b811e0, gt::world::VariantRecord_Destroy)
GB_HOOK(0x140b81258, gt::world::StringPair72Range_Destroy)
GB_HOOK(0x140b812a0, gt::world::InvokeCallbackCounted)
GB_HOOK(0x140b81304, gt::world::SharedPtrVector_Destroy)
GB_HOOK(0x140b81394, gt::world::MapOwner_Delete)
GB_HOOK(0x140b81450, gt::world::FlushPendingTileUpdate)
GB_HOOK(0x140b8148c, gt::world::FiveStrings_Destroy)
GB_HOOK(0x140b81540, gt::world::FlushPendingTileUpdate2)
