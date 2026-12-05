// Batch gt-0487 (index 486): gt-app functions at 0x140810bf0..0x1408193c0
// (world / tiles / rendering: native background family host, Background base,
// WorldHazeBackground std::function managers).  Translated from
// rebuild-asm/text/chunks/14080f0c0.asm and the ida-full Hex-Rays output.
//
// Names come from string evidence in the bodies ("NativeBackgroundFamilyHost",
// "Background base word", "FindNextTileByItemID", RTTI of the lambda managers);
// where no name is proven the function keeps its sub_<va> name inside
// gt::world.  The very large bodies (0x140810c50, 0x1408165d0) and several
// medium ones are listed as skipped in work/manifest/batch_486.json.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
[[noreturn]] void sub_140b95f10(const char* name, const char* msg);   // throws logic_error(name + ": " + msg)
[[noreturn]] void sub_140b99cb0();                                    // std::__throw_bad_function_call
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* exc, const char* what);                      // std::logic_error::logic_error(const char*)
void sub_140aa5c90(void* exc, void* what);                            // std::logic_error::logic_error(const std::string&)
void sub_140aa5e20(void* exc);                                        // std::logic_error::~logic_error
void sub_140aa9330(void* exc, const char* what);                      // std::out_of_range::out_of_range(const char*)
void sub_140aa9490(void* exc);                                        // std::out_of_range::~out_of_range
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void sub_140acf650(void* str);                                        // std::__cxx11::string::~basic_string
void sub_1400883a0(void* str, const char* data, std::uint64_t len);   // string construct from (data, len)
void sub_140075c40(void* str, const char* s, void* alloc);            // string(const char*, const allocator&)
void* sub_140ad0ee0(void* str, const char* s);                        // string::append(const char*)
void sub_140ad27c0(void* dst, void* src);                             // string(string&&)
void sub_140077ea0(void* result, void* lhs, void* rhs);               // operator+(string&&, const string&)
void sub_140b95ff9(void* result, std::int32_t value);                 // std::to_string(int)
void* sub_140af27e0(void* p, void* src_ti, void* dst_ti, std::int64_t hint);  // __dynamic_cast
void* sub_14030d300();
void* sub_140008d50();
void* sub_1405cfad0(void* map, void* key);
void sub_140088ca0(void* a, void* entry);
void sub_140628ce0(void* p);
void sub_140628fe0(void* p);
void* sub_14081a000(void* fnmap, const char* name);
void sub_140813590(void* bg, float volume);

// Original defaults compared against vtable slots (address only).
void sub_14080f520();
void sub_14080f600();
void sub_1404b42f0();  // nullsub_186
void sub_14018f810();  // nullsub_114
void sub_1404003b0();
void sub_14061faf0();
void sub_1405c0240();
}

namespace gt::world {

namespace {

template <typename T>
inline T& F(void* base, std::size_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

inline char* At(void* base, std::size_t off) { return static_cast<char*>(base) + off; }

template <typename Fn>
inline bool SameFn(Fn* p, void (*orig)()) {
    return reinterpret_cast<void*>(p) == reinterpret_cast<void*>(orig);
}

// libstdc++ __cxx11::basic_string layout (32 bytes).
struct GStr {
    char* p;
    std::uint64_t len;
    std::uint64_t buf[2];
};
static_assert(sizeof(GStr) == 32);

// Inline _M_dispose exactly as the original emits it.
inline void StrDispose(GStr* s) {
    if (s->p != reinterpret_cast<char*>(s->buf)) sub_140af1ff0(s->p, s->buf[0] + 1);
}

struct StrGuard {  // landing pad: std::string destructor
    void* s;
    bool armed;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct ExcGuard {  // landing pad: __cxa_free_exception
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

// throw std::logic_error(msg); typeinfo pointer read from 0x140d06a10
[[noreturn]] void ThrowLogicError(const char* msg) {
    void* exc = sub_140af2120(16);
    {
        ExcGuard guard{exc, true};
        sub_140aa5ba0(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// throw std::out_of_range(msg); typeinfo pointer read from 0x140d06a60
[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* exc = sub_140af2120(16);
    {
        ExcGuard guard{exc, true};
        sub_140aa9330(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// Release a sound/handle slot through the audio-like singleton (vtable +0x30).
inline void ReleaseHandle(void* handle) {
    void* svc = sub_14030d300();
    auto fn = GB_VCALL(void(void*, void*), svc, 0x30);
    if (!SameFn(fn, &sub_1404b42f0)) fn(svc, handle);
}

}  // namespace

// 0x140810bf0: Background_Haze SetColor stub of a non-haze background.
void sub_140810bf0(void* self) {
    const char* name = GB_VCALL(const char*(void*), self, 0x10)(self);
    sub_140b95f10(name, GB_GP(const char, 0x140cbc180));
}

// 0x140810c10: background without native SetupFromTile.
void sub_140810c10(void* self) {
    const char* name = GB_VCALL(const char*(void*), self, 0x10)(self);
    sub_140b95f10(name, GB_GP(const char, 0x140cbc1c1));
}

// 0x140810c30: Background_Pineapple SetupSpecific stub of a non-pineapple background.
void sub_140810c30(void* self) {
    const char* name = GB_VCALL(const char*(void*), self, 0x10)(self);
    sub_140b95f10(name, GB_GP(const char, 0x140cbc1e0));
}

// 0x140813480
void sub_140813480(void* self) {
    void* host = F<void*>(self, 0x28);
    if (F<void*>(host, 0x150) != nullptr) {
        char flag = 1;
        F<void (*)(void*, char*)>(host, 0x158)(At(host, 0x140), &flag);
    }
    void* obj = F<void*>(self, 0x40);
    auto fn = GB_VCALL(void(void*, std::int32_t), obj, 0x10);
    if (!SameFn(fn, &sub_14080f520)) {
        fn(obj, 1);
        return;
    }
    if (F<std::uint8_t>(obj, 0xb4) != 0) return;
    if (F<void*>(obj, 0x98) != nullptr) {
        ReleaseHandle(F<void*>(obj, 0x98));
        F<void*>(obj, 0x98) = nullptr;
    }
    if (F<void*>(obj, 0xa0) != nullptr) {
        ReleaseHandle(F<void*>(obj, 0xa0));
        F<void*>(obj, 0xa0) = nullptr;
    }
    F<std::uint8_t>(obj, 0xa8) = 0;
    F<std::uint8_t>(obj, 0xb4) = 1;
}

// 0x140813590: Background base UpdateSFXVolume (reads "music_vol").
void sub_140813590_impl(void* self, float volume) {
    void* words = F<void*>(self, 0x18);
    if (static_cast<std::uint64_t>(F<std::uint64_t>(self, 0x20) - 4) <= 0x6b)
        ThrowOutOfRange(GB_GP(const char, 0x140cbc4fc));  // "Background base word"
    void* host = F<void*>(self, 0x28);
    float base = F<float>(words, 0x6c);
    if (F<void*>(host, 0x50) == nullptr) sub_140b99cb0();
    void** cfg = F<void** (*)(void*)>(host, 0x58)(At(host, 0x40));

    GStr key;
    key.p = reinterpret_cast<char*>(key.buf);
    key.buf[0] = 0x6f765f636973756dull;  // "music_vo"
    reinterpret_cast<char*>(key.buf)[8] = 'l';
    reinterpret_cast<char*>(key.buf)[9] = 0;
    key.len = 9;
    StrGuard guard{&key, true};

    host = F<void*>(self, 0x28);
    if (F<void*>(host, 0x70) != nullptr) F<void (*)(void*, GStr*)>(host, 0x78)(At(host, 0x60), &key);
    void* entry = sub_1405cfad0(*cfg, &key);
    float factor;
    if (F<std::int32_t>(entry, 0) == 0) {
        void* src = F<void*>(entry, 0x40);
        F<std::int32_t>(entry, 0) = 1;
        F<std::int32_t>(entry, 0x10) = 0;
        if (src == nullptr) {
            factor = 0.0f;
        } else {
            sub_140088ca0(F<void*>(src, 8), entry);
            factor = F<float>(entry, 0x10);
        }
    } else {
        factor = F<float>(entry, 0x10);
    }
    host = F<void*>(self, 0x28);
    float scaled = volume * base;
    float vol = scaled * factor;
    if (F<void*>(host, 0x170) != nullptr) {
        float arg = vol;
        F<void (*)(void*, float*)>(host, 0x178)(At(host, 0x160), &arg);
    }
    void* obj = F<void*>(self, 0x40);
    auto fn = GB_VCALL(void(void*, float), obj, 0x18);
    if (SameFn(fn, &sub_14080f600)) {
        if (vol != F<float>(obj, 0xb8)) {
            F<float>(obj, 0xb8) = vol;
            if (F<std::uint8_t>(obj, 0xb4) == 0 && (F<std::uint32_t>(obj, 0xb0) & 0xfffffffdu) == 0 &&
                F<void*>(obj, 0x98) != nullptr) {
                void* svc = sub_14030d300();
                auto setvol = GB_VCALL(void(void*, void*, float), svc, 0xa0);
                if (!SameFn(setvol, &sub_14018f810)) setvol(svc, F<void*>(obj, 0x98), vol);
            }
        }
    } else {
        fn(obj, vol);
    }
    guard.armed = false;
    StrDispose(&key);
}

// 0x1408137c0
void sub_1408137c0(void* self, float volume) {
    sub_140813590(F<void*>(F<void*>(self, 0x580), 8), volume);
}

// 0x1408137d0
void sub_1408137d0(void* self, float volume) {
    sub_140813590(F<void*>(F<void*>(self, 0x320), 8), volume);
}

// 0x1408137e0: NativeBackgroundFamilyHost UpdateSFXVolume
void NativeBackgroundFamilyHost_UpdateSFXVolume(void* self, float volume) {
    void* obj = F<void*>(self, 0x10);
    std::uint32_t id = F<std::uint32_t>(F<void*>(self, 8), 0x10);
    auto fn = GB_VCALL(void(void*, std::uint32_t, float), obj, 0xe8);
    if (!SameFn(fn, &sub_1404003b0)) {
        fn(obj, id, volume);
        return;
    }
    // std::map<uint32_t, ...> lower_bound; header at obj+0x198, root at obj+0x1a0
    char* node = F<char*>(obj, 0x1a0);
    if (node == nullptr) ThrowLogicError(GB_GP(const char, 0x140cbc518));  // "unknown object id"
    char* header = At(obj, 0x198);
    char* best = header;
    while (node != nullptr) {
        char* left = F<char*>(node, 0x10);
        char* right = F<char*>(node, 0x18);
        if (F<std::uint32_t>(node, 0x20) < id) {
            node = right;
        } else {
            best = node;
            node = left;
        }
    }
    if (header == best || id < F<std::uint32_t>(best, 0x20))
        ThrowLogicError(GB_GP(const char, 0x140cbc518));  // "unknown object id"
    void* bg = F<void*>(best, 0xd0);
    if (bg == nullptr) ThrowLogicError(GB_GP(const char, 0x140cbc548));
    sub_140813590(bg, volume);
}

// 0x140813900: destructor (vtable from 0x140d08060, member vtable 0x140d07e30)
void sub_140813900(void* self) {
    F<char*>(self, 0) = GB_G(char*, 0x140d08060) + 0x10;
    void* member = At(self, 8);
    auto fn = GB_VCALL(void(void*), member, 0);
    if (!SameFn(fn, &sub_14061faf0)) {
        fn(member);
        return;
    }
    F<char*>(self, 8) = GB_G(char*, 0x140d07e30) + 0x10;
    if (F<void*>(self, 0x98) != nullptr) {
        ReleaseHandle(F<void*>(self, 0x98));
        F<void*>(self, 0x98) = nullptr;
    }
    if (F<void*>(self, 0xa0) != nullptr) ReleaseHandle(F<void*>(self, 0xa0));
    StrDispose(reinterpret_cast<GStr*>(At(self, 0x70)));
    StrDispose(reinterpret_cast<GStr*>(At(self, 0x50)));
    StrDispose(reinterpret_cast<GStr*>(At(self, 0x30)));
    StrDispose(reinterpret_cast<GStr*>(At(self, 0x10)));
}

namespace {
// Start the sound named by (data, len); shared by both branches of 0x140813df0.
inline void StartSound(void* obj, const char* data, std::uint64_t len, std::uint32_t mode, std::size_t delay_off) {
    void* svc = sub_14030d300();
    std::uint8_t loop = F<std::uint8_t>(obj, 0xb5);
    auto play = GB_VCALL(void*(void*, GStr*, std::uint64_t, std::uint64_t, std::int32_t, std::int32_t), svc, 0x20);
    GStr name;
    name.p = reinterpret_cast<char*>(name.buf);
    sub_1400883a0(&name, data, len);
    void* handle;
    {
        StrGuard guard{&name, true};
        if (SameFn(play, &sub_1405c0240))
            handle = nullptr;
        else
            handle = play(svc, &name, 0, 0, loop, 0);
        guard.armed = false;
    }
    F<void*>(obj, 0xa0) = handle;
    StrDispose(&name);
    void* svc2 = sub_14030d300();
    auto setvol = GB_VCALL(void(void*, void*, float), svc2, 0xa0);
    if (!SameFn(setvol, &sub_14018f810)) setvol(svc2, F<void*>(obj, 0xa0), F<float>(obj, 0xb8));
    void* app = sub_140008d50();
    std::int32_t t = F<std::int32_t>(app, 0x1cc) + F<std::int32_t>(obj, delay_off);
    F<std::int32_t>(obj, 0xb0) = static_cast<std::int32_t>(mode);
    F<std::int32_t>(obj, 0xac) = t;
}
}  // namespace

// 0x140813df0
void sub_140813df0(void* self, char active) {
    if (F<std::uint8_t>(self, 0xb4) != 0) return;
    if (active == F<char>(self, 0xa8)) return;
    F<char>(self, 0xa8) = active;
    void* inner = At(self, 8);
    if (F<void*>(self, 0x98) != nullptr) {
        ReleaseHandle(F<void*>(self, 0x98));
        F<void*>(self, 0x98) = nullptr;
    }
    if (F<void*>(self, 0xa0) != nullptr) {
        ReleaseHandle(F<void*>(self, 0xa0));
        F<void*>(self, 0xa0) = nullptr;
    }
    if (F<char>(self, 0xa8) != 0) {
        if (F<std::uint64_t>(self, 0x38) == 0) {
            sub_140628fe0(inner);
            return;
        }
        StartSound(self, F<const char*>(self, 0x30), F<std::uint64_t>(self, 0x38), 1, 0x90);
    } else {
        if (F<std::uint64_t>(self, 0x58) == 0) {
            sub_140628ce0(inner);
            return;
        }
        StartSound(self, F<const char*>(self, 0x50), F<std::uint64_t>(self, 0x58), 3, 0x94);
    }
}

// 0x140814110: ReadWord(id) of a background (16 and BackgroundBlocks 112 are mapped).
std::uint32_t sub_140814110(void* self, std::int32_t word) {
    if (word == 0x10) return F<std::uint32_t>(F<void*>(self, 8), 0x18);
    if (word == 0x70) {
        void* bg = F<void*>(self, 8);
        if (bg != nullptr) {
            void* blocks =
                sub_140af27e0(bg, GB_GP(void, 0x140cbcc20), GB_GP(void, 0x140cbcbc0), 0);  // BgBackground -> BackgroundBlocks
            if (blocks != nullptr) return F<std::uint32_t>(blocks, 0x3c);
        }
    }
    void* exc = sub_140af2120(16);
    {
        ExcGuard eg{exc, true};
        {
            alignas(8) unsigned char s70[32];
            alignas(8) unsigned char sb0[32];
            alignas(8) unsigned char s90[32];
            alignas(8) unsigned char s50[32];
            alignas(8) unsigned char s30[32];
            char alloc;
            sub_140b95ff9(s70, word);
            StrGuard g70{s70, true};
            void* obj = F<void*>(self, 8);
            const char* name = GB_VCALL(const char*(void*), obj, 0x38)(obj);
            sub_140075c40(sb0, name, &alloc);
            StrGuard gb0{sb0, true};
            void* r1 = sub_140ad0ee0(sb0, GB_GP(const char, 0x140cbc59f));  // ": ReadWord("
            sub_140ad27c0(s90, r1);
            StrGuard g90{s90, true};
            sub_140077ea0(s50, s90, s70);
            StrGuard g50{s50, true};
            void* r2 = sub_140ad0ee0(s50, GB_GP(const char, 0x140cbc5b0));  // ") is not mapped to a native field"
            sub_140ad27c0(s30, r2);
            StrGuard g30{s30, true};
            sub_140aa5c90(exc, s30);
        }
        eg.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// 0x1408142d0: destroys twelve std::function members (managers at +0x20..+0x180).
void sub_1408142d0(void* self) {
    for (std::size_t off = 0x180;; off -= 0x20) {
        auto mgr = F<void (*)(void*, void*, std::int32_t)>(self, off);
        if (mgr != nullptr) mgr(At(self, off - 0x10), At(self, off - 0x10), 3);
        if (off == 0x20) break;
    }
}

// 0x140814440: WorldRenderer+0x70 background accessor.
void* sub_140814440(void** slot) {
    void* p = *slot;
    if (p == nullptr) ThrowLogicError(GB_GP(const char, 0x140cbc5d8));
    return p;
}

// 0x140815ce0: FindNextTileByItemID through the named std::function table.
std::uint64_t sub_140815ce0(void* self, std::int32_t item_id) {
    std::int32_t start = 0;
    void* fn = sub_14081a000(At(self, 0x40), GB_GP(const char, 0x140cbc68d));  // "FindNextTileByItemID"
    std::int32_t id = item_id;
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    return F<std::uint64_t (*)(void*, std::int32_t*, std::int32_t*)>(fn, 0x18)(fn, &id, &start);
}

namespace {
// std::function _M_manager for a locally stored 8-byte functor.
template <std::uint64_t TI>
inline std::uint64_t ManagerLea(void** dst, void** src, std::int32_t op) {
    if (op == 0) {
        *dst = GB_GP(void, TI);
    } else if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        *dst = *src;
    }
    return 0;
}
}  // namespace

// WorldHazeBackground(WorldBackgroundHost&)::{lambda(WorldCameraImage const&)#1}
std::uint64_t sub_140819040(void** d, void** s, std::int32_t op) { return ManagerLea<0x140cbddb8>(d, s, op); }

// typeinfo pointer loaded from 0x140d07850
std::uint64_t sub_140819080(void** d, void** s, std::int32_t op) {
    if (op == 0) {
        *d = GB_G(void*, 0x140d07850);
    } else if (op == 1) {
        *d = s;
    } else if (op == 2) {
        *d = *s;
    }
    return 0;
}

// WorldHazeBackground(WorldBackgroundHost&)::{lambda(void)#1}
std::uint64_t sub_1408190c0(void** d, void** s, std::int32_t op) { return ManagerLea<0x140cbdda8>(d, s, op); }
std::uint64_t sub_140819100(void** d, void** s, std::int32_t op) { return ManagerLea<0x140cbdd98>(d, s, op); }
std::uint64_t sub_140819140(void** d, void** s, std::int32_t op) { return ManagerLea<0x140cbdd88>(d, s, op); }
std::uint64_t sub_140819180(void** d, void** s, std::int32_t op) { return ManagerLea<0x140cbdd78>(d, s, op); }
std::uint64_t sub_1408191c0(void** d, void** s, std::int32_t op) { return ManagerLea<0x140cbdd68>(d, s, op); }
std::uint64_t sub_140819200(void** d, void** s, std::int32_t op) { return ManagerLea<0x140cbdd58>(d, s, op); }
std::uint64_t sub_140819240(void** d, void** s, std::int32_t op) { return ManagerLea<0x140cbdd48>(d, s, op); }
std::uint64_t sub_140819280(void** d, void** s, std::int32_t op) { return ManagerLea<0x140cbdd38>(d, s, op); }
std::uint64_t sub_1408192c0(void** d, void** s, std::int32_t op) { return ManagerLea<0x140cbdd28>(d, s, op); }
std::uint64_t sub_140819300(void** d, void** s, std::int32_t op) { return ManagerLea<0x140cbdd18>(d, s, op); }

// 16-byte locally stored functor; typeinfo pointer loaded from 0x140d07860
std::uint64_t sub_140819340(void** d, void** s, std::int32_t op) {
    if (op == 0) {
        *d = GB_G(void*, 0x140d07860);
    } else if (op == 1) {
        *d = s;
    } else if (op == 2) {
        d[0] = s[0];
        d[1] = s[1];
    }
    return 0;
}

// ConstructWorldBackground(WorldBackgroundHost&, WorldBackgroundConstructor const&, int)::{lambda(unsigned int)#1}
std::uint64_t sub_140819380(void** d, void** s, std::int32_t op) { return ManagerLea<0x140cbdd08>(d, s, op); }

// 0x1408193c0: empty function (nullsub_167)
void sub_1408193c0() {}

}  // namespace gt::world

GB_HOOK(0x140810bf0, gt::world::sub_140810bf0)
GB_HOOK(0x140810c10, gt::world::sub_140810c10)
GB_HOOK(0x140810c30, gt::world::sub_140810c30)
GB_HOOK(0x140813480, gt::world::sub_140813480)
GB_HOOK(0x140813590, gt::world::sub_140813590_impl)
GB_HOOK(0x1408137c0, gt::world::sub_1408137c0)
GB_HOOK(0x1408137d0, gt::world::sub_1408137d0)
GB_HOOK(0x1408137e0, gt::world::NativeBackgroundFamilyHost_UpdateSFXVolume)
GB_HOOK(0x140813900, gt::world::sub_140813900)
GB_HOOK(0x140813df0, gt::world::sub_140813df0)
GB_HOOK(0x140814110, gt::world::sub_140814110)
GB_HOOK(0x1408142d0, gt::world::sub_1408142d0)
GB_HOOK(0x140814440, gt::world::sub_140814440)
GB_HOOK(0x140815ce0, gt::world::sub_140815ce0)
GB_HOOK(0x140819040, gt::world::sub_140819040)
GB_HOOK(0x140819080, gt::world::sub_140819080)
GB_HOOK(0x1408190c0, gt::world::sub_1408190c0)
GB_HOOK(0x140819100, gt::world::sub_140819100)
GB_HOOK(0x140819140, gt::world::sub_140819140)
GB_HOOK(0x140819180, gt::world::sub_140819180)
GB_HOOK(0x1408191c0, gt::world::sub_1408191c0)
GB_HOOK(0x140819200, gt::world::sub_140819200)
GB_HOOK(0x140819240, gt::world::sub_140819240)
GB_HOOK(0x140819280, gt::world::sub_140819280)
GB_HOOK(0x1408192c0, gt::world::sub_1408192c0)
GB_HOOK(0x140819300, gt::world::sub_140819300)
GB_HOOK(0x140819340, gt::world::sub_140819340)
GB_HOOK(0x140819380, gt::world::sub_140819380)
// 0x1408193c0 not hooked: only 2 bytes before the next function (cannot patch)
