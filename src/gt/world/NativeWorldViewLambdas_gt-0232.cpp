// Batch gt-0232 (index 231): NativeWorldView::DrawWorldOriginalOrder lambdas,
// their std::function managers, the key-binding capture lambdas of the
// options/controls menu, the boost::function manager/invoker of
// `anonymous namespace'::OnClick(Entity*, std::function<void()>)'s lambda and
// two item-record readers.  Range 0x14032cfb0..0x14032f548
// (text/chunks/14032a580.asm), re-checked against out/cache/text.dis.
//
// std::function managers: op 0 type_info, 1 functor ptr, 2 clone, 3 destroy;
// they always return 0.  The type_info addresses are the original ones.
#include <cstddef>
#include <cstdint>

#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime / CRT
void* sub_140af2030(std::uint64_t size);                      // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);              // operator delete(void*, size_t)
[[noreturn]] void sub_140b99cb0();                             // std::__throw_bad_function_call
bool sub_140a847f0(const void* ti, const void* other);        // std::type_info::operator==
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                    std::uint64_t len2);                       // std::string::_M_replace
void* gb231_memcpy(void* d, const void* s, std::size_t n) __asm__("memcpy");
void* gb231_memmove(void* d, const void* s, std::size_t n) __asm__("memmove");

// original code
void sub_140328170(void* menu);                                 // refresh of the key-binding menu
void sub_140329060(void* menu, void* vec);                      // apply binding list (vector<8-byte>)
void sub_140322ea0(void* lists, int index, void* captured);     // store captured binding
std::uint64_t sub_1405e09b0(void* tex, float x, float y, int col, int row, void* scale,
                            std::uint32_t color, float depth, void* offset, int flag,
                            int flag2, std::uint64_t ctx, void* extra);
void sub_1405e3160();
void sub_1405c4ed0(std::uint32_t color, float x, float y, float w, float h, float scale);
std::uint64_t sub_1407a65a0(void* camera, std::uint64_t packed_xy);  // world -> screen (2 floats)
void* sub_140793310(void* items, int id);
void* sub_1402c4840(void* items, int id, int flag);
std::uint8_t sub_14073eb40(void* item, std::uint64_t field);
std::uint32_t sub_14073eba0(void* item, std::uint64_t field);
std::uint16_t sub_14073ead0(void* item, std::uint64_t field);
void sub_14085a7f0(void* out, void* items);
void sub_140191790(void* obj);
void sub_140191640(void* dst, void* src);
std::uint32_t sub_1407556e0(void* world, int x, int y, int id, int z, std::uint32_t v,
                            std::uint32_t bit, void* out);
std::uint8_t sub_140856280(void* ctx, void* cell, int a, int b, int c, std::uint32_t lo,
                           std::uint32_t hi, std::uint32_t* out);
void sub_1400067c0(void* tile);                                 // tile destructor
void sub_1401dcfa0(void* dst, const void* src);                 // tile copy constructor
std::uint32_t sub_14001f640();
float sub_14082a070(void* tile, void* fn);
void sub_140338d10();
void sub_14032c8d0();
}

namespace gt::world {

namespace {
template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

using Manager = std::uint64_t (*)(void* dst, void* src, int op);
struct Fn {
    std::uint64_t store[2];
    Manager mgr;
    void* inv;
};
static_assert(sizeof(Fn) == 0x20);

struct FnGuard {
    Fn* f;
    ~FnGuard() {
        if (f->mgr != nullptr) f->mgr(f, f, 3);
    }
};

struct Vec2f {
    float x, y;
};

inline std::uint64_t Pack(float x, float y) {
    Vec2f v{x, y};
    std::uint64_t r;
    __builtin_memcpy(&r, &v, 8);
    return r;
}
inline float Lo(std::uint64_t v) {
    float f;
    std::uint32_t u = static_cast<std::uint32_t>(v);
    __builtin_memcpy(&f, &u, 4);
    return f;
}
inline float Hi(std::uint64_t v) {
    float f;
    std::uint32_t u = static_cast<std::uint32_t>(v >> 32);
    __builtin_memcpy(&f, &u, 4);
    return f;
}

// cvtss2si-free truncation (cvttss2si, 0x80000000 on overflow/NaN)
inline std::int32_t Cvtt(float v) { return _mm_cvtt_ss2si(_mm_set_ss(v)); }

// Manager for a functor stored locally (8 / 1 / 16 byte copy on clone).
template <int kCopy>
inline std::uint64_t LocalManager(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        if constexpr (kCopy == 1) {
            *reinterpret_cast<std::uint8_t*>(dest) = *reinterpret_cast<std::uint8_t*>(src);
        } else {
            __builtin_memcpy(dest, src, kCopy);
        }
    }
    return 0;
}

// Manager for a heap-stored functor of N bytes.
template <std::uint64_t N>
inline std::uint64_t HeapManager(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        void* from = *src;
        void* p = sub_140af2030(N);
        __builtin_memcpy(p, from, N);
        *dest = p;
    } else if (op == 3) {
        void* p = *dest;
        if (p != nullptr) sub_140af1ff0(p, N);
    }
    return 0;
}

inline std::uint32_t Bswap(std::uint32_t v) { return __builtin_bswap32(v); }
inline std::uint32_t Rol8(std::uint32_t v) { return (v << 8) | (v >> 24); }

// Clamp a float to the int range and truncate (the original's float round-trip).
inline float ClampTrunc(float v) {
    if (__builtin_isnan(v)) return 0.0f;
    if (v >= 2147483648.0f) return 2147483648.0f;
    if (-2147483648.0f >= v) return -2147483648.0f;
    return static_cast<float>(static_cast<std::int32_t>(v));
}

// std::map<int, T*> lookup at owner+0x1b18 (header) / +0x1b20 (root).
inline char* MapFind(char* owner, std::int32_t key) {
    char* node = F<char*>(owner, 0x1b20);
    if (node == nullptr) return nullptr;
    char* header = owner + 0x1b18;
    char* best = header;
    do {
        if (F<std::int32_t>(node, 0x20) < key) {
            node = F<char*>(node, 0x18);
        } else {
            best = node;
            node = F<char*>(node, 0x10);
        }
    } while (node != nullptr);
    if (header == best) return nullptr;
    if (key < F<std::int32_t>(best, 0x20)) return nullptr;
    return best;
}

// The 8-byte-element vector copy used by the binding lambdas.
struct LocalVec {
    char* b = nullptr;
    char* e = nullptr;
    char* c = nullptr;
    ~LocalVec() {
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(c - b));
    }
};
static_assert(sizeof(LocalVec) == 24);

// Clears the capture state: optional vector (+0x4b8 flag, +0x4c0 data) and
// the status string (+0x4d8 data, +0x4e0 length).
inline void ResetCaptureBuffer(char* m) {
    if (F<std::uint8_t>(m, 0x4b8) != 0) {
        char* p = F<char*>(m, 0x4c0);
        if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(F<char*>(m, 0x4d0) - p));
        F<std::uint8_t>(m, 0x4b8) = 0;
    }
}
}  // namespace

// 0x14032cfb0: world -> grid transform with clamped truncation; returns out_y.
float* sub_14032cfb0(void** self, const float* x, const float* y, float* out_x, float* out_y) {
    const float* t = static_cast<const float*>(*self);
    float vx = ((*x - t[0]) + t[4]) * t[2];
    float vy = ((*y - t[1]) + t[5]) * t[3];
    float rx = ClampTrunc(vx);
    float ry = ClampTrunc(vy);
    *out_x = rx;
    *out_y = ry;
    return out_y;
}

// Local-functor managers of DrawWorldOriginalOrder lambdas.
std::uint64_t sub_14032d090(void** d, void** s, std::int32_t op) {
    return LocalManager<8>(d, s, op, GB_G(void*, 0x140d07180));
}
std::uint64_t sub_14032d0d0(void** d, void** s, std::int32_t op) {  // lambda()#3
    return LocalManager<8>(d, s, op, GB_GP(void, 0x140c27328));
}

// 0x14032d110: rect {x, y, x + w, y + h} from a float block (+0,+4,+0x18,+0x1c).
float* sub_14032d110(float* out, float** src) {
    const float* p = *src;
    float x = p[0];
    float y = p[1];
    float r = p[6] + x;
    float b = p[7] + y;
    out[0] = x;
    out[1] = y;
    out[2] = r;
    out[3] = b;
    return out;
}

std::uint64_t sub_14032d140(void** d, void** s, std::int32_t op) {  // lambda()#6
    return LocalManager<8>(d, s, op, GB_GP(void, 0x140c27318));
}

// 0x14032d180: (v + 1) * 0.5
float sub_14032d180(void* /*self*/, const float* v) { return (1.0f + *v) * 0.5f; }

std::uint64_t sub_14032d1a0(void** d, void** s, std::int32_t op) {  // lambda()#8
    return LocalManager<8>(d, s, op, GB_GP(void, 0x140c272a8));
}
std::uint64_t sub_14032d1e0(void** d, void** s, std::int32_t op) {  // lambda()#9
    return LocalManager<8>(d, s, op, GB_GP(void, 0x140c27298));
}
std::uint64_t sub_14032d220(void** d, void** s, std::int32_t op) {  // lambda()#10
    return LocalManager<1>(d, s, op, GB_GP(void, 0x140c27288));
}

// 0x14032d260: map lookup by the view's world id; byte +0x208 of the entry's
// object at +0x12b8, or 0.
std::uint32_t sub_14032d260(void** self) {
    char* owner = static_cast<char*>(self[0]);
    if (F<char*>(owner, 0x1b20) == nullptr) return 0;
    std::int32_t key = F<std::int32_t>(self[1], 0x188);
    char* n = MapFind(owner, key);
    if (n == nullptr) return 0;
    char* o = F<char*>(F<char*>(n, 0x28), 0x12b8);
    if (o == nullptr) return 0;
    return F<std::uint8_t>(o, 0x208);
}

std::uint64_t sub_14032d2f0(void** d, void** s, std::int32_t op) {  // lambda()#11
    return LocalManager<16>(d, s, op, GB_GP(void, 0x140c27278));
}
std::uint64_t sub_14032d330(void** d, void** s, std::int32_t op) {  // lambda()#12
    return LocalManager<8>(d, s, op, GB_GP(void, 0x140c27258));
}
std::uint64_t sub_14032d370(void** d, void** s, std::int32_t op) {  // lambda(unsigned short)#2
    return LocalManager<8>(d, s, op, GB_GP(void, 0x140c27248));
}

// 0x14032d3b0: tile (x, y) bytes at +0xc -> pixel centre; returns the y byte.
std::uint64_t sub_14032d3b0(void* /*self*/, const char* tile, float* px, float* py) {
    std::uint16_t w = F<std::uint16_t>(tile, 0xc);
    std::uint32_t tx = w & 0xff;
    std::uint32_t ty = w >> 8;
    *px = static_cast<float>(static_cast<std::int32_t>(tx)) * 32.0f + 16.0f;
    *py = static_cast<float>(static_cast<std::int32_t>(ty)) * 32.0f + 16.0f;
    return ty;
}

// 0x14032d400: entry kind (+0x1c) == 4 predicate.
std::uint32_t sub_14032d400(void*** self, const std::uint64_t* index) {
    char** arr = *reinterpret_cast<char***>(*self);
    char* v = arr[*index];
    std::uint8_t k = F<std::uint8_t>(v, 0x1c);
    std::uint8_t dl = static_cast<std::uint8_t>((k != 0 ? 1 : 0) | F<std::uint8_t>(v, 0xa0));
    std::uint32_t eax = (k == 4) ? 1u : 0u;
    return eax & dl;
}

std::uint64_t sub_14032d430(void** d, void** s, std::int32_t op) {  // lambda(int,float x5,int)#1
    return LocalManager<8>(d, s, op, GB_GP(void, 0x140c27218));
}

// 0x14032d470
void* sub_14032d470(void*** self) { return F<void*>(**self, 8); }

std::uint64_t sub_14032d480(void** d, void** s, std::int32_t op) {
    return LocalManager<8>(d, s, op, GB_GP(void, 0x140c27208));
}
std::uint64_t sub_14032d4c0(void** d, void** s, std::int32_t op) {
    return LocalManager<16>(d, s, op, GB_GP(void, 0x140c271f8));
}

// 0x14032d500: empty lambda body.
void sub_14032d500() {}

// 0x14032d510: map lookup (as 0x14032d260), then compares the 1-based index
// of the selected 264-byte record with +0x13b4 / +0x13b8 of the entry object.
// The original returns `eax | edx` after two setz into partially live
// registers; the upper bits are reproduced.
std::uint32_t sub_14032d510(void*** self, const std::uint64_t* index) {
    void** cl = *self;
    char* owner = static_cast<char*>(cl[0]);
    if (F<char*>(owner, 0x1b20) == nullptr) return 0;
    std::int32_t key = F<std::int32_t>(cl[1], 0x188);
    char* n = MapFind(owner, key);
    if (n == nullptr) return 0;
    char* o = F<char*>(F<char*>(n, 0x28), 0x12b8);
    if (o == nullptr) return 0;
    char** arr = *static_cast<char***>(cl[2]);
    std::uint64_t rdx = reinterpret_cast<std::uint64_t>(cl[3]);
    std::int64_t diff = arr[*index] - F<char*>(cl[3], 0x68);
    std::uint32_t v = static_cast<std::uint32_t>(diff >> 3) * 0xbdef7bdfu + 1u;
    if (v == 0) return 0;
    std::uint32_t edx = (static_cast<std::uint32_t>(rdx) & 0xffffff00u) |
                        (F<std::uint32_t>(o, 0x13b8) == v ? 1u : 0u);
    std::uint32_t eax = (v & 0xffffff00u) | (F<std::uint32_t>(o, 0x13b4) == v ? 1u : 0u);
    return eax | edx;
}

// ---- key-binding capture lambdas (menu object: lists of 24-byte vectors at
//      +0x330, selected list +0x498, capture flags +0x4a0..+0x4b8, status
//      string at +0x4d8) ----

// 0x14032d5f0: select list (captured int) and reset the capture state.
void sub_14032d5f0(void** self) {
    char* m = static_cast<char*>(self[0]);
    std::int32_t idx = F<std::int32_t>(self, 8);
    F<std::uint8_t>(m, 0x4a0) = 0;
    F<std::int32_t>(m, 0x498) = idx;
    F<std::uint8_t>(m, 0x4b0) = 0;
    ResetCaptureBuffer(m);
    *F<char*>(m, 0x4d8) = 0;
    void* again = self[0];
    F<std::uint64_t>(m, 0x4e0) = 0;
    sub_140328170(again);
}

// 0x14032d680: start capturing for slot n (when n <= list size).
void sub_14032d680(void** self) {
    char* m = static_cast<char*>(self[0]);
    std::uint64_t n = reinterpret_cast<std::uint64_t>(self[1]);
    std::int64_t i = F<std::int32_t>(m, 0x498);
    std::uint64_t size = static_cast<std::uint64_t>(
        (F<char*>(m, i * 24 + 0x338) - F<char*>(m, i * 24 + 0x330)) >> 3);
    if (size < n) return;
    F<std::uint64_t>(m, 0x4a8) = n;
    F<std::uint8_t>(m, 0x4a0) = 1;
    F<std::uint8_t>(m, 0x4b0) = 0;
    ResetCaptureBuffer(m);
    sub_140acf670(m + 0x4d8, 0, F<std::uint64_t>(m, 0x4e0),
                  GB_GP(const char, 0x140c24bc0) /* "Press a key. Esc cancels capture." */, 0x21);
    sub_140328170(m);
}

// 0x14032d730: apply an empty binding list.
void sub_14032d730(void** self) {
    LocalVec v;
    sub_140329060(self[0], &v);
}

// 0x14032d7a0: copy the selected list, erase the element being captured, apply.
void sub_14032d7a0(void** self) {
    char* m = static_cast<char*>(self[0]);
    std::int64_t i3 = static_cast<std::int64_t>(F<std::int32_t>(m, 0x498)) * 3;
    char* src = F<char*>(m, i3 * 8 + 0x330);
    std::int64_t bytes = F<char*>(m, i3 * 8 + 0x338) - src;
    char* buf = nullptr;
    if (bytes != 0) buf = static_cast<char*>(sub_140af2030(static_cast<std::uint64_t>(bytes)));
    LocalVec v;
    v.b = buf;
    v.e = buf;
    v.c = buf + bytes;
    std::int64_t len = F<char*>(m, i3 * 8 + 0x338) - src;
    if (len <= 0) return;
    char* d = static_cast<char*>(gb231_memcpy(buf, src, static_cast<std::size_t>(len)));
    if (F<std::uint8_t>(m, 0x4a0) == 0) return;
    std::uint64_t at = F<std::uint64_t>(m, 0x4a8);
    if (at >= static_cast<std::uint64_t>(len >> 3)) return;
    char* end = d + len;
    char* pos = d + at * 8;
    char* next = pos + 8;
    if (end != next) {
        std::int64_t rest = end - next;
        if (rest > 8) {
            gb231_memmove(pos, next, static_cast<std::size_t>(rest));
        } else if (rest == 8) {
            F<std::uint32_t>(pos, 0) = F<std::uint32_t>(pos, 8);
            F<std::uint16_t>(pos, 4) = F<std::uint16_t>(pos, 0xc);
        }
    }
    v.e = end - 8;
    sub_140329060(m, &v);
}

// Heap-functor managers of DrawWorldOriginalOrder lambdas.
std::uint64_t sub_14032d8f0(void** d, void** s, std::int32_t op) {  // lambda(DrawTileView&)#6
    return HeapManager<0x40>(d, s, op, GB_GP(void, 0x140c273c8));
}
std::uint64_t sub_14032d990(void** d, void** s, std::int32_t op) {  // lambda(DrawTileView&)#3
    return HeapManager<0x20>(d, s, op, GB_GP(void, 0x140c27268));
}
std::uint64_t sub_14032da20(void** d, void** s, std::int32_t op) {
    return HeapManager<0x18>(d, s, op, GB_GP(void, 0x140c27238));
}
std::uint64_t sub_14032dab0(void** d, void** s, std::int32_t op) {  // lambda(DrawTileView&)#5
    return HeapManager<0x30>(d, s, op, GB_GP(void, 0x140c27228));
}
std::uint64_t sub_14032db50(void** d, void** s, std::int32_t op) {  // lambda(float,float,int,int)#1
    return HeapManager<0x20>(d, s, op, GB_GP(void, 0x140c271e8));
}
std::uint64_t sub_14032dbe0(void** d, void** s, std::int32_t op) {
    return HeapManager<0x20>(d, s, op, GB_GP(void, 0x140c271d8));
}
std::uint64_t sub_14032dc70(void** d, void** s, std::int32_t op) {
    return HeapManager<0x18>(d, s, op, GB_GP(void, 0x140c271b8));
}

// 0x14032dd10: commit the captured binding (when a capture is pending).
void sub_14032dd10(void** self) {
    char* m = static_cast<char*>(self[0]);
    if (F<std::uint8_t>(m, 0x4b8) == 0) return;
    sub_140322ea0(m + 0x330, F<std::int32_t>(m, 0x498), m + 0x4c0);
    ResetCaptureBuffer(m);
    *F<char*>(m, 0x4d8) = 0;
    void* again = self[0];
    F<std::uint64_t>(m, 0x4e0) = 0;
    sub_140328170(again);
}

// 0x14032ddb0: boost::function functor_manager for
// `anonymous namespace'::OnClick(Entity*, std::function<void()>)::{lambda(VariantList*)#1}
// (heap functor = one std::function<void()>, 32 bytes).
void sub_14032ddb0(void** in, void** out, std::int32_t op) {
    void* ti = GB_GP(void, 0x140c27518);
    if (op == 0) {  // clone
        Fn* from = static_cast<Fn*>(*in);
        Fn* p = static_cast<Fn*>(sub_140af2030(0x20));
        p->mgr = nullptr;
        p->inv = nullptr;
        p->store[0] = 0;
        p->store[1] = 0;
        if (from->mgr != nullptr) {
            struct CloneGuard {
                Fn* p;
                bool armed = true;
                ~CloneGuard() {
                    if (!armed) return;
                    if (p->mgr != nullptr) p->mgr(p, p, 3);
                    sub_140af1ff0(p, 0x20);
                }
            } g{p};
            from->mgr(p, from, 2);
            g.armed = false;
            p->mgr = from->mgr;
            p->inv = from->inv;
        }
        *out = p;
        return;
    }
    if (op == 1) {  // move
        *out = *in;
        *in = nullptr;
        return;
    }
    if (op == 2) {  // destroy
        Fn* p = static_cast<Fn*>(*out);
        if (p != nullptr) {
            if (p->mgr != nullptr) p->mgr(p, p, 3);
            sub_140af1ff0(p, 0x20);
        }
        *out = nullptr;
        return;
    }
    if (op == 3) {  // check_functor_type
        if (sub_140a847f0(*out, ti)) {
            *out = *in;
            return;
        }
        *out = nullptr;
        return;
    }
    // get_functor_type (4) and anything else
    *out = ti;
    F<std::uint16_t>(out, 8) = 0;
}

// 0x14032df40: boost invoker of the OnClick lambda: calls the std::function<void()>.
void sub_14032df40(void** buf, void* /*variant_list*/) {
    Fn* f = static_cast<Fn*>(*buf);
    if (f->mgr == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(Fn*)>(f->inv)(f);
}

// 0x14032df60: forwards a recorded draw call to 0x1405e09b0.
std::uint64_t sub_14032df60(void** self, const char* rec) {
    std::uint64_t ctx = *static_cast<std::uint64_t*>(self[1]);
    void* tex = *static_cast<void**>(self[0]);
    alignas(16) std::uint64_t extra[2] = {0, 0};
    std::uint64_t off = F<std::uint64_t>(rec, 0x24);
    std::uint64_t scale = F<std::uint64_t>(rec, 0x10);
    return sub_1405e09b0(tex, F<float>(rec, 0), F<float>(rec, 4), F<std::int32_t>(rec, 8),
                         F<std::int32_t>(rec, 0xc), &scale, F<std::uint32_t>(rec, 0x1c),
                         F<float>(rec, 0x20), &off, F<std::uint8_t>(rec, 0x2c),
                         F<std::uint8_t>(rec, 0x2d), ctx, extra);
}

namespace {
inline void FillItemInfo(char* out, char* e) {
    F<std::uint32_t>(out, 0) = sub_14073eba0(e, 4);
    F<std::uint32_t>(out, 4) = sub_14073eba0(e, 0x1c);
    F<std::uint32_t>(out, 8) = sub_14073eba0(e, 0x28);
    F<std::uint32_t>(out, 0xc) = sub_14073eba0(e, 0x6c);
    F<std::uint16_t>(out, 0x10) = sub_14073ead0(e, 0x24);
    F<std::uint16_t>(out, 0x12) = sub_14073ead0(e, 0x36);
}
inline std::uint64_t RecordCount(char* db) {
    return static_cast<std::uint64_t>((F<char*>(db, 0x10) - F<char*>(db, 8)) >> 3) *
           0xaf8af8af8af8af8bull;
}
inline void ZeroInfo(char* out) {
    F<std::uint32_t>(out, 0x10) = 0;
    F<std::uint64_t>(out, 0) = 0;
    F<std::uint64_t>(out, 8) = 0;
}
}  // namespace

// 0x14032e010: item-info (20 bytes) for a 280-byte record selected by u16 id.
char* sub_14032e010(char* out, char** db, const std::uint16_t* id) {
    char* base = F<char*>(*db, 8);
    std::uint64_t count = RecordCount(*db);
    ZeroInfo(out);
    std::uint64_t i = *id;
    if (i < count) FillItemInfo(out, base + i * 0x118);
    return out;
}

// 0x14032e0e0: same, via the record's field 0 (redirect id).
char* sub_14032e0e0(char* out, char** db, const std::int32_t* id) {
    std::int32_t v = *id;
    if (v < 0) {
        ZeroInfo(out);
        return out;
    }
    std::uint64_t i = static_cast<std::uint32_t>(v);
    char* base = F<char*>(*db, 8);
    if (i >= RecordCount(*db)) {
        ZeroInfo(out);
        return out;
    }
    char* e = base + i * 0x118;
    if (e == nullptr) {
        ZeroInfo(out);
        return out;
    }
    std::uint64_t j = sub_14073eba0(e, 0);
    ZeroInfo(out);
    char* base2 = F<char*>(*db, 8);
    if (j < RecordCount(*db)) FillItemInfo(out, base2 + j * 0x118);
    return out;
}

// 0x14032e210: DrawWorldOriginalOrder sprite pass.  Closure: +0 vector of
// 248-byte draw entries, +8 camera, +0x18 item db, +0x20 world,
// +0x28 owner of the tile-frame std::function (+0x20), +0x30 stats (+0x18f8).
void sub_14032e210(void** cl, std::uint8_t layer, std::uint8_t overlay, std::uint8_t shadow) {
    char** vec = static_cast<char**>(cl[0]);
    char* it = vec[0];
    char* end = vec[1];
    for (; it != end; it += 0xf8) {
        if (F<std::uint8_t>(it, 0x49) == 0) continue;
        std::int32_t kind = F<std::int32_t>(it, 0x38);
        if (kind == 2) {
            if (overlay == 0) continue;
            Vec2f p0{static_cast<float>(F<double>(it, 0x90)), static_cast<float>(F<double>(it, 0x98))};
            std::uint64_t pos = sub_1407a65a0(cl[1], Pack(p0.x, p0.y));
            Vec2f p1{static_cast<float>(F<double>(it, 0xb0)), static_cast<float>(F<double>(it, 0xb8))};
            std::uint64_t size = sub_1407a65a0(cl[1], Pack(p1.x, p1.y));
            sub_1405e3160();
            float sc = static_cast<float>(F<double>(it, 0xa0)) * F<float>(cl[1], 8);
            std::uint32_t color = Rol8(Bswap(F<std::uint32_t>(it, 0x68)));
            sub_1405c4ed0(color, Lo(pos), Hi(pos), Lo(size), Hi(size), sc);
            continue;
        }
        if (overlay != 0) continue;
        if (F<std::uint8_t>(it, 0x48) != layer) continue;
        if (kind != 1 && shadow != 0) continue;

        void* items = cl[3];
        std::int32_t id = F<std::int32_t>(it, 0x58);
        void* item = sub_140793310(items, id);
        if (item == nullptr) continue;
        if (shadow != 0) {
            if ((sub_14073ead0(item, 0x36) & 0x40) != 0) continue;
            id = F<std::int32_t>(it, 0x58);
            items = cl[3];
        }
        char* tex = static_cast<char*>(sub_1402c4840(items, id, 0));
        if (tex == nullptr) continue;
        std::int32_t tw = F<std::int32_t>(tex, 0x74);
        std::uint8_t flag = (F<std::int32_t>(tex, 0x78) <= 0) | (tw <= 0);
        if (flag) continue;
        std::uint8_t fx = sub_14073eb40(item, 0x24);
        std::uint8_t fy = sub_14073eb40(item, 0x25);
        std::int32_t xo;
        std::int32_t yo;
        if (kind == 1) {
            std::int32_t gx = F<std::int32_t>(it, 0x40);
            if (gx < 0) continue;
            std::int32_t gy = F<std::int32_t>(it, 0x44);
            if (gy < 0) continue;
            char* world = static_cast<char*>(cl[4]);
            std::uint32_t ww = F<std::uint32_t>(world, 0x38);
            if (static_cast<std::uint32_t>(gx) >= ww) continue;
            if (static_cast<std::uint32_t>(gy) >= F<std::uint32_t>(world, 0x3c)) continue;
            char* cell = F<char*>(world, 0x68) +
                         (static_cast<std::uint64_t>(static_cast<std::uint32_t>(gy)) * ww +
                          static_cast<std::uint32_t>(gx)) * 0xf8;
            std::int32_t frame;
            char* owner = static_cast<char*>(cl[5]);
            if (F<std::uint8_t>(it, 0x4c) != 0 && F<std::uint64_t>(owner, 0x30) != 0) {
                alignas(16) char res[0x78];
                std::int32_t ax = gx;
                std::int32_t ay = gy;
                std::uint8_t b0 = 0;
                std::uint8_t b1 = shadow;
                using Inv = void (*)(void*, void*, char*, std::int32_t*, std::int32_t*, std::uint8_t*,
                                     std::uint8_t*);
                F<Inv>(owner, 0x38)(res, owner + 0x20, cell, &ax, &ay, &b0, &b1);
                frame = F<std::int32_t>(res, 0);
            } else {
                alignas(16) char obj[0x60];  // three std::functions (+0, +0x20, +0x40)
                sub_14085a7f0(obj, cl[3]);
                struct ObjGuard {
                    char* o;
                    ~ObjGuard() { sub_140191790(o); }
                };
                std::uint32_t r;
                {
                    ObjGuard og{obj};
                    if (F<std::uint8_t>(it, 0x4c) != 0) {
                        std::uint32_t b36 = sub_14073eb40(item, 0x36);
                        std::uint32_t v28 = sub_14073eba0(item, 0x28);
                        r = sub_1407556e0(cl[4], F<std::int32_t>(it, 0x40), F<std::int32_t>(it, 0x44),
                                          F<std::uint16_t>(it, 0x58), 0, v28, b36 & 1, obj + 0x20);
                    } else {
                        struct TileVec {
                            char* b;
                            char* e;
                            char* c;
                            ~TileVec() {
                                char* last = e;
                                for (char* p = b; p != last; p += 0xf8) sub_1400067c0(p);
                                if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(c - b));
                            }
                        };
                        char* buf = static_cast<char*>(sub_140af2030(0x8b8));
                        std::uint16_t def = *GB_G(std::uint16_t*, 0x140d055c0);
                        for (int k = 0; k < 9; ++k) {
                            char* t = buf + k * 0xf8;
                            __builtin_memset(t, 0, 0xf8);
                            F<std::uint16_t>(t, 0xf2) = def;
                            F<char*>(t, 0x60) = t + 0x70;
                            F<char*>(t, 0x80) = t + 0x90;
                        }
                        TileVec tv{buf, buf + 0x8b8, buf + 0x8b8};
                        struct Area {
                            std::uint32_t w;
                            std::uint32_t h;
                            void* vec;
                            std::uint64_t zero;
                            Fn fn;
                        } area{3, 3, &tv, 0, {{0, 0}, nullptr, nullptr}};
                        static_assert(offsetof(Area, fn) == 0x18);
                        FnGuard ag{&area.fn};
                        struct Ctx {
                            void* area;
                            alignas(8) char obj[0x60];
                        } ctx;
                        ctx.area = &area;
                        static_assert(offsetof(Ctx, obj) == 8);
                        sub_140191640(ctx.obj, obj);
                        ObjGuard cg{ctx.obj};
                        std::uint32_t outv = 0;
                        std::uint16_t fg = F<std::uint16_t>(cell, 0x14);
                        if (F<std::uint64_t>(obj, 0x10) == 0) sub_140b99cb0();
                        std::uint64_t pr = F<std::uint64_t (*)(void*, std::uint16_t*)>(obj, 0x18)(obj, &fg);
                        std::uint8_t ok = sub_140856280(&ctx, cell, 1, 1, 0, static_cast<std::uint32_t>(pr),
                                                        static_cast<std::uint32_t>(pr >> 32), &outv);
                        r = ok != 0 ? outv : 0;
                    }
                    std::uint32_t vy = sub_14073eb40(item, 0x25);
                    std::uint32_t vx = sub_14073eb40(item, 0x24);
                    frame = static_cast<std::int32_t>(((r >> 3) + vy) * static_cast<std::uint32_t>(tw) +
                                                      (r & 7) + vx);
                }
            }
            if (frame < 0) continue;
            std::int32_t q = frame / tw;
            std::int32_t rem = frame % tw;
            std::uint16_t w1a = F<std::uint16_t>(cell, 0x1a);
            std::uint8_t f36 = sub_14073eb40(item, 0x36);
            if ((f36 & 1) != 0) {
                flag = (w1a >> 5) & 1;
            } else {
                std::int32_t eid = F<std::int32_t>(it, 0x58);
                flag = (eid == 0x125c) | (eid == 0xe02);
                if (flag) flag = (w1a >> 5) & 1;
            }
            xo = rem;
            yo = q;
        } else {
            xo = fx;
            yo = fy;
        }
        std::int32_t col = xo + F<std::int32_t>(it, 0x60);
        if (col >= F<std::int32_t>(tex, 0x74)) continue;
        std::int32_t row = yo + F<std::int32_t>(it, 0x64);
        if (row >= F<std::int32_t>(tex, 0x78)) continue;
        double x;
        double y;
        if (kind == 1) {
            x = F<double>(it, 0x90);
            y = F<double>(it, 0x98);
        } else {
            x = static_cast<double>(F<std::int32_t>(it, 0x40)) * 32.0 + F<double>(it, 0x70);
            y = static_cast<double>(F<std::int32_t>(it, 0x44)) * 32.0 + F<double>(it, 0x78);
        }
        char* cam = static_cast<char*>(cl[1]);
        if (shadow != 0) {
            x = x - 4.0;
            y = y + 4.0;
        } else {
            x = x + 0.0;
            y = y + 0.0;
        }
        std::uint64_t pos = sub_1407a65a0(cam, Pack(static_cast<float>(x), static_cast<float>(y)));
        float sx;
        float sy;
        if (kind == 1) {
            sx = static_cast<float>(0.03125 * F<double>(it, 0xa0));
            sy = static_cast<float>(0.03125 * F<double>(it, 0xa8));
        } else {
            sx = static_cast<float>(F<double>(it, 0x80));
            sy = sx;
        }
        std::uint32_t c = F<std::uint32_t>(it, 0x68);
        alignas(16) std::uint64_t extra[2] = {0, 0};
        std::uint64_t offset = 0;
        alignas(8) float scale[2] = {sx * F<float>(cam, 8), sy * F<float>(cam, 0xc)};
        float depth = static_cast<float>(F<double>(it, 0x88));
        if (shadow != 0) c = ((c & 0xff) * 128u + 127u) / 255u;
        std::uint32_t color = Rol8(Bswap(c));
        sub_1405e09b0(tex, Lo(pos), Hi(pos), col, row, scale, color, depth, &offset, flag, 0,
                      GB_G(std::uint64_t, 0x140d09930), extra);
        if (shadow != 0) F<std::int32_t>(cl[6], 0x18f8) += 1;
    }
}

// 0x14032efc0: DrawWorldOriginalOrder animated-tile overlay pass (kind 1 entries
// with an alpha byte).  Closure: +0 entries, +8 world, +0x10 item db,
// +0x18 functor data, +0x28 camera, +0x30 draw sink (std::function at +0x360),
// +0x38 offsets (+0x124c / +0x1250).
void sub_14032efc0(void** cl) {
    char** vec = static_cast<char**>(cl[0]);
    char* it = vec[0];
    char* end = vec[1];
    for (; it != end; it += 0xf8) {
        if (F<std::int32_t>(it, 0x38) != 1) continue;
        bool alt = F<std::uint8_t>(it, 0x49) != 0;
        if (!alt) continue;
        if (F<std::uint8_t>(it, 0x68) == 0) continue;
        std::int32_t gx = F<std::int32_t>(it, 0x40);
        if (gx < 0) continue;
        std::int32_t gy = F<std::int32_t>(it, 0x44);
        if (gy < 0) continue;
        char* world = static_cast<char*>(cl[1]);
        std::uint32_t ww = F<std::uint32_t>(world, 0x38);
        if (static_cast<std::uint32_t>(gx) >= ww) continue;
        if (static_cast<std::uint32_t>(gy) >= F<std::uint32_t>(world, 0x3c)) continue;
        char* cell = F<char*>(world, 0x68) +
                     (static_cast<std::uint64_t>(static_cast<std::uint32_t>(gy)) * ww +
                      static_cast<std::uint32_t>(gx)) * 0xf8;
        alignas(16) char tile[0xf8];
        sub_1401dcfa0(tile, cell);
        struct TileGuard {
            char* t;
            ~TileGuard() { sub_1400067c0(t); }
        } tg{tile};
        void* item = sub_140793310(cl[2], F<std::uint16_t>(tile, 0x14));
        if (item == nullptr) continue;
        if (sub_14073eba0(item, 4) == 0x23) continue;
        float v;
        {
            Fn f1{{0, 0}, GB_G(Manager, 0x140c275f0), reinterpret_cast<void*>(&sub_140338d10)};
            FnGuard g1{&f1};
            Fn f2{{*static_cast<std::uint64_t*>(cl[3]), 0}, GB_G(Manager, 0x140c275f8),
                  reinterpret_cast<void*>(&sub_14032c8d0)};
            FnGuard g2{&f2};
            if (F<std::uint8_t>(tile, 0xc0) == 0) {
                v = 1.0f;
            } else {
                std::uint32_t t = F<std::uint32_t>(tile, 0xdc);
                if (t < sub_14001f640()) {
                    F<std::uint8_t>(tile, 0xc0) = 0;
                    F<std::uint32_t>(tile, 0xdc) = 0;
                    v = 1.0f;
                } else {
                    v = sub_14082a070(tile, &f2);
                }
            }
        }
        if (!(1.0f > v)) continue;
        std::int32_t n = Cvtt(v * 4.0f + 1.0f);
        if (n > 4) continue;
        std::uint64_t pos = sub_1407a65a0(
            cl[5], Pack(static_cast<float>(F<double>(it, 0x90)), static_cast<float>(F<double>(it, 0x98))));
        if (sub_14073eba0(item, 0x1c) != 9) alt = sub_14073eba0(item, 0x1c) == 10;
        std::int32_t left = 4 - n;
        std::uint32_t color = ((static_cast<std::uint32_t>(F<std::uint8_t>(it, 0x68)) << 7) + 0x7f) / 0xffu |
                              0xffffff00u;
        char* cam = static_cast<char*>(cl[5]);
        float h = static_cast<float>(F<double>(it, 0xa8) * 0.03125) * F<float>(cam, 0xc);
        float w = static_cast<float>(0.03125 * F<double>(it, 0xa0)) * F<float>(cam, 8);
        char* sink = static_cast<char*>(cl[6]);
        float px;
        float py;
        if (alt) {
            char* o = static_cast<char*>(cl[7]);
            py = Hi(pos) + F<float>(o, 0x1250);
            px = F<float>(o, 0x124c) + Lo(pos);
        } else {
            py = Hi(pos) + 0.0f;
            px = 0.0f + Lo(pos);
        }
        std::int32_t a_left = left;
        std::int32_t a_b8 = 0;
        std::int32_t a_ac = 0;
        std::uint32_t a_color = color;
        std::int32_t a_a4 = 0;
        std::int32_t a_a0 = 0;
        std::int32_t a_9c = 0;
        std::uint8_t a_97 = 0;
        std::uint8_t a_96 = 0;
        std::int32_t a_98 = 0;
        float a_x = px;
        float a_y = py;
        float a_w = w;
        float a_h = h;
        if (F<std::uint64_t>(sink, 0x370) == 0) sub_140b99cb0();
        using Inv = void (*)(void*, float*, float*, std::int32_t*, std::int32_t*, float*, float*,
                             std::int32_t*, std::uint32_t*, std::int32_t*, std::int32_t*, std::int32_t*,
                             std::uint8_t*, std::uint8_t*, std::int32_t*);
        F<Inv>(sink, 0x378)(sink + 0x360, &a_x, &a_y, &a_left, &a_b8, &a_w, &a_h, &a_ac, &a_color, &a_a4,
                            &a_a0, &a_9c, &a_97, &a_96, &a_98);
    }
}

}  // namespace gt::world

GB_HOOK(0x14032cfb0, gt::world::sub_14032cfb0)
GB_HOOK(0x14032d090, gt::world::sub_14032d090)
GB_HOOK(0x14032d0d0, gt::world::sub_14032d0d0)
GB_HOOK(0x14032d110, gt::world::sub_14032d110)
GB_HOOK(0x14032d140, gt::world::sub_14032d140)
GB_HOOK(0x14032d180, gt::world::sub_14032d180)
GB_HOOK(0x14032d1a0, gt::world::sub_14032d1a0)
GB_HOOK(0x14032d1e0, gt::world::sub_14032d1e0)
GB_HOOK(0x14032d220, gt::world::sub_14032d220)
GB_HOOK(0x14032d260, gt::world::sub_14032d260)
GB_HOOK(0x14032d2f0, gt::world::sub_14032d2f0)
GB_HOOK(0x14032d330, gt::world::sub_14032d330)
GB_HOOK(0x14032d370, gt::world::sub_14032d370)
GB_HOOK(0x14032d3b0, gt::world::sub_14032d3b0)
GB_HOOK(0x14032d400, gt::world::sub_14032d400)
GB_HOOK(0x14032d430, gt::world::sub_14032d430)
GB_HOOK(0x14032d470, gt::world::sub_14032d470)
GB_HOOK(0x14032d480, gt::world::sub_14032d480)
GB_HOOK(0x14032d4c0, gt::world::sub_14032d4c0)
GB_HOOK(0x14032d510, gt::world::sub_14032d510)
GB_HOOK(0x14032d5f0, gt::world::sub_14032d5f0)
GB_HOOK(0x14032d680, gt::world::sub_14032d680)
GB_HOOK(0x14032d730, gt::world::sub_14032d730)
GB_HOOK(0x14032d7a0, gt::world::sub_14032d7a0)
GB_HOOK(0x14032d8f0, gt::world::sub_14032d8f0)
GB_HOOK(0x14032d990, gt::world::sub_14032d990)
GB_HOOK(0x14032da20, gt::world::sub_14032da20)
GB_HOOK(0x14032dab0, gt::world::sub_14032dab0)
GB_HOOK(0x14032db50, gt::world::sub_14032db50)
GB_HOOK(0x14032dbe0, gt::world::sub_14032dbe0)
GB_HOOK(0x14032dc70, gt::world::sub_14032dc70)
GB_HOOK(0x14032dd10, gt::world::sub_14032dd10)
GB_HOOK(0x14032ddb0, gt::world::sub_14032ddb0)
GB_HOOK(0x14032df40, gt::world::sub_14032df40)
GB_HOOK(0x14032df60, gt::world::sub_14032df60)
GB_HOOK(0x14032e010, gt::world::sub_14032e010)
GB_HOOK(0x14032e0e0, gt::world::sub_14032e0e0)
GB_HOOK(0x14032e210, gt::world::sub_14032e210)
GB_HOOK(0x14032efc0, gt::world::sub_14032efc0)
