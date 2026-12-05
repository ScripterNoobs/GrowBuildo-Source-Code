// Batch gt-0436 (index 435): client Lua scripting helpers, 0x14071cfc0..0x14071ead1.
//
//   0x14071cfc0  std::filesystem::path::filename() const       (inlined, LTO)
//   0x14071d270  binary record reader: take n bytes as {ptr, len}
//   0x14071d300  binary record reader: take 1 byte as {ptr, len}
//   0x14071d390  wstring a + ("\\" unless a ends with '\\') + b  (b empty -> a)
//   0x14071daf0  client Lua state: record error (truncated to 1024), enter state 8
//   0x14071dd00  client Lua state: advance clock ("client Lua clock decreased")
//   0x14071df70  client Lua state: reset
//   0x14071e2c0  client Lua state: validate + load manifest
//                ("Lua manifest content hash or size is invalid")
//   0x14071e9b0  binary record reader: little-endian uint32
//   0x14071ea60  std::vector<HANDLE> destructor (CloseHandle each valid handle)
//
// Translated from text/chunks/140712cc0.asm (Hex-Rays mis-renders the
// throw/landing-pad tails as JUMPOUT and the void returns as double).
// Exception tables decoded from the LSDA (handler 0x140af2940):
//   0x14071cfc0: _List copy failures dispose the result wstring.
//   0x14071d390: every throwing call after the temporary exists disposes it.
//   0x14071dd00: _M_construct failure disposes the message string.
//   0x14071e2c0: the first parser call catches std::invalid_argument (typeinfo
//                0x140ba6c98) and gt::DecodeError (typeinfo 0x140bde268,
//                "N2gt11DecodeErrorE"), then throws the manifest error; the
//                format-limit throw (0x140b97820) and the second parse are
//                not covered by a handler.
// gt::DecodeError: std::runtime_error with vtable refptr 0x140d08000 (+0x10),
// typeinfo refptr 0x140d06850, dtor 0x14071b880.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <stdexcept>

#include <windows.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_435_types.hpp"

// COMDAT replicas of the __cxxabiv1 type_info vtables pointing at the ORIGINAL
// members (identical to src/gt/avatar/gt-0189.cpp; .linkonce discard keeps
// one copy).  Needed by the typeinfo copies g++ emits for the catch clauses.
__asm__(".section .rdata$_ZTVN10__cxxabiv117__class_type_infoE,\"dr\"\n"
        ".linkonce discard\n"
        ".globl _ZTVN10__cxxabiv117__class_type_infoE\n"
        ".p2align 4\n"
        "_ZTVN10__cxxabiv117__class_type_infoE:\n"
        ".quad 0\n"
        ".quad gb_image_base + 0xd0c5d0\n"   // typeinfo for __cxxabiv1::__class_type_info
        ".quad gb_image_base + 0xa26bc0\n"   // ~__class_type_info (D1)
        ".quad gb_image_base + 0xa26b90\n"   // ~__class_type_info (D0)
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_pointer_p
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_function_p
        ".quad gb_image_base + 0xa293a0\n"   // __do_catch
        ".quad gb_image_base + 0xa29440\n"   // __do_upcast(const __class_type_info*, void**)
        ".quad gb_image_base + 0xa29410\n"   // __do_upcast(..., __upcast_result&)
        ".quad gb_image_base + 0xa294d0\n"   // __do_dyncast
        ".quad gb_image_base + 0xa29550\n"   // __do_find_public_src
        ".text\n");
__asm__(".section .rdata$_ZTVN10__cxxabiv120__si_class_type_infoE,\"dr\"\n"
        ".linkonce discard\n"
        ".globl _ZTVN10__cxxabiv120__si_class_type_infoE\n"
        ".p2align 4\n"
        "_ZTVN10__cxxabiv120__si_class_type_infoE:\n"
        ".quad 0\n"
        ".quad gb_image_base + 0xd0c660\n"   // typeinfo for __cxxabiv1::__si_class_type_info
        ".quad gb_image_base + 0xa26ce0\n"   // ~__si_class_type_info (D1)
        ".quad gb_image_base + 0xa26cb0\n"   // ~__si_class_type_info (D0)
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_pointer_p
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_function_p
        ".quad gb_image_base + 0xa293a0\n"   // __class_type_info::__do_catch
        ".quad gb_image_base + 0xa29440\n"   // __class_type_info::__do_upcast(..., void**)
        ".quad gb_image_base + 0xa29860\n"   // __do_upcast(..., __upcast_result&)
        ".quad gb_image_base + 0xa298b0\n"   // __do_dyncast
        ".quad gb_image_base + 0xa299c0\n"   // __do_find_public_src
        ".text\n");

// The catch clause for gt::DecodeError needs a type with the same mangled
// name; the original typeinfo is matched by name (mingw, non-merged names).
// No key function -> vague-linkage typeinfo; nothing is constructed here.
namespace gt {
class DecodeError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};
}  // namespace gt

using gt::lua_bridge::BinReader435;
using gt::lua_bridge::ByteSpan435;
using gt::lua_bridge::FsCmpt435;
using gt::lua_bridge::FsPath435;
using gt::lua_bridge::Hash32_435;
using gt::lua_bridge::LuaClientState435;
using gt::lua_bridge::ManifestEntry435;
using gt::lua_bridge::ManifestLimits435;
using gt::lua_bridge::ManifestParse435;
using gt::lua_bridge::ManifestSub40_435;
using gt::lua_bridge::ManifestSub90_435;
using gt::lua_bridge::Str435;
using gt::lua_bridge::VecRaw435;
using gt::lua_bridge::WStr435;

extern "C" {
// CRT import thunks
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");
std::uint64_t sub_1409e12a8(const char16_t* s) __asm__("wcslen");
// runtime
void* sub_140af2120(std::uint64_t size);                                   // __cxa_allocate_exception
void sub_140af2410(void* ex);                                              // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void (*dtor)(void*));  // __cxa_throw
void sub_140abd5c0(void* self, const char* msg);                           // std::runtime_error(const char*)
void sub_14071b880(void* self);                                            // gt::DecodeError::~DecodeError
void sub_140ac6080(void* self, const char* msg);                           // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                            // ~invalid_argument
void sub_140af1ff0(void* p, std::uint64_t size);                           // operator delete(void*, size_t)
[[noreturn]] void sub_140b99a30(const char* what);                         // std::__throw_length_error
char* sub_140ad2550(Str435* s, std::uint64_t* cap, std::uint64_t old);     // string::_M_create
char16_t* sub_140ad68f0(WStr435* s, std::uint64_t* cap, std::uint64_t old);  // wstring::_M_create
void sub_140ad6970(WStr435* s, std::uint64_t pos, std::uint64_t len1, const char16_t* src,
                   std::uint64_t len2);                                    // wstring::_M_mutate
void sub_140ad3860(WStr435* s);                                            // wstring::_M_dispose
void sub_140acf650(Str435* s);                                             // string::_M_dispose
void sub_140088440(Str435* s, const char* beg, const char* end, std::uint64_t tag);  // string::_M_construct
void sub_140a9d820(void* list);                                            // path::_List::_List()
void sub_140a9d6d0(void* list, const void* other);                         // path::_List::_List(const _List&)
void* sub_140a2f230(const void* list);                                     // path::_List::end()
// original code
[[noreturn]] void sub_140b97820();                                         // throws "invalid or increased format limits"
ManifestParse435* sub_140948100(ManifestParse435* out, const ByteSpan435* bytes,
                                const ManifestLimits435* limits);          // parse Lua manifest
Hash32_435* sub_140946660(Hash32_435* out, const ByteSpan435* bytes);      // manifest content hash
}

namespace gt::lua_bridge {

namespace {

struct ExFree435 {
    void* p;
    ~ExFree435() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowTruncatedRecord435() {
    void* ex = sub_140af2120(16);
    ExFree435 g{ex};
    sub_140abd5c0(ex, GB_GP(const char, 0x140c9f2d8));  // "truncated binary record"
    g.p = nullptr;
    *static_cast<char**>(ex) = GB_G(char*, 0x140d08000) + 0x10;
    sub_140af2760(ex, GB_G(void*, 0x140d06850), &sub_14071b880);
}

[[noreturn]] void ThrowManifestInvalid435() {
    void* ex = sub_140af2120(16);
    ExFree435 g{ex};
    sub_140ac6080(ex, GB_GP(const char, 0x140c9f320));  // "Lua manifest content hash or size is invalid"
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

struct WStrDispose435 {
    WStr435* s;
    ~WStrDispose435() {
        if (s != nullptr) sub_140ad3860(s);
    }
};

struct StrDispose435 {
    Str435* s;
    ~StrDispose435() {
        if (s != nullptr) sub_140acf650(s);
    }
};

// Inlined wstring copy construction into r: r->p = local buffer, then
// libstdc++ _M_construct (_M_create when > 7 chars) + copy of len+1 chars.
void CopyWStrInto435(WStr435* r, const char16_t* src, std::uint64_t len) {
    char16_t* dst = r->buf;
    r->p = dst;
    if (len > 7) {
        std::uint64_t cap = len;
        dst = sub_140ad68f0(r, &cap, 0);
        r->p = dst;
        r->cap = cap;
        if (cap == 0) {
            dst[0] = src[0];
            r->len = 0;
            return;
        }
        if (cap + 1 == 0) {
            r->len = ~0ull;
            return;
        }
        sub_1409e1470(dst, src, 2 * (cap + 1));
        r->len = cap;
        return;
    }
    if (len == 0) {
        dst[0] = src[0];
        r->len = 0;
        return;
    }
    sub_1409e1470(dst, src, 2 * (len + 1));
    r->len = len;
}

void SetEmptyPath435(FsPath435* r) {
    r->pathname.p = r->pathname.buf;
    r->pathname.buf[0] = 0;
    r->pathname.len = 0;
    sub_140a9d820(&r->cmpts);
}

// libstdc++ basic_string<wchar_t>::_M_append (in-place or _M_mutate).
void WAppend435(WStr435* s, const char16_t* src, std::uint64_t n) {
    std::uint64_t len = s->len;
    if (0x3ffffffffffffffeull - len < n) sub_140b99a30(GB_GP(const char, 0x140c9f308));  // "basic_string::append"
    std::uint64_t nl = len + n;
    std::uint64_t cap = (s->p == s->buf) ? 7 : s->cap;
    if (cap < nl) {
        sub_140ad6970(s, len, 0, src, n);
    } else if (n != 0) {
        if (n == 1)
            s->p[len] = src[0];
        else
            sub_1409e1470(s->p + len, src, 2 * n);
    }
    s->p[nl] = 0;
    s->len = nl;
}

// std::string move assignment (inlined), followed by disposal of the source.
void MoveAssignStr435(Str435* dst, Str435* tmp) {
    char* dp = dst->p;
    char* tp = tmp->p;
    std::uint64_t tl = tmp->len;
    if (dp == dst->buf) {
        if (tp != tmp->buf) {
            dst->p = tp;
            dst->len = tl;
            dst->cap = tmp->cap;
            tmp->p = tmp->buf;
            tp = tmp->buf;
            goto zero;
        }
    } else if (tp != tmp->buf) {
        std::uint64_t oldcap = dst->cap;
        dst->p = tp;
        dst->len = tl;
        dst->cap = tmp->cap;
        if (dp != nullptr) {
            tmp->p = dp;
            tmp->cap = oldcap;
            tp = dp;
        } else {
            tmp->p = tmp->buf;
            tp = tmp->buf;
        }
        goto zero;
    }
    if (tl != 0) {
        if (tl == 1)
            dp[0] = tmp->buf[0];
        else
            sub_1409e1470(dp, tmp->buf, tl);
        tl = tmp->len;
        dp = dst->p;
    }
    dp[tl] = 0;
    tp = tmp->p;
    dst->len = tl;
zero:
    tp[0] = 0;
    if (tmp->p != tmp->buf) sub_140af1ff0(tmp->p, tmp->cap + 1);
}

// Destroy every element of a vector<vector<T>> and set end = begin.
void ClearVecOfVecs435(VecRaw435* v) {
    std::uint8_t* b = v->begin;
    std::uint8_t* e = v->end;
    if (b == e) return;
    for (VecRaw435* it = reinterpret_cast<VecRaw435*>(b); reinterpret_cast<std::uint8_t*>(it) != e; ++it) {
        if (it->begin != nullptr) sub_140af1ff0(it->begin, static_cast<std::uint64_t>(it->cap - it->begin));
    }
    v->end = b;
}

void FreeStr435(Str435* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// ~vector<ManifestEntry435> element loop (storage freed by the caller).
void DestroyEntries435(std::uint8_t* begin, std::uint8_t* end) {
    for (ManifestEntry435* e = reinterpret_cast<ManifestEntry435*>(begin);
         reinterpret_cast<std::uint8_t*>(e) != end; ++e) {
        {
            std::uint8_t* sb = e->vec_60.begin;
            std::uint8_t* se = e->vec_60.end;
            for (ManifestSub90_435* s = reinterpret_cast<ManifestSub90_435*>(sb);
                 reinterpret_cast<std::uint8_t*>(s) != se; ++s) {
                FreeStr435(&s->str_48);
                FreeStr435(&s->str_28);
                FreeStr435(&s->str_08);
            }
            sb = e->vec_60.begin;
            if (sb != nullptr) sub_140af1ff0(sb, static_cast<std::uint64_t>(e->vec_60.cap - sb));
        }
        {
            std::uint8_t* sb = e->vec_48.begin;
            std::uint8_t* se = e->vec_48.end;
            for (ManifestSub40_435* s = reinterpret_cast<ManifestSub40_435*>(sb);
                 reinterpret_cast<std::uint8_t*>(s) != se; ++s) {
                FreeStr435(&s->str_20);
                FreeStr435(&s->str_00);
            }
            sb = e->vec_48.begin;
            if (sb != nullptr) sub_140af1ff0(sb, static_cast<std::uint64_t>(e->vec_48.cap - sb));
        }
        FreeStr435(&e->str_20);
        FreeStr435(&e->str_00);
    }
}

void FreeEntries435(VecRaw435* v) {
    if (v->end != v->begin) DestroyEntries435(v->begin, v->end);
    if (v->begin != nullptr) sub_140af1ff0(v->begin, static_cast<std::uint64_t>(v->cap - v->begin));
}

}  // namespace

// ---------------------------------------------------------------- 0x14071cfc0
// std::filesystem::path::filename() const
FsPath435* PathFilename(FsPath435* result, const FsPath435* self) {
    std::uint64_t len = self->pathname.len;
    if (len == 0) {
        SetEmptyPath435(result);
        return result;
    }
    unsigned type = static_cast<unsigned>(self->cmpts) & 3u;
    if (type == 3) {
        // _Type::_Filename: copy *this
        CopyWStrInto435(&result->pathname, self->pathname.p, len);
        WStrDispose435 g{&result->pathname};
        sub_140a9d6d0(&result->cmpts, &self->cmpts);
        g.s = nullptr;
        return result;
    }
    if (type != 0 || self->pathname.p[len - 1] == u'\\') {
        SetEmptyPath435(result);
        return result;
    }
    void* endp = sub_140a2f230(&self->cmpts);
    const char16_t* src;
    std::uint64_t n;
    const void* src_list;
    type = static_cast<unsigned>(self->cmpts) & 3u;
    if (type != 0) {
        if (type != 3) {
            SetEmptyPath435(result);
            return result;
        }
        result->pathname.p = result->pathname.buf;
        n = self->pathname.len;
        src = self->pathname.p;
        src_list = &self->cmpts;
    } else {
        const FsCmpt435* last = static_cast<const FsCmpt435*>(endp) - 1;
        if (((~static_cast<unsigned>(static_cast<std::uint16_t>(last->path.cmpts))) & 3u) != 0) {
            SetEmptyPath435(result);
            return result;
        }
        result->pathname.p = result->pathname.buf;
        n = last->path.pathname.len;
        src = last->path.pathname.p;
        src_list = &last->path.cmpts;
    }
    CopyWStrInto435(&result->pathname, src, n);
    WStrDispose435 g{&result->pathname};
    sub_140a9d6d0(&result->cmpts, src_list);
    g.s = nullptr;
    return result;
}

// ---------------------------------------------------------------- 0x14071d270
ByteSpan435* ReadRecordBytes(ByteSpan435* out, BinReader435* r, std::uint64_t n) {
    std::uint64_t pos = r->pos;
    if (r->size - pos < n) ThrowTruncatedRecord435();
    const std::uint8_t* data = r->data;
    out->len = n;
    r->pos = n + pos;
    out->ptr = data + pos;
    return out;
}

// ---------------------------------------------------------------- 0x14071d300
ByteSpan435* ReadRecordByte(ByteSpan435* out, BinReader435* r) {
    std::uint64_t pos = r->pos;
    if (r->size == pos) ThrowTruncatedRecord435();
    const std::uint8_t* data = r->data;
    out->len = 1;
    out->ptr = data + pos;
    r->pos = pos + 1;
    return out;
}

// ---------------------------------------------------------------- 0x14071d390
// result = b.empty() ? a : (wstring(reserved) + a + sep) + b, where sep is
// L"" when a ends with '\\' and L"\\" otherwise.
WStr435* JoinWithBackslash(WStr435* result, const WStr435* a, const WStr435* b) {
    std::uint64_t blen = b->len;
    std::uint64_t alen = a->len;
    if (blen == 0) {
        CopyWStrInto435(result, a->p, alen);
        return result;
    }
    const char16_t* sep = GB_GP(const char16_t, 0x140c9f304);  // L"\\"
    if (alen != 0 && a->p[alen - 1] == u'\\') sep = GB_GP(const char16_t, 0x140c9f302);  // L""
    std::uint64_t seplen = sub_1409e12a8(sep);

    WStr435 tmp;
    tmp.p = tmp.buf;
    tmp.len = 0;
    alen = a->len;
    const char16_t* adata = a->p;
    tmp.buf[0] = 0;
    WStrDispose435 guard{&tmp};
    {
        // reserve(seplen + a.size())
        std::uint64_t want = seplen + alen;
        if (want > 7) {
            std::uint64_t c = want;
            char16_t* np = sub_140ad68f0(&tmp, &c, 7);
            if (tmp.len == 0)
                np[0] = tmp.p[0];
            else
                sub_1409e1470(np, tmp.p, 2 * (tmp.len + 1));
            if (tmp.p != tmp.buf) sub_140af1ff0(tmp.p, 2 * tmp.cap + 2);
            tmp.p = np;
            tmp.cap = c;
        }
    }
    WAppend435(&tmp, adata, alen);
    WAppend435(&tmp, sep, seplen);

    // std::move(tmp) + b  ->  tmp.append(b); result move-constructed from tmp
    std::uint64_t len = tmp.len;
    std::uint64_t n = b->len;
    const char16_t* src = b->p;
    if (0x3ffffffffffffffeull - len < n) sub_140b99a30(GB_GP(const char, 0x140c9f308));  // "basic_string::append"
    std::uint64_t nl = len + n;
    std::uint64_t oldcap;
    if (tmp.p == tmp.buf) {
        oldcap = 7;
        if (nl <= 7) {
            guard.s = nullptr;
            if (n != 0) {
                if (n == 1)
                    tmp.p[len] = src[0];
                else
                    sub_1409e1470(tmp.p + len, src, 2 * n);
            }
            tmp.buf[nl] = 0;
            result->p = result->buf;
            std::memcpy(result->buf, tmp.buf, static_cast<std::uint32_t>(2 * nl + 2));
            result->len = nl;
            return result;
        }
    } else {
        oldcap = tmp.cap;
        if (oldcap >= nl) {
            guard.s = nullptr;
            if (n != 0) {
                if (n == 1)
                    tmp.p[len] = src[0];
                else
                    sub_1409e1470(tmp.p + len, src, 2 * n);
            }
            tmp.p[nl] = 0;
            result->p = tmp.p;
            result->cap = tmp.cap;
            result->len = nl;
            return result;
        }
    }
    std::uint64_t c = nl;
    char16_t* np = sub_140ad68f0(&tmp, &c, oldcap);
    guard.s = nullptr;
    bool copy_new = (src != nullptr) && (n != 0);
    if (len != 0) {
        if (len == 1)
            np[0] = tmp.p[0];
        else
            sub_1409e1470(np, tmp.p, 2 * len);
    }
    if (copy_new) {
        if (len != 0 && n == 1)
            np[len] = src[0];
        else
            sub_1409e1470(np + len, src, 2 * n);
    }
    if (tmp.p != tmp.buf) sub_140af1ff0(tmp.p, 2 * tmp.cap + 2);
    np[nl] = 0;
    result->p = np;
    result->cap = c;
    result->len = nl;
    return result;
}

// ---------------------------------------------------------------- 0x14071daf0
// Record an error message (first 1024 bytes) unless already failed, then
// enter state 8 and clear the vector of buffers at +0x1c0.
void LuaClientFail(LuaClientState435* self, const Str435* msg) {
    if (self->state_68 != 8) {
        std::uint64_t full = msg->len;
        std::uint64_t n = full <= 0x400 ? full : 0x400;
        const char* src = msg->p;
        Str435 tmp;
        tmp.p = tmp.buf;
        std::uint64_t cap = n;
        std::uint64_t len = full;
        if (full > 0xf) {
            tmp.p = sub_140ad2550(&tmp, &cap, 0);
            tmp.cap = cap;
            sub_1409e1470(tmp.p, src, n);
            len = cap;
        } else if (full == 1) {
            tmp.buf[0] = src[0];
        } else if (full != 0) {
            sub_1409e1470(tmp.buf, src, n);
            len = cap;
        }
        tmp.p[len] = 0;
        tmp.len = len;
        MoveAssignStr435(&self->error_a0, &tmp);
    }
    std::uint8_t* b = self->vecs_1c0.begin;
    std::uint8_t* e = self->vecs_1c0.end;
    self->state_68 = 8;
    if (b != e) {
        for (VecRaw435* it = reinterpret_cast<VecRaw435*>(b); reinterpret_cast<std::uint8_t*>(it) != e; ++it) {
            if (it->begin != nullptr) sub_140af1ff0(it->begin, static_cast<std::uint64_t>(it->cap - it->begin));
        }
        self->vecs_1c0.end = b;
    }
}

// ---------------------------------------------------------------- 0x14071dd00
// Monotonic clock update; on a decrease the state fails with
// "client Lua clock decreased".
std::uint32_t LuaClientAdvanceClock(LuaClientState435* self, std::uint64_t now) {
    if (now >= self->clock_88) {
        self->clock_88 = now;
        return 1;
    }
    Str435 msg;
    msg.p = msg.buf;
    std::uint64_t cap = 0x1a;
    msg.p = sub_140ad2550(&msg, &cap, 0);
    msg.cap = cap;
    std::memcpy(msg.p, "client Lua clock decreased", 0x1a);
    msg.p[cap] = 0;
    msg.len = cap;
    if (self->state_68 != 8) {
        std::uint64_t n = cap;
        if (n > 0x400) n = 0x400;
        Str435 tmp;
        tmp.p = tmp.buf;
        {
            StrDispose435 g{&msg};
            sub_140088440(&tmp, msg.p, msg.p + n, 0);
            g.s = nullptr;
        }
        MoveAssignStr435(&self->error_a0, &tmp);
    }
    std::uint8_t* b = self->vecs_1c0.begin;
    std::uint8_t* e = self->vecs_1c0.end;
    self->state_68 = 8;
    if (b != e) {
        for (VecRaw435* it = reinterpret_cast<VecRaw435*>(b); reinterpret_cast<std::uint8_t*>(it) != e; ++it) {
            if (it->begin != nullptr) sub_140af1ff0(it->begin, static_cast<std::uint64_t>(it->cap - it->begin));
        }
        self->vecs_1c0.end = b;
    }
    if (msg.p != msg.buf) sub_140af1ff0(msg.p, msg.cap + 1);
    return 0;
}

// ---------------------------------------------------------------- 0x14071df70
std::uint64_t LuaClientReset(LuaClientState435* self) {
    self->value_130 = 0;
    std::memset(self->block_c0, 0, 0x70);  // +0xc0 .. +0x12f (incl. expected hash)
    std::uint8_t* cap = self->manifest_bytes.cap;
    self->state_68 = 0;
    self->flag_91 = 0;
    self->flag_93 = 0;
    std::uint8_t* old = self->manifest_bytes.begin;
    self->manifest_bytes.cap = nullptr;
    self->manifest_bytes.begin = nullptr;
    self->manifest_bytes.end = nullptr;
    if (old != nullptr) sub_140af1ff0(old, static_cast<std::uint64_t>(cap - old));

    std::uint8_t* eb = self->entries.begin;
    std::uint8_t* ee = self->entries.end;
    self->value_170 = 0xc4e900020002ull;
    self->hash_150.q[0] = 0;
    self->hash_150.q[1] = 0;
    std::uint8_t* ec = self->entries.cap;
    self->value_178 = 0x200000001ull;
    self->entries.cap = nullptr;
    self->hash_150.q[2] = 0;
    self->hash_150.q[3] = 0;
    self->entries.begin = nullptr;
    self->entries.end = nullptr;
    if (eb != ee) DestroyEntries435(eb, ee);
    if (eb != nullptr) sub_140af1ff0(eb, static_cast<std::uint64_t>(ec - eb));

    ClearVecOfVecs435(&self->vecs_1a8);
    ClearVecOfVecs435(&self->vecs_1c0);

    self->error_a0.p[0] = 0;
    self->error_a0.len = 0;
    self->size_98 = 0;
    self->value_9c = -1;
    self->value_198 = 0;
    self->value_1a0 = 0;
    return 0xffffffff00000000ull;
}

// ---------------------------------------------------------------- 0x14071e2c0
// Validate the downloaded manifest against the expected hash/size and the
// format limits, then parse it into self->entries.
void LuaClientLoadManifest(LuaClientState435* self) {
    if (((self->hash_150.q[0] ^ self->expected_hash_f0.q[0]) | (self->hash_150.q[1] ^ self->expected_hash_f0.q[1])) != 0)
        ThrowManifestInvalid435();
    if (((self->hash_150.q[2] ^ self->expected_hash_f0.q[2]) | (self->hash_150.q[3] ^ self->expected_hash_f0.q[3])) != 0)
        ThrowManifestInvalid435();
    std::uint8_t* data = self->manifest_bytes.begin;
    std::uint64_t size = self->size_98;
    if (size != static_cast<std::uint64_t>(self->manifest_bytes.end - data)) ThrowManifestInvalid435();

    ManifestLimits435 lim = self->limits;
    bool out_of_range = (lim.v[1] - 1 > 0xff) | (lim.v[0] - 1 > 0x1f) | (lim.v[2] - 1 > 0x3ffff) |
                        (lim.v[3] - 1 > 0x3fffff);
    if (out_of_range || lim.v[4] - 1 > 0x1ffff) sub_140b97820();

    ManifestParse435 res;
    {
        ByteSpan435 span{data, size};
        bool rejected = false;
        try {
            sub_140948100(&res, &span, &lim);
        } catch (const std::invalid_argument&) {
            rejected = true;
        } catch (const gt::DecodeError&) {
            rejected = true;
        }
        if (rejected) ThrowManifestInvalid435();
    }
    FreeEntries435(&res.entries);

    Hash32_435 h;
    {
        ByteSpan435 span{self->manifest_bytes.begin,
                         static_cast<std::uint64_t>(self->manifest_bytes.end - self->manifest_bytes.begin)};
        sub_140946660(&h, &span);
    }
    if (((self->hash_150.q[0] ^ h.q[0]) | (self->hash_150.q[1] ^ h.q[1])) != 0) ThrowManifestInvalid435();
    if (((self->hash_150.q[2] ^ h.q[2]) | (self->hash_150.q[3] ^ h.q[3])) != 0) ThrowManifestInvalid435();

    {
        ManifestLimits435 lim2 = self->limits;
        ByteSpan435 span{self->manifest_bytes.begin,
                         static_cast<std::uint64_t>(self->manifest_bytes.end - self->manifest_bytes.begin)};
        sub_140948100(&res, &span, &lim2);
    }
    std::uint8_t* ob = self->entries.begin;
    std::uint8_t* oe = self->entries.end;
    self->value_170 = res.value_00;
    self->entries.begin = res.entries.begin;
    self->entries.end = res.entries.end;
    std::uint8_t* oc = self->entries.cap;
    self->value_178 = res.value_08;
    res.entries.begin = nullptr;
    res.entries.end = nullptr;
    self->entries.cap = res.entries.cap;
    res.entries.cap = nullptr;
    if (ob != oe) DestroyEntries435(ob, oe);
    if (ob != nullptr) sub_140af1ff0(ob, static_cast<std::uint64_t>(oc - ob));
    FreeEntries435(&res.entries);
}

// ---------------------------------------------------------------- 0x14071e9b0
std::uint32_t ReadRecordU32(BinReader435* r) {
    std::uint64_t pos = r->pos;
    if (r->size - pos <= 3) ThrowTruncatedRecord435();
    const std::uint8_t* d = r->data;
    r->pos = pos + 4;
    return (static_cast<std::uint32_t>(d[pos + 1]) << 8) | (static_cast<std::uint32_t>(d[pos + 2]) << 16) |
           static_cast<std::uint32_t>(d[pos]) | (static_cast<std::uint32_t>(d[pos + 3]) << 24);
}

// ---------------------------------------------------------------- 0x14071ea60
// std::vector<HANDLE>::~vector() with CloseHandle for every handle other than
// 0 and INVALID_HANDLE_VALUE.
void DestroyHandleVector(VecRaw435* v) {
    HANDLE* end = reinterpret_cast<HANDLE*>(v->end);
    HANDLE* it = reinterpret_cast<HANDLE*>(v->begin);
    if (end != it) {
        do {
            HANDLE h = *it;
            if (reinterpret_cast<std::uintptr_t>(h) - 1 <= 0xfffffffffffffffdull) CloseHandle(h);
            ++it;
        } while (end != it);
        it = reinterpret_cast<HANDLE*>(v->begin);
    }
    if (it != nullptr)
        sub_140af1ff0(it, static_cast<std::uint64_t>(v->cap - reinterpret_cast<std::uint8_t*>(it)));
}

}  // namespace gt::lua_bridge

GB_HOOK(0x14071cfc0, gt::lua_bridge::PathFilename)
GB_HOOK(0x14071d270, gt::lua_bridge::ReadRecordBytes)
GB_HOOK(0x14071d300, gt::lua_bridge::ReadRecordByte)
GB_HOOK(0x14071d390, gt::lua_bridge::JoinWithBackslash)
GB_HOOK(0x14071daf0, gt::lua_bridge::LuaClientFail)
GB_HOOK(0x14071dd00, gt::lua_bridge::LuaClientAdvanceClock)
GB_HOOK(0x14071df70, gt::lua_bridge::LuaClientReset)
GB_HOOK(0x14071e2c0, gt::lua_bridge::LuaClientLoadManifest)
GB_HOOK(0x14071e9b0, gt::lua_bridge::ReadRecordU32)
GB_HOOK(0x14071ea60, gt::lua_bridge::DestroyHandleVector)
