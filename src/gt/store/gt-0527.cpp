// gt-0527 (batch index 526) — custom store popup: hit-test, clock-driven
// open/close animation and click confirmation (0x1408ff920..0x1409000d7).
//
// layout: popup state object (owner unknown, accessed by offset only)
//   +0x0c0 int32   accumulated counter (added the entry's +0x6c value)
//   +0x0e8 std::string  pending action name (size at +0x0f0)
//   +0x118 double  open fraction 0..1
//   +0x120 double  pointer x, +0x128 double pointer y
//   +0x130 double[4] per-entry highlight weights
//   +0x150 uint64  last clock, +0x158 bool clock valid
//   +0x159 bool visible, +0x15a bool opening, +0x15c/+0x15d bools,
//   +0x15e bool pointer valid, +0x15f bool pressed, +0x160 int32 pressed index
//
// The layout record built by 0x1408fe580 (0x1d8+ bytes on the caller's stack):
//   +0x0b0 sub-record destroyed by 0x140003fa0 (strings at +0xb0,+0xd0,+0xf0,+0x110,+0x148)
//   +0x180, +0x1a0 std::string
//   +0x1c0 std::vector<Entry> (begin, end, cap), Entry stride 0x70:
//          +0x00 std::string, +0x20 std::string, +0x40 double x, +0x48 y, +0x50 w, +0x58 h,
//          +0x6a bool enabled, +0x6c int32 value
//   full destructor: 0x140b6c7f0
#include <cstdint>
#include <cstring>
#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_1408fe580(void* out, void* popup);                         // build popup layout record
void sub_140b6c7f0(void* rec);                                      // layout record destructor
void sub_140003fa0(void* sub);                                      // layout sub-record destructor
void sub_140af1ff0(void* p, std::uint64_t size);                    // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                            // __cxa_allocate_exception
void sub_140af2410(void* ex);                                       // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void (*dtor)(void*));  // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                    // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                     // its destructor
double sub_1409e14f8(double x) __asm__("exp");                    // exp (CRT import thunk 0x1409e14f8)
void sub_140ad2440(void* dst, const void* src);                     // std::string::_M_assign
bool sub_140076850(const void* str, const char* s);                 // std::string == const char*
std::int32_t sub_1408ff920(void* popup, double x, double y);        // hit-test (this file)
void sub_1408ffbe0(void* popup, std::uint64_t clock);               // animation tick (this file)
}

namespace gt::store {

namespace {

template <class T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

struct alignas(16) LayoutRecord {
    std::uint8_t bytes[0x1e0];
};

struct ExFree {
    void* p;
    ~ExFree() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// Inline std::string destructor: free heap buffer when not using the SSO buffer.
inline void FreeStr(void* s) {
    char* p = F<char*>(s, 0);
    char* sso = static_cast<char*>(s) + 0x10;
    if (p != sso) sub_140af1ff0(p, F<std::uint64_t>(s, 0x10) + 1);
}

// Destroys every entry of the record's vector and frees its storage.
inline void DestroyEntries(void* rec) {
    char* b = F<char*>(rec, 0x1c0);
    char* e = F<char*>(rec, 0x1c8);
    if (b != e) {
        for (char* it = b; it != e; it += 0x70) {
            FreeStr(it + 0x20);
            FreeStr(it);
        }
        b = F<char*>(rec, 0x1c0);
    }
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(F<char*>(rec, 0x1d0) - b));
}

inline std::uint64_t EntryCount(void* rec) {
    char* b = F<char*>(rec, 0x1c0);
    char* e = F<char*>(rec, 0x1c8);
    return static_cast<std::uint64_t>(((e - b) >> 4) * static_cast<std::int64_t>(0x6db6db6db6db6db7));
}

struct RecordGuard {
    void* rec;
    ~RecordGuard() {
        if (rec != nullptr) sub_140b6c7f0(rec);
    }
};

}  // namespace

// Returns the index of the enabled layout entry containing (x, y), or -1.
std::int32_t PopupHitTest(void* self, double x, double y) {
    if (F<std::uint8_t>(self, 0x159) == 0 || F<std::uint8_t>(self, 0x15a) == 0 ||
        F<std::uint8_t>(self, 0x15e) == 0 || 1.0 > F<double>(self, 0x118))
        return -1;

    LayoutRecord rec;
    sub_1408fe580(&rec, self);
    std::int32_t found = -1;
    char* b = F<char*>(&rec, 0x1c0);
    char* e = F<char*>(&rec, 0x1c8);
    if (e != b) {
        std::uint64_t n = EntryCount(&rec);
        const char* p = b + 0x40;
        for (std::uint64_t i = 0;; ++i, p += 0x70) {
            if (i >= n) break;
            if (p[0x2a] == 0) continue;
            double w = *reinterpret_cast<const double*>(p + 0x10);
            if (!(w > 0.0)) continue;
            double h = *reinterpret_cast<const double*>(p + 0x18);
            if (!(h > 0.0)) continue;
            double ex = *reinterpret_cast<const double*>(p + 0x00);
            if (!(x >= ex)) continue;
            double ey = *reinterpret_cast<const double*>(p + 0x08);
            if (!(y >= ey)) continue;
            if (!(w + ex > x)) continue;
            if (!(h + ey > y)) continue;
            found = static_cast<std::int32_t>(i);
            break;
        }
    }
    DestroyEntries(&rec);
    char* r = reinterpret_cast<char*>(&rec);
    FreeStr(r + 0x1a0);
    FreeStr(r + 0x180);
    FreeStr(r + 0x148);
    FreeStr(r + 0x110);
    FreeStr(r + 0xf0);
    FreeStr(r + 0xd0);
    FreeStr(r + 0xb0);
    return found;
}

// Advances the popup animation to `clock`.
void PopupTick(void* self, std::uint64_t clock) {
    double dt;
    double neg;
    if (F<std::uint8_t>(self, 0x158) != 0) {
        std::uint64_t prev = F<std::uint64_t>(self, 0x150);
        if (clock < prev) {
            void* ex = sub_140af2120(16);
            ExFree g{ex};
            sub_140ac6080(ex, "custom store popup clock decreased");
            g.p = nullptr;
            sub_140af2760(ex, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
        }
        dt = static_cast<double>(clock - prev);
        neg = -dt;
    } else {
        neg = -0.0;
        dt = 0.0;
    }
    F<std::uint64_t>(self, 0x150) = clock;
    F<std::uint8_t>(self, 0x158) = 1;
    if (F<std::uint8_t>(self, 0x159) != 0) {
        double cur = F<double>(self, 0x118);
        if (F<std::uint8_t>(self, 0x15a) != 0) {
            double t = dt / 260.0 + cur;
            t = t < 1.0 ? t : 1.0;
            t = t > 0.0 ? t : 0.0;
            F<double>(self, 0x118) = t;
        } else {
            double t = neg / 140.0 + cur;
            t = t < 1.0 ? t : 1.0;
            t = t > 0.0 ? t : 0.0;
            F<double>(self, 0x118) = t;
            if (!(0.0 < t)) F<std::uint8_t>(self, 0x159) = 0;
        }
    }
    std::int32_t idx = sub_1408ff920(self, F<double>(self, 0x120), F<double>(self, 0x128));
    double k = 1.0 - sub_1409e14f8(neg / 75.0);
    double* wv = &F<double>(self, 0x130);
    double t0 = idx == 0 ? 1.0 : 0.0;
    double t1 = idx == 1 ? 1.0 : 0.0;
    double t2 = idx == 2 ? 1.0 : 0.0;
    double t3 = idx == 3 ? 1.0 : 0.0;
    double c0 = wv[0], c1 = wv[1], c2 = wv[2], c3 = wv[3];
    wv[0] = (t0 - c0) * k + c0;
    wv[1] = (t1 - c1) * k + c1;
    wv[2] = (t2 - c2) * k + c2;
    wv[3] = (t3 - c3) * k + c3;
}

// Pointer update: tick, store pointer, resolve a pending press.
void PopupPointer(void* self, double x, double y, std::uint64_t clock) {
    sub_1408ffbe0(self, clock);
    if (F<std::uint8_t>(self, 0x15e) != 0) {
        F<double>(self, 0x120) = x;
        F<double>(self, 0x128) = y;
    }
    if (F<std::uint8_t>(self, 0x15f) == 0) {
        F<std::int32_t>(self, 0x160) = -1;
        return;
    }
    std::int32_t pressed = F<std::int32_t>(self, 0x160);
    if (pressed < 0 || pressed != sub_1408ff920(self, x, y)) {
        F<std::uint8_t>(self, 0x15f) = 0;
        F<std::int32_t>(self, 0x160) = -1;
        return;
    }
    F<std::uint8_t>(self, 0x15f) = 0;
    F<std::int32_t>(self, 0x160) = -1;
    if (F<std::uint64_t>(self, 0xf0) != 0) return;

    LayoutRecord rec;
    sub_1408fe580(&rec, self);
    {
        RecordGuard guard{&rec};
        std::uint64_t i = static_cast<std::uint32_t>(pressed);
        if (i < EntryCount(&rec)) {
            char* ent = F<char*>(&rec, 0x1c0) + i * 0x70;
            std::int32_t v = *reinterpret_cast<std::int32_t*>(ent + 0x6c);
            if (v == 0) {
                sub_140ad2440(static_cast<char*>(self) + 0xe8, ent);
                bool ok = sub_140076850(static_cast<char*>(self) + 0xe8, "OnStoreBuyConfirm");
                if (!ok) F<std::uint8_t>(self, 0x15c) = 0;
                F<std::uint8_t>(self, 0x15d) = ok;
                sub_1408ffbe0(self, clock);
                F<std::uint8_t>(self, 0x15a) = 0;
                F<std::uint8_t>(self, 0x15f) = 0;
                F<std::int32_t>(self, 0x160) = -1;
            } else {
                F<std::int32_t>(self, 0xc0) += v;
            }
        }
        guard.rec = nullptr;
    }
    DestroyEntries(&rec);
    char* r = reinterpret_cast<char*>(&rec);
    FreeStr(r + 0x1a0);
    FreeStr(r + 0x180);
    sub_140003fa0(r + 0xb0);
}

}  // namespace gt::store

GB_HOOK(0x1408ff920, gt::store::PopupHitTest)
GB_HOOK(0x1408ffbe0, gt::store::PopupTick)
GB_HOOK(0x1408ffe20, gt::store::PopupPointer)
