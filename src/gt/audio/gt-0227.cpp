// Batch gt-0227 (index 226): gt-app audio functions at 0x14030c4a0..0x14030c65b.
//
// All functions operate on the audio manager object (see gt-0228.cpp for the
// observed layout): +0x029 u8, +0x068 u8, +0x0b8 u32 SDL audio device id,
// +0x0f0 std::vector<Entry40> (Entry40 +0 u64 id).
//
// SDL imports: 0x1409c39d8 SDL_LockAudioDevice, 0x1409c3968
// SDL_UnlockAudioDevice, 0x1409c39c8 SDL_PauseAudioDevice (import thunks).
// Translated from text/chunks/14030c491.asm / out/cache/text.dis; Hex-Rays
// JUMPOUTs are tail jumps to those import thunks.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void SDL_LockAudioDevice(std::uint32_t dev);
void SDL_UnlockAudioDevice(std::uint32_t dev);
void SDL_PauseAudioDevice(std::uint32_t dev, int pause_on);
std::uint64_t sub_140305160(const char* fmt, ...);  // printf-like logger
}

namespace gt::audio {

static inline std::uint32_t DeviceId(const void* self) {
    return GB_FIELD(std::uint32_t, self, 0xb8);
}

// 0x14030c4a0: unpause the audio device if one is open.
void sub_14030c4a0(void* self) {
    std::uint32_t dev = DeviceId(self);
    if (dev != 0) SDL_PauseAudioDevice(dev, 0);
}

// 0x14030c4c0: logs *arg via 0x140305160 with the format string at 0x140c237c0
// (first argument ignored; tail call).
std::uint64_t sub_14030c4c0(void* /*unused*/, const std::uint64_t* arg) {
    return sub_140305160(GB_GP(const char, 0x140c237c0), *arg);
}

// 0x14030c4d0: store u8 at +0x68 under the audio device lock.
void* sub_14030c4d0(void* self, std::uint8_t value) {
    if (DeviceId(self) != 0) {
        SDL_LockAudioDevice(DeviceId(self));
        std::uint32_t dev = DeviceId(self);
        GB_FIELD(std::uint8_t, self, 0x68) = value;
        if (dev != 0) SDL_UnlockAudioDevice(dev);
    } else {
        GB_FIELD(std::uint8_t, self, 0x68) = value;
    }
    return self;
}

// 0x14030c520: store u8 at +0x29 under the audio device lock.
void* sub_14030c520(void* self, std::uint8_t value) {
    if (DeviceId(self) != 0) {
        SDL_LockAudioDevice(DeviceId(self));
        std::uint32_t dev = DeviceId(self);
        GB_FIELD(std::uint8_t, self, 0x29) = value;
        if (dev != 0) SDL_UnlockAudioDevice(dev);
    } else {
        GB_FIELD(std::uint8_t, self, 0x29) = value;
    }
    return self;
}

// 0x14030c570 (audio_lock_unlock): under the device lock, does the 40-byte
// entry vector at +0xf0 contain an entry whose first u64 equals id?
// Returns 0 when no device is open.
std::uint64_t AudioHasEntry(void* self, std::uint64_t id) {
    if (DeviceId(self) == 0) return 0;
    SDL_LockAudioDevice(DeviceId(self));
    char* end = GB_FIELD(char*, self, 0xf8);
    char* it = GB_FIELD(char*, self, 0xf0);
    bool found = false;
    if (it != end) {
        while (it != end && *reinterpret_cast<std::uint64_t*>(it) != id) it += 0x28;
        found = (it != end);
    }
    SDL_UnlockAudioDevice(DeviceId(self));
    return found ? 1u : 0u;
}

}  // namespace gt::audio

GB_HOOK(0x14030c4a0, gt::audio::sub_14030c4a0)
GB_HOOK(0x14030c4c0, gt::audio::sub_14030c4c0)
GB_HOOK(0x14030c4d0, gt::audio::sub_14030c4d0)
GB_HOOK(0x14030c520, gt::audio::sub_14030c520)
GB_HOOK(0x14030c570, gt::audio::AudioHasEntry)
