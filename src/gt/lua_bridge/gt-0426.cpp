// Batch gt-0426 (index 425): seven gt-app functions in 0x1406dc150..0x1406dceae.
//
//   0x1406dc150  count of std::map nodes whose string key equals a string
//   0x1406dc1f0  reverse scan of a 0xf8-stride vector (point-in-rect, then coords)
//   0x1406dc430  std::filesystem::path::operator=(path&&)       (inlined, LTO)
//   0x1406dc580  std::filesystem::path::extension() const       (inlined, LTO)
//   0x1406dc8e0  lambda: append uint32 length prefix + bytes to vector<uint8_t>
//                ("local Lua catalog field exceeds uint32")
//   0x1406dcdb0  bool predicate on flags at +0x22a/+0x22b/+0x22d
//   0x1406dcdf0  destructor: two std::string + variant at +0x78 (index +0xa8)
//
// Translated from text/chunks/1406d1bf0.asm (Hex-Rays drops the _Impl* argument
// of _Impl_deleter, mis-types the return of 0x1406dcdf0 and merges landing
// pads).  Landing pads are reproduced with RAII guards.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_425_types.hpp"

using gt::lua_bridge::ByteVecRaw425;
using gt::lua_bridge::FsExtPairRaw425;
using gt::lua_bridge::FsPathRaw425;
using gt::lua_bridge::HitEntryRaw425;
using gt::lua_bridge::HitResultRaw425;
using gt::lua_bridge::HitVecRaw425;
using gt::lua_bridge::RbMapRaw425;
using gt::lua_bridge::RbNodeRaw425;
using gt::lua_bridge::WStrRaw425;

extern "C" {
// CRT import thunks
int sub_1409e1468(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");  // memcmp (import thunk)
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");  // memcpy (import thunk)
// runtime
void* sub_140aec260(void* node);                                    // _Rb_tree_increment
void sub_140a9c5d0(FsPathRaw425* p);                                // path::_M_split_cmpts
void sub_140a2f180(void* deleter, void* impl);                      // path::_List::_Impl_deleter::operator()
void sub_140a2e420(FsExtPairRaw425* out, const FsPathRaw425* p);   // path::_M_find_extension
void sub_140a9d820(void* list);                                     // path::_List::_List()
char16_t* sub_140ad68f0(WStrRaw425* s, std::uint64_t* cap, std::uint64_t old);  // wstring::_M_create
void sub_140ad3860(WStrRaw425* s);                                  // wstring::_M_dispose
void sub_140af1ff0(void* p, std::uint64_t size);                    // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                            // operator new(size_t)
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);              // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99a30(const char* what);                  // std::__throw_length_error
void* sub_140af2120(std::uint64_t size);                            // __cxa_allocate_exception
void sub_140aa9170(void* obj, const char* what);                    // std::runtime_error::runtime_error(const char*)
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void* dtor);  // __cxa_throw
void sub_140af2410(void* obj);                                      // __cxa_free_exception
void sub_140aa92d0(void* obj);                                      // std::runtime_error::~runtime_error
// original code
void* sub_14016d420(ByteVecRaw425* v, std::uint8_t* pos, const char* first, const char* last);  // vector<uint8_t> range insert
void sub_140633530(void* p);
void sub_1406336a0(void* p);
}

namespace gt::lua_bridge {

// ---------------------------------------------------------------- 0x1406dc150
std::uint64_t sub_1406dc150(RbMapRaw425** pmap, const gt::enet::RawString* key) {
    std::uint64_t len = key->n;
    RbMapRaw425* map = *pmap;
    if (len == 0) return map->node_count;
    RbNodeRaw425* node = static_cast<RbNodeRaw425*>(map->leftmost);
    void* end = map->header;
    if (end == node) return 0;
    std::uint64_t node_len = node->key_len;
    std::uint64_t count = 0;
    for (;;) {
        if (len == node_len) count += (sub_1409e1468(node->key_p, key->p, len) == 0) ? 1u : 0u;
        node = static_cast<RbNodeRaw425*>(sub_140aec260(node));
        if (end == node) break;
        node_len = node->key_len;
    }
    return count;
}

// ---------------------------------------------------------------- 0x1406dc1f0
static inline bool finite_425(double v) {
    // ucomisd DBL_MAX, |v| ; jc skip  -> continue only if |v| <= DBL_MAX and ordered
    double a = __builtin_fabs(v);
    return a <= 1.7976931348623157e308;
}

HitResultRaw425* sub_1406dc1f0(HitResultRaw425* out, const HitVecRaw425* vec, double px, double py,
                               std::int32_t c40, std::int32_t c44) {
    HitEntryRaw425* end = vec->end;
    HitEntryRaw425* begin = vec->begin;
    if (end != begin) {
        HitEntryRaw425* it = end;
        do {
            HitEntryRaw425* e = it - 1;
            if (e->kind_38 == 1 && e->flag_4b != 0 && e->flag_49 != 0) {
                double x = e->rect_90[0], y = e->rect_90[1], w = e->rect_90[2], h = e->rect_90[3];
                if (finite_425(x) && finite_425(y) && finite_425(w) && finite_425(h) && w > 0.0 &&
                    h > 0.0 && px >= x && w + x > px && py >= y && h + y > py) {
                    out->kind = 2;
                    out->value_08 = e->value_00;
                    std::memcpy(&out->coord_10, &e->coord_40, 8);
                    out->rect_18[0] = x;
                    out->rect_18[1] = y;
                    out->rect_18[2] = w;
                    out->rect_18[3] = h;
                    return out;
                }
            }
            it = e;
        } while (it != begin);

        it = end;
        do {
            HitEntryRaw425* e = it - 1;
            std::int32_t kind = e->kind_38;
            if (kind == 1 && e->flag_4b != 0 && c40 == e->coord_40 && c44 == e->coord_44) {
                out->kind = kind;
                out->value_08 = e->value_00;
                out->coord_10 = e->coord_40;
                out->coord_14 = e->coord_44;
                out->rect_18[0] = e->rect_90[0];
                out->rect_18[1] = e->rect_90[1];
                out->rect_18[2] = e->rect_90[2];
                out->rect_18[3] = e->rect_90[3];
                return out;
            }
            it = e;
        } while (begin != it);
    }
    out->kind = 0;
    out->value_08 = 0;
    out->coord_10 = 0;
    out->coord_14 = 0;
    out->rect_18[0] = 0.0;
    out->rect_18[1] = 0.0;
    out->rect_18[2] = 0.0;
    out->rect_18[3] = 0.0;
    return out;
}

// ---------------------------------------------------------------- 0x1406dc430
// std::filesystem::path::operator=(path&& p)
void PathMoveAssign(FsPathRaw425* self, FsPathRaw425* p) {
    if (p == self) return;
    WStrRaw425& d = self->pathname;
    WStrRaw425& s = p->pathname;
    char16_t* dp = d.p;
    char16_t* sp = s.p;
    char16_t* slocal = s.buf;
    std::uint64_t slen = s.len;
    char16_t* zero_at;  // rcx at the common tail: p's buffer
    if (dp == d.buf) {
        if (sp != slocal) {
            d.p = sp;
            d.len = slen;
            d.cap = s.cap;
            s.p = slocal;
            zero_at = slocal;
            goto tail;
        }
    } else if (sp != slocal) {
        std::uint64_t oldcap = d.cap;
        d.p = sp;
        d.len = slen;
        d.cap = s.cap;
        if (dp == nullptr) {
            s.p = slocal;
            zero_at = slocal;
        } else {
            s.p = dp;
            s.cap = oldcap;
            zero_at = dp;
        }
        goto tail;
    }
    // both strings end up in d's existing buffer: copy characters
    if (p == self) {
        zero_at = sp;
        goto tail;
    }
    {
        char16_t* dst = dp;
        if (slen != 0) {
            if (slen != 1) {
                sub_1409e1470(dp, slocal, slen + slen);
                slen = s.len;
                dst = d.p;
                sp = s.p;
            } else {
                dp[0] = s.buf[0];
            }
        }
        dst[slen] = 0;
        d.len = slen;
        zero_at = sp;
    }
tail:
    {
        void* moved = p->cmpts;
        zero_at[0] = 0;
        p->cmpts = nullptr;
        void* old = self->cmpts;
        s.len = 0;
        self->cmpts = moved;
        if (old != nullptr) sub_140a2f180(&self->cmpts, old);
    }
    s.p[0] = 0;
    s.len = 0;
    sub_140a9c5d0(p);
}

// ---------------------------------------------------------------- 0x1406dc580
// std::filesystem::path::extension() const
namespace {
struct ExtResultGuard425 {
    FsPathRaw425* r;
    WStrRaw425* tmp;
    ~ExtResultGuard425() {
        if (r) {
            if (r->cmpts != nullptr) sub_140a2f180(&r->cmpts, r->cmpts);
            sub_140ad3860(&r->pathname);
            sub_140ad3860(tmp);
        }
    }
};
}  // namespace

FsPathRaw425* PathExtension(FsPathRaw425* result, const FsPathRaw425* self) {
    FsExtPairRaw425 ext;
    sub_140a2e420(&ext, self);
    std::uint64_t pos = ext.pos;
    if (pos == ~0ull || ext.str == nullptr) {
        result->pathname.len = 0;
        result->pathname.p = result->pathname.buf;
        result->pathname.buf[0] = 0;
        sub_140a9d820(&result->cmpts);
        return result;
    }
    std::uint64_t size = ext.str->len;
    if (size < pos)
        sub_140b99ad0(GB_GP(const char, 0x140c9ca18), GB_GP(const char, 0x140c9c9fe), pos, size);

    WStrRaw425& r = result->pathname;
    std::uint64_t bytes = (size - pos) * 2;
    WStrRaw425 tmp;
    tmp.p = tmp.buf;
    const char16_t* src = ext.str->p + pos;
    std::uint64_t n = bytes >> 1;
    if (bytes > 0xe) {
        tmp.p = sub_140ad68f0(&tmp, &n, 0);
        tmp.cap = n;
        sub_1409e1470(tmp.p, src, bytes);
        tmp.p[n] = 0;
        if (tmp.p != tmp.buf) {
            r.p = tmp.p;
            r.cap = tmp.cap;
        } else {
            r.p = r.buf;
            std::memcpy(r.buf, tmp.buf, n * 2 + 2);
        }
    } else if (n == 1) {
        r.p = r.buf;
        tmp.buf[1] = 0;
        tmp.buf[0] = src[0];
        std::memcpy(r.buf, tmp.buf, n * 2 + 2);
    } else if (n == 0) {
        tmp.buf[0] = 0;
        r.p = r.buf;
        std::memcpy(r.buf, tmp.buf, n * 2 + 2);
    } else {
        sub_1409e1470(tmp.buf, src, bytes);
        tmp.p[n] = 0;
        r.p = r.buf;
        std::memcpy(r.buf, tmp.buf, n * 2 + 2);
    }
    r.len = n;
    tmp.p = tmp.buf;
    tmp.buf[0] = 0;
    tmp.len = 0;
    sub_140a9d820(&result->cmpts);
    {
        ExtResultGuard425 guard{result, &tmp};
        sub_140a9c5d0(result);
        guard.r = nullptr;
    }
    if (tmp.p != tmp.buf) sub_140af1ff0(tmp.p, tmp.cap * 2 + 2);
    return result;
}

// ---------------------------------------------------------------- 0x1406dc8e0
namespace {
[[noreturn]] void throw_catalog_overflow_425() {
    void* exc = sub_140af2120(16);
    struct FreeGuard {
        void* e;
        ~FreeGuard() {
            if (e) sub_140af2410(e);
        }
    } guard{exc};
    sub_140aa9170(exc, GB_GP(const char, 0x140c9ca50));  // "local Lua catalog field exceeds uint32"
    guard.e = nullptr;
    sub_140af2760(exc, GB_G(void*, 0x140d06a50), GB_GP(void, 0x140aa92d0));
}

// vector<unsigned char>::push_back(b), _M_realloc_append inlined.
inline void push_byte_425(ByteVecRaw425* v, std::uint8_t b) {
    if (v->cap != v->end) {
        *v->end = b;
        v->end += 1;
        return;
    }
    std::uint8_t* old = v->begin;
    std::uint64_t size = static_cast<std::uint64_t>(v->end - old);
    const std::uint64_t max = 0x7fffffffffffffffull;
    if (size == max) sub_140b99a30(GB_GP(const char, 0x140c9c9e4));  // "vector::_M_realloc_append"
    std::uint64_t grow = size != 0 ? size : 1;
    std::uint64_t newcap = grow + size;
    if (newcap > max) newcap = max;
    std::uint8_t* nb = static_cast<std::uint8_t*>(sub_140af2030(newcap));
    nb[size] = b;
    if (size != 0) nb = static_cast<std::uint8_t*>(sub_1409e1470(nb, old, size));
    std::uint8_t* nend = nb + size + 1;
    if (old != nullptr) sub_140af1ff0(old, static_cast<std::uint64_t>(v->cap - old));
    v->begin = nb;
    v->end = nend;
    v->cap = nb + newcap;
}
}  // namespace

void* AppendLengthPrefixed(ByteVecRaw425** closure, const gt::enet::RawString* field) {
    std::uint64_t len = field->n;
    if ((len >> 32) != 0) throw_catalog_overflow_425();
    push_byte_425(*closure, static_cast<std::uint8_t>(len));
    push_byte_425(*closure, static_cast<std::uint8_t>(len >> 8));
    push_byte_425(*closure, static_cast<std::uint8_t>(len >> 16));
    push_byte_425(*closure, static_cast<std::uint8_t>(len >> 24));
    ByteVecRaw425* v = *closure;
    return sub_14016d420(v, v->end, field->p, field->p + field->n);
}

// ---------------------------------------------------------------- 0x1406dcdb0
std::uint32_t sub_1406dcdb0(const void* self) {
    std::uint8_t f22b = GB_FIELD(std::uint8_t, self, 0x22b);
    if (f22b == 0) return 0;
    void* p = GB_FIELD(void*, self, 0xd0);
    if (p == nullptr) return 0;
    if (GB_FIELD(std::int32_t, *static_cast<void**>(p), 0x68) != 7) return 0;
    if (GB_FIELD(std::uint8_t, self, 0x22a) != 0) return 0;
    return GB_FIELD(std::uint8_t, self, 0x22d) ^ 1u;
}

// ---------------------------------------------------------------- 0x1406dcdf0
// layout: std::string at +0x38 (SSO +0x48), +0x58 (SSO +0x68);
//         variant storage +0x78, index (signed char) +0xa8
void sub_1406dcdf0(void* self) {
    std::int64_t idx = GB_FIELD(std::int8_t, self, 0xa8);
    if (static_cast<std::int8_t>(idx) != -1 && static_cast<std::uint64_t>(idx) > 3) {
        if (idx == 5) {
            sub_140633530(&GB_FIELD(std::uint8_t, self, 0x78));
        } else if (idx == 6) {
            sub_1406336a0(GB_FIELD(void*, self, 0x88));
        } else {
            char* p = GB_FIELD(char*, self, 0x78);
            if (p != &GB_FIELD(char, self, 0x88)) sub_140af1ff0(p, GB_FIELD(std::uint64_t, self, 0x88) + 1);
        }
    }
    {
        char* p = GB_FIELD(char*, self, 0x58);
        if (p != &GB_FIELD(char, self, 0x68)) sub_140af1ff0(p, GB_FIELD(std::uint64_t, self, 0x68) + 1);
    }
    {
        char* p = GB_FIELD(char*, self, 0x38);
        if (p != &GB_FIELD(char, self, 0x48)) sub_140af1ff0(p, GB_FIELD(std::uint64_t, self, 0x48) + 1);
    }
}

}  // namespace gt::lua_bridge

GB_HOOK(0x1406dc150, gt::lua_bridge::sub_1406dc150)
GB_HOOK(0x1406dc1f0, gt::lua_bridge::sub_1406dc1f0)
GB_HOOK(0x1406dc430, gt::lua_bridge::PathMoveAssign)
GB_HOOK(0x1406dc580, gt::lua_bridge::PathExtension)
GB_HOOK(0x1406dc8e0, gt::lua_bridge::AppendLengthPrefixed)
GB_HOOK(0x1406dcdb0, gt::lua_bridge::sub_1406dcdb0)
GB_HOOK(0x1406dcdf0, gt::lua_bridge::sub_1406dcdf0)
