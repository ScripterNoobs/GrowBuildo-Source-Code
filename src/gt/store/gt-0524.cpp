// gt-0524: custom store layout helpers and neighbouring small functions
// (0x1408ea350..0x1408f3a2a).  The layout object ("custom store viewport
// invalid" is the exception text of 0x1408f3830) keeps its width/height at
// +0x128/+0x130, an animation factor at +0x138, a scroll pair at +0x140/+0x148,
// a vector of 0x70-byte entries at +0x50 and a selected name (std::string) at
// +0xe8.  Layouts are passed as GB_FIELD offsets (the owner struct is not
// identified yet).
//
//   0x1408eb090  std::vector<double>::_M_fill_assign clone (zero-fill paths)
//   0x1408eb240  deleting destructor, 0xd0-byte object (vtable *0x140d08c70+0x10)
//   0x1408eb360  std::to_string(long long) + "," every three digits
//   0x1408ec960  stop worker: flag, join thread, lock, clear queue, unlock
//   0x1408eca00  complete destructor of the 0xd0-byte object of 0x1408eb240
//   0x1408ed0d0  compute CustomStoreLayout (0x120 bytes) from the owner
//   0x1408ed6c0  layout fields +0x60..+0x7f
//   0x1408f28e0  indices of visible entries (std::vector<std::uint64_t>)
//   0x1408f2a30  maximum scroll extent
//   0x1408f35d0  replace the entry vector, re-clamp scroll when needed
//   0x1408f3830  set viewport size (throws std::invalid_argument)
//   0x1408f3970  scroll bar rectangle
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_523_types.hpp"

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                     // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);             // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                     // __cxa_allocate_exception
void sub_140af2410(void* ex);                                // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* self, const char* msg);             // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                              // ~invalid_argument
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);       // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99eb0(int e);                      // std::__throw_system_error
void sub_140ad2260(void* str, std::uint64_t n);              // string::reserve
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                       // string::_M_replace
void sub_140acf650(void* str);                               // string::_M_dispose
void sub_140ace5a0(void* thread);                            // std::thread::join
void* sub_140ace5f0(void* self);                             // base destructor of the 0xd0 object
void sub_1404e9450(void* vec, const std::uint64_t* value);   // vector<uint64>::_M_realloc_insert
// CRT / winpthread imports
void* memset(void* d, int c, std::size_t n);
int memcmp(const void* a, const void* b, std::size_t n);
int pthread_mutex_lock(void* m);
int pthread_mutex_unlock(void* m);
// this batch (called through the original entries)
gt::store::CustomStoreLayout* sub_1408ed0d0(gt::store::CustomStoreLayout* out, char* owner);
gt::store::CustomStoreRawVecU64* sub_1408f28e0(gt::store::CustomStoreRawVecU64* out, char* owner);
double sub_1408f2a30(char* owner);
}

namespace gt::store {

namespace {

// minsd a, b / maxsd a, b: the second operand wins when unordered.
inline double MinSd(double a, double b) { return a < b ? a : b; }
inline double MaxSd(double a, double b) { return a > b ? a : b; }

inline double F64(const char* p, std::uintptr_t off) { return GB_FIELD(double, p, off); }

inline double U64ToDouble(std::uint64_t v) { return static_cast<double>(v); }

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// Re-clamp the scroll pair at owner +0x140/+0x148 to [0, extent] (packed
// cmpltpd / andpd / andnpd / orpd / maxpd sequence of 0x1408f35d0/0x1408f3830).
inline void ClampScroll(char* owner) {
    double ext = sub_1408f2a30(owner);
    double a = GB_FIELD(double, owner, 0x140);
    double b = GB_FIELD(double, owner, 0x148);
    double ra = a < ext ? a : ext;
    double rb = b < ext ? b : ext;
    ra = ra > 0.0 ? ra : 0.0;
    rb = rb > 0.0 ? rb : 0.0;
    GB_FIELD(double, owner, 0x140) = ra;
    GB_FIELD(double, owner, 0x148) = rb;
}

// Release the local buffer of an in-object std::string (no _M_dispose call:
// the original inlines the check and the sized delete).
inline void DestroyStringAt(char* base, std::uintptr_t off) {
    char* p = GB_FIELD(char*, base, off);
    if (p != base + off + 0x10) sub_140af1ff0(p, GB_FIELD(std::uint64_t, base, off + 0x10) + 1);
}

// Member destruction shared by 0x1408eb240 and 0x1408eca00.
inline void Object0d0_DestroyMembers(char* self) {
    char* end = GB_FIELD(char*, self, 0xc0);
    char* it = GB_FIELD(char*, self, 0xb8);
    GB_FIELD(char*, self, 0) = GB_G(char*, 0x140d08c70) + 0x10;
    if (end != it) {
        do {
            DestroyStringAt(it, 0);
            it += 0x28;
        } while (end != it);
        it = GB_FIELD(char*, self, 0xb8);
    }
    if (it != nullptr)
        sub_140af1ff0(it, static_cast<std::uint64_t>(GB_FIELD(char*, self, 0xc8) - it));
    DestroyStringAt(self, 0x98);
    DestroyStringAt(self, 0x78);
    DestroyStringAt(self, 0x58);
    DestroyStringAt(self, 0x38);
    DestroyStringAt(self, 0x18);
}

constexpr char kDigits2[201] =
    "00010203040506070809101112131415161718192021222324252627282930313233343536373839"
    "40414243444546474849505152535455565758596061626364656667686970717273747576777879"
    "8081828384858687888990919293949596979899";

}  // namespace

// 0x1408eb090 (431 bytes): std::vector<double>::assign(n, *value) clone.  The
// compiler proved the value is +0.0 for the memset paths but still reads
// *value for the tail fill; reproduced as is.
void sub_1408eb090(CustomStoreRawVecU64* v, std::uint64_t n, const std::uint64_t* value) {
    std::uint64_t* begin = v->begin;
    std::uint64_t cap_bytes =
        static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) - reinterpret_cast<char*>(begin));
    if (static_cast<std::uint64_t>(static_cast<std::int64_t>(cap_bytes) >> 3) < n) {
        std::uint64_t bytes = n * 8;
        std::uint64_t* p = static_cast<std::uint64_t*>(sub_140af2030(bytes));
        p = static_cast<std::uint64_t*>(memset(p, 0, bytes));
        std::uint64_t* e = reinterpret_cast<std::uint64_t*>(reinterpret_cast<char*>(p) + bytes);
        v->begin = p;
        v->end = e;
        v->cap = e;
        if (begin != nullptr) sub_140af1ff0(begin, cap_bytes);
        return;
    }
    std::uint64_t* end = v->end;
    std::uint64_t size_bytes =
        static_cast<std::uint64_t>(reinterpret_cast<char*>(end) - reinterpret_cast<char*>(begin));
    std::uint64_t size = static_cast<std::uint64_t>(static_cast<std::int64_t>(size_bytes) >> 3);
    if (size >= n) {
        std::uint64_t* new_end = begin;
        if (n != 0) {
            new_end = begin + n;
            memset(begin, 0, n * 8);
        }
        if (end != new_end) v->end = new_end;
        return;
    }
    std::uint64_t first;
    if (end == begin) {
        first = 0;  // +0.0
    } else {
        memset(begin, 0, size_bytes);
        first = *value;
    }
    *end = first;
    std::uint64_t rest = n - 1 - size;
    for (std::uint64_t i = 0; i != rest; ++i) end[1 + i] = *value;
    v->end = end + 1 + rest;
}
GB_HOOK(0x1408eb090, gt::store::sub_1408eb090)

// 0x1408eb240 (285 bytes): deleting destructor (object size 0xd0).
void sub_1408eb240(char* self) {
    Object0d0_DestroyMembers(self);
    sub_140ace5f0(self);
    sub_140af1ff0(self, 0xd0);
}
GB_HOOK(0x1408eb240, gt::store::sub_1408eb240)

// 0x1408eb360 (653 bytes): std::to_string(value) with "," inserted every three
// digits from the right (after a leading '-').
CustomStoreRawString* sub_1408eb360(CustomStoreRawString* out, std::int64_t value) {
    std::uint64_t neg = static_cast<std::uint64_t>(value) >> 63;
    std::uint64_t mag = 0 - static_cast<std::uint64_t>(value);
    if (static_cast<std::int64_t>(mag) < 0) mag = static_cast<std::uint64_t>(value);
    std::uint32_t len;
    if (mag <= 9) {
        len = 1;
    } else {
        std::uint64_t x = mag;
        len = 1;
        for (;;) {
            if (x <= 99) {
                len += 1;
                break;
            }
            if (x <= 999) {
                len += 2;
                break;
            }
            if (x <= 9999) {
                len += 3;
                break;
            }
            len += 4;
            if (x <= 99999) break;
            x /= 10000;
        }
    }
    out->buf[0] = 0;
    std::uint64_t total = static_cast<std::uint32_t>(len + static_cast<std::uint32_t>(neg));
    out->p = out->buf;
    out->len = 0;
    struct DisposeGuard {
        CustomStoreRawString* s;
        ~DisposeGuard() {
            if (s != nullptr) sub_140acf650(s);
        }
    } guard{out};
    sub_140ad2260(out, total);
    char* p = out->p;
    p[0] = '-';
    p += neg;
    if (mag > 99) {
        std::uint32_t pos = len - 1;
        std::uint64_t old;
        do {
            std::uint64_t r = mag % 100;
            old = mag;
            mag /= 100;
            char hi = kDigits2[2 * r + 1];
            char lo = kDigits2[2 * r];
            p[pos] = hi;
            p[static_cast<std::uint32_t>(pos - 1)] = lo;
            pos -= 2;
        } while (old > 9999);
    }
    char c = static_cast<char>(mag + 0x30);
    if (mag > 9) {
        p[1] = kDigits2[2 * mag + 1];
        c = kDigits2[2 * mag];
    }
    p[0] = c;
    out->p[total] = 0;
    out->len = total;
    std::uint64_t limit = static_cast<std::uint64_t>(out->p[0] == '-') + 3;
    std::uint64_t pos = total;
    while (limit < pos) {
        std::uint64_t size = out->len;
        pos -= 3;
        if (size < pos)
            sub_140b99ad0(GB_GP(const char, 0x140cce2a0), GB_GP(const char, 0x140cce28a), pos, size);
        sub_140acf670(out, pos, 0, GB_GP(const char, 0x140cce2d7), 1);
    }
    guard.s = nullptr;
    return out;
}
GB_HOOK(0x1408eb360, gt::store::sub_1408eb360)

// 0x1408ec960 (147 bytes): set the stop flag (+0x38, atomic), join the worker
// thread (+0x40) when joinable, then under the mutex at +0x00 clear the flag
// at +0x08 and release/zero the buffer at +0x10..+0x30.
int sub_1408ec960(char* self) {
    (void)__atomic_exchange_n(reinterpret_cast<bool*>(self + 0x38), true, __ATOMIC_SEQ_CST);
    if (GB_FIELD(std::uint64_t, self, 0x40) != 0) sub_140ace5a0(self + 0x40);
    int rc = pthread_mutex_lock(self);
    if (rc != 0) sub_140b99eb0(rc);
    char* buf = GB_FIELD(char*, self, 0x10);
    GB_FIELD(std::uint8_t, self, 0x08) = 0;
    if (buf != nullptr)
        sub_140af1ff0(buf, static_cast<std::uint64_t>(GB_FIELD(char*, self, 0x30) - buf));
    GB_FIELD(std::uint64_t, self, 0x10) = 0;
    GB_FIELD(std::uint64_t, self, 0x18) = 0;
    GB_FIELD(std::uint64_t, self, 0x30) = 0;
    GB_FIELD(std::uint64_t, self, 0x20) = 0;
    GB_FIELD(std::uint64_t, self, 0x28) = 0;
    return pthread_mutex_unlock(self);
}
GB_HOOK(0x1408ec960, gt::store::sub_1408ec960)

// 0x1408eca00 (272 bytes): complete destructor of the 0xd0-byte object.
void* sub_1408eca00(char* self) {
    Object0d0_DestroyMembers(self);
    return sub_140ace5f0(self);
}
GB_HOOK(0x1408eca00, gt::store::sub_1408eca00)

// 0x1408ed0d0 (1518 bytes): compute the layout record from the owner.
CustomStoreLayout* sub_1408ed0d0(CustomStoreLayout* out, char* s) {
    memset(out, 0, 0x120);
    const double H = F64(s, 0x130);
    const double W = F64(s, 0x128);
    const std::uint32_t cnt = GB_FIELD(std::uint32_t, s, 0x1a0);
    const double ws = W / 1680.0;
    const double hs = H / 908.0;
    out->count_30 = cnt;
    const double a178 = (178.0 * H) / 908.0;
    const double a50 = (50.0 * H) / 908.0;
    const double sc = MinSd(hs, ws);
    const double t = F64(s, 0x138);
    const double s18 = 18.0 * sc;
    const double s48 = 48.0 * sc;
    const double s44 = 44.0 * sc;
    const double s14 = 14.0 * sc;
    const double ease = ((1.0 - (3.0 - (t + t)) * (t * t)) * H) * 0.075;
    const double s26p = 26.0 * sc + s18;
    const double x4 = MaxSd(W - (s18 + s18), 1.0);
    const double x14 = a178 + ease;
    const double x5 = MaxSd((H - a178) - 30.0 * sc, 1.0);
    const double s24 = 24.0 * sc;
    const double y18 = (a50 + ease) - s24;
    const double x11 = s24 + x14;
    const double x9 = MaxSd(x4 - 128.0 * sc, 1.0);
    const double x8 = MaxSd(x5 - s44, 1.0);
    out->value_40 = s18;
    out->value_48 = x14;
    out->value_50 = x4;
    out->value_58 = x5;
    out->value_60 = s26p;
    out->value_68 = x11;
    out->value_70 = x9;
    out->value_78 = x8;
    const double x14b = (100.0 * H) / 908.0 + ease;
    const double h78 = (H * 78.0) / 908.0;
    const double x0 = s18 + x4;
    out->value_80 = s18;
    out->value_88 = x14b;
    out->value_90 = x4;
    out->value_98 = h78;
    out->value_a0 = W - 94.0 * sc;
    out->value_a8 = y18;
    out->value_b0 = 50.0 * sc;
    out->value_b8 = s48;
    out->value_c0 = W - 386.0 * sc;
    out->value_c8 = y18;
    out->value_d0 = 252.0 * sc;
    out->value_d8 = s48;
    const double x0b = x0 - 25.0 * sc;
    const double cm1 = static_cast<double>(static_cast<std::uint32_t>(cnt - 1)) * s14;
    const std::uint64_t ua = GB_FIELD(std::uint64_t, s, 0x08);
    out->value_e0 = x0b;
    out->value_e8 = x11;
    out->value_f0 = 9.0 * sc;
    out->value_f8 = x8;
    double r0 = x9 - cm1;
    const std::uint64_t ub = GB_FIELD(std::uint64_t, s, 0x10);
    r0 = r0 / static_cast<double>(cnt);
    out->value_00 = sc;
    out->value_08 = s14;
    r0 = MaxSd(r0, 1.0);
    out->value_10 = r0;
    out->value_18 = (160.0 * r0) * 0.00390625;
    double d = 0.0;
    if (ua >= ub) d = U64ToDouble(ua - ub);
    out->value_28 = d;
    const double x11b = x11 - F64(s, 0x140);
    double q = d / static_cast<double>(GB_FIELD(std::uint32_t, s, 0x1a4));
    q = MinSd(q, 1.0);
    q = MaxSd(q, 0.0);
    // pow through the original import thunk (no builtin expansion).
    const double pw = GB_FNP(double(double, double), 0x1409e1558)(1.0 - q, 3.0);
    char* const vb = GB_FIELD(char*, s, 0x50);
    const std::int64_t bytes = GB_FIELD(char*, s, 0x58) - vb;
    const std::uint64_t n = static_cast<std::uint64_t>(bytes >> 4) * 0x6db6db6db6db6db7ull;
    const double x6 = ((1.0 - (1.0 - pw)) * 12.0) * sc + x11b;
    out->index_38 = n;
    out->value_20 = x6;
    if (bytes == 0) return out;
    const std::uint64_t key_len = GB_FIELD(std::uint64_t, s, 0xf0);
    const void* const key = GB_FIELD(const void*, s, 0xe8);
    std::uint64_t i;
    if (key_len > 0x7ffffffffffffffeull) {
        i = out->index_38;
    } else {
        char* e = vb;
        i = 0;
        for (;;) {
            if (GB_FIELD(std::uint32_t, e, 0x40) != 0 && GB_FIELD(std::uint32_t, e, 0x44) != 0) {
                const std::uint64_t el = GB_FIELD(std::uint64_t, e, 0x08);
                if (el == 0) {
                    out->index_38 = i;
                    if (key_len == 0) break;
                } else if (el == key_len && memcmp(GB_FIELD(const void*, e, 0), key, key_len) == 0) {
                    break;
                }
            }
            ++i;
            e += 0x70;
            if (i >= n) {
                i = out->index_38;
                goto check;
            }
        }
        out->index_38 = i;
    }
check:
    if (i >= n) return out;
    {
        const double t3 = 3.0 * sc;
        out->value_100 = s26p;
        out->value_108 = x6;
        double a3 = x9 * 0.1;
        char* const e = vb + i * 0x70;
        double a2 = 0.1 * x8;
        const double e44 = static_cast<double>(GB_FIELD(std::uint32_t, e, 0x44));
        double x8b = x8 * 0.3;
        a3 = MinSd(a3, t3);
        a2 = MinSd(a2, a3);
        const double tw = a2 + a2;
        double r = e44 * (x9 - tw);
        r = r / static_cast<double>(GB_FIELD(std::uint32_t, e, 0x40));
        r = r + tw;
        x8b = MinSd(x8b, r);
        out->value_110 = x9;
        out->value_118 = x8b;
        out->value_20 = (s14 + x8b) + x6;
    }
    return out;
}
GB_HOOK(0x1408ed0d0, gt::store::sub_1408ed0d0)

// 0x1408ed6c0 (58 bytes): layout fields +0x60..+0x7f.  The owner is passed on
// unchanged in rdx.
CustomStoreRect32* sub_1408ed6c0(CustomStoreRect32* out, char* owner) {
    CustomStoreLayout l;
    sub_1408ed0d0(&l, owner);
    out->value_00 = l.value_60;
    out->value_08 = l.value_68;
    out->value_10 = l.value_70;
    out->value_18 = l.value_78;
    return out;
}
GB_HOOK(0x1408ed6c0, gt::store::sub_1408ed6c0)

// 0x1408f28e0 (334 bytes): indices of the 0x80-byte entries at owner
// +0x38..+0x40 whose name (+0x08/+0x10) equals the selected name at
// +0xe8/+0xf0; all entries when the vector at +0x20/+0x28 is empty.
CustomStoreRawVecU64* sub_1408f28e0(CustomStoreRawVecU64* out, char* s) {
    char* end = GB_FIELD(char*, s, 0x40);
    char* begin = GB_FIELD(char*, s, 0x38);
    const std::int64_t bytes = end - begin;
    const std::int64_t cnt = bytes >> 7;
    out->begin = nullptr;
    out->end = nullptr;
    out->cap = nullptr;
    struct VecGuard {
        CustomStoreRawVecU64* v;
        ~VecGuard() {
            if (v != nullptr && v->begin != nullptr)
                sub_140af1ff0(v->begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) -
                                                                  reinterpret_cast<char*>(v->begin)));
        }
    } guard{out};
    if (bytes != 0) {
        const std::uint64_t sz = static_cast<std::uint64_t>(cnt) * 8;
        std::uint64_t* p = static_cast<std::uint64_t*>(sub_140af2030(sz));
        out->begin = p;
        out->end = p;
        out->cap = reinterpret_cast<std::uint64_t*>(reinterpret_cast<char*>(p) + sz);
    }
    std::uint64_t idx = 0;
    if (cnt != 0) {
        std::uint64_t i = 0;
        for (;;) {
            bool push;
            if (GB_FIELD(std::uint64_t, s, 0x28) == GB_FIELD(std::uint64_t, s, 0x20)) {
                push = true;
            } else {
                char* el = begin + (i << 7);
                const std::uint64_t len = GB_FIELD(std::uint64_t, el, 0x10);
                if (len != GB_FIELD(std::uint64_t, s, 0xf0))
                    push = false;
                else if (len == 0)
                    push = true;
                else
                    push = memcmp(GB_FIELD(const void*, el, 0x08), GB_FIELD(const void*, s, 0xe8), len) == 0;
            }
            if (push) {
                std::uint64_t* e = out->end;
                if (e == out->cap) {
                    sub_1404e9450(out, &idx);
                    end = GB_FIELD(char*, s, 0x40);
                    begin = GB_FIELD(char*, s, 0x38);
                } else {
                    *e = i;
                    out->end = e + 1;
                }
            }
            ++i;
            idx = i;
            if (i >= static_cast<std::uint64_t>((end - begin) >> 7)) break;
        }
    }
    guard.v = nullptr;
    return out;
}
GB_HOOK(0x1408f28e0, gt::store::sub_1408f28e0)

// 0x1408f2a30 (235 bytes): scroll extent = rows * (row height + gap) - gap
// + (gap when the trailing pad is positive) + pad - visible height, >= 0.
double sub_1408f2a30(char* owner) {
    CustomStoreLayout l;
    sub_1408ed0d0(&l, owner);
    CustomStoreRawVecU64 v;
    sub_1408f28e0(&v, owner);
    const std::uint64_t n = static_cast<std::uint64_t>(
        (reinterpret_cast<char*>(v.end) - reinterpret_cast<char*>(v.begin)) >> 3);
    if (v.begin != nullptr)
        sub_140af1ff0(v.begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(v.cap) -
                                                         reinterpret_cast<char*>(v.begin)));
    const double pad = l.value_118;
    const std::uint64_t per = l.count_30;
    const std::uint64_t num = per - 1 + n;
    double body;
    double gap;
    if (num < per) {
        body = 0.0;
        gap = 0.0;
    } else {
        const double g = l.value_08;
        const std::uint64_t rows = num / per;
        body = U64ToDouble(rows) * (l.value_18 + g);
        body = body - g;
        gap = (0.0 < pad) ? g : 0.0;
    }
    double r = gap + pad;
    r = r + body;
    r = r - l.value_78;
    return MaxSd(r, 0.0);
}
GB_HOOK(0x1408f2a30, gt::store::sub_1408f2a30)

// 0x1408f35d0 (603 bytes): take over a new entry vector (moved from *src),
// reset the pending deque/state and re-clamp the scroll pair when the
// layout's +0x118 value changed.
void sub_1408f35d0(char* self, CustomStoreRawVecU64* src) {
    CustomStoreLayout l;
    sub_1408ed0d0(&l, self);
    const double before = l.value_118;
    if (GB_FIELD(std::int32_t, self, 0x1b0) == 2) {
        GB_FIELD(std::uint64_t, self, 0x1b0) = 0;
        GB_FIELD(std::uint64_t, self, 0x1b8) = 0;
        GB_FIELD(std::uint16_t, self, 0x1aa) = 0;
        GB_FIELD(std::uint64_t, self, 0x188) = 0;
    }
    // std::deque at +0x98: start {cur a8, first b0, last b8, node c0},
    // finish {cur c8, first d0, last d8, node e0}; nodes are 0x1f8 bytes.
    std::int32_t* cur = GB_FIELD(std::int32_t*, self, 0xa8);
    if (cur != GB_FIELD(std::int32_t*, self, 0xc8) && *cur == 2) {
        const std::uint64_t first = GB_FIELD(std::uint64_t, self, 0xb0);
        const std::uint64_t last = GB_FIELD(std::uint64_t, self, 0xb8);
        const std::uint64_t node = GB_FIELD(std::uint64_t, self, 0xc0);
        void** stop = GB_FIELD(void**, self, 0xe0) + 1;
        for (void** it = GB_FIELD(void**, self, 0xc0) + 1; it < stop; ++it) sub_140af1ff0(*it, 0x1f8);
        GB_FIELD(std::int32_t*, self, 0xc8) = cur;
        GB_FIELD(std::uint64_t, self, 0xd0) = first;
        GB_FIELD(std::uint64_t, self, 0xd8) = last;
        GB_FIELD(std::uint64_t, self, 0xe0) = node;
    }
    char* old_begin = GB_FIELD(char*, self, 0x50);
    char* old_end = GB_FIELD(char*, self, 0x58);
    char* old_cap = GB_FIELD(char*, self, 0x60);
    GB_FIELD(std::uint64_t*, self, 0x50) = src->begin;
    GB_FIELD(std::uint64_t*, self, 0x58) = src->end;
    GB_FIELD(std::uint64_t*, self, 0x60) = src->cap;
    src->cap = nullptr;
    src->begin = nullptr;
    src->end = nullptr;
    for (char* e = old_begin; e != old_end; e += 0x70) {
        DestroyStringAt(e, 0x48);
        DestroyStringAt(e, 0x20);
        DestroyStringAt(e, 0x00);
    }
    if (old_begin != nullptr) sub_140af1ff0(old_begin, static_cast<std::uint64_t>(old_cap - old_begin));
    sub_1408ed0d0(&l, self);
    if (l.value_118 == before) return;
    GB_FIELD(std::uint64_t, self, 0x1b0) = 0;
    GB_FIELD(std::uint64_t, self, 0x1b8) = 0;
    GB_FIELD(std::uint64_t, self, 0x150) = 0;
    GB_FIELD(std::uint16_t, self, 0x1aa) = 0;
    GB_FIELD(std::uint64_t, self, 0x188) = 0;
    ClampScroll(self);
}
GB_HOOK(0x1408f35d0, gt::store::sub_1408f35d0)

// 0x1408f3830 (319 bytes): set the viewport size.
void sub_1408f3830(char* self, double w, double h) {
    const double kMax = 1.7976931348623157e308;
    if (!(__builtin_fabs(w) <= kMax) || !(__builtin_fabs(h) <= kMax) || 0.0 >= w || 0.0 >= h ||
        w > 65536.0 || h > 65536.0) {
        void* ex = sub_140af2120(16);
        ExFreeGuard g{ex};
        sub_140ac6080(ex, GB_GP(const char, 0x140cce649));  // "custom store viewport invalid"
        g.p = nullptr;
        sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
    }
    if (w == F64(self, 0x128) && h == F64(self, 0x130)) return;
    GB_FIELD(std::uint16_t, self, 0x1aa) = 0;
    GB_FIELD(std::uint64_t, self, 0x188) = 0;
    GB_FIELD(double, self, 0x128) = w;
    GB_FIELD(double, self, 0x130) = h;
    GB_FIELD(std::uint64_t, self, 0x1b0) = 0;
    GB_FIELD(std::uint64_t, self, 0x1b8) = 0;
    ClampScroll(self);
}
GB_HOOK(0x1408f3830, gt::store::sub_1408f3830)

// 0x1408f3970 (186 bytes): scroll bar rectangle (all zero when nothing
// scrolls).
CustomStoreRect32* sub_1408f3970(CustomStoreRect32* out, char* owner) {
    CustomStoreLayout l;
    sub_1408ed0d0(&l, owner);
    const double ext = sub_1408f2a30(owner);
    if (0.0 >= ext) {
        out->value_00 = 0.0;
        out->value_08 = 0.0;
        out->value_10 = 0.0;
        out->value_18 = 0.0;
        return out;
    }
    const double track = l.value_118;
    const double view = l.value_78;
    double thumb = (track * view) / (view + ext);
    thumb = MaxSd(thumb, 32.0 * l.value_00);
    double y = (track - thumb) * F64(owner, 0x140);
    y = y / ext;
    out->value_00 = l.value_e0;
    out->value_08 = y + l.value_e8;
    out->value_10 = l.value_f0;
    out->value_18 = thumb;
    return out;
}
GB_HOOK(0x1408f3970, gt::store::sub_1408f3970)

}  // namespace gt::store
