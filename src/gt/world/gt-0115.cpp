// Batch gt-0115 (index 114): world / tiles / rendering helpers, background
// (weather) owner management, zoom/options helpers.
//
// Objects are only touched through observed offsets (GB_FIELD); `self` in
// most functions is the large world-view object (fields up to +0x9298).
// libstdc++ std::function layout: _Any_data[16], _M_manager at +0x10,
// _M_invoker at +0x18 (manager op 3 == __destroy_functor).  std::string uses
// the GCC __cxx11 layout (gt::inventory::CxxString).  std::map headers use
// gt::RbTreeHeader.
//
// Background owners at self+0x998 / +0x9a0 / +0x9a8 (see strings
// "unrecovered weather background audio owner", "background audio disable
// owner unavailable"); the audio manager singleton is sub_14030d300().
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>
#include <gt/types_inventory.hpp>
#include <gt/types_options.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140abd5c0(void* e, const char* msg);                    // std::runtime_error(const char*)
void sub_140abd840(void* e);                                      // ~runtime_error
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                                    // string::_M_dispose
void sub_1400883a0(void* str, const char* s, std::uint64_t n);   // string::_M_construct<true>(const char*, size_t)
void sub_1400057b0(void* ctrl);                                   // shared count release
double sin(double);                                               // CRT import

// game / engine
void sub_140007050(void* p);
void sub_14061faf0(void* p);
void sub_1405cd950(void* p);
void sub_1402488e0(void* p);
void sub_140248f80(void* node);
void sub_140248c20(void* node);
void sub_140244010(void* node);
void sub_140248dd0(void* node);
void sub_1408144a0(void* p);
void sub_1403f6690(void* p);
void sub_140815d30(void* p);
void* sub_14030d300();
std::uint64_t sub_140813480(void* p);
void* sub_14035d420(void* surfaces, std::uint64_t id);
std::uint32_t sub_14035cbb0(void* surfaces, void* image);
void* sub_1401943f0(void* self, void* name);
std::uint32_t sub_1405c3b10();
float sub_14078c940(std::int32_t w, std::int32_t h, std::uint32_t v);
void* sub_1405fac10(void* out, void* obj);
void sub_1405face0(void* obj, void* vec);
void sub_1405f3c80(void* obj, void* from, void* to, std::int32_t ms, std::int32_t a5, std::int32_t a6);
void* sub_1405cfad0(void* vars, void* key);
void sub_140088ca0(void* p, void* var);
std::uint64_t sub_1407a65a0(const void* rect, std::uint64_t packed_xy);
std::uint32_t sub_1401da490(void* a1, void* a2, void* a3, void* a4, std::uint32_t a5, void* a6, void* a7,
                            float a8, float a9, float a10);
std::uint32_t sub_14073eba0(void* item, std::int32_t kind);
void* sub_140008d50();
std::uint32_t sub_1405ccfa0(std::uint32_t v);
void* sub_14062d9c0(void* p);
void* sub_14078cfa0(void* out_str, void* item, std::uint32_t count);
void* sub_1405c8140(void* out, void* font, void* str, float scale);
void sub_1405cbd50(void* font, float x, float y, void* str, float scale, std::int32_t color, void* a7, void* a8);
void sub_1405cae20(void* font, float x, float y, void* str, float scale, std::int32_t color, void* a7, void* a8);
std::uint8_t sub_1401bbb00(void* self, void* a2, void* a3, void* fn);
void sub_1401f3c90(void* self, void* a2, void* a3, std::int32_t a4);
std::uint64_t sub_14069b960(void* p, void* vec);
void sub_1403f7ba0(void* obj, void* fns);
void sub_1403fc680(void* obj);
void sub_1401d9050(void* fns);

// functions only referenced by address (std::function managers/invokers,
// devirtualisation checks)
void sub_14026b2c0();
void sub_14026d180();
void sub_140269b30();
void sub_14026d250();
void sub_140269b70();
void sub_14026cb30();
void sub_14024d8a0();
void sub_14024e2a0();
void sub_14024bb80();
void sub_14024bb00();
void sub_14024bbd0();
void sub_14024bbc0();
void sub_14024bc20();
void sub_14024bc10();
void sub_14024bc70();
void sub_14024bc60();
void sub_14024bcc0();
void sub_14024bcb0();
void sub_14024bd50();
void sub_14024bd00();
void sub_14024bd90();
void sub_14024e1e0();
void sub_14024bdd0();
void sub_14024e1f0();
void sub_14080f7a0();
void sub_14080f690();
void sub_140810a20();
void sub_1404b42f0();
void sub_140814a70();
void sub_140816180();
}

namespace gt::world {

namespace {

using gt::enet::RawStdFunction;
using gt::enet::StdFunctionManager;
using gt::inventory::CxxString;

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

inline void* Addr(void (*fn)()) { return reinterpret_cast<void*>(fn); }

// ~std::function (inline): call the manager with __destroy_functor.
inline void DestroyFn(void* f) {
    StdFunctionManager mgr = F<StdFunctionManager>(f, 0x10);
    if (mgr != nullptr) mgr(f, f, 3);
}

// Inline std::function move-assignment of a new local functor:
// swap with a temporary and destroy the old one.
inline void AssignFn(void* fn, std::uint64_t d0, std::uint64_t d1, void (*mgr)(), void (*inv)()) {
    RawStdFunction tmp;
    auto* f = static_cast<RawStdFunction*>(fn);
    tmp.storage[0] = f->storage[0];
    tmp.storage[1] = f->storage[1];
    f->storage[0] = d0;
    f->storage[1] = d1;
    tmp.manager = f->manager;
    tmp.invoker = f->invoker;
    f->manager = reinterpret_cast<StdFunctionManager>(mgr);
    f->invoker = Addr(inv);
    if (tmp.manager != nullptr) tmp.manager(&tmp, &tmp, 3);
}

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* e = sub_140af2120(0x10);
    try {
        sub_140abd5c0(e, msg);
    } catch (...) {
        sub_140af2410(e);
        throw;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// Inline ~basic_string when the object is known to be finished.
inline void StringFree(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

inline std::uint64_t PackXY(float x, float y) {
    float v[2] = {x, y};
    std::uint64_t r;
    std::memcpy(&r, v, 8);
    return r;
}

// Erase a whole std::map subtree (inline _M_erase with node size 0x30).
inline void EraseNodes30(void* node, void (*erase_child)(void*)) {
    while (node != nullptr) {
        erase_child(F<void*>(node, 0x18));
        void* next = F<void*>(node, 0x10);
        sub_140af1ff0(node, 0x30);
        node = next;
    }
}

}  // namespace

// 0x1401d8510: tears down the background owners (+0x998 / +0x9a0 /
// +0x9a8's sub-owner at +0xb98) and resets the background maps.
void sub_1401d8510(void* self) {
    // owner at +0x998 (0x298 bytes)
    void* o = F<void*>(self, 0x998);
    F<void*>(self, 0x998) = nullptr;
    if (o != nullptr) {
        sub_140007050(static_cast<char*>(o) + 0x288);
        sub_140007050(static_cast<char*>(o) + 0x278);
        DestroyFn(static_cast<char*>(o) + 0x258);
        sub_14061faf0(static_cast<char*>(o) + 0x1a0);
        sub_1405cd950(static_cast<char*>(o) + 0x128);
        DestroyFn(static_cast<char*>(o) + 0x108);
        DestroyFn(static_cast<char*>(o) + 0xe8);
        DestroyFn(static_cast<char*>(o) + 0xc8);
        DestroyFn(static_cast<char*>(o) + 0xa8);
        DestroyFn(static_cast<char*>(o) + 0x88);
        DestroyFn(static_cast<char*>(o) + 0x68);
        DestroyFn(static_cast<char*>(o) + 0x48);
        DestroyFn(static_cast<char*>(o) + 0x28);
        sub_140af1ff0(o, 0x298);
    }
    // owner at +0x9a0 (0x668 bytes)
    o = F<void*>(self, 0x9a0);
    F<void*>(self, 0x9a0) = nullptr;
    if (o != nullptr) {
        sub_1402488e0(o);
        sub_140af1ff0(o, 0x668);
    }
    // owner at +0x9a8: release its polymorphic member at +0xb98
    o = F<void*>(self, 0x9a8);
    if (o != nullptr) {
        void* m = F<void*>(o, 0xb98);
        F<void*>(o, 0xb98) = nullptr;
        if (m != nullptr) {
            void* dtor = (*static_cast<void***>(m))[1];
            if (dtor == Addr(&sub_140814a70)) {
                // inlined deleting destructor (0x330 bytes)
                void* c = F<void*>(m, 0x320);
                F<void*>(m, 0x320) = nullptr;
                F<void*>(m, 0x0) = GB_GP(void, 0x140bece40);
                if (c != nullptr) {
                    sub_1408144a0(c);
                    sub_140af1ff0(c, 0x10);
                    c = F<void*>(m, 0x320);
                    if (c != nullptr) {
                        sub_1408144a0(c);
                        sub_140af1ff0(c, 0x10);
                    }
                }
                sub_1403f6690(static_cast<char*>(m) + 0xe0);
                char* buf = F<char*>(m, 0xc8);
                if (buf != nullptr) {
                    std::uint64_t n = static_cast<std::uint64_t>(F<char*>(m, 0xd8) - buf);
                    char* alloc = F<char*>(m, 0xb8);
                    if (F<void*>(alloc, 0x38) != nullptr) {
                        std::uint64_t arg = n;
                        F<void (*)(void*, std::uint64_t*)>(alloc, 0x40)(alloc + 0x28, &arg);
                    }
                    sub_140af1ff0(buf, n);
                }
                void* ctrl = F<void*>(m, 0xc0);
                if (ctrl != nullptr) sub_1400057b0(ctrl);
                sub_140af1ff0(m, 0x330);
            } else if (dtor == Addr(&sub_140816180)) {
                sub_140815d30(m);
                sub_140af1ff0(m, 0x588);
            } else {
                reinterpret_cast<void (*)(void*)>(dtor)(m);
            }
        }
        F<std::int32_t>(o, 0xba0) = 0x17;
        F<std::uint64_t>(o, 0xad0) = 0;
    }

    // std::map at +0x1090 (node size 0x110, two strings per value)
    void* node = F<void*>(self, 0x1098);
    F<std::uint64_t>(self, 0x970) = 0;
    F<std::uint64_t>(self, 0x10b8) = 0;
    while (node != nullptr) {
        char* n = static_cast<char*>(node);
        sub_140248f80(F<void*>(n, 0x18));
        node = F<void*>(n, 0x10);
        if (F<char*>(n, 0x58) != n + 0x68) sub_140af1ff0(F<char*>(n, 0x58), F<std::uint64_t>(n, 0x68) + 1);
        if (F<char*>(n, 0x30) != n + 0x40) sub_140af1ff0(F<char*>(n, 0x30), F<std::uint64_t>(n, 0x40) + 1);
        sub_140af1ff0(n, 0x110);
    }
    auto* h1090 = &F<gt::RbTreeHeader>(self, 0x1090);
    h1090->parent = nullptr;
    h1090->node_count = 0;
    h1090->left = h1090;
    h1090->right = h1090;

    // Default-constructed temporary {map A, map B, map C, uint64, int32 = 1}
    // move-assigned into the block at +0xff0.
    struct Temp {
        gt::RbTreeHeader a;   // rsp+0x58
        std::uint8_t pad_a[8];
        gt::RbTreeHeader b;   // rsp+0x88
        std::uint8_t pad_b[8];
        gt::RbTreeHeader c;   // rsp+0xb8
        std::uint64_t q;      // rsp+0xe0
        std::int32_t d;       // rsp+0xe8
    };
    Temp t;
    std::memset(&t, 0, sizeof(t));
    t.d = 1;
    F<std::uint64_t>(self, 0xfd8) = 0;
    F<std::int32_t>(self, 0xfe0) = 0;
    t.a.left = &t.a;
    t.a.right = &t.a;
    t.b.left = &t.b;
    t.b.right = &t.b;
    t.c.left = &t.c;
    t.c.right = &t.c;

    // map A -> +0xff0
    auto* ha = &F<gt::RbTreeHeader>(self, 0xff0);
    void* root = ha->parent;
    if (root != nullptr) {
        EraseNodes30(root, &sub_140248c20);
        ha->parent = nullptr;
        ha->left = ha;
        ha->right = ha;
        ha->node_count = 0;
        if (t.a.parent != nullptr) {
            ha->parent = t.a.parent;
            ha->color = t.a.color;
            ha->left = t.a.left;
            ha->right = t.a.right;
            F<void*>(t.a.parent, 0x8) = ha;
            ha->node_count = t.a.node_count;
            t.a.node_count = 0;
            t.a.parent = nullptr;
            t.a.left = &t.a;
            t.a.right = &t.a;
        }
    } else {
        ha->node_count = 0;
        ha->left = ha;
        ha->right = ha;
    }

    // map B -> +0x1020
    auto* hb = &F<gt::RbTreeHeader>(self, 0x1020);
    EraseNodes30(hb->parent, &sub_140244010);
    hb->parent = nullptr;
    hb->left = hb;
    hb->right = hb;
    hb->node_count = 0;
    if (t.b.parent != nullptr) {
        void* r = t.b.parent;
        hb->parent = r;
        hb->left = t.b.left;
        hb->color = t.b.color;
        hb->right = t.b.right;
        F<void*>(r, 0x8) = hb;
        hb->node_count = t.b.node_count;
        t.b.node_count = 0;
        t.b.parent = nullptr;
        t.b.left = &t.b;
        t.b.right = &t.b;
    }

    // map C -> +0x1050, then the trailing scalars
    auto* hc = &F<gt::RbTreeHeader>(self, 0x1050);
    EraseNodes30(hc->parent, &sub_140248dd0);
    hc->parent = nullptr;
    hc->left = hc;
    hc->right = hc;
    hc->node_count = 0;
    if (t.c.parent != nullptr) {
        void* r = t.c.parent;
        hc->parent = r;
        hc->left = t.c.left;
        hc->color = t.c.color;
        hc->right = t.c.right;
        F<void*>(r, 0x8) = hc;
        hc->node_count = t.c.node_count;
    }
    F<std::uint64_t>(self, 0x1078) = t.q;
    F<std::int32_t>(self, 0x1080) = t.d;
    // ~Temp (map C was emptied by the compiler-proven move)
    EraseNodes30(t.b.parent, &sub_140244010);
    EraseNodes30(t.a.parent, &sub_140248c20);

    // reset two std::function members
    char* f = static_cast<char*>(self) + 0x8f50;
    if (F<StdFunctionManager>(f, 0x10) != nullptr) {
        F<StdFunctionManager>(f, 0x10)(f, f, 3);
        F<std::uint64_t>(f, 0x10) = 0;
        F<std::uint64_t>(f, 0x18) = 0;
    }
    f = static_cast<char*>(self) + 0x1ee8;
    if (F<StdFunctionManager>(f, 0x10) != nullptr) {
        F<StdFunctionManager>(f, 0x10)(f, f, 3);
        F<std::uint64_t>(f, 0x10) = 0;
        F<std::uint64_t>(f, 0x18) = 0;
    }
}

// 0x1401d8d40: stores `obj` at self+0x9b0 and installs three callbacks
// (std::function members at obj+0x240, +0x260, +0x2e0).
void sub_1401d8d40(void* self, void* obj) {
    F<void*>(self, 0x9b0) = obj;
    auto* cap = static_cast<void**>(sub_140af2030(0x18));
    cap[0] = self;
    cap[1] = obj;
    cap[2] = obj;
    AssignFn(static_cast<char*>(obj) + 0x240, reinterpret_cast<std::uint64_t>(cap), 0, &sub_14026b2c0,
             &sub_14026d180);
    AssignFn(static_cast<char*>(obj) + 0x260, reinterpret_cast<std::uint64_t>(self),
             reinterpret_cast<std::uint64_t>(obj), &sub_140269b30, &sub_14026d250);
    AssignFn(static_cast<char*>(obj) + 0x2e0, reinterpret_cast<std::uint64_t>(self), 0, &sub_140269b70,
             &sub_14026cb30);
}

// 0x1401d8ec0: background particle image surface (loads
// "game/particles.rttex" on first use, caches the surface id at +0x1f08).
void* sub_1401d8ec0(void* self) {
    void* surfaces = F<void*>(self, 0x1900);
    if (surfaces == nullptr) {
        // "background particle image surface: avatar/SDK surface resources unavailable"
        ThrowRuntimeError(GB_GP(const char, 0x140bed060));
    }
    std::uint64_t id = F<std::uint64_t>(self, 0x1f08);
    if (id == 0) {
        CxxString s;
        std::uint64_t cap = 0x14;
        s.ptr = s.buf;
        s.ptr = static_cast<char*>(sub_140ad2550(&s, &cap, 0));
        s.capacity = cap;
        std::memcpy(s.ptr, "game/particles.rttex", 20);
        s.ptr[cap] = 0;
        s.length = cap;
        void* image;
        try {
            image = sub_1401943f0(self, &s);
        } catch (...) {
            sub_140acf650(&s);
            throw;
        }
        StringFree(&s);
        if (image != nullptr) {
            id = sub_14035cbb0(F<void*>(self, 0x1900), image);
            F<std::uint64_t>(self, 0x1f08) = id;
        } else {
            id = F<std::uint64_t>(self, 0x1f08);
        }
        if (id == 0) goto fail;
        surfaces = F<void*>(self, 0x1900);
    }
    {
        void* r = sub_14035d420(surfaces, id);
        if (r != nullptr) return r;
    }
fail:
    // "background particle image surface: game/particles.rttex unavailable"
    ThrowRuntimeError(GB_GP(const char, 0x140bed0b0));
}

// 0x1401d9050: destroys a block of 8 consecutive std::function objects
// (the callback array built by 0x1401dd220), last to first.
void sub_1401d9050(void* fns) {
    for (int i = 7; i >= 0; --i) DestroyFn(static_cast<char*>(fns) + i * 0x20);
}

// 0x1401d9140: is any weather background owner active?
std::uint64_t sub_1401d9140(void* self) {
    void* o = F<void*>(self, 0x9a8);
    if (o != nullptr && F<void*>(o, 0xb98) != nullptr) return 1;
    if (F<void*>(self, 0x998) != nullptr || F<void*>(self, 0x9a0) != nullptr) return 1;
    void* p = F<void*>(self, 0x10b8);
    if (p == nullptr) return 0;
    std::uint8_t b = F<std::uint8_t>(p, 0x18c);
    if (b == 0) return b;
    // "unrecovered weather background audio owner"
    ThrowRuntimeError(GB_GP(const char, 0x140bed0f8));
}

namespace {

// Background audio owner: stop its two sound handles and mark it disabled.
inline void DisableAudioOwner(char* o, std::uintptr_t h0, std::uintptr_t h1, std::uintptr_t flag,
                              std::uintptr_t done) {
    if (F<std::uint8_t>(o, done) != 0) return;
    if (F<std::uint64_t>(o, h0) != 0) {
        void* am = sub_14030d300();
        auto fn = GB_VCALL(void(void*, std::uint64_t), am, 0x30);
        if (reinterpret_cast<void*>(fn) != Addr(&sub_1404b42f0)) fn(am, F<std::uint64_t>(o, h0));
        F<std::uint64_t>(o, h0) = 0;
    }
    if (F<std::uint64_t>(o, h1) != 0) {
        void* am = sub_14030d300();
        auto fn = GB_VCALL(void(void*, std::uint64_t), am, 0x30);
        if (reinterpret_cast<void*>(fn) != Addr(&sub_1404b42f0)) fn(am, F<std::uint64_t>(o, h1));
        F<std::uint64_t>(o, h1) = 0;
    }
    F<std::uint8_t>(o, flag) = 0;
    F<std::uint8_t>(o, done) = 1;
}

}  // namespace

// 0x1401d91f0: disables background audio of whichever weather owner exists.
void sub_1401d91f0(void* self) {
    void* o = F<void*>(self, 0x9a8);
    if (o != nullptr) {
        char* m = F<char*>(o, 0xb98);
        if (m != nullptr) {
            void* fn = (*reinterpret_cast<void***>(m))[0x70 / 8];
            if (fn == Addr(&sub_14080f7a0)) {
                sub_140813480(F<void*>(F<char*>(m, 0x320), 0x8));
                return;
            }
            if (fn == Addr(&sub_14080f690)) {
                sub_140813480(F<void*>(F<char*>(m, 0x580), 0x8));
                return;
            }
            if (fn == Addr(&sub_140810a20)) {
                void* c = F<void*>(m, 0x10);
                std::uint32_t v = F<std::uint32_t>(F<char*>(m, 0x8), 0x10);
                GB_VCALL(void(void*, std::uint32_t), c, 0x180)(c, v);
                return;
            }
            reinterpret_cast<void (*)(void*)>(fn)(m);
            return;
        }
    }
    char* a = F<char*>(self, 0x998);
    if (a != nullptr) {
        DisableAudioOwner(a, 0x230, 0x238, 0x240, 0x24c);
        return;
    }
    char* b = F<char*>(self, 0x9a0);
    if (b == nullptr) {
        // "background audio disable owner unavailable"
        ThrowRuntimeError(GB_GP(const char, 0x140bed128));
    }
    DisableAudioOwner(b, 0x5e0, 0x5e8, 0x5f0, 0x5fc);
}

// 0x1401d94c0: apply a zoom delta (clamped to [min, 8.8]), optionally
// animated, persist it as "zoomSave" and cache the resulting scale.
void sub_1401d94c0(void* self, float delta, std::uint8_t instant) {
    if (!(__builtin_fabsf(delta) <= 3.4028234663852886e+38f)) return;
    std::uint32_t r = sub_1405c3b10();
    float base = sub_14078c940(*GB_G(std::int32_t*, 0x140d099a0), *GB_G(std::int32_t*, 0x140d099b0), r);
    std::int32_t h = *GB_G(std::int32_t*, 0x140d099b0);
    std::int32_t w = *GB_G(std::int32_t*, 0x140d099a0);
    std::uint8_t fixed = F<std::uint8_t>(self, 0x1a84);
    float cur[4];
    sub_1405fac10(cur, F<void*>(self, 0x1a08));
    float lo;
    if (fixed != 0) {
        if ((w == 0x140 && h == 0xf0) || (w == 0xf0 && h == 0x140))
            lo = 0.1f;
        else
            lo = 0.16f;
    } else {
        lo = 0.5f * base;
    }
    float s = cur[0] + delta;
    void* cam = F<void*>(self, 0x1a08);
    float m = (lo > s) ? lo : s;
    float z = (8.8f < m) ? 8.8f : m;
    float vz[2] = {z, z};
    if (instant != 0) {
        float v[2] = {z, z};
        sub_1405face0(cam, v);
    } else {
        float from[2] = {-1.0f, -1.0f};
        sub_1405f3c80(cam, from, vz, 400, 1, 2);
    }
    void* vars = F<void*>(self, 0x1a10);
    if (vars != nullptr) {
        CxxString key;
        key.buf[8] = 0;
        key.ptr = key.buf;
        std::memcpy(key.buf, "zoomSave", 8);
        key.length = 8;
        char* var;
        try {
            var = static_cast<char*>(sub_1405cfad0(vars, &key));
            void* sig = F<void*>(var, 0x40);
            F<std::int32_t>(var, 0x0) = 1;
            F<float>(var, 0x10) = z;
            if (sig != nullptr) sub_140088ca0(F<void*>(sig, 0x8), var);
        } catch (...) {
            sub_140acf650(&key);
            throw;
        }
        StringFree(&key);
    }
    sub_1405fac10(cur, F<void*>(self, 0x1a08));
    F<float>(self, 0x1a80) = cur[0];
}

// 0x1401d9720: world->screen position of a net avatar (map lookup by net id
// at self+0x1b18); uses the avatar's cached position when its state is 6,
// otherwise the centre of the given rectangle.
std::uint64_t sub_1401d9720(void* self, void* ent) {
    float rect[6];
    rect[0] = F<float>(self, 0x1aa0);
    rect[1] = F<float>(self, 0x1aa4);
    rect[2] = F<float>(self, 0x1a80);
    rect[3] = F<float>(self, 0x1a80);
    rect[4] = 0.0f;
    rect[5] = 0.0f;
    void* node = F<void*>(self, 0x1b20);
    if (node != nullptr) {
        char* hdr = static_cast<char*>(self) + 0x1b18;
        std::int32_t key = F<std::int32_t>(ent, 0x20);
        char* best = hdr;
        do {
            if (key <= F<std::int32_t>(node, 0x20)) {
                best = static_cast<char*>(node);
                node = F<void*>(node, 0x10);
            } else {
                node = F<void*>(node, 0x18);
            }
        } while (node != nullptr);
        if (hdr != best && key >= F<std::int32_t>(best, 0x20)) {
            char* av = F<char*>(F<char*>(best, 0x28), 0x12b8);
            if (av != nullptr && F<std::uint8_t>(av, 0x1054) == 6)
                return sub_1407a65a0(rect, F<std::uint64_t>(av, 0x104c));
        }
    }
    float sx = F<float>(ent, 0x30);
    float sy = F<float>(ent, 0x34);
    float px = F<float>(ent, 0x28);
    float py = F<float>(ent, 0x2c);
    return sub_1407a65a0(rect, PackXY(sx * 0.5f + px, sy * 0.5f + py));
}

// 0x1401dbb50: wraps 0x1401da490 and, for stacked items (count > 1, not
// item 1626) draws the stack count next to the item.
std::uint32_t sub_1401dbb50(void* a1, void* a2, void* items, std::uint16_t* tile, std::uint8_t a5, float* pos,
                            void* a7, float a8, float a9, float scale) {
    std::uint32_t ret = sub_1401da490(a1, a2, items, tile, a5, pos, a7, a8, a9, scale);
    if (a5 == 1 || static_cast<std::uint8_t>(ret) == 0) return ret;
    if (F<std::uint8_t>(tile, 0xc) <= 1) return ret;
    if (tile[0] == 0x65a) return ret;
    char* item_tab = F<char*>(items, 0x8);
    if (sub_14073eba0(item_tab + static_cast<std::uint64_t>(tile[0]) * 0x118, 4) == 4) return ret;

    float x;
    float yoff;
    if (pos != nullptr) {
        yoff = 8.0f;
        x = *pos;
    } else {
        void* app = sub_140008d50();
        std::uint32_t t = sub_1405ccfa0(static_cast<std::uint32_t>(F<std::uint8_t>(app, 0x1e4) ^ 1));
        std::uint32_t id10 = static_cast<std::uint32_t>(tile[0]) * 10u;
        std::uint32_t period = id10 % 600u + 1000u;
        std::uint32_t phase = (t + id10) % period;
        float q = static_cast<float>(static_cast<std::int32_t>(phase)) /
                  static_cast<float>(static_cast<std::int32_t>(period));
        double d = static_cast<double>(q) * 3.141592653589793;
        d = d + d;
        float sv = static_cast<float>(sin(d));
        sv = sv + 1.0f;
        sv = sv * 0.5f;
        sv = sv * 3.0f;
        x = sv + 8.0f;
        yoff = 8.0f;
    }
    x = x + F<float>(tile, 0x8);
    x = x - a9;
    x = x * scale;

    void* app = sub_140008d50();
    void* font = sub_14062d9c0(static_cast<char*>(app) + 0x2c0);
    CxxString text;
    sub_14078cfa0(&text, F<char*>(items, 0x8) + static_cast<std::uint64_t>(tile[0]) * 0x118,
                  F<std::uint8_t>(tile, 0xc));
    try {
        float y = yoff + F<float>(tile, 0x4);
        y = y + 7.0f;
        std::uint32_t kind =
            sub_14073eba0(F<char*>(items, 0x8) + static_cast<std::uint64_t>(tile[0]) * 0x118, 4);
        float extra = 0.0f;
        if (kind == 0x40) extra = 3.0f;
        float yy = extra + y;
        yy = yy - a8;
        yy = yy * scale;
        float tscale = scale * 0.3f;
        float fy = static_cast<float>(static_cast<std::int32_t>(yy));
        float fx = static_cast<float>(static_cast<std::int32_t>(x));
        float sx = fx + 1.0f;
        float sy = 1.0f + fy;
        float size[2];
        sub_1405c8140(size, font, &text, tscale);
        sub_1405cbd50(font, sy - size[0], sx, &text, tscale, 0x96, nullptr, nullptr);
        sub_1405c8140(size, font, &text, tscale);
        sub_1405cae20(font, fy - size[0], fx, &text, tscale, -1, nullptr, nullptr);
    } catch (...) {
        sub_140acf650(&text);
        throw;
    }
    sub_140acf650(&text);
    return ret;
}

// 0x1401dbed0: destroys a block of 34 consecutive std::function objects,
// last to first.
void sub_1401dbed0(void* fns) {
    for (int i = 33; i >= 0; --i) DestroyFn(static_cast<char*>(fns) + i * 0x20);
}

// 0x1401dce60: clears the vector at +0x50 (stride 0x70, string at +8), runs
// 0x1401bbb00 with a {a2, a3, a4, self} callback, falls back to 0x1401f3c90
// and notifies the listener at +0x40.
void sub_1401dce60(void* self, void* a2, void* a3, void* a4) {
    char* begin = F<char*>(self, 0x50);
    char* end = F<char*>(self, 0x58);
    if (end != begin) {
        for (char* p = begin; p != end; p += 0x70) {
            if (F<char*>(p, 0x8) != p + 0x18) sub_140af1ff0(F<char*>(p, 0x8), F<std::uint64_t>(p, 0x18) + 1);
        }
        F<char*>(self, 0x58) = begin;
    }
    RawStdFunction fn;
    fn.storage[1] = 0;
    auto* cap = static_cast<void**>(sub_140af2030(0x20));
    cap[0] = a2;
    cap[1] = a3;
    cap[2] = a4;
    cap[3] = self;
    fn.storage[0] = reinterpret_cast<std::uint64_t>(cap);
    fn.manager = reinterpret_cast<StdFunctionManager>(&sub_14024d8a0);
    fn.invoker = Addr(&sub_14024e2a0);
    std::uint8_t ok;
    try {
        ok = sub_1401bbb00(self, a2, a3, &fn);
    } catch (...) {
        if (fn.manager != nullptr) fn.manager(&fn, &fn, 3);
        throw;
    }
    if (fn.manager != nullptr) fn.manager(&fn, &fn, 3);
    if (ok == 0) sub_1401f3c90(self, a2, a3, 0);
    void* l = F<void*>(self, 0x40);
    if (l != nullptr) sub_14069b960(l, static_cast<char*>(self) + 0x50);
}

// 0x1401dcfa0: copy constructor of a 0xf4-byte record (three shared
// counts, two strings, a byte vector and trailing scalars).
void sub_1401dcfa0(void* dst, const void* src) {
    char* d = static_cast<char*>(dst);
    const char* s = static_cast<const char*>(src);
    auto addref = [](void* ctrl) {
        if (ctrl != nullptr &&
            __atomic_fetch_add(reinterpret_cast<std::int32_t*>(static_cast<char*>(ctrl) + 8), 1,
                               __ATOMIC_SEQ_CST) == 0x7fffffff)
            __builtin_trap();
    };
    std::memcpy(d + 0x0, s + 0x0, 4);
    std::memcpy(d + 0x4, s + 0x4, 16);
    std::memcpy(d + 0x14, s + 0x14, 8);
    d[0x1c] = s[0x1c];
    std::memcpy(d + 0x20, s + 0x20, 4);
    std::memcpy(d + 0x28, s + 0x28, 16);
    addref(F<void*>(d, 0x30));
    std::memcpy(d + 0x38, s + 0x38, 16);
    addref(F<void*>(d, 0x40));
    std::memcpy(d + 0x48, s + 0x48, 8);
    void* c3 = *reinterpret_cast<void* const*>(s + 0x50);
    F<void*>(d, 0x50) = c3;
    addref(c3);

    auto release = [d]() {
        if (F<void*>(d, 0x50) != nullptr) sub_1400057b0(F<void*>(d, 0x50));
        if (F<void*>(d, 0x40) != nullptr) sub_1400057b0(F<void*>(d, 0x40));
        if (F<void*>(d, 0x30) != nullptr) sub_1400057b0(F<void*>(d, 0x30));
    };
    std::memcpy(d + 0x58, s + 0x58, 4);
    F<char*>(d, 0x60) = d + 0x70;
    try {
        sub_1400883a0(d + 0x60, *reinterpret_cast<const char* const*>(s + 0x60),
                      *reinterpret_cast<const std::uint64_t*>(s + 0x68));
    } catch (...) {
        release();
        throw;
    }
    F<char*>(d, 0x80) = d + 0x90;
    try {
        sub_1400883a0(d + 0x80, *reinterpret_cast<const char* const*>(s + 0x80),
                      *reinterpret_cast<const std::uint64_t*>(s + 0x88));
    } catch (...) {
        sub_140acf650(d + 0x60);
        release();
        throw;
    }
    std::uint8_t b = static_cast<std::uint8_t>(s[0xa0]);
    std::int64_t n = *reinterpret_cast<char* const*>(s + 0xb0) - *reinterpret_cast<char* const*>(s + 0xa8);
    F<std::uint64_t>(d, 0xa8) = 0;
    F<std::uint64_t>(d, 0xb0) = 0;
    F<std::uint8_t>(d, 0xa0) = b;
    F<std::uint64_t>(d, 0xb8) = 0;
    char* p = nullptr;
    if (n != 0) {
        try {
            p = static_cast<char*>(sub_140af2030(static_cast<std::uint64_t>(n)));
        } catch (...) {
            sub_140acf650(d + 0x80);
            sub_140acf650(d + 0x60);
            release();
            throw;
        }
    }
    F<char*>(d, 0xa8) = p;
    F<char*>(d, 0xb0) = p;
    F<char*>(d, 0xb8) = p + n;
    const char* sb = *reinterpret_cast<char* const*>(s + 0xa8);
    std::int64_t m = *reinterpret_cast<char* const*>(s + 0xb0) - sb;
    if (m > 0) p = static_cast<char*>(std::memcpy(p, sb, static_cast<std::size_t>(m))) + m;
    F<char*>(d, 0xb0) = p;
    d[0xc0] = s[0xc0];
    std::memcpy(d + 0xc2, s + 0xc2, 4);
    std::memcpy(d + 0xc8, s + 0xc8, 4);
    d[0xcc] = s[0xcc];
    std::memcpy(d + 0xd0, s + 0xd0, 8);
    d[0xd8] = s[0xd8];
    std::memcpy(d + 0xdc, s + 0xdc, 8);
    d[0xe4] = s[0xe4];
    std::memcpy(d + 0xe8, s + 0xe8, 8);
    d[0xf0] = s[0xf0];
    std::memcpy(d + 0xf2, s + 0xf2, 2);
}

// 0x1401dd220: lazily creates the weather owner at +0x9a8 (0xbb0 bytes)
// with eight callbacks bound to `self`, returns it.
void* sub_1401dd220(void* self) {
    if (F<void*>(self, 0x9a8) != nullptr) return F<void*>(self, 0x9a8);
    void* obj = sub_140af2030(0xbb0);
    RawStdFunction fns[8];
    static constexpr int kN = 8;
    void (*const mgrs[kN])() = {&sub_14024bb80, &sub_14024bbd0, &sub_14024bc20, &sub_14024bc70,
                                &sub_14024bcc0, &sub_14024bd50, &sub_14024bd90, &sub_14024bdd0};
    void (*const invs[kN])() = {&sub_14024bb00, &sub_14024bbc0, &sub_14024bc10, &sub_14024bc60,
                                &sub_14024bcb0, &sub_14024bd00, &sub_14024e1e0, &sub_14024e1f0};
    for (int i = 0; i < kN; ++i) {
        fns[i].storage[0] = reinterpret_cast<std::uint64_t>(self);
        fns[i].storage[1] = 0;
        fns[i].manager = reinterpret_cast<StdFunctionManager>(mgrs[i]);
        fns[i].invoker = Addr(invs[i]);
    }
    try {
        sub_1403f7ba0(obj, fns);
    } catch (...) {
        sub_1401d9050(fns);
        sub_140af1ff0(obj, 0xbb0);
        throw;
    }
    void* old = F<void*>(self, 0x9a8);
    F<void*>(self, 0x9a8) = obj;
    if (old != nullptr) {
        sub_1403fc680(old);
        sub_140af1ff0(old, 0xbb0);
    }
    for (int i = kN - 1; i >= 0; --i) DestroyFn(&fns[i]);
    return F<void*>(self, 0x9a8);
}

}  // namespace gt::world

GB_HOOK(0x1401d8510, gt::world::sub_1401d8510)
GB_HOOK(0x1401d8d40, gt::world::sub_1401d8d40)
GB_HOOK(0x1401d8ec0, gt::world::sub_1401d8ec0)
GB_HOOK(0x1401d9050, gt::world::sub_1401d9050)
GB_HOOK(0x1401d9140, gt::world::sub_1401d9140)
GB_HOOK(0x1401d91f0, gt::world::sub_1401d91f0)
GB_HOOK(0x1401d94c0, gt::world::sub_1401d94c0)
GB_HOOK(0x1401d9720, gt::world::sub_1401d9720)
GB_HOOK(0x1401dbb50, gt::world::sub_1401dbb50)
GB_HOOK(0x1401dbed0, gt::world::sub_1401dbed0)
GB_HOOK(0x1401dce60, gt::world::sub_1401dce60)
GB_HOOK(0x1401dcfa0, gt::world::sub_1401dcfa0)
GB_HOOK(0x1401dd220, gt::world::sub_1401dd220)
