// Batch pr-0396 (index 395): three methods of an unidentified Proton object that
// drives AudioManager playback (strings at +0x08/+0x28/+0x48/+0x68, sound handle
// +0x90, state +0xa8, flag +0xad, volume +0xb0).  Class not identified, so the
// functions keep sub_<va> names.
//
//   0x140628ce0  play the +0x68 file, apply volume, state = 0
//   0x140628e10  assign the four names + flag, preload +0x28/+0x48, then 0x140628ce0
//   0x140628fe0  play the +0x08 file, apply volume, state = 2
//
// Translated from the assembly (rebuild-asm chunk 140623a30.asm lines
// 4346..4700).  AudioManager virtuals are called through the original vtable;
// the compiler-devirtualised "is it the base no-op" tests are kept
// (slot +0x20 Play vs 0x1405c0240, slot +0x38 Preload vs 0x140308e50, slot
// +0xa0 SetVol vs 0x14018f810).  The volume float goes in xmm2 (third arg).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../include_pending/batch_395_types.hpp"

extern "C" void* sub_14030d300();  // GetAudioManager()

namespace proton {

using namespace proton::b395;

namespace {

using PlayFn = std::uint64_t (*)(void* mgr, RawStr* file, std::uint32_t looping, std::uint32_t isMusic,
                                 std::uint32_t addBasePath, std::uint32_t forceStreaming);
using PreloadFn = void (*)(void* mgr, RawStr* file, std::uint32_t looping, std::uint32_t isMusic,
                           std::uint32_t addBasePath, std::uint32_t forceStreaming);
using SetVolFn = void (*)(void* mgr, std::uint64_t handle, float vol);

struct TmpStr {
    RawStr s;
    TmpStr(const RawStr* src) {
        s.p = s.buf;
        sub_1400883a0(&s, src->p, src->n);
    }
    ~TmpStr() { DisposeStr(&s); }
    TmpStr(const TmpStr&) = delete;
    TmpStr& operator=(const TmpStr&) = delete;
};

void PlayAndSetVol(std::uint8_t* self, std::uint64_t name_off, std::uint32_t state) {
    RawStr* name = reinterpret_cast<RawStr*>(self + name_off);
    if (name->n == 0) {
        GB_FIELD(std::uint64_t, self, 0x90) = 0;
        GB_FIELD(std::uint32_t, self, 0xa8) = state;
        return;
    }
    void* mgr = sub_14030d300();
    std::uint8_t flag = GB_FIELD(std::uint8_t, self, 0xad);
    PlayFn play = GB_VCALL(std::uint64_t(void*, RawStr*, std::uint32_t, std::uint32_t, std::uint32_t,
                                         std::uint32_t), mgr, 0x20);
    std::uint64_t h;
    {
        TmpStr tmp(name);
        if (reinterpret_cast<void*>(play) == GB_GP(void, 0x1405c0240)) {
            h = 0;
        } else {
            h = play(mgr, &tmp.s, 1, 0, flag, 0);
        }
        GB_FIELD(std::uint64_t, self, 0x90) = h;
    }
    void* mgr2 = sub_14030d300();
    SetVolFn setvol = GB_VCALL(void(void*, std::uint64_t, float), mgr2, 0xa0);
    if (reinterpret_cast<void*>(setvol) != GB_GP(void, 0x14018f810)) {
        setvol(mgr2, GB_FIELD(std::uint64_t, self, 0x90), GB_FIELD(float, self, 0xb0));
    }
    GB_FIELD(std::uint32_t, self, 0xa8) = state;
}

void Preload(std::uint8_t* self, std::uint64_t name_off, std::uint8_t flag) {
    void* mgr = sub_14030d300();
    PreloadFn pre = GB_VCALL(void(void*, RawStr*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t),
                             mgr, 0x38);
    TmpStr tmp(reinterpret_cast<RawStr*>(self + name_off));
    if (reinterpret_cast<void*>(pre) != GB_GP(void, 0x140308e50)) {
        pre(mgr, &tmp.s, 0, 0, flag, 0);
    }
}

}  // namespace

// 0x140628ce0
void sub_140628ce0_impl(std::uint8_t* self) { PlayAndSetVol(self, 0x68, 0); }

// 0x140628fe0
void sub_140628fe0_impl(std::uint8_t* self) { PlayAndSetVol(self, 0x08, 2); }

// 0x140628e10
void sub_140628e10_impl(std::uint8_t* self, const RawStr* a, const RawStr* b, const RawStr* c,
                        const RawStr* d, std::uint8_t flag) {
    sub_140ad2440(reinterpret_cast<RawStr*>(self + 0x68), d);
    sub_140ad2440(reinterpret_cast<RawStr*>(self + 0x08), a);
    sub_140ad2440(reinterpret_cast<RawStr*>(self + 0x28), b);
    sub_140ad2440(reinterpret_cast<RawStr*>(self + 0x48), c);
    GB_FIELD(std::uint8_t, self, 0xad) = flag;
    if (GB_FIELD(std::uint64_t, self, 0x30) != 0) Preload(self, 0x28, flag);
    if (GB_FIELD(std::uint64_t, self, 0x50) != 0) Preload(self, 0x48, flag);
    sub_140628ce0_impl(self);
}

}  // namespace proton

GB_HOOK(0x140628ce0, proton::sub_140628ce0_impl)
GB_HOOK(0x140628e10, proton::sub_140628e10_impl)
GB_HOOK(0x140628fe0, proton::sub_140628fe0_impl)
