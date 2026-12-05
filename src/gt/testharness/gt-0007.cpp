// Batch gt-0007 (batch index 6, 0x140017f70..0x140022286): live native trade
// self-test state machine helpers, dummy trade item fixture, icon-state
// verification, shared_ptr-holding record copy and small atexit destructors.
// Translated from out/cache/text.dis (authoritative) with the ida-full
// Hex-Rays output as a hint.  The large object `game` is the 0x115f0-byte
// singleton allocated in 0x14001f640 (constructor 0x1400111d0); its layout is
// accessed by observed offset (GB_FIELD) because it is not owned yet.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                      // operator new(size_t)
std::uint64_t sub_140af1ff0(void* p, std::uint64_t size);     // operator delete(void*, size_t)
void sub_1400111d0(void* self);                               // game singleton constructor
char* sub_140008d50();                                        // second singleton accessor
void sub_1400b61f0(void* node);                               // _Rb_tree::_M_erase (recursive)
std::uint64_t sub_140305160(const char* fmt, ...);            // self-test logger
std::uint64_t sub_1405c0d60(const char* fmt, ...);            // failure logger
std::uint64_t sub_1405d3270(int phase, float x, float y, int flags);  // pointer event
std::uint64_t sub_14006ca50(void* game);
std::uint64_t sub_140061ac0(void* game, float x, float y);
void* sub_1402aec50(gt::enet::RawString* result, void* src);  // returns a std::string by value
void sub_140acf650(gt::enet::RawString* s);                   // basic_string::_M_dispose
char* sub_140ad2550(gt::enet::RawString* s, std::uint64_t* cap, std::uint64_t old_cap);  // _M_create
void sub_140ad2440(void* dst, const void* src);               // basic_string::_M_assign
std::uint64_t strlen(const char* s);
void* memcpy(void* d, const void* s, std::uint64_t n);
void sub_140146780(void* self);
void sub_1400057b0(void* ctrl);                               // _Sp_counted_base::_M_release
void sub_140077ce0(void* ctrl);                               // _M_release_last_use_cold
std::uint64_t sub_140183d00(void* self, void* arg, int flag);
void sub_140087ce0(void* dst, const void* src);
bool sub_14021ec00(void* self);
int sub_140af2500(void* guard);                               // __cxa_guard_acquire
void sub_140af2630(void* guard);                              // __cxa_guard_release
int sub_140001460(void (*fn)());                              // atexit
void sub_14009c180(void* vec, std::uint64_t n);               // vector::_M_default_append
void sub_14073e880(void* p, std::uint32_t v);
void* sub_14009c4a0(void* map, void* hint, void* key_tuple);  // map::_M_emplace_hint_unique
void* sub_140acf670(void* s, std::uint64_t pos, std::uint64_t len1, const char* src, std::uint64_t len2);  // _M_replace
void sub_14009c7e0(void* vec, const void* first, const void* last);  // vector::_M_assign_aux
void sub_1402d4f40(void* self, void* a, void* b, int n, std::uint64_t e);
bool sub_1402f39b0(void* self);
std::uint64_t sub_1402e75b0(void* self, void* arg);
void* sub_140aec260(void* node);                              // _Rb_tree_increment
[[noreturn]] void sub_140b99a80(const char* what);            // std::__throw_out_of_range
[[noreturn]] void sub_140b99a30(const char* what);            // std::__throw_length_error
void sub_140075c40(gt::enet::RawString* s, const char* src, void* alloc);  // std::string(const char*)
std::uint64_t sub_14006b830(void* game, gt::enet::RawString* text);
std::uint64_t sub_140072850(void* game, std::int32_t mode);
void sub_140ad2260(gt::enet::RawString* s, std::uint64_t n);  // basic_string::reserve
gt::enet::RawString* sub_140ad2390(gt::enet::RawString* s, const char* src, std::uint64_t n);  // _M_append
std::uint64_t sub_140002380(void* self, gt::enet::RawString* text);
bool sub_140008db0(void* dlg);
bool sub_140076850(void* str, const char* s);                 // string == const char*
void sub_1402ae580(void* p);
void* sub_1402ade20(void* result_xy, void* dlg, gt::enet::RawString* name);
std::uint64_t sub_1400ed0b0(void* game, float x, float y);
bool sub_1402ad230(void* dlg);
std::uint64_t sub_14001f810(char** ctx, const float* pos);
std::uint64_t sub_14001f7e0(char* game, std::uint32_t* now);
void sub_14018e7f0(void* self, int mode);
bool sub_1402f7930(void* self);
void* sub_1402db0b0(gt::enet::RawString* result, void* self);
void* sub_1402ce160(void* result_xy, void* base);
void* sub_1402ce100(void* result_xy, void* base);
void* sub_1402cdf80(void* result_xy, void* base, std::uint32_t index);
void* sub_1402ce080(void* result_xy, void* base, std::uint32_t index);
void* sub_1402db000(void* result_xy, void* self);
void* sub_1402daf50(void* result_xy, void* self, int flag);
bool sub_1402adcd0(void* dlg, gt::enet::RawString* name);
void* sub_1402b5330(void* dlg, int key);
float sub_1402ae5b0(void* p);
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);        // std::__throw_out_of_range_fmt
std::uint32_t sub_14073e870(void* p);
std::uint64_t sub_14006c810(void* game);
void* sub_14028aa20(void* result_xy, void* menu, gt::enet::RawString* name);
std::uint64_t sub_1400ed070(float x, float y, int flags);
void sub_14000de10(void* game);
void sub_1407f4180(void* p);
void sub_1403c5240(void* p);
void sub_140006e40(void* p);
void sub_1405f0550(void* world);                              // World destructor body
void sub_14039eef0(void* p);
void sub_1402af2d0(void* dlg, int a, int b, int c);
void* sub_1405cfad0(void* options, gt::enet::RawString* key);  // variant lookup/insert
void sub_140088ca0(void* signal, void* var);
void sub_140001770(gt::enet::RawString* result, std::uint32_t value);  // std::to_string(unsigned)
void sub_140101db0(void* p);
void sub_140183450(void* p);
void sub_14018cb00(void* p);
void sub_140186fb0(void* p);
void sub_1405f1340(void* world);
void sub_1405ed760(void* world, int flag);
void sub_14007d7e0(void* unique_ptr_slot);
std::uint32_t sub_1400eeb70();
void sub_1402dc080(void* p);
void sub_14028d230(void* p);
void sub_1400032c0(void* p);
int rand();
void sub_1401dd540(void* lua, void* a, void* b);
void sub_1401d1ed0(void* lua, const char* name, void* arg, void* fn);
void sub_1401e2770(void* lua, float f, int n);
void sub_1400eebb0(void* p, std::uint32_t a, std::uint32_t b);
void sub_14006d8d0(void* game);
void* sub_140791ac0(void* result, void* src);
void* sub_14030d300();
void sub_140060f10(void* game, void* a, void* b, std::uint32_t c, std::uint32_t d);
std::uint64_t sub_1405ccfa0(std::uint32_t flag);
}

namespace gt::testharness {

using gt::enet::RawString;

namespace {

template <class T>
T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// std::_Rb_tree node of map<..., std::string> (node size 0x48, string at +0x28).
inline void EraseStringMapNodes(char* node) {
    while (node != nullptr) {
        sub_1400b61f0(F<void*>(node, 0x18));
        char* cur = node;
        char* data = F<char*>(cur, 0x28);
        node = F<char*>(node, 0x10);
        if (data != cur + 0x38) sub_140af1ff0(data, F<std::uint64_t>(cur, 0x38) + 1);
        sub_140af1ff0(cur, 0x48);
    }
}

// std::shared_ptr control block helpers (libstdc++ GCC 16 inline forms).
inline void AddRefCopy(char* ctrl) {
    if (__atomic_fetch_add(reinterpret_cast<std::int32_t*>(ctrl + 8), 1, __ATOMIC_SEQ_CST) == 0x7fffffff)
        __builtin_trap();
}

inline void ReleaseInline(char* ctrl) {
    if (__atomic_load_n(reinterpret_cast<std::uint64_t*>(ctrl + 8), __ATOMIC_RELAXED) == 0x100000001ull) {
        F<std::uint64_t>(ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(ctrl + 8), 1, __ATOMIC_SEQ_CST) == 0) {
        sub_140077ce0(ctrl);
    }
}

struct DisposeGuard {
    RawString* s;
    ~DisposeGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

inline void AssignSharedOutOfLine(char* dst, const char* src, std::uintptr_t off) {
    char* s = F<char*>(src, off);
    char* d = F<char*>(dst, off);
    if (s != d) {
        if (s != nullptr) {
            AddRefCopy(s);
            d = F<char*>(dst, off);
        }
        if (d != nullptr) sub_1400057b0(d);
        F<char*>(dst, off) = s;
    }
}

// Inline basic_string move constructor (dst <- src), as emitted: the SSO
// buffer is copied with a (len + 1) & 0x3f byte loop.
inline void MoveConstruct(RawString* dst, RawString* src) {
    dst->p = dst->buf;
    if (src->p == src->buf) {
        std::uint32_t count = static_cast<std::uint32_t>(src->n + 1) & 0x3f;
        for (std::uint32_t i = 0; i < count; ++i) dst->buf[i] = src->buf[i];
    } else {
        dst->p = src->p;
        dst->cap = src->cap;
    }
    dst->n = src->n;
    src->p = src->buf;
    src->buf[0] = 0;
    src->n = 0;
}

inline void DisposeInline(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Inline std::string(const char*) construction as emitted by the original
// (no null check; strlen, _M_create for >15, single-char store, memcpy).
inline std::uint64_t ConstructFromCStr(RawString* s, const char* src) {
    char* p = s->buf;
    s->p = p;
    std::uint64_t n = strlen(src);
    std::uint64_t cap = n;
    if (n > 0xf) {
        p = sub_140ad2550(s, &cap, 0);
        s->p = p;
        s->cap = cap;
        memcpy(p, src, n);
        n = cap;
        p = s->p;
    } else if (n == 1) {
        s->buf[0] = src[0];
    } else if (n != 0) {
        memcpy(p, src, n);
        n = cap;
        p = s->p;
    }
    p[n] = 0;
    s->n = n;
    return n;
}

}  // namespace

// 0x14001f640: lazily created game singleton; returns its time stamp field.
std::uint32_t GameTimeStamp() {
    void*& slot = GB_G(void*, 0x140dec030);
    char* game = static_cast<char*>(slot);
    if (game == nullptr) {
        game = static_cast<char*>(sub_140af2030(0x115f0));
        struct NewGuard {
            void* p;
            ~NewGuard() {
                if (p != nullptr) sub_140af1ff0(p, 0x115f0);
            }
        } guard{game};
        sub_1400111d0(game);
        guard.p = nullptr;
        slot = game;
    }
    if (F<std::uint8_t>(game, 0x1e4) == 0) return F<std::uint32_t>(sub_140008d50(), 0x1d4);
    return F<std::uint32_t>(sub_140008d50(), 0x1cc);
}

// 0x14001f700: atexit destructor of the static dummy-item vector
// (element stride 0x118, std::map<uint32, std::string> at +0xe8).
void DestroyDummyItemVector() {
    char* end = GB_G(char*, 0x140dec370);
    char* it = GB_G(char*, 0x140dec368);
    if (end != it) {
        do {
            EraseStringMapNodes(F<char*>(it, 0xf8));
            it += 0x118;
        } while (end != it);
        it = GB_G(char*, 0x140dec368);
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(GB_G(char*, 0x140dec378) - it));
}

// 0x14001f7b0: atexit destructor of the static uint32 vector at 0x140dec328.
void DestroyDummySlotVector() {
    char* begin = GB_G(char*, 0x140dec328);
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(GB_G(char*, 0x140dec338) - begin));
}

// 0x14001f7e0: advance the live trade phase and remember its start time.
std::uint64_t TradeAdvancePhase(char* game, const std::uint32_t* now) {
    std::uint32_t phase = F<std::uint32_t>(game, 0xc76c) + 1;
    F<std::uint32_t>(game, 0xc76c) = phase;
    std::uint32_t t = *now;
    F<std::uint32_t>(game, 0xc774) = 0;
    F<std::uint32_t>(game, 0xc770) = t;
    return sub_140305160(GB_GP(const char, 0x140ba8400), phase);
}

// 0x14001f810: synthetic pointer press/release at a screen point.
std::uint64_t TradeTapAt(char** ctx, const float* pos) {
    char* game = *ctx;
    float y = pos[1];
    float x = pos[0];
    F<std::uint8_t>(game, 0x11448) = 1;
    sub_1405d3270(0, x, y, 0);
    if (F<std::uint64_t>(game, 0xc298) == 0) {
        std::int32_t state = F<std::int32_t>(game, 0xe08);
        if (state != 0) {
            bool skip;
            if (state > 6)
                skip = state == 9;
            else
                skip = state > 0;
            if (!skip) {
                float sx = (x * GB_G(const float, 0x140ba9d28)) / static_cast<float>(GB_G(std::int32_t, 0x140dec2b8));
                if (sx >= GB_G(const float, 0x140ba9d2c) && GB_G(const float, 0x140ba9d30) >= sx) {
                    float sy = (y * GB_G(const float, 0x140ba9d34)) /
                               static_cast<float>(GB_G(std::int32_t, 0x140dec2bc));
                    if (sy >= GB_G(const float, 0x140ba9d38) && GB_G(const float, 0x140ba9d3c) >= sy)
                        sub_14006ca50(game);
                }
            }
        }
    }
    float y2 = pos[1];
    float x2 = pos[0];
    F<std::uint8_t>(*ctx, 0x11448) = 0;
    return sub_1405d3270(1, x2, y2, 0);
}

// 0x14001f920: build the static dummy trade fixture once, then start the
// trade UI flow.
std::uint64_t TradeFixtureStart(char* game) {
    char* fixture = game + 0xc038;
    if (F<std::uint64_t>(game, 0xc298) == 0) {
        F<std::int32_t>(game, 0xe08) = 8;
        if (!sub_14021ec00(game + 0x2220)) return 0xffffffffu;

        if (GB_G(std::uint8_t, 0x140dec308) == 0 && sub_140af2500(GB_GP(void, 0x140dec308)) != 0) {
            GB_G(std::uint64_t, 0x140dec368) = 0;
            GB_G(std::uint64_t, 0x140dec370) = 0;
            GB_G(std::uint16_t, 0x140dec360) = 0;
            GB_G(std::uint8_t, 0x140dec362) = 0;
            GB_G(std::uint64_t, 0x140dec378) = 0;
            GB_G(std::uint64_t, 0x140dec380) = 0;
            sub_140001460(GB_FNP(void(), 0x14001f700));
            sub_140af2630(GB_GP(void, 0x140dec308));
        }
        if (GB_G(std::uint8_t, 0x140dec300) == 0 && sub_140af2500(GB_GP(void, 0x140dec300)) != 0) {
            GB_G(std::uint64_t, 0x140dec328) = 0;
            GB_G(std::uint64_t, 0x140dec330) = 0;
            GB_G(std::uint64_t, 0x140dec340) = 0;
            GB_G(std::uint64_t, 0x140dec348) = 0;
            GB_G(std::uint8_t, 0x140dec320) = 0;
            GB_G(std::uint32_t, 0x140dec324) = 0;
            GB_G(std::uint64_t, 0x140dec338) = 0;
            GB_G(std::uint16_t, 0x140dec350) = 0;
            std::uint64_t v = 0x12;
            __builtin_memcpy(GB_GP(char, 0x140dec352), &v, 8);  // unaligned qword
            sub_140001460(GB_FNP(void(), 0x14001f7b0));
            sub_140af2630(GB_GP(void, 0x140dec300));
        }

        char* end = GB_G(char*, 0x140dec370);
        char* begin = GB_G(char*, 0x140dec368);
        std::int64_t bytes = end - begin;
        if (bytes <= 0x1747d8) {
            std::uint64_t size = static_cast<std::uint64_t>(bytes >> 3) * 0xaf8af8af8af8af8bull;
            sub_14009c180(GB_GP(void, 0x140dec368), 0x154a - size);
            begin = GB_G(char*, 0x140dec368);
        } else if (bytes > 0x1748f0) {
            char* new_end = begin + 0x1748f0;
            if (end != new_end) {
                char* it = new_end;
                do {
                    EraseStringMapNodes(F<char*>(it, 0xf8));
                    it += 0x118;
                } while (end != it);
                GB_G(char*, 0x140dec370) = new_end;
                begin = GB_G(char*, 0x140dec368);
            }
        }

        const std::uint32_t* ids = GB_GP(const std::uint32_t, 0x140ba9c50);
        const std::uint32_t* ids_end = ids + 5;
        std::uint32_t key;
        void* key_ref;
        for (;;) {
            std::uint32_t id = *ids;
            char* item = begin + static_cast<std::uint64_t>(id) * 0x118;
            char* header = item + 0xf0;
            sub_14073e880(item, id);
            sub_14073e880(item + 4, 0x11);
            sub_14073e880(item + 0x28, 1);
            char* node = F<char*>(item, 0xf8);
            F<std::uint8_t>(item, 0x62) = 0xc8;
            key = 0x18;
            char* pos = header;
            bool emplace;
            if (node == nullptr) {
                emplace = true;
            } else {
                while (node != nullptr) {
                    if (F<std::uint32_t>(node, 0x20) <= 0x17) {
                        node = F<char*>(node, 0x18);
                    } else {
                        pos = node;
                        node = F<char*>(node, 0x10);
                    }
                }
                emplace = pos == header || F<std::uint32_t>(pos, 0x20) > 0x18;
            }
            if (emplace) {
                key_ref = &key;
                pos = static_cast<char*>(sub_14009c4a0(item + 0xe8, pos, &key_ref));
            }
            sub_140acf670(pos + 0x28, 0, F<std::uint64_t>(pos, 0x30), GB_GP(const char, 0x140ba8422), 0x11);

            node = F<char*>(item, 0xf8);
            key = 0x10;
            pos = header;
            if (node == nullptr) {
                emplace = true;
            } else {
                while (node != nullptr) {
                    if (F<std::uint32_t>(node, 0x20) <= 0xf) {
                        node = F<char*>(node, 0x18);
                    } else {
                        pos = node;
                        node = F<char*>(node, 0x10);
                    }
                }
                emplace = header == pos || F<std::uint32_t>(pos, 0x20) > 0x10;
            }
            if (emplace) {
                key_ref = &key;
                pos = static_cast<char*>(sub_14009c4a0(item + 0xe8, pos, &key_ref));
            }
            ++ids;
            sub_140acf670(pos + 0x28, 0, F<std::uint64_t>(pos, 0x30), GB_GP(const char, 0x140ba8434), 0x10);
            if (ids_end == ids) break;
            begin = GB_G(char*, 0x140dec368);
        }

        GB_G(std::uint32_t, 0x140dec324) = 0x10;
        const char* slots = GB_GP(const char, 0x140ba9c30);
        sub_14009c7e0(GB_GP(void, 0x140dec328), slots, slots + 0x14);
        std::uint64_t v = 0x600f200040012ull;
        __builtin_memcpy(GB_GP(char, 0x140dec352), &v, 8);
        sub_1402d4f40(fixture, GB_GP(void, 0x140dec360), GB_GP(void, 0x140dec320), 4, 0);
    }

    if (F<std::uint8_t>(game, 0xc768) == 0) {
        // std::function at +0xc6b0 is move-assigned from an empty temporary.
        std::uint64_t moved[4];
        std::uint64_t empty[4] = {0, 0, 0, 0};
        moved[0] = F<std::uint64_t>(game, 0xc6b0);
        moved[1] = F<std::uint64_t>(game, 0xc6b8);
        F<char*>(game, 0xc6a8) = game + 0xd5a8;
        moved[2] = F<std::uint64_t>(game, 0xc6c0);
        moved[3] = F<std::uint64_t>(game, 0xc6c8);
        F<char*>(game, 0xc6a0) = fixture;
        F<std::uint64_t>(game, 0xc6b0) = 0;
        F<std::uint64_t>(game, 0xc6b8) = 0;
        F<std::uint64_t>(game, 0xc6c0) = 0;
        F<std::uint64_t>(game, 0xc6c8) = 0;
        using Manager = void (*)(void*, void*, int);
        Manager mgr = reinterpret_cast<Manager>(moved[2]);
        if (mgr != nullptr) {
            mgr(moved, moved, 3);
            Manager mgr2 = reinterpret_cast<Manager>(empty[2]);
            if (mgr2 != nullptr) mgr2(empty, empty, 3);
        }
        if (!sub_1402f39b0(game + 0xc698)) return 0xffffffffu;
        F<std::uint8_t>(game, 0xc768) = 1;
    }
    return sub_1402e75b0(game + 0xc4f0, fixture);
}

// 0x140021c30: "Dummy wrench pointer" log, then pointer move + release.
std::uint64_t DummyWrenchPointer(char** ctx, const float* pos) {
    RawString name;
    sub_1402aec50(&name, *ctx + 0xbb38);
    {
        DisposeGuard guard{&name};
        sub_140305160(GB_GP(const char, 0x140ba8be8), F<std::uint32_t>(*ctx, 0xd1f0), static_cast<double>(pos[0]),
                      static_cast<double>(pos[1]), name.p);
        guard.s = nullptr;
    }
    if (name.p != name.buf) sub_140af1ff0(name.p, name.cap + 1);
    sub_140061ac0(*ctx, pos[0], pos[1]);
    float y = pos[1];
    float x = pos[0];
    F<std::uint8_t>(*ctx, 0x11448) = 0;
    return sub_1405d3270(1, x, y, 0);
}

// 0x140021d00: std::pair<std::string, std::string>(const char*, const char*).
std::uint64_t ConstructStringPair(RawString* out, const char* first, const char* second) {
    ConstructFromCStr(&out[0], first);
    DisposeGuard guard{&out[0]};
    std::uint64_t n = ConstructFromCStr(&out[1], second);
    guard.s = nullptr;
    return n;
}

// 0x140021e40: enter state 5 (refresh UI flags first when needed).
std::uint64_t EnterState5(char* game, void* arg) {
    if (F<std::uint64_t>(game, 0x110a8) == 0 || F<std::uint8_t>(game, 0x1125c) != 0) {
        char* ctrl = F<char*>(game, 0xe4b0);
        char* obj = F<char*>(game, 0xe4a8);
        if (ctrl != nullptr) AddRefCopy(ctrl);
        std::int32_t state = F<std::int32_t>(game, 0xe08);
        bool flag = (state == 6 || state == 1) && obj != nullptr;
        if (flag) flag = F<std::uint64_t>(F<char*>(obj, 0), 0x280) != 0;
        F<std::uint8_t>(game, 0x112e1) = flag;
        F<std::uint8_t>(game, 0x112da) = flag;
        std::uint32_t stamp;
        {
            struct ReleaseGuard {
                char* c;
                ~ReleaseGuard() {
                    if (c != nullptr) sub_1400057b0(c);
                }
            } guard{ctrl};
            sub_140146780(game + 0xdc00);
            if (F<std::uint8_t>(game, 0xd2c8) == 0) {
                stamp = F<std::uint32_t>(game, 0x1cc);
            } else if (F<std::uint8_t>(sub_140008d50(), 0x1e4) == 0) {
                stamp = F<std::uint32_t>(sub_140008d50(), 0x1d4);
            } else {
                stamp = F<std::uint32_t>(sub_140008d50(), 0x1cc);
            }
            guard.c = nullptr;
        }
        F<std::uint32_t>(game, 0xd2f8) = stamp;
        if (ctrl != nullptr) ReleaseInline(ctrl);
    }
    F<std::int32_t>(game, 0xe08) = 5;
    sub_140ad2440(game + 0x111d8, game + 0xe578);
    return sub_140183d00(game + 0x11020, arg, 1);
}

// 0x140021fe0: copy assignment of a record holding three shared_ptrs and
// two strings.
std::uint64_t CopyAssignRecord(char* dst, const char* src) {
    F<std::uint16_t>(dst, 0) = F<std::uint16_t>(src, 0);
    __builtin_memcpy(dst + 4, src + 4, 16);
    F<std::uint16_t>(dst, 2) = F<std::uint16_t>(src, 2);
    F<std::uint16_t>(dst, 0x14) = F<std::uint16_t>(src, 0x14);
    F<std::uint16_t>(dst, 0x16) = F<std::uint16_t>(src, 0x16);
    F<std::uint16_t>(dst, 0x18) = F<std::uint16_t>(src, 0x18);
    F<std::uint16_t>(dst, 0x1a) = F<std::uint16_t>(src, 0x1a);
    F<std::uint8_t>(dst, 0x1c) = F<std::uint8_t>(src, 0x1c);
    F<std::uint32_t>(dst, 0x20) = F<std::uint32_t>(src, 0x20);
    F<std::uint64_t>(dst, 0x28) = F<std::uint64_t>(src, 0x28);
    // shared_ptr control at +0x30 / +0x40: out-of-line release
    AssignSharedOutOfLine(dst, src, 0x30);
    F<std::uint64_t>(dst, 0x38) = F<std::uint64_t>(src, 0x38);
    AssignSharedOutOfLine(dst, src, 0x40);
    // shared_ptr control at +0x50: inline release
    F<std::uint64_t>(dst, 0x48) = F<std::uint64_t>(src, 0x48);
    {
        char* s = F<char*>(src, 0x50);
        char* d = F<char*>(dst, 0x50);
        if (s != d) {
            if (s != nullptr) {
                AddRefCopy(s);
                d = F<char*>(dst, 0x50);
            }
            if (d != nullptr) ReleaseInline(d);
            F<char*>(dst, 0x50) = s;
        }
    }
    F<std::uint32_t>(dst, 0x58) = F<std::uint32_t>(src, 0x58);
    sub_140ad2440(dst + 0x60, src + 0x60);
    sub_140ad2440(dst + 0x80, src + 0x80);
    F<std::uint8_t>(dst, 0xa0) = F<std::uint8_t>(src, 0xa0);
    sub_140087ce0(dst + 0xa8, src + 0xa8);
    F<std::uint8_t>(dst, 0xc0) = F<std::uint8_t>(src, 0xc0);
    F<std::uint16_t>(dst, 0xc2) = F<std::uint16_t>(src, 0xc2);
    F<std::uint16_t>(dst, 0xc4) = F<std::uint16_t>(src, 0xc4);
    F<std::uint32_t>(dst, 0xc8) = F<std::uint32_t>(src, 0xc8);
    F<std::uint32_t>(dst, 0xd0) = F<std::uint32_t>(src, 0xd0);
    F<std::uint8_t>(dst, 0xcc) = F<std::uint8_t>(src, 0xcc);
    F<std::uint32_t>(dst, 0xd4) = F<std::uint32_t>(src, 0xd4);
    F<std::uint8_t>(dst, 0xd8) = F<std::uint8_t>(src, 0xd8);
    F<std::uint32_t>(dst, 0xdc) = F<std::uint32_t>(src, 0xdc);
    F<std::uint32_t>(dst, 0xe0) = F<std::uint32_t>(src, 0xe0);
    F<std::uint8_t>(dst, 0xe4) = F<std::uint8_t>(src, 0xe4);
    F<std::uint32_t>(dst, 0xe8) = F<std::uint32_t>(src, 0xe8);
    F<std::uint32_t>(dst, 0xec) = F<std::uint32_t>(src, 0xec);
    F<std::uint8_t>(dst, 0xf0) = F<std::uint8_t>(src, 0xf0);
    std::uint16_t last = F<std::uint16_t>(src, 0xf2);
    F<std::uint16_t>(dst, 0xf2) = last;
    return last;
}


// 0x140021350: native two-player icon state verification step.
std::uint64_t IconStateVerifyStep(char* game) {
    // std::map<int, Player>::at(game[+0xedb8]) on the map at +0xed70
    char* header = game + 0xed78;
    char* node = F<char*>(game, 0xed80);
    char* found = header;
    if (node != nullptr) {
        std::int32_t key = F<std::int32_t>(game, 0xedb8);
        while (node != nullptr) {
            if (key > F<std::int32_t>(node, 0x20)) {
                node = F<char*>(node, 0x18);
            } else {
                found = node;
                node = F<char*>(node, 0x10);
            }
        }
        if (header != found && key >= F<std::int32_t>(found, 0x20)) {
            char* local = found;
            char* other = F<char*>(game, 0xed88);
            if (other == header) return 0;
            while (F<std::uint8_t>(other, 0xa0) != 0) {
                other = static_cast<char*>(sub_140aec260(other));
                if (other == header) return 0;
            }
            if (header == other) return 0;
            const char* fmt = GB_GP(const char, 0x140ba8a6b);
            std::uint32_t step = F<std::uint32_t>(game, 0xd2d8);
            switch (step) {
            case 0:
                if (F<std::int32_t>(other, 0x30c) != 1) return 0;
                if ((F<std::uint8_t>(game, 0x3610) & 2) == 0) return 0;
                if (F<std::int32_t>(local, 0x30c) != 0 || F<std::uint64_t>(game, 0xc898) != 0) {
                    sub_1405c0d60(fmt, GB_GP(const char, 0x140ba8a58));
                    return 0xffffffffu;
                }
                {
                    sub_140072850(game, 0xd);
                    RawString text;
                    char alloc;
                    sub_140075c40(&text, GB_GP(const char, 0x140ba8a4c), &alloc);
                    {
                        DisposeGuard guard{&text};
                        sub_14006b830(game, &text);
                        guard.s = nullptr;
                    }
                    sub_140acf650(&text);
                }
                F<std::uint32_t>(game, 0xd2d8) = 1;
                return 0;
            case 1: {
                // len_m1 doubles as the __to_chars_len counter (starts at 1)
                std::uint32_t len_m1 = static_cast<std::uint32_t>(F<std::int32_t>(local, 0x30c));
                if (len_m1 != 1) {
                    sub_1405c0d60(fmt, GB_GP(const char, 0x140ba8a88));
                    return 0xffffffffu;
                }
                if (F<std::int32_t>(other, 0x30c) != 2) return 0;
                if ((F<std::uint8_t>(game, 0x3610) & 4) == 0) return 0;
                // std::to_string(int)
                std::int32_t v = F<std::int32_t>(local, 0x48);
                std::uint32_t neg = static_cast<std::uint32_t>(v) >> 31;
                std::uint32_t uval = neg ? 0u - static_cast<std::uint32_t>(v) : static_cast<std::uint32_t>(v);
                if (uval > 9) {
                    std::uint32_t t = uval;
                    for (;;) {
                        if (t <= 0x63) break;
                        if (t <= 0x3e7) {
                            len_m1 += 1;
                            break;
                        }
                        if (t <= 0x270f) {
                            len_m1 += 2;
                            break;
                        }
                        if (t <= 0x1869f) {
                            len_m1 += 3;
                            break;
                        }
                        len_m1 += 4;
                        t /= 10000;
                    }
                } else {
                    len_m1 = 0;
                }
                std::uint64_t total = static_cast<std::uint64_t>(len_m1 + 1 + neg);
                RawString num;
                num.p = num.buf;
                num.buf[0] = 0;
                num.n = 0;
                DisposeGuard num_guard{&num};
                sub_140ad2260(&num, total);
                char* out = num.p;
                out[0] = 0x2d;  // '-'
                out += neg;
                const char* digits = GB_GP(const char, 0x140ba9d50);
                std::uint32_t val = uval;
                std::uint32_t pos = len_m1;
                bool two_digits;
                if (val > 0x63) {
                    std::uint32_t old;
                    do {
                        std::uint32_t q = val / 100;
                        std::uint32_t r = (val - q * 100) * 2;
                        old = val;
                        val = q;
                        out[pos] = digits[r + 1];
                        out[pos - 1] = digits[r];
                        pos -= 2;
                    } while (old > 0x270f);
                    two_digits = old > 0x3e7;
                } else {
                    two_digits = val > 9;
                }
                if (two_digits) {
                    out[0] = digits[2 * val];
                    out[1] = digits[2 * val + 1];
                } else {
                    out[0] = static_cast<char>(val + 0x30);
                }
                num.p[total] = 0;
                num.n = total;

                RawString* r1 = static_cast<RawString*>(
                    sub_140acf670(&num, 0, 0, GB_GP(const char, 0x140ba8aaa), 0x15));
                RawString tmp;
                MoveConstruct(&tmp, r1);
                RawString msg;
                {
                    DisposeGuard tmp_guard{&tmp};
                    if (tmp.n == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140ba8ac0));
                    RawString* r2 = sub_140ad2390(&tmp, GB_GP(const char, 0x140ba8ad5), 1);
                    MoveConstruct(&msg, r2);
                    tmp_guard.s = nullptr;
                }
                DisposeInline(&tmp);
                num_guard.s = nullptr;
                DisposeInline(&num);
                {
                    DisposeGuard guard{&msg};
                    sub_140002380(game + 0xdc00, &msg);
                    guard.s = nullptr;
                }
                sub_140acf650(&msg);
                F<std::uint32_t>(game, 0xd2d8) = 2;
                return 0;
            }
            case 2:
                if (!sub_140008db0(game + 0xbb38)) return 0;
                if (F<std::int32_t>(other, 0x30c) != 0) return 0;
                if (F<std::int32_t>(local, 0x30c) == 2 &&
                    sub_140076850(game + 0xbf28, GB_GP(const char, 0x140ba88f9))) {
                    sub_1402ae580(F<void*>(game, 0xbd78));
                    F<std::uint32_t>(game, 0xd2d8) = 3;
                    return 0;
                }
                sub_1405c0d60(fmt, GB_GP(const char, 0x140ba8ad8));
                return 0xffffffffu;
            case 3: {
                RawString name;
                char alloc;
                sub_140075c40(&name, GB_GP(const char, 0x140ba86fd), &alloc);
                float pt[4];
                {
                    DisposeGuard guard{&name};
                    sub_1402ade20(pt, game + 0xbb38, &name);
                    guard.s = nullptr;
                }
                DisposeInline(&name);
                float y = pt[1];
                float x = pt[0];
                sub_140061ac0(game, x, y);
                sub_1400ed0b0(game, x, y);
                F<std::uint32_t>(game, 0xd2d8) = 4;
                return 0;
            }
            case 4:
                if (sub_1402ad230(game + 0xbb38)) return 0;
                if (F<std::int32_t>(local, 0x30c) != 0) {
                    sub_1405c0d60(fmt, GB_GP(const char, 0x140ba8b00));
                    return 0xffffffffu;
                }
                if (F<std::uint64_t>(game, 0xc898) != 0) {
                    float half = GB_G(const float, 0x140ba9f60);
                    float y = F<float>(game, 0xc944) * half + F<float>(game, 0xc93c);
                    float x = half * F<float>(game, 0xc940) + F<float>(game, 0xc938);
                    sub_140061ac0(game, x, y);
                    sub_1400ed0b0(game, x, y);
                    F<std::uint32_t>(game, 0xd2d8) = 5;
                    return 0;
                }
                break;
            default:
                if (step != 5) return 1;
                if (F<std::uint64_t>(game, 0xc898) != 0) return 0;
                if (F<std::int32_t>(local, 0x30c) != 0) {
                    sub_1405c0d60(fmt, GB_GP(const char, 0x140ba8bc3));
                    return 0xffffffffu;
                }
                break;
            }
            if (F<std::int32_t>(other, 0x30c) != 0) {
                sub_1405c0d60(fmt, GB_GP(const char, 0x140ba8bc3));
                return 0xffffffffu;
            }
            sub_140305160(GB_GP(const char, 0x140ba8b28));
            F<std::uint32_t>(game, 0xd2d8) = 6;
            return 1;
        }
    }
    sub_140b99a80(GB_GP(const char, 0x140ba8a44));
}


namespace {

constexpr std::uint64_t kTradePhaseFmt = 0x140ba84ae;  // "Live native trade phase%u: %s"

inline std::uint64_t TradeFail(std::uint32_t phase, std::uint64_t msg_va) {
    sub_1405c0d60(GB_GP(const char, kTradePhaseFmt), phase, GB_GP(const char, msg_va));
    return 0xffffffffu;
}

// std::find_if over the inventory vector<{u16 id; u8 count; u8}> at +0xebb0.
inline char* FindItem(char* it, char* end, std::uint16_t id) {
    for (; it != end; it += 4)
        if (F<std::uint16_t>(it, 0) == id) return it;
    return nullptr;
}

// first player node (std::map at +0xed70) whose "remote" byte +0xa0 is clear
inline char* FirstLocalPlayer(char* game) {
    char* header = game + 0xed78;
    char* node = F<char*>(game, 0xed88);
    if (node == header) return nullptr;
    while (F<std::uint8_t>(node, 0xa0) != 0) {
        node = static_cast<char*>(sub_140aec260(node));
        if (node == header) return nullptr;
    }
    if (header == node) return nullptr;
    return node;
}

}  // namespace

// 0x14001fe30: live native trade self-test step (phases 0..16).
std::uint64_t LiveTradeStep(char* game, std::uint32_t held_arg, std::uint64_t /*unused*/) {
    std::uint32_t now = F<std::uint32_t>(game, 0x1cc);
    bool held = static_cast<std::uint8_t>(held_arg) != 0;
    std::uint32_t now_slot = now;
    std::uint32_t phase = F<std::uint32_t>(game, 0xc76c);
    if (now > 0x124f8) return TradeFail(phase, 0x140ba84a6);  // "timeout"
    char* ctx = game;
    char* dlg = game + 0xbb38;
    float pt[4];
    float pt2[4];
    RawString str;
    char alloc;
    std::uint32_t& sub_step = GB_G(std::uint32_t, 0x140dec2fc);
    std::uint32_t& sub_time = GB_G(std::uint32_t, 0x140dec2f8);

    switch (phase) {
    case 0:
        if (F<std::int32_t>(game, 0xe08) != 5) return 0;
        if (now <= 0x897) return 0;
        sub_14018e7f0(game + 0x11020, 0xd);
        sub_14001f7e0(game, &now_slot);
        return 0;

    case 1: {
        if (F<std::int32_t>(game, 0xe08) != 6) return 0;
        if (F<std::uint64_t>(game, 0xed98) != 2) return 0;
        if (F<std::uint64_t>(game, 0xc298) == 0) return 0;
        if (now - F<std::uint32_t>(game, 0xc770) <= 0x5db) return 0;
        char* begin = F<char*>(game, 0xebb0);
        char* end = F<char*>(game, 0xebb8);
        if (held) {
            char* key = FindItem(begin, end, 0x590);
            if (key == nullptr || F<std::uint8_t>(key, 2) == 0) {
                std::uint32_t asked = F<std::uint32_t>(game, 0xc774);
                if (asked == 0) {
                    sub_140075c40(&str, GB_GP(const char, 0x140ba84d0), &alloc);
                    {
                        DisposeGuard guard{&str};
                        sub_140002380(game + 0xdc00, &str);
                        guard.s = nullptr;
                    }
                    sub_140acf650(&str);
                    F<std::uint32_t>(game, 0xc774) = now != 0 ? now : 1u;
                    sub_140305160(GB_GP(const char, 0x140ba8528));
                    return 0;
                }
                if (now - asked <= 0x2710) return 0;
                return TradeFail(1, 0x140ba8590);
            }
            key = FindItem(begin, end, 0x590);
            if (key == nullptr || F<std::uint8_t>(key, 2) != 1) return TradeFail(1, 0x140ba85c3);
        } else {
            char* gems = FindItem(begin, end, 2);
            if (gems == nullptr || F<std::uint8_t>(gems, 2) != 10) return TradeFail(1, 0x140ba85d8);
            char* item = FindItem(begin, end, 0x28);
            if (item == nullptr || F<std::uint8_t>(item, 2) != 1) return TradeFail(1, 0x140ba85d8);
        }
        sub_140072850(game, 0xd);
        sub_14001f7e0(game, &now_slot);
        return 0;
    }

    case 2:
        if (!sub_1402f7930(game + 0xc778)) return 0;
        sub_140075c40(&str, GB_GP(const char, 0x140ba85f8), &alloc);
        {
            DisposeGuard guard{&str};
            sub_14006b830(game, &str);
            guard.s = nullptr;
        }
        sub_140acf650(&str);
        sub_14001f7e0(game, &now_slot);
        return 0;

    case 3:
        if (now - F<std::uint32_t>(game, 0xc770) <= 0x63) return 0;
        sub_140072850(game, 0xd);
        sub_14001f7e0(game, &now_slot);
        return 0;

    case 4: {
        if (F<std::uint64_t>(game, 0xc590) == 0) return 0;
        sub_1402db0b0(&str, game + 0xc4f0);
        if (str.n == 0 || now - F<std::uint32_t>(game, 0xc770) <= 0x257) {
            sub_140acf650(&str);
            return 0;
        }
        sub_140acf650(&str);
        std::uint32_t step = sub_step;
        std::uintptr_t slot_off;
        bool found = false;
        if (step == 3) {
            if (now - sub_time <= 0x2bb) return 0;
            if (held) {
                if (F<std::uint32_t>(game, 0xebe8) == 0x590) {
                    sub_14001f7e0(game, &now_slot);
                    return 0;
                }
                return TradeFail(F<std::uint32_t>(game, 0xc76c), 0x140ba8608);
            }
        } else if (held) {
            for (slot_off = 0xebda; slot_off <= 0xebe0; slot_off += 2) {
                if (F<std::uint16_t>(game, slot_off) == 0x590) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                if (step == 0) {
                    sub_1402ce160(pt, game + 0xc038);
                    float y = pt[1];
                    float x = pt[0];
                    sub_140061ac0(game, x, y);
                    sub_1400ed070(x, static_cast<float>(GB_G(std::int32_t, 0x140dec2bc)) *
                                         GB_G(const float, 0x140ba9d40), 0);
                    sub_1400ed0b0(game, x, static_cast<float>(GB_G(std::int32_t, 0x140dec2bc)) *
                                                GB_G(const float, 0x140ba9d40));
                    sub_step = 1;
                    sub_time = now;
                    return 0;
                }
                if (step == 1) {
                    if (now - sub_time <= 0x2bb) return 0;
                    char* begin = F<char*>(game, 0xebb0);
                    std::int64_t bytes = F<char*>(game, 0xebb8) - begin;
                    if (bytes == 0) return TradeFail(F<std::uint32_t>(game, 0xc76c), 0x140ba8628);
                    std::uint64_t count = static_cast<std::uint64_t>(bytes >> 2);
                    std::uint64_t i = 0;
                    std::uint32_t idx = 0;
                    while (F<std::uint16_t>(begin, i * 4) != 0x590) {
                        idx = idx + 1;
                        i = idx;
                        if (i >= count) return TradeFail(F<std::uint32_t>(game, 0xc76c), 0x140ba8628);
                    }
                    if (static_cast<std::int32_t>(idx) < 0)
                        return TradeFail(F<std::uint32_t>(game, 0xc76c), 0x140ba8628);
                    sub_1402cdf80(pt, game + 0xc038, idx);
                    sub_14001f810(&ctx, pt);
                    sub_step = 2;
                    sub_time = now;
                    return 0;
                }
                if (step == 2) {
                    if (now - sub_time <= 0x18f) return 0;
                    if (F<std::uint32_t>(game, 0xebe8) == 0x590) {
                        sub_1402ce160(pt2, game + 0xc038);
                        __builtin_memcpy(pt, pt2, 8);
                        sub_14001f810(&ctx, pt);
                        sub_step = 3;
                        sub_time = now;
                        return 0;
                    }
                    return TradeFail(F<std::uint32_t>(game, 0xc76c), 0x140ba8658);
                }
                return TradeFail(F<std::uint32_t>(game, 0xc76c), 0x140ba867e);
            }
        }
        if (!found) {
            // not held: tap the quick slot holding item 2
            for (slot_off = 0xebda; slot_off <= 0xebe0; slot_off += 2) {
                if (F<std::uint16_t>(game, slot_off) == 2) {
                    found = true;
                    break;
                }
            }
            if (!found) return TradeFail(F<std::uint32_t>(game, 0xc76c), 0x140ba867e);
        }
        sub_1402ce080(pt, game + 0xc038, static_cast<std::uint32_t>((slot_off - 0xebda) >> 1));
        sub_14001f810(&ctx, pt);
        sub_14001f7e0(game, &now_slot);
        return 0;
    }

    case 5: {
        std::int32_t sel = F<std::int32_t>(game, 0xebe8);
        if (held) {
            if (sel != 0x590) return 0;
            sub_1402db000(pt2, game + 0xc4f0);
            __builtin_memcpy(pt, pt2, 8);
            sub_14001f810(&ctx, pt);
            sub_14001f7e0(game, &now_slot);
            F<std::uint32_t>(game, 0xc76c) = 8;
            F<std::uint32_t>(game, 0xc770) = now;
        } else {
            if (sel != 2) return 0;
            sub_1402db000(pt2, game + 0xc4f0);
            sub_140061ac0(game, pt2[0], pt2[1]);
            sub_14001f7e0(game, &now_slot);
        }
        return 0;
    }

    case 6: {
        if (!sub_140008db0(dlg)) return 0;
        if (!sub_140076850(game + 0xbf28, GB_GP(const char, 0x140ba869c))) return 0;
        if (F<std::uint8_t>(game, 0xc64a) == 0) return TradeFail(F<std::uint32_t>(game, 0xc76c), 0x140ba86a8);
        sub_1402db000(pt, game + 0xc4f0);
        sub_1400ed0b0(game, pt[0], pt[1]);
        sub_140075c40(&str, GB_GP(const char, 0x140ba86de), &alloc);
        bool has_field;
        {
            DisposeGuard guard{&str};
            has_field = sub_1402adcd0(dlg, &str);
            guard.s = nullptr;
        }
        int left = 8;
        sub_140acf650(&str);
        if (!has_field) return TradeFail(F<std::uint32_t>(game, 0xc76c), 0x140ba86e4);
        do {
            sub_1402b5330(dlg, 8);
            --left;
        } while (left != 0);
        sub_140075c40(&str, GB_GP(const char, 0x140ba86fb), &alloc);
        {
            DisposeGuard guard{&str};
            sub_14006b830(game, &str);
            guard.s = nullptr;
        }
        sub_140acf650(&str);
        sub_14001f7e0(game, &now_slot);
        return 0;
    }

    case 7:
        if (now - F<std::uint32_t>(game, 0xc770) <= 0x63) return 0;
        sub_140075c40(&str, GB_GP(const char, 0x140ba86fd), &alloc);
        {
            DisposeGuard guard{&str};
            sub_1402ade20(pt, dlg, &str);
            sub_14001f810(&ctx, pt);
            guard.s = nullptr;
        }
        sub_140acf650(&str);
        sub_14001f7e0(game, &now_slot);
        return 0;

    case 8: {
        if (sub_1402ad230(dlg)) return 0;
        if (F<std::uint64_t>(game, 0xc298) == 0) return 0;
        if (F<std::uint8_t>(game, 0xc360) != 0) return 0;
        sub_1402db0b0(&str, game + 0xc4f0);
        bool same;
        {
            DisposeGuard guard{&str};
            same = sub_140076850(&str, GB_GP(const char, 0x140ba8707));
            guard.s = nullptr;
        }
        if (!same) {
            sub_140acf650(&str);
            return 0;
        }
        sub_140acf650(&str);
        if (F<std::uint8_t>(game, 0xc64a) != 0) return TradeFail(F<std::uint32_t>(game, 0xc76c), 0x140ba8718);
        std::uint32_t since = F<std::uint32_t>(game, 0xc774);
        if (since == 0) {
            F<std::uint32_t>(game, 0xc774) = now;
            return 0;
        }
        if (now - since <= 0x95f) return 0;
        sub_1402daf50(pt, game + 0xc4f0, 1);
        sub_14001f810(&ctx, pt);
        sub_14001f7e0(game, &now_slot);
        return 0;
    }

    case 9: {
        if (!sub_140008db0(dlg)) return 0;
        if (!sub_140076850(game + 0xbf28, GB_GP(const char, 0x140ba8740))) return 0;
        char* begin = F<char*>(game, 0xebb0);
        char* end = F<char*>(game, 0xebb8);
        if (held) {
            char* key = FindItem(begin, end, 0x590);
            if (key == nullptr || F<std::uint8_t>(key, 2) != 1)
                return TradeFail(F<std::uint32_t>(game, 0xc76c), 0x140ba8750);
        } else {
            char* gems = FindItem(begin, end, 2);
            if (gems == nullptr || F<std::uint8_t>(gems, 2) != 10)
                return TradeFail(F<std::uint32_t>(game, 0xc76c), 0x140ba8750);
        }
        char* lock = FindItem(begin, end, 4);
        if (lock != nullptr && F<std::uint8_t>(lock, 2) != 0)
            return TradeFail(F<std::uint32_t>(game, 0xc76c), 0x140ba8750);
        if (held) {
            if (F<std::int32_t>(game, 0xc774) != -1) {
                sub_140075c40(&str, GB_GP(const char, 0x140ba877c), &alloc);
                {
                    DisposeGuard guard{&str};
                    sub_1402ade20(pt, dlg, &str);
                    guard.s = nullptr;
                }
                sub_140acf650(&str);
                std::uint32_t since = F<std::uint32_t>(game, 0xc774);
                if (since == 0) {
                    float progress = sub_1402ae5b0(F<void*>(game, 0xbd78));
                    float y = pt[1];
                    float x = pt[0];
                    sub_140305160(GB_GP(const char, 0x140ba8788), static_cast<double>(x), static_cast<double>(y),
                                  static_cast<double>(progress));
                    sub_140061ac0(game, x, y);
                    F<std::uint32_t>(game, 0xc774) = now;
                    return 0;
                }
                if (now - since <= 0xc7) return 0;
                float y = pt[1] - GB_G(const float, 0x140ba9d44);
                float x = pt[0];
                sub_1400ed070(x, y, 0);
                sub_1400ed0b0(game, x, y);
                F<std::uint32_t>(game, 0xc770) = now;
                F<std::uint32_t>(game, 0xc774) = 0xffffffffu;
                return 0;
            }
            if (now - F<std::uint32_t>(game, 0xc770) <= 0x12b) return 0;
            sub_140075c40(&str, GB_GP(const char, 0x140ba87c4), &alloc);
            {
                DisposeGuard guard{&str};
                sub_1402ade20(pt, dlg, &str);
                guard.s = nullptr;
            }
            sub_140acf650(&str);
            float progress = sub_1402ae5b0(F<void*>(game, 0xbd78));
            sub_140305160(GB_GP(const char, 0x140ba87d8), static_cast<double>(pt[0]), static_cast<double>(pt[1]),
                          static_cast<double>(progress));
        }
        sub_140075c40(&str, GB_GP(const char, 0x140ba87c4), &alloc);
        {
            DisposeGuard guard{&str};
            sub_1402ade20(pt, dlg, &str);
            sub_14001f810(&ctx, pt);
            guard.s = nullptr;
        }
        sub_140acf650(&str);
        sub_14001f7e0(game, &now_slot);
        return 0;
    }

    case 10: {
        if (sub_1402ad230(dlg)) return 0;
        if (F<std::uint64_t>(game, 0xc590) != 0) return 0;
        if (now - F<std::uint32_t>(game, 0xc770) <= 0x4af) return 0;
        char* begin = F<char*>(game, 0xebb0);
        char* end = F<char*>(game, 0xebb8);
        if (begin == end) return TradeFail(10, 0x140ba880e);
        if (held) {
            char* key = FindItem(begin, end, 0x590);
            if (key != nullptr && F<std::uint8_t>(key, 2) != 0) return TradeFail(10, 0x140ba880e);
        } else {
            char* gems = FindItem(begin, end, 2);
            if (gems == nullptr || F<std::uint8_t>(gems, 2) != 7) return TradeFail(10, 0x140ba880e);
            char* item = FindItem(begin, end, 0x28);
            if (item == nullptr || F<std::uint8_t>(item, 2) != 1) return TradeFail(10, 0x140ba880e);
        }
        char* lock = FindItem(begin, end, 4);
        if (lock == nullptr || F<std::uint8_t>(lock, 2) != 5) return TradeFail(10, 0x140ba880e);
        if (held) {
            char* player = FirstLocalPlayer(game);
            if (player == nullptr) return TradeFail(10, 0x140ba8827);
            char* tiles = F<char*>(game, 0xec98);
            std::uint64_t size =
                static_cast<std::uint64_t>((F<char*>(game, 0xeca0) - tiles) >> 3) * 0xef7bdef7bdef7bdfull;
            std::uint32_t base = static_cast<std::uint32_t>(F<std::int32_t>(game, 0xec68) * 5);
            std::uint64_t i4 = static_cast<std::uint32_t>(base + 4);
            if (i4 >= size) sub_140b99ad0(GB_GP(const char, 0x140ba8848), i4, size);
            char* t4 = tiles + i4 * 0xf8;
            std::uint64_t i5 = static_cast<std::uint32_t>(base + 5);
            if (i5 >= size) sub_140b99ad0(GB_GP(const char, 0x140ba8848), i5, size);
            if (F<std::uint8_t>(t4, 0x1c) != 3) return TradeFail(10, 0x140ba8898);
            char* extra = F<char*>(t4, 0xa8);
            if (F<char*>(t4, 0xb0) - extra != 10) return TradeFail(10, 0x140ba8898);
            std::int32_t owner = F<std::int32_t>(player, 0x4c);
            if (owner != static_cast<std::int32_t>(sub_14073e870(extra + 2))) return TradeFail(10, 0x140ba8898);
            char* t5 = tiles + i5 * 0xf8;
            if (F<std::uint8_t>(t5, 0x1c) != 0x2c) return TradeFail(10, 0x140ba8898);
            extra = F<char*>(t5, 0xa8);
            if (F<char*>(t5, 0xb0) - extra != 10) return TradeFail(10, 0x140ba8898);
            if (owner != static_cast<std::int32_t>(sub_14073e870(extra + 2))) return TradeFail(10, 0x140ba8898);
        }
        sub_1402ce100(pt2, game + 0xc038);
        __builtin_memcpy(pt, pt2, 8);
        sub_14001f810(&ctx, pt);
        sub_14001f7e0(game, &now_slot);
        return 0;
    }

    case 11: {
        std::int32_t sel = F<std::int32_t>(game, 0xebe8);
        if (sel == 0x12) {
            sub_1402ce100(pt, game + 0xc038);
            sub_14001f810(&ctx, pt);
            return 0;
        }
        if (sel != 0x20) return 0;
        std::uint32_t since = F<std::uint32_t>(game, 0xc774);
        if (since == 0) {
            sub_140072850(game, 0x4000004f);
            F<std::uint32_t>(game, 0xc774) = now;
            return 0;
        }
        if (now - since <= 0x257) return 0;
        sub_14006c810(game);
        char* player = FirstLocalPlayer(game);
        if (player == nullptr) return TradeFail(F<std::uint32_t>(game, 0xc76c), 0x140ba88d8);
        char* node = F<char*>(game, 0x3be8);
        if (node == nullptr) return TradeFail(F<std::uint32_t>(game, 0xc76c), 0x140ba88d8);
        char* header = game + 0x3be0;
        std::int32_t key = F<std::int32_t>(player, 0x20);
        char* pos = header;
        while (node != nullptr) {
            if (key > F<std::int32_t>(node, 0x20)) {
                node = F<char*>(node, 0x18);
            } else {
                pos = node;
                node = F<char*>(node, 0x10);
            }
        }
        if (header == pos || key < F<std::int32_t>(pos, 0x20))
            return TradeFail(F<std::uint32_t>(game, 0xc76c), 0x140ba88d8);
        __builtin_memcpy(pt, pos + 0x24, 8);
        sub_14001f810(&ctx, pt);
        sub_14001f7e0(game, &now_slot);
        return 0;
    }

    case 12: {
        if (!sub_140008db0(dlg)) return 0;
        if (!sub_140076850(game + 0xbf28, GB_GP(const char, 0x140ba88f9))) return 0;
        sub_140075c40(&str, GB_GP(const char, 0x140ba88ff), &alloc);
        {
            DisposeGuard guard{&str};
            sub_1402ade20(pt2, dlg, &str);
            guard.s = nullptr;
        }
        sub_140acf650(&str);
        sub_140305160(GB_GP(const char, 0x140ba8910), static_cast<double>(pt2[0]), static_cast<double>(pt2[1]));
        __builtin_memcpy(pt, pt2, 8);
        sub_14001f810(&ctx, pt);
        sub_14001f7e0(game, &now_slot);
        return 0;
    }

    case 13: {
        std::uint32_t elapsed = now - F<std::uint32_t>(game, 0xc770);
        bool open = sub_1402ad230(dlg);
        if (elapsed > 0xbb8) return TradeFail(0xd, open ? 0x140ba8448 : 0x140ba8478);
        if (open) return 0;
        if (F<std::uint64_t>(game, 0xc590) == 0) return 0;
        if (elapsed <= 0x257) return 0;
        sub_1402daf50(pt, game + 0xc4f0, 0);
        sub_14001f810(&ctx, pt);
        sub_14001f7e0(game, &now_slot);
        return 0;
    }

    case 14:
        if (F<std::uint64_t>(game, 0xc590) != 0) return 0;
        if (now - F<std::uint32_t>(game, 0xc770) <= 0x257) return 0;
        sub_140072850(game, 0x1b);
        sub_14001f7e0(game, &now_slot);
        return 0;

    case 15: {
        char** menu = F<char**>(game, 0xbab8);
        if (menu == nullptr || *menu == nullptr) return 0;
        if (F<std::uint8_t>(game, 0xbb04) != 0) return 0;
        if (now - F<std::uint32_t>(game, 0xc770) <= 0x257) return 0;
        sub_140075c40(&str, GB_GP(const char, 0x140ba893a), &alloc);
        {
            DisposeGuard guard{&str};
            sub_14028aa20(pt, game + 0xbaa8, &str);
            sub_14001f810(&ctx, pt);
            guard.s = nullptr;
        }
        sub_140acf650(&str);
        sub_14001f7e0(game, &now_slot);
        return 0;
    }

    case 16:
        if (F<std::int32_t>(game, 0xe08) != 5) return 0;
        if (F<std::uint8_t>(game, 0xedbc) != 0) return 0;
        if (F<std::uint64_t>(game, 0xc590) != 0) return 0;
        if (sub_1402ad230(dlg)) return 0;
        if (F<std::uint64_t>(game, 0xc298) != 0) return 0;
        if (now - F<std::uint32_t>(game, 0xc770) <= 0x257) return 0;
        sub_140305160(GB_GP(const char, 0x140ba8940));
        return 1;

    default:
        return 0;
    }
}


// 0x14001e9c0: world-entered handler (lambda, captures the game pointer):
// resets per-world state, resends the skin colour, retires the world-select
// world object, reapplies avatar defaults and switches to state 6.
std::uint64_t OnWorldEntered(char** ctx) {
    sub_14000de10(*ctx);
    sub_1407f4180(*ctx + 0xf168);
    {
        char* g = *ctx;
        F<std::uint8_t>(g, 0xd280) = 1;
        sub_1403c5240(g + 0xb9a8);
    }
    {
        char* g = *ctx;
        sub_140006e40(g + 0xb998);
        void* old = F<void*>(g, 0xb980);
        F<void*>(g, 0xb980) = nullptr;
        if (old != nullptr) {
            sub_1405f0550(old);
            sub_140af1ff0(old, 0xf8);
        }
        F<std::uint8_t>(g, 0xb988) = 0;
        std::uint64_t v = 0x100000000ull;
        __builtin_memcpy(g + 0xb98c, &v, 8);
    }
    sub_14039eef0(*ctx + 0xb578);
    sub_1402af2d0(*ctx + 0xbb38, 0, 1, 0);

    char* g = *ctx;
    F<std::uint32_t>(g, 0xd27c) = 0;
    char* options = g + 0xd5a8;
    F<std::uint32_t>(g, 0xd284) = 0;
    RawString key;
    key.p = key.buf;
    __builtin_memcpy(key.buf, "sendSkinColor", 14);
    key.n = 0xd;
    char* var = static_cast<char*>(sub_1405cfad0(options, &key));
    bool send = true;
    if (F<std::int32_t>(var, 0) == 0) {
        F<std::int32_t>(var, 0) = 5;
        F<std::uint32_t>(var, 0x10) = 0;
        char* sig = F<char*>(var, 0x40);
        if (sig == nullptr) {
            DisposeInline(&key);
            send = false;
        } else {
            sub_140088ca0(F<void*>(sig, 8), var);
        }
    }
    if (send) {
        std::uint32_t value = F<std::uint32_t>(var, 0x10);
        DisposeInline(&key);
        if (value != 0) {
            char* g2 = *ctx;
            char alloc;
            sub_140075c40(&key, GB_GP(const char, 0x140ba7a19), &alloc);
            DisposeGuard key_guard{&key};
            char* color = static_cast<char*>(sub_1405cfad0(options, &key));
            RawString num;
            if (F<std::int32_t>(color, 0) == 0) {
                F<std::int32_t>(color, 0) = 5;
                F<std::uint32_t>(color, 0x10) = 0;
                std::uint32_t c = 0;
                char* sig = F<char*>(color, 0x40);
                if (sig != nullptr) {
                    sub_140088ca0(F<void*>(sig, 8), color);
                    c = F<std::uint32_t>(color, 0x10);
                }
                sub_140001770(&num, c);
            } else {
                sub_140001770(&num, F<std::uint32_t>(color, 0x10));
            }
            {
                DisposeGuard num_guard{&num};
                RawString* r1 = static_cast<RawString*>(
                    sub_140acf670(&num, 0, 0, GB_GP(const char, 0x140ba7a23), 0x15));
                RawString tmp;
                MoveConstruct(&tmp, r1);
                // the length_error landing pad only disposes num and key
                if (tmp.n == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140ba780a));
                DisposeGuard tmp_guard{&tmp};
                RawString* r2 = sub_140ad2390(&tmp, GB_GP(const char, 0x140ba7881), 1);
                RawString msg;
                MoveConstruct(&msg, r2);
                {
                    DisposeGuard msg_guard{&msg};
                    sub_140002380(g2 + 0xdc00, &msg);
                    msg_guard.s = nullptr;
                }
                DisposeInline(&msg);
                tmp_guard.s = nullptr;
                DisposeInline(&tmp);
                num_guard.s = nullptr;
                DisposeInline(&num);
            }
            key_guard.s = nullptr;
            DisposeInline(&key);
            sub_140075c40(&key, GB_GP(const char, 0x140ba7a39), &num);
            {
                DisposeGuard guard{&key};
                char* flag = static_cast<char*>(sub_1405cfad0(options, &key));
                char* sig = F<char*>(flag, 0x40);
                F<std::int32_t>(flag, 0) = 5;
                F<std::uint32_t>(flag, 0x10) = 0;
                if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), flag);
                guard.s = nullptr;
            }
            DisposeInline(&key);
            sub_140101db0(*ctx + 0xd4e0);
        }
    }

    g = *ctx;
    sub_140183450(g + 0x11020);
    sub_14018cb00(g + 0x11020);
    sub_140006e40(g + 0x11288);
    sub_140186fb0(g + 0x11020);
    bool retire = true;
    if (F<std::uint64_t>(g, 0x112a8) != 0) {
        sub_140183450(g + 0x11020);
        sub_14018cb00(g + 0x11020);
        sub_140006e40(g + 0x112c0);
        void* w = F<void*>(g, 0x112a8);
        F<std::uint64_t>(g, 0x112b8) = 0;
        F<std::uint8_t>(g, 0x112d8) = 0;
        F<std::uint64_t>(g, 0x112a8) = 0;
        F<std::uint64_t>(g, 0x112b0) = 0;
        if (w != nullptr) {
            sub_1405f0550(w);
            sub_140af1ff0(w, 0xf8);
        }
        w = F<void*>(g, 0x110a8);
        F<std::uint64_t>(g, 0x110a8) = 0;
        if (w == nullptr) {
            retire = false;
        } else {
            sub_1405f0550(w);
            sub_140af1ff0(w, 0xf8);
        }
    }
    if (retire && F<void*>(g, 0x110a8) != nullptr) {
        sub_1405f1340(F<void*>(g, 0x110a8));
        sub_1405ed760(F<void*>(g, 0x110a8), 0);
        char* w = F<char*>(g, 0x110a8);
        RawString name;
        RawString alloc_slot;
        sub_140075c40(&name, GB_GP(const char, 0x140ba7a47), &alloc_slot);
        {
            DisposeGuard guard{&name};
            sub_140ad2440(w + 0x28, &name);
            guard.s = nullptr;
        }
        DisposeInline(&name);
        void* owned = F<void*>(g, 0x110a8);
        F<std::uint64_t>(g, 0x110a8) = 0;
        struct OwnedGuard {
            void* p;
            bool active;
            ~OwnedGuard() {
                if (active) {
                    void* tmp = p;
                    sub_14007d7e0(&tmp);  // unique_ptr<World> destructor
                }
            }
        } owned_guard{owned, true};
        std::uint32_t stamp = sub_1400eeb70();
        char* end = F<char*>(g, 0x11108);
        char* cap = F<char*>(g, 0x11110);
        if (end != cap) {
            F<void*>(end, 0) = owned;
            end += 0x10;
            F<std::uint32_t>(end, -8) = stamp;
            F<char*>(g, 0x11108) = end;
        } else {
            char* begin = F<char*>(g, 0x11100);
            std::uint64_t used = static_cast<std::uint64_t>(end - begin);
            std::uint64_t count = static_cast<std::uint64_t>(static_cast<std::int64_t>(used) >> 4);
            if (count == 0x7ffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140ba7a5b));
            std::uint64_t grow = count != 0 ? count : 1;
            std::uint64_t n = grow + count;
            if (n > 0x7ffffffffffffffull) n = 0x7ffffffffffffffull;
            std::uint64_t bytes = n << 4;
            char* mem = static_cast<char*>(sub_140af2030(bytes));
            F<void*>(mem, used) = owned;
            F<std::uint32_t>(mem, used + 8) = stamp;
            char* out = mem;
            if (end != begin) {
                char* last = mem + (end - begin);
                char* in = begin;
                do {
                    std::uint64_t q = F<std::uint64_t>(in, 0);
                    out += 0x10;
                    in += 0x10;
                    F<std::uint64_t>(out, -0x10) = q;
                    F<std::uint32_t>(out, -8) = F<std::uint32_t>(in, -8);
                } while (out != last);
            }
            char* new_end = out + 0x10;
            if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(cap - begin));
            F<char*>(g, 0x11100) = mem;
            F<char*>(g, 0x11108) = new_end;
            F<char*>(g, 0x11110) = mem + bytes;
        }
        owned_guard.active = false;
    }

    {
        std::uint64_t first = F<std::uint64_t>(g, 0x11140);
        if (first != F<std::uint64_t>(g, 0x11148)) F<std::uint64_t>(g, 0x11148) = first;
    }
    F<std::uint8_t>(g, 0x11261) = 0;
    F<std::uint16_t>(g, 0x1125c) = 0;
    char* gc = *ctx;
    F<std::uint64_t>(g, 0x11138) = 0;
    F<std::uint64_t>(g, 0x11118) = 0;
    F<std::uint64_t>(g, 0x11120) = 0;
    F<std::uint64_t>(g, 0x11128) = 0;
    F<std::uint64_t>(g, 0x11130) = 0;
    sub_1402dc080(gc + 0xc4f0);
    sub_14028d230(*ctx + 0xbaa8);
    {
        char* g3 = *ctx;
        F<std::uint8_t>(g3, 0xca00) = 0;
        sub_1400032c0(g3 + 0x2220);
    }

    char* a = *ctx;
    F<std::uint64_t>(a, 0x2300) = 0;
    F<std::int32_t>(a, 0x2308) = -1;
    F<std::uint8_t>(a, 0x2314) = 0;
    F<std::uint32_t>(a, 0x32e8) = 0;
    F<std::uint32_t>(a, 0x32f4) = 0xc8;
    int r = rand();
    F<std::int64_t>(a, 0x3300) = -1;
    float f = static_cast<float>(r) / GB_G(const float, 0x140ba83e0);
    f = f * GB_G(const float, 0x140ba83e4);
    char* stats = F<char*>(a, 0x3398);
    f = f + GB_G(const float, 0x140ba83e8);
    F<std::uint16_t>(a, 0x2ae8) = 0;
    F<std::uint64_t>(a, 0x3cc0) = 0;
    F<std::uint64_t>(a, 0x2ae0) = 0;
    {
        std::uint64_t z = 0;
        __builtin_memcpy(a + 0x346c, &z, 8);
    }
    F<float>(a, 0x32f8) = f;
    F<float>(a, 0x32f0) = f;
    if (stats != nullptr) {
        F<std::int32_t>(a, 0x3348) += F<std::int32_t>(stats, 0xb4);
        F<std::int32_t>(a, 0x334c) += F<std::int32_t>(stats, 0xb8);
        F<std::int32_t>(a, 0x3350) += F<std::int32_t>(stats, 0xc0);
        F<std::int32_t>(a, 0x3354) += F<std::int32_t>(stats, 0xd4);
        F<std::int32_t>(a, 0x3358) += F<std::int32_t>(stats, 0xbc);
    }
    char* ctrl = F<char*>(a, 0x33a0);
    F<std::uint64_t>(a, 0x3398) = 0;
    F<std::uint64_t>(a, 0x33a0) = 0;
    if (ctrl != nullptr) ReleaseInline(ctrl);
    char* anim = F<char*>(a, 0x3b20);
    if (anim != nullptr) {
        F<std::uint32_t>(anim, 0x1c0) = 0;
        F<std::uint32_t>(anim, 0x1f8) = 0;
        F<std::uint8_t>(anim, 0x1fc) = 0;
        F<std::uint64_t>(anim, 0x1d0) = 0;
        F<std::uint32_t>(anim, 0x1d8) = 0;
    }
    F<std::int32_t>(a, 0x32ec) += 1;

    g = *ctx;
    sub_1401dd540(g + 0x2220, g + 0xec30, g + 0xeb80);
    g = *ctx;
    char* lua = g + 0x2220;
    if (F<std::uint8_t>(g, 0xedbc) != 0) {
        std::uint64_t fn[4];
        fn[0] = reinterpret_cast<std::uint64_t>(g + 0xec30);
        fn[1] = reinterpret_cast<std::uint64_t>(g + 0xeb80);
        fn[2] = reinterpret_cast<std::uint64_t>(GB_G(void*, 0x140ba83f0));
        fn[3] = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x14024dca0));
        using Manager = void (*)(void*, void*, int);
        struct FnGuard {
            std::uint64_t* f;
            ~FnGuard() {
                if (f != nullptr && f[2] != 0) reinterpret_cast<Manager>(f[2])(f, f, 3);
            }
        } fn_guard{fn};
        sub_1401d1ed0(lua, GB_GP(const char, 0x140ba7a75), g + 0xeb80, fn);
        fn_guard.f = nullptr;
        if (fn[2] != 0) reinterpret_cast<Manager>(fn[2])(fn, fn, 3);
        lua = *ctx + 0x2220;
    }
    sub_1401e2770(lua, GB_G(const float, 0x140ba83ec), 1000);
    g = *ctx;
    sub_1400eebb0(g + 0xe90, F<std::uint32_t>(g, 0xec68), F<std::uint32_t>(g, 0xec6c));
    sub_14006d8d0(*ctx);
    {
        char* g4 = *ctx;
        alignas(16) std::uint8_t zero[0x84] = {};
        alignas(16) std::uint8_t out[0xd0];
        sub_140791ac0(out, zero);
        __builtin_memcpy(g4 + 0xca34, out, 0xc2);
    }
    {
        void* obj = sub_14030d300();
        GB_VCALL(void(void*), obj, 0x50)(obj);
    }
    g = *ctx;
    std::uint32_t arg5 = F<std::uint32_t>(g, 0xebf0);
    std::uint32_t arg4 = F<std::uint32_t>(g, 0xebe8);
    F<std::int32_t>(g, 0xe08) = 6;
    sub_140060f10(g, g + 0xeb80, g + 0xeba8, arg4, arg5);
    char* gd = *ctx;
    std::uint64_t result;
    if (F<std::uint8_t>(gd, 0xd2c8) != 0) {
        char* s = sub_140008d50();
        result = sub_1405ccfa0(static_cast<std::uint8_t>(F<std::uint8_t>(s, 0x1e4) ^ 1));
        gd = *ctx;
    } else {
        result = F<std::uint32_t>(gd, 0x1cc);
    }
    F<std::uint32_t>(gd, 0xd2f4) = static_cast<std::uint32_t>(result);
    return result;
}

}  // namespace gt::testharness

GB_HOOK(0x14001f640, gt::testharness::GameTimeStamp)
GB_HOOK(0x14001f700, gt::testharness::DestroyDummyItemVector)
GB_HOOK(0x14001f7b0, gt::testharness::DestroyDummySlotVector)
GB_HOOK(0x14001f7e0, gt::testharness::TradeAdvancePhase)
GB_HOOK(0x14001f810, gt::testharness::TradeTapAt)
GB_HOOK(0x14001f920, gt::testharness::TradeFixtureStart)
GB_HOOK(0x140021c30, gt::testharness::DummyWrenchPointer)
GB_HOOK(0x140021d00, gt::testharness::ConstructStringPair)
GB_HOOK(0x140021e40, gt::testharness::EnterState5)
GB_HOOK(0x140021fe0, gt::testharness::CopyAssignRecord)
GB_HOOK(0x140021350, gt::testharness::IconStateVerifyStep)
GB_HOOK(0x14001fe30, gt::testharness::LiveTradeStep)
GB_HOOK(0x14001e9c0, gt::testharness::OnWorldEntered)
