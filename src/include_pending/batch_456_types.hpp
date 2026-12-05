// batch_456_types.hpp - helper layouts for batch gt-0457 (index 456).
//
// Generic libstdc++ layouts manipulated inline by the batch plus the observed
// layouts of the audio-asset name options record and the positioned-audio
// context.  Game objects not listed here are reached through GB_FIELD.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::chat::b456 {

// libstdc++ std::__cxx11::basic_string<char> layout (32 bytes).
struct StdStringRep {
    char* ptr;           // +0x00
    std::uint64_t size;  // +0x08
    union {
        char buf[16];            // +0x10 (SSO)
        std::uint64_t capacity;  // +0x10
    };
};
static_assert(offsetof(StdStringRep, size) == 0x08);
static_assert(offsetof(StdStringRep, buf) == 0x10);
static_assert(sizeof(StdStringRep) == 0x20);

// libstdc++ std::function<...> layout (32 bytes).
struct StdFunctionRep {
    void* storage[2];  // +0x00 _Any_data
    void* manager;     // +0x10 bool(*)(_Any_data&, const _Any_data&, int op)
    void* invoker;     // +0x18
};
static_assert(offsetof(StdFunctionRep, manager) == 0x10);
static_assert(offsetof(StdFunctionRep, invoker) == 0x18);
static_assert(sizeof(StdFunctionRep) == 0x20);

// Options record consumed by 0x1407920f0 / 0x1407926c0 (built by several
// callers, destroyed by 0x14000dda0).
struct AssetNameOpts {
    std::int32_t kind;        // +0x00 (4 or 9 force mp3 -> ogg)
    std::uint8_t flag_4;      // +0x04
    std::uint8_t flag_5;      // +0x05 (flag_4 && flag_5 force mp3 -> ogg)
    std::uint8_t beta_6;      // +0x06 try "<prefix><base>_beta.<ext>" first
    std::uint8_t unknown_7[1];
    StdStringRep prefix_8;    // +0x08
    StdStringRep prefix_28;   // +0x28
    StdFunctionRep exists;    // +0x48 std::function<bool(const std::string&)>
};
static_assert(offsetof(AssetNameOpts, flag_4) == 0x04);
static_assert(offsetof(AssetNameOpts, flag_5) == 0x05);
static_assert(offsetof(AssetNameOpts, beta_6) == 0x06);
static_assert(offsetof(AssetNameOpts, prefix_8) == 0x08);
static_assert(offsetof(AssetNameOpts, prefix_28) == 0x28);
static_assert(offsetof(AssetNameOpts, exists) == 0x48);

// Context consumed by 0x140792d50 (positioned audio): four std::function
// accessors.
struct PositionedAudioCtx {
    StdFunctionRep game_logic;  // +0x00 returns ref to object whose +0 is a float* rect
    StdFunctionRep app;         // +0x20 returns ref to PositionedAudioApp
    StdFunctionRep manager;     // +0x40 returns ref to PositionedAudioManager
    StdFunctionRep notify;      // +0x60 void()
};
static_assert(offsetof(PositionedAudioCtx, app) == 0x20);
static_assert(offsetof(PositionedAudioCtx, manager) == 0x40);
static_assert(offsetof(PositionedAudioCtx, notify) == 0x60);

struct PositionedAudioApp {
    AssetNameOpts* opts;    // +0x00
    StdFunctionRep volume;  // +0x08 std::function<float()>
};
static_assert(offsetof(PositionedAudioApp, volume) == 0x08);

struct PositionedAudioManager {
    StdFunctionRep play;     // +0x00 int(const std::string&, int&, int&, int&, int&)
    StdFunctionRep set_vol;  // +0x20 void(int, float)
};
static_assert(offsetof(PositionedAudioManager, set_vol) == 0x20);

}  // namespace gt::chat::b456
