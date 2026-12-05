// Batch gt-0130 (index 129): world / tiles / rendering (weak) part,
// NativeWorldView support code at 0x140240320..0x14024081d
// (text/chunks/1402369c0.asm).  Re-checked against out/cache/text.dis.
//
// std::function managers (op 0 type_info, 1 functor ptr, 2 clone, 3 destroy)
// always return 0; type_info addresses are the original ones (IDA RTTI names).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

typedef float gb_v4sf __attribute__((vector_size(16)));

extern "C" {
// runtime
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                   // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                     // std::logic_error::~logic_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);           // std::__throw_out_of_range_fmt
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)

// original code
void sub_14075c3c0(void* out, void* view);                       // builds the 0xd0-byte tree-tile descriptor
void sub_1401d0260(void* desc);                                  // destroys that descriptor
gb_v4sf sub_140795790(void* pos16, void* desc, void* fn);        // tree extra computation (returns xmm0)
std::uint64_t sub_1402406c0(void* dst, void* src, int op);       // manager stored into the local std::function
void sub_14024b790();                                            // matching invoker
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

inline std::uint64_t ManagerPtr(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}
inline std::uint64_t ManagerEmpty(void** dest, void* src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

inline void StrDispose(char* s) {
    char* p = F<char*>(s, 0);
    if (p != s + 0x10) sub_140af1ff0(p, F<std::uint64_t>(s, 0x10) + 1);
}
}  // namespace

// 0x140240320: NativeWorldView tree-extra update: computes a position via
// 0x140795790 and writes its packed result back into the owner (+0x20, +0x58,
// and for kind 4 the extra byte vector at +0xa8).  Returns xmm0 of the helper.
gb_v4sf sub_140240320(char* self, const gb_v4sf* pos) {
    gb_v4sf p = *pos;
    if (F<std::uint8_t>(self, 0xa0) == 0 && F<std::uint8_t>(self, 0x1c) == 0) {
        void* e = sub_140af2120(16);
        struct ExcGuard {
            void* e;
            ~ExcGuard() {
                if (e != nullptr) sub_140af2410(e);
            }
        } g{e};
        sub_140aa5ba0(e, GB_GP(const char, 0x140bf7038));  // "native tree extra owner unavailable"
        g.e = nullptr;
        sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    alignas(16) char desc[0xd0];
    sub_14075c3c0(desc, self);
    struct DescGuard {
        char* d;
        bool armed = true;
        ~DescGuard() {
            if (armed) sub_1401d0260(d);
        }
    } dg{desc};
    Fn fn;
    fn.store[0] = 0;
    fn.store[1] = 0;
    fn.mgr = reinterpret_cast<Manager>(&sub_1402406c0);
    fn.inv = reinterpret_cast<void*>(&sub_14024b790);
    alignas(16) gb_v4sf arg = p;
    gb_v4sf r;
    {
        struct FnGuard {
            Fn* f;
            bool armed = true;
            ~FnGuard() {
                if (armed && f->mgr != nullptr) f->mgr(f, f, 3);
            }
        } fg{&fn};
        r = sub_140795790(&arg, desc, &fn);
        fg.armed = false;
    }
    if (fn.mgr != nullptr) fn.mgr(&fn, &fn, 3);
    std::uint32_t packed = F<std::uint32_t>(desc, 0x8c);
    std::uint32_t v88 = F<std::uint32_t>(desc, 0x88);
    F<std::uint32_t>(self, 0x58) = packed;
    F<std::uint32_t>(self, 0x20) = v88;
    if (F<std::uint8_t>(self, 0x1c) == 4) {
        const char* fmt = GB_GP(const char, 0x140bf7060);
        std::int64_t n = F<char*>(self, 0xb0) - F<char*>(self, 0xa8);
        if (n <= 1) sub_140b99ad0(fmt, static_cast<std::uint64_t>(1), n);
        F<char*>(self, 0xa8)[1] = static_cast<char>(packed);
        n = F<char*>(self, 0xb0) - F<char*>(self, 0xa8);
        if (n <= 2) sub_140b99ad0(fmt, static_cast<std::uint64_t>(2), n);
        F<char*>(self, 0xa8)[2] = static_cast<char>(F<std::uint32_t>(desc, 0x8c) >> 8);
        n = F<char*>(self, 0xb0) - F<char*>(self, 0xa8);
        if (n <= 3) sub_140b99ad0(fmt, static_cast<std::uint64_t>(3), n);
        F<char*>(self, 0xa8)[3] = F<char>(desc, 0x8e);
        n = F<char*>(self, 0xb0) - F<char*>(self, 0xa8);
        if (n <= 4) sub_140b99ad0(fmt, static_cast<std::uint64_t>(4), n);
        F<char*>(self, 0xa8)[4] = F<char>(desc, 0x8f);
        n = F<char*>(self, 0xb0) - F<char*>(self, 0xa8);
        if (n <= 5) sub_140b99ad0(fmt, static_cast<std::uint64_t>(5), n);
        F<char*>(self, 0xa8)[5] = F<char>(desc, 0x94);
    }
    dg.armed = false;
    char* vb = F<char*>(desc, 0x70);
    if (vb != nullptr) sub_140af1ff0(vb, static_cast<std::uint64_t>(F<char*>(desc, 0x80) - vb));
    StrDispose(desc + 0x50);
    StrDispose(desc + 0x30);
    StrDispose(desc + 0x10);
    return r;
}

// 0x140240600: refresh of the view's projection block at +0x9b8: copies
// (+0x1aa0, +0x1aa4, +0x1a80, +0x1a80), clears +0x9c8 and stores the two
// screen ints (globals reached through .refptr 0x140d099a0 / 0x140d099b0)
// divided by the float at +0x1a80.  Returns the block pointer.
float* sub_140240600(char* const* cap) {
    char* o = *cap;
    float f0 = F<float>(o, 0x1a80);
    float b = F<float>(o, 0x1aa4);
    F<std::uint64_t>(o, 0x9c8) = 0;
    float* blk = reinterpret_cast<float*>(o + 0x9b8);
    float a = F<float>(o, 0x1aa0);
    std::int32_t ib = *GB_G(std::int32_t*, 0x140d099b0);
    std::int32_t ia = *GB_G(std::int32_t*, 0x140d099a0);
    blk[0] = a;
    blk[1] = b;
    blk[2] = f0;
    blk[3] = f0;
    float q0 = static_cast<float>(ia) / f0;
    float q1 = static_cast<float>(ib) / f0;
    blk[6] = q0;
    blk[7] = q1;
    return blk;
}

// 0x140240680: manager, NativeWorldView::DrawTreeTile(...)::{lambda()#3}
std::uint64_t sub_140240680(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140bf8498));
}
// 0x1402406c0: manager of the empty lambda used by 0x140240320
std::uint64_t sub_1402406c0(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140bf8488));
}
// 0x1402406f0: manager, VerifyLuaTilesNative()::{lambda(unsigned,unsigned,unsigned)#1}::operator()::{lambda()#1}
std::uint64_t sub_1402406f0(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140bf8478));
}

// 0x140240720: invoker of VerifyLuaTilesNative()::{lambda(int,int,bool,gt::ClientLuaTileSource&)#1}.
// Capture: the world (width +0x38, height +0x3c, tiles +0x68, 0xf8 bytes each).
// out: +0 tile item id (fg +0x16 / bg +0x14), +4 width, +8 height.
std::uint64_t sub_140240720(char* const* cap, const std::uint32_t* px, const std::uint32_t* py,
                            const std::uint8_t* bg, std::uint32_t* out) {
    std::uint8_t flag = *bg;
    std::uint32_t y = *py;
    char* w = *cap;
    std::uint32_t x = *px;
    out[1] = F<std::uint32_t>(w, 0x38);
    std::uint32_t h = F<std::uint32_t>(w, 0x3c);
    out[2] = h;
    if (static_cast<std::int32_t>(x | y) < 0) return 0;
    std::uint32_t wd = F<std::uint32_t>(w, 0x38);
    if (y >= h || x >= wd) return 0;
    std::uint32_t idx = y * wd + x;
    char* t = F<char*>(w, 0x68) + static_cast<std::uint64_t>(idx) * 0xf8;
    std::uint16_t id = F<std::uint16_t>(t, 0x16);
    if (flag == 0) id = F<std::uint16_t>(t, 0x14);
    out[0] = id;
    return 1;
}

// 0x1402407a0: manager, VerifyLuaTilesNative()::{lambda(int,int,bool,gt::ClientLuaTileSource&)#1}
std::uint64_t sub_1402407a0(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140bf8468));
}
// 0x1402407e0: manager, VerifyLuaTilesNative()::{lambda(unsigned)#1}
std::uint64_t sub_1402407e0(void** dest, void** src, std::int32_t op) {
    return ManagerPtr(dest, src, op, GB_GP(void, 0x140bf8458));
}

}  // namespace gt::world

GB_HOOK_KIND(0x140240320, gt::world::sub_140240320, 2)
GB_HOOK(0x140240600, gt::world::sub_140240600)
GB_HOOK(0x140240680, gt::world::sub_140240680)
GB_HOOK(0x1402406c0, gt::world::sub_1402406c0)
GB_HOOK(0x1402406f0, gt::world::sub_1402406f0)
GB_HOOK(0x140240720, gt::world::sub_140240720)
GB_HOOK(0x1402407a0, gt::world::sub_1402407a0)
GB_HOOK(0x1402407e0, gt::world::sub_1402407e0)
