// Batch gt-0303 (index 302): 3 gt-app functions 0x140464680..0x140464730
// (test/verification harness: native tile toggle failure report, checked
// 0xf8-stride vector element lookup, inventory SELECT step machine).
//
// Globals (harness step state):
//   0x140def6e8 u32 phase, 0x140def6ec u32 stage, 0x140def6fc u32 idx
//   0x140def6f0 u32 timestamp of last step
//   0x140def6f4 u32 select state, 0x140def6f8 u32 select retry count
//   (both cleared together by one 64-bit store at 0x140def6f4)
//   0x140d099b0 int* (value converted to float as threshold base)
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_302_types.hpp"

extern "C" {
std::uint64_t sub_1405c0d60(const char* fmt, ...);        // failure log
void sub_140305160(const char* fmt, ...);                 // LogMsg
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);    // std::__throw_out_of_range_fmt
void* __acrt_iob_func(unsigned idx);
int fflush(void* f);
void sub_1402ce470(void* p);
float sub_1402cdf50(void* p);
void* sub_1402ce160(void* result, void* p);
void* sub_1402cdf80(void* result, void* p, std::int64_t index);
void sub_1402ce540(void* p);
void sub_140061ac0(void* ctx, float x, float y);
void sub_1400ed0b0(void* ctx, float x, float y);
}

namespace gt::testharness {

// 0x140464680: report "Native tile toggle %s FAIL phase%u stage%u idx%u: %s"
// and flush stdout (tail call; returns fflush's result).
int sub_140464680(const char* const* name, const char* reason)
{
    sub_1405c0d60(GB_GP(const char, 0x140c59248), *name,
                  GB_G(std::uint32_t, 0x140def6e8), GB_G(std::uint32_t, 0x140def6ec),
                  GB_G(std::uint32_t, 0x140def6fc), reason);
    return fflush(__acrt_iob_func(1));
}

// 0x1404646d0: &vec.at(col + row * width) for a vector of 0xf8-byte elements
// (width u32 at +0x38, vector begin/end at +0x68/+0x70).
void* sub_1404646d0(std::uint8_t* self, std::int32_t col, std::int32_t row)
{
    std::uint64_t idx = static_cast<std::uint64_t>(GB_FIELD(std::uint32_t, self, 0x38)) *
                            static_cast<std::uint64_t>(static_cast<std::int64_t>(row)) +
                        static_cast<std::uint64_t>(static_cast<std::int64_t>(col));
    std::uint8_t* begin = GB_FIELD(std::uint8_t*, self, 0x68);
    std::uint8_t* end = GB_FIELD(std::uint8_t*, self, 0x70);
    std::uint64_t size = static_cast<std::uint64_t>(
                             static_cast<std::int64_t>(end - begin) >> 3) *
                         0xef7bdef7bdef7bdfULL;
    if (idx >= size)
        sub_140b99ad0(GB_GP(const char, 0x140c59280), idx, size);
    return begin + idx * 0xf8;
}

namespace {
struct Vec2Result { float x; float y; std::uint64_t pad; };
}

// 0x140464730: inventory SELECT step for item id `id`.
// args[0] = context object, args[1] = int* current time.
int sub_140464730(void* const* args, std::int32_t id)
{
    std::uint32_t& state = GB_G(std::uint32_t, 0x140def6f4);
    std::uint32_t& retries = GB_G(std::uint32_t, 0x140def6f8);
    std::uint32_t& last = GB_G(std::uint32_t, 0x140def6f0);

    std::uint32_t st = state;
    if (st == 0) {
        sub_1402ce470(static_cast<std::uint8_t*>(args[0]) + 0xc038);
        std::uint32_t now = *static_cast<const std::uint32_t*>(args[1]);
        state = 1;
        last = now;
        return 0;
    }
    const std::uint32_t* timep = static_cast<const std::uint32_t*>(args[1]);
    std::uint32_t elapsed = *timep - last;
    if (st == 1) {
        if (elapsed <= 0x257)
            return 0;
        float v = sub_1402cdf50(static_cast<std::uint8_t*>(args[0]) + 0xc038);
        std::uint8_t* ctx = static_cast<std::uint8_t*>(args[0]);
        float scaled = GB_G(float, 0x140c5adf8) * GB_FIELD(float, ctx, 0xc31c);
        float thr = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)) - scaled;
        if (v > thr) {
            Vec2Result r;
            sub_1402ce160(&r, ctx + 0xc038);
            float x = r.x, y = r.y;
            sub_140061ac0(args[0], x, y);
            sub_1400ed0b0(args[0], x, y);
            last = *static_cast<const std::uint32_t*>(args[1]);
            return 0;
        }
        const std::uint8_t* end = GB_FIELD(const std::uint8_t*, ctx, 0xebb8);
        const std::uint8_t* begin = GB_FIELD(const std::uint8_t*, ctx, 0xebb0);
        std::int64_t count = 0;
        if (begin != end) {
            const std::uint8_t* p = begin;
            for (; p != end; p += 4) {
                if (static_cast<std::int32_t>(*reinterpret_cast<const std::uint16_t*>(p)) == id)
                    break;
            }
            if (p != end) {
                Vec2Result r;
                sub_1402cdf80(&r, ctx + 0xc038, static_cast<std::int64_t>(p - begin) >> 2);
                float x = r.x, y = r.y;
                sub_140061ac0(args[0], x, y);
                sub_1400ed0b0(args[0], x, y);
                std::uint32_t now = *static_cast<const std::uint32_t*>(args[1]);
                state = 2;
                last = now;
                return 0;
            }
            count = static_cast<std::int64_t>(end - begin) >> 2;
        }
        sub_140305160(GB_GP(const char, 0x140c592d0), id, count);
        return -1;
    }
    if (st != 2) {
        if (elapsed > 0x257) {
            GB_G(std::uint64_t, 0x140def6f4) = 0;
            return 1;
        }
        return 0;
    }
    if (elapsed <= 0x15d)
        return 0;
    std::uint8_t* ctx = static_cast<std::uint8_t*>(args[0]);
    std::int32_t active = GB_FIELD(std::int32_t, ctx, 0xebe8);
    if (active == id && GB_FIELD(std::int32_t, ctx, 0xc350) == active) {
        sub_1402ce540(ctx + 0xc038);
        std::uint32_t now = *static_cast<const std::uint32_t*>(args[1]);
        state = 3;
        last = now;
        return 0;
    }
    std::uint32_t n = retries;
    if (n > 3) {
        sub_140305160(GB_GP(const char, 0x140c59308), id, active,
                      GB_FIELD(std::int32_t, ctx, 0xc350));
        return -1;
    }
    state = 1;
    retries = n + 1;
    last = *timep;
    return 0;
}

}  // namespace gt::testharness

GB_HOOK(0x140464680, gt::testharness::sub_140464680)
GB_HOOK(0x1404646d0, gt::testharness::sub_1404646d0)
GB_HOOK(0x140464730, gt::testharness::sub_140464730)
