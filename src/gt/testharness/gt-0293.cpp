// Batch gt-0293 (index 292): gt-app functions at 0x140431690..0x140437be0.
//
// Native test harness support code:
//  * 0x140431690 .. 0x140431900  std::function invokers of lambdas that read
//    the application singleton (*[0x140d04b70], 0x115f0 bytes, ctor
//    sub_1400111d0) or poke the world-view object;
//  * 0x1404319d0 / 0x140431c20 / 0x140432220  atexit destructors of harness
//    globals (boost::signals2 connection disconnect, weak_ptr release,
//    std::string / std::vector<std::string> teardown);
//  * 0x140431ec0 / 0x140432160  reset lambdas (connection disconnect + member
//    resets of the large app object);
//  * 0x1404323f0 .. 0x140437be0  variant-packet serialisation into
//    std::vector<uint8_t>, the harness event log (global
//    std::vector<std::string> at *[0x140d04af0]+0x20, cursor at +0x38) and
//    its "expected ... got ... [ev: ...]" messages, and test-case
//    registration (record handed to sub_140451b60).
//
// Translated from the ida-full Hex-Rays output, cross-checked against
// out/cache/text.dis.  The two large live-scenario drivers of this batch
// (0x14042dcc0, 0x14042f280) are not part of this file (see manifest).
// The inline std::string / std::vector code below throws through the ORIGINAL
// std::__throw_length_error (0x140b99a30) and std::__throw_logic_error
// (0x140b99940); these names are not in work/runtime_symbols.tsv, so bind
// them by asm label before any libstdc++ header declares them.
namespace std {
[[noreturn]] void __throw_length_error(const char*) __asm__("sub_140b99a30");
[[noreturn]] void __throw_logic_error(const char*) __asm__("sub_140b99940");
}  // namespace std

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>
#include <string>
#include <utility>
#include <vector>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_292_types.hpp"

using gt::testharness::b292::ArgsCapture;
using gt::testharness::b292::BytesCapture;
using gt::testharness::b292::FnManager;
using gt::testharness::b292::GcLock;
using gt::testharness::b292::IdTextFlag;
using gt::testharness::b292::RawFunction;
using gt::testharness::b292::RawVec8;
using gt::testharness::b292::SpVoid;
using gt::testharness::b292::TestCase;
using gt::testharness::b292::VariantValue;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
void sub_140001a90(void* ctrl);                           // _Sp_counted_base::_M_release
void sub_1400014a0(void* ctrl);                           // _Sp_counted_base::_M_destroy (default)
void sub_140acf650(void* str);                            // std::string::_M_dispose
void sub_140ad2440(void* dst, const void* src);           // std::string::_M_assign
void sub_140075c40(void* str, const char* s, void* alloc);  // std::string(const char*, const allocator&)
void sub_140001770(std::string* out, std::uint32_t v);    // std::to_string(unsigned)
void sub_140001520(std::string* out, std::int32_t v);     // std::to_string(int)

// original code
void sub_1400111d0(void* app);                            // application object constructor
void sub_1400888e0(void* body, GcLock* lock);             // connection_body::dec_slot_refcount
void sub_140b6df20(GcLock* lock);                         // ~auto_buffer (landing pad)
void sub_140001bd0(GcLock* lock);                         // ~garbage_collecting_lock (landing pad)
void sub_140006e40(void* p);
void sub_1405f1340(void* p);
std::int32_t sub_1405bf190();
void sub_1405f3ae0(void* p, std::int32_t a, std::int32_t b, std::int32_t c, std::int32_t d);
std::int32_t sub_1400eeb70();
void sub_1403c5240(void* p);
void sub_1405f0550(void* p);
void sub_14039eef0(void* p);
void sub_1402dc080(void* p);
void sub_1402af2d0(void* p, std::uint64_t a, std::uint64_t b, std::uint64_t c);
void sub_140105c90(void* p);
std::uint64_t sub_1400032c0(void* p);
void sub_1402fa4f0(void* p);
void sub_1402d2350(void* p);
void sub_14006d8d0(void* p);
std::uint64_t sub_140001e60(void* p);
void sub_14016d9a0(RawVec8* v, std::uint8_t b);           // vector<uint8_t>::_M_realloc_append
void* sub_14016d420(RawVec8* v, std::uint8_t* pos, const char* first, const char* last);  // _M_range_insert
std::uint8_t* sub_1404323f0(RawVec8* out, std::uint8_t index, const VariantValue* v);
std::uint32_t sub_140433f20(const std::string* s);
std::string* sub_140433ff0(std::string* out);
void sub_14008a470(void* vec, const std::string* s);      // vector<string>::_M_realloc_append(const&)
void sub_140451b60(TestCase* tc);
void* sub_1405cfad0(void* db, const void* key);    // VariantDB::GetVar
RawVec8* sub_140433dd0(RawVec8* out, const std::string* name, void* args);
void sub_140433be0(void* p, std::int32_t a, std::int32_t b, RawVec8* bytes);
void sub_14044d3f0(void* vec, void* init_list);           // vector<VariantValue>(initializer_list)

// lambda managers / invokers (original)
bool sub_140448000(void* dst, const void* src, int op);
void sub_140448170();
bool sub_14044d650(void* dst, const void* src, int op);
void sub_140448190();
}

namespace gt::testharness {
namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

// ---------------------------------------------------------------------------
// App singleton through the original refptr slot (0x140d04b70 -> 0x140dec030).
struct AppAllocGuard {
    void* p;
    ~AppAllocGuard() {
        if (p != nullptr) sub_140af1ff0(p, 0x115f0);
    }
};
inline char* AppSingleton() {
    void** slot = GB_G(void**, 0x140d04b70);
    void* app = *slot;
    if (app == nullptr) {
        app = sub_140af2030(0x115f0);
        AppAllocGuard g{app};
        sub_1400111d0(app);
        g.p = nullptr;
        *GB_G(void**, 0x140d04b70) = app;
    }
    return static_cast<char*>(app);
}

// Inlined ~shared_ptr<void> release (destructor context: noexcept).
inline void SpReleaseInline(void* ctrl) noexcept {
    auto* cnt = static_cast<char*>(ctrl);
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(cnt + 8), 1, __ATOMIC_ACQ_REL) != 0) return;
    GB_VCALL(void(void*), ctrl, 0x10)(ctrl);  // _M_dispose
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(cnt + 0xc), 1, __ATOMIC_ACQ_REL) != 0) return;
    auto destroy = GB_VCALL(void(void*), ctrl, 0x18);
    if (reinterpret_cast<void*>(destroy) == GB_G(void*, 0x140d05610)) {
        GB_VCALL(void(void*), ctrl, 0x08)(ctrl);  // devirtualised default _M_destroy
    } else {
        destroy(ctrl);
    }
}

// Inlined ~weak_ptr: drop the weak count, destroy the control block at zero.
inline void WeakReleaseInline(void* ctrl) noexcept {
    if (ctrl == nullptr) return;
    auto* cnt = static_cast<char*>(ctrl);
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(cnt + 0xc), 1, __ATOMIC_ACQ_REL) != 0) return;
    auto destroy = GB_VCALL(void(void*), ctrl, 0x18);
    if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0)) {
        GB_VCALL(void(void*), ctrl, 0x08)(ctrl);
    } else {
        destroy(ctrl);
    }
}

// ~garbage_collecting_lock: unlock, then ~auto_buffer (noexcept).
inline void GcLockRelease(GcLock* lk) noexcept {
    GB_VCALL(void(void*), lk->mutex, 0x20)(lk->mutex);
    SpVoid* buf = lk->buffer;
    if (buf != nullptr) {
        if (lk->size != 0) {
            SpVoid* first = buf - 1;
            SpVoid* p = buf + (lk->size - 1);
            while (first < p) {
                if (p->ctrl != nullptr) SpReleaseInline(p->ctrl);
                --p;
            }
            buf = lk->buffer;
        }
        if (lk->capacity > 10) sub_140af1ff0(buf, lk->capacity << 4);
    }
}

// weak_ptr<connection_body_base>::lock() (use-count CAS loop); returns true
// when a strong reference was taken.
inline bool WeakLock(void* ctrl) {
    std::int32_t* use = reinterpret_cast<std::int32_t*>(static_cast<char*>(ctrl) + 8);
    std::int32_t c = *use;
    while (c != 0) {
        if (__atomic_compare_exchange_n(use, &c, c + 1, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) break;
    }
    return c != 0;
}

// connection_body_base::disconnect() under a garbage_collecting_lock, with
// the landing pads of the original (they also release the locked
// shared_ptr `ctrl`).
inline void DisconnectBody(void* body, void* ctrl) {
    GcLock lk;
    lk.mutex = body;
    lk.buffer = lk.storage;
    lk.capacity = 10;
    lk.size = 0;
    try {
        GB_VCALL(void(void*), body, 0x18)(body);  // lock()
    } catch (...) {
        if (lk.buffer != nullptr) sub_140b6df20(&lk);
        sub_140001a90(ctrl);
        throw;
    }
    if (GB_FIELD(u8, body, 0x18) != 0) {
        GB_FIELD(u8, body, 0x18) = 0;
        try {
            sub_1400888e0(body, &lk);
        } catch (...) {
            sub_140001bd0(&lk);
            sub_140001a90(ctrl);
            throw;
        }
    }
    GcLockRelease(&lk);
}

// scoped connection stored as {body*, ctrl*} in a global: disconnect if the
// weak reference can be locked, then drop the weak reference.
inline void DestroyGlobalConnection(void** body_slot, void** ctrl_slot) {
    void* ctrl = *ctrl_slot;
    if (ctrl == nullptr) return;
    if (WeakLock(ctrl)) {
        void* body = *body_slot;
        if (body != nullptr) {
            DisconnectBody(body, ctrl);
        }
        sub_140001a90(ctrl);
    }
    WeakReleaseInline(*ctrl_slot);
}

// Inlined ~std::string of a raw string object (ptr, len, cap/local buffer).
inline void RawStringDtor(char* s) {
    char* p = GB_FIELD(char*, s, 0);
    if (p != s + 0x10) sub_140af1ff0(p, GB_FIELD(u64, s, 0x10) + 1);
}

// Inlined ~std::vector<std::string> of a raw vector object.
inline void RawStringVectorDtor(char* v) {
    char* end = GB_FIELD(char*, v, 8);
    char* p = GB_FIELD(char*, v, 0);
    if (end != p) {
        do {
            RawStringDtor(p);
            p += 0x20;
        } while (end != p);
        p = GB_FIELD(char*, v, 0);
    }
    if (p != nullptr) sub_140af1ff0(p, GB_FIELD(char*, v, 0x10) - p);
}

// push_back of one byte; the out-of-line _M_realloc_append does exactly what
// the inlined reallocation paths of the original do.
inline void PushByte(RawVec8* v, u8 b) {
    if (v->end == v->cap) {
        sub_14016d9a0(v, b);
    } else {
        *v->end = b;
        ++v->end;
    }
}

// Frees a raw std::vector<uint8_t> buffer on unwind.
struct Vec8Guard {
    RawVec8* v;
    ~Vec8Guard() {
        if (v != nullptr && v->begin != nullptr) sub_140af1ff0(v->begin, v->cap - v->begin);
    }
};

// Harness event log: global object at *[0x140d04af0] (0x140ded8b0).
inline char* HarnessLog() { return GB_G(char*, 0x140d04af0); }
inline std::string* LogBegin(char* g) { return GB_FIELD(std::string*, g, 0x20); }
inline std::string* LogEnd(char* g) { return GB_FIELD(std::string*, g, 0x28); }
inline u64 LogCursor(char* g) { return GB_FIELD(u64, g, 0x38); }

// vector<string>::push_back(const string&) on the global log.
inline void LogPush(const std::string& s) {
    char* g = HarnessLog();
    std::string* end = GB_FIELD(std::string*, g, 0x28);
    if (end == GB_FIELD(std::string*, g, 0x30)) {
        sub_14008a470(g + 0x20, &s);
    } else {
        new (end) std::string(s.data(), s.size());
        GB_FIELD(std::string*, g, 0x28) = end + 1;
    }
}

// Raw std::vector<VariantValue> (begin, end, capacity).
struct RawVecVV {
    VariantValue* begin;
    VariantValue* end;
    VariantValue* cap;
};

// Element copy as the original performs it (type byte, string, +0x28, +0x30).
inline void CopyVariant(VariantValue* dst, const VariantValue* src) {
    dst->type = src->type;
    new (&dst->s) std::string(src->s);
    dst->u28 = src->u28;
    dst->u30 = src->u30;
}

inline void DestroyVecVV(RawVecVV* v) {
    VariantValue* end = v->end;
    VariantValue* p = v->begin;
    if (end != p) {
        do {
            p->s.~basic_string();
            ++p;
        } while (end != p);
        p = v->begin;
    }
    if (p != nullptr) sub_140af1ff0(p, reinterpret_cast<char*>(v->cap) - reinterpret_cast<char*>(p));
}

// Raw std::string storage constructed by original code (sub_140075c40) and
// disposed by the original _M_dispose on unwind.
struct OrigStr {
    alignas(8) char raw[0x20];
    bool live = false;
    ~OrigStr() {
        if (live) sub_140acf650(raw);
    }
};

// VariantDB lookup of a string variable: copy of variant+0x20/+0x28.
// The key is built by the inlined std::string(const char*) constructor.
inline std::string ReadDbStringInline(void* db, const char* name) {
    std::string key(name);
    char* var = static_cast<char*>(sub_1405cfad0(db, &key));
    return std::string(GB_FIELD(const char*, var, 0x20), GB_FIELD(u64, var, 0x28));
}

// Same lookup with the key built by the original std::string(const char*)
// (sub_140075c40) and disposed inline.
inline std::string ReadDbStringOrig(void* db) {
    char alloc;
    OrigStr key;
    sub_140075c40(key.raw, "tankid_name", &alloc);
    key.live = true;
    char* var = static_cast<char*>(sub_1405cfad0(db, key.raw));
    std::string r(GB_FIELD(const char*, var, 0x20), GB_FIELD(u64, var, 0x28));
    key.live = false;
    RawStringDtor(key.raw);
    return r;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x140431690 / 0x140431790: lambda invoker, !app->byte_1e4.
u32 AppNotFlag1e4_140431690(void* /*functor*/) {
    char* app = AppSingleton();
    return static_cast<u32>(static_cast<u8>(GB_FIELD(u8, app, 0x1e4) ^ 1));
}
u32 AppNotFlag1e4_140431790(void* /*functor*/) {
    char* app = AppSingleton();
    return static_cast<u32>(static_cast<u8>(GB_FIELD(u8, app, 0x1e4) ^ 1));
}

// 0x140431700 / 0x140431800: lambda invoker, (*which != 0) ? app->+0x1d4 : app->+0x1cc.
u32 AppSelect1cc_140431700(void* /*functor*/, const std::int32_t* which) {
    void* app0 = *GB_G(void**, 0x140d04b70);
    std::int32_t w = *which;
    char* app = static_cast<char*>(app0);
    if (app == nullptr) app = AppSingleton();
    if (w != 0) return GB_FIELD(u32, app, 0x1d4);
    return GB_FIELD(u32, app, 0x1cc);
}
u32 AppSelect1cc_140431800(void* /*functor*/, const std::int32_t* which) {
    void* app0 = *GB_G(void**, 0x140d04b70);
    std::int32_t w = *which;
    char* app = static_cast<char*>(app0);
    if (app == nullptr) app = AppSingleton();
    if (w != 0) return GB_FIELD(u32, app, 0x1d4);
    return GB_FIELD(u32, app, 0x1cc);
}

// 0x140431890: lambda invoker, app->+0x1e8.
u32 AppField1e8_140431890(void* /*functor*/) {
    char* app = AppSingleton();
    return GB_FIELD(u32, app, 0x1e8);
}

// 0x140431900: lambda invoker (captures the world view object by pointer).
void WorldViewKick_140431900(char** functor, const u64* arg) {
    if (*arg == 0) return;
    char* v = *functor;
    if (GB_FIELD(u8, v, 0xbb05) != 0) return;
    void** h = GB_FIELD(void**, v, 0xbab8);
    if (h == nullptr || *h == nullptr) return;
    *GB_FIELD(u8*, v, 0xbb08) = 0;
    void** h1 = GB_FIELD(void**, v, 0xbab8);
    GB_FIELD(u64, v, 0xbb10) = 0;
    void* p1 = h1 != nullptr ? *h1 : nullptr;
    sub_1405f1340(p1);
    std::int32_t t = sub_1405bf190();
    void** h2 = GB_FIELD(void**, v, 0xbab8);
    void* p2 = h2 != nullptr ? *h2 : nullptr;
    sub_1405f3ae0(p2, 1, 0x1f3, 0, t);
    if (GB_FIELD(u8, v, 0xbb04) == 0) {
        GB_FIELD(std::int32_t, v, 0xbaf8) = sub_1400eeb70();
    }
    GB_FIELD(u8, v, 0xbb04) = 1;
}

// 0x1404319d0: atexit destructor (connection at 0x140def5a8/0x140def5b0,
// std::string at 0x140def588).
void StaticDtor_1404319d0() {
    DestroyGlobalConnection(GB_GP(void*, 0x140def5a8), GB_GP(void*, 0x140def5b0));
    char* s = GB_GP(char, 0x140def588);
    if (GB_FIELD(char*, s, 0) != GB_GP(char, 0x140def598))
        sub_140af1ff0(GB_FIELD(char*, s, 0), GB_G(u64, 0x140def598) + 1);
}

// 0x140431c20: atexit destructor (connection at 0x140def548/0x140def550,
// std::vector<std::string> at 0x140def430).
void StaticDtor_140431c20() {
    DestroyGlobalConnection(GB_GP(void*, 0x140def548), GB_GP(void*, 0x140def550));
    RawStringVectorDtor(GB_GP(char, 0x140def430));
}

// 0x140431ec0: reset lambda: disconnect the connection at +0xb998/+0xb9a0
// and reset members of the captured object.
u64 ResetLambda_140431ec0(char** self) {
    sub_1403c5240(*self + 0xb9a8);
    char* s = *self;
    void* ctrl = GB_FIELD(void*, s, 0xb9a0);
    if (ctrl != nullptr && WeakLock(ctrl)) {
        void* body = GB_FIELD(void*, s, 0xb998);
        if (body != nullptr) DisconnectBody(body, ctrl);
        sub_140001a90(ctrl);
    }
    void* p = GB_FIELD(void*, s, 0xb980);
    GB_FIELD(void*, s, 0xb980) = nullptr;
    if (p != nullptr) {
        sub_1405f0550(p);
        sub_140af1ff0(p, 0xf8);
    }
    GB_FIELD(u8, s, 0xb988) = 0;
    GB_FIELD(u64, s, 0xb98c) = 0x100000000ull;
    sub_14039eef0(*self + 0xb578);
    sub_1402dc080(*self + 0xc4f0);
    sub_1402af2d0(*self + 0xbb38, 0, 1, 0);
    char* c = *self;
    if (GB_FIELD(u8, c, 0xca00) != 0) {
        sub_140105c90(c + 0xd4e0);
        c = *self;
        GB_FIELD(u8, c, 0xca00) = 0;
    }
    return sub_1400032c0(c + 0x2220);
}

// 0x140432160: reset lambda (second half).
u64 ResetLambda_140432160(char** self) {
    sub_1402fa4f0(*self + 0xc778);
    sub_1402d2350(*self + 0xc038);
    char* d = *self;
    void* q = GB_FIELD(void*, d, 0xc698);
    char* c = d;
    GB_FIELD(void*, d, 0xc698) = nullptr;
    if (q != nullptr) {
        sub_1405f0550(q);
        sub_140af1ff0(q, 0xf8);
        c = *self;
    }
    GB_FIELD(u32, d, 0xc6e8) = 0;
    GB_FIELD(u32, d, 0xc724) = 0x3f800000u;  // 1.0f
    GB_FIELD(u32, d, 0xc730) = 100;
    sub_14006d8d0(c);
    return sub_140001e60(*self + 0xca34);
}

// 0x140432220: atexit destructor of the harness globals at *[0x140d04b90].
void StaticDtor_140432220() {
    char* g = GB_G(char*, 0x140d04b90);
    for (u64 off : {u64{0xc8}, u64{0xb8}, u64{0xa8}, u64{0x98}}) {
        sub_140006e40(g + off);
        WeakReleaseInline(GB_FIELD(void*, g, off + 8));
    }
    RawStringDtor(g + 0x78);
    RawStringDtor(g + 0x58);
    RawStringDtor(g + 0x38);
    RawStringVectorDtor(g + 0x20);
}

// 0x1404323f0: serialise one variant (index, type, payload) into a byte vector.
u8* SerializeVariant_1404323f0(RawVec8* out, u8 index, const VariantValue* v) {
    PushByte(out, index);
    PushByte(out, v->type);
    u8 type = v->type;
    if (type != 2) {
        u64 n = 2;
        if (type != 3) n = 2 * static_cast<u32>(type == 4) + 1;
        const char* p = reinterpret_cast<const char*>(v);
        const char* last = p + 4 * n;
        u8* result;
        do {
            u32 d = GB_FIELD(u32, p, 0x28);
            PushByte(out, static_cast<u8>(d));
            PushByte(out, static_cast<u8>(d >> 8));
            PushByte(out, static_cast<u8>(d >> 16));
            PushByte(out, static_cast<u8>(d >> 24));
            result = out->end;
            p += 4;
        } while (last != p);
        return result;
    }
    u32 len = static_cast<u32>(v->s.size());
    PushByte(out, static_cast<u8>(len));
    PushByte(out, static_cast<u8>(len >> 8));
    PushByte(out, static_cast<u8>(len >> 16));
    PushByte(out, static_cast<u8>(len >> 24));
    const char* data = v->s.data();
    return static_cast<u8*>(sub_14016d420(out, out->end, data, data + v->s.size()));
}

// 0x140432950: "item|<a>|<b>\n" lines for the non-zero entries of 4 pairs.
std::string* ItemLines_140432950(std::string* out, const std::int32_t* pairs) {
    new (out) std::string();
    const std::int32_t* p = pairs;
    const std::int32_t* last = pairs + 8;
    do {
        if (p[0] != 0) {
            std::string sb = std::to_string(p[1]);
            std::string sa = std::to_string(p[0]);
            std::string line = ((("item|" + std::move(sa)) + "|") + std::move(sb)) + "\n";
            out->append(line.data(), line.size());
        }
        p += 2;
    } while (last != p);
    return out;
}

// 0x140433460: lambda: vector<IdTextFlag>::emplace_back(id, move(text), flag).
void PushIdText_140433460(std::vector<IdTextFlag>** functor, std::int32_t id, std::string* text, u8 flag) {
    std::string s(std::move(*text));
    std::vector<IdTextFlag>* vec = *functor;
    vec->push_back(IdTextFlag{id, std::move(s), flag});
}

// 0x140433d70: VariantValue string constructor (type 2).
VariantValue* VariantFromString_140433d70(VariantValue* self, const std::string* s) {
    char* a = reinterpret_cast<char*>(self);
    GB_FIELD(u8, a, 0x18) = 0;
    GB_FIELD(char*, a, 0x08) = a + 0x18;
    GB_FIELD(u64, a, 0x10) = 0;
    GB_FIELD(u64, a, 0x28) = 0;
    GB_FIELD(u32, a, 0x30) = 0;
    GB_FIELD(u8, a, 0x00) = 2;
    sub_140ad2440(a + 0x08, s);
    return self;
}

// 0x140433dd0: build a "call function" byte packet: count, name, arguments.
RawVec8* BuildCallPacket_140433dd0(RawVec8* out, const std::string* name, const RawVecVV* args) {
    u64 count = static_cast<u64>(args->end - args->begin);
    u8* b = static_cast<u8*>(sub_140af2030(1));
    *b = static_cast<u8>(count + 1);
    out->cap = b + 1;
    out->end = b + 1;
    out->begin = b;
    Vec8Guard guard{out};
    {
        VariantValue v;
        v.type = 2;
        v.u28 = 0;
        v.u30 = 0;
        sub_140ad2440(&v.s, name);
        sub_1404323f0(out, 0, &v);
    }
    const VariantValue* a = args->begin;
    if (a != args->end) {
        u64 i = 0;
        do {
            sub_1404323f0(out, static_cast<u8>(i + 1), a + i);
            a = args->begin;
            ++i;
        } while (i < static_cast<u64>(args->end - args->begin));
    }
    guard.v = nullptr;
    return out;
}

// 0x140433f20: number of log entries from the cursor on that start with `s`
// (std::string::compare(0, s.size(), s) == 0).
u32 CountLogPrefix_140433f20(const std::string* s) {
    char* g = HarnessLog();
    std::string* base = LogBegin(g);
    u64 size = static_cast<u64>(LogEnd(g) - base);
    u64 i = LogCursor(g);
    if (i >= size) return 0;
    u64 slen = s->size();
    const char* sp = s->data();
    u32 n = 0;
    std::string* e = base + i;
    for (;;) {
        u64 elen = e->size();
        u64 m = elen;
        if (slen <= m) m = slen;
        std::int64_t d;
        if (m != 0) {
            if (std::memcmp(e->data(), sp, m) != 0) goto next;
            d = static_cast<std::int64_t>(m - slen);
            if (d > 0x7fffffff) goto next;
        } else {
            d = -static_cast<std::int64_t>(slen);
        }
        n += static_cast<u32>(d >= -0x80000000ll && static_cast<std::int32_t>(d) == 0);
    next:
        ++i;
        ++e;
        if (i == size) return n;
    }
}

// 0x140433ff0: join the log entries from the cursor on with " ; ".
std::string* JoinLog_140433ff0(std::string* out) {
    new (out) std::string();
    char* g = HarnessLog();
    u64 i = LogCursor(g);
    if (i < static_cast<u64>(LogEnd(g) - LogBegin(g))) {
        do {
            if (out->size() != 0) out->append(" ; ", 3);
            const std::string& e = LogBegin(g)[i];
            out->append(e.data(), e.size());
            ++i;
        } while (i < static_cast<u64>(LogEnd(g) - LogBegin(g)));
    }
    return out;
}

// 0x140434100: "" when exactly one entry matches, else
// "expected 1 x '<s>' got <n> [ev: <log>]".
std::string* ExpectOnce_140434100(std::string* out, const std::string* s) {
    u32 n = sub_140433f20(s);
    if (n == 1) {
        new (out) std::string();
        return out;
    }
    std::string ev;
    sub_140433ff0(&ev);
    std::string sn;
    sub_140001770(&sn, n);
    std::string s1;
    sub_140001770(&s1, 1);
    std::string t = (((("expected " + std::move(s1)) + " x '") + *s) + "' got ") + std::move(sn);
    new (out) std::string(((std::move(t) + " [ev: ") + std::move(ev)) + "]");
    return out;
}

// 0x140434a10: "" when no entry follows the cursor, else
// "expected no observable effect, got [ev: <log>]".
std::string* ExpectNothing_140434a10(std::string* out) {
    char* g = HarnessLog();
    if (LogCursor(g) == static_cast<u64>(LogEnd(g) - LogBegin(g))) {
        new (out) std::string();
        return out;
    }
    std::string ev;
    sub_140433ff0(&ev);
    new (out) std::string(("expected no observable effect, got [ev: " + std::move(ev)) + "]");
    return out;
}

// 0x140434d70: ~TestCase.
void TestCaseDtor_140434d70(TestCase* tc) {
    char* a = reinterpret_cast<char*>(tc);
    FnManager m1 = GB_FIELD(FnManager, a, 0x78);
    if (m1 != nullptr) m1(a + 0x68, a + 0x68, 3);
    FnManager m0 = GB_FIELD(FnManager, a, 0x50);
    if (m0 != nullptr) m0(a + 0x40, a + 0x40, 3);
    RawStringDtor(a + 0x20);
    RawStringDtor(a);
}

// 0x140434df0: log "bubble|<id>|<text>|<a3>|<a4>".
void LogBubble_140434df0(u32 id, const std::string* text, u32 a3, u8 a4) {
    std::string s4;
    sub_140001520(&s4, a4);
    std::string s3;
    sub_140001520(&s3, static_cast<std::int32_t>(a3));
    std::string s1;
    sub_140001520(&s1, static_cast<std::int32_t>(id));
    std::string t = ((("bubble|" + std::move(s1)) + "|") + *text) + "|";
    std::string line = ((std::move(t) + std::move(s3)) + "|") + std::move(s4);
    LogPush(line);
}

// 0x140435760: log "betaSwitch|set|<a>|<b>" / "betaSwitch|toggle|<a>|<b>".
void LogBetaSwitch_140435760(bool set, const u32* v) {
    std::string sb = std::to_string(v[1]);
    const char* what = "toggle";
    std::string sa;
    sub_140001520(&sa, static_cast<std::int32_t>(v[0]));
    if (set) what = "set";
    std::string t("betaSwitch|");
    t.append(what, std::strlen(what));
    std::string line = ((((std::move(t) + "|") + std::move(sa)) + "|") + std::move(sb));
    LogPush(line);
}

// 0x140436180: register a test case whose body sends a variant call packet.
void RegisterArgsTest_140436180(char* owner, const char* name, u64 name_len, u32 a4, u32 a5,
                                const std::string* text, const RawVecVV* args, std::int32_t kind,
                                const std::string* desc, const RawFunction* check) {
    std::string tc_name(name, name_len);
    std::string tc_desc(desc->data(), desc->size());
    u64 ctx = GB_FIELD(u64, owner, 8);
    std::string t(text->data(), text->size());
    struct VecGuard {
        RawVecVV v;
        ~VecGuard() { DestroyVecVV(&v); }
    } copy{{nullptr, nullptr, nullptr}};
    {
        const VariantValue* src = args->begin;
        const VariantValue* src_end = args->end;
        u64 bytes = reinterpret_cast<const char*>(src_end) - reinterpret_cast<const char*>(src);
        VariantValue* dst = nullptr;
        if (bytes != 0) dst = static_cast<VariantValue*>(sub_140af2030(bytes));
        copy.v.begin = dst;
        copy.v.cap = reinterpret_cast<VariantValue*>(reinterpret_cast<char*>(dst) + bytes);
        copy.v.end = dst;
        for (; src != src_end; ++src, ++dst) CopyVariant(dst, src);
        copy.v.end = dst;
    }
    auto* cap = static_cast<ArgsCapture*>(sub_140af2030(0x48));
    cap->ctx = ctx;
    cap->a = a4;
    cap->b = a5;
    new (&cap->text) std::string(t.data(), t.size());
    // move the argument vector into the capture
    RawVecVV* dv = reinterpret_cast<RawVecVV*>(&cap->args);
    *dv = copy.v;
    copy.v = RawVecVV{nullptr, nullptr, nullptr};
    TestCase tc{std::move(tc_name), std::move(tc_desc),
                RawFunction(cap, &sub_14044d650, reinterpret_cast<void*>(&sub_140448190)), kind,
                RawFunction(*check)};
    sub_140451b60(&tc);
}

// 0x140436690: register a test case whose body sends a raw byte payload.
void RegisterBytesTest_140436690(char* owner, const char* name, u64 name_len, std::int32_t a4,
                                 std::int32_t a5, const RawVec8* payload, std::int32_t kind,
                                 const std::string* desc, const RawFunction* check) {
    std::string tc_name(name, name_len);
    std::string tc_desc(desc->data(), desc->size());
    u64 n = static_cast<u64>(payload->end - payload->begin);
    u64 ctx = GB_FIELD(u64, owner, 8);
    u8* b = nullptr;
    u8* e = nullptr;
    if (n != 0) {
        b = static_cast<u8*>(sub_140af2030(n));
        e = b + n;
        std::memcpy(b, payload->begin, n);
    }
    BytesCapture* cap;
    {
        RawVec8 tmp{b, e, e};
        Vec8Guard g{&tmp};
        cap = static_cast<BytesCapture*>(sub_140af2030(0x28));
        g.v = nullptr;
    }
    cap->ctx = ctx;
    cap->a = a4;
    cap->b = a5;
    cap->begin = b;
    cap->end = e;
    cap->cap = e;
    TestCase tc{std::move(tc_name), std::move(tc_desc),
                RawFunction(cap, &sub_140448000, reinterpret_cast<void*>(&sub_140448170)), kind,
                RawFunction(*check)};
    sub_140451b60(&tc);
}

// 0x140436940: remember tankid_name, then send GrowIDChanged(9:1, "w6dummy").
void GrowIdChangedDummy_140436940(char** functor) {
    void* db = GB_FIELD(void*, *functor, 0xe630);
    std::string tank = db != nullptr ? ReadDbStringInline(db, "tankid_name") : std::string();
    *reinterpret_cast<std::string*>(HarnessLog() + 0x58) = std::move(tank);
    {
        std::string w6("w6dummy");
        char* o = *functor;
        VariantValue arr[2];
        arr[0].type = 9;
        arr[0].u28 = 1;
        arr[0].u30 = 0;
        arr[1].type = 2;
        arr[1].u28 = 0;
        arr[1].u30 = 0;
        sub_140ad2440(&arr[1].s, &w6);
        struct VecGuard {
            RawVecVV v;
            ~VecGuard() { DestroyVecVV(&v); }
        } vec{{nullptr, nullptr, nullptr}};
        VariantValue* d = static_cast<VariantValue*>(sub_140af2030(0x70));
        vec.v.begin = d;
        vec.v.end = d;
        vec.v.cap = d + 2;
        CopyVariant(d, &arr[0]);
        CopyVariant(d + 1, &arr[1]);
        vec.v.end = d + 2;
        std::string name("GrowIDChanged");
        RawVec8 bytes;
        sub_140433dd0(&bytes, &name, &vec.v);
        Vec8Guard g{&bytes};
        sub_140433be0(o + 0xdc00, -1, -1, &bytes);
    }
}

// 0x140437200: check that GrowIDChanged flag 1 stored tankid_name, then restore it.
std::string* GrowIdChangedRestore_140437200(std::string* out, char** functor) {
    char* owner = *functor;
    u8 flag = GB_FIELD(u8, owner, 0xf160);
    bool matched = false;
    {
        std::string prev;
        if (flag != 0) {
            void* db = GB_FIELD(void*, owner, 0xe630);
            if (db != nullptr) {
                {
                    char alloc;
                    OrigStr key;
                    sub_140075c40(key.raw, "tankid_name", &alloc);
                    key.live = true;
                    char* var = static_cast<char*>(sub_1405cfad0(db, key.raw));
                    new (&prev) std::string(GB_FIELD(const char*, var, 0x20), GB_FIELD(u64, var, 0x28));
                    key.live = false;
                    sub_140acf650(key.raw);
                }
                if (prev.size() == 7 && std::memcmp(prev.data(), "w6dummy", 7) == 0) {
                    new (out) std::string();
                    matched = true;
                } else {
                    owner = *functor;
                }
            }
        }
        if (!matched) {
            void* db = GB_FIELD(void*, owner, 0xe630);
            std::string cur = db != nullptr ? ReadDbStringOrig(db) : std::string();
            new (out) std::string(
                ("GrowIDChanged flag 1 did not store hasGrowID+tankid_name ('" + std::move(cur)) + "')");
        }
    }
    // restore: GrowIDChanged(9:1, <saved tankid_name>)
    {
        char* o = *functor;
        VariantValue arr[2];
        arr[0].type = 9;
        arr[0].u28 = 1;
        arr[0].u30 = 0;
        arr[1].type = 2;
        arr[1].u28 = 0;
        arr[1].u30 = 0;
        sub_140ad2440(&arr[1].s, HarnessLog() + 0x58);
        struct InitList {
            VariantValue* p;
            u64 n;
        } il{arr, 2};
        struct VecGuard {
            RawVecVV v;
            ~VecGuard() { DestroyVecVV(&v); }
        } vec;
        sub_14044d3f0(&vec.v, &il);
        std::string name("GrowIDChanged");
        RawVec8 bytes;
        sub_140433dd0(&bytes, &name, &vec.v);
        Vec8Guard g{&bytes};
        sub_140433be0(o + 0xdc00, -1, -1, &bytes);
    }
    // GrowIDChanged(9:0)
    {
        char* o = *functor;
        VariantValue v;
        v.type = 9;
        v.u28 = 0;
        v.u30 = 0;
        struct InitList {
            VariantValue* p;
            u64 n;
        } il{&v, 1};
        struct VecGuard {
            RawVecVV v;
            ~VecGuard() { DestroyVecVV(&v); }
        } vec;
        sub_14044d3f0(&vec.v, &il);
        std::string name("GrowIDChanged");
        RawVec8 bytes;
        sub_140433dd0(&bytes, &name, &vec.v);
        Vec8Guard g{&bytes};
        sub_140433be0(o + 0xdc00, -1, -1, &bytes);
    }
    if (GB_FIELD(u8, *functor, 0xf160) != 0) out->append(" restore failed", 15);
    return out;
}

// 0x140437be0: GrowIDChanged-style packet: name, then (type 1, flag, 0,0,0,0).
RawVec8* BuildFlagPacket_140437be0(RawVec8* out, const std::string* name, u8 flag) {
    u8* b = static_cast<u8*>(sub_140af2030(1));
    out->begin = b;
    out->cap = b + 1;
    out->end = b + 1;
    *b = 2;
    Vec8Guard guard{out};
    {
        VariantValue v;
        v.type = 2;
        v.u28 = 0;
        v.u30 = 0;
        sub_140ad2440(&v.s, name);
        sub_1404323f0(out, 0, &v);
    }
    PushByte(out, 1);
    PushByte(out, flag);
    PushByte(out, 0);
    PushByte(out, 0);
    PushByte(out, 0);
    PushByte(out, 0);
    guard.v = nullptr;
    return out;
}

}  // namespace gt::testharness

// 0x140433be0: NOT HOOKED (compiled out).  The original catches a typed
// exception (std::exception per the what() use in sub_140b70cc0) around the
// packet build/send; on this PE target GCC emits the std::exception typeinfo
// COMDAT needing `vtable for __cxxabiv1::__class_type_info`, which is not yet
// mapped to the original (same situation as 0x14016b2f0 in gt-0084).
#if defined(GB_HAVE_CLASS_TYPE_INFO_VTABLE)
extern "C" {
void sub_140087ce0(void* dst_vec, const void* src);
void sub_14073e980(RawVec8* out, void* obj);
void sub_14013ac10(void* self, RawVec8* bytes);
void sub_140b70cc0(void* a1, void* a2, const char* fmt, const void* ex, std::int32_t a5);
}
namespace gt::testharness {
void SendCallPacket_140433be0(char* self, std::int32_t a2, std::int32_t a3, const void* extra) {
    alignas(16) unsigned char obj[0x58] = {};  // packet (0x38) + {packet*, vector<uint8_t>}
    obj[0] = 1;
    GB_FIELD(std::int32_t, obj, 0x04) = a2;
    GB_FIELD(std::int32_t, obj, 0x14) = a3;
    GB_FIELD(void*, obj, 0x38) = obj;
    RawVec8* ext = reinterpret_cast<RawVec8*>(obj + 0x40);
    Vec8Guard g{ext};
    sub_140087ce0(ext, extra);
    char* pk = GB_FIELD(char*, obj, 0x38);
    GB_FIELD(std::uint32_t, pk, 0x0c) = 8;
    GB_FIELD(std::uint32_t, GB_FIELD(char*, obj, 0x38), 0x34) =
        static_cast<std::uint32_t>(ext->end - ext->begin);
    try {
        RawVec8 out;
        sub_14073e980(&out, obj);
        Vec8Guard go{&out};
        sub_14013ac10(self, &out);
    } catch (const std::exception& e) {
        sub_140b70cc0(self, self + 0x2ecc, GB_GP(const char, 0x140c526a0), &e, 1);
        ++GB_FIELD(std::uint32_t, self, 0x2ed4);
    }
}
}  // namespace gt::testharness
#endif

GB_HOOK(0x140431690, gt::testharness::AppNotFlag1e4_140431690)
GB_HOOK(0x140431700, gt::testharness::AppSelect1cc_140431700)
GB_HOOK(0x140431790, gt::testharness::AppNotFlag1e4_140431790)
GB_HOOK(0x140431800, gt::testharness::AppSelect1cc_140431800)
GB_HOOK(0x140431890, gt::testharness::AppField1e8_140431890)
GB_HOOK(0x140431900, gt::testharness::WorldViewKick_140431900)
GB_HOOK(0x1404319d0, gt::testharness::StaticDtor_1404319d0)
GB_HOOK(0x140431c20, gt::testharness::StaticDtor_140431c20)
GB_HOOK(0x140431ec0, gt::testharness::ResetLambda_140431ec0)
GB_HOOK(0x140432160, gt::testharness::ResetLambda_140432160)
GB_HOOK(0x140432220, gt::testharness::StaticDtor_140432220)
GB_HOOK(0x1404323f0, gt::testharness::SerializeVariant_1404323f0)
GB_HOOK(0x140432950, gt::testharness::ItemLines_140432950)
GB_HOOK(0x140433460, gt::testharness::PushIdText_140433460)
GB_HOOK(0x140433d70, gt::testharness::VariantFromString_140433d70)
GB_HOOK(0x140433dd0, gt::testharness::BuildCallPacket_140433dd0)
GB_HOOK(0x140433f20, gt::testharness::CountLogPrefix_140433f20)
GB_HOOK(0x140433ff0, gt::testharness::JoinLog_140433ff0)
GB_HOOK(0x140434100, gt::testharness::ExpectOnce_140434100)
GB_HOOK(0x140434a10, gt::testharness::ExpectNothing_140434a10)
GB_HOOK(0x140434d70, gt::testharness::TestCaseDtor_140434d70)
GB_HOOK(0x140434df0, gt::testharness::LogBubble_140434df0)
GB_HOOK(0x140435760, gt::testharness::LogBetaSwitch_140435760)
GB_HOOK(0x140436180, gt::testharness::RegisterArgsTest_140436180)
GB_HOOK(0x140436690, gt::testharness::RegisterBytesTest_140436690)
GB_HOOK(0x140436940, gt::testharness::GrowIdChangedDummy_140436940)
GB_HOOK(0x140437200, gt::testharness::GrowIdChangedRestore_140437200)
GB_HOOK(0x140437be0, gt::testharness::BuildFlagPacket_140437be0)
