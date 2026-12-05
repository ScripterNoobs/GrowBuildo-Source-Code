// Batch gt-0496 (index 495): world / tiles / rendering and the
// test/verification harness, 0x1408430b0..0x140849a60 (text/chunks/14083dec0.asm).
//
// 0x140843190..0x140843ec0: the tile (de)serializer (TileSerializer, see
// batch_495_types.hpp): little-endian u8/u16/u32/string/u32-vector fields,
// std::out_of_range "Tile serialization output overrun"/"... offset overflow"
// on the write side and std::runtime_error-like "Truncated tile serialization"
// (0x140ac6080) on the read side.
// 0x1408445c0..0x140848f90: the verification harness that re-runs original
// (ARM) client drawing code through std::function callbacks; "(original
// fault)" exceptions reproduce the original's faults.
// Translated from the disassembly (Hex-Rays used as a hint only).
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_495_types.hpp"

extern "C" {
// runtime
void* sub_140af2120(std::uint64_t size);                                      // __cxa_allocate_exception
void sub_140af2410(void* e);                                                  // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void (*dtor)(void*));   // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                            // std::__throw_bad_function_call
void sub_140aa9330(void* e, const char* what);   // std::out_of_range(const char*)
void sub_140aa9490(void* e);                     // ~out_of_range
void sub_140ac6080(void* e, const char* what);   // "Truncated tile serialization" exception ctor
void sub_140ac61e0(void* e);                     // its dtor
void sub_140aa5ba0(void* e, const char* what);   // std::logic_error(const char*)
void sub_140aa5c90(void* e, const void* str);    // std::logic_error(const std::string&)
void sub_140aa5e20(void* e);                     // ~logic_error
void sub_140aa8fb0(void* e, const char* what);   // exception ctor (typeinfo via 0x140d06a40)
void sub_140aa9110(void* e);                     // its dtor
void sub_140075c40(void* str, const char* s, void* alloc);   // std::string(const char*, const alloc&)
void* sub_140ad0ee0(void* str, const void* other);           // std::string::append(const std::string&)
void sub_140ad27c0(void* str, void* other);                  // std::string(std::string&&)
void sub_140acf650(void* str);                               // std::string::~string
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140aa9170(void* e, const char* what);   // std::length_error(const char*)
void sub_140aa92d0(void* e);                     // ~length_error
[[noreturn]] void sub_140b99a30(const char* what);           // std::__throw_length_error
void* sub_140af2030(std::uint64_t size);                     // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);             // operator delete(void*, size_t)

// original code
std::uint64_t sub_14016d2e0(void* vec, std::uint64_t n);              // vector<uint8_t>::_M_default_append
void sub_140843190(void* serializer, std::uint32_t n);       // TileSerializerEnsure
std::uint64_t sub_14073eba0(void* item, std::uint64_t field);
void* sub_140008d50();                                       // lazily created global singleton
void sub_140343500();
void sub_140343590();
void sub_140344560();
void sub_140349c30();
void sub_140350e00();
void sub_140350e70();
void* sub_140348ff0(void* self, void* value);
void sub_1405e3160();
std::uint64_t sub_1402c74d0(void* list, std::uint32_t index, const void* pos, float scale, std::int32_t a5,
                   std::int32_t a6, std::int32_t a7, std::int32_t a8, std::int32_t a9);
}

namespace gt::world {

using gt::batch495::ByteVec;
using gt::batch495::TileSerializer;

namespace {

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

inline char* P(void* base, std::uintptr_t off) { return static_cast<char*>(base) + off; }

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// throw std::out_of_range(what)  (typeinfo *0x140d06a60, dtor 0x140aa9490)
[[noreturn]] void ThrowOutOfRange(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa9330(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a60), &sub_140aa9490);
}

// throw "Truncated tile serialization"  (typeinfo *0x140d06aa0, dtor 0x140ac61e0)
[[noreturn]] void ThrowTruncated() {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140ac6080(e, GB_GP(const char, 0x140cc18fa));
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

// throw std::logic_error(what)  (typeinfo *0x140d06a10, dtor 0x140aa5e20)
[[noreturn]] void ThrowLogic(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), &sub_140aa5e20);
}

[[noreturn]] void ThrowOverrun() { ThrowOutOfRange(GB_GP(const char, 0x140cc18d8)); }
[[noreturn]] void ThrowOffsetOverflow() { ThrowOutOfRange(GB_GP(const char, 0x140cc18a8)); }

// std::function call helpers: check the manager, then call the invoker with
// the functor storage address.
inline void* FnBase(void* obj, std::uintptr_t off) { return P(obj, off); }
inline void CheckFn(void* obj, std::uintptr_t off) {
    if (F<void*>(obj, off + 0x10) == nullptr) sub_140b99cb0();
}
template <class Sig>
inline Sig* FnInv(void* obj, std::uintptr_t off) {
    return reinterpret_cast<Sig*>(F<void*>(obj, off + 0x18));
}

// Ensure room for n more bytes at *offset (write side, no offset update).
inline void EnsureRoomN(TileSerializer* s, std::uint32_t n) {
    std::int32_t off = static_cast<std::int32_t>(*s->offset);
    if (off < 0 || static_cast<std::uint32_t>(0x7fffffff - off) < n) ThrowOffsetOverflow();
    std::uint64_t need = static_cast<std::uint64_t>(n) + static_cast<std::uint32_t>(off);
    ByteVec* v = s->buf;
    std::uint64_t have = static_cast<std::uint64_t>(v->end - v->begin);
    if (have < need) {
        if (!s->growable) ThrowOverrun();
        sub_14016d2e0(v, need - have);
    }
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1408430b0: element *index of a 280-byte (0x118) record vector, field 4.
std::uint64_t TileRecordField4(void* const* owner, const std::uint16_t* index) {
    char* vec = static_cast<char*>(*owner);
    std::uint64_t idx = *index;
    char* begin = F<char*>(vec, 0x8);
    std::uint64_t n = static_cast<std::uint64_t>((F<char*>(vec, 0x10) - begin) >> 3) *
                      0xaf8af8af8af8af8bull;
    if (idx < n) return sub_14073eba0(begin + idx * 0x118, 4);
    return 0;
}

// 0x140843100: (*owner)->u32 vector at +0x70, bounds-checked read.
std::uint32_t TileOwnedVectorAt(void* const* const* owner, const std::int32_t* index) {
    char* obj = static_cast<char*>(**owner);
    if (obj == nullptr) return 0;
    std::int32_t i = *index;
    if (i >= 0) {
        std::uint32_t* b = F<std::uint32_t*>(obj, 0x70);
        std::uint64_t n = static_cast<std::uint64_t>(F<char*>(obj, 0x78) - reinterpret_cast<char*>(b)) >> 2;
        if (static_cast<std::uint64_t>(static_cast<std::uint32_t>(i)) < n) return b[static_cast<std::uint32_t>(i)];
    }
    ThrowOutOfRange(GB_GP(const char, 0x140cc1880));
}

// 0x140843190: ensure room for n bytes at the current write offset.
std::uint64_t TileSerializerEnsure(TileSerializer* s, std::uint32_t n) {
    std::int32_t off = static_cast<std::int32_t>(*s->offset);
    if (off < 0 || static_cast<std::uint32_t>(0x7fffffff - off) < n) ThrowOffsetOverflow();
    std::uint64_t need = static_cast<std::uint64_t>(n) + static_cast<std::uint32_t>(off);
    ByteVec* v = s->buf;
    std::uint64_t have = static_cast<std::uint64_t>(v->end - v->begin);
    if (have < need) {
        if (!s->growable) ThrowOverrun();
        return sub_14016d2e0(v, need - have);
    }
    return n;
}

// 0x140843250: require n readable bytes; returns the remaining byte count.
std::uint64_t TileSerializerRequire(const ByteVec* v, const std::uint32_t* offset, std::uint32_t n) {
    std::uint64_t off = *offset;
    std::uint64_t have = static_cast<std::uint64_t>(v->end - v->begin);
    if (have >= off) {
        std::uint64_t rest = have - off;
        if (rest >= n) return rest;
    }
    ThrowTruncated();
}

// 0x1408432c0: u8 field.
std::uint32_t* TileSerializeU8(TileSerializer* s, std::uint8_t* value) {
    if (s->writing) {
        std::uint8_t b = *value;
        std::uint32_t off = *s->offset;
        if (off > 0x7ffffffe) ThrowOffsetOverflow();
        ByteVec* v = s->buf;
        std::uint8_t* data = v->begin;
        std::uint64_t need = off + 1u;
        std::uint64_t have = static_cast<std::uint64_t>(v->end - data);
        if (have < need) {
            if (!s->growable) ThrowOverrun();
            sub_14016d2e0(v, need - have);
            off = *s->offset;
            data = s->buf->begin;
        }
        data[off] = b;
        std::uint32_t* po = s->offset;
        *po += 1;
        return po;
    }
    ByteVec* v = s->buf;
    std::uint64_t off = *s->offset;
    if (off >= static_cast<std::uint64_t>(v->end - v->begin)) ThrowTruncated();
    *value = v->begin[off];
    std::uint32_t* po = s->offset;
    *po += 1;
    return po;
}

// 0x140843410: u16 field, little endian.
std::uint32_t TileSerializeU16(TileSerializer* s, std::uint16_t* value) {
    if (s->writing) {
        std::uint16_t w = *value;
        std::uint32_t off = *s->offset;
        if (off > 0x7ffffffd) ThrowOffsetOverflow();
        ByteVec* v = s->buf;
        std::uint8_t* data = v->begin;
        std::uint64_t need = off + 2u;
        std::uint64_t have = static_cast<std::uint64_t>(v->end - data);
        if (have < need) {
            if (!s->growable) ThrowOverrun();
            sub_14016d2e0(v, need - have);
            off = *s->offset;
            data = s->buf->begin;
        }
        data[off] = static_cast<std::uint8_t>(w);
        s->buf->begin[static_cast<std::uint32_t>(*s->offset + 1)] = static_cast<std::uint8_t>(w >> 8);
        std::uint32_t r = *s->offset + 2;
        *s->offset = r;
        return r;
    }
    std::uint32_t* po = s->offset;
    std::uint8_t* data = s->buf->begin;
    std::uint32_t off = *po;
    std::uint64_t have = static_cast<std::uint64_t>(s->buf->end - data);
    if (have < off || have - off <= 1) ThrowTruncated();
    std::uint32_t next = *po + 2;
    *value = static_cast<std::uint16_t>(data[off] | (data[static_cast<std::uint32_t>(off + 1)] << 8));
    *po = next;
    return next;
}

// 0x1408435a0: u32 field, little endian.
std::uint64_t TileSerializeU32(TileSerializer* s, std::uint32_t* value) {
    if (s->writing) {
        std::uint32_t d = *value;
        std::uint32_t off = *s->offset;
        if (off > 0x7ffffffb) ThrowOffsetOverflow();
        ByteVec* v = s->buf;
        std::uint8_t* data = v->begin;
        std::uint64_t need = off + 4u;
        std::uint64_t have = static_cast<std::uint64_t>(v->end - data);
        if (have < need) {
            if (!s->growable) ThrowOverrun();
            sub_14016d2e0(v, need - have);
            off = *s->offset;
            data = s->buf->begin;
        }
        data[off] = static_cast<std::uint8_t>(d);
        s->buf->begin[static_cast<std::uint32_t>(*s->offset + 1)] = static_cast<std::uint8_t>(d >> 8);
        s->buf->begin[static_cast<std::uint32_t>(*s->offset + 2)] = static_cast<std::uint8_t>(d >> 16);
        s->buf->begin[static_cast<std::uint32_t>(*s->offset + 3)] = static_cast<std::uint8_t>(d >> 24);
        *s->offset += 4;
        return reinterpret_cast<std::uintptr_t>(s);
    }
    std::uint32_t* po = s->offset;
    std::uint8_t* data = s->buf->begin;
    std::uint32_t off = *po;
    std::uint64_t have = static_cast<std::uint64_t>(s->buf->end - data);
    if (have < off || have - off <= 3) ThrowTruncated();
    std::uint32_t r = (static_cast<std::uint32_t>(data[static_cast<std::uint32_t>(off + 3)]) << 24) |
                      data[off] | (static_cast<std::uint32_t>(data[static_cast<std::uint32_t>(off + 2)]) << 16) |
                      (static_cast<std::uint32_t>(data[static_cast<std::uint32_t>(off + 1)]) << 8);
    *value = r;
    *po += 4;
    return r;
}

// 0x140843770: std::string field: u16 length followed by the bytes.
void TileSerializeString(TileSerializer* s, std::string* str) {
    if (s->writing) {
        std::uint64_t size = str->size();
        std::uint32_t off = *s->offset;
        if (off > 0x7ffffffd) ThrowOffsetOverflow();
        ByteVec* v = s->buf;
        std::uint8_t* data = v->begin;
        std::uint64_t need = off + 2u;
        std::uint64_t have = static_cast<std::uint64_t>(v->end - data);
        if (have < need) {
            if (!s->growable) ThrowOverrun();
            sub_14016d2e0(v, need - have);
            data = s->buf->begin;
            off = *s->offset;
        }
        std::uint16_t len16 = static_cast<std::uint16_t>(size);
        data[off] = static_cast<std::uint8_t>(size);
        std::uint32_t len = len16;
        s->buf->begin[static_cast<std::uint32_t>(*s->offset + 1)] = static_cast<std::uint8_t>(size >> 8);
        std::uint32_t* po = s->offset;
        std::uint32_t cur = *po + 2;
        *po = cur;
        if (static_cast<std::int32_t>(cur) < 0 || 0x7fffffffu - cur < len) ThrowOffsetOverflow();
        ByteVec* bv = s->buf;
        std::uint64_t need2 = static_cast<std::uint64_t>(cur) + len16;
        std::uint64_t have2 = static_cast<std::uint64_t>(bv->end - bv->begin);
        if (have2 < need2) {
            if (!s->growable) ThrowOverrun();
            sub_14016d2e0(bv, need2 - have2);
            po = s->offset;
            cur = *po;
        }
        for (std::uint64_t i = 0; static_cast<std::uint32_t>(i) != len; ++i) {
            std::uint32_t at = cur + static_cast<std::uint32_t>(i);
            s->buf->begin[at] = static_cast<std::uint8_t>(str->data()[i]);
            po = s->offset;
            cur = *po;
        }
        *po = len + cur;
        return;
    }
    std::uint32_t* po = s->offset;
    std::uint8_t* data = s->buf->begin;
    std::uint64_t have = static_cast<std::uint64_t>(s->buf->end - data);
    std::uint32_t off = *po;
    if (have < off || have - off <= 1) ThrowTruncated();
    std::uint32_t lo = data[off];
    std::uint32_t hi = data[static_cast<std::uint32_t>(off + 1)];
    std::uint64_t start = static_cast<std::uint32_t>(*po + 2);
    *po = static_cast<std::uint32_t>(start);
    std::uint32_t len = lo | (hi << 8);
    if (have < start || have - start < len) ThrowTruncated();
    const char* p = reinterpret_cast<const char*>(data + start);
    {
        std::string tmp(p, p + len);
        *str = std::move(tmp);
    }
    *s->offset += len;
}

// 0x140843ec0: u32 vector field (std::vector<uint32_t> at obj+0x70) with an
// explicit element count; the read side resizes the vector to count first.
namespace {
struct U32Vec {
    std::uint32_t* begin;
    std::uint32_t* end;
    std::uint32_t* cap;
};

inline std::uint64_t Bytes(const void* a, const void* b) {
    return static_cast<std::uint64_t>(static_cast<const char*>(b) - static_cast<const char*>(a));
}

// Zero-filled append of n elements; new_size is the requested size.  fill
// selects the _M_fill_append flavour (vs _M_default_append): the length error
// text and the shape of the in-place/realloc paths.
void U32VecAppendZero(U32Vec* v, std::uint64_t n, std::uint64_t new_size, bool fill) {
    std::uint32_t* begin = v->begin;
    std::uint32_t* end = v->end;
    std::uint64_t old_bytes = Bytes(begin, end);
    std::uint64_t size = static_cast<std::uint64_t>(static_cast<std::int64_t>(old_bytes) >> 2);
    if (static_cast<std::uint64_t>(static_cast<std::int64_t>(Bytes(end, v->cap)) >> 2) >= n) {
        if (fill) {
            std::memset(end, 0, n * 4);
            v->end = end + n;
        } else {
            *end = 0;
            std::uint32_t* p = end + 1;
            if (n - 1 != 0) {
                std::memset(p, 0, (n - 1) * 4);
                p = end + n;
            }
            v->end = p;
        }
        return;
    }
    if (0x1fffffffffffffffull - size < n)
        sub_140b99a30(fill ? GB_GP(const char, 0x140cc1931) : GB_GP(const char, 0x140cc1917));
    std::uint64_t len = (n >= size ? n : size) + size;
    std::uint64_t alloc_bytes = len * 4;
    std::uint32_t* nb = static_cast<std::uint32_t*>(sub_140af2030(alloc_bytes));
    std::uint32_t* ne;
    if (fill) {
        ne = static_cast<std::uint32_t*>(std::memset(reinterpret_cast<char*>(nb) + old_bytes, 0, n * 4)) + n;
        if (begin != end) {
            for (std::uint64_t i = 0; i != size; ++i) nb[i] = begin[i];
            sub_140af1ff0(begin, Bytes(begin, v->cap));
        } else if (begin != nullptr) {
            sub_140af1ff0(begin, Bytes(begin, v->cap));
        }
    } else {
        std::uint32_t* at = reinterpret_cast<std::uint32_t*>(reinterpret_cast<char*>(nb) + old_bytes);
        *at = 0;
        if (n - 1 != 0) std::memset(at + 1, 0, (n - 1) * 4);
        if (old_bytes != 0) std::memcpy(nb, begin, old_bytes);
        if (begin != nullptr) sub_140af1ff0(begin, Bytes(begin, v->cap));
        ne = nb + new_size;
    }
    v->begin = nb;
    v->end = ne;
    v->cap = reinterpret_cast<std::uint32_t*>(reinterpret_cast<char*>(nb) + alloc_bytes);
}

inline void U32VecShrink(U32Vec* v, std::uint64_t count) {
    std::uint32_t* p = v->begin + count;
    if (v->end != p) v->end = p;
}

void U32VecWrite(TileSerializer* s, U32Vec* vec, std::uint32_t count) {
    std::uint32_t bytes = count * 4;
    sub_140843190(s, bytes);
    std::uint64_t i = 0;
    std::uint32_t k = 0;
    do {
        ++k;
        std::uint32_t d = vec->begin[i];
        std::uint32_t at = static_cast<std::uint32_t>(i * 4);
        s->buf->begin[static_cast<std::uint32_t>(*s->offset + at)] = static_cast<std::uint8_t>(d);
        s->buf->begin[static_cast<std::uint32_t>(*s->offset + at + 1)] = static_cast<std::uint8_t>(d >> 8);
        s->buf->begin[static_cast<std::uint32_t>(*s->offset + at + 2)] = static_cast<std::uint8_t>(d >> 16);
        s->buf->begin[static_cast<std::uint32_t>(*s->offset + at + 3)] = static_cast<std::uint8_t>(d >> 24);
        ++i;
    } while (k < count);
    *s->offset += bytes;
}
}  // namespace

void TileSerializeU32Vector(TileSerializer* s, char* obj, std::uint32_t count) {
    U32Vec* vec = reinterpret_cast<U32Vec*>(obj + 0x70);
    if (s->writing) {
        if (static_cast<std::int32_t>(count) <= 0) return;
        U32VecWrite(s, vec, count);
        return;
    }
    std::uint64_t size = static_cast<std::uint64_t>(static_cast<std::int64_t>(Bytes(vec->begin, vec->end)) >> 2);
    std::uint32_t size32 = static_cast<std::uint32_t>(size);
    std::uint64_t c64 = count;
    if (size32 < count) {
        if (0x1fffffffu - size32 < count - size32) {
            void* e = sub_140af2120(0x10);
            {
                ExcGuard g{e};
                sub_140aa9170(e, GB_GP(const char, 0x140cc1917));
                g.e = nullptr;
            }
            sub_140af2760(e, GB_G(void*, 0x140d06a50), &sub_140aa92d0);
        }
        if (static_cast<std::int32_t>(count) <= 0) {
            if (size >= c64) {
                if (c64 < size) U32VecShrink(vec, c64);
                return;
            }
            U32VecAppendZero(vec, c64 - size, c64, true);
        } else {
            if (count > 0x3fffffff) ThrowTruncated();
            std::uint64_t have = static_cast<std::uint64_t>(s->buf->end - s->buf->begin);
            std::uint64_t off = *s->offset;
            if (have < off) ThrowTruncated();
            if (have - off < static_cast<std::uint32_t>(count * 4)) ThrowTruncated();
            if (size < c64)
                U32VecAppendZero(vec, c64 - size, c64, true);
            else if (c64 < size)
                U32VecShrink(vec, c64);
        }
    } else if (count < size32) {
        if (size < c64)
            U32VecAppendZero(vec, c64 - size, c64, false);
        else if (c64 < size)
            U32VecShrink(vec, c64);
    }
    if (static_cast<std::int32_t>(count) <= 0) return;
    if (s->writing) {  // re-read by the original after a reallocation
        U32VecWrite(s, vec, count);
        return;
    }
    std::uint32_t* po = s->offset;
    std::uint8_t* data = s->buf->begin;
    std::uint64_t have = static_cast<std::uint64_t>(s->buf->end - data);
    std::uint32_t off = *po;
    std::uint32_t bytes = count * 4;
    if (have < off || have - off < bytes) ThrowTruncated();
    std::uint32_t* out = vec->begin;
    std::uint64_t i = 0;
    do {
        std::uint32_t at = off + static_cast<std::uint32_t>(i) * 4;
        out[i] = ((static_cast<std::uint32_t>(data[static_cast<std::uint32_t>(at + 1)]) << 8) |
                  (static_cast<std::uint32_t>(data[static_cast<std::uint32_t>(at + 2)]) << 16) | data[at]) |
                 (static_cast<std::uint32_t>(data[static_cast<std::uint32_t>(at + 3)]) << 24);
        ++i;
        off = *po;
    } while (static_cast<std::uint32_t>(i) < count);
    *po += bytes;
}

// ---------------------------------------------------------------------------
// Verification harness: callbacks are std::function members of a context
// object (Ctx); every call checks the manager first and throws
// std::bad_function_call (0x140b99cb0) when empty, exactly like the original.
}  // namespace gt::world

namespace gt::testharness {

using gt::world::F;

namespace {

inline void Need(char* ctx, std::uintptr_t off) {
    if (F<void*>(ctx, off + 0x10) == nullptr) sub_140b99cb0();
}
template <class Sig>
inline Sig* Inv(char* ctx, std::uintptr_t off) {
    return reinterpret_cast<Sig*>(F<void*>(ctx, off + 0x18));
}

using Fn0 = void(void*);
using FnPair = std::uint64_t(void*);
using FnHms = void(void*, std::int32_t*, std::int32_t*, std::int32_t*);
using FnDraw13 = std::uint64_t(void*, float*, float*, std::int32_t*, std::int32_t*, void*, void*, std::int32_t*,
                               std::int32_t*, float*, std::int32_t*, std::int32_t*, std::uint8_t*, std::uint8_t*);

inline std::uint64_t CallPair(char* ctx) {
    Need(ctx, 0x20);
    return Inv<FnPair>(ctx, 0x20)(ctx + 0x20);
}
inline void Call3a0(char* ctx) {
    Need(ctx, 0x3a0);
    Inv<Fn0>(ctx, 0x3a0)(ctx + 0x3a0);
}

}  // namespace

// 0x1408445c0: draw two clock hands (minutes / hours) centred in a rect.
// xmm0..xmm3 = x, y, w, h; ctx on the stack.
std::uint64_t DrawClockHands(float x, float y, float w, float h, char* ctx) {
    std::int32_t hours = 0;
    std::int32_t minutes = 0;
    std::int32_t seconds = 0;
    Need(ctx, 0x3c0);
    Inv<FnHms>(ctx, 0x3c0)(ctx + 0x3c0, &hours, &minutes, &seconds);
    float half = 0.5f;
    float cx = w * half;
    float frac = static_cast<float>(minutes * 60 + seconds) / 3600.0f;
    float cy = h * half;
    cx = cx + x;
    cy = cy + y;
    Call3a0(ctx);
    std::uint64_t pair = CallPair(ctx);
    {
        std::uint8_t b0 = 0;
        float px = cx;
        float py = cy;
        std::int32_t a = 2;
        std::int32_t b = 4;
        std::int32_t lo = static_cast<std::int32_t>(pair);
        std::int32_t hi = static_cast<std::int32_t>(pair >> 32);
        std::int32_t one = 1;
        std::int32_t neg = -1;
        float angle = frac * 360.0f;
        std::int32_t z0 = 0;
        std::int32_t z1 = 0;
        std::uint8_t b1 = 0;
        Need(ctx, 0x380);
        Inv<FnDraw13>(ctx, 0x380)(ctx + 0x380, &px, &py, &a, &b, &lo, &hi, &one, &neg, &angle, &z0, &z1, &b0,
                                  &b1);
    }
    Call3a0(ctx);
    pair = CallPair(ctx);
    std::int32_t total = hours * 3600 + minutes * 60 + seconds;
    std::int32_t a = 3;
    std::int32_t b = 4;
    std::int32_t lo = static_cast<std::int32_t>(pair);
    std::int32_t hi = static_cast<std::int32_t>(pair >> 32);
    std::uint8_t b0 = 0;
    std::uint8_t b1 = 0;
    float angle = static_cast<float>(total) / 43200.0f * 360.0f;
    std::int32_t one = 1;
    std::int32_t neg = -1;
    std::int32_t z0 = 0;
    std::int32_t z1 = 0;
    float px = cx;
    float py = cy;
    Need(ctx, 0x380);
    return Inv<FnDraw13>(ctx, 0x380)(ctx + 0x380, &px, &py, &a, &b, &lo, &hi, &one, &neg, &angle, &z0, &z1, &b0,
                                     &b1);
}

// 0x1408449c0: draw a rotated sprite; frame <= 20 maps to frame*360/20
// degrees, otherwise the angle comes from two callbacks (value % 360).
std::uint64_t DrawRotatingSprite(float x, float y, std::int32_t frame, char* ctx) {
    float angle;
    if (frame > 20) {
        Need(ctx, 0x60);
        std::int32_t v = reinterpret_cast<std::int32_t (*)(void*)>(F<void*>(ctx, 0x78))(ctx + 0x60);
        Need(ctx, 0x80);
        std::uint32_t r = reinterpret_cast<std::uint32_t (*)(void*, std::int32_t*)>(F<void*>(ctx, 0x98))(ctx + 0x80, &v);
        angle = static_cast<float>(static_cast<std::int32_t>(r % 360u));
    } else {
        angle = static_cast<float>(frame * 360) / 20.0f;
    }
    std::uint64_t p0 = CallPair(ctx);
    float ox;
    {
        std::uint32_t lo = static_cast<std::uint32_t>(p0);
        std::memcpy(&ox, &lo, 4);
    }
    ox = ox * 5.5f;
    std::uint64_t p1 = CallPair(ctx);
    float oy;
    {
        std::uint32_t hi = static_cast<std::uint32_t>(p1 >> 32);
        std::memcpy(&oy, &hi, 4);
    }
    oy = oy * 9.5f;
    Call3a0(ctx);
    ox = ox + x;
    oy = oy + y;
    std::uint64_t p2 = CallPair(ctx);
    float sx;
    float sy;
    {
        std::uint32_t lo = static_cast<std::uint32_t>(p2);
        std::uint32_t hi = static_cast<std::uint32_t>(p2 >> 32);
        std::memcpy(&sx, &lo, 4);
        std::memcpy(&sy, &hi, 4);
    }
    std::uint8_t b0 = 0;
    std::uint8_t b1 = 0;
    float px = ox;
    float py = oy;
    std::int32_t a = 2;
    std::int32_t b = 4;
    float s0 = sx * 0.3f;
    float s1 = sy * 0.3f;
    std::int32_t one = 1;
    std::int32_t neg = -1;
    float ang = angle;
    std::int32_t z0 = 0;
    std::int32_t z1 = 0;
    Need(ctx, 0x380);
    return Inv<FnDraw13>(ctx, 0x380)(ctx + 0x380, &px, &py, &a, &b, &s0, &s1, &one, &neg, &ang, &z0, &z1, &b0, &b1);
}

// 0x140844c90: draw a list of tile objects (vector<Item*>); state id 0x22
// draws with an animated sheet frame computed from the item kind.
namespace {
struct InfoBuf {
    alignas(8) std::uint8_t b[0x40];
};
using FnInfo = void(void* result, void* functor, const void* arg);
using FnPos = void(void* functor, float*, float*, float*, float*);
using FnPlace = void(void*, std::uint16_t*, std::int32_t*, float*, float*, std::int32_t*, void*, std::uint8_t*,
                     std::uint8_t*);

// Decide whether an item is drawn by the plain path (true) or the alternate
// path (false); also computes its screen position into px/py.
bool ItemPlain(char* state, char* ctx, char* it, float* px, float* py, InfoBuf* buf) {
    *px = 0.0f;
    *py = 0.0f;
    std::uint16_t uv = F<std::uint16_t>(it, 0xc);
    float fx = static_cast<float>(static_cast<std::int32_t>(uv & 0xff)) * 32.0f;
    float fy = static_cast<float>(static_cast<std::int32_t>(uv >> 8)) * 32.0f;
    Need(ctx, 0x0);
    Inv<FnPos>(ctx, 0x0)(ctx, &fx, &fy, px, py);
    std::uint16_t id = F<std::uint16_t>(it, 0xa);
    if (id == 0) return false;
    std::uint16_t a1 = id;
    Need(ctx, 0x120);
    Inv<FnInfo>(ctx, 0x120)(buf, ctx + 0x120, &a1);
    if ((buf->b[0x13] & 0x20) != 0) return false;
    if (F<std::int32_t>(state, 0x18) != 0) return true;
    std::uint16_t a2 = F<std::uint16_t>(it, 0xa);
    Need(ctx, 0x120);
    Inv<FnInfo>(ctx, 0x120)(buf, ctx + 0x120, &a2);
    if (F<std::int32_t>(buf->b, 0) != 0x1c) return true;
    Need(ctx, 0x180);
    if (reinterpret_cast<std::uint8_t (*)(void*)>(F<void*>(ctx, 0x198))(ctx + 0x180) == 0) return true;
    Need(ctx, 0x1a0);
    if ((reinterpret_cast<std::uint8_t (*)(void*)>(F<void*>(ctx, 0x1b8))(ctx + 0x1a0) & 0x20) != 0) return false;
    return true;
}

void PlaceItem(char* ctx, char* it, float px, float py, InfoBuf* buf) {
    std::int32_t sheet = F<std::uint16_t>(it, 0x12);
    std::uint16_t id = F<std::uint16_t>(it, 0xa);
    std::int32_t zero = 0;
    std::memcpy(buf->b, &it, 8);
    float x = px;
    float y = py;
    std::uint8_t t = 1;
    std::uint8_t f = 0;
    Need(ctx, 0x300);
    Inv<FnPlace>(ctx, 0x300)(ctx + 0x300, &id, &sheet, &x, &y, &zero, buf, &t, &f);
}
}  // namespace

void DrawTileObjects(char* state, char** const* list, char* ctx) {
    F<std::uint8_t>(state, 0x16) = 0;
    InfoBuf buf;
    if (F<std::int32_t>(state, 0) != 0x22) {
        for (char** p = list[0], **e = list[1]; p != e; ++p) {
            char* it = *p;
            float px, py;
            if (ItemPlain(state, ctx, it, &px, &py, &buf)) PlaceItem(ctx, it, px, py, &buf);
        }
        return;
    }
    std::int32_t value = F<std::int32_t>(state, 4);
    std::int32_t arg80 = value;
    Need(ctx, 0x140);
    Inv<FnInfo>(ctx, 0x140)(&buf, ctx + 0x140, &arg80);
    std::uint16_t sheet_uv = F<std::uint16_t>(buf.b, 0x10);
    std::int32_t mode = F<std::int32_t>(buf.b, 0x4);
    std::uint32_t kind = F<std::uint32_t>(buf.b, 0x8);
    std::uint32_t period = F<std::uint32_t>(buf.b, 0xc);
    std::uint8_t flag71 = 0;
    std::uint16_t v16 = static_cast<std::uint16_t>(value);
    Need(ctx, 0x160);
    std::int32_t stride =
        reinterpret_cast<std::int32_t (*)(void*, std::uint16_t*, std::uint8_t*)>(F<void*>(ctx, 0x178))(ctx + 0x160, &v16,
                                                                                                       &flag71);
    std::uint32_t kind2 = kind;
    std::int32_t base = 0;
    if (kind - 3 <= 6) base = GB_GP(const std::int32_t, 0x140cc2890)[kind - 3];
    std::int32_t frame_row = 0;
    std::int32_t frame_col = base;
    if (mode == 4) {
        std::int32_t t = 0;
        Need(ctx, 0x80);
        std::uint32_t tick =
            reinterpret_cast<std::uint32_t (*)(void*, std::int32_t*)>(F<void*>(ctx, 0x98))(ctx + 0x80, &t);
        if (period == 0) {
            void* e = sub_140af2120(0x10);
            {
                gt::world::ExcGuard g{e};
                sub_140aa5ba0(e, GB_GP(const char, 0x140cc1948));
                g.e = nullptr;
            }
            sub_140af2760(e, GB_G(void*, 0x140d06a10), &sub_140aa5e20);
        }
        std::int32_t q = static_cast<std::int32_t>((tick / period) & 1);
        if (kind <= 9 && ((0x398u >> kind) & 1) != 0) {
            std::int32_t r = base + (static_cast<std::int32_t>(-q) & stride);
            base = r;
            frame_row = r / 8;
            frame_col = r % 8;
        } else if (kind == 5) {
            std::int32_t r = base + 2 * (static_cast<std::int32_t>(-q) & stride);
            base = r;
            kind2 = 5;
            frame_row = r / 8;
            frame_col = r % 8;
        } else {
            base = base + q;
            frame_row = 0;
            frame_col = base;
        }
    }
    char** p = list[0];
    char** e = list[1];
    if (p == e) return;
    if (value == 0) {
        for (; p != e; ++p) {
            char* it = *p;
            float px, py;
            if (ItemPlain(state, ctx, it, &px, &py, &buf)) PlaceItem(ctx, it, px, py, &buf);
        }
        return;
    }
    std::int32_t base58 = base;
    std::uint32_t k1 = kind2 - 1;
    std::int32_t hi = sheet_uv >> 8;
    for (; p != e; ++p) {
        char* it = *p;
        float px, py;
        if (ItemPlain(state, ctx, it, &px, &py, &buf)) {
            PlaceItem(ctx, it, px, py, &buf);
            continue;
        }
        std::int32_t frame;
        if (k1 <= 8) {
            std::int32_t lo = sheet_uv & 0xff;
            if (k1 == 4 || k1 == 1) {
                frame = (frame_row + hi) * stride + (lo + frame_col);
            } else if (k1 == 5) {
                std::uint32_t rnd = static_cast<std::uint32_t>(F<std::uint16_t>(it, 0xe)) * 0x343fdu + 0x29ec3u;
                frame = static_cast<std::int32_t>((rnd >> 16) & 3) + (lo + base58 + hi * stride);
            } else {
                frame = base58 + lo + hi * stride;
            }
        } else {
            frame = base58;
        }
        std::uint16_t vv = static_cast<std::uint16_t>(value);
        F<std::uint8_t>(state, 0x16) = 1;
        std::int32_t fr = frame;
        float x = px;
        float y = py;
        std::int32_t zero = 0;
        std::uint64_t null8 = 0;
        std::uint8_t t = 1;
        std::uint8_t f = 0;
        Need(ctx, 0x300);
        Inv<FnPlace>(ctx, 0x300)(ctx + 0x300, &vv, &fr, &x, &y, &zero, &null8, &t, &f);
        F<std::uint8_t>(state, 0x16) = 0;
    }
}

// 0x140846770: throw std::logic_error("GameLogicComponent sender host
// unavailable: " + name) unless ok.
void RequireSenderHost(bool ok, const std::string* name) {
    if (ok) return;
    void* e = sub_140af2120(0x10);
    {
        gt::world::ExcGuard g{e};
        alignas(8) std::uint8_t s1[0x20];
        alignas(8) std::uint8_t s0[0x20];
        std::uint8_t alloc;
        sub_140075c40(s1, GB_GP(const char, 0x140cc1970), &alloc);
        struct Dtor {
            void* s;
            ~Dtor() { sub_140acf650(s); }
        } d1{s1};
        void* r = sub_140ad0ee0(s1, name);
        sub_140ad27c0(s0, r);
        Dtor d0{s0};
        sub_140aa5c90(e, s0);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), &sub_140aa5e20);
}

// 0x140846850: membership test over two 64-bit masks.
std::uint8_t IsSpecialKind(std::uint32_t k) {
    if (k <= 0x3f && ((0xe80009560408240cull >> k) & 1) != 0) return 1;
    std::uint32_t d = k - 0x2e;
    std::uint8_t r = static_cast<std::uint8_t>((0x1ffceffffe780fffull >> (d & 63)) & 1);
    return d >= 0x3d ? 0 : r;
}

// 0x140847000: __aeabi_idivmod emulation; division by zero throws like the
// original fault.
std::int64_t IdivMod(std::int32_t a, std::int32_t b, std::int32_t* quot, std::int32_t* rem) {
    if (b == 0) {
        void* e = sub_140af2120(0x10);
        {
            gt::world::ExcGuard g{e};
            sub_140aa8fb0(e, GB_GP(const char, 0x140cc19a0));
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a40), &sub_140aa9110);
    }
    std::int64_t q = static_cast<std::int64_t>(a) / static_cast<std::int64_t>(b);
    *quot = static_cast<std::int32_t>(q);
    *rem = a - static_cast<std::int32_t>(q) * b;
    return q;
}

// 0x140847080: (*p)->+0x18 (TileExtra) or throw.
void* RequireTileExtra(void* const* p) {
    char* o = static_cast<char*>(*p);
    if (o != nullptr) {
        void* r = F<void*>(o, 0x18);
        if (r != nullptr) return r;
    }
    gt::world::ThrowLogic(GB_GP(const char, 0x140cc19d0));
}

// 0x1408470f0: *p (tile sheet) or throw.
void* RequireTileSheet(void* const* p) {
    void* r = *p;
    if (r != nullptr) return r;
    gt::world::ThrowLogic(GB_GP(const char, 0x140cc1a00));
}

}  // namespace gt::testharness

namespace gt::world {
}  // namespace gt::world

namespace gt::testharness {

using gt::world::F;

// 0x140847150: build std::string(name), run it through the object's string
// lookup (vtable slot 0xd8, devirtualised to the std::function at +0x1e0) and
// the resolver (slot 0xd0, devirtualised to the std::function at +0x1c0
// followed by 0x140348ff0).
void* ResolveByName(char* self, const char* name) {
    void* const* vtbl = F<void* const*>(self, 0);
    void* slot_d0 = vtbl[0xd0 / 8];
    void* slot_d8 = vtbl[0xd8 / 8];
    // inline std::string(const char*): strlen, _M_create for > 15 chars, copy
    struct StrTmp {
        std::string s;
        StrTmp() {}
    } tmp_holder;
    std::string& tmp = tmp_holder.s;
    {
        std::uint64_t len = std::strlen(name);
        std::uint64_t cap = len;
        char* d = F<char*>(&tmp, 0);
        if (len > 15) {
            d = static_cast<char*>(sub_140ad2550(&tmp, &cap, 0));
            F<char*>(&tmp, 0) = d;
            F<std::uint64_t>(&tmp, 0x10) = cap;
            std::memcpy(d, name, len);
        } else if (len == 1) {
            d[0] = name[0];
        } else if (len != 0) {
            std::memcpy(d, name, len);
        }
        F<std::uint64_t>(&tmp, 8) = cap;
        d[cap] = 0;
    }
    struct ResSlot {
        alignas(8) unsigned char b[sizeof(std::string)];
        bool armed = false;
        std::string* get() { return reinterpret_cast<std::string*>(b); }
        ~ResSlot() {
            if (armed) get()->~basic_string();
        }
    } res;
    if (reinterpret_cast<void*>(&sub_140343590) == slot_d8) {
        if (F<void*>(self, 0x1f0) == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*, void*, std::string*)>(F<void*>(self, 0x1f8))(res.b, self + 0x1e0, &tmp);
    } else {
        reinterpret_cast<void (*)(void*, void*, std::string*)>(slot_d8)(res.b, self, &tmp);
    }
    res.armed = true;
    void* out;
    if (reinterpret_cast<void*>(&sub_140349c30) == slot_d0) {
        if (F<void*>(self, 0x1d0) == nullptr) sub_140b99cb0();
        void* v = reinterpret_cast<void* (*)(void*, std::string*)>(F<void*>(self, 0x1d8))(self + 0x1c0, res.get());
        out = sub_140348ff0(self, v);
    } else {
        out = reinterpret_cast<void* (*)(void*, std::string*, std::int32_t)>(slot_d0)(self, res.get(), 0);
    }
    return out;
}

// 0x140847330: 100 * (a->+0xf + b->+0xe) plus a value chosen by the object's
// vtable slots 0x130/0x138 (devirtualised to the global settings singleton
// fields +0x1cc / +0x1d4, selected by +0x1e4).
std::uint32_t ScaledLayerValue(void* const* const* a, void* const* const* b, void* const* c) {
    std::uint32_t sum = static_cast<std::uint32_t>(F<std::uint8_t>(**a, 0xf)) + F<std::uint8_t>(**b, 0xe);
    std::uint32_t k = static_cast<std::uint16_t>(sum) * 100u;
    void* obj = *c;
    void* s130 = F<void* const*>(obj, 0)[0x130 / 8];
    using V1 = std::uint32_t (*)(void*, std::uint32_t);
    std::uint32_t sel;
    if (s130 == reinterpret_cast<void*>(&sub_140350e00)) {
        char* g = static_cast<char*>(sub_140008d50());
        obj = *c;
        void* s138 = F<void* const*>(obj, 0)[0x138 / 8];
        if (F<std::uint8_t>(g, 0x1e4) != 0) {
            if (s138 == reinterpret_cast<void*>(&sub_140350e70)) {
                g = static_cast<char*>(sub_140008d50());
                return F<std::uint32_t>(g, 0x1cc) + k;
            }
            sel = 0;
        } else {
            if (s138 == reinterpret_cast<void*>(&sub_140350e70)) {
                g = static_cast<char*>(sub_140008d50());
                return F<std::uint32_t>(g, 0x1d4) + k;
            }
            sel = 1;
        }
        return reinterpret_cast<V1>(s138)(obj, sel) + k;
    }
    sel = reinterpret_cast<std::uint32_t (*)(void*)>(s130)(obj);
    obj = *c;
    void* s138 = F<void* const*>(obj, 0)[0x138 / 8];
    if (s138 == reinterpret_cast<void*>(&sub_140350e70)) {
        char* g = static_cast<char*>(sub_140008d50());
        if (sel == 0) return F<std::uint32_t>(g, 0x1cc) + k;
        return F<std::uint32_t>(g, 0x1d4) + k;
    }
    return reinterpret_cast<V1>(s138)(obj, sel) + k;
}

// 0x140847430: draw a tile record with a 0.35-scaled size taken from the
// renderer (vtable slot 0x28) through the target's slot 0x178
// (devirtualised: flush + record list at +0x108, 0x1402c74d0).
std::uint64_t DrawTileRecord(void* const* ctx, const std::int32_t* index, float x, float y, std::int32_t a5) {
    char* r = *static_cast<char* const*>(ctx[0]);
    void* s28 = F<void* const*>(r, 0)[0x28 / 8];
    std::uint32_t bits;
    if (s28 == reinterpret_cast<void*>(&sub_140343500)) {
        if (F<void*>(r, 0x168) == nullptr) sub_140b99cb0();
        bits = reinterpret_cast<std::uint32_t (*)(void*)>(F<void*>(r, 0x170))(r + 0x158);
    } else {
        bits = reinterpret_cast<std::uint32_t (*)(void*)>(s28)(r);
    }
    float scale;
    std::memcpy(&scale, &bits, 4);
    scale = scale * 0.35f;
    char* t = static_cast<char*>(ctx[1]);
    void* s178 = F<void* const*>(t, 0)[0x178 / 8];
    if (s178 != reinterpret_cast<void*>(&sub_140344560)) {
        return reinterpret_cast<std::uint64_t (*)(void*, const std::int32_t*, float, float, float, std::int32_t,
                                                  std::int32_t, std::int32_t, std::int32_t)>(s178)(t, index, x, y, scale,
                                                                                                   a5, -1, 0, 0);
    }
    sub_1405e3160();
    char* list = F<char*>(t, 0x108);
    if (list == nullptr) return 0;
    std::int32_t i = *index;
    if (i < 0) return 0;
    std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::int64_t>(F<char*>(list, 0x10) - F<char*>(list, 0x8)) >> 3) *
                      0xaf8af8af8af8af8bull;
    if (static_cast<std::uint64_t>(static_cast<std::uint32_t>(i)) >= n) return n;
    float pos[2] = {x, y};
    return sub_1402c74d0(list, static_cast<std::uint32_t>(i), pos, scale, a5, -1, 0, 0, 0);
}

}  // namespace gt::testharness

namespace gt::world {
}  // namespace gt::world

namespace gt::testharness {

using gt::world::F;

namespace {
struct RawVec {
    char* begin = nullptr;
    char* end = nullptr;
    char* cap = nullptr;
    ~RawVec() {
        if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(cap - begin));
    }
};
struct Blob16 {
    alignas(8) std::uint8_t b[0x10];
};
using FnGetBlob = void(void* result, void* functor);
using FnFill = void(void* functor, void* blob, RawVec* out);
using FnI0 = std::int32_t(void*);
using FnI1 = std::int32_t(void*, std::int32_t*);
using FnF2 = float(void*, std::uint32_t*, std::int32_t*);
using FnF1 = float(void*, float*);
using FnFItem = float(void*, void*);

inline void NeedC(char* ctx, std::uintptr_t off) {
    if (F<void*>(ctx, off + 0x10) == nullptr) sub_140b99cb0();
}
template <class Sig>
inline Sig* InvC(char* ctx, std::uintptr_t off) {
    return reinterpret_cast<Sig*>(F<void*>(ctx, off + 0x18));
}
}  // namespace

// 0x140846450: draw the timed labels of a 16-byte record list.
void DrawTimedLabels16(char* ctx) {
    RawVec vec;
    Blob16 blob;
    NeedC(ctx, 0x40);
    InvC<FnGetBlob>(ctx, 0x40)(&blob, ctx + 0x40);
    NeedC(ctx, 0x3e0);
    InvC<FnFill>(ctx, 0x3e0)(ctx + 0x3e0, &blob, &vec);
    char* base = vec.begin;
    if (vec.end == base) return;
    for (std::uint64_t i = 0;;) {
        char* rec = base + i * 16;
        std::uint32_t id = F<std::uint16_t>(rec, 8);
        std::uint32_t t10 = id * 10;
        std::uint32_t phase = t10 + 1000 - (t10 / 600u) * 600u;
        NeedC(ctx, 0x60);
        std::int32_t a = InvC<FnI0>(ctx, 0x60)(ctx + 0x60);
        NeedC(ctx, 0x80);
        std::int32_t b = InvC<FnI1>(ctx, 0x80)(ctx + 0x80, &a);
        std::int32_t sum = static_cast<std::int32_t>(t10) + b;
        std::uint32_t ph = phase;
        NeedC(ctx, 0xa0);
        float v = InvC<FnF2>(ctx, 0xa0)(ctx + 0xa0, &ph, &sum);
        NeedC(ctx, 0xc0);
        float w = InvC<FnF1>(ctx, 0xc0)(ctx + 0xc0, &v);
        float size = w * 3.0f + 8.0f;
        NeedC(ctx, 0x400);
        float alpha = InvC<FnFItem>(ctx, 0x400)(ctx + 0x400, rec);
        std::int32_t idv = static_cast<std::int32_t>(id);
        std::uint8_t b0 = 0;
        std::uint8_t col = F<std::uint8_t>(rec, 0xb);
        std::int32_t z = 0;
        std::uint8_t b2 = 0;
        std::uint8_t b3 = 0;
        float eight = 8.0f;
        float sz = size;
        float al = alpha;
        NeedC(ctx, 0x420);
        InvC<void(void*, std::int32_t*, float*, float*, std::uint8_t*, float*, std::uint8_t*, std::int32_t*, void*,
                  std::uint8_t*, std::uint8_t*)>(ctx, 0x420)(ctx + 0x420, &idv, &eight, &sz, &col, &al, &b0, &z, rec,
                                                             &b2, &b3);
        base = vec.begin;
        ++i;
        if (i >= static_cast<std::uint64_t>(static_cast<std::int64_t>(vec.end - base) >> 4)) break;
    }
}

// 0x140846cb0: same for the 24-byte record list (different callbacks).
void DrawTimedLabels24(char* ctx) {
    RawVec vec;
    Blob16 blob;
    NeedC(ctx, 0xa0);
    InvC<FnGetBlob>(ctx, 0xa0)(&blob, ctx + 0xa0);
    NeedC(ctx, 0x220);
    InvC<FnFill>(ctx, 0x220)(ctx + 0x220, &blob, &vec);
    char* base = vec.begin;
    if (vec.end == base) return;
    for (std::uint64_t i = 0;;) {
        char* rec = base + i * 24;
        std::uint32_t id = F<std::uint16_t>(rec, 8);
        std::uint32_t t10 = id * 10;
        std::uint32_t phase = t10 + 1000 - (t10 / 600u) * 600u;
        NeedC(ctx, 0x1a0);
        std::int32_t a = InvC<FnI0>(ctx, 0x1a0)(ctx + 0x1a0);
        NeedC(ctx, 0x1c0);
        std::int32_t b = InvC<FnI1>(ctx, 0x1c0)(ctx + 0x1c0, &a);
        std::int32_t sum = static_cast<std::int32_t>(t10) + b;
        std::uint32_t ph = phase;
        NeedC(ctx, 0x1e0);
        float v = InvC<FnF2>(ctx, 0x1e0)(ctx + 0x1e0, &ph, &sum);
        NeedC(ctx, 0x200);
        (void)InvC<FnF1>(ctx, 0x200)(ctx + 0x200, &v);  // result only feeds a dead local
        float four = 4.0f;
        NeedC(ctx, 0x240);
        float alpha = InvC<FnFItem>(ctx, 0x240)(ctx + 0x240, rec);
        std::int32_t idv = static_cast<std::int32_t>(id);
        std::uint8_t b65 = 0;
        std::uint8_t col = F<std::uint8_t>(rec, 0xb);
        std::int32_t k80 = 0x80;
        void* recp = rec;
        std::uint8_t b66 = 1;
        std::uint8_t b67 = 0;
        float al = alpha;
        NeedC(ctx, 0x160);
        InvC<void(void*, std::int32_t*, void*, float*, std::uint8_t*, float*, std::uint8_t*, std::int32_t*, void**,
                  std::uint8_t*, std::uint8_t*)>(ctx, 0x160)(ctx + 0x160, &idv, rec + 0xc, &four, &col, &al, &b65, &k80,
                                                             &recp, &b66, &b67);
        base = vec.begin;
        ++i;
        if (i >= static_cast<std::uint64_t>(static_cast<std::int64_t>(vec.end - base) >> 3) * 0xaaaaaaaaaaaaaaabull)
            break;
    }
}

// 0x140846890: draw a list of tile objects with foreground/background layers.
void DrawTileLayers(char* state, char** const* list, char* ctx) {
    using FnPos = void(void*, float*, float*, float*, float*);
    using FnPlace = void(void*, std::uint16_t*, std::int32_t*, float*, float*, std::int32_t*, void*, std::uint8_t*,
                         std::uint8_t*);
    using FnInfo = void(void* result, void* functor, const void* arg);
    F<std::uint8_t>(state, 8) = 0;
    struct {
        alignas(8) std::uint8_t b[0x40];
    } info;
    for (char** p = list[0], **e = list[1]; p != e; ++p) {
        char* it = *p;
        float ox = 0.0f;
        float oy = 0.0f;
        std::uint16_t uv = F<std::uint16_t>(it, 0xe);
        float fx = static_cast<float>(static_cast<std::int32_t>(uv & 0xff)) * 32.0f - 4.0f;
        float fy = static_cast<float>(static_cast<std::int32_t>(uv >> 8)) * 32.0f + 4.0f;
        NeedC(ctx, 0x60);
        InvC<FnPos>(ctx, 0x60)(ctx + 0x60, &fx, &fy, &ox, &oy);
        NeedC(ctx, 0x100);
        if (InvC<std::int32_t(void*, void*)>(ctx, 0x100)(ctx + 0x100, it) == 1) {
            std::int32_t k = 0x80;
            NeedC(ctx, 0x120);
            InvC<void(void*, void*, std::int32_t*)>(ctx, 0x120)(ctx + 0x120, it, &k);
            continue;
        }
        NeedC(ctx, 0x0);
        InvC<void(void*)>(ctx, 0x0)(ctx);
        std::uint16_t fg = F<std::uint16_t>(it, 0xa);
        NeedC(ctx, 0x20);
        InvC<FnInfo>(ctx, 0x20)(&info, ctx + 0x20, &fg);
        if ((info.b[4] & 0x20) != 0) {
            std::int32_t sheet = F<std::uint16_t>(it, 0x10);
            std::int32_t k = 0x80;
            std::uint16_t id = F<std::uint16_t>(it, 0xa);
            void* ip = it;
            float x = ox;
            float y = oy;
            std::uint8_t t = 1;
            std::uint8_t f = 0;
            NeedC(ctx, 0x140);
            InvC<FnPlace>(ctx, 0x140)(ctx + 0x140, &id, &sheet, &x, &y, &k, &ip, &t, &f);
        }
        NeedC(ctx, 0x0);
        InvC<void(void*)>(ctx, 0x0)(ctx);
        std::uint16_t bg = F<std::uint16_t>(it, 0x8);
        NeedC(ctx, 0x20);
        InvC<FnInfo>(ctx, 0x20)(&info, ctx + 0x20, &bg);
        if (F<std::int32_t>(info.b, 0) == 0x1a) {
            std::int32_t sheet = F<std::uint16_t>(it, 0x10);
            std::int32_t k = 0x80;
            std::uint16_t id = F<std::uint16_t>(it, 0x8);
            void* ip = it;
            float x = ox;
            float y = oy;
            std::uint8_t t = 0;
            std::uint8_t f = 1;
            NeedC(ctx, 0x140);
            InvC<FnPlace>(ctx, 0x140)(ctx + 0x140, &id, &sheet, &x, &y, &k, &ip, &t, &f);
        }
        std::uint16_t id8 = F<std::uint16_t>(it, 0x8);
        if (id8 != 0) {
            std::int32_t sheet = F<std::uint16_t>(it, 0x10);
            std::int32_t k = 0x80;
            std::uint16_t id = id8;
            void* ip = it;
            float x = ox;
            float y = oy;
            std::uint8_t t = 0;
            std::uint8_t f = 0;
            NeedC(ctx, 0x140);
            InvC<FnPlace>(ctx, 0x140)(ctx + 0x140, &id, &sheet, &x, &y, &k, &ip, &t, &f);
        }
    }
}

}  // namespace gt::testharness

namespace gt::world {
}  // namespace gt::world

// ---------------------------------------------------------------------------
GB_HOOK(0x1408430b0, gt::world::TileRecordField4)
GB_HOOK(0x140843100, gt::world::TileOwnedVectorAt)
GB_HOOK(0x140843190, gt::world::TileSerializerEnsure)
GB_HOOK(0x140843250, gt::world::TileSerializerRequire)
GB_HOOK(0x1408432c0, gt::world::TileSerializeU8)
GB_HOOK(0x140843410, gt::world::TileSerializeU16)
GB_HOOK(0x1408435a0, gt::world::TileSerializeU32)
GB_HOOK(0x140843770, gt::world::TileSerializeString)
GB_HOOK(0x140843ec0, gt::world::TileSerializeU32Vector)
GB_HOOK(0x1408445c0, gt::testharness::DrawClockHands)
GB_HOOK(0x1408449c0, gt::testharness::DrawRotatingSprite)
GB_HOOK(0x140844c90, gt::testharness::DrawTileObjects)
GB_HOOK(0x140846450, gt::testharness::DrawTimedLabels16)
GB_HOOK(0x140846770, gt::testharness::RequireSenderHost)
GB_HOOK(0x140846850, gt::testharness::IsSpecialKind)
GB_HOOK(0x140846890, gt::testharness::DrawTileLayers)
GB_HOOK(0x140846cb0, gt::testharness::DrawTimedLabels24)
GB_HOOK(0x140847000, gt::testharness::IdivMod)
GB_HOOK(0x140847080, gt::testharness::RequireTileExtra)
GB_HOOK(0x1408470f0, gt::testharness::RequireTileSheet)
GB_HOOK(0x140847150, gt::testharness::ResolveByName)
GB_HOOK(0x140847330, gt::testharness::ScaledLayerValue)
GB_HOOK(0x140847430, gt::testharness::DrawTileRecord)
