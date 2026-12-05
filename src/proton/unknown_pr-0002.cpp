// pr-0002: options save helper (proton-sdk-engine origin, no matching upstream
// file found; the message string is not in upstream Proton).
//
// 0x1400014e0 (56 bytes): saves the VariantDB at +0xc8 to the file name
// std::string at +0x128 (VariantDB::Save(fileName, bAddBasePath=false)); on
// failure tail-calls LogError("Could not save local Options settings").
// The original returns whatever is in rax from the callee on either path, so
// both callees are declared with a 64-bit return and the value is passed on.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

// VariantDB::Save(const std::string& fileName, bool bAddBasePath) -> bool (al)
extern "C" std::uint64_t sub_1405d0660(void* variantDb, void* fileName, std::uint32_t addBasePath);
// LogError(const char* fmt, ...) ("ERROR: %s")
extern "C" std::uint64_t sub_1405c0d60(const char* fmt, ...);

namespace proton {

std::uint64_t OptionsHolder_SaveLocalOptions(void* self) {
    std::uint64_t result = sub_1405d0660(reinterpret_cast<char*>(self) + 0xc8,   // layout: VariantDB +0xc8
                                         reinterpret_cast<char*>(self) + 0x128,  // layout: std::string +0x128
                                         0);
    if (static_cast<std::uint8_t>(result) != 0) return result;
    // Original string literal at 0x140ba1000: "Could not save local Options settings"
    return sub_1405c0d60(GB_GP(const char, 0x140ba1000));
}

}  // namespace proton

GB_HOOK(0x1400014e0, proton::OptionsHolder_SaveLocalOptions)
