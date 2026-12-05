// batch_315_types.hpp - layouts introduced by batch gt-0316 (index 315).
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge {

// 0x28-byte parameter block passed to the native particle scene draw
// 0x1404b5c60 (four floats from a constant, zeroed tail).
struct ParticleCameraParams {
    float v[4];            // +0x00
    std::uint64_t z10[2];  // +0x10
    std::uint64_t q20;     // +0x20
};
static_assert(offsetof(ParticleCameraParams, z10) == 0x10);
static_assert(offsetof(ParticleCameraParams, q20) == 0x20);
static_assert(sizeof(ParticleCameraParams) == 0x28);

// std::shared_ptr<T> (GCC): element pointer + control block.
struct ModelSharedPtr {
    void* ptr;   // +0x00
    void* ctrl;  // +0x08
};
static_assert(sizeof(ModelSharedPtr) == 0x10);

// std::__cxx11::string raw layout
struct RawString315 {
    char* p;            // +0x00
    std::uint64_t len;  // +0x08
    char buf[16];       // +0x10
};
static_assert(sizeof(RawString315) == 0x20);

// 0x60-byte object built by 0x1404b7fe0 (operator new(0x60)).
struct ParticleModelHolder {
    ModelSharedPtr model;      // +0x00
    std::uint64_t zero_10[4];  // +0x10 .. +0x2f
    std::uint64_t unknown_30;  // +0x30
    std::uint16_t flags_38;    // +0x38
    std::uint8_t unknown_3a[6];
    RawString315 name;         // +0x40
};
static_assert(offsetof(ParticleModelHolder, zero_10) == 0x10);
static_assert(offsetof(ParticleModelHolder, unknown_30) == 0x30);
static_assert(offsetof(ParticleModelHolder, flags_38) == 0x38);
static_assert(offsetof(ParticleModelHolder, name) == 0x40);
static_assert(sizeof(ParticleModelHolder) == 0x60);

}  // namespace gt::lua_bridge
