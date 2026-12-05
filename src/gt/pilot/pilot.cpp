// Pilot conversions: small gt-app leaf functions translated 1:1 from the
// original machine code (text/chunks/*.asm + ida-full Hex-Rays output).
// Every function keeps the original's observable semantics including NaN
// handling and the exact return encodings.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_pilot.hpp>

namespace gt::pilot {

// 0x14073e890 (8 bytes): u32 at +0xc of the record pointed to by +0x38.
std::uint32_t CounterRecordValue(const PilotCounterHolder* holder) {
    return holder->record->value_c;
}

// 0x14073e8a0 (8 bytes): store counterpart of 0x14073e890.
void SetCounterRecordValue(PilotCounterHolder* holder, std::uint32_t value) {
    holder->record->value_c = value;
}

// 0x1407b24f0 (46 bytes): three-way float compare returning the original's
// packed encoding: a<b -> 1, a==b -> 0x10100, a>b -> 0x10000,
// unordered -> 0x1010000.  The original writes eax only (zero-extended).
std::uint64_t CompareFloatPacked(float a, float b) {
    if (__builtin_isunordered(a, b)) return 0x1010000;
    if (!(b <= a)) return 1;
    if (a != b) return 0x10000;
    return 0x10100;
}

// 0x14079bbd0 (54 bytes): same encoding, different instruction order in the
// original (separate source function).
std::uint64_t CompareFloatPacked2(float a, float b) {
    if (__builtin_isunordered(a, b)) return 0x1010000;
    if (a == b) return 0x10100;
    if (a > b) return 0x10000;
    return 1;
}

// 0x1407a7e30 (17 bytes): sqrt(x*x + y*y) - sqrtss, no errno path.
float VectorLength(float x, float y) {
    return __builtin_sqrtf(x * x + y * y);
}

// 0x1407a7e50 (25 bytes): distance between (x0,y0) and (x1,y1).
float PointDistance(float x0, float y0, float x1, float y1) {
    float dx = x0 - x1;
    float dy = y0 - y1;
    return __builtin_sqrtf(dx * dx + dy * dy);
}

// 0x14021bfb0 / 0x14021bfd0 / 0x1401be710 / 0x1401be730 (21 bytes each):
// int field of the optional stat block, 0 when absent.
std::int32_t StatCD0(const PilotStatOwner* owner) {
    return owner->stats ? owner->stats->value_cd0 : 0;
}
std::int32_t StatCD4(const PilotStatOwner* owner) {
    return owner->stats ? owner->stats->value_cd4 : 0;
}
std::int32_t StatCC8(const PilotStatOwner* owner) {
    return owner->stats ? owner->stats->value_cc8 : 0;
}
std::int32_t StatCCC(const PilotStatOwner* owner) {
    return owner->stats ? owner->stats->value_ccc : 0;
}

// 0x14021bff0 (25 bytes): float field of the optional stat block, 0.0f when absent.
float StatCD8(const PilotStatOwner* owner) {
    return owner->stats ? owner->stats->value_cd8 : 0.0f;
}

// 0x1401d0920 (44 bytes): object at +0x998 present and either its u32 at
// +0x140 differs from 2000000000 or its pointer at +0x178 is non-null.
bool HasActiveLink(const void* self) {
    const void* link = GB_FIELD(const void*, self, 0x998);
    if (!link) return false;
    if (GB_FIELD(const std::uint32_t, link, 0x140) != 2000000000u) return true;
    return GB_FIELD(const void* const, link, 0x178) != nullptr;
}

// 0x1407e5eb0 (39 bytes): membership test over ids 6..56 (bitmask
// 0x0100004100810840) plus id 77.
bool IsIdInSetA(std::uint32_t id) {
    if (id > 0x38) return id == 77;
    if (id <= 5) return false;
    return (0x0100004100810840ull >> id) & 1;
}

// 0x1407e5e90 (29 bytes): membership test over ids 15..76 (bitmask
// 0x2100204080500001 relative to 15).
bool IsIdInSetB(std::uint32_t id) {
    std::uint32_t rel = id - 15;
    if (rel >= 0x3e) return false;
    return (0x2100204080500001ull >> rel) & 1;
}

// 0x14073eab0 (29 bytes): id is 4822, 4826, 4824 or 4828.
bool IsIdInSetC(std::int32_t id) {
    if (((id - 4822) & ~4) == 0) return true;
    return (id | 4) == 4828;
}

// 0x1407b2520 (33 bytes): zero the u32 at +0 when the float at +0x20 is <= 0
// (NaN leaves it unchanged).
void ClearIfNonPositive(void* self) {
    if (GB_FIELD(const float, self, 0x20) <= 0.0f) GB_FIELD(std::uint32_t, self, 0) = 0;
}

// 0x140820f10 (53 bytes): when either flag is set, id (16-bit) is one of
// 0x694, 0x778, 0x115e, 0x1182.
bool IsSpecialTileId(std::uint16_t id, bool flag_a, bool flag_b) {
    if (!flag_a && !flag_b) return false;
    return id == 0x694 || id == 0x778 || id == 0x115e || id == 0x1182;
}

}  // namespace gt::pilot

GB_HOOK(0x14073e890, gt::pilot::CounterRecordValue)
GB_HOOK(0x14073e8a0, gt::pilot::SetCounterRecordValue)
GB_HOOK(0x1407b24f0, gt::pilot::CompareFloatPacked)
GB_HOOK(0x14079bbd0, gt::pilot::CompareFloatPacked2)
GB_HOOK(0x1407a7e30, gt::pilot::VectorLength)
GB_HOOK(0x1407a7e50, gt::pilot::PointDistance)
GB_HOOK(0x14021bfb0, gt::pilot::StatCD0)
GB_HOOK(0x14021bfd0, gt::pilot::StatCD4)
GB_HOOK(0x1401be710, gt::pilot::StatCC8)
GB_HOOK(0x1401be730, gt::pilot::StatCCC)
GB_HOOK(0x14021bff0, gt::pilot::StatCD8)
GB_HOOK(0x1401d0920, gt::pilot::HasActiveLink)
GB_HOOK(0x1407e5eb0, gt::pilot::IsIdInSetA)
GB_HOOK(0x1407e5e90, gt::pilot::IsIdInSetB)
GB_HOOK(0x14073eab0, gt::pilot::IsIdInSetC)
GB_HOOK(0x1407b2520, gt::pilot::ClearIfNonPositive)
GB_HOOK(0x140820f10, gt::pilot::IsSpecialTileId)
