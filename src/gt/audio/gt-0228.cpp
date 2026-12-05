// Batch gt-0228 (index 227): gt-app audio functions at 0x14030c660..0x140318398.
//
// All functions operate on the audio manager object (vtable 0x140c242b8,
// size 0x178, function-local static singleton returned by 0x14030d300).
// Observed layout (offsets only, names are not known from evidence):
//   +0x008 std::string            +0x030 u32 (current id, compared with an int)
//   +0x040 std::string            +0x060 float  +0x068 u16
//   +0x070 std::string            +0x090 u8     +0x094 float
//   +0x098 std::string            +0x0b8 u32 SDL audio device id
//   +0x0e8 float
//   +0x0f0 std::vector<Entry40>   Entry40: +0 u64 id, +8 ptr, +0x10 shared_ptr
//                                 control block, +0x18 u64, +0x20 u8, +0x21 u8,
//                                 +0x24 float
//   +0x108 std::unordered_map     node 0x40: next, std::string +8, ctrl +0x30,
//                                 value +0x28 compared with a list node's +0x18
//   +0x140 std::string (key copied from +0x008)
//   +0x160 std::list              node 0x48: next, prev, +0x10 A, +0x18 owner,
//                                 +0x20 std::string, +0x40 u8
//
// SDL imports: 0x1409c39d8 SDL_LockAudioDevice, 0x1409c3968
// SDL_UnlockAudioDevice, 0x1409c3ac8 SDL_CloseAudioDevice (import thunks).
//
// Translated from text/chunks/14030c65b.asm (out/cache/text.dis) and the
// ida-full Hex-Rays output; the assembly was authoritative wherever Hex-Rays
// lost xmm/register values across calls (-fipa-ra).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// imports (thunks)
void SDL_LockAudioDevice(std::uint32_t dev);  // SDL_LockAudioDevice
void SDL_UnlockAudioDevice(std::uint32_t dev);  // SDL_UnlockAudioDevice
void SDL_CloseAudioDevice(std::uint32_t dev);  // SDL_CloseAudioDevice
int gb228_memcmp(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");
void* gb228_memset(void* d, int c, std::uint64_t n) __asm__("memset");
void* gb228_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");

// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);                  // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                   // ~logic_error
void sub_140ad2440(void* dst, const void* src);                   // string::_M_assign
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                                    // string::_M_dispose
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
void sub_140ae6750(void* node);                                   // _List_node_base::_M_unhook
int sub_140af2500(void* guard);                                   // __cxa_guard_acquire
void sub_140af2630(void* guard);                                  // __cxa_guard_release
int sub_140001460(void (*fn)());                                  // atexit wrapper
void sub_140077ce0(void* ctrl);                                   // _Sp_counted_base::_M_release_last_use_cold

// original code
void sub_14030bdb0(void* functor, void* b, void* i, float* v);    // lambda invoker
void sub_14030be00(void* functor, std::uint8_t* b, std::uint32_t* i, float* v);  // lambda invoker
void sub_14030c4c0(void* functor, void* str);                     // std::function invoker
void sub_140317dd0(void* functor, std::uint64_t* owner);          // std::function invoker
void sub_140318130(void* functor);                                // std::function invoker
void sub_140315f50();                                             // static object destructor (atexit)
void sub_140316380(void* vec, void* first, void* last);           // vector<Entry40>::_M_erase
void* sub_140317cb0(void* map, void* node);                       // unordered_map erase(node) -> next
}

namespace gt::audio {

namespace {

using Manager = void* (*)(void* dst, void* src, int op);
using Invoker1 = void (*)(void* functor, void* arg);
using Invoker0 = void (*)(void* functor);

struct Str {
    char* p;            // +0x00
    std::uint64_t len;  // +0x08
    union {
        char buf[16];        // +0x10 SSO buffer
        std::uint64_t cap;   // +0x10 capacity when heap-allocated
    };
};
static_assert(sizeof(Str) == 0x20);

struct Fn {
    void* storage[2];  // +0x00
    Manager mgr;       // +0x10
    void* inv;         // +0x18
};
static_assert(sizeof(Fn) == 0x20);

template <typename T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

inline char* P(void* base, std::uintptr_t off) { return static_cast<char*>(base) + off; }

// Inline std::string destructor: delete heap buffer (cap + 1).
inline void StrFree(void* s) {
    char* p = F<char*>(s, 0);
    if (p != P(s, 0x10)) sub_140af1ff0(p, F<std::uint64_t>(s, 0x10) + 1);
}

// Inlined libstdc++ _Sp_counted_base::_M_release.
inline void SpRelease(void* ctrl) {
    if (__atomic_load_n(&F<std::uint64_t>(ctrl, 8), __ATOMIC_RELAXED) == 0x100000001ull) {
        F<std::uint64_t>(ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(&F<std::int32_t>(ctrl, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* e = sub_140af2120(16);
    struct ExGuard {
        void* e;
        ~ExGuard() {
            if (e != nullptr) sub_140af2410(e);
        }
    } g{e};
    sub_140aa5ba0(e, msg);
    g.e = nullptr;
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// Entry40 move-assignment (dst = std::move(*src)) as inlined in the
// remove_if loops; the shared_ptr release happens before the tail fields.
inline void* Entry40MoveSp(char* dst, char* src) {
    F<std::uint64_t>(dst, 0) = F<std::uint64_t>(src, 0);
    std::uint64_t p = F<std::uint64_t>(src, 8);
    std::uint64_t c = F<std::uint64_t>(src, 0x10);
    F<std::uint64_t>(src, 8) = 0;
    F<std::uint64_t>(src, 0x10) = 0;
    void* old = F<void*>(dst, 0x10);
    F<std::uint64_t>(dst, 8) = p;
    F<std::uint64_t>(dst, 0x10) = c;
    return old;
}

// Destroy all Entry40 shared_ptrs in [begin, end).
inline void Entry40ReleaseRange(char* b, char* e) {
    for (char* it = b; it != e; it += 0x28) {
        void* ctrl = F<void*>(it, 0x10);
        if (ctrl != nullptr) SpRelease(ctrl);
    }
}

// unordered_map node loop from before_begin (+0x118).
inline void MapFreeNodes(void* self) {
    char* n = F<char*>(self, 0x118);
    while (n != nullptr) {
        char* cur = n;
        n = F<char*>(cur, 0);
        void* ctrl = F<void*>(cur, 0x30);
        if (ctrl != nullptr) SpRelease(ctrl);
        StrFree(P(cur, 8));
        sub_140af1ff0(cur, 0x40);
    }
}

// The shared body of 0x140315520 / 0x140315930 / 0x140315d40 up to the
// list clear: close device, clear vector, clear map, free list nodes.
inline char* ClearCommon(void* self) {
    if (F<std::uint32_t>(self, 0xb8) != 0) {
        SDL_CloseAudioDevice(F<std::uint32_t>(self, 0xb8));
        F<std::uint32_t>(self, 0xb8) = 0;
    }
    char* vb = F<char*>(self, 0xf0);
    char* ve = F<char*>(self, 0xf8);
    if (vb != ve) {
        Entry40ReleaseRange(vb, ve);
        F<char*>(self, 0xf8) = vb;
    }
    MapFreeNodes(self);
    std::uint64_t bc = F<std::uint64_t>(self, 0x110);
    if (bc != 0 && (bc << 3) != 0) gb228_memset(F<void*>(self, 0x108), 0, bc << 3);
    char* head = P(self, 0x160);
    char* n = F<char*>(self, 0x160);
    F<std::uint64_t>(self, 0x120) = 0;
    F<std::uint64_t>(self, 0x118) = 0;
    while (n != head) {
        char* cur = n;
        n = F<char*>(cur, 0);
        StrFree(P(cur, 0x20));
        sub_140af1ff0(cur, 0x48);
    }
    return head;
}

// Remaining member destruction of the complete-object destructor.
inline void DestroyTail(void* self) {
    F<std::uint64_t>(self, 0x30) = 0;
    StrFree(P(self, 0x140));
    MapFreeNodes(self);  // ~unordered_map after clear() (node list already empty)
    void* buckets = F<void*>(self, 0x108);
    if (buckets != P(self, 0x138)) sub_140af1ff0(buckets, F<std::uint64_t>(self, 0x110) * 8);
    char* ve = F<char*>(self, 0xf8);
    char* vb = F<char*>(self, 0xf0);
    if (ve != vb) {
        Entry40ReleaseRange(vb, ve);
        vb = F<char*>(self, 0xf0);
    }
    if (vb != nullptr) sub_140af1ff0(vb, F<char*>(self, 0x100) - vb);
    StrFree(P(self, 0x98));
    StrFree(P(self, 0x70));
    StrFree(P(self, 0x40));
}

}  // namespace

// 0x14030c660: set float +0x60 (under the audio device lock, also applies
// +0xe8 * value to every entry with flag +0x21 via the lambda 0x14030bdb0).
void SetVolume60(void* self, float value) {
    std::uint32_t dev = F<std::uint32_t>(self, 0xb8);
    if (dev == 0) {
        F<float>(self, 0x60) = value;
        return;
    }
    SDL_LockAudioDevice(dev);
    void* functor[2] = {self, nullptr};
    std::uint32_t dev2 = F<std::uint32_t>(self, 0xb8);
    float scale = F<float>(self, 0xe8);
    if (dev2 == 0) {
        F<float>(self, 0x60) = value;
        return;
    }
    std::uint8_t b;
    std::uint32_t i;
    float v = scale * value;
    sub_14030bdb0(functor, &b, &i, &v);
    F<float>(self, 0x60) = value;
    SDL_UnlockAudioDevice(dev2);
}

// 0x14030c710
void SetVolumeById(void* self, std::int32_t id, float value) {
    std::uint32_t dev = F<std::uint32_t>(self, 0xb8);
    if (dev == 0) {
        if (F<std::int32_t>(self, 0x30) == id) {
            F<float>(self, 0x60) = value;
            return;
        }
        if (id == 0) return;
        if (id == -1) F<float>(self, 0xe8) = value;
        return;
    }
    SDL_LockAudioDevice(dev);
    void* functor[2] = {self, nullptr};
    bool eq = F<std::int32_t>(self, 0x30) == id;
    std::uint32_t dev2 = F<std::uint32_t>(self, 0xb8);
    float v60 = F<float>(self, 0x60);
    float ve8 = F<float>(self, 0xe8);
    if (eq) {
        if (dev2 == 0) {
            F<float>(self, 0x60) = value;
            return;
        }
        std::uint8_t b = 1;
        std::uint32_t i = 0;
        float v = ve8 * value;
        sub_14030be00(functor, &b, &i, &v);
        F<float>(self, 0x60) = value;
        F<float>(self, 0xe8) = ve8;
        SDL_UnlockAudioDevice(dev2);
        return;
    }
    if (id == 0) {
        if (dev2 != 0) SDL_UnlockAudioDevice(dev2);
        return;
    }
    if (id == -1) {
        if (dev2 == 0) {
            F<float>(self, 0xe8) = value;
            return;
        }
        std::uint8_t b = 1;
        std::uint32_t i = 0;
        float v = v60 * value;
        sub_14030be00(functor, &b, &i, &v);
        F<float>(self, 0x60) = v60;
        F<float>(self, 0xe8) = value;
        SDL_UnlockAudioDevice(dev2);
        return;
    }
    if (dev2 == 0) return;
    char* it = F<char*>(self, 0xf0);
    char* end = F<char*>(self, 0xf8);
    if (it != end) {
        float v = value * ve8;
        std::uint64_t key = static_cast<std::uint32_t>(id);
        do {
            if (F<std::uint64_t>(it, 0) == key) F<float>(it, 0x24) = v;
            it += 0x28;
        } while (end != it);
        F<float>(self, 0x60) = v60;
        F<float>(self, 0xe8) = ve8;
    }
    SDL_UnlockAudioDevice(dev2);
}

// 0x14030c8e0: purge the sound cache list (+0x160).  a2/a3 are bools.
void KillSoundCache(void* self, std::uint8_t a2, std::uint8_t a3) {
    std::uint32_t dev = F<std::uint32_t>(self, 0xb8);
    if (dev != 0) {
        SDL_LockAudioDevice(dev);
        dev = F<std::uint32_t>(self, 0xb8);
    }
    sub_140ad2440(P(self, 0x140), P(self, 8));

    struct Fns {
        Fn f[6];
        std::uint32_t dev;
        ~Fns() {
            for (int k = 5; k >= 0; --k) {
                if (f[k].mgr != nullptr) f[k].mgr(&f[k], &f[k], 3);
            }
            if (dev != 0) SDL_UnlockAudioDevice(dev);
        }
    } fns;
    Fn* f = fns.f;
    f[0].storage[0] = nullptr;
    f[0].storage[1] = nullptr;
    f[0].mgr = GB_G(Manager, 0x140c243f0);
    f[0].inv = reinterpret_cast<void*>(&sub_14030c4c0);
    f[1].storage[0] = self;
    f[1].storage[1] = nullptr;
    f[1].mgr = GB_G(Manager, 0x140c243f8);
    f[1].inv = reinterpret_cast<void*>(&sub_140317dd0);
    f[2].storage[0] = self;
    f[2].storage[1] = nullptr;
    f[2].mgr = GB_G(Manager, 0x140c24400);
    f[2].inv = reinterpret_cast<void*>(&sub_140318130);
    for (int k = 3; k < 6; ++k) {
        f[k].storage[0] = nullptr;
        f[k].storage[1] = nullptr;
        f[k].mgr = nullptr;
        f[k].inv = nullptr;
    }
    fns.dev = dev;

    {
        Str tmp;
        tmp.p = tmp.buf;
        std::uint64_t n = 19;
        tmp.p = static_cast<char*>(sub_140ad2550(&tmp, &n, 0));
        tmp.cap = n;
        __builtin_memcpy(tmp.p, "Killing sound cache", 19);
        tmp.p[n] = 0;
        tmp.len = n;
        if (f[0].mgr == nullptr) sub_140b99cb0();
        struct StrGuard {
            Str* s;
            ~StrGuard() {
                if (s != nullptr) sub_140acf650(s);
            }
        } sg{&tmp};
        reinterpret_cast<Invoker1>(f[0].inv)(&f[0], &tmp);
        sg.s = nullptr;
        if (tmp.p != tmp.buf) sub_140af1ff0(tmp.p, tmp.cap + 1);
    }

    char* head = P(self, 0x160);
    char* node = F<char*>(self, 0x160);
    // Erases one list node with the destruction callbacks; returns next.
    auto erase_node = [&](char* nd, std::uint64_t owner) -> char* {
        if (f[1].mgr == nullptr) ThrowLogicError(GB_GP(const char, 0x140c237f0));
        std::uint64_t a = owner;
        reinterpret_cast<Invoker1>(f[1].inv)(&f[1], &a);
        if (f[3].mgr != nullptr) {
            std::uint64_t b = F<std::uint64_t>(nd, 0x18);
            reinterpret_cast<Invoker1>(f[3].inv)(&f[3], &b);
        }
        std::uint64_t val = F<std::uint64_t>(nd, 0x10);
        if (f[4].mgr != nullptr) {
            std::uint64_t c = val;
            reinterpret_cast<Invoker1>(f[4].inv)(&f[4], &c);
        }
        char* next = F<char*>(nd, 0);
        F<std::uint64_t>(self, 0x170) -= 1;
        sub_140ae6750(nd);
        StrFree(P(nd, 0x20));
        sub_140af1ff0(nd, 0x48);
        if (f[5].mgr != nullptr) {
            std::uint64_t d = val;
            reinterpret_cast<Invoker1>(f[5].inv)(&f[5], &d);
        }
        return next;
    };

    if (node != head) {
        if (a3 != 0 && a2 != 0) {
            for (;;) {
                std::uint64_t owner = F<std::uint64_t>(node, 0x18);
                char* next;
                if (owner != 0) {
                    next = erase_node(node, owner);
                } else {
                    std::uint64_t val = F<std::uint64_t>(node, 0x10);
                    if (f[4].mgr != nullptr) {
                        std::uint64_t c = val;
                        reinterpret_cast<Invoker1>(f[4].inv)(&f[4], &c);
                    }
                    next = F<char*>(node, 0);
                    F<std::uint64_t>(self, 0x170) -= 1;
                    sub_140ae6750(node);
                    StrFree(P(node, 0x20));
                    sub_140af1ff0(node, 0x48);
                    if (f[5].mgr != nullptr) {
                        std::uint64_t d = val;
                        reinterpret_cast<Invoker1>(f[5].inv)(&f[5], &d);
                    }
                }
                if (next == head) break;
                node = next;
            }
            goto music_stop;
        }
        for (;;) {
            std::uint64_t owner = F<std::uint64_t>(node, 0x18);
            if (owner == 0) ThrowLogicError(GB_GP(const char, 0x140c237c8));
            bool erase;
            if (a3 == 0) {
                while (F<std::uint8_t>(node, 0x40) != 0) {
                    node = F<char*>(node, 0);
                    if (node == head) goto list_done;
                    owner = F<std::uint64_t>(node, 0x18);
                    if (owner == 0) ThrowLogicError(GB_GP(const char, 0x140c237c8));
                }
                if (a2 != 0) {
                    erase = true;
                    goto decided;
                }
            }
            {
                std::uint64_t len = F<std::uint64_t>(node, 0x28);
                if (F<std::uint64_t>(self, 0x148) != len) {
                    erase = true;
                } else if (len == 0) {
                    erase = false;
                } else {
                    erase = gb228_memcmp(F<void*>(node, 0x20), F<void*>(self, 0x140), len) != 0;
                }
            }
        decided:
            if (erase)
                node = erase_node(node, owner);
            else
                node = F<char*>(node, 0);
            if (node == head) break;
        }
    }
list_done:
    if (a2 != 0) {
    music_stop:
        if (f[2].mgr == nullptr) ThrowLogicError(GB_GP(const char, 0x140c23814));
        reinterpret_cast<Invoker0>(f[2].inv)(&f[2]);
    }
}

// 0x14030d300: function-local static singleton (inlined constructor).
void* AudioManagerInstance() {
    void* const obj = GB_GP(void, 0x140dee920);
    if (__atomic_load_n(GB_GP(std::uint8_t, 0x140dee900), __ATOMIC_ACQUIRE) != 0 ||
        sub_140af2500(GB_GP(void, 0x140dee900)) == 0)
        return obj;
    F<std::uint64_t>(obj, 0xc0) = 0;
    F<std::uint64_t>(obj, 0xc8) = 0;
    F<char*>(obj, 0x40) = P(obj, 0x50);
    F<std::uint64_t>(obj, 0xd0) = 0;
    F<std::uint64_t>(obj, 0xd8) = 0;
    F<std::uint64_t>(obj, 0xf0) = 0;
    F<std::uint64_t>(obj, 0xf8) = 0;
    F<char*>(obj, 0x70) = P(obj, 0x80);
    F<std::uint64_t>(obj, 0x100) = 0;
    F<char*>(obj, 0x108) = P(obj, 0x138);
    F<char*>(obj, 0x98) = P(obj, 0xa8);
    F<std::uint16_t>(obj, 0x28) = 0x101;
    F<std::uint16_t>(obj, 0x68) = 0x101;
    F<std::uint64_t>(obj, 0x60) = 0x3f8000003f800000ull;
    F<float>(obj, 0x94) = 1.0f;
    F<void*>(obj, 0) = GB_GP(void, 0x140c242b8);
    F<char*>(obj, 8) = P(obj, 0x18);
    F<float>(obj, 0xe8) = 1.0f;
    F<float>(obj, 0x128) = 1.0f;
    F<std::uint8_t>(obj, 0x18) = 0;
    F<std::uint64_t>(obj, 0x10) = 0;
    F<std::uint8_t>(obj, 0x50) = 0;
    F<std::uint64_t>(obj, 0x48) = 0;
    F<std::uint8_t>(obj, 0x80) = 0;
    F<std::uint64_t>(obj, 0x78) = 0;
    F<std::uint8_t>(obj, 0xa8) = 0;
    F<std::uint64_t>(obj, 0xa0) = 0;
    F<std::uint64_t>(obj, 0x30) = 0;
    F<std::uint8_t>(obj, 0x38) = 0;
    F<std::uint32_t>(obj, 0xb8) = 0;
    F<std::uint64_t>(obj, 0xe0) = 1;
    F<std::uint64_t>(obj, 0x110) = 1;
    F<std::uint64_t>(obj, 0x118) = 0;
    F<std::uint64_t>(obj, 0x120) = 0;
    F<std::uint64_t>(obj, 0x130) = 0;
    F<std::uint64_t>(obj, 0x138) = 0;
    F<char*>(obj, 0x140) = P(obj, 0x150);
    F<std::uint8_t>(obj, 0x150) = 0;
    F<char*>(obj, 0x160) = P(obj, 0x160);
    F<char*>(obj, 0x168) = P(obj, 0x160);
    F<std::uint64_t>(obj, 0x148) = 0;
    F<std::uint64_t>(obj, 0x170) = 0;
    F<std::uint8_t>(obj, 0x90) = 1;
    sub_140001460(&sub_140315f50);
    sub_140af2630(GB_GP(void, 0x140dee900));
    return obj;
}

// 0x14030d510: std::vector<float>::_M_realloc_append(const float&).
void VectorFloatReallocAppend(void* vec, const float* value) {
    char* old = F<char*>(vec, 0);
    std::int64_t bytes = F<char*>(vec, 8) - old;
    std::int64_t n = bytes >> 2;
    const std::uint64_t kMax = 0x1fffffffffffffffull;
    if (static_cast<std::uint64_t>(n) == kMax) sub_140b99a30(GB_GP(const char, 0x140c23831));
    std::uint64_t grow = n != 0 ? static_cast<std::uint64_t>(n) : 1;
    std::uint64_t len = static_cast<std::uint64_t>(n) + grow;
    if (len > kMax) len = kMax;
    std::uint64_t cap_bytes = len * 4;
    char* mem = static_cast<char*>(sub_140af2030(cap_bytes));
    F<float>(mem, static_cast<std::uintptr_t>(bytes)) = *value;
    if (bytes != 0) gb228_memcpy(mem, old, static_cast<std::uint64_t>(bytes));
    char* finish = mem + bytes + 4;
    if (old != nullptr) sub_140af1ff0(old, F<char*>(vec, 0x10) - old);
    F<char*>(vec, 0) = mem;
    F<char*>(vec, 8) = finish;
    F<char*>(vec, 0x10) = mem + cap_bytes;
}

// 0x140315520: complete-object destructor.
void AudioManager_Dtor(void* self) {
    F<void*>(self, 0) = GB_GP(void, 0x140c242b8);
    ClearCommon(self);
    DestroyTail(self);
    StrFree(P(self, 8));
}

// 0x140315930: deleting destructor.
void AudioManager_DeletingDtor(void* self) {
    F<void*>(self, 0) = GB_GP(void, 0x140c242b8);
    ClearCommon(self);
    DestroyTail(self);
    StrFree(P(self, 8));
    sub_140af1ff0(self, 0x178);
}

// 0x140315d40: shut down the device and clear all containers.
void AudioManager_Clear(void* self) {
    char* head = ClearCommon(self);
    F<char*>(self, 0x168) = head;
    F<char*>(self, 0x160) = head;
    F<std::uint64_t>(self, 0x170) = 0;
    F<std::uint64_t>(self, 0x30) = 0;
}

// 0x140316510: remove every Entry40 with the given id (std::remove + erase)
// under the device lock.
void RemoveEntriesById(void* self, std::uint64_t id) {
    if (F<std::uint32_t>(self, 0xb8) == 0) return;
    SDL_LockAudioDevice(F<std::uint32_t>(self, 0xb8));
    char* end = F<char*>(self, 0xf8);
    char* first = F<char*>(self, 0xf0);
    while (first != end && F<std::uint64_t>(first, 0) != id) first += 0x28;
    if (first != end) {
        for (char* it = first + 0x28; it != end; it += 0x28) {
            if (F<std::uint64_t>(it, 0) == id) continue;
            void* old = Entry40MoveSp(first, it);
            if (old != nullptr) SpRelease(old);
            std::uint64_t q = F<std::uint64_t>(it, 0x18);
            float fl = F<float>(it, 0x24);
            first += 0x28;
            F<std::uint64_t>(first, -0x10) = q;
            std::uint16_t w = F<std::uint16_t>(it, 0x20);
            F<float>(first, -4) = fl;
            F<std::uint16_t>(first, -8) = w;
        }
    }
    sub_140316380(P(self, 0xf0), first, end);
    SDL_UnlockAudioDevice(F<std::uint32_t>(self, 0xb8));
}

// 0x140318130: std::function invoker (lambda capturing the manager, used as
// the third callback of 0x14030c8e0): drop entries with flag +0x21 and map
// nodes whose value is not referenced by a list node.
void PruneEntries(void* const* functor) {
    void* self = functor[0];
    char* end = F<char*>(self, 0xf8);
    char* first = F<char*>(self, 0xf0);
    while (first != end && F<std::uint8_t>(first, 0x21) == 0) first += 0x28;
    if (first != end) {
        for (char* it = first + 0x28; it != end; it += 0x28) {
            if (F<std::uint8_t>(it, 0x21) != 0) continue;
            void* old = Entry40MoveSp(first, it);
            if (old != nullptr) SpRelease(old);
            std::uint8_t b21 = F<std::uint8_t>(it, 0x21);
            std::uint64_t q = F<std::uint64_t>(it, 0x18);
            float fl = F<float>(it, 0x24);
            first += 0x28;
            F<std::uint64_t>(first, -0x10) = q;
            std::uint8_t b20 = F<std::uint8_t>(it, 0x20);
            F<std::uint8_t>(first, -7) = b21;
            F<std::uint8_t>(first, -8) = b20;
            F<float>(first, -4) = fl;
        }
    }
    sub_140316380(P(self, 0xf0), first, end);
    self = functor[0];
    char* n = F<char*>(self, 0x118);
    while (n != nullptr) {
        char* lhead = P(self, 0x160);
        char* ln = F<char*>(self, 0x160);
        bool found = false;
        if (ln != lhead) {
            std::uint64_t key = F<std::uint64_t>(n, 0x28);
            while (F<std::uint64_t>(ln, 0x18) != key) {
                ln = F<char*>(ln, 0);
                if (ln == lhead) break;
            }
            found = ln != lhead;
        }
        if (found) {
            n = F<char*>(n, 0);
        } else {
            n = static_cast<char*>(sub_140317cb0(P(self, 0x108), n));
            self = functor[0];
        }
    }
}

}  // namespace gt::audio

GB_HOOK(0x14030c660, gt::audio::SetVolume60)
GB_HOOK(0x14030c710, gt::audio::SetVolumeById)
GB_HOOK(0x14030c8e0, gt::audio::KillSoundCache)
GB_HOOK(0x14030d300, gt::audio::AudioManagerInstance)
GB_HOOK(0x14030d510, gt::audio::VectorFloatReallocAppend)
GB_HOOK(0x140315520, gt::audio::AudioManager_Dtor)
GB_HOOK(0x140315930, gt::audio::AudioManager_DeletingDtor)
GB_HOOK(0x140315d40, gt::audio::AudioManager_Clear)
GB_HOOK(0x140316510, gt::audio::RemoveEntriesById)
GB_HOOK(0x140318130, gt::audio::PruneEntries)
