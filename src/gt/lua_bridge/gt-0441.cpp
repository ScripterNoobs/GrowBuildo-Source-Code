// Batch gt-0441 (index 440): gt_laser_test::Client Lua request helpers at
// 0x140735660..0x140740a32 (nameplate / tile field validation, std::function
// managers and invokers of the Client constructor lambdas, request dispatch,
// item scalar field readers, extension packet builder).
//
// Translated from the disassembly (out/cache/text.dis) with the ida-full
// Hex-Rays output used for structure.  Exception paths reproduce the original
// landing pads (free the exception object when its constructor throws, destroy
// temporaries, destroy partially copied std::function members).
//
// The large Lua request parsers of this batch (costume, nameplate, motion,
// particle, beam, network dispatch bodies) are not converted here; see the
// batch manifest.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_440_types.hpp"

using gt::b440::FnManager;
using gt::b440::RawByteVector;
using gt::b440::RawFunction;
using gt::b440::RawString;
using gt::b440::StrView;
using gt::b440::StrViewList;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void* sub_140af2030(std::uint64_t size);                          // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
[[noreturn]] void sub_140b83300(bool valueless);                  // std::__throw_bad_variant_access(bool)
void sub_140ac6080(void* self, const char* msg);                  // invalid_argument(const char*)
void sub_140ac60b0(void* self, const void* str);                  // invalid_argument(const string&)
void sub_140ac61e0(void* self);                                   // ~invalid_argument
void sub_140abd6b0(void* self, const void* str);                  // runtime_error(const string&)
void sub_140abd840(void* self);                                   // ~runtime_error
void sub_140aa9330(void* self, const char* msg);                  // out_of_range(const char*)
void sub_140aa9490(void* self);                                   // ~out_of_range
void sub_140acf650(void* str);                                    // basic_string::_M_dispose
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // basic_string::_M_create
void* sub_140075c40(void* str, const char* s, void* alloc);       // basic_string(const char*, const alloc&)
void* sub_140085a30(void* result, const char* lhs, const void* rhs);  // operator+(const char*, const string&)
void* sub_140aec260(void* node);                                  // _Rb_tree_increment

// original code
std::uint64_t sub_140739550(void* result, void* obj, StrView* name, std::uint64_t id, void* value);
std::uint64_t sub_140739fd0(void* result, void* obj, void* obj_10, StrView* name, std::uint64_t id,
                            void* value);
std::uint64_t sub_14073b370(void* result, void* obj, StrView* name, std::uint64_t id, void* value);
std::uint64_t sub_14073ee80(void* result, void* obj, void* obj_10, StrView* name, std::uint64_t id,
                            void* value);
void sub_1406324a0(void* dst, const void* src);  // copy of a 0x60-byte member (3 x std::function)
void sub_140632440(void* p);                     // destructor of that member
std::uint64_t sub_1406d92b0(void* a, void* b, std::uint64_t c);
std::uint64_t sub_140ae9920(void* self);
void sub_1406d9640(void* a, void* b, std::uint64_t c);
void sub_1409391d0(void* a, std::uint64_t b);
void sub_14073e4a0(void* a, const RawString* name);
std::int32_t sub_1406334d0(const StrView* a, const StrView* b);  // string_view compare
void* sub_140666010(void* value, const void* key);               // Value object field lookup
}

namespace {

template <class T>
inline T& F(const void* p, std::uintptr_t off) {
    return GB_FIELD(T, p, off);
}

template <class T>
inline T LoadU(const void* p) {
    T v;
    std::memcpy(&v, p, sizeof v);
    return v;
}

// throw std::invalid_argument(std::string(prefix) + key)
[[noreturn]] void ThrowUnknownField(const char* prefix, const void* key) {
    void* ex = sub_140af2120(16);
    RawString tmp;
    try {
        sub_140085a30(&tmp, prefix, key);
    } catch (...) {
        sub_140af2410(ex);
        throw;
    }
    try {
        sub_140ac60b0(ex, &tmp);
    } catch (...) {
        sub_140acf650(&tmp);
        sub_140af2410(ex);
        throw;
    }
    sub_140acf650(&tmp);
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    try {
        sub_140ac6080(ex, msg);
    } catch (...) {
        sub_140af2410(ex);
        throw;
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* ex = sub_140af2120(16);
    try {
        sub_140aa9330(ex, msg);
    } catch (...) {
        sub_140af2410(ex);
        throw;
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// Every key of the std::map<std::string, Value> at `map` must be one of `allowed`.
void CheckKnownFields(std::uint8_t* map, const StrViewList* allowed, const char* prefix) {
    std::uint8_t* node = F<std::uint8_t*>(map, 0x18);
    std::uint8_t* header = map + 0x8;
    const StrView* first = allowed->begin;
    if (header == node) return;
    const StrView* last = first + allowed->count;
    do {
        if (last == first) ThrowUnknownField(prefix, node + 0x20);
        std::uint64_t len = F<std::uint64_t>(node, 0x28);
        const char* data = F<const char*>(node, 0x20);
        const StrView* it = first;
        for (;;) {
            if (it->len == len) {
                if (len == 0 || std::memcmp(it->ptr, data, len) == 0) break;
            }
            ++it;
            if (last == it) ThrowUnknownField(prefix, node + 0x20);
        }
        node = static_cast<std::uint8_t*>(sub_140aec260(node));
    } while (header != node);
}

// std::function member copy (op 2 = clone) as inlined by the original.
inline void CopyFunction(RawFunction* dst, const RawFunction* src) {
    FnManager m = src->manager;
    dst->manager = nullptr;
    dst->invoker = nullptr;
    dst->functor[0] = nullptr;
    dst->functor[1] = nullptr;
    if (m != nullptr) {
        m(dst, src, 2);
        dst->manager = src->manager;
        dst->invoker = src->invoker;
    }
}

inline void DestroyFunction(RawFunction* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

// Heap clone of a 0x120-byte Client lambda capture (_M_init_functor / _M_clone).
void CloneCapture(void** dst, const std::uint8_t* src) {
    std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(0x120));
    try {
        sub_1406324a0(p, src);
    } catch (...) {
        sub_140af1ff0(p, 0x120);
        throw;
    }
    try {
        sub_1406324a0(p + 0x60, src + 0x60);
    } catch (...) {
        sub_140632440(p);
        sub_140af1ff0(p, 0x120);
        throw;
    }
    RawFunction* f0 = reinterpret_cast<RawFunction*>(p + 0xc0);
    RawFunction* f1 = reinterpret_cast<RawFunction*>(p + 0xe0);
    RawFunction* f2 = reinterpret_cast<RawFunction*>(p + 0x100);
    int done = 0;
    try {
        CopyFunction(f0, reinterpret_cast<const RawFunction*>(src + 0xc0));
        done = 1;
        CopyFunction(f1, reinterpret_cast<const RawFunction*>(src + 0xe0));
        done = 2;
        CopyFunction(f2, reinterpret_cast<const RawFunction*>(src + 0x100));
    } catch (...) {
        if (done >= 2) DestroyFunction(f2);
        if (done >= 1) DestroyFunction(f1);
        DestroyFunction(f0);
        sub_140632440(p + 0x60);
        sub_140632440(p);
        sub_140af1ff0(p, 0x120);
        throw;
    }
    *dst = p;
}

bool CaptureManager(void** dst, void* const* src, int op, const void* ti) {
    if (op == 0) {
        *dst = const_cast<void*>(ti);
        return false;
    }
    if (op == 1) {
        *dst = *src;
    } else if (op == 2) {
        CloneCapture(dst, static_cast<const std::uint8_t*>(*src));
    } else if (op == 3) {
        std::uint8_t* p = static_cast<std::uint8_t*>(*dst);
        if (p != nullptr) {
            sub_140632440(p + 0xc0);
            sub_140632440(p + 0x60);
            sub_140632440(p);
            sub_140af1ff0(p, 0x120);
        }
    }
    return false;
}

// Copy `len` bytes of a std::map<uint32_t, std::string> value into `out`
// (inlined basic_string copy constructor).
RawString* CopyStringInto(RawString* out, const char* src, std::uint64_t len) {
    char* d = out->buf;
    out->ptr = d;
    std::uint64_t cap = len;
    if (len > 0xf) {
        d = sub_140ad2550(out, &cap, 0);
        out->ptr = d;
        out->cap = cap;
        if (cap == 0) {
            *d = *src;
            out->len = cap;
            return out;
        }
        std::uint64_t n = cap + 1;
        if (n == 0) {
            out->len = ~std::uint64_t{0};
            return out;
        }
        std::memcpy(d, src, n);
        out->len = cap;
        return out;
    }
    if (len == 0) {
        *d = *src;
        out->len = cap;
        return out;
    }
    std::memcpy(d, src, len + 1);
    out->len = cap;
    return out;
}

RawString* MapStringLookup(RawString* out, std::uint8_t* obj, std::uint32_t key) {
    std::uint8_t* node = F<std::uint8_t*>(obj, 0xf8);
    if (node != nullptr) {
        std::uint8_t* header = obj + 0xf0;
        std::uint8_t* found = header;
        do {
            if (F<std::uint32_t>(node, 0x20) < key) {
                node = F<std::uint8_t*>(node, 0x18);
            } else {
                found = node;
                node = F<std::uint8_t*>(node, 0x10);
            }
        } while (node != nullptr);
        if (header != found && key >= F<std::uint32_t>(found, 0x20)) {
            return CopyStringInto(out, F<const char*>(found, 0x28), F<std::uint64_t>(found, 0x30));
        }
    }
    out->buf[0] = 0;
    out->ptr = out->buf;
    out->len = 0;
    return out;
}

using LambdaInvoker = void* (*)(void* result, void* functor, StrView* name, std::uint64_t* id,
                                void* value);

inline void* CallFunction(std::uint8_t* fn, void* result, StrView name, std::uint64_t id,
                          void* value) {
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    return F<LambdaInvoker>(fn, 0x18)(result, fn, &name, &id, value);
}

}  // namespace

namespace gt::lua_bridge {

// 0x1407378d0: reject unknown keys of a nameplate request table.
void CheckNameplateRequestFields(std::uint8_t* map, const StrViewList* allowed) {
    CheckKnownFields(map, allowed, GB_GP(const char, 0x140ca1990));  // "unknown nameplate request field: "
}

// 0x140739e90: std::function invoker -> particle request lambda (0x140739550).
void* InvokeParticleRequest(void* result, void** functor, const StrView* name, const std::uint64_t* id,
                            void* value) {
    void* obj = *functor;
    StrView copy = *name;
    sub_140739550(result, obj, &copy, *id, value);
    return result;
}

// 0x140739ed0: reject unknown keys of a tile request table.
void CheckTileFields(std::uint8_t* map, const StrViewList* allowed) {
    CheckKnownFields(map, allowed, GB_GP(const char, 0x140ca1e3e));  // "unknown tile field: "
}

// 0x14073b330: std::function invoker -> nameplate request lambda (0x140739fd0).
void* InvokeNameplateRequest(void* result, void** functor, const StrView* name, const std::uint64_t* id,
                             void* value) {
    std::uint8_t* obj = static_cast<std::uint8_t*>(*functor);
    StrView copy = *name;
    sub_140739fd0(result, obj, obj + 0x10, &copy, *id, value);
    return result;
}

// 0x14073cb10: std::function invoker -> motion request lambda (0x14073b370).
void* InvokeMotionRequest(void* result, void** functor, const StrView* name, const std::uint64_t* id,
                          void* value) {
    void* obj = *functor;
    StrView copy = *name;
    sub_14073b370(result, obj, &copy, *id, value);
    return result;
}

// 0x14073cb80: _Function_handler manager of Client::Client lambda(NetworkSendRequest const&)#1
// (locally stored, pointer-sized functor).
bool NetworkSendLambdaManager(void** dst, void** src, int op) {
    if (op == 0) {
        *dst = GB_GP(void, 0x140ca35e0);
        return false;
    }
    if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        *dst = *src;
    }
    return false;
}

// 0x14073cbc0 / 0x14073ce90 / 0x14073d160: heap clone of the 0x120-byte captures.
void CloneCaptureA(void** dst, const std::uint8_t* src) { CloneCapture(dst, src); }
void CloneCaptureB(void** dst, const std::uint8_t* src) { CloneCapture(dst, src); }
void CloneCaptureC(void** dst, const std::uint8_t* src) { CloneCapture(dst, src); }

// 0x14073cdf0: manager of lambda(std::string_view, unsigned long long, gt::lua::Value const&)#1
bool RequestLambdaManagerA(void** dst, void* const* src, int op) {
    return CaptureManager(dst, src, op, GB_GP(void, 0x140ca35d0));
}
// 0x14073d0c0: manager of the second request lambda (typeinfo 0x140ca35c0)
bool RequestLambdaManagerB(void** dst, void* const* src, int op) {
    return CaptureManager(dst, src, op, GB_GP(void, 0x140ca35c0));
}
// 0x14073d390: manager of Client::Client lambda(void)#1 (typeinfo 0x140ca35b0)
bool VoidLambdaManager(void** dst, void* const* src, int op) {
    return CaptureManager(dst, src, op, GB_GP(void, 0x140ca35b0));
}

// 0x14073d430: forwarding invoker -> 0x1406d92b0(cap[0], cap + 0x10, *arg).
std::uint64_t ForwardCapture(void** functor, std::uint64_t* arg) {
    std::uint8_t* cap = static_cast<std::uint8_t*>(*functor);
    return sub_1406d92b0(F<void*>(cap, 0), cap + 0x10, *arg);
}

// 0x14073d640: destructor: install vtable 0x140ca36d0, run the base destructor.
std::uint64_t DestroyWithBase(void** self) {
    *self = GB_GP(void, 0x140ca36d0);
    return sub_140ae9920(self);
}

// 0x14073e090: route a Lua request to the dialog, tile or default handler.
void* DispatchRequest(void* result, std::uint8_t** handlers_p, const StrView* name, const std::uint64_t* id_p,
                      std::uint8_t* value) {
    std::uint64_t id = *id_p;
    std::uint64_t n = name->len;
    std::uint8_t* h = *handlers_p;
    const char* s = name->ptr;

    if (n <= 6) {
        if (n == 6 && LoadU<std::uint32_t>(s) == 0x732e6975u && LoadU<std::uint16_t>(s + 4) == 0x7465u)
            goto ui_handle;  // "ui.set"
        goto fallback;
    }
    if (LoadU<std::uint32_t>(s) == 0x6c616964u && LoadU<std::uint32_t>(s + 3) == 0x2e676f6cu)  // "dialog."
        return CallFunction(h + 0x0, result, StrView{n, s}, id, value);
    if (n == 0xb) {
        if (LoadU<std::uint64_t>(s) == 0x742e7265646e6572ull && LoadU<std::uint32_t>(s + 7) == 0x656c6974u)
            goto tiles;  // "render.tile"
        goto fallback;
    }
    if (n == 0x11) {
        if (((LoadU<std::uint64_t>(s) ^ 0x772e7265646e6572ull) |
             (LoadU<std::uint64_t>(s + 8) ^ 0x6165625f646c726full)) == 0 &&
            static_cast<std::uint8_t>(s[16]) == 0x6d)
            goto tiles;  // "render.world_beam"
        goto fallback;
    }
    if (n == 0x10) {
        if (((LoadU<std::uint64_t>(s) ^ 0x2e73636973796870ull) |
             (LoadU<std::uint64_t>(s + 8) ^ 0x6d726f6674616c70ull)) == 0)
            goto tiles;  // "physics.platform"
        goto fallback;
    }
    if (n != 0xa) goto fallback;
    {
        StrView lhs{n, s};
        StrView rhs{0xa, GB_GP(const char, 0x140ca2adf)};  // "ui.destroy"
        if (sub_1406334d0(&lhs, &rhs) != 0) goto fallback;
    }

ui_handle: {
    std::uint8_t t = value[0x30];
    if (t != 6) sub_140b83300(static_cast<std::uint8_t>(t + 1) == 0);
    RawString key;
    std::uint8_t alloc;
    sub_140075c40(&key, GB_GP(const char, 0x140ca2aea), &alloc);  // "handle"
    std::int64_t handle;
    try {
        std::uint8_t* v = static_cast<std::uint8_t*>(sub_140666010(value, &key));
        std::uint8_t t2 = v[0x30];
        if (t2 != 2) sub_140b83300(static_cast<std::uint8_t>(t2 + 1) == 0);
        handle = F<std::int64_t>(v, 0);
    } catch (...) {
        sub_140acf650(&key);
        throw;
    }
    sub_140acf650(&key);
    if (static_cast<std::uint64_t>(handle) + 0xffffff0000000000ull > 0xffffeffffffffffull) goto fallback;
}

tiles:
    return CallFunction(h + 0x60, result, StrView{n, s}, id, value);

fallback:
    return CallFunction(h + 0xc0, result, StrView{n, s}, id, value);
}

// 0x14073e440: throw std::runtime_error(msg) unless `ok`.
void RequireOrThrow(bool ok, const void* msg) {
    if (ok) return;
    void* ex = sub_140af2120(16);
    try {
        sub_140abd6b0(ex, msg);
    } catch (...) {
        sub_140af2410(ex);
        throw;
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// 0x14073e680
void StartLaserAnimation(std::uint8_t* self, std::uint64_t arg) {
    sub_1406d9640(F<void*>(self, 0), F<void*>(self, 0x58), arg);
    sub_1409391d0(self + 0x48, arg);
    RawString name;
    name.ptr = name.buf;
    std::memcpy(name.buf, "laser animation", 16);
    name.len = 0xf;
    try {
        sub_14073e4a0(self + 0x48, &name);
    } catch (...) {
        sub_140acf650(&name);
        throw;
    }
    if (name.ptr != name.buf) sub_140af1ff0(name.ptr, name.cap + 1);
}

// 0x14073e870 / 0x14073e880: 32-bit field accessors.
std::uint32_t LoadU32(const std::uint32_t* p) { return *p; }
void StoreU32(std::uint32_t* p, std::uint32_t v) { *p = v; }

// 0x14073e890 / 0x14073e8a0: field +0x0c of the object at +0x38.
std::uint32_t GetHeaderValue0C(const std::uint8_t* self) { return F<std::uint32_t>(F<std::uint8_t*>(self, 0x38), 0xc); }
std::uint8_t* SetHeaderValue0C(std::uint8_t* self, std::uint32_t v) {
    std::uint8_t* hdr = F<std::uint8_t*>(self, 0x38);
    F<std::uint32_t>(hdr, 0xc) = v;
    return hdr;
}

// 0x14073e8b0: vector<uint8_t>{ int32 tag, bytes of str, trailing 0 }.
RawByteVector* MakeTaggedBytes(RawByteVector* out, std::int32_t tag, const RawString* str) {
    std::uint64_t n = str->len;
    std::uint64_t size = n + 5;
    if (static_cast<std::int64_t>(size) < 0) sub_140b99a30(GB_GP(const char, 0x140ca2b18));
    std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(size));
    out->begin = p;
    out->cap = p + size;
    std::memset(p, 0, size);
    out->end = p + size;
    const char* src = str->ptr;
    std::memcpy(p, &tag, 4);
    if (n > 1) {
        std::memmove(p + 4, src, n);
    } else if (n == 1) {
        p[4] = static_cast<std::uint8_t>(*src);
    }
    return out;
}

// 0x14073e940: constructor.
std::uint8_t* InitPacketObject(std::uint8_t* self) {
    F<std::uint64_t>(self, 0x0) = 0;
    F<std::uint64_t>(self, 0x8) = 0;
    F<std::uint64_t>(self, 0x30) = 0;
    F<std::uint8_t*>(self, 0x38) = self;
    F<std::uint64_t>(self, 0x40) = 0;
    F<std::uint64_t>(self, 0x48) = 0;
    F<std::uint64_t>(self, 0x50) = 0;
    F<std::uint8_t>(self, 0xc) = 8;
    F<std::uint64_t>(self, 0x10) = 0;
    F<std::uint64_t>(self, 0x18) = 0;
    F<std::uint64_t>(self, 0x20) = 0;
    F<std::uint64_t>(self, 0x28) = 0;
    return self;
}

// 0x14073e980: serialize {int32 4, 0x38-byte header, extension bytes}.
RawByteVector* SerializeWithExtension(RawByteVector* out, const std::uint8_t* obj) {
    const std::uint8_t* hdr = F<std::uint8_t*>(obj, 0x38);
    std::uint64_t size;
    if ((hdr[0xc] & 8) != 0) {
        std::uint32_t ext = F<std::uint32_t>(hdr, 0x34);
        if (static_cast<std::uint64_t>(F<std::uint8_t*>(obj, 0x48) - F<std::uint8_t*>(obj, 0x40)) != ext)
            ThrowInvalidArgument(GB_GP(const char, 0x140ca2b50));  // "Extension flag/length mismatch"
        size = static_cast<std::uint32_t>(ext + 0x3d);
        if (size == 0) {
            // Original: zero the result, store through a null pointer, ud2.
            out->cap = nullptr;
            out->begin = nullptr;
            out->end = nullptr;
            *reinterpret_cast<volatile std::uint8_t*>(
                static_cast<std::uintptr_t>(static_cast<std::uint32_t>(ext + 0x3d))) = 0;
            __builtin_trap();
        }
    } else {
        if (F<std::uint8_t*>(obj, 0x40) != F<std::uint8_t*>(obj, 0x48))
            ThrowInvalidArgument(GB_GP(const char, 0x140ca2b50));
        size = 0x3d;
    }
    std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(size));
    out->begin = p;
    out->cap = p + size;
    std::memset(p, 0, size);
    out->end = p + size;
    F<std::uint32_t>(p, 0) = 4;
    std::memcpy(p + 4, F<std::uint8_t*>(obj, 0x38), 0x38);
    const std::uint8_t* ext_begin = F<std::uint8_t*>(obj, 0x40);
    std::int64_t ext_len = F<std::uint8_t*>(obj, 0x48) - ext_begin;
    if (ext_len > 1) {
        std::memmove(p + 0x3c, ext_begin, static_cast<std::uint64_t>(ext_len));
    } else if (ext_len == 1) {
        p[0x3c] = *ext_begin;
    }
    return out;
}

// 0x14073eab0: item ids 4822, 4824, 4826, 4828.
bool IsLaserItemId(std::uint32_t id) {
    if (((id - 0x12d6u) & 0xfffffffbu) == 0) return true;
    return (id | 4u) == 0x12dcu;
}

// 0x14073ead0 / 0x14073eb40 / 0x14073eba0: little-endian reads from a 0xe8-byte item record.
std::uint32_t ItemFieldU16(const std::uint8_t* rec, std::uint64_t off) {
    if (off > 0xe6) ThrowOutOfRange(GB_GP(const char, 0x140ca2b6f));  // "Item scalar field"
    return (static_cast<std::uint32_t>(rec[off + 1]) << 8) | rec[off];
}
std::uint32_t ItemFieldU8(const std::uint8_t* rec, std::uint64_t off) {
    if (off > 0xe7) ThrowOutOfRange(GB_GP(const char, 0x140ca2b6f));
    return rec[off];
}
std::uint32_t ItemFieldU32(const std::uint8_t* rec, std::uint64_t off) {
    if (off > 0xe4) ThrowOutOfRange(GB_GP(const char, 0x140ca2b6f));
    std::uint32_t v = (static_cast<std::uint32_t>(rec[off + 2]) << 16) | (static_cast<std::uint32_t>(rec[off + 1]) << 8);
    v |= rec[off];
    return (static_cast<std::uint32_t>(rec[off + 3]) << 24) | v;
}

// 0x14073ec30: copy of the string mapped to `key` in the map at +0xf0 (empty if absent).
RawString* StringForKey(RawString* out, std::uint8_t* obj, std::uint32_t key) {
    return MapStringLookup(out, obj, key);
}
// 0x14073ed60: same with key 0x18.
RawString* StringForKey18(RawString* out, std::uint8_t* obj) { return MapStringLookup(out, obj, 0x18); }

// 0x140740370: std::function invoker -> beam/object request lambda (0x14073ee80).
void* InvokeObjectRequest(void* result, void** functor, const StrView* name, const std::uint64_t* id,
                          void* value) {
    std::uint8_t* obj = static_cast<std::uint8_t*>(*functor);
    StrView copy = *name;
    sub_14073ee80(result, obj, obj + 0x10, &copy, *id, value);
    return result;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x1407378d0, gt::lua_bridge::CheckNameplateRequestFields)
GB_HOOK(0x140739e90, gt::lua_bridge::InvokeParticleRequest)
GB_HOOK(0x140739ed0, gt::lua_bridge::CheckTileFields)
GB_HOOK(0x14073b330, gt::lua_bridge::InvokeNameplateRequest)
GB_HOOK(0x14073cb10, gt::lua_bridge::InvokeMotionRequest)
GB_HOOK(0x14073cb80, gt::lua_bridge::NetworkSendLambdaManager)
GB_HOOK(0x14073cbc0, gt::lua_bridge::CloneCaptureA)
GB_HOOK(0x14073cdf0, gt::lua_bridge::RequestLambdaManagerA)
GB_HOOK(0x14073ce90, gt::lua_bridge::CloneCaptureB)
GB_HOOK(0x14073d0c0, gt::lua_bridge::RequestLambdaManagerB)
GB_HOOK(0x14073d160, gt::lua_bridge::CloneCaptureC)
GB_HOOK(0x14073d390, gt::lua_bridge::VoidLambdaManager)
GB_HOOK(0x14073d430, gt::lua_bridge::ForwardCapture)
GB_HOOK(0x14073d640, gt::lua_bridge::DestroyWithBase)
GB_HOOK(0x14073e090, gt::lua_bridge::DispatchRequest)
GB_HOOK(0x14073e440, gt::lua_bridge::RequireOrThrow)
GB_HOOK(0x14073e680, gt::lua_bridge::StartLaserAnimation)
// 0x14073e870 not hooked: 3-byte entry, --check cannot patch
// 0x14073e880 not hooked: 3-byte entry, --check cannot patch
// GB_HOOK(0x14073e890, gt::lua_bridge::GetHeaderValue0C)  // wave15: already hooked by src/gt/pilot/pilot.cpp
// GB_HOOK(0x14073e8a0, gt::lua_bridge::SetHeaderValue0C)  // wave15: already hooked by src/gt/pilot/pilot.cpp
GB_HOOK(0x14073e8b0, gt::lua_bridge::MakeTaggedBytes)
GB_HOOK(0x14073e940, gt::lua_bridge::InitPacketObject)
GB_HOOK(0x14073e980, gt::lua_bridge::SerializeWithExtension)
// GB_HOOK(0x14073eab0, gt::lua_bridge::IsLaserItemId)  // wave15: already hooked by src/gt/pilot/pilot.cpp (IsIdInSetC)
GB_HOOK(0x14073ead0, gt::lua_bridge::ItemFieldU16)
GB_HOOK(0x14073eb40, gt::lua_bridge::ItemFieldU8)
GB_HOOK(0x14073eba0, gt::lua_bridge::ItemFieldU32)
GB_HOOK(0x14073ec30, gt::lua_bridge::StringForKey)
GB_HOOK(0x14073ed60, gt::lua_bridge::StringForKey18)
GB_HOOK(0x140740370, gt::lua_bridge::InvokeObjectRequest)
