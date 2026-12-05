// Batch pr-0222 (index 221): proton-sdk-engine 0x140308e50..0x140308ef0.
//
// Most entries are the inline default virtuals of Proton's AudioManager
// (shared/Audio/AudioManager.h), shared by the AudioManager and NativeAudio
// vtables (0x140c24198 / 0x140c242b8).  Slot numbers follow upstream order:
//   7 Preload, 9 Vibrate, 11 Update, 14 DeleteSoundObjectByFileName,
//   16/21 SetFrequency+SetPriority (folded), 22 GetPos, 23 SetPos,
//   26 SetMidiMusicModVol.
// 0x140308ec0 is an unreferenced empty function; 0x140308ef0 is a callback
// (address taken at 0x140b751ad) that reads SDL_GetWindowFlags & 1
// (SDL_WINDOW_FULLSCREEN).  All translated from the disassembly.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" void sub_140305160(const char* fmt, ...);          // LogMsg
extern "C" std::uint32_t SDL_GetWindowFlags(void* window);

namespace proton {

// 0x140308e50: AudioManager::Preload(string, bool, bool, bool, bool) {} (slot 7)
void AudioManager_Preload(void*, void*, bool, bool, bool, bool) {}

// 0x140308e60: AudioManager::Update() {} (slot 11)
void AudioManager_Update(void*) {}

// 0x140308e70: AudioManager::DeleteSoundObjectByFileName(string) { return false; } (slot 14)
std::uint32_t AudioManager_DeleteSoundObjectByFileName(void*, void*) { return 0; }

// 0x140308e80: SetFrequency(AudioHandle, int) / SetPriority(AudioHandle, int) {} (slots 16, 21)
void AudioManager_SetFrequency(void*, std::uint32_t, int) {}

// 0x140308e90: AudioManager::GetPos(AudioHandle) { return 0; } (slot 22)
std::uint32_t AudioManager_GetPos(void*, std::uint32_t) { return 0; }

// 0x140308ea0: AudioManager::SetPos(AudioHandle, uint32) {} (slot 23)
void AudioManager_SetPos(void*, std::uint32_t, std::uint32_t) {}

// 0x140308eb0: AudioManager::SetMidiMusicModVol(float mod) { m_midiVolumeMod = mod; } (slot 26)
// layout: AudioManager +0x64 float m_midiVolumeMod
void AudioManager_SetMidiMusicModVol(void* self, float mod)
{
    GB_FIELD(float, self, 0x64) = mod;
}

// 0x140308ec0: empty function (no references).
void sub_140308ec0_empty() {}

// 0x140308ed0: AudioManager::Vibrate(int) (slot 9)
// layout: AudioManager +0x38 bool m_bVibrationDisabled
void AudioManager_Vibrate(void* self, int /*duration*/)
{
    if (!GB_FIELD(std::uint8_t, self, 0x38))
        sub_140305160(GB_GP(const char, 0x140c20420));   // "Vibrate!"
}

namespace {
struct OutPair0222 {
    std::uint8_t* first;    // +0x00
    std::uint8_t* second;   // +0x08
};
struct Closure0222 {
    OutPair0222* out;       // +0x00
    std::uint8_t* has;      // +0x08
    std::uint8_t* value;    // +0x10
    void** window;          // +0x18 (SDL_Window**)
};
}  // namespace

// 0x140308ef0: callback; arg points at a pointer to the closure.
std::uint32_t sub_140308ef0(Closure0222** arg)
{
    Closure0222* c = *arg;
    OutPair0222* out = c->out;
    std::uint32_t v;
    if (*c->has != 0)
        v = *c->value;
    else
        v = SDL_GetWindowFlags(*c->window) & 1u;
    v ^= 1u;
    *out->first = 1;
    *out->second = static_cast<std::uint8_t>(v);
    return v;
}

}  // namespace proton

// not hooked (entry too small, next function 2 bytes later): GB_HOOK(0x140308e50, proton::AudioManager_Preload)
// not hooked (entry too small, next function 2 bytes later): GB_HOOK(0x140308e60, proton::AudioManager_Update)
GB_HOOK(0x140308e70, proton::AudioManager_DeleteSoundObjectByFileName)
// not hooked (entry too small, next function 2 bytes later): GB_HOOK(0x140308e80, proton::AudioManager_SetFrequency)
GB_HOOK(0x140308e90, proton::AudioManager_GetPos)
// not hooked (entry too small, next function 2 bytes later): GB_HOOK(0x140308ea0, proton::AudioManager_SetPos)
GB_HOOK(0x140308eb0, proton::AudioManager_SetMidiMusicModVol)
// not hooked (entry too small, next function 2 bytes later): GB_HOOK(0x140308ec0, proton::sub_140308ec0_empty)
GB_HOOK(0x140308ed0, proton::AudioManager_Vibrate)
GB_HOOK(0x140308ef0, proton::sub_140308ef0)
