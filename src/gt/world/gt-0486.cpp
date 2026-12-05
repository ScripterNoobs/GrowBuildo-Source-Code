// Batch gt-0486 (index 485): gt-app functions at 0x14080f0c0 .. 0x140810bef
// (world background / haze / pineapple background objects).
// Translated from text/chunks/14080f0c0.asm (authoritative where Hex-Rays had
// warnings / JUMPOUT) cross-checked with the ida-full Hex-Rays output.
//
// Contents:
//  * readiness predicate of a background host (0x14080f0c0),
//  * small forwarders to the background object's vtable (0x14080f1a0..),
//  * the background audio-voice state machine: 0x14080f520 is the virtual
//    "set disabled(bool)" (vtable slot +0x10) that several callers inline
//    behind a devirtualisation check; the audio manager singleton comes from
//    sub_14030d300() and its slot +0x30 releases a voice handle (nullsub
//    0x1404b42f0 = no-op), slot +0xa0 sets a voice volume (nullsub 0x14018f810),
//  * deleting / complete destructors, boost::function manager for
//    bind_t<void, mf1<void, gt::Background, VariantList*>, ...>,
//  * "Haze owner word" / "Pineapple owner word" bounds-checked u32 accessors,
//  * haze foreground slot updates (48-byte slots in a std::vector at +0x1a8),
//  * NativeBackgroundFamilyHost OnAudioEnabled / OnAudioDisabled (strings).
//
// std::function layout (GCC): storage +0x00, _M_manager +0x10, _M_invoker +0x18.
// Objects are not owned by a struct header; fields use GB_FIELD at observed offsets.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime (bound to the original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                         // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                 // __cxa_allocate_exception
void sub_140af2410(void* e);                                             // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);          // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                       // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                   // std::__throw_out_of_range_fmt
void sub_140aa9330(void* e, const char* what);                           // std::out_of_range(const char*)
void sub_140aa9490(void* e);                                             // ~out_of_range
void sub_140aa5ba0(void* e, const char* what);                           // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                             // ~logic_error
bool sub_140a847f0(const void* a, const void* b);                        // std::type_info::operator==

// original code
void* sub_14030d300();                                                   // audio manager singleton
void sub_1404b42f0();                                                    // nullsub (audio slot +0x30)
void sub_14018f810();                                                    // nullsub (audio slot +0xa0)
void sub_14061faf0();                                                    // dtor of the +0x08 member (vtable slot 0)
void sub_14080f520(void* self, std::uint8_t disabled);                   // converted below (vtable slot +0x10)
void sub_140400490();                                                    // devirtualisation target (host slot +0x178)
void sub_1404012c0();                                                    // devirtualisation target (host slot +0x180)
void* sub_140401060(void* host, std::uint32_t id);
std::uint64_t sub_140628ce0(void* p);
std::uint64_t sub_140628fe0(void* p);
void* sub_140008d50(void* self, std::uint32_t v);
std::uint64_t sub_14088d870(void* p, std::uint32_t b, void* q);
std::uint64_t sub_14088dbe0(void* p, std::uint64_t a, std::uint64_t b, void* q);
std::uint64_t sub_14088c630(void* p, std::uint32_t b, void* q);
std::uint64_t sub_14088ca20(void* p, void* q, std::uint64_t a);
void* sub_14088c4d0(void* p, std::uint32_t b, void* q);
std::uint32_t sub_14073eba0(void* rec, std::uint64_t key);
void* sub_140793310(void* p, std::uint32_t id);
void sub_1408cb1b0(void* slot, float v, void* owner);
void sub_1408c4dd0(void* slot, void* owner);
void sub_1408c49c0(void* slot, std::uint32_t v, void* owner);
}

namespace gt::world {
namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

inline char* P(void* p) { return static_cast<char*>(p); }

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// std::function<R(Args...)> at base: invoker(&storage, args...).
template <class R, class... A>
inline R FnInvoke(char* base, A... a) {
    return reinterpret_cast<R (*)(void*, A...)>(GB_FIELD(void*, base, 0x18))(base, a...);
}
inline bool FnEmpty(char* base) { return GB_FIELD(void*, base, 0x10) == nullptr; }

// Audio manager slot +0x30 (release voice handle), skipped when it is the nullsub.
inline void ReleaseVoice(char* obj, u64 off) {
    void* mgr = sub_14030d300();
    auto fn = GB_VCALL(void(void*, u64), mgr, 0x30);
    if (reinterpret_cast<void*>(fn) != reinterpret_cast<void*>(&sub_1404b42f0)) fn(mgr, GB_FIELD(u64, obj, off));
}

// Inlined body of sub_14080f520(obj, 1) when not yet disabled.
inline void InlineDisable(char* o) {
    if (GB_FIELD(u8, o, 0xb4) != 0) return;
    if (GB_FIELD(u64, o, 0x98) != 0) {
        ReleaseVoice(o, 0x98);
        GB_FIELD(u64, o, 0x98) = 0;
        if (GB_FIELD(u64, o, 0xa0) == 0) goto done;
    } else if (GB_FIELD(u64, o, 0xa0) == 0) {
        goto done;
    }
    ReleaseVoice(o, 0xa0);
    GB_FIELD(u64, o, 0xa0) = 0;
done:
    GB_FIELD(u8, o, 0xa8) = 0;
    GB_FIELD(u8, o, 0xb4) = 1;
}

inline bool IsSetDisabledOrig(void* fn) {
    return fn == reinterpret_cast<void*>(&sub_14080f520);
}

// Body shared by 0x14080f270 / f2f0 / f380 (flag 0) and f410 / f690 / f7a0 (flag 1).
inline void SetBackgroundAudio(char* bg, u8 flag) {
    char* cb = GB_FIELD(char*, bg, 0x28);
    if (GB_FIELD(u64, cb, 0x150) != 0) {
        u8 v = flag;
        FnInvoke<void>(cb + 0x140, &v);
    }
    char* o = GB_FIELD(char*, bg, 0x40);
    auto fn = GB_VCALL(void(void*, u64), o, 0x10);
    if (!IsSetDisabledOrig(reinterpret_cast<void*>(fn))) {
        fn(o, flag);
        return;
    }
    if (flag == 0) {
        if (GB_FIELD(u8, o, 0xb4) != 0) {
            GB_FIELD(u32, o, 0xb0) = 0;
            sub_140628ce0(o + 0x8);
            GB_FIELD(u8, o, 0xb4) = 0;
        }
    } else {
        InlineDisable(o);
    }
}

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa9330(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// Packed colour derived from a metadata record value (inlined twice in
// 0x1408103c0 / 0x1408106c0).  b1/b2/b3 = bytes 1..3, optionally inverted.
inline u32 HazeColor(u32 v, u8 invert) {
    u32 b1 = (v >> 8) & 0xff;
    u32 b2 = (v >> 16) & 0xff;
    u32 b3 = v >> 24;
    if (invert != 0) {
        b3 ^= 0xff;
        b2 ^= 0xff;
        b1 ^= 0xff;
    }
    if (b1 <= 0x13 && b2 <= 0x13 && b3 <= 0x13) {
        if (b2 != 0) return (b1 | b3) == 0 ? 0x001400ffu : 0x141414ffu;
        if (b1 == 0) return 0x141414ffu;
        if (b3 == 0) return 0x000014ffu;
        return 0x141414ffu;
    }
    return (b3 << 24) | (b2 << 16) | (b1 << 8) | 0xffu;
}

// Common tail of 0x1408103c0 / 0x1408106c0 after the mode is decided.
inline u64 HazeApplyColors(char* self, u8 flag) {
    void* rec = sub_14088c4d0(self + 0x10, flag, self + 0xe0);
    u32 c0 = sub_14073eba0(rec, 0x48);
    u8 inv = GB_FIELD(u8, self, 0x86);
    GB_FIELD(u32, self, 0x90) = HazeColor(c0, inv);
    u32 c1 = sub_14073eba0(rec, 0x4c);
    GB_FIELD(u32, self, 0x94) = HazeColor(c1, inv);
    return sub_14088c630(self + 0x10, 1, self + 0xe0);
}

}  // namespace

// 0x14080f0c0: every required std::function / resource of the host is set.
bool sub_14080f0c0(void* self) {
    char* h = GB_FIELD(char*, self, 0x8);
    return GB_FIELD(u64, h, 0x7a0) != 0 && GB_FIELD(u64, h, 0x7c0) != 0 && GB_FIELD(u64, h, 0x7e0) != 0 &&
           GB_FIELD(u64, h, 0x800) != 0 && GB_FIELD(u64, h, 0x820) != 0 && GB_FIELD(u64, h, 0x840) != 0 &&
           GB_FIELD(u64, h, 0x860) != 0 && GB_FIELD(u64, h, 0x8a0) != 0 && GB_FIELD(u64, h, 0x8e0) != 0 &&
           GB_FIELD(u64, h, 0x900) != 0 && GB_FIELD(u64, h, 0x920) != 0 && GB_FIELD(u64, h, 0x940) != 0 &&
           GB_FIELD(u64, h, 0x960) != 0 && GB_FIELD(u64, h, 0x478) != 0 && GB_FIELD(u64, h, 0x4f8) != 0 &&
           GB_FIELD(u64, self, 0x210) != 0 && GB_FIELD(u64, self, 0x250) != 0 && GB_FIELD(u64, self, 0x150) != 0;
}

// 0x14080f1a0: tail call of the wrapped object's slot +0x38 (other registers pass through).
u64 sub_14080f1a0(void* self, u64 a2, u64 a3, u64 a4) {
    void* o = GB_FIELD(void*, self, 0x8);
    return GB_VCALL(u64(void*, u64, u64, u64), o, 0x38)(o, a2, a3, a4);
}

// 0x14080f1b0: slot +0x10 with a bool.
u64 sub_14080f1b0(void* self, u8 a2, u64 a3, u64 a4) {
    void* o = GB_FIELD(void*, self, 0x8);
    return GB_VCALL(u64(void*, u32, u64, u64), o, 0x10)(o, a2, a3, a4);
}

// 0x14080f1c0: slot +0x30 with a copy of an 8-byte value.
u64 sub_14080f1c0(void* self, const u64* a2) {
    void* o = GB_FIELD(void*, self, 0x8);
    u64 tmp = *a2;
    return GB_VCALL(u64(void*, u64*), o, 0x30)(o, &tmp);
}

// 0x14080f1f0: store two floats at +0x1c/+0x20, then slot +0x18.
u64 sub_14080f1f0(void* self, const float* a2, u64 a3, u64 a4) {
    char* o = GB_FIELD(char*, self, 0x8);
    GB_FIELD(float, o, 0x1c) = a2[0];
    GB_FIELD(float, o, 0x20) = a2[1];
    return GB_VCALL(u64(void*, const float*, u64, u64), o, 0x18)(o, a2, a3, a4);
}

// 0x14080f210: slot +0x20 with a copy of an 8-byte value.
u64 sub_14080f210(void* self, const u64* a2) {
    void* o = GB_FIELD(void*, self, 0x8);
    u64 tmp = *a2;
    return GB_VCALL(u64(void*, u64*), o, 0x20)(o, &tmp);
}

// 0x14080f240: slot +0x28 with a copy of an 8-byte value.
u64 sub_14080f240(void* self, const u64* a2) {
    void* o = GB_FIELD(void*, self, 0x8);
    u64 tmp = *a2;
    return GB_VCALL(u64(void*, u64*), o, 0x28)(o, &tmp);
}

// 0x14080f270 / 0x14080f2f0 / 0x14080f380: enable background audio.
void sub_14080f270(void* self) { SetBackgroundAudio(P(self), 0); }
void sub_14080f2f0(void* self) { SetBackgroundAudio(GB_FIELD(char*, GB_FIELD(char*, self, 0x580), 0x8), 0); }
void sub_14080f380(void* self) { SetBackgroundAudio(GB_FIELD(char*, GB_FIELD(char*, self, 0x320), 0x8), 0); }

// 0x14080f410: disable background audio.
void sub_14080f410(void* self) { SetBackgroundAudio(P(self), 1); }

// 0x14080f520: background audio voice "set disabled".
void SetDisabled(void* self, u8 disabled) {
    char* o = P(self);
    if (disabled == GB_FIELD(u8, o, 0xb4)) return;
    if (disabled == 0) {
        GB_FIELD(u32, o, 0xb0) = 0;
        sub_140628ce0(o + 0x8);
        GB_FIELD(u8, o, 0xb4) = disabled;
        return;
    }
    if (GB_FIELD(u64, o, 0x98) != 0) {
        ReleaseVoice(o, 0x98);
        GB_FIELD(u64, o, 0x98) = 0;
        if (GB_FIELD(u64, o, 0xa0) == 0) goto done;
    } else if (GB_FIELD(u64, o, 0xa0) == 0) {
        goto done;
    }
    ReleaseVoice(o, 0xa0);
    GB_FIELD(u64, o, 0xa0) = 0;
done:
    GB_FIELD(u8, o, 0xa8) = 0;
    GB_FIELD(u8, o, 0xb4) = disabled;
}

// 0x14080f600: set volume (+0xb8); pushes it to the active voice.
void sub_14080f600(void* self, float vol) {
    char* o = P(self);
    if (vol == GB_FIELD(float, o, 0xb8)) return;  // ucomiss: NaN is "different"
    GB_FIELD(float, o, 0xb8) = vol;
    if (GB_FIELD(u8, o, 0xb4) != 0) return;
    if ((GB_FIELD(u32, o, 0xb0) & 0xfffffffdu) != 0) return;
    if (GB_FIELD(u64, o, 0x98) == 0) return;
    void* mgr = sub_14030d300();
    auto fn = GB_VCALL(void(void*, u64, float), mgr, 0xa0);
    if (reinterpret_cast<void*>(fn) == reinterpret_cast<void*>(&sub_14018f810)) return;
    fn(mgr, GB_FIELD(u64, o, 0x98), vol);
}

// 0x14080f690 / 0x14080f7a0: disable background audio through +0x580 / +0x320.
void sub_14080f690(void* self) { SetBackgroundAudio(GB_FIELD(char*, GB_FIELD(char*, self, 0x580), 0x8), 1); }
void sub_14080f7a0(void* self) { SetBackgroundAudio(GB_FIELD(char*, GB_FIELD(char*, self, 0x320), 0x8), 1); }

// 0x14080f8b0: camera position update; recompute +0x88 from a timer callback.
void sub_14080f8b0(void* self, const float* pos) {
    char* o = P(self);
    if (GB_FIELD(u64, o, 0x310) != 0) FnInvoke<void>(o + 0x300);
    float x = pos[0];
    if (x == GB_FIELD(float, o, 0x2c) && x == GB_FIELD(float, o, 0x30)) return;
    GB_FIELD(float, o, 0x2c) = x;
    GB_FIELD(u32, o, 0x30) = *reinterpret_cast<const u32*>(pos);
    if (FnEmpty(o + 0x140)) sub_140b99cb0();
    int ms = FnInvoke<int>(o + 0x140);
    float t = static_cast<float>(ms) / 1000.0f;
    GB_FIELD(float, o, 0x88) = t + t;
}

// 0x14080f940: deleting destructor of a 0x18-byte object with trivial body.
void sub_14080f940(void* self) { sub_140af1ff0(self, 0x18); }

// 0x14080f950: deleting destructor (size 0xc0) of the background audio object.
void sub_14080f950(void* self) {
    char* o = P(self);
    GB_FIELD(char*, o, 0x0) = GB_G(char*, 0x140d08060) + 0x10;
    void* fn = **reinterpret_cast<void***>(o + 0x8);
    if (fn != reinterpret_cast<void*>(&sub_14061faf0)) {
        reinterpret_cast<void (*)(void*)>(fn)(o + 0x8);
        sub_140af1ff0(o, 0xc0);
        return;
    }
    GB_FIELD(char*, o, 0x8) = GB_G(char*, 0x140d07e30) + 0x10;
    if (GB_FIELD(u64, o, 0x98) != 0) {
        ReleaseVoice(o, 0x98);
        GB_FIELD(u64, o, 0x98) = 0;
        if (GB_FIELD(u64, o, 0xa0) != 0) ReleaseVoice(o, 0xa0);
    } else if (GB_FIELD(u64, o, 0xa0) != 0) {
        ReleaseVoice(o, 0xa0);
    }
    static constexpr u64 kStrOffs[4] = {0x70, 0x50, 0x30, 0x10};
    for (u64 off : kStrOffs) {
        char* s = GB_FIELD(char*, o, off);
        if (s != o + off + 0x10) sub_140af1ff0(s, GB_FIELD(u64, o, off + 0x10) + 1);
    }
    sub_140af1ff0(o, 0xc0);
}

namespace {
// Shared body of 0x14080fab0 / 0x14080fb40: pop and destroy every 24-byte entry
// {obj*, arg, u8} of the pointer vector at +0x18, then free its storage.
inline void DestroyEntryList(char* o) {
    GB_FIELD(void*, o, 0x0) = GB_GP(char, 0x140cbcc58);
    char* cur = GB_FIELD(char*, o, 0x20);
    if (GB_FIELD(char*, o, 0x18) != cur) {
        for (;;) {
            char* e = GB_FIELD(char*, cur, -8);
            char* nend = cur - 8;
            GB_FIELD(char*, o, 0x20) = nend;
            if (e != nullptr) {
                void* obj = GB_FIELD(void*, e, 0x0);
                GB_VCALL(void(void*, u64, u32), obj, 0x38)(obj, GB_FIELD(u64, e, 0x8), GB_FIELD(u8, e, 0x10));
                sub_140af1ff0(e, 0x18);
                nend = GB_FIELD(char*, o, 0x20);
                cur = GB_FIELD(char*, o, 0x18);
                if (cur == nend) break;
            } else {
                cur = GB_FIELD(char*, o, 0x18);
                if (nend == cur) {
                    sub_140af1ff0(cur, GB_FIELD(char*, o, 0x28) - cur);
                    return;
                }
            }
            cur = nend;
        }
    }
    if (cur != nullptr) sub_140af1ff0(cur, GB_FIELD(char*, o, 0x28) - cur);
}
}  // namespace

// 0x14080fab0: complete destructor.
void sub_14080fab0(void* self) { DestroyEntryList(P(self)); }

// 0x14080fb40: deleting destructor (size 0x30).
void sub_14080fb40(void* self) {
    DestroyEntryList(P(self));
    sub_140af1ff0(self, 0x30);
}

// 0x14080fbe0: copy a value into +0x2c/+0x30 when +0x1d is set.
void sub_14080fbe0(void* self, const u32* v) {
    char* o = P(self);
    if (GB_FIELD(u8, o, 0x1d) == 0) return;
    GB_FIELD(u32, o, 0x2c) = *v;
    GB_FIELD(u32, o, 0x30) = *v;
}

// 0x14080fc00 / 0x14080fc70: "Haze owner word" set / get (byte offset <= 0x180).
void sub_14080fc00(void* self, u32 off, u32 value) {
    if (off > 0x180) ThrowOutOfRange(GB_GP(const char, 0x140cbc06a));
    std::memcpy(P(self) + static_cast<u64>(off) + 0x10, &value, 4);
}
u32 sub_14080fc70(void* self, u32 off) {
    if (off > 0x180) ThrowOutOfRange(GB_GP(const char, 0x140cbc06a));
    u32 v;
    std::memcpy(&v, P(self) + static_cast<u64>(off) + 0x10, 4);
    return v;
}

// 0x14080fce0 / 0x14080fd50: "Pineapple owner word" set / get (byte offset <= 0xa0).
void sub_14080fce0(void* self, u32 off, u32 value) {
    if (off > 0xa0) ThrowOutOfRange(GB_GP(const char, 0x140cbc07a));
    std::memcpy(P(self) + static_cast<u64>(off) + 0x10, &value, 4);
}
u32 sub_14080fd50(void* self, u32 off) {
    if (off > 0xa0) ThrowOutOfRange(GB_GP(const char, 0x140cbc07a));
    u32 v;
    std::memcpy(&v, P(self) + static_cast<u64>(off) + 0x10, 4);
    return v;
}

// 0x14080fdc0: boost::function functor manager for
// bind_t<void, mf1<void, gt::Background, VariantList*>, list2<value<gt::Background*>, arg<1>>>
// (stored in the small buffer, 24 bytes).  op: 0 clone, 1 move, 2 destroy,
// 3 check_functor_type, 4 get_functor_type.
void sub_14080fdc0(const void* in, void* out, u32 op) {
    const void* ti = GB_GP(char, 0x140cbcc68);
    if (op != 4) {
        if (op <= 1) {
            std::memcpy(out, in, 24);
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            bool eq = sub_140a847f0(*static_cast<void* const*>(out), ti);
            *static_cast<const void**>(out) = eq ? in : nullptr;
            return;
        }
    }
    *static_cast<const void**>(out) = ti;
    GB_FIELD(u16, out, 0x8) = 0;
}

// 0x14080fe50: per-frame voice bookkeeping (states 1 and 3).
void sub_14080fe50(void* self) {
    char* o = P(self);
    if (GB_FIELD(u8, o, 0xb4) != 0) return;
    u32 st = GB_FIELD(u32, o, 0xb0);
    if (st == 1) {
        u32 n = GB_FIELD(u32, o, 0xac);
        char* r = static_cast<char*>(sub_140008d50(o, n));
        if (n >= GB_FIELD(u32, r, 0x1cc)) return;
        GB_FIELD(u32, o, 0xac) = 0;
        ReleaseVoice(o, 0xa0);
        GB_FIELD(u64, o, 0xa0) = 0;
        sub_140628fe0(o + 0x8);
    } else if (st == 3) {
        u32 n = GB_FIELD(u32, o, 0xac);
        char* r = static_cast<char*>(sub_140008d50(o, n));
        if (n >= GB_FIELD(u32, r, 0x1cc)) return;
        GB_FIELD(u32, o, 0xac) = 0;
        ReleaseVoice(o, 0xa0);
        GB_FIELD(u64, o, 0xa0) = 0;
        sub_140628ce0(o + 0x8);
    }
}

// 0x14080ff80
u64 sub_14080ff80(void* self, u8 b, u64 a3, u64 a4) {
    (void)a3;
    return reinterpret_cast<u64 (*)(void*, u32, void*, u64)>(&sub_14088d870)(P(self) + 0x10, b, P(self) + 0x348, a4);
}

// 0x14080ffa0: haze camera update; fills the foreground slot visibility.
void sub_14080ffa0(void* self, const u32* pos) {
    char* o = P(self);
    GB_FIELD(u32, o, 0x24) = pos[0];
    GB_FIELD(u32, o, 0x28) = pos[1];
    if (FnEmpty(o + 0x3f8)) sub_140b99cb0();
    float f = FnInvoke<float>(o + 0x3f8) * 20.0f;
    u32 count;
    if (f != f) {
        count = 0;
    } else if (f >= 2147483648.0f || -2147483648.0f >= f) {
        count = 20;
    } else {
        count = static_cast<u32>(static_cast<int>(f));
        if (count > 20) count = 20;
    }
    GB_FIELD(u32, o, 0xe8) = count;
    if (FnEmpty(o + 0x418)) sub_140b99cb0();
    int ms = FnInvoke<int>(o + 0x418);
    char* base = GB_FIELD(char*, o, 0x1a8);
    if (GB_FIELD(char*, o, 0x1b0) == base) return;
    float t = static_cast<float>(ms) / 1000.0f;
    u64 i = 0;
    do {
        u64 limit = GB_FIELD(u32, o, 0xe8);
        GB_FIELD(u8, base, i * 48 + 0x2a) = limit >= i;
        char* owner = GB_FIELD(char*, o, 0x348);
        char* slot = GB_FIELD(char*, o, 0x1a8) + i * 48;
        if (GB_FIELD(u64, owner, 0xd0) != 0) {
            float tmp = t;
            FnInvoke<void>(owner + 0xc0, &tmp);
        }
        if (GB_FIELD(u8, slot, 0x2a) != 0) sub_1408cb1b0(slot, t, owner);
        base = GB_FIELD(char*, o, 0x1a8);
        ++i;
    } while (i < static_cast<u64>(GB_FIELD(char*, o, 0x1b0) - base) / 48);
}

// 0x140810130
u64 sub_140810130(void* self, u64 a2, u64 a3) {
    return sub_14088dbe0(P(self) + 0x10, a2, a3, P(self) + 0x348);
}

// 0x140810140: draw the visible haze foreground slots when alpha >= 0.6.
void sub_140810140(void* self, u64 a2, float alpha) {
    (void)a2;
    char* o = P(self);
    if (0.6f > alpha) return;  // comiss: NaN falls through
    GB_FIELD(u32, o, 0xb8) = 1;
    u32 n = GB_FIELD(u32, o, 0xe8);
    if (n != 0) {
        u64 i = 0;
        do {
            char* base = GB_FIELD(char*, o, 0x1a8);
            if (i >= static_cast<u64>(GB_FIELD(char*, o, 0x1b0) - base) / 48) ThrowOutOfRange(GB_GP(const char, 0x140cbc090));
            char* slot = base + i * 48;
            if (GB_FIELD(u8, slot, 0x29) == 0) {
                ++i;
                if (static_cast<u32>(i) >= n) break;
                continue;
            }
            char* owner = GB_FIELD(char*, o, 0x348);
            if (GB_FIELD(u64, owner, 0xf0) != 0) FnInvoke<void>(owner + 0xe0);
            if (GB_FIELD(u8, slot, 0x2a) != 0) sub_1408c4dd0(slot, owner);
            n = GB_FIELD(u32, o, 0xe8);
            ++i;
        } while (static_cast<u32>(i) < n);
    }
    GB_FIELD(u32, o, 0xb8) = 2;
}

// 0x140810260: std::array<u8, 388>::at(n) = v (at +0x10).
u64 sub_140810260(void* self, u32 n, u8 v) {
    if (n > 0x183) sub_140b99ad0(GB_GP(const char, 0x140cbc0b8), static_cast<u64>(n), static_cast<u64>(0x184));
    GB_FIELD(u8, self, static_cast<u64>(n) + 0x10) = v;
    return n;
}

// 0x140810290: std::array<u8, 164>::at(n) = v (at +0x10).
u64 sub_140810290(void* self, u32 n, u8 v) {
    if (n > 0xa3) sub_140b99ad0(GB_GP(const char, 0x140cbc0b8), static_cast<u64>(n), static_cast<u64>(0xa4));
    GB_FIELD(u8, self, static_cast<u64>(n) + 0x10) = v;
    return n;
}

// 0x1408102c0: set colour (r, g, a in 0..255) and refresh every slot.
void sub_1408102c0(void* self, int r, int g, int a) {
    char* o = P(self);
    GB_FIELD(float, o, 0x80) = static_cast<float>(r) / 255.0f;
    GB_FIELD(float, o, 0x84) = static_cast<float>(g) / 255.0f;
    GB_FIELD(float, o, 0x88) = static_cast<float>(a) / 255.0f;
    char* base = GB_FIELD(char*, o, 0x1a8);
    if (GB_FIELD(char*, o, 0x1b0) == base) return;
    u64 i = 0;
    do {
        char* slot = base + i * 48;
        ++i;
        sub_1408c49c0(slot, GB_FIELD(u32, o, 0x350), GB_FIELD(void*, o, 0x348));
        base = GB_FIELD(char*, o, 0x1a8);
    } while (i < static_cast<u64>(GB_FIELD(char*, o, 0x1b0) - base) / 48);
}

// 0x140810380
u64 sub_140810380(void* self, u8 b, u64 a3, u64 a4) {
    (void)a3;
    return reinterpret_cast<u64 (*)(void*, u32, void*, u64)>(&sub_14088c630)(P(self) + 0x10, b, P(self) + 0xe0, a4);
}

// 0x1408103a0
u64 sub_1408103a0(void* self, const u32* pos, u64 a3, u64 a4) {
    char* o = P(self);
    GB_FIELD(u32, o, 0x24) = pos[0];
    GB_FIELD(u32, o, 0x28) = pos[1];
    return reinterpret_cast<u64 (*)(void*, void*, u64, u64)>(&sub_14088ca20)(o + 0x10, o + 0xe0, a3, a4);
}

// 0x1408103c0: apply a haze description record (type 0xef8) or defaults.
u64 sub_1408103c0(void* self, const char* rec) {
    char* o = P(self);
    u32 id;
    u32 depth_bits;
    u8 flag;
    if (rec == nullptr || (id = GB_FIELD(u32, rec, 0x4)) == 0 || GB_FIELD(u16, rec, 0x0) != 0xef8) {
        GB_FIELD(u8, o, 0x84) = 1;
        depth_bits = 0x42480000u;  // 50.0f
        flag = 1;
        GB_FIELD(u32, o, 0x80) = 2;
        GB_FIELD(u8, o, 0x86) = 0;
    } else {
        u32 key = id;
        if (FnEmpty(o + 0x2c0)) sub_140b99cb0();
        char* d = FnInvoke<char*>(o + 0x2c0, &key);
        GB_FIELD(u8, o, 0x84) = GB_FIELD(u8, d, 0x5) & 1;
        GB_FIELD(u8, o, 0x86) = (GB_FIELD(u8, d, 0x5) >> 1) & 1;
        u32 mode = GB_FIELD(u32, d, 0x24);
        GB_FIELD(u32, o, 0x80) = mode;
        u32 m;
        bool ok = false;
        if (mode != 0) {
            if (FnEmpty(o + 0x200)) sub_140b99cb0();
            void* reg = FnInvoke<void*>(o + 0x200);
            u32 cur = GB_FIELD(u32, o, 0x80);
            if (GB_FIELD(u64, o, 0x230) != 0) {
                u32 tmp = cur;
                FnInvoke<void>(o + 0x220, &tmp);
            }
            if (sub_140793310(reg, cur) != nullptr) {
                m = GB_FIELD(u32, o, 0x80);
                ok = true;
            }
        }
        if (!ok) {
            GB_FIELD(u32, o, 0x80) = 2;
            m = 2;
        }
        u32 key2 = id;
        if (FnEmpty(o + 0x2c0)) sub_140b99cb0();
        char* d2 = FnInvoke<char*>(o + 0x2c0, &key2);
        float depth = static_cast<float>(GB_FIELD(int, d2, 0x8));
        std::memcpy(&depth_bits, &depth, 4);
        flag = static_cast<u8>(~m & 1);
    }
    GB_FIELD(u32, o, 0x9c) = depth_bits;
    GB_FIELD(u8, o, 0x85) = 0;
    GB_FIELD(u32, o, 0x98) = 0;
    return HazeApplyColors(o, flag);
}

// 0x1408106c0: apply explicit haze parameters.
u64 sub_1408106c0(void* self, u32 mode, u8 a3, u8 invert, float depth) {
    char* o = P(self);
    GB_FIELD(u8, o, 0x84) = a3;
    GB_FIELD(u8, o, 0x86) = invert;
    GB_FIELD(u32, o, 0x80) = mode;
    u8 flag = 1;
    bool ok = false;
    if (mode != 0) {
        if (FnEmpty(o + 0x200)) sub_140b99cb0();
        void* reg = FnInvoke<void*>(o + 0x200);
        u32 cur = GB_FIELD(u32, o, 0x80);
        if (GB_FIELD(u64, o, 0x230) != 0) {
            u32 tmp = cur;
            FnInvoke<void>(o + 0x220, &tmp);
        }
        if (sub_140793310(reg, cur) != nullptr) {
            flag = static_cast<u8>(~GB_FIELD(u8, o, 0x80) & 1);
            ok = true;
        }
    }
    if (!ok) {
        GB_FIELD(u32, o, 0x80) = 2;
        flag = 1;
    }
    GB_FIELD(u8, o, 0x85) = 0;
    GB_FIELD(u32, o, 0x98) = 0;
    GB_FIELD(float, o, 0x9c) = depth;
    return HazeApplyColors(o, flag);
}

// 0x1408108f0: NativeBackgroundFamilyHost: OnAudioEnabled.
void sub_1408108f0(void* self) {
    char* host = GB_FIELD(char*, self, 0x10);
    auto fn = GB_VCALL(void(void*, u32), host, 0x178);
    u32 id = GB_FIELD(u32, GB_FIELD(char*, self, 0x8), 0x10);
    if (reinterpret_cast<void*>(fn) != reinterpret_cast<void*>(&sub_140400490)) {
        fn(host, id);
        return;
    }
    char* bg = GB_FIELD(char*, sub_140401060(host, id), 0xa8);
    if (bg == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cbc0f0));
    SetBackgroundAudio(bg, 0);
}

// 0x140810a20: NativeBackgroundFamilyHost: OnAudioDisabled.
void sub_140810a20(void* self) {
    char* host = GB_FIELD(char*, self, 0x10);
    auto fn = GB_VCALL(void(void*, u32), host, 0x180);
    u32 id = GB_FIELD(u32, GB_FIELD(char*, self, 0x8), 0x10);
    if (reinterpret_cast<void*>(fn) != reinterpret_cast<void*>(&sub_1404012c0)) {
        fn(host, id);
        return;
    }
    char* bg = GB_FIELD(char*, sub_140401060(host, id), 0xa8);
    if (bg == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cbc138));
    SetBackgroundAudio(bg, 1);
}

}  // namespace gt::world

GB_HOOK(0x14080f0c0, gt::world::sub_14080f0c0)
GB_HOOK(0x14080f1a0, gt::world::sub_14080f1a0)
GB_HOOK(0x14080f1b0, gt::world::sub_14080f1b0)
GB_HOOK(0x14080f1c0, gt::world::sub_14080f1c0)
GB_HOOK(0x14080f1f0, gt::world::sub_14080f1f0)
GB_HOOK(0x14080f210, gt::world::sub_14080f210)
GB_HOOK(0x14080f240, gt::world::sub_14080f240)
GB_HOOK(0x14080f270, gt::world::sub_14080f270)
GB_HOOK(0x14080f2f0, gt::world::sub_14080f2f0)
GB_HOOK(0x14080f380, gt::world::sub_14080f380)
GB_HOOK(0x14080f410, gt::world::sub_14080f410)
GB_HOOK(0x14080f520, gt::world::SetDisabled)
GB_HOOK(0x14080f600, gt::world::sub_14080f600)
GB_HOOK(0x14080f690, gt::world::sub_14080f690)
GB_HOOK(0x14080f7a0, gt::world::sub_14080f7a0)
GB_HOOK(0x14080f8b0, gt::world::sub_14080f8b0)
GB_HOOK(0x14080f940, gt::world::sub_14080f940)
GB_HOOK(0x14080f950, gt::world::sub_14080f950)
GB_HOOK(0x14080fab0, gt::world::sub_14080fab0)
GB_HOOK(0x14080fb40, gt::world::sub_14080fb40)
GB_HOOK(0x14080fbe0, gt::world::sub_14080fbe0)
GB_HOOK(0x14080fc00, gt::world::sub_14080fc00)
GB_HOOK(0x14080fc70, gt::world::sub_14080fc70)
GB_HOOK(0x14080fce0, gt::world::sub_14080fce0)
GB_HOOK(0x14080fd50, gt::world::sub_14080fd50)
GB_HOOK(0x14080fdc0, gt::world::sub_14080fdc0)
GB_HOOK(0x14080fe50, gt::world::sub_14080fe50)
GB_HOOK(0x14080ff80, gt::world::sub_14080ff80)
GB_HOOK(0x14080ffa0, gt::world::sub_14080ffa0)
GB_HOOK(0x140810130, gt::world::sub_140810130)
GB_HOOK(0x140810140, gt::world::sub_140810140)
GB_HOOK(0x140810260, gt::world::sub_140810260)
GB_HOOK(0x140810290, gt::world::sub_140810290)
GB_HOOK(0x1408102c0, gt::world::sub_1408102c0)
GB_HOOK(0x140810380, gt::world::sub_140810380)
GB_HOOK(0x1408103a0, gt::world::sub_1408103a0)
GB_HOOK(0x1408103c0, gt::world::sub_1408103c0)
GB_HOOK(0x1408106c0, gt::world::sub_1408106c0)
GB_HOOK(0x1408108f0, gt::world::sub_1408108f0)
GB_HOOK(0x140810a20, gt::world::sub_140810a20)
