// Batch gt-0274 (work/batches.json index 273), part C: timed reconnect
// harness, TrackHandler lookup, challenge-board static destructor.
//
//  * 0x1403ee610  "Native timed reconnect" phase machine (jump table 0x140c42074).
//  * 0x1403ef3f0  invoker: TrackHandler dynamic callback lookup in the
//                 map<string, vector<u64>> at owner+0x298; throws
//                 logic_error("TrackHandler dynamic callback unavailable: " + key).
//  * 0x1403ef6e0  atexit destructor of the challenge-board UI static
//                 (0x140def200..0x140def280) registered by 0x1403ec360.
//
// Translated from the objdump listing (out/cache/text.dis).
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <new>

namespace std {
[[noreturn]] void __throw_length_error(const char*) __asm__("sub_140b99a30");
}

#include <string>
#include <utility>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140aa5c90(void* e, const void* what);                    // std::logic_error(const std::string&)
void sub_140aa5e20(void* e);                                      // ~logic_error
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
void sub_140085a30(void* out, const char* l, const void* r);      // operator+(const char*, const string&)
void sub_140acf650(void* str);                                    // string::_M_dispose
void sub_140ac0260(void* ofs, const char* path, std::uint32_t mode);  // ofstream(const char*, openmode)
void sub_140ac0ba0(void* ofs);                                    // ~ofstream
void sub_140abdbf0(void* ifs, const char* path, std::uint32_t mode);  // ifstream(const char*, openmode)
void sub_140abe600(void* ifs);                                    // ~ifstream
void* sub_140aef060(void* os, const char* s);                     // operator<<(ostream&, const char*)
std::uint64_t sub_1405c0d60(const char* fmt, ...);                // failure logger
std::uint64_t sub_140305160(const char* fmt, ...);                // self-test logger
void sub_1402ce470(void* p);
void sub_1402ce540(void* p);
void sub_1402ce100(float* out, void* p);
void sub_140061ac0(void* app, float x, float y);
void sub_1400ed0b0(void* app, float x, float y);
void sub_1405fae20(void* p);
void sub_14018e7f0(void* p, std::uint32_t key);
void sub_14018e5a0(void* p, void* s);
bool sub_140089620(void* a, void* b);
bool sub_1402f7730(void* p);
bool sub_140204250(void* a, void* b);
std::int32_t sub_140049260(void* app);
void sub_1400888e0(void* body, void* gc_lock);                    // connection_body::dec_slot_refcount
void sub_140001a90(void* counted);                                // sp_counted_base::release
void sub_1400b61f0(void* node);                                   // _Rb_tree::_M_erase
}

namespace gt::ui {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

template <class T>
inline T& F(void* base, i64 off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

// std::map<int, Actor>::find on the tree with header at base+0xed78 (key at node+0x20).
inline char* FindActor(char* a1, i32 key) {
    char* header = a1 + 0xed78;
    char* x = F<char*>(a1, 0xed80);
    char* y = header;
    while (x != nullptr) {
        if (key > F<i32>(x, 0x20)) {
            x = F<char*>(x, 0x18);
        } else {
            y = x;
            x = F<char*>(x, 0x10);
        }
    }
    return y;
}

inline bool TileIs2(char* a1, u32 idx) {
    return F<u16>(F<char*>(a1, 0xec98), static_cast<i64>(static_cast<u64>(idx) * 0xf8) + 0x14) == 2;
}

// libstdc++ basic_string::compare result for (a, la) vs (b, lb).
inline i32 StrCompare(const char* a, u64 la, const char* b, u64 lb) {
    u64 n = la <= lb ? la : lb;
    if (n != 0) {
        i32 c = std::memcmp(a, b, n);
        if (c != 0) return c;
    }
    i64 d = static_cast<i64>(la - lb);
    if (d > 0x7fffffff) return 0x7fffffff;
    if (d < -0x7fffffffll - 1) return -0x7fffffff - 1;
    return static_cast<i32>(d);
}

}  // namespace

// 0x1403ee610: timed reconnect phase machine.
i32 TimedReconnectStep(char* a1) {
    const char* kFmt = GB_GP(const char, 0x140c41dc8);  // "Native timed reconnect phase%u: %s"
    u32 now = F<u32>(a1, 0x1cc);
    u32 dt = now - F<u32>(a1, 0xa58);
    u32 phase = F<u32>(a1, 0xa54);
    if (dt > 0x61a8) {
        sub_1405c0d60(kFmt, phase, GB_GP(const char, 0x140c41d98));
        return -1;
    }
    switch (phase) {
        case 1:
            sub_1402ce470(a1 + 0xc038);
            F<u32>(a1, 0xa58) = now;
            F<u32>(a1, 0xa54) = 2;
            return 0;
        case 2:
            if (dt > 0x289) {
                if (F<i32>(a1, 0xebe8) != 0x12) {
                    float p[2];
                    sub_1402ce100(p, a1 + 0xc038);
                    float x = p[0];
                    float y = p[1];
                    sub_140061ac0(a1, x, y);
                    sub_1400ed0b0(a1, x, y);
                }
                F<u32>(a1, 0xa54) = 3;
                F<u32>(a1, 0xa58) = now;
            }
            return 0;
        case 3:
            if (dt <= 0xf9) return 0;
            if (F<i32>(a1, 0xebe8) == 0x12) {
                sub_1402ce540(a1 + 0xc038);
                F<u32>(a1, 0xa58) = now;
                F<u32>(a1, 0xa54) = 4;
                return 0;
            }
            sub_1405c0d60(kFmt, 3u, GB_GP(const char, 0x140c41deb));  // "real Fist quickslot selection"
            return -1;
        case 4: {
            if (dt <= 0x289) return 0;
            const char* ready = getenv(GB_GP(const char, 0x140c41e09));   // "GT_VERIFY_REPLY_READY_FILE"
            const char* paused = getenv(GB_GP(const char, 0x140c41e24));  // "GT_VERIFY_REPLY_PAUSED_FILE"
            if (ready == nullptr || paused == nullptr) {
                sub_1405c0d60(kFmt, F<u32>(a1, 0xa54), GB_GP(const char, 0x140c41e40));
                return -1;
            }
            alignas(16) unsigned char fs[0x1f8];
            sub_140ac0260(fs, ready, 0x10);
            try {
                sub_140aef060(fs, GB_GP(const char, 0x140c41e65));  // "actual Fist selected\n"
            } catch (...) {
                sub_140ac0ba0(fs);
                throw;
            }
            sub_140ac0ba0(fs);
            sub_140abdbf0(fs, paused, 8);
            i32 ret;
            try {
                u32 st = F<u32>(fs, 0x100) & 5;
                ret = static_cast<i32>(st);
                if (st != 0) {
                    ret = 0;
                } else if (now - F<u32>(a1, 0xa58) > 0x4e1) {
                    char* y = nullptr;
                    i32 key = 0;
                    if (F<char*>(a1, 0xed80) != nullptr) {
                        key = F<i32>(a1, 0xedb8);
                        y = FindActor(a1, key);
                    }
                    if (y == nullptr || y == a1 + 0xed78 || F<i32>(y, 0x20) > key) {
                        sub_1405c0d60(kFmt, F<u32>(a1, 0xa54), GB_GP(const char, 0x140c41e80));
                        ret = -1;
                    } else {
                        float half = GB_G(float, 0x140c43790);   // 0.5f
                        float inv = GB_G(float, 0x140c43850);    // 0.03125f
                        u32 w = F<u32>(a1, 0xec68);
                        i64 fx = static_cast<i64>((half * F<float>(y, 0x58) + F<float>(y, 0x50)) * inv);
                        i64 fy = static_cast<i64>(
                            (F<float>(y, 0x54) + F<float>(y, 0x5c) - GB_G(float, 0x140c43794)) * inv);
                        u32 x = static_cast<u32>(fx);
                        u32 ty = static_cast<u32>(fy) + 1;
                        u64 tx = x;  // r11
                        bool hit = false;
                        bool probe = true;  // reach the (tx, ty) check at 0x1403eebb0
                        u32 xp = x + 1;
                        if (static_cast<i32>(xp) >= 0 && xp < w && ty < F<u32>(a1, 0xec6c) &&
                            TileIs2(a1, w * ty + xp)) {
                            tx = xp;
                        } else if (static_cast<i32>(xp) >= 0) {
                            u32 xm = x - 1;
                            if (static_cast<i32>(xm) < 0) {
                                if (x != 0) tx = 0xffffffffull;
                            } else if (xm < w) {
                                if (ty < F<u32>(a1, 0xec6c)) {
                                    if (TileIs2(a1, w * ty + xm)) tx = xm;
                                } else if (x >= w) {
                                    probe = false;
                                }
                            }
                        }
                        if (probe && ty < F<u32>(a1, 0xec6c) && TileIs2(a1, w * ty + static_cast<u32>(tx)))
                            hit = true;
                        if (!hit) {
                            sub_1405c0d60(kFmt, F<u32>(a1, 0xa54), GB_GP(const char, 0x140c41eb0));
                            ret = -1;
                        } else {
                            float k = GB_G(float, 0x140c43834);    // 32.0f
                            float c = GB_G(float, 0x140c43854);    // 16.0f
                            float s = F<float>(a1, 0x3ca0);
                            float fyy = static_cast<float>(static_cast<i64>(static_cast<u64>(ty)));
                            float fxx = static_cast<float>(static_cast<i64>(tx));
                            float wy = fyy * k;
                            float wx = k * fxx;
                            wy = wy + c;
                            wy = wy - F<float>(a1, 0x3cc4);
                            wx = wx + c;
                            wx = wx - F<float>(a1, 0x3cc0);
                            wy = wy * s;
                            wx = wx * s;
                            sub_140061ac0(a1, wx, wy);
                            float m = GB_G(float, 0x140c43858);    // -100.0f
                            sub_1400ed0b0(a1, m, m);
                            F<u32>(a1, 0xa54) = 5;
                            F<u32>(a1, 0xa58) = now;
                        }
                    }
                }
            } catch (...) {
                sub_140abe600(fs);
                throw;
            }
            sub_140abe600(fs);
            return ret;
        }
        case 5:
            if (F<u32>(a1, 0xe5b8) == 0) return 0;
            if (F<u32>(a1, 0xedc0) != 0) {
                sub_1405c0d60(kFmt, 5u, GB_GP(const char, 0x140c41ed8));
                return -1;
            }
            F<u32>(a1, 0xa54) = 6;
            F<u32>(a1, 0xa58) = now;
            return 0;
        case 6: {
            if (F<i32>(a1, 0xe08) != 5 || F<void*>(a1, 0x110a8) == nullptr || F<u8>(a1, 0x1125c) != 0 ||
                dt <= 0x289)
                return 0;
            void* p = F<void*>(a1, 0x11118);
            char* r14 = a1 + 0x11020;
            if (p != nullptr) sub_1405fae20(p);
            for (u32 i = 0x40; i != 0; --i) sub_14018e7f0(r14, 8);
            sub_14018e5a0(r14, a1 + 0xa60);
            sub_14018e7f0(r14, 0xd);
            F<u32>(a1, 0xa58) = now;
            F<u32>(a1, 0xd2fc) = 0;
            F<u32>(a1, 0xa54) = 7;
            return 0;
        }
        case 7: {
            if (F<i32>(a1, 0xe08) != 6 || F<u8>(a1, 0xedbc) == 0 || F<char*>(a1, 0xed80) == nullptr) return 0;
            i32 key = F<i32>(a1, 0xedb8);
            char* y = FindActor(a1, key);
            if (y == a1 + 0xed78 || key < F<i32>(y, 0x20) || dt <= 0x4af) return 0;
            if (!sub_140089620(a1 + 0xec78, a1 + 0xa60)) {
                sub_1405c0d60(kFmt, 7u, GB_GP(const char, 0x140c41f08));
                return -1;
            }
            if (F<u32>(a1, 0xa5c) >= F<u32>(a1, 0xf150)) {
                sub_1405c0d60(kFmt, 7u, GB_GP(const char, 0x140c41f30));
                return -1;
            }
            u32 ph = phase;
            if (F<u32>(a1, 0xedc0) == 0 && F<u8>(a1, 0xc973) == 0) {
                if (!sub_1402f7730(a1 + 0xc778)) {
                    if (!sub_140204250(a1 + 0x2220, a1 + 0xec30)) {
                        sub_1405c0d60(kFmt, F<u32>(a1, 0xa54), GB_GP(const char, 0x140c41f88));
                        return -1;
                    }
                    F<u32>(a1, 0xd2b8) = 3;
                    i32 r = sub_140049260(a1);
                    if (r <= 0) return r;
                    sub_140305160(GB_GP(const char, 0x140c41fb8));
                    u32 v = F<u32>(a1, 0xa80);
                    F<u32>(a1, 0xd2b8) = 3;
                    F<u32>(a1, 0xd2f0) = 0;
                    F<u32>(a1, 0xd2bc) = v;
                    F<u32>(a1, 0xa54) = 8;
                    F<u32>(a1, 0xa58) = now;
                    return 1;
                }
                ph = F<u32>(a1, 0xa54);
            }
            sub_1405c0d60(kFmt, ph, GB_GP(const char, 0x140c41f60));  // "reply warning survived actual rejoin"
            return -1;
        }
        default:
            return 1;
    }
}

// 0x1403ef3f0: invoker (sret std::string, functor = {owner}, const std::string& key).
std::string* TrackHandlerLookup(std::string* result, void** functor, const std::string* key) {
    char* o = static_cast<char*>(*functor);
    char* header = o + 0x298;
    char* x = F<char*>(o, 0x2a0);
    const char* kd = key->data();
    u64 kl = key->size();
    char* y = header;
    bool found = false;
    if (x != nullptr) {
        while (x != nullptr) {
            if (StrCompare(F<const char*>(x, 0x20), F<u64>(x, 0x28), kd, kl) >= 0) {
                y = x;
                x = F<char*>(x, 0x10);
            } else {
                x = F<char*>(x, 0x18);
            }
        }
        if (y != header && StrCompare(kd, kl, F<const char*>(y, 0x20), F<u64>(y, 0x28)) >= 0 &&
            F<char*>(y, 0x40) != F<char*>(y, 0x48))
            found = true;
    }
    if (!found) {
        void* e = sub_140af2120(0x10);
        {
            struct FreeOnThrow {
                void* e;
                ~FreeOnThrow() {
                    if (e) sub_140af2410(e);
                }
            } guard{e};
            alignas(8) unsigned char msg[32];
            sub_140085a30(msg, GB_GP(const char, 0x140c42100), key);  // "TrackHandler dynamic callback unavailable: "
            struct Dispose {
                void* s;
                ~Dispose() { sub_140acf650(s); }
            } d{msg};
            sub_140aa5c90(e, msg);
            guard.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    new (result) std::string();
    try {
        char* it = F<char*>(y, 0x40);
        char* end = F<char*>(y, 0x48);
        for (; it != end; it += 8) {
            u32 id = F<u32>(it, 4);
            if (F<void*>(o, 0x268) == nullptr) sub_140b99cb0();
            alignas(8) unsigned char raw[32];
            F<void (*)(void*, void*, u32*)>(o, 0x270)(raw, o + 0x258, &id);
            std::string& tmp = *reinterpret_cast<std::string*>(raw);
            *result = std::move(tmp);
            tmp.~basic_string();
        }
    } catch (...) {
        result->~basic_string();
        throw;
    }
    return result;
}

// 0x1403ef6e0: atexit destructor of the challenge-board UI static object.
void ChallengeStaticDtor() {
    char* pn = GB_G(char*, 0x140def278);
    if (pn != nullptr) {
        i32* use = reinterpret_cast<i32*>(pn + 8);
        i32 old = __atomic_load_n(use, __ATOMIC_RELAXED);
        bool locked = false;
        while (old != 0) {
            if (__atomic_compare_exchange_n(use, &old, old + 1, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) {
                locked = true;
                break;
            }
        }
        if (locked) {
            char* body = GB_G(char*, 0x140def270);
            if (body != nullptr) {
                struct GcLock {
                    alignas(16) unsigned char storage[160];
                    u64 capacity;
                    unsigned char* buffer;
                    u64 size;
                    char* mutex;
                } gc;
                gc.mutex = body;
                gc.buffer = gc.storage;
                gc.capacity = 10;
                gc.size = 0;
                F<void (*)(void*)>(F<char*>(body, 0), 0x18)(body);  // lock()
                if (F<u8>(body, 0x18) != 0) {
                    F<u8>(body, 0x18) = 0;
                    sub_1400888e0(body, &gc);
                }
                F<void (*)(void*)>(F<char*>(gc.mutex, 0), 0x20)(gc.mutex);  // unlock()
                unsigned char* buf = gc.buffer;
                if (buf != nullptr) {
                    if (gc.size != 0) {
                        unsigned char* lo = buf - 0x10;
                        for (unsigned char* e = buf + (gc.size - 1) * 0x10; lo < e; e -= 0x10) {
                            char* epn = F<char*>(e, 8);
                            if (epn == nullptr) continue;
                            if (__atomic_sub_fetch(reinterpret_cast<i32*>(epn + 8), 1, __ATOMIC_SEQ_CST) != 0)
                                continue;
                            F<void (*)(void*)>(F<char*>(epn, 0), 0x10)(epn);
                            if (__atomic_sub_fetch(reinterpret_cast<i32*>(epn + 0xc), 1, __ATOMIC_SEQ_CST) != 0)
                                continue;
                            char* vt = F<char*>(epn, 0);
                            auto destroy = F<void (*)(void*)>(vt, 0x18);
                            if (reinterpret_cast<void*>(destroy) == GB_G(void*, 0x140d05610))
                                F<void (*)(void*)>(vt, 0x8)(epn);
                            else
                                destroy(epn);
                        }
                        buf = gc.buffer;
                    }
                    if (gc.capacity > 10) sub_140af1ff0(buf, gc.capacity << 4);
                }
            }
            sub_140001a90(pn);
        }
        // ~weak_ptr
        char* wpn = GB_G(char*, 0x140def278);
        if (wpn != nullptr && __atomic_sub_fetch(reinterpret_cast<i32*>(wpn + 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
            char* vt = F<char*>(wpn, 0);
            auto destroy = F<void (*)(void*)>(vt, 0x18);
            if (GB_RUNTIME_TO_VA(reinterpret_cast<void*>(destroy)) == 0x1400014a0)
                F<void (*)(void*)>(vt, 0x8)(wpn);
            else
                destroy(wpn);
        }
    }
    // std::string at 0x140def250
    char* sp = GB_G(char*, 0x140def250);
    if (sp != GB_GP(char, 0x140def260)) sub_140af1ff0(sp, GB_G(u64, 0x140def260) + 1);
    // std::vector<std::string> at 0x140def228
    char* e = GB_G(char*, 0x140def230);
    char* b = GB_G(char*, 0x140def228);
    for (char* p = b; p != e; p += 0x20) {
        char* s = F<char*>(p, 0);
        if (s != p + 0x10) sub_140af1ff0(s, F<u64>(p, 0x10) + 1);
    }
    b = GB_G(char*, 0x140def228);
    if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(GB_G(char*, 0x140def238) - b));
    // std::vector<Script (0x118 bytes, map<string, ...> at +0xf0)> at 0x140def208
    char* ve = GB_G(char*, 0x140def210);
    char* vb = GB_G(char*, 0x140def208);
    for (char* p = vb; p != ve; p += 0x118) {
        char* x = F<char*>(p, 0xf8);
        while (x != nullptr) {
            sub_1400b61f0(F<char*>(x, 0x18));
            char* y = F<char*>(x, 0x10);
            char* s = F<char*>(x, 0x28);
            if (s != x + 0x38) sub_140af1ff0(s, F<u64>(x, 0x38) + 1);
            sub_140af1ff0(x, 0x48);
            x = y;
        }
    }
    vb = GB_G(char*, 0x140def208);
    if (vb != nullptr) sub_140af1ff0(vb, static_cast<u64>(GB_G(char*, 0x140def218) - vb));
}

}  // namespace gt::ui

GB_HOOK(0x1403ee610, gt::ui::TimedReconnectStep)
GB_HOOK(0x1403ef3f0, gt::ui::TrackHandlerLookup)
GB_HOOK(0x1403ef6e0, gt::ui::ChallengeStaticDtor)
