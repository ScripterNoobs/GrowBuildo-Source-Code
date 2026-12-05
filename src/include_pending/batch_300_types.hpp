// Batch 300 (gt-0301) pending types and inline helpers.
//
// The helpers below reproduce libstdc++ (GCC __cxx11 ABI) code that the
// original inlined: std::string temporaries chained with operator+,
// std::to_string, std::vector<unsigned char>::push_back and the
// std::function object layout.  Every out-of-line piece binds to the ORIGINAL
// runtime instance through its sub_<va> symbol.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/orig.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                               // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                       // operator delete(void*, size_t)
void sub_140acf650(void* str);                                         // string::_M_dispose
void sub_140ad2260(void* str, std::uint64_t n);                        // string::reserve
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                                 // string::_M_replace
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);        // string::_M_append
void sub_1400883a0(void* str, const char* s, std::uint64_t n);         // string::_M_construct<true>
void sub_14008a470(void* vec, const void* str);                        // vector<string>::_M_realloc_append(const string&)
[[noreturn]] void sub_140b99a30(const char* what);                     // std::__throw_length_error
}

namespace gt::b300 {

// std::__cxx11::string layout.
struct RawString {
    char* ptr;           // +0x00
    std::uint64_t len;   // +0x08
    union {
        std::uint64_t cap;
        char buf[16];
    };                   // +0x10
};
static_assert(offsetof(RawString, ptr) == 0x00);
static_assert(offsetof(RawString, len) == 0x08);
static_assert(offsetof(RawString, buf) == 0x10);
static_assert(sizeof(RawString) == 0x20);

// std::vector<unsigned char> layout.
struct U8Vec {
    std::uint8_t* b;  // +0x00 begin
    std::uint8_t* e;  // +0x08 end
    std::uint8_t* c;  // +0x10 end of storage
};
static_assert(sizeof(U8Vec) == 0x18);

// Game packet (0x38 bytes) followed by a pointer to its header and the
// extra-data vector, as built on the stack before serialization
// (sub_14073e980 reads +0x38 and +0x40/+0x48).
struct PacketWithExtra {
    std::uint8_t data[0x38];  // +0x00
    std::uint8_t* hdr;        // +0x38 (points at data)
    U8Vec extra;              // +0x40
};
static_assert(offsetof(PacketWithExtra, hdr) == 0x38);
static_assert(offsetof(PacketWithExtra, extra) == 0x40);
static_assert(sizeof(PacketWithExtra) == 0x58);

// libstdc++ std::function layout.
using FnManager = bool (*)(void* dst, const void* src, int op);
struct Fn {
    void* storage[2];  // +0x00
    FnManager mgr;     // +0x10
    void* inv;         // +0x18
};
static_assert(offsetof(Fn, mgr) == 0x10);
static_assert(sizeof(Fn) == 0x20);

struct FnGuard {
    Fn* f;
    ~FnGuard() {
        if (f->mgr != nullptr) f->mgr(f, f, 3);
    }
};

// _Rb_tree node with a std::string key (+0x20).
struct RbStrNode {
    std::uint32_t color;   // +0x00
    std::uint32_t pad_04;
    RbStrNode* parent;     // +0x08
    RbStrNode* left;       // +0x10
    RbStrNode* right;      // +0x18
    RawString key;         // +0x20
};
static_assert(offsetof(RbStrNode, left) == 0x10);
static_assert(offsetof(RbStrNode, right) == 0x18);
static_assert(offsetof(RbStrNode, key) == 0x20);

// _Rb_tree<string, ...> impl: +0x08 header, +0x10 root, +0x18 leftmost,
// +0x20 rightmost, +0x28 node count.
struct RbStrTree {
    std::uint64_t compare_00;  // +0x00 (empty comparator + padding)
    RbStrNode header;          // +0x08 (only color/parent/left/right used)
};
static_assert(offsetof(RbStrTree, header) == 0x08);

struct NodePair {
    RbStrNode* first;
    RbStrNode* second;
};

constexpr std::uint64_t kStrMax = 0x7ffffffffffffffeull;  // string::max_size()

inline const char* AppendWhat() { return GB_GP(const char, 0x140c5618e); }  // "basic_string::append"

inline void StrInitEmpty(RawString* s) {
    s->buf[0] = 0;
    s->len = 0;
    s->ptr = s->buf;
}

inline void StrDispose(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

struct StrGuard {
    RawString* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

// Inline basic_string move constructor (dst uninitialized), as emitted.
inline void StrMoveConstruct(RawString* dst, RawString* src) {
    dst->ptr = dst->buf;
    if (src->ptr != src->buf) {
        dst->ptr = src->ptr;
        dst->cap = src->cap;
    } else {
        std::uint32_t n = static_cast<std::uint32_t>(src->len + 1) & 0x3f;
        for (std::uint32_t i = 0; i < n; ++i) dst->buf[i] = src->buf[i];
    }
    dst->len = src->len;
    src->ptr = src->buf;
    src->buf[0] = 0;
    src->len = 0;
}

inline constexpr char kDigits[201] =
    "0001020304050607080910111213141516171819"
    "2021222324252627282930313233343536373839"
    "4041424344454647484950515253545556575859"
    "6061626364656667686970717273747576777879"
    "8081828384858687888990919293949596979899";

// std::__detail::__to_chars_len
inline std::uint32_t ToCharsLen(std::uint32_t v) {
    std::uint32_t n = 1;
    for (;;) {
        if (v < 10) return n;
        if (v < 100) return n + 1;
        if (v < 1000) return n + 2;
        if (v < 10000) return n + 3;
        v /= 10000u;
        n += 4;
    }
}

// std::__detail::__to_chars_10_impl
inline void ToChars10(char* first, std::uint32_t len, std::uint32_t val) {
    std::uint32_t pos = len - 1;
    while (val >= 100) {
        std::uint32_t num = (val % 100) * 2;
        val /= 100;
        first[pos] = kDigits[num + 1];
        first[pos - 1] = kDigits[num];
        pos -= 2;
    }
    if (val >= 10) {
        std::uint32_t num = val * 2;
        first[1] = kDigits[num + 1];
        first[0] = kDigits[num];
    } else {
        first[0] = static_cast<char>('0' + val);
    }
}

// Inline std::to_string(unsigned) into an uninitialized string.
inline void ToStringU32(RawString* s, std::uint32_t v) {
    std::uint32_t len = ToCharsLen(v);
    StrInitEmpty(s);
    sub_140ad2260(s, len);
    ToChars10(s->ptr, len, v);
    s->ptr[len] = 0;
    s->len = len;
}

// Inline std::to_string(int) into an uninitialized string.
inline void ToStringI32(RawString* s, std::int32_t v) {
    std::uint32_t neg = static_cast<std::uint32_t>(v) >> 31;
    std::uint32_t uval = v < 0 ? 0u - static_cast<std::uint32_t>(v) : static_cast<std::uint32_t>(v);
    std::uint32_t len = ToCharsLen(uval);
    std::uint64_t total = static_cast<std::uint64_t>(neg + len);
    StrInitEmpty(s);
    sub_140ad2260(s, total);
    s->ptr[0] = '-';
    ToChars10(s->ptr + neg, len, uval);
    s->ptr[total] = 0;
    s->len = total;
}

// out = std::move(lhs) + const char[n]   (lhs.append(s, n), then move).
inline void CatRC(RawString* out, RawString* lhs, const char* s, std::uint64_t n) {
    if (kStrMax - lhs->len < n) sub_140b99a30(AppendWhat());
    RawString* r = static_cast<RawString*>(sub_140ad2390(lhs, s, n));
    StrMoveConstruct(out, r);
}

// out = const char[n] + std::move(rhs)   (rhs.insert(0, s, n), then move).
inline void CatCR(RawString* out, const char* s, std::uint64_t n, RawString* rhs) {
    RawString* r = static_cast<RawString*>(sub_140acf670(rhs, 0, 0, s, n));
    StrMoveConstruct(out, r);
}

// out = std::move(lhs) + std::move(rhs)   (libstdc++ operator+(string&&, string&&)).
inline void CatRR(RawString* out, RawString* lhs, RawString* rhs) {
    std::uint64_t size = lhs->len + rhs->len;
    std::uint64_t lcap = lhs->ptr == lhs->buf ? 15 : lhs->cap;
    std::uint64_t rcap = rhs->ptr == rhs->buf ? 15 : rhs->cap;
    RawString* r;
    if (size > lcap && size <= rcap) {
        r = static_cast<RawString*>(sub_140acf670(rhs, 0, 0, lhs->ptr, lhs->len));
    } else {
        if (kStrMax - lhs->len < rhs->len) sub_140b99a30(AppendWhat());
        r = static_cast<RawString*>(sub_140ad2390(lhs, rhs->ptr, rhs->len));
    }
    StrMoveConstruct(out, r);
}

// std::__str_concat into an already empty-initialized string s.
inline void StrConcatInto(RawString* s, const char* p1, std::uint64_t n1, const char* p2,
                          std::uint64_t n2) {
    sub_140ad2260(s, n1 + n2);
    if (kStrMax - s->len < n1) sub_140b99a30(AppendWhat());
    sub_140ad2390(s, p1, n1);
    if (kStrMax - s->len < n2) sub_140b99a30(AppendWhat());
    sub_140ad2390(s, p2, n2);
}

// Test-harness event log: vector<string> at +0x20 of the object reached
// through the .refptr slot 0x140d04af0; push_back(const string&).
inline void EventLogPushBack(const RawString* s) {
    char* log = GB_G(char*, 0x140d04af0);
    RawString* end = GB_FIELD(RawString*, log, 0x28);
    if (end == GB_FIELD(RawString*, log, 0x30)) {
        sub_14008a470(log + 0x20, s);
    } else {
        end->ptr = end->buf;
        sub_1400883a0(end, s->ptr, s->len);
        GB_FIELD(char*, GB_G(char*, 0x140d04af0), 0x28) += sizeof(RawString);
    }
}

// Inline std::vector<unsigned char>::push_back (with _M_realloc_append).
inline void U8PushBack(U8Vec* v, std::uint8_t x) {
    if (v->e != v->c) {
        *v->e = x;
        v->e = v->e + 1;
        return;
    }
    std::uint8_t* old = v->b;
    std::uint64_t len = static_cast<std::uint64_t>(v->c - old);
    constexpr std::uint64_t kMax = 0x7fffffffffffffffull;
    if (len == kMax) sub_140b99a30(GB_GP(const char, 0x140c5602a));  // "vector::_M_realloc_append"
    std::uint64_t grow = len != 0 ? len : 1;
    std::uint64_t ncap = len + grow;
    if (ncap > kMax) ncap = kMax;
    std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(ncap));
    p[len] = x;
    if (len != 0) p = static_cast<std::uint8_t*>(std::memcpy(p, old, len));
    std::uint8_t* ne = p + len + 1;
    if (old != nullptr) sub_140af1ff0(old, static_cast<std::uint64_t>(v->c - old));
    v->b = p;
    v->e = ne;
    v->c = p + ncap;
}

struct U8VecGuard {
    U8Vec* v;
    bool armed = true;
    ~U8VecGuard() {
        if (armed && v->b != nullptr) sub_140af1ff0(v->b, static_cast<std::uint64_t>(v->c - v->b));
    }
};

// libstdc++ basic_string::compare core (memcmp + clamped length difference).
inline int StrCompare(const char* a, std::uint64_t alen, const char* b, std::uint64_t blen) {
    std::uint64_t n = alen <= blen ? alen : blen;
    if (n != 0) {
        int r = std::memcmp(a, b, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(alen - blen);
    if (d > 0x7fffffff) return 0x7fffffff;
    if (d < -0x80000000ll) return static_cast<int>(-0x7fffffff - 1);
    return static_cast<int>(d);
}

}  // namespace gt::b300
