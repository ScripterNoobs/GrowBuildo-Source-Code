// gt-0525 (store part) — custom store popup: viewport size setter, hit test,
// per-frame animation tick and pointer down/move/up handlers.
//
// layout (custom store popup, owner unknown; offsets only):
//   +0x08 u64 last clock, +0x10 u64, +0x18 u64 drag clock,
//   +0x20/+0x28 vector<72-byte entry (std::string at +0)>,
//   +0x38/+0x40 vector<128-byte entry (u64 at +0)>, +0x50 112-byte entries
//   (u8 at +0x68), +0x68/+0x70 vector<u64>, +0x68 double* (anim, 128-byte
//   entry count), +0x80 double* (anim, 72-byte entry count), +0xa8, +0xc8 u64,
//   +0xe8 std::string selected, +0x108/+0x110 double viewport w/h,
//   +0x138 double open progress, +0x140/+0x148 double scroll (cur, target),
//   +0x150 double, +0x158/+0x160 double pointer, +0x168/+0x170 double drag
//   origin, +0x178 double scroll at drag start, +0x180 double last drag y,
//   +0x188 double velocity, +0x190 double, +0x15f u8, +0x160 i32,
//   +0x1a4 u32 open duration, +0x1a8 u8 open, +0x1a9 u8 interactive,
//   +0x1aa u8 pressed, +0x1ab u8 dragging, +0x1ac u8 clock valid,
//   +0x1b0 i32 pressed kind (16-byte hit result), +0x1b8 u64 pressed value.
// Layout buffer filled by sub_1408ed0d0 is 0x120 bytes (stack gap in all
// callers); used offsets: +0 scale, +0x38 u64, +0x60 rect A, +0x80 tab strip
// (x, y, w, h), +0xa0 rect (kind 4), +0xe0 x5, +0xe8 y5, +0xf8 h5,
// +0x100 rect (kind 2).
#include <cstdint>
#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2120(std::uint64_t size);                   // __cxa_allocate_exception
void sub_140af2410(void* e);                               // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* self, const char* msg);           // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                            // ~invalid_argument
void sub_140af1ff0(void* p, std::uint64_t size);           // operator delete(void*, size_t)
double hypot(double x, double y);                          // CRT import thunk 0x1409e1528
double exp(double x);                                      // CRT import thunk 0x1409e14f8
void* sub_1408ed0d0(void* out_layout, void* self);         // popup layout (0x120 bytes)
double sub_1408f2a30(void* self);                          // max scroll
void* sub_1408f3970(void* out_rect, void* self);           // rect {x, y, w, h}
void* sub_1408f28e0(void* out_vec, void* self);            // std::vector<u64> by value
void* sub_1408e9080(void* out_rect, void* self, std::uint64_t i, std::uint64_t v, void* layout);
std::int64_t sub_1408ebf00(void* self, int kind, std::uint64_t value);
bool sub_140089620(const void* a, const void* b);          // std::string operator==
void sub_140ad2440(void* dst, const void* src);            // basic_string::_M_assign
}

namespace gt::store {

namespace {

template <class T>
inline T& At(void* base, std::uint64_t off)
{
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + off);
}

// Releases an allocated exception if its constructor throws (cleanup pad).
struct ExcGuard {
    void* e;
    ~ExcGuard()
    {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowInvalidArgument(const char* msg)
{
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140ac6080(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

struct alignas(16) Layout {
    std::uint8_t b[0x120];
    double d(std::uint64_t off) const { return *reinterpret_cast<const double*>(b + off); }
};

struct Rect {
    double x, y, w, h;
};

// minsd/maxsd semantics (second operand on NaN or equality).
inline double MinSd(double a, double b) { return a < b ? a : b; }
inline double MaxSd(double a, double b) { return a > b ? a : b; }

inline bool Contains(double x0, double y0, double w, double h, double x, double y)
{
    return w > 0.0 && h > 0.0 && x >= x0 && y >= y0 && w + x0 > x && h + y0 > y;
}

inline double ToDouble(std::uint64_t v) { return static_cast<double>(v); }

}  // namespace

// Hit-test result (16 bytes, returned through the hidden pointer).
struct PopupHit {
    std::uint64_t kind;   // written as a qword, or as dword 4/5 with zero padding
    std::uint64_t value;
};

// 0x1408f6e20: hit test of the popup at (x, y).
// kinds: 4 = rect +0xa0, 3 = tab index, 5 = scrollbar, 2 = rect +0x100
// (value = layout +0x38), 1 = item (value = item id), 0 = none.
PopupHit* sub_1408f6e20(PopupHit* out, std::uint8_t* self, double x, double y)
{
    Layout L;
    sub_1408ed0d0(&L, self);
    std::uint8_t* o = reinterpret_cast<std::uint8_t*>(out);
    if (L.d(0xb0) > 0.0 && L.d(0xb8) > 0.0 && x >= L.d(0xa0) && y >= L.d(0xa8)
        && L.d(0xb0) + L.d(0xa0) > x && L.d(0xb8) + L.d(0xa8) > y) {
        At<std::uint64_t>(o, 4) = 0;
        At<std::uint32_t>(o, 0xc) = 0;
        At<std::uint32_t>(o, 0) = 4;
        return out;
    }
    std::uint64_t diff = At<std::uint64_t>(self, 0x28) - At<std::uint64_t>(self, 0x20);
    std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::int64_t>(diff) >> 3) * 0x8e38e38e38e38e39ull;
    if (n != 0) {
        std::uint64_t cnt = 1;
        if (diff > 0x48) cnt = n;
        double colw = L.d(0x90) / static_cast<double>(static_cast<std::int64_t>(cnt));
        double inner = colw - GB_G(const double, 0x140cce940) * L.d(0);   // 7.0
        if (inner > 0.0 && L.d(0x98) > 0.0 && y >= L.d(0x88)) {
            std::uint64_t i = 0;
            do {
                double cx = static_cast<double>(static_cast<std::int64_t>(i)) * colw + L.d(0x80);
                if (x >= cx && cx + inner > x && L.d(0x88) + L.d(0x98) > y) {
                    out->kind = 3;
                    out->value = i;
                    return out;
                }
                ++i;
            } while (i != n);
        }
    }
    if (sub_1408f2a30(self) > 0.0) {
        double s = L.d(0);
        double w5 = GB_G(const double, 0x140cceb90) * s;   // 29.0
        if (w5 > 0.0 && L.d(0xf8) > 0.0) {
            double left = L.d(0xe0) - s * GB_G(const double, 0x140cce7b0);   // 10.0
            if (x >= left && y >= L.d(0xe8) && left + w5 > x && L.d(0xe8) + L.d(0xf8) > y) {
                At<std::uint64_t>(o, 4) = 0;
                At<std::uint32_t>(o, 0xc) = 0;
                At<std::uint32_t>(o, 0) = 5;
                return out;
            }
        }
    }
    if (Contains(L.d(0x60), L.d(0x68), L.d(0x70), L.d(0x78), x, y)) {
        if (Contains(L.d(0x100), L.d(0x108), L.d(0x110), L.d(0x118), x, y)) {
            std::uint64_t v = *reinterpret_cast<const std::uint64_t*>(L.b + 0x38);
            out->kind = 2;
            out->value = v;
            return out;
        }
        struct {
            std::uint64_t* begin;
            std::uint64_t* end;
            std::uint64_t* cap;
        } vec;
        sub_1408f28e0(&vec, self);
        std::uint64_t* items = vec.begin;
        std::uint64_t count = static_cast<std::uint64_t>(
            static_cast<std::int64_t>(reinterpret_cast<std::uint8_t*>(vec.end) - reinterpret_cast<std::uint8_t*>(vec.begin)) >> 3);
        if (vec.end != vec.begin) {
            std::uint64_t i = 0;
            do {
                std::uint64_t id = items[i];
                Rect r;
                sub_1408e9080(&r, self, i, id, &L);
                if (r.w > 0.0 && r.h > 0.0 && x >= r.x && y >= r.y && r.w + r.x > x && r.h + r.y > y) {
                    out->kind = 1;
                    out->value = id;
                    sub_140af1ff0(items, static_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(vec.cap) - reinterpret_cast<std::uint8_t*>(items)));
                    return out;
                }
                ++i;
            } while (i < count);
            sub_140af1ff0(items, static_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(vec.cap) - reinterpret_cast<std::uint8_t*>(items)));
        } else if (items != nullptr) {
            sub_140af1ff0(items, static_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(vec.cap) - reinterpret_cast<std::uint8_t*>(items)));
        }
    }
    out->kind = 0;
    out->value = 0;
    return out;
}

// 0x1408f72a0: per-frame tick: open progress, scroll easing and hover
// highlight animations.
void sub_1408f72a0(std::uint8_t* self, std::uint64_t clock)
{
    double dt;
    double ndt;
    if (self[0x1ac] != 0) {
        std::uint64_t last = At<std::uint64_t>(self, 8);
        if (clock < last) ThrowInvalidArgument(GB_GP(const char, 0x140cce67a));   // "custom store clock decreased"
        dt = ToDouble(clock - last);
        ndt = -dt;
    } else {
        ndt = GB_G(const double, 0x140ccebb0);   // -0.0
        dt = 0.0;
    }
    std::uint8_t open = self[0x1a8];
    At<std::uint64_t>(self, 8) = clock;
    self[0x1ac] = 1;
    double prev = At<double>(self, 0x138);
    if (open == 0) dt = ndt;
    const double one = GB_G(const double, 0x140cce6a8);   // 1.0
    double p = dt / static_cast<double>(At<std::uint32_t>(self, 0x1a4)) + prev;
    p = MinSd(p, one);
    p = MaxSd(p, 0.0);
    At<double>(self, 0x138) = p;

    if (!((self[0x1aa] != 0 && At<std::int32_t>(self, 0x1b0) == 5) || self[0x1ab] != 0)) {
        double e = exp(ndt / GB_G(const double, 0x140cce968));   // 72.0
        double target = At<double>(self, 0x148);
        double cur = At<double>(self, 0x140);
        double v = (target - cur) * (one - e) + cur;
        double dd = __builtin_fabs(target - v);
        At<double>(self, 0x140) = (dd < GB_G(const double, 0x140ccebc0)) ? target : v;   // 0.01
    }

    std::uint64_t kind = 0;
    std::uint64_t val = 0;
    if (self[0x1a9] != 0 && open != 0 && !(one > p)) {
        PopupHit hit;
        sub_1408f6e20(&hit, self, At<double>(self, 0x158), At<double>(self, 0x160));
        kind = hit.kind;
        val = hit.value;
    }
    const std::int32_t k32 = static_cast<std::int32_t>(kind);
    double e2 = exp(ndt / GB_G(const double, 0x140ccebc8));   // 85.0
    const double k = one - e2;

    std::uint64_t d1 = At<std::uint64_t>(self, 0x40) - At<std::uint64_t>(self, 0x38);
    if (d1 != 0) {
        double* a = At<double*>(self, 0x68);
        std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::int64_t>(d1) >> 7);
        if (k32 == 1 && self[0x1ab] == 0) {
            for (std::uint64_t i = 0; i < n; ++i) {
                double t = (i == val) ? one : 0.0;
                a[i] = (t - a[i]) * k + a[i];
            }
        } else {
            for (std::uint64_t i = 0; i < n; ++i) a[i] = (0.0 - a[i]) * k + a[i];
        }
    }
    std::uint64_t d2 = At<std::uint64_t>(self, 0x28) - At<std::uint64_t>(self, 0x20);
    if (d2 != 0) {
        double* a = At<double*>(self, 0x80);
        std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::int64_t>(d2) >> 3) * 0x8e38e38e38e38e39ull;
        if (k32 == 3) {
            for (std::uint64_t i = 0; i < n; ++i) {
                double t = (i == val) ? one : 0.0;
                a[i] = (t - a[i]) * k + a[i];
            }
        } else {
            for (std::uint64_t i = 0; i < n; ++i) a[i] = (0.0 - a[i]) * k + a[i];
        }
    }
    double h = At<double>(self, 0x150);
    double ht = 0.0;
    if (k32 == 2 && self[0x1ab] == 0) ht = one;
    At<double>(self, 0x150) = (ht - h) * k + h;

    double m = sub_1408f2a30(self);
    double s0 = At<double>(self, 0x140);
    double s1 = At<double>(self, 0x148);
    s0 = MaxSd(MinSd(s0, m), 0.0);
    s1 = MaxSd(MinSd(s1, m), 0.0);
    At<double>(self, 0x140) = s0;
    At<double>(self, 0x148) = s1;
}

// 0x1408f79a0: pointer move.
void sub_1408f79a0(std::uint8_t* self, double x, double y, std::uint64_t clock)
{
    sub_1408f72a0(self, clock);
    const double dmax = GB_G(const double, 0x140cce8f0);   // DBL_MAX
    if (!(__builtin_fabs(x) <= dmax) || !(__builtin_fabs(y) <= dmax)) return;
    At<double>(self, 0x158) = x;
    At<double>(self, 0x160) = y;
    if (self[0x1aa] == 0) return;
    Layout L;
    sub_1408ed0d0(&L, self);
    std::uint32_t kind = At<std::uint32_t>(self, 0x1b0);
    if (kind == 5) {
        Rect r;
        sub_1408f3970(&r, self);
        double diff = L.d(0xf8) - r.h;
        double v = 0.0;
        if (diff > 0.0) {
            double f = ((y - At<double>(self, 0x190)) - L.d(0xe8)) / diff;
            f = MinSd(f, GB_G(const double, 0x140cce6a8));   // 1.0
            f = MaxSd(f, 0.0);
            v = sub_1408f2a30(self) * f;
        }
        self[0x1ab] = 1;
        At<double>(self, 0x140) = v;
        At<double>(self, 0x148) = v;
        return;
    }
    if (kind > 2) return;
    double dist = hypot(x - At<double>(self, 0x168), y - At<double>(self, 0x170));
    double s = L.d(0);
    if (dist > GB_G(const double, 0x140cce940) * s) {   // 7.0
        self[0x1ab] = 1;
    } else if (self[0x1ab] == 0) {
        return;
    }
    double m = sub_1408f2a30(self);
    double t = At<double>(self, 0x178) - (y - At<double>(self, 0x170));
    t = MinSd(t, m);
    t = MaxSd(t, 0.0);
    At<double>(self, 0x140) = t;
    At<double>(self, 0x148) = t;
    double dtt = ToDouble(clock - At<std::uint64_t>(self, 0x18));
    double dy = At<double>(self, 0x180) - y;
    if (__builtin_fabs(dy) > GB_G(const double, 0x140cceb80)) {   // 0.001
        if (dtt > 0.0) {
            double v = dy / dtt;
            double lim = s * GB_G(const double, 0x140cce930);   // 4.0
            double nlim = -lim;
            v = MinSd(v, lim);
            v = MaxSd(v, nlim);
            At<double>(self, 0x188) = v;
        }
        At<std::uint64_t>(self, 0x18) = clock;
        At<double>(self, 0x180) = y;
    } else if (dtt > GB_G(const double, 0x140cce870)) {   // 100.0
        At<std::uint64_t>(self, 0x188) = 0;
    }
}

// 0x1408f7c40: pointer up (click dispatch / fling).
void sub_1408f7c40(std::uint8_t* self, double x, double y, std::uint64_t clock)
{
    sub_1408f79a0(self, x, y, clock);
    if (self[0x1aa] == 0) return;
    const double dmax = GB_G(const double, 0x140cce8f0);   // DBL_MAX
    if (!(__builtin_fabs(x) <= dmax) || !(__builtin_fabs(y) <= dmax)) {
        At<std::uint64_t>(self, 0x1b0) = 0;
        At<std::uint64_t>(self, 0x1b8) = 0;
        At<std::uint16_t>(self, 0x1aa) = 0;
        At<std::uint64_t>(self, 0x188) = 0;
        return;
    }
    const double one = GB_G(const double, 0x140cce6a8);   // 1.0
    std::uint32_t kind = At<std::uint32_t>(self, 0x1b0);
    std::uint64_t val = At<std::uint64_t>(self, 0x1b8);
    std::uint64_t hk = 0;
    std::uint64_t hv = 0;
    if (self[0x1a9] != 0 && self[0x1a8] != 0 && !(one > At<double>(self, 0x138))) {
        PopupHit hit;
        sub_1408f6e20(&hit, self, x, y);
        hk = hit.kind;
        hv = hit.value;
    }
    if (self[0x1ab] != 0) {
        if (kind == 5) {
            At<std::uint64_t>(self, 0x1b0) = 0;
            At<std::uint64_t>(self, 0x1b8) = 0;
            At<std::uint16_t>(self, 0x1aa) = 0;
            At<std::uint64_t>(self, 0x188) = 0;
            return;
        }
        double m = sub_1408f2a30(self);
        At<std::uint16_t>(self, 0x1aa) = 0;
        double v = GB_G(const double, 0x140cce918) * At<double>(self, 0x188);   // 180.0
        At<std::uint64_t>(self, 0x1b0) = 0;
        At<std::uint64_t>(self, 0x1b8) = 0;
        v = v + At<double>(self, 0x140);
        v = MinSd(v, m);
        At<double>(self, 0x188) = 0.0;
        v = MaxSd(v, 0.0);
        At<double>(self, 0x148) = v;
        return;
    }
    At<std::uint64_t>(self, 0x1b0) = 0;
    At<std::uint64_t>(self, 0x1b8) = 0;
    At<std::uint16_t>(self, 0x1aa) = 0;
    At<std::uint64_t>(self, 0x188) = 0;
    if (self[0x1a9] == 0) return;
    if (self[0x1a8] == 0) return;
    if (!(At<double>(self, 0x138) >= one)) return;
    if (kind != static_cast<std::uint32_t>(hk)) return;
    if (val != hv) return;
    switch (kind) {
    case 1:
        if (At<std::uint64_t>(self, 0xc8) != At<std::uint64_t>(self, 0xa8)) return;
        sub_1408ebf00(self, 0, *reinterpret_cast<std::uint64_t*>(At<std::uint8_t*>(self, 0x38) + (val << 7)));
        return;
    case 2:
        if (*(At<std::uint8_t*>(self, 0x50) + hv * 0x70 + 0x68) == 0) return;
        if (At<std::uint64_t>(self, 0xc8) != At<std::uint64_t>(self, 0xa8)) return;
        sub_1408ebf00(self, 2, hv);
        return;
    case 3: {
        std::uint8_t* base = At<std::uint8_t*>(self, 0x20);
        std::uint64_t n = static_cast<std::uint64_t>(
            static_cast<std::int64_t>(At<std::uint8_t*>(self, 0x28) - base) >> 3) * 0x8e38e38e38e38e39ull;
        if (hv >= n) return;
        std::uint8_t* elem = base + hv * 0x48;
        if (sub_140089620(self + 0xe8, elem)) return;
        sub_140ad2440(self + 0xe8, elem);
        std::uint64_t* end = At<std::uint64_t*>(self, 0x70);
        std::uint64_t* p = At<std::uint64_t*>(self, 0x68);
        At<std::uint64_t>(self, 0x140) = 0;
        At<std::uint64_t>(self, 0x148) = 0;
        At<std::uint64_t>(self, 0x10) = clock;
        for (; p != end; ++p) *p = 0;
        At<std::uint64_t>(self, 0x150) = 0;
        return;
    }
    case 4:
        if (At<std::uint64_t>(self, 0xc8) != At<std::uint64_t>(self, 0xa8)) return;
        sub_1408ebf00(self, 1, 0);
        return;
    default:
        return;
    }
}

// 0x1408f7f60: pointer down; returns 1 / the open byte when the press is
// captured, 0 otherwise.
std::uint32_t sub_1408f7f60(std::uint8_t* self, double x, double y, std::uint64_t clock)
{
    std::uint64_t kind = 0;
    std::uint64_t val = 0;
    std::uint8_t open = 0;
    bool hit_path = false;
    if (self[0x1a9] != 0) {
        open = self[0x1a8];
        if (open != 0 && !(GB_G(const double, 0x140cce6a8) > At<double>(self, 0x138))) hit_path = true;
    }
    Layout L;
    if (hit_path) {
        PopupHit hit;
        sub_1408f6e20(&hit, self, x, y);
        kind = hit.kind;
        val = hit.value;
        sub_1408ed0d0(&L, self);
        if (static_cast<std::uint32_t>(kind) != 0) {
            double s0 = At<double>(self, 0x140);
            self[0x1aa] = 1;
            At<std::uint64_t>(self, 0x1b0) = kind;
            At<std::uint64_t>(self, 0x1b8) = val;
            At<std::uint64_t>(self, 0x18) = clock;
            At<std::uint64_t>(self, 0x188) = 0;
            At<double>(self, 0x180) = y;
            At<double>(self, 0x168) = x;
            At<double>(self, 0x170) = y;
            At<double>(self, 0x178) = s0;
            At<double>(self, 0x148) = s0;
            if (static_cast<std::uint32_t>(kind) != 5) return open;
            Rect r;
            sub_1408f3970(&r, self);
            double off;
            if (r.w > 0.0 && r.h > 0.0 && x >= r.x && y >= r.y && r.w + r.x > x && r.y + r.h > y)
                off = y - r.y;
            else
                off = r.h * GB_G(const double, 0x140cce6b0);   // 0.5
            At<double>(self, 0x190) = off;
            sub_1408f79a0(self, x, y, clock);
            return open;
        }
    } else {
        sub_1408ed0d0(&L, self);
    }
    if (!(L.d(0x70) > 0.0) || !(L.d(0x78) > 0.0) || !(x >= L.d(0x60)) || !(y >= L.d(0x68))
        || !(L.d(0x70) + L.d(0x60) > x) || !(L.d(0x78) + L.d(0x68) > y))
        return 0;
    double s0 = At<double>(self, 0x140);
    At<std::uint64_t>(self, 0x18) = clock;
    self[0x1aa] = 1;
    At<std::uint64_t>(self, 0x1b0) = kind;
    At<std::uint64_t>(self, 0x1b8) = val;
    At<std::uint64_t>(self, 0x188) = 0;
    At<double>(self, 0x180) = y;
    At<double>(self, 0x168) = x;
    At<double>(self, 0x170) = y;
    At<double>(self, 0x178) = s0;
    At<double>(self, 0x148) = s0;
    return 1;
}

// 0x1408f8fd0: validate (finite, > 0, <= 65536) and store the viewport size;
// a change resets +0x15f and +0x160.
void sub_1408f8fd0(std::uint8_t* self, double w, double h)
{
    const double dmax = GB_G(const double, 0x140ccf8c0);    // DBL_MAX
    const double limit = GB_G(const double, 0x140ccf8c8);   // 65536.0
    if (!(__builtin_fabs(w) <= dmax) || !(__builtin_fabs(h) <= dmax) || w <= 0.0 || h <= 0.0
        || w > limit || h > limit)
        ThrowInvalidArgument(GB_GP(const char, 0x140ccec18));   // "custom store popup viewport invalid"
    double* size = reinterpret_cast<double*>(self + 0x108);
    if (w != size[0] || h != size[1]) {
        self[0x15f] = 0;
        *reinterpret_cast<std::int32_t*>(self + 0x160) = -1;
        size[0] = w;
        size[1] = h;
    }
}

}  // namespace gt::store

GB_HOOK(0x1408f6e20, gt::store::sub_1408f6e20)
GB_HOOK(0x1408f72a0, gt::store::sub_1408f72a0)
GB_HOOK(0x1408f79a0, gt::store::sub_1408f79a0)
GB_HOOK(0x1408f7c40, gt::store::sub_1408f7c40)
GB_HOOK(0x1408f7f60, gt::store::sub_1408f7f60)
GB_HOOK(0x1408f8fd0, gt::store::sub_1408f8fd0)
