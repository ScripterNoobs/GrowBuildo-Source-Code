// Batch gt-0522 (index 521): 0x1408dea00 .. 0x1408e7a70.
// Metadata-vector accessors that throw std::runtime_error, a std::map
// _M_copy<_Reuse_or_alloc_node>, two std::bind invokers that call a bound
// pointer-to-member with seven arguments, a size-limited curl body write
// callback, several out-of-line destructors, and the discovery URL
// validation / HTTP state creation.  Translated from the assembly
// (out/cache/text.dis), cross-checked with Hex-Rays; EH regions from the
// function LSDA call-site tables.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <new>
#include <utility>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_521_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                                // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* exc);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);    // __cxa_throw
std::int32_t sub_140af2500(void* guard);                                // __cxa_guard_acquire
void sub_140af2630(void* guard);                                        // __cxa_guard_release
void sub_140af2480(void* guard);                                        // __cxa_guard_abort
[[noreturn]] void sub_140b99670();                                      // std::terminate
[[noreturn]] void sub_140b99a30(const char* what);                      // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                                      // std::__throw_bad_function_call
void sub_140ac6080(void* exc, const char* what);                        // runtime_error(const char*)
void sub_140ac61e0(void* exc);                                          // ~runtime_error()
void sub_140abd5c0(void* exc, const char* what);                        // runtime_error-like ctor (typeinfo @0x140d06a80)
void sub_140abd840(void* exc);                                          // its destructor
void sub_140acf650(void* str);                                          // ~basic_string()
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // basic_string::_M_create
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);         // basic_string::_M_append
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                                  // basic_string::_M_replace
void sub_140ace5f0(void* self);                                         // base-class destructor
std::int32_t sub_140001460(void* fn);                                   // atexit
std::int32_t pthread_mutex_init(void* mutex, void* attr);               // import thunk 0x1409e17c8
std::int32_t pthread_mutex_destroy(void* mutex);
std::int32_t pthread_mutex_lock(void* mutex);                           // import thunk 0x1409e17c0
std::int32_t pthread_mutex_unlock(void* mutex);                         // import thunk 0x1409e17b8
void sub_140ace5a0(void* thread);                                       // std::thread::join
[[noreturn]] void sub_140b99eb0(std::int32_t err);                      // std::__throw_system_error
void sub_140ace540(void* thread_id, void* state_uptr, void* depend);    // std::thread::_M_start_thread
void sub_140b80cd0(void* mutex);                                        // std::mutex::lock (throws system_error)
void* sub_140ad1160(void* str, const char* s);                          // basic_string::assign(const char*)
void sub_1408e66e0(const void* url);                                    // ValidateDiscoveryUrl (this file)                        // import thunk 0x1409e17d0
[[noreturn]] void sub_140b99940(const char* what);                      // std::__throw_logic_error

// libcurl (rebuilt from upstream, called through the original entries)
std::uint64_t sub_140b08c10();                                          // curl_global_cleanup
std::int32_t sub_140b08c70(std::int64_t flags);                         // curl_global_init
char* sub_140b06a00(void* curl, void* str, std::uint32_t len);          // curl_easy_escape
void sub_140b08b00(void* p);                                            // curl_free
void* sub_140b0ba00();                                                  // curl_url
void sub_140b0ba20(void* url);                                          // curl_url_cleanup
std::int32_t sub_140b0c260(void* url, std::int32_t part, const char* s, std::uint32_t flags);  // curl_url_set
std::int32_t sub_140b0bc20(void* url, std::int32_t part, char** out, std::uint32_t flags);     // curl_url_get

// game code
float sub_14075f560(void* ctx, float a, float b);
std::uint64_t sub_14077abe0(void* obj, std::uint32_t id, float x, float y, std::int32_t z0,
                            std::int32_t z1, std::int32_t z2, std::int32_t arg, void* ctx,
                            std::uint64_t z3);
void sub_140244f40(void* node);  // _Rb_tree::_M_erase
std::uint64_t sub_1408def10();
}

namespace gt::avatar {

namespace {

using VoidFn1 = void* (*)(void*);
constexpr std::uint64_t kInv280Over8 = 0xaf8af8af8af8af8bull;  // (x >> 3) * k == x / 0x118

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

// throw std::runtime_error(msg)   (typeinfo pointer read from 0x140d06aa0)
[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140ac6080(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// throw <class with ctor 0x140abd5c0>(msg)   (typeinfo pointer read from 0x140d06a80)
[[noreturn]] void ThrowRuntimeErrorAlt(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140abd5c0(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

inline std::uint64_t RecordCount(const std::uint8_t* begin, const std::uint8_t* end) {
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(end - begin) >> 3) * kInv280Over8;
}

inline void FreeSsoString(char* str) {
    char* p = *reinterpret_cast<char**>(str);
    if (p != str + 0x10) sub_140af1ff0(p, *reinterpret_cast<std::uint64_t*>(str + 0x10) + 1);
}

}  // namespace

// 0x1408dea00: &vec[index] of the 0x118-byte shoe metadata records, checked
// against the cached begin pointer.
std::uint8_t* ShoeMetadataAt_1408dea00(MetaRecordVec* vec, std::uint8_t* begin, std::uint32_t index) {
    if (vec == nullptr || vec->begin != begin ||
        static_cast<std::uint64_t>(index) >= RecordCount(begin, vec->end))
        ThrowRuntimeError(GB_GP(const char, 0x140ccd551));  // "Shoe metadata unavailable"
    return begin + static_cast<std::uint64_t>(index) * 0x118;
}
GB_HOOK(0x1408dea00, gt::avatar::ShoeMetadataAt_1408dea00)

// 0x1408dea90: same for a {vec, begin, index} cursor (pants).
std::uint8_t* PantsMetadataAt_1408dea90(MetaRecordCursor* cur) {
    MetaRecordVec* vec = cur->vec;
    if (vec != nullptr) {
        std::uint8_t* begin = cur->begin;
        if (begin == vec->begin) {
            std::uint64_t index = cur->index;
            if (index < RecordCount(begin, vec->end)) return begin + index * 0x118;
        }
    }
    ThrowRuntimeError(GB_GP(const char, 0x140ccd570));  // "Pants retained metadata unavailable"
}
GB_HOOK(0x1408dea90, gt::avatar::PantsMetadataAt_1408dea90)

// 0x1408deb20: lambda body.  Captures: [0] ctx, [1] float block, [2] std::function
// returning the flag pool, [3] object (+0x1200 override, +0xe10 facing byte),
// [4] pointer to object (+0x1200 override, floats at +0xed0/+0xed4, unaligned).
std::uint64_t PlaceClothingFlag_1408deb20(void** cap, std::uint32_t id, std::int32_t arg) {
    char* blk = static_cast<char*>(cap[1]);
    float base_x = sub_14075f560(cap[0], GB_FIELD(float, blk, 0xc), GB_FIELD(float, blk, 0x14));
    float base_y = sub_14075f560(cap[0], GB_FIELD(float, blk, 0x10), GB_FIELD(float, blk, 0x18));
    char* fn = static_cast<char*>(cap[2]);
    if (GB_FIELD(void*, fn, 0x10) == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140ccd598));  // "Clothing flag pool unavailable"
    void* pool = GB_FIELD(VoidFn1, fn, 0x18)(fn);

    char* a = static_cast<char*>(cap[3]);
    char* at = GB_FIELD(char*, a, 0x1200);
    if (at == nullptr) at = a;
    std::int32_t twice = static_cast<std::int32_t>(GB_FIELD(std::uint8_t, at, 0xe10)) * 2;

    char* b = *static_cast<char**>(cap[4]);
    char* bt = GB_FIELD(char*, b, 0x1200);
    if (bt == nullptr) bt = b;
    std::uint32_t bits_x = static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, bt, 0xed0)) |
                           static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, bt, 0xed1)) << 8 |
                           static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, bt, 0xed2)) << 16 |
                           static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, bt, 0xed3)) << 24;
    std::uint32_t bits_y = static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, bt, 0xed4)) |
                           static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, bt, 0xed5)) << 8 |
                           static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, bt, 0xed6)) << 16 |
                           static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, bt, 0xed7)) << 24;
    float off_x, off_y;
    std::memcpy(&off_x, &bits_x, 4);
    std::memcpy(&off_y, &bits_y, 4);

    float x = static_cast<float>(1 - twice) * off_x + base_x;
    float y = off_y + base_y;
    return sub_14077abe0(pool, id, x, y, 0, 0, 0, arg, cap[0], 0);
}
GB_HOOK(0x1408deb20, gt::avatar::PlaceClothingFlag_1408deb20)

namespace {

// _Reuse_or_alloc_node::_M_extract()
inline RbNode16* ReuseExtract(RbReuseOrAlloc16* gen) {
    RbNode16* node = gen->nodes;
    if (node == nullptr) return nullptr;
    RbNode16* par = node->parent;
    gen->nodes = par;
    if (par == nullptr) {
        gen->root = nullptr;
    } else if (node == par->right) {
        par->right = nullptr;
        RbNode16* l = par->left;
        if (l != nullptr) {
            while (l->right != nullptr) l = l->right;
            gen->nodes = l;
            if (l->left != nullptr) gen->nodes = l->left;
        }
    } else {
        par->left = nullptr;
    }
    return node;
}

inline RbNode16* CloneNode(const RbNode16* x, RbReuseOrAlloc16* gen) {
    RbNode16* n = ReuseExtract(gen);
    if (n == nullptr) n = static_cast<RbNode16*>(sub_140af2030(0x30));
    std::memcpy(n->value, x->value, 16);
    return n;
}

}  // namespace

// 0x1408decd0: std::_Rb_tree<..., 16-byte value>::_M_copy<false, _Reuse_or_alloc_node>.
RbNode16* RbCopy_1408decd0(const RbNode16* x, RbNode16* p, RbReuseOrAlloc16* gen) {
    RbNode16* top = CloneNode(x, gen);
    top->right = nullptr;
    top->left = nullptr;
    top->parent = p;
    top->color = x->color;
    try {
        if (x->right != nullptr) top->right = RbCopy_1408decd0(x->right, top, gen);
        RbNode16* pp = top;
        const RbNode16* xx = x->left;
        while (xx != nullptr) {
            RbNode16* y = CloneNode(xx, gen);
            y->right = nullptr;
            y->left = nullptr;
            y->color = xx->color;
            pp->left = y;
            y->parent = pp;
            if (xx->right != nullptr) y->right = RbCopy_1408decd0(xx->right, y, gen);
            pp = y;
            xx = xx->left;
        }
    } catch (...) {
        sub_140244f40(top);
        throw;
    }
    return top;
}
GB_HOOK(0x1408decd0, gt::avatar::RbCopy_1408decd0)

// 0x1408def10: atexit handler registered by 0x1408e6e70: curl_global_cleanup().
std::uint64_t CurlGlobalCleanup_1408def10() { return sub_140b08c10(); }
GB_HOOK(0x1408def10, gt::avatar::CurlGlobalCleanup_1408def10)

// 0x1408def20: std::string escaped(curl_easy_escape(curl, str, len)); curl_free().
char* EscapeToString_1408def20(char* result, void* curl, void* str, std::uint32_t len) {
    char* p = sub_140b06a00(curl, str, len);
    if (p == nullptr) ThrowRuntimeErrorAlt(GB_GP(const char, 0x140ccd5b8));  // "Discovery form allocation failed"
    char* buf = result + 0x10;
    *reinterpret_cast<char**>(result) = buf;
    std::uint64_t n = std::strlen(p);
    std::uint64_t cap = n;
    if (n > 0xf) {
        buf = static_cast<char*>(sub_140ad2550(result, &cap, 0));
        *reinterpret_cast<char**>(result) = buf;
        *reinterpret_cast<std::uint64_t*>(result + 0x10) = cap;
        std::memcpy(buf, p, n);
        n = cap;
        buf = *reinterpret_cast<char**>(result);
    } else if (n == 1) {
        result[0x10] = p[0];
    } else if (n != 0) {
        std::memcpy(buf, p, n);
        n = cap;
        buf = *reinterpret_cast<char**>(result);
    }
    buf[n] = 0;
    *reinterpret_cast<std::uint64_t*>(result + 8) = n;
    sub_140b08b00(p);
    return result;
}
GB_HOOK(0x1408def20, gt::avatar::EscapeToString_1408def20)

namespace {
using Invoke7 = void (*)(void* self, std::uint64_t a0, std::string*, std::string*, std::string*,
                         std::string*, std::string*, std::string*, std::uint32_t flag);

// std::string(const char*): null -> __throw_logic_error("basic_string: construction from null is not valid")
inline void ConstructFromCStr(std::string* s, const char* p) {
    if (p == nullptr) sub_140b99940(GB_GP(const char, 0x140ccd5f0));
    new (s) std::string(p, std::strlen(p));
}

struct StrSlot {
    alignas(std::string) unsigned char raw[sizeof(std::string)];
    std::string* get() { return reinterpret_cast<std::string*>(raw); }
};

inline Invoke7 ResolvePmf(std::uintptr_t fp, char* self) {
    if (fp & 1) fp = *reinterpret_cast<std::uintptr_t*>(*reinterpret_cast<char**>(self) + fp - 1);
    return reinterpret_cast<Invoke7>(fp);
}
}  // namespace

// 0x1408df040: std::_Bind invoker: (obj->*pmf)(arg, move(s5)..move(s0), flag) where
// the bound tuple holds flag@+0x08, six std::string@+0x10..+0xb0, arg@+0xd0,
// obj@+0xd8, pmf@+0xe0/+0xe8.
void InvokeBoundStrings_1408df040(char* b) {
    std::uintptr_t fp = GB_FIELD(std::uintptr_t, b, 0xe0);
    std::uint8_t flag = GB_FIELD(std::uint8_t, b, 0x8);
    char* self = GB_FIELD(char*, b, 0xd8) + GB_FIELD(std::int64_t, b, 0xe8);
    Invoke7 fn = ResolvePmf(fp, self);
    std::string s0(std::move(GB_FIELD(std::string, b, 0x10)));
    std::string s1(std::move(GB_FIELD(std::string, b, 0x30)));
    std::string s2(std::move(GB_FIELD(std::string, b, 0x50)));
    std::string s3(std::move(GB_FIELD(std::string, b, 0x70)));
    std::string s4(std::move(GB_FIELD(std::string, b, 0x90)));
    std::string s5(std::move(GB_FIELD(std::string, b, 0xb0)));
    fn(self, GB_FIELD(std::uint64_t, b, 0xd0), &s5, &s4, &s3, &s2, &s1, &s0, flag);
}
GB_HOOK(0x1408df040, gt::avatar::InvokeBoundStrings_1408df040)

// 0x1408df520: curl CURLOPT_WRITEFUNCTION callback appending into a
// size-limited std::string; rejects NUL bytes unless allow_binary is set.
std::uint64_t CaptureBody_1408df520(const char* data, std::uint64_t size, std::uint64_t nmemb,
                                    BodyCapture* c) {
    std::uint64_t total = size;
    std::uint64_t len = 0;
    bool scan;
    if (size != 0) {
        std::uint64_t limit = c->limit;
        if (limit / size < nmemb) {
            c->overflow = 1;
            return 0;
        }
        total = size * nmemb;
        len = c->size;
        if (limit - len < total) {
            c->overflow = 1;
            return 0;
        }
        scan = c->allow_binary == 0;
    } else {
        if (c->allow_binary != 0) {
            try {
                sub_140ad2390(c, data, 0);
            } catch (...) {
                return 0;
            }
            return 0;
        }
        len = c->size;
        scan = true;
    }
    if (scan) {
        const char* end = data + total;
        const char* p = data;
        while (end != p) {
            if (*p == 0) {
                c->saw_nul = 1;
                return 0;
            }
            ++p;
            if (c->allow_binary != 0) break;
        }
    }
    std::uint64_t n = total;
    try {
        if (0x7ffffffffffffffeull - len < total)
            sub_140b99a30(GB_GP(const char, 0x140ccd5d9));  // "basic_string::append"
        sub_140ad2390(c, data, n);
    } catch (...) {
        return 0;
    }
    return n;
}
GB_HOOK(0x1408df520, gt::avatar::CaptureBody_1408df520)

// 0x1408df5f0: destructor (vtable 0x140cce140) of a 0x78-byte object with a
// std::string at +0x38; then the base destructor.
void Dtor_1408df5f0(char* self) {
    *reinterpret_cast<void**>(self) = GB_GP(void, 0x140cce140);
    FreeSsoString(self + 0x38);
    sub_140ace5f0(self);
}
GB_HOOK(0x1408df5f0, gt::avatar::Dtor_1408df5f0)

// 0x1408df630: deleting destructor of the same class (size 0x78).
void DeletingDtor_1408df630(char* self) {
    *reinterpret_cast<void**>(self) = GB_GP(void, 0x140cce140);
    FreeSsoString(self + 0x38);
    sub_140ace5f0(self);
    sub_140af1ff0(self, 0x78);
}
GB_HOOK(0x1408df630, gt::avatar::DeletingDtor_1408df630)

namespace {
inline void DestroySixStrings(char* self) {
    *reinterpret_cast<char**>(self) = GB_G(char*, 0x140d08c60) + 0x10;
    FreeSsoString(self + 0xb0);
    FreeSsoString(self + 0x90);
    FreeSsoString(self + 0x70);
    FreeSsoString(self + 0x50);
    FreeSsoString(self + 0x30);
    FreeSsoString(self + 0x10);
}
}  // namespace

// 0x1408df680: destructor (vtable from refptr 0x140d08c60, +0x10) of a 0xf0-byte
// object holding six std::string members at +0x10..+0xb0; then the base destructor.
void Dtor_1408df680(char* self) {
    DestroySixStrings(self);
    sub_140ace5f0(self);
}
GB_HOOK(0x1408df680, gt::avatar::Dtor_1408df680)

// 0x1408df760: deleting destructor of the same class (size 0xf0).
void DeletingDtor_1408df760(char* self) {
    DestroySixStrings(self);
    sub_140ace5f0(self);
    sub_140af1ff0(self, 0xf0);
}
GB_HOOK(0x1408df760, gt::avatar::DeletingDtor_1408df760)

// 0x1408df850: std::_Bind invoker: (obj->*pmf)(arg, move(s), string(c4)..string(c0), flag)
// with flag@+0x08, five const char*@+0x10..+0x30, std::string@+0x38, arg@+0x58,
// obj@+0x60, pmf@+0x68/+0x70.
void InvokeBoundCStrings_1408df850(char* b) {
    std::uint8_t flag = GB_FIELD(std::uint8_t, b, 0x8);
    std::uintptr_t fp = GB_FIELD(std::uintptr_t, b, 0x68);
    char* self = GB_FIELD(char*, b, 0x60) + GB_FIELD(std::int64_t, b, 0x70);
    Invoke7 fn = ResolvePmf(fp, self);
    // Constructed in order; on an exception the already built ones are destroyed.
    StrSlot slot[5];
    int built = 0;
    try {
        static constexpr std::uint32_t kOff[5] = {0x10, 0x18, 0x20, 0x28, 0x30};
        for (; built < 5; ++built) ConstructFromCStr(slot[built].get(), GB_FIELD(const char*, b, kOff[built]));
    } catch (...) {
        while (built > 0) slot[--built].get()->~basic_string();
        throw;
    }
    struct Destroy5 {
        StrSlot* s;
        ~Destroy5() {
            for (int i = 4; i >= 0; --i) s[i].get()->~basic_string();
        }
    } d5{slot};
    std::string s5(std::move(GB_FIELD(std::string, b, 0x38)));
    fn(self, GB_FIELD(std::uint64_t, b, 0x58), &s5, slot[4].get(), slot[3].get(), slot[2].get(),
       slot[1].get(), slot[0].get(), flag);
}
GB_HOOK(0x1408df850, gt::avatar::InvokeBoundCStrings_1408df850)

// 0x1408e6630: foreground flag (bit 5 of byte +0x37) of metadata record `index`
// in the vector returned by the std::function at owner+0xb0.
std::uint32_t IsForeground_1408e6630(std::uint32_t index, char* owner) {
    if (GB_FIELD(void*, owner, 0xc0) == nullptr) sub_140b99cb0();
    char* r = static_cast<char*>(GB_FIELD(VoidFn1, owner, 0xc8)(owner + 0xb0));
    MetaRecordVec* vec = GB_FIELD(MetaRecordVec*, r, 0x8);
    if (vec != nullptr) {
        std::uint8_t* begin = vec->begin;
        std::uint64_t i = index;
        if (i < RecordCount(begin, vec->end)) return (begin[i * 0x118 + 0x37] >> 5) & 1;
    }
    ThrowRuntimeError(GB_GP(const char, 0x140ccdc18));  // "Foreground metadata unavailable"
}
GB_HOOK(0x1408e6630, gt::avatar::IsForeground_1408e6630)

namespace {
struct CurlUrlGuard {
    void* url;
    ~CurlUrlGuard() { sub_140b0ba20(url); }
};

inline void AssignCurlString(std::string* dst, char* p) {
    std::uint64_t n = std::strlen(p);
    sub_140acf670(dst, 0, dst->size(), p, n);
}
}  // namespace

// 0x1408e66e0: validates the discovery URL: 1..4096 bytes, no control/space/DEL
// bytes, parseable by curl_url, scheme http/https, non-empty host, and no
// user, password or fragment.
void ValidateDiscoveryUrl_1408e66e0(const std::string* url) {
    std::uint64_t len = url->size();
    if (len == 0 || len > 0x1000) ThrowRuntimeError(GB_GP(const char, 0x140ccdc38));  // "Invalid discovery URL"
    const char* p = url->data();
    const char* end = p + len;
    do {
        std::uint8_t ch = static_cast<std::uint8_t>(*p);
        if (ch <= 0x20 || ch == 0x7f) ThrowRuntimeError(GB_GP(const char, 0x140ccdc38));
        ++p;
    } while (end != p);

    void* h = sub_140b0ba00();
    if (h == nullptr) ThrowRuntimeErrorAlt(GB_GP(const char, 0x140ccdc50));  // "Discovery URL allocation failed"
    CurlUrlGuard guard{h};
    if (sub_140b0c260(h, 0, url->data(), 0) != 0) ThrowRuntimeError(GB_GP(const char, 0x140ccdc38));

    const char* bad = GB_GP(const char, 0x140ccdc78);  // "Discovery requires an HTTP or HTTPS URL ..."
    std::string scheme;
    std::string host;
    char* part = nullptr;
    if (sub_140b0bc20(h, 1, &part, 0) != 0) {
        sub_140b08b00(part);
        ThrowRuntimeError(bad);
    }
    AssignCurlString(&scheme, part);
    sub_140b08b00(part);
    const char* sp = scheme.data();
    std::uint64_t sl = scheme.size();
    std::uint32_t head;
    if (sl == 4) {
        std::memcpy(&head, sp, 4);
        if (head != 0x70747468u) ThrowRuntimeError(bad);
    } else {
        if (sl != 5) ThrowRuntimeError(bad);
        std::memcpy(&head, sp, 4);
        if (head != 0x70747468u || sp[4] != 's') ThrowRuntimeError(bad);
    }
    part = nullptr;
    if (sub_140b0bc20(h, 5, &part, 0) != 0) {
        sub_140b08b00(part);
        ThrowRuntimeError(bad);
    }
    AssignCurlString(&host, part);
    sub_140b08b00(part);
    if (host.size() == 0) ThrowRuntimeError(bad);
    static constexpr std::int32_t kForbidden[3] = {2, 3, 9};  // user, password, fragment
    for (std::int32_t which : kForbidden) {
        part = nullptr;
        std::int32_t rc = sub_140b0bc20(h, which, &part, 0);
        sub_140b08b00(part);
        if (rc == 0) ThrowRuntimeError(bad);
    }
}
GB_HOOK(0x1408e66e0, gt::avatar::ValidateDiscoveryUrl_1408e66e0)

namespace {
// Owner of the freshly created 0x90-byte discovery HTTP state while the
// one-time curl_global_init runs; reproduces the unwind cleanup at 0x1408e6fb8.
struct StateCleanup {
    char* st;
    bool armed;
    ~StateCleanup() {
        if (!armed) return;
        if (GB_FIELD(std::uint64_t, st, 0x88) != 0) sub_140b99670();  // ~std::thread: joinable
        sub_140acf650(st + 0x50);
        sub_140acf650(st + 0x30);
        pthread_mutex_destroy(st + 0x20);
        sub_140acf650(st);
        sub_140af1ff0(st, 0x90);
    }
};
struct GuardAbort {
    bool armed;
    ~GuardAbort() {
        if (armed) sub_140af2480(GB_GP(void, 0x140df1190));
    }
};
}  // namespace

// 0x1408e6e70: *out = new discovery HTTP state {string@0, mutex@0x20, int@0x28,
// string@0x30, string@0x50, int@0x70, u64@0x78, bool@0x80, thread@0x88}; the first
// call runs curl_global_init(CURL_GLOBAL_ALL) once (guard 0x140df1190) and
// registers curl_global_cleanup with atexit.  Two empty stack std::string
// temporaries of the original are only destroyed (no observable effect).
void CreateDiscoveryHttp_1408e6e70(char** out) {
    char* st = static_cast<char*>(sub_140af2030(0x90));
    GB_FIELD(char*, st, 0x0) = st + 0x10;
    GB_FIELD(std::uint8_t, st, 0x10) = 0;
    GB_FIELD(std::uint64_t, st, 0x8) = 0;
    pthread_mutex_init(st + 0x20, nullptr);
    GB_FIELD(std::int32_t, st, 0x28) = 0;
    GB_FIELD(char*, st, 0x30) = st + 0x40;
    GB_FIELD(std::uint8_t, st, 0x40) = 0;
    GB_FIELD(std::uint64_t, st, 0x38) = 0;
    GB_FIELD(char*, st, 0x50) = st + 0x60;
    GB_FIELD(std::uint8_t, st, 0x60) = 0;
    GB_FIELD(std::uint64_t, st, 0x58) = 0;
    GB_FIELD(std::int32_t, st, 0x70) = 0;
    GB_FIELD(std::uint64_t, st, 0x78) = 0;
    GB_FIELD(std::uint8_t, st, 0x80) = 0;
    GB_FIELD(std::uint64_t, st, 0x88) = 0;
    if (GB_G(std::uint8_t, 0x140df1190) == 0 && sub_140af2500(GB_GP(void, 0x140df1190)) != 0) {
        StateCleanup cleanup{st, true};
        GuardAbort abort_guard{true};
        if (sub_140b08c70(3) != 0)
            ThrowRuntimeErrorAlt(GB_GP(const char, 0x140ccdcc8));  // "Discovery HTTP initialization failed"
        sub_140001460(reinterpret_cast<void*>(&sub_1408def10));
        abort_guard.armed = false;
        cleanup.armed = false;
        sub_140af2630(GB_GP(void, 0x140df1190));
    }
    *out = st;
}
GB_HOOK(0x1408e6e70, gt::avatar::CreateDiscoveryHttp_1408e6e70)

namespace {
// Shared part of 0x1408e7860 / 0x1408e7070: request stop (atomic flag +0x80),
// join the worker std::thread at +0x88, then under the mutex at +0x20 reset the
// result block {int@0x28, string@0x30, string@0x50, int@0x70} to a
// value-initialised temporary and bump the generation counter at +0x78.
void StopAndReset(char* st) {
    __atomic_exchange_n(reinterpret_cast<std::uint8_t*>(st + 0x80), static_cast<std::uint8_t>(1),
                        __ATOMIC_SEQ_CST);
    if (GB_FIELD(std::uint64_t, st, 0x88) != 0) sub_140ace5a0(st + 0x88);
    std::int32_t rc = pthread_mutex_lock(st + 0x20);
    if (rc != 0) sub_140b99eb0(rc);
    std::uint64_t gen = GB_FIELD(std::uint64_t, st, 0x78);
    {
        struct Result {
            std::int32_t code;
            std::string a;
            std::string b;
            std::int32_t extra;
        } tmp{};
        GB_FIELD(std::int32_t, st, 0x28) = 0;
        GB_FIELD(std::string, st, 0x30) = std::move(tmp.a);
        GB_FIELD(std::string, st, 0x50) = std::move(tmp.b);
        GB_FIELD(std::int32_t, st, 0x70) = tmp.extra;
    }
    GB_FIELD(std::uint64_t, st, 0x78) = gen + 1;
    pthread_mutex_unlock(st + 0x20);
}
}  // namespace

// 0x1408e6b00: same operation on the state object itself.
void StopDiscoveryHttpState_1408e6b00(char* st) { StopAndReset(st); }
GB_HOOK(0x1408e6b00, gt::avatar::StopDiscoveryHttpState_1408e6b00)

// 0x1408e7860: stop the discovery HTTP worker and clear its result.
void StopDiscoveryHttp_1408e7860(char** holder) { StopAndReset(*holder); }
GB_HOOK(0x1408e7860, gt::avatar::StopDiscoveryHttp_1408e7860)

// 0x1408e7070: ~unique_ptr of the discovery HTTP state: stop/reset, then (if the
// pointer is still set) ~state (terminate if the thread is joinable) and delete.
void DestroyDiscoveryHttp_1408e7070(char** holder) {
    StopAndReset(*holder);
    char* st = *holder;
    if (st == nullptr) return;
    if (GB_FIELD(std::uint64_t, st, 0x88) != 0) sub_140b99670();
    FreeSsoString(st + 0x50);
    FreeSsoString(st + 0x30);
    pthread_mutex_destroy(st + 0x20);
    FreeSsoString(st);
    sub_140af1ff0(st, 0x90);
}
GB_HOOK(0x1408e7070, gt::avatar::DestroyDiscoveryHttp_1408e7070)

namespace {
struct StateUptr {  // std::unique_ptr<std::thread::_State>
    void* p;
    ~StateUptr() {
        if (p != nullptr) GB_VCALL(void(void*), p, 0x8)(p);
    }
};
struct MutexUnlock {
    void* m;
    ~MutexUnlock() { pthread_mutex_unlock(m); }
};
}  // namespace

// 0x1408e7320: start a discovery download: stop/reset the previous worker,
// validate the URL, set state 1 under the mutex, clear the stop flag and start
// std::thread(&sub_1408e7a70, state, generation, std::move(url), "", "", "", "",
// "", true).  If allocation or thread start throws: state 3, message
// "Asset download could not start." under the mutex, rethrow.
void StartDiscovery_1408e7320(char** holder, std::string* url) {
    StopAndReset(*holder);
    sub_1408e66e0(url);
    char* mtx = *holder + 0x20;
    std::int32_t rc = pthread_mutex_lock(mtx);
    if (rc != 0) sub_140b99eb0(rc);
    GB_FIELD(std::int32_t, *holder, 0x28) = 1;
    std::uint64_t gen = GB_FIELD(std::uint64_t, *holder, 0x78);
    pthread_mutex_unlock(mtx);
    __atomic_exchange_n(reinterpret_cast<std::uint8_t*>(*holder + 0x80), static_cast<std::uint8_t>(rc),
                        __ATOMIC_SEQ_CST);
    char* owner = *holder;
    std::uint64_t tid = 0;
    try {
        char* impl = static_cast<char*>(sub_140af2030(0x78));
        // std::thread::_State_impl<_Invoker<tuple<pmf, State*, u64, string, 5 x const char*, bool>>>
        const char* empty = GB_GP(const char, 0x140ccdced);
        GB_FIELD(std::uint8_t, impl, 0x8) = 1;
        GB_FIELD(void*, impl, 0x0) = GB_GP(void, 0x140cce140);
        GB_FIELD(const char*, impl, 0x10) = empty;
        GB_FIELD(const char*, impl, 0x18) = empty;
        GB_FIELD(const char*, impl, 0x20) = empty;
        GB_FIELD(const char*, impl, 0x28) = empty;
        GB_FIELD(const char*, impl, 0x30) = empty;
        new (impl + 0x38) std::string(std::move(*url));
        GB_FIELD(std::uint64_t, impl, 0x58) = gen;
        GB_FIELD(char*, impl, 0x60) = owner;
        GB_FIELD(void*, impl, 0x68) = reinterpret_cast<void*>(GB_GP(char, 0x1408e7a70));
        GB_FIELD(std::uint64_t, impl, 0x70) = 0;
        StateUptr up{impl};
        sub_140ace540(&tid, &up, GB_GP(void, 0x1405d8de0));
    } catch (...) {
        sub_140b80cd0(*holder + 0x20);
        MutexUnlock unlock{*holder + 0x20};
        GB_FIELD(std::int32_t, *holder, 0x28) = 3;
        sub_140ad1160(*holder + 0x50, GB_GP(const char, 0x140ccdcf0));  // "Asset download could not start."
        throw;
    }
    char* st = *holder;
    if (GB_FIELD(std::uint64_t, st, 0x88) != 0) sub_140b99670();  // thread move-assign onto joinable
    GB_FIELD(std::uint64_t, st, 0x88) = tid;
}
GB_HOOK(0x1408e7320, gt::avatar::StartDiscovery_1408e7320)

}  // namespace gt::avatar
