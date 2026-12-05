// gt-0510 (batch index 509): destructors of two world/render objects, a
// vector<T*>::push_back slow path, random helpers built on the "lrand48"
// script/std::function lookup, and an emitter that fills a 0x250-byte
// particle record and appends it to one of two vectors.
//
// No RTTI names are known for these classes; names follow sub_<va>.
// Vtable stores read the vtable pointer from the original .refptr slot and
// add 0x10, exactly like the original (mov rax,[rel slot]; add rax,0x10).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);              // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                      // operator new(size_t)
[[noreturn]] void sub_140b99a30(const char* what);            // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                            // std::__throw_bad_function_call

void* sub_140408070(void* map, const char* name);             // lookup -> std::function<int()>*
void sub_1408970c0(void* self);                               // base destructor (this file)
float sub_140897420(void* self, float lo, float hi);          // random float (this file)
void sub_1408928c0(void* dst, void* src);                     // particle record copy-construct
void sub_140893410(void* vec, void* src);                     // vector<record>::_M_realloc_append
}

namespace gt::world {

namespace {
template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}
}  // namespace

// Inlined destructor of the 0x30-byte owned object at +0x70 of 0x140896d10
// (its vtable slot 1 is compared with 0x14080fb40, the devirtualised path).
static inline void DestroyOwned_140896d10(unsigned char* rbx) {
    void* rbp = F<void*>(rbx, 0x8);
    std::uint32_t r14 = F<std::uint32_t>(rbx, 0x10);
    auto fn = GB_VCALL(void(void*), rbx, 0x8);
    if (fn != GB_FNP(void(void*), 0x14080fb40)) {
        fn(rbx);
    } else {
        F<char*>(rbx, 0x0) = GB_G(char*, 0x140d08250) + 0x10;
        char* end = F<char*>(rbx, 0x20);
        char* begin = F<char*>(rbx, 0x18);
        if (end != begin) {
            for (;;) {
                char* ne = end - 8;
                unsigned char* p = *reinterpret_cast<unsigned char**>(ne);
                F<char*>(rbx, 0x20) = ne;
                if (p != nullptr) {
                    void* o = F<void*>(p, 0x0);
                    GB_VCALL(void(void*, void*, unsigned int), o, 0x38)(
                        o, F<void*>(p, 0x8), static_cast<unsigned int>(F<std::uint8_t>(p, 0x10)));
                    sub_140af1ff0(p, 0x18);
                    ne = F<char*>(rbx, 0x20);
                    begin = F<char*>(rbx, 0x18);
                    if (begin == ne) goto test_begin;
                } else {
                    begin = F<char*>(rbx, 0x18);
                    if (ne == begin) goto free_begin;
                }
                end = ne;
            }
        }
    test_begin:
        if (begin != nullptr) {
        free_begin:
            sub_140af1ff0(begin, static_cast<std::uint64_t>(F<char*>(rbx, 0x28) - begin));
        }
        sub_140af1ff0(rbx, 0x30);
    }
    GB_VCALL(void(void*, std::uint32_t), rbp, 0x18)(rbp, r14);
}

// 0x140896d10: destructor.
void sub_140896d10(unsigned char* self) {
    unsigned char* rbx = F<unsigned char*>(self, 0x70);
    F<char*>(self, 0x0) = GB_G(char*, 0x140d08080) + 0x10;
    F<void*>(self, 0x70) = nullptr;
    if (rbx != nullptr) DestroyOwned_140896d10(rbx);
    char* v = F<char*>(self, 0x88);
    if (v != nullptr) sub_140af1ff0(v, static_cast<std::uint64_t>(F<char*>(self, 0x98) - v));
    rbx = F<unsigned char*>(self, 0x70);
    if (rbx != nullptr) DestroyOwned_140896d10(rbx);
    {
        void* o = F<void*>(self, 0x58);
        GB_VCALL(void(void*, void*, unsigned int), o, 0x38)(
            o, F<void*>(self, 0x60), static_cast<unsigned int>(F<std::uint8_t>(self, 0x68)));
    }
    {
        void* o = F<void*>(self, 0x40);
        GB_VCALL(void(void*, void*, unsigned int), o, 0x38)(
            o, F<void*>(self, 0x48), static_cast<unsigned int>(F<std::uint8_t>(self, 0x50)));
    }
    F<char*>(self, 0x0) = GB_G(char*, 0x140d08010) + 0x10;
    void* o = F<void*>(self, 0x8);
    std::uint32_t id = F<std::uint32_t>(self, 0x10);
    GB_VCALL(void(void*, std::uint32_t), o, 0x28)(o, id);
}

// 0x140896f60: std::vector<T*>::push_back(const T*&) (with _M_realloc_append inline).
void sub_140896f60(std::uint64_t* vec, const std::uint64_t* value) {
    std::uint64_t* end = reinterpret_cast<std::uint64_t*>(vec[1]);
    std::uint64_t* cap = reinterpret_cast<std::uint64_t*>(vec[2]);
    if (end != cap) {
        *end = *value;
        vec[1] = reinterpret_cast<std::uint64_t>(end + 1);
        return;
    }
    std::uint64_t* begin = reinterpret_cast<std::uint64_t*>(vec[0]);
    std::int64_t bytes = reinterpret_cast<char*>(end) - reinterpret_cast<char*>(begin);
    std::int64_t n = bytes >> 3;
    const std::int64_t kMax = 0x0fffffffffffffffLL;
    if (n == kMax) sub_140b99a30(GB_GP(const char, 0x140cc8762));  // "vector::_M_realloc_append"
    std::uint64_t grow = n != 0 ? static_cast<std::uint64_t>(n) : 1;
    std::uint64_t ncap = grow + static_cast<std::uint64_t>(n);
    if (ncap > static_cast<std::uint64_t>(kMax)) ncap = static_cast<std::uint64_t>(kMax);
    std::uint64_t nbytes = ncap * 8;
    char* mem = static_cast<char*>(sub_140af2030(nbytes));
    *reinterpret_cast<std::uint64_t*>(mem + bytes) = *value;
    char* out = mem;
    if (cap != begin) {
        std::uint64_t* src = begin;
        char* stop = mem + bytes;
        do {
            std::uint64_t t = *src;
            out += 8;
            ++src;
            *reinterpret_cast<std::uint64_t*>(out - 8) = t;
        } while (out != stop);
    }
    out += 8;
    if (begin != nullptr)
        sub_140af1ff0(begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(cap) - reinterpret_cast<char*>(begin)));
    vec[1] = reinterpret_cast<std::uint64_t>(out);
    vec[0] = reinterpret_cast<std::uint64_t>(mem);
    vec[2] = reinterpret_cast<std::uint64_t>(mem + nbytes);
}

// Inlined destructor of a 0x38-byte element (vtable 0x140cc9130).
static inline void DestroyElem38(unsigned char* p) {
    F<const void*>(p, 0x0) = GB_GP(const char, 0x140cc9130);
    if (F<std::uint8_t>(p, 0x30) != 0) {
        void* o = F<void*>(p, 0x18);
        GB_VCALL(void(void*, void*, unsigned int), o, 0x38)(
            o, F<void*>(p, 0x20), static_cast<unsigned int>(F<std::uint8_t>(p, 0x28)));
    }
    sub_140af1ff0(p, 0x38);
}

// 0x1408970c0: base destructor of the emitter object.
void sub_1408970c0_impl(unsigned char* self) {
    F<char*>(self, 0x0) = GB_G(char*, 0x140d081f0) + 0x10;
    unsigned char* rdi = self + 0xc0;
    for (int i = 0; i != 8; ++i) {
        unsigned char* r14 = rdi - 0xc0;
        do {
            unsigned char* rbx = F<unsigned char*>(r14, 0x40);
            if (rbx != nullptr) {
                void* rsi = F<void*>(rbx, 0x8);
                std::uint32_t ebp = F<std::uint32_t>(rbx, 0x10);
                auto fn = GB_VCALL(void(void*), rbx, 0x8);
                if (fn == GB_FNP(void(void*), 0x1408933c0))
                    DestroyElem38(rbx);
                else
                    fn(rbx);
                GB_VCALL(void(void*, std::uint32_t), rsi, 0x18)(rsi, ebp);
                F<void*>(r14, 0x40) = nullptr;
            }
            r14 += 0x40;
        } while (rdi != r14);
        rdi += 8;
    }
    {
        char* v = F<char*>(self, 0x168);
        if (v != nullptr) sub_140af1ff0(v, static_cast<std::uint64_t>(F<char*>(self, 0x178) - v));
    }
    unsigned char** last = F<unsigned char**>(self, 0x158);
    unsigned char** it = F<unsigned char**>(self, 0x150);
    if (last != it) {
        do {
            unsigned char* p = *it;
            if (p != nullptr) DestroyElem38(p);
            ++it;
        } while (last != it);
        it = F<unsigned char**>(self, 0x150);
    }
    if (it != nullptr)
        sub_140af1ff0(it, static_cast<std::uint64_t>(F<char*>(self, 0x160) - reinterpret_cast<char*>(it)));
    unsigned char* rbx = self + 0x130;
    unsigned char* rsi = self + 0xe8;
    do {
        char* b = F<char*>(rbx, 0x0);
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(F<char*>(rbx, 0x10) - b));
        rbx -= 0x18;
    } while (rsi != rbx);
    F<char*>(self, 0x0) = GB_G(char*, 0x140d08010) + 0x10;
    void* o = F<void*>(self, 0x8);
    std::uint32_t id = F<std::uint32_t>(self, 0x10);
    GB_VCALL(void(void*, std::uint32_t), o, 0x28)(o, id);
}

// 0x1408972d0: deleting destructor (size 0x180).
void sub_1408972d0(void* self) {
    sub_1408970c0(self);
    sub_140af1ff0(self, 0x180);
}

// 0x140897300: complete destructor of a derived class (vtable slot 0x140d08100).
void sub_140897300(void* self) {
    F<char*>(self, 0x0) = GB_G(char*, 0x140d08100) + 0x10;
    sub_1408970c0(self);
}

// 0x140897320: deleting destructor of the same derived class (size 0x2a0).
void sub_140897320(void* self) {
    F<char*>(self, 0x0) = GB_G(char*, 0x140d08100) + 0x10;
    sub_1408970c0(self);
    sub_140af1ff0(self, 0x2a0);
}

// 0x140897350: complete destructor of another derived class (vtable slot 0x140d081e0).
void sub_140897350(void* self) {
    F<char*>(self, 0x0) = GB_G(char*, 0x140d081e0) + 0x10;
    sub_1408970c0(self);
}

// 0x140897370: deleting destructor of that class (size 0x180).
void sub_140897370(void* self) {
    F<char*>(self, 0x0) = GB_G(char*, 0x140d081e0) + 0x10;
    sub_1408970c0(self);
    sub_140af1ff0(self, 0x180);
}

// Shared: vtable slot 0xb0 (devirtualised when it is 0x140403ac0) returning
// the next lrand48 value through the named std::function<int()>.
static inline int NextRand(unsigned char* self) {
    auto fn = GB_VCALL(int(void*), self, 0xb0);
    if (fn == GB_FNP(int(void*), 0x140403ac0)) {
        unsigned char* f = static_cast<unsigned char*>(
            sub_140408070(self + 0xd0, GB_GP(const char, 0x140cc8c74)));  // "lrand48"
        if (F<std::uint64_t>(f, 0x10) == 0) sub_140b99cb0();
        return F<int (*)(void*)>(f, 0x18)(f);
    }
    return fn(self);
}

// 0x1408973a0: random integer in [0, n) (0 for n == 0 or n == -1).
int sub_1408973a0(unsigned char* self, int n) {
    if (n == 0) return 0;
    int v = NextRand(self);
    int r = 0;
    if (n != -1) r = v % n;
    return r;
}

// 0x140897420: random float in [lo, hi).
float sub_140897420_impl(unsigned char* self, float lo, float hi) {
    int v = NextRand(self);
    float range = hi - lo;
    float x = static_cast<float>(v) * GB_G(const float, 0x140cc92a0);
    x = x * range;
    return x + lo;
}

// 0x1408974b0: build a 0x250-byte particle record on the stack and append it
// to the vector at +0x100 (flag set) or +0x118.
void sub_1408974b0(unsigned char* self, float scale, float p2, float p3, std::uint8_t front) {
    alignas(16) unsigned char rec[0x250];
    float rect[4];
    std::memset(rec, 0, 0x248);
    void* owner = F<void*>(self, 0x8);
    F<std::uint64_t>(rec, 0x180) = 0x100000001ULL;
    F<std::uint8_t>(rec, 0x244) = 1;
    F<std::uint64_t>(rec, 0x224) = 0x1ffffffffULL;
    F<std::uint64_t>(rec, 0x248) = F<std::uint64_t>(self, 0x48);
    F<std::uint32_t>(rec, 0x1ac) = 1;
    for (int i = 0; i < 16; ++i) F<float>(rec, 0xac + 4 * i) = 1.0f;
    GB_VCALL(void*(float*, void*), owner, 0x90)(rect, owner);
    F<std::uint32_t>(rec, 0x134) = 0;
    float k = GB_G(const float, 0x140cc922c) * scale;
    F<float>(rec, 0x138) = (rect[3] - rect[1]) * GB_G(const float, 0x140cc91d0);
    F<float>(rec, 0x12c) = k;
    owner = F<void*>(self, 0x8);
    GB_VCALL(void*(float*, void*), owner, 0x90)(rect, owner);
    F<float>(rec, 0x130) = (rect[2] - rect[0]) - k;

    // float -> int32 with NaN -> 0 and saturation, as the original does it.
    int iv;
    if (p2 != p2) {
        iv = 0;
    } else if (p2 >= GB_G(const float, 0x140cc9144)) {
        iv = 0x7fffffff;
    } else if (GB_G(const float, 0x140cc9148) >= p2) {
        iv = static_cast<int>(0x80000000u);
    } else {
        iv = static_cast<int>(p2);
    }
    F<std::int32_t>(rec, 0xc) = iv;
    F<std::uint16_t>(rec, 0x10) = 1;
    F<std::uint32_t>(rec, 0x20) = 0x42800000u;
    F<std::uint8_t>(rec, 0x28) = 1;

    float r0 = sub_140897420(F<void*>(self, 0x8), GB_G(const float, 0x140cc9234),
                             GB_G(const float, 0x140cc9230));
    F<std::uint32_t>(rec, 0x1b0) = 0;
    F<std::uint16_t>(rec, 0x29) = 0x100;
    F<float>(rec, 0x2c) = r0 * scale;
    F<float>(rec, 0x30) = 0.0f * scale;

    float r1 = sub_140897420(F<void*>(self, 0x8), GB_G(const float, 0x140cc9290),
                             GB_G(const float, 0x140cc91e0));
    float r2 = sub_140897420(F<void*>(self, 0x8), GB_G(const float, 0x140cc9290),
                             GB_G(const float, 0x140cc91e0));
    float s3 = scale * p3;
    F<std::uint64_t>(rec, 0xec) = 0;
    F<std::uint8_t>(rec, 0x1c5) = 0;
    F<std::uint64_t>(rec, 0x18) = 0;
    F<std::uint8_t>(rec, 0x1bd) = 1;
    F<float>(rec, 0x14) = s3;
    F<std::uint32_t>(rec, 0x1f0) = 0;
    F<std::uint32_t>(rec, 0x1d0) = 0;
    F<std::uint64_t>(rec, 0x180) = 0x100000001ULL;
    F<std::uint64_t>(rec, 0x140) = 0;
    F<float>(rec, 0xac) = r1 * scale;
    F<float>(rec, 0xb0) = r2 * scale;

    float r3 = sub_140897420(F<void*>(self, 0x8), F<float>(rec, 0x12c), F<float>(rec, 0x130));
    float r4 = sub_140897420(F<void*>(self, 0x8), F<float>(rec, 0x134), F<float>(rec, 0x138));
    F<std::uint8_t>(rec, 0x1f4) = 0;
    F<std::uint32_t>(rec, 0x188) = 0;
    F<std::uint64_t>(rec, 0x1a8) = 0x100000000ULL;
    F<std::uint32_t>(rec, 0x1f0) = 0;
    F<std::uint8_t>(rec, 0x1fc) = 0;
    F<float>(rec, 0x4) = r3;
    F<float>(rec, 0x8) = r4;
    F<float>(rec, 0x1b4) = r3;
    F<float>(rec, 0x1b8) = r4;

    std::uintptr_t vo = front != 0 ? 0x100 : 0x118;
    unsigned char* end = F<unsigned char*>(self, vo + 0x8);
    if (end == F<unsigned char*>(self, vo + 0x10)) {
        sub_140893410(self + vo, rec);
    } else {
        unsigned char* d = static_cast<unsigned char*>(std::memset(end, 0, 0x248));
        F<std::uint64_t>(d, 0x248) = 0;
        sub_1408928c0(d, rec);
        F<unsigned char*>(self, vo + 0x8) += 0x250;
    }
}

}  // namespace gt::world

GB_HOOK(0x140896d10, gt::world::sub_140896d10)
GB_HOOK(0x140896f60, gt::world::sub_140896f60)
GB_HOOK(0x1408970c0, gt::world::sub_1408970c0_impl)
GB_HOOK(0x1408972d0, gt::world::sub_1408972d0)
GB_HOOK(0x140897300, gt::world::sub_140897300)
GB_HOOK(0x140897320, gt::world::sub_140897320)
GB_HOOK(0x140897350, gt::world::sub_140897350)
GB_HOOK(0x140897370, gt::world::sub_140897370)
GB_HOOK(0x1408973a0, gt::world::sub_1408973a0)
GB_HOOK(0x140897420, gt::world::sub_140897420_impl)
GB_HOOK(0x1408974b0, gt::world::sub_1408974b0)
