// Batch pr-0174 (proton-sdk-engine, upstream file not identified).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" std::int64_t sub_1405d4b90(void* value, std::uint32_t flag);

namespace proton {

// 0x14026c3b0 (113 bytes): looks up *key in a std::map<uint32_t, T*> held by
// the object at (*self)+0x1900 (map header at +0x388, root at +0x390) and
// tail-calls sub_1405d4b90(found value or nullptr, *flag).
// layout: map node: left +0x10, right +0x18, key u32 +0x20, value ptr +0x28
std::int64_t sub_14026c3b0(void** self, const std::uint32_t* key, const std::uint8_t* flag) {
    void* owner = GB_FIELD(void*, *self, 0x1900);
    void* node = GB_FIELD(void*, owner, 0x390);
    std::uint32_t f = *flag;
    if (node != nullptr) {
        void* header = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(owner) + 0x388);
        std::uint32_t k = *key;
        void* best = header;
        while (node != nullptr) {
            if (GB_FIELD(std::uint32_t, node, 0x20) < k) {
                node = GB_FIELD(void*, node, 0x18);
            } else {
                best = node;
                node = GB_FIELD(void*, node, 0x10);
            }
        }
        // node == nullptr here
        if (best != header && k >= GB_FIELD(std::uint32_t, best, 0x20))
            node = GB_FIELD(void*, best, 0x28);
    }
    return sub_1405d4b90(node, f);
}

}  // namespace proton

GB_HOOK(0x14026c3b0, proton::sub_14026c3b0)
