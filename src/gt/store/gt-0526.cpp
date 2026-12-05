// Batch gt-0526 (index 525), part 2: store purchase-dialog layout.
// 0x1408fe580 builds the layout object (hidden result pointer, returned) from
// the custom store popup (see src_pending/gt/store/gt-0525.cpp: +0x108 width,
// +0x110 height, +0x15f/+0x160 focus state).  Translated from out/base.exe
// disassembly, cross-checked with Hex-Rays and the LSDA call-site table:
// every landing pad ends in the layout destructor 0x140b6c7f0; call sites
// without an LSDA entry (move-assign, std::to_string(unsigned), _M_dispose)
// are routed through noexcept wrappers so a throw terminates as in the
// original.
// layout (result, opaque, GB_FIELD):
//   +0x000 u8,u8  +0x008 double t  +0x010..0x028  +0x030.. doubles (rects)
//   +0x0b0/+0x0d0/+0x0f0/+0x110/+0x148/+0x180/+0x1a0 std::string
//   +0x130..+0x144 int32[6]  +0x168 int32  +0x170 u32  +0x174 u32
//   +0x178 int64 price  +0x1c0 std::vector<StoreButton>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_525_types.hpp"

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size) noexcept;                    // operator delete(void*, size_t)
void sub_140ad2440(void* dst, const void* src);                              // string::_M_assign
void sub_140ad2260(void* s, std::uint64_t n);                                // string::reserve
void* sub_140acf670(void* s, std::uint64_t pos, std::uint64_t n1, const char* p,
                    std::uint64_t n2);                                        // string::_M_replace
void* sub_140ad2390(void* s, const char* p, std::uint64_t n);                // string::_M_append
void* sub_140ad3540(void* dst, void* src);                                   // string::operator=(string&&)
void sub_140acf650(void* s);                                                 // string::_M_dispose
void sub_140085a30(void* out, const char* lhs, const void* rhs);             // operator+(const char*, const string&)
void sub_140077ea0(void* out, void* lhs, void* rhs);                         // operator+(string&&, string&&)
void sub_140001770(void* out, std::uint32_t v);                              // std::to_string(unsigned)
void sub_140088440(void* s, const char* b, const char* e, int tag);          // string::_M_construct<const char*>
void sub_1408f8270(void* vec, const void* button);                           // vector<StoreButton>::push_back
void sub_140b6c7f0(void* layout);                                            // layout destructor
[[noreturn]] void sub_140b99a30(const char* what);                           // std::__throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                       // std::__throw_out_of_range_fmt
}

namespace gt::store {

namespace {

using gt::b525::StoreButton;
using Str = gt::inventory::CxxString;

// Call sites outside the LSDA call-site table: an exception terminates.
inline void MoveAssignNx(void* dst, void* src) noexcept { sub_140ad3540(dst, src); }
inline void ToStringNx(Str* out, std::uint32_t v) noexcept { sub_140001770(out, v); }
inline void DisposeNx(Str* s) noexcept { sub_140acf650(s); }

inline void DisposeInline(Str* s) noexcept
{
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

// Exception cleanup of a constructed local string (landing pads call
// _M_dispose); the normal path disposes explicitly and disarms the guard.
struct StrGuard {
    Str* s;
    ~StrGuard()
    {
        if (s != nullptr) sub_140acf650(s);
    }
};

// Landing pads end in the layout destructor (the result is under construction).
struct LayoutGuard {
    std::uint8_t* p;
    ~LayoutGuard()
    {
        if (p != nullptr) sub_140b6c7f0(p);
    }
};

inline void InitEmpty(Str* s)
{
    s->ptr = s->buf;
    s->length = 0;
    s->buf[0] = 0;
}

// basic_string move construction as inlined by the original.
inline void MoveStr(Str* dst, Str* src)
{
    dst->ptr = dst->buf;
    if (src->ptr == src->buf) {
        std::uint32_t n = static_cast<std::uint32_t>(src->length + 1) & 0x3f;
        for (std::uint32_t i = 0; i < n; ++i) dst->buf[i] = src->buf[i];
    } else {
        dst->ptr = src->ptr;
        dst->capacity = src->capacity;
    }
    dst->length = src->length;
    src->ptr = src->buf;
    src->buf[0] = 0;
    src->length = 0;
}

// Temporary button: name SSO pointer set, bytes +0x08..+0x67 cleared.
inline void InitButton(StoreButton* b, std::uint8_t f69, std::uint8_t f6a, std::int32_t v6c)
{
    b->flag_68 = 0;
    b->flag_69 = f69;
    b->flag_6a = f6a;
    b->unknown_6b = 0;
    b->value_6c = v6c;
    b->name.ptr = b->name.buf;
    std::uint8_t* raw = reinterpret_cast<std::uint8_t*>(b);
    for (int i = 0x08; i < 0x68; ++i) raw[i] = 0;
}

inline void ConstructLit(Str* s, std::uint64_t va, std::uint64_t len)
{
    const char* p = GB_GP(const char, va);
    sub_140088440(s, p, p + len, 0);
}

constexpr char kDigits[201] =
    "0001020304050607080910111213141516171819"
    "2021222324252627282930313233343536373839"
    "4041424344454647484950515253545556575859"
    "6061626364656667686970717273747576777879"
    "8081828384858687888990919293949596979899";

inline unsigned ToCharsLen(std::uint64_t v)
{
    unsigned n = 1;
    for (;;) {
        if (v < 10) return n;
        if (v < 100) return n + 1;
        if (v < 1000) return n + 2;
        if (v < 10000) return n + 3;
        v /= 10000u;
        n += 4;
    }
}

}  // namespace

// 0x1408fe580: compute the purchase dialog layout for the custom store popup.
std::uint8_t* StoreBuyDialogLayout(std::uint8_t* out, const std::uint8_t* src)
{
    GB_FIELD(std::uint16_t, out, 0x0) = 0;
    for (int off = 0x08; off < 0xb0; off += 8) GB_FIELD(std::uint64_t, out, off) = 0;
    GB_FIELD(char*, out, 0xb0) = reinterpret_cast<char*>(out + 0xc0);
    GB_FIELD(char*, out, 0xd0) = reinterpret_cast<char*>(out + 0xe0);
    GB_FIELD(char*, out, 0xf0) = reinterpret_cast<char*>(out + 0x100);
    GB_FIELD(char*, out, 0x110) = reinterpret_cast<char*>(out + 0x120);
    GB_FIELD(std::uint64_t, out, 0x140) = 0x1397faaffull;
    GB_FIELD(char*, out, 0x148) = reinterpret_cast<char*>(out + 0x158);
    GB_FIELD(std::uint8_t, out, 0xc0) = 0;
    GB_FIELD(std::uint64_t, out, 0xb8) = 0;
    GB_FIELD(std::uint8_t, out, 0xe0) = 0;
    GB_FIELD(std::uint64_t, out, 0xd8) = 0;
    GB_FIELD(std::uint8_t, out, 0x100) = 0;
    GB_FIELD(std::uint64_t, out, 0xf8) = 0;
    GB_FIELD(std::uint8_t, out, 0x120) = 0;
    GB_FIELD(std::uint64_t, out, 0x118) = 0;
    GB_FIELD(std::uint64_t, out, 0x130) = 0;
    GB_FIELD(std::uint64_t, out, 0x138) = 0;
    GB_FIELD(std::uint8_t, out, 0x158) = 0;
    GB_FIELD(std::uint64_t, out, 0x150) = 0;
    GB_FIELD(std::uint32_t, out, 0x168) = 1;
    GB_FIELD(std::uint64_t, out, 0x170) = 1;
    GB_FIELD(std::uint64_t, out, 0x178) = 0;
    GB_FIELD(std::uint8_t, out, 0x190) = 0;
    GB_FIELD(std::uint8_t, out, 0x1b0) = 0;
    const double t = GB_FIELD(double, src, 0x118);
    GB_FIELD(char*, out, 0x180) = reinterpret_cast<char*>(out + 0x190);
    GB_FIELD(char*, out, 0x1a0) = reinterpret_cast<char*>(out + 0x1b0);
    GB_FIELD(std::uint64_t, out, 0x188) = 0;
    GB_FIELD(std::uint8_t, out, 0x0) = src[0x159];
    GB_FIELD(std::uint64_t, out, 0x1a8) = 0;
    GB_FIELD(std::uint8_t, out, 0x1) = src[0x15b];
    GB_FIELD(std::uint64_t, out, 0x1d0) = 0;
    GB_FIELD(std::uint64_t, out, 0x1c0) = 0;
    GB_FIELD(std::uint64_t, out, 0x1c8) = 0;
    GB_FIELD(double, out, 0x08) = (3.0 - (t + t)) * (t * t);
    GB_FIELD(std::uint64_t, out, 0x10) = 0;
    GB_FIELD(std::uint64_t, out, 0x18) = 0;
    GB_FIELD(std::uint64_t, out, 0x20) = GB_FIELD(std::uint64_t, src, 0x108);
    GB_FIELD(std::uint64_t, out, 0x28) = GB_FIELD(std::uint64_t, src, 0x110);

    LayoutGuard lg{out};
    sub_140ad2440(out + 0xb0, src + 0x00);
    sub_140ad2440(out + 0xd0, src + 0x20);
    sub_140ad2440(out + 0xf0, src + 0x40);
    sub_140ad2440(out + 0x110, src + 0x60);
    for (int i = 0; i < 6; ++i)
        GB_FIELD(std::uint32_t, out, 0x130 + 4 * i) = GB_FIELD(std::uint32_t, src, 0x80 + 4 * i);
    sub_140ad2440(out + 0x148, src + 0x98);

    GB_FIELD(std::uint32_t, out, 0x168) = GB_FIELD(std::uint32_t, src, 0xb8);
    const std::uint32_t qty = GB_FIELD(std::uint32_t, src, 0xc0);
    GB_FIELD(std::uint32_t, out, 0x170) = qty;
    GB_FIELD(std::uint32_t, out, 0x174) = qty * GB_FIELD(std::uint32_t, src, 0x94);
    const std::int64_t price = static_cast<std::int64_t>(GB_FIELD(std::int32_t, src, 0x88))
                               * static_cast<std::int64_t>(GB_FIELD(std::uint32_t, src, 0xc0));
    GB_FIELD(std::int64_t, out, 0x178) = price;

    // Scale factor k and the dialog frame (bx, by).
    const double W = GB_FIELD(double, src, 0x108);
    const double H = GB_FIELD(double, src, 0x110);
    double m = 18.0;
    const double x0 = 0.025 * W;
    if (m > x0) m = x0 > 1.0 ? x0 : 1.0;
    double s;
    if (H > W) {
        const double a = H / 430.0;
        double b = (W - (m + m)) / 750.0;
        b = b > 0.001 ? b : 0.001;
        s = a < b ? a : b;
    } else {
        const double a = H / 908.0;
        const double b = W / 1680.0;
        s = a < b ? a : b;
    }
    const double p = GB_FIELD(double, out, 0x08);
    const double k = (0.06 * p + 0.94) * s;
    const double q = ((1.0 - p) * 12.0) * s;
    const double v0 = 0.5 * H + q;
    const double w368 = 368.0 * k;
    const double half = 0.5 * w368;
    const double w750 = 750.0 * k;
    const double bx = (W - w750) * 0.5;
    GB_FIELD(double, out, 0x40) = w750;
    GB_FIELD(double, out, 0x48) = w368;
    const double t36 = 36.0 * k;
    double c = H - half;
    c = c - m;
    const double lo = m + half;
    c = c > lo ? c : lo;
    double v = v0 < c ? v0 : c;
    v = v > lo ? v : lo;
    const double t96 = 96.0 * k;
    const double by = v - half;
    GB_FIELD(double, out, 0x30) = bx;
    GB_FIELD(double, out, 0x38) = by;
    GB_FIELD(double, out, 0x50) = 327.0 * k + bx;
    GB_FIELD(double, out, 0x58) = t36 + by;
    GB_FIELD(double, out, 0x60) = t96;
    GB_FIELD(double, out, 0x68) = t96;

    const bool priced = src[0x15b] != 0;
    const double c2 = priced ? 54.0 : 99.0;
    const double k686 = 686.0 * k;
    const double k35 = 35.0 * k;
    const double k211 = 211.0 * k;
    const double bx32 = bx + 32.0 * k;
    GB_FIELD(double, out, 0xa0) = k686;
    GB_FIELD(double, out, 0xa8) = k35;
    GB_FIELD(double, out, 0x80) = k686;
    GB_FIELD(double, out, 0x88) = c2 * k;
    GB_FIELD(double, out, 0x70) = bx32;
    GB_FIELD(double, out, 0x78) = 153.0 * k + by;
    GB_FIELD(double, out, 0x90) = bx32;
    GB_FIELD(double, out, 0x98) = by + k211;

    StoreButton btn;
    if (!priced) {
        sub_140ad2440(out + 0x180, src + 0xc8);
        InitButton(&btn, 1, 1, 0);
        ConstructLit(&btn.name, 0x140cced24, 6);                // "cancel"
        StrGuard g_name{&btn.name};
        btn.label.ptr = btn.label.buf;
        ConstructLit(&btn.label, 0x140ccf4c4, 8);               // "Continue"
        StrGuard g_label{&btn.label};
        btn.x = 265.0 * k + GB_FIELD(double, out, 0x30);
        btn.y = 267.0 * k + GB_FIELD(double, out, 0x38);
        btn.w = k * 220.0;
        btn.h = k * 68.0;
        btn.value_60 = GB_FIELD(double, src, 0x130);
        std::uint8_t sel = src[0x15f];
        if (sel != 0) sel = GB_FIELD(std::int32_t, src, 0x160) == 0;
        btn.flag_68 = sel;
        sub_1408f8270(out + 0x1c0, &btn);
        g_label.s = nullptr;
        DisposeNx(&btn.label);
        g_name.s = nullptr;
        DisposeNx(&btn.name);
        lg.p = nullptr;
        return out;
    }

    // Price text: std::to_string(price) with ',' thousands separators.
    {
        Str num;
        const std::uint64_t neg = static_cast<std::uint64_t>(price) >> 63;
        const std::uint64_t uv = price > 0 ? static_cast<std::uint64_t>(price)
                                           : 0 - static_cast<std::uint64_t>(price);
        const unsigned ndig = ToCharsLen(uv);
        std::uint64_t len = static_cast<std::uint32_t>(ndig + static_cast<unsigned>(neg));
        InitEmpty(&num);
        StrGuard g_num{&num};
        sub_140ad2260(&num, len);
        {
            char* first = num.ptr;
            first[0] = '-';
            first += neg;
            std::uint64_t val = uv;
            unsigned pos = ndig - 1;
            while (val >= 100) {
                const unsigned d = static_cast<unsigned>(val % 100) * 2;
                val /= 100;
                first[pos] = kDigits[d + 1];
                first[pos - 1] = kDigits[d];
                pos -= 2;
            }
            if (val >= 10) {
                const unsigned d = static_cast<unsigned>(val) * 2;
                first[1] = kDigits[d + 1];
                first[0] = kDigits[d];
            } else {
                first[0] = static_cast<char>('0' + val);
            }
        }
        num.ptr[len] = 0;
        num.length = len;
        if (len != 0) {
            const std::uint64_t minpos = (num.ptr[0] == '-' ? 1u : 0u) + 3u;
            while (minpos < len) {
                len -= 3;
                if (num.length < len)
                    sub_140b99ad0(GB_GP(const char, 0x140ccf420),   // "%s: __pos (which is %zu) > ..."
                                  GB_GP(const char, 0x140ccf408),   // "basic_string::replace"
                                  len, num.length);
                sub_140acf670(&num, len, 0, GB_GP(const char, 0x140ccf457), 1);  // ","
            }
        }

        Str t1;
        sub_140085a30(&t1, GB_GP(const char, 0x140ccf459), src + 0x20);  // "Buy " + name
        StrGuard g_t1{&t1};
        if (t1.length + 0x8000000000000008ull <= 6) sub_140b99a30(GB_GP(const char, 0x140ccf45e));
        Str* r = static_cast<Str*>(sub_140ad2390(&t1, GB_GP(const char, 0x140ccf473), 7));  // " for `9"
        Str t2;
        MoveStr(&t2, r);
        StrGuard g_t2{&t2};
        Str t3;
        sub_140077ea0(&t3, &t2, &num);
        StrGuard g_t3{&t3};
        if (t3.length + 0x8000000000000009ull <= 7) sub_140b99a30(GB_GP(const char, 0x140ccf45e));
        r = static_cast<Str*>(sub_140ad2390(&t3, GB_GP(const char, 0x140ccf47b), 8));  // " Gems``?"
        Str t4;
        MoveStr(&t4, r);
        MoveAssignNx(out + 0x180, &t4);
        DisposeInline(&t4);
        g_t3.s = nullptr;
        DisposeInline(&t3);
        g_t2.s = nullptr;
        DisposeInline(&t2);
        g_t1.s = nullptr;
        DisposeInline(&t1);
        g_num.s = nullptr;
        DisposeInline(&num);
    }

    // Quantity text: std::to_string(count) + " " + name.
    {
        Str t1;
        ToStringNx(&t1, GB_FIELD(std::uint32_t, out, 0x174));
        StrGuard g_t1{&t1};
        if (t1.length == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140ccf45e));
        Str* r = static_cast<Str*>(sub_140ad2390(&t1, GB_GP(const char, 0x140ccf484), 1));  // " "
        Str t2;
        MoveStr(&t2, r);
        StrGuard g_t2{&t2};
        const std::uint64_t nlen = GB_FIELD(std::uint64_t, src, 0x28);
        const char* nptr = GB_FIELD(const char*, src, 0x20);
        if (0x7ffffffffffffffeull - t2.length < nlen) sub_140b99a30(GB_GP(const char, 0x140ccf45e));
        r = static_cast<Str*>(sub_140ad2390(&t2, nptr, nlen));
        Str t5;
        MoveStr(&t5, r);
        MoveAssignNx(out + 0x1a0, &t5);
        DisposeInline(&t5);
        g_t2.s = nullptr;
        DisposeInline(&t2);
        g_t1.s = nullptr;
        DisposeInline(&t1);
    }

    const double k34 = 34.0 * k;
    const double k267 = 267.0 * k;
    const double k68 = 68.0 * k;
    // "cancel" / "Cancel"
    {
        InitButton(&btn, 0, 1, 0);
        ConstructLit(&btn.name, 0x140cced24, 6);                // "cancel"
        StrGuard g_name{&btn.name};
        btn.label.ptr = btn.label.buf;
        ConstructLit(&btn.label, 0x140ccf486, 6);               // "Cancel"
        StrGuard g_label{&btn.label};
        btn.x = k34 + GB_FIELD(double, out, 0x30);
        btn.y = k267 + GB_FIELD(double, out, 0x38);
        btn.w = 186.0 * k;
        btn.h = 68.0 * k;
        btn.value_60 = GB_FIELD(double, src, 0x130);
        std::uint8_t sel = src[0x15f];
        if (sel != 0) sel = GB_FIELD(std::int32_t, src, 0x160) == 0;
        btn.flag_68 = sel;
        sub_1408f8270(out + 0x1c0, &btn);
        g_label.s = nullptr;
        DisposeInline(&btn.label);
        g_name.s = nullptr;
        DisposeInline(&btn.name);
    }
    // "OnStoreBuyConfirm" / "Buy"
    {
        InitButton(&btn, 1, 1, 0);
        ConstructLit(&btn.name, 0x140ccf48d, 17);               // "OnStoreBuyConfirm"
        StrGuard g_name{&btn.name};
        btn.label.ptr = btn.label.buf;
        ConstructLit(&btn.label, 0x140ccf49f, 3);               // "Buy"
        StrGuard g_label{&btn.label};
        btn.x = 568.0 * k + GB_FIELD(double, out, 0x30);
        btn.y = GB_FIELD(double, out, 0x38) + k267;
        btn.w = 148.0 * k;
        btn.h = k68;
        btn.value_60 = GB_FIELD(double, src, 0x138);
        std::uint8_t sel = src[0x15f];
        if (sel != 0) sel = GB_FIELD(std::int32_t, src, 0x160) == 1;
        btn.flag_68 = sel;
        sub_1408f8270(out + 0x1c0, &btn);
        g_label.s = nullptr;
        DisposeInline(&btn.label);
        g_name.s = nullptr;
        DisposeNx(&btn.name);
    }
    if (GB_FIELD(std::uint32_t, src, 0xc4) <= 1) {
        lg.p = nullptr;
        return out;
    }

    // Quantity stepper.
    GB_FIELD(double, out, 0xa8) = k35;
    {
        const double fx = GB_FIELD(double, out, 0x30);
        const double fy = GB_FIELD(double, out, 0x38);
        InitButton(&btn, 0, 0, -1);
        GB_FIELD(double, out, 0x90) = 230.0 * k + fx;
        GB_FIELD(double, out, 0x98) = k211 + fy;
        GB_FIELD(double, out, 0xa0) = 290.0 * k;
    }
    const double k54 = 54.0 * k;
    const double k44 = 44.0 * k;
    const double k207 = k * 207.0;
    {
        ConstructLit(&btn.name, 0x140ccf4a3, 14);               // "quantity_minus"
        StrGuard g_name{&btn.name};
        btn.label.ptr = btn.label.buf;
        ConstructLit(&btn.label, 0x140ccf4b2, 1);               // "-"
        StrGuard g_label{&btn.label};
        btn.value_60 = GB_FIELD(double, src, 0x140);
        btn.w = k54;
        btn.h = k44;
        btn.x = k * 168.0 + GB_FIELD(double, out, 0x30);
        btn.y = k207 + GB_FIELD(double, out, 0x38);
        std::uint8_t sel = src[0x15f];
        if (sel != 0) sel = GB_FIELD(std::int32_t, src, 0x160) == 2;
        btn.flag_68 = sel;
        btn.flag_6a = GB_FIELD(std::uint32_t, src, 0xc0) > 1;
        sub_1408f8270(out + 0x1c0, &btn);
        g_label.s = nullptr;
        DisposeNx(&btn.label);
        g_name.s = nullptr;
        DisposeNx(&btn.name);
    }
    {
        btn.name.ptr = btn.name.buf;
        btn.flag_68 = 0;
        btn.flag_69 = 0;
        btn.flag_6a = 0;
        btn.unknown_6b = 0;
        btn.value_6c = 1;
        std::uint8_t* raw = reinterpret_cast<std::uint8_t*>(&btn);
        for (int i = 0x08; i < 0x68; ++i) raw[i] = 0;
        ConstructLit(&btn.name, 0x140ccf4b4, 13);               // "quantity_plus"
        StrGuard g_name{&btn.name};
        btn.label.ptr = btn.label.buf;
        ConstructLit(&btn.label, 0x140ccf4c2, 1);               // "+"
        StrGuard g_label{&btn.label};
        btn.x = k * 528.0 + GB_FIELD(double, out, 0x30);
        btn.y = k207 + GB_FIELD(double, out, 0x38);
        btn.w = k54;
        btn.h = k44;
        btn.value_60 = GB_FIELD(double, src, 0x148);
        std::uint8_t sel = src[0x15f];
        if (sel != 0) sel = GB_FIELD(std::int32_t, src, 0x160) == 3;
        btn.flag_68 = sel;
        btn.flag_6a = GB_FIELD(std::uint32_t, src, 0xc0) < GB_FIELD(std::uint32_t, src, 0xc4);
        sub_1408f8270(out + 0x1c0, &btn);
        g_label.s = nullptr;
        DisposeNx(&btn.label);
        g_name.s = nullptr;
        DisposeNx(&btn.name);
    }
    lg.p = nullptr;
    return out;
}

}  // namespace gt::store

GB_HOOK(0x1408fe580, gt::store::StoreBuyDialogLayout)
