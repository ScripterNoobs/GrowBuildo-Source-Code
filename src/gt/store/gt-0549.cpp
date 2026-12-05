// gt-0549: 0x1409bc300 - builds the store item list (139 entries: locks, seed
// packs, backpack upgrades, item packs, ...).  For every entry the original
// constructs a temporary at rsp+0x20 (sub_1409b93a0), assigns five strings
// from original literals (sub_140ad1160), stores the scalar fields, assigns a
// byte range from an original table (sub_1409bb330), appends the temporary to
// the list in rcx (sub_1409b94e0) and destroys it (sub_14063ae30).  The
// landing pads destroy the temporary and resume unwinding; the RAII guard
// reproduces that.  Callers (0x14063fca7, 0x1406404bb, 0x140640707) ignore rax.
// Generated mechanically from the disassembly (every literal and table address
// is the original one, in the original order); see
// gb-analysis-scratch/gen548/gen.py.
#include <cstdint>
#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_548_types.hpp"

extern "C" {
void sub_1409b93a0(void* item);                                         // StoreItemTemp ctor
void sub_140ad1160(void* str, const char* s);                           // string::assign(const char*)
void sub_1409bb330(void* vec, const std::uint8_t* first, const std::uint8_t* last);  // range assign
void sub_1409b94e0(void* items, const void* item);                       // append copy to list
void sub_14063ae30(void* item);                                         // StoreItemTemp dtor
}

namespace gt::store {

namespace {
struct StoreItemTempGuard {
    StoreItemTemp* item;
    ~StoreItemTempGuard() { sub_14063ae30(item); }
};
} // namespace

void sub_1409bc300(void* items)
{
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cddbb0));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cddbbb));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cddbd0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cddc68));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.value_90 = 0x300000001ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x3200000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce9210), GB_GP(const std::uint8_t, 0x140ce9228));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cddc8d));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cddc96));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cddca8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cddc68));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.value_90 = 0x100000001ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xc800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce91f0), GB_GP(const std::uint8_t, 0x140ce9208));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cddd3c));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cddd46));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cddd58));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cddc68));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.value_90 = 0x400000000ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x1f400000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce91d0), GB_GP(const std::uint8_t, 0x140ce91e8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cddded));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdddf8));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdde10));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cddc68));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.value_90 = 0x700000000ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x7d000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce91b0), GB_GP(const std::uint8_t, 0x140ce91c8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cddf7d));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cddf88));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cddfb0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cddc68));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x600000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xc800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce9190), GB_GP(const std::uint8_t, 0x140ce91a8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cde044));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cde052));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cde068));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cddc68));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x600000001ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x7d000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce9170), GB_GP(const std::uint8_t, 0x140ce9188));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cde178));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cde17e));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cde198));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cddc68));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.value_90 = 0x400000001ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x6400000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce9140), GB_GP(const std::uint8_t, 0x140ce9170));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cde1dd));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cde1e7));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cde200));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cddc68));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x700000001ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x1f400000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce9110), GB_GP(const std::uint8_t, 0x140ce9128));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cde255));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cde268));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cde290));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cddc68));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x100000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x6400000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce90f0), GB_GP(const std::uint8_t, 0x140ce9108));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cde32c));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cde333));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cddc8c));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cddc68));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x200000001ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x0ull;
        sub_1409bb330(&item.vector_98, nullptr, nullptr);
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cde342));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cde34b));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cde368));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cddc68));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cde379));
        item.value_00 = 0xau;
        item.value_48 = 0x13883f7d70a4ull;
        item.value_90 = 0x1ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x0ull;
        sub_1409bb330(&item.vector_98, nullptr, nullptr);
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cde387));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cde398));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cde3b8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cddc68));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cde3cb));
        item.value_00 = 0xau;
        item.value_48 = 0x2ee03ffeb852ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x0ull;
        item.value_90 = 0x500000000ull;
        sub_1409bb330(&item.vector_98, nullptr, nullptr);
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cde3d9));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cde3e8));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cde407));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cde420));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cde445));
        item.value_00 = 0xau;
        item.value_48 = 0x9c40409fae14ull;
        item.value_90 = 0x200000000ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x1ull;
        sub_1409bb330(&item.vector_98, nullptr, nullptr);
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cde453));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cde460));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cde485));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cddc68));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cde497));
        item.value_00 = 0xau;
        item.value_48 = 0x186a0411fd70aull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x2ull;
        item.value_90 = 0x500000001ull;
        sub_1409bb330(&item.vector_98, nullptr, nullptr);
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cde4a5));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cde4b7));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cde4c4));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cde4e0));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cde506));
        item.value_00 = 0xau;
        item.value_48 = 0x27100416fd70aull;
        item.value_90 = 0x400000000ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x0ull;
        sub_1409bb330(&item.vector_98, nullptr, nullptr);
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cde514));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cde51d));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cddc8c));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cddc68));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.value_90 = 0x200000000ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x0ull;
        sub_1409bb330(&item.vector_98, nullptr, nullptr);
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cde526));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cde530));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cde558));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cddc68));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.value_90 = 0x300000000ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xf00000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce90c0), GB_GP(const std::uint8_t, 0x140ce90f0));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cde5e6));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cde5ee));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cde608));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cde420));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_90 = 0x0ull;
        item.value_d8 = 0x3200000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce9090), GB_GP(const std::uint8_t, 0x140ce90a8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cde676));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cde683));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cde6a0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cde420));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x100000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x1f400000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce9070), GB_GP(const std::uint8_t, 0x140ce9088));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cde716));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cde723));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cde740));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cde420));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x300000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xc800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce9040), GB_GP(const std::uint8_t, 0x140ce9070));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cde7a2));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cde7ad));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cde7c8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cde420));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x400000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x138800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce9010), GB_GP(const std::uint8_t, 0x140ce9028));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cde83a));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cde844));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cde858));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cde420));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x600000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x138800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8f20), GB_GP(const std::uint8_t, 0x140ce9010));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cde92e));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cde938));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cde950));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cde420));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x700000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xdac00000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8e00), GB_GP(const std::uint8_t, 0x140ce8f08));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdea60));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdea6b));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdea80));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdeb58));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_90 = 0x0ull;
        item.value_d8 = 0x138800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8d40), GB_GP(const std::uint8_t, 0x140ce8e00));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdeb7d));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdeb89));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdeba0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdeb58));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x100000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x138800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8c80), GB_GP(const std::uint8_t, 0x140ce8d28));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdec23));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdec2c));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdec40));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdeb58));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x200000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x61a800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8c60), GB_GP(const std::uint8_t, 0x140ce8c78));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdec9f));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdecab));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdecc0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdeb58));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_90 = 0x500000000ull;
        item.value_d8 = 0x61a800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8c40), GB_GP(const std::uint8_t, 0x140ce8c58));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cded93));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdeda1));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cddc8c));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdeb58));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.value_90 = 0x300000000ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x0ull;
        sub_1409bb330(&item.vector_98, nullptr, nullptr);
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdedac));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdedb7));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cddc8c));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdeb58));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.value_90 = 0x400000000ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x0ull;
        sub_1409bb330(&item.vector_98, nullptr, nullptr);
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdedc7));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdedd4));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdede8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdeb58));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x600000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x138800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8b80), GB_GP(const std::uint8_t, 0x140ce8c40));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdeeb8));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdeec4));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdeed8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdeb58));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x700000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x138800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8ac0), GB_GP(const std::uint8_t, 0x140ce8b80));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdef74));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdef80));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdef98));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdf078));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_90 = 0x0ull;
        item.value_d8 = 0x138800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8a00), GB_GP(const std::uint8_t, 0x140ce8ac0));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdf09d));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdf0aa));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdf0c0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdf078));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x100000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x271000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8920), GB_GP(const std::uint8_t, 0x140ce89f8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdf206));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdf215));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdf228));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdf078));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x200000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x138800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce88f0), GB_GP(const std::uint8_t, 0x140ce8908));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdf357));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdf361));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdf380));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdf078));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x300000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x61a800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce88d0), GB_GP(const std::uint8_t, 0x140ce88e8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdf45d));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdf470));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdf492));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cddc68));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x4e2041200000ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x0ull;
        item.value_90 = 0x500000001ull;
        sub_1409bb330(&item.vector_98, nullptr, nullptr);
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdf4a8));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdf4b4));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdf4d0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdf078));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x400000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x271000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce87e0), GB_GP(const std::uint8_t, 0x140ce88d0));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdf629));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdf634));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdf648));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdf078));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_90 = 0x500000000ull;
        item.value_d8 = 0x4e2000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce86c0), GB_GP(const std::uint8_t, 0x140ce87c8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdf745));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdf753));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cddc8c));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdf078));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.value_90 = 0x600000000ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x0ull;
        sub_1409bb330(&item.vector_98, nullptr, nullptr);
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdf761));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdf76d));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdf788));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdf078));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x700000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x3a9800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8660), GB_GP(const std::uint8_t, 0x140ce86a8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdf8ea));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdf8f4));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdf908));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdfa58));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_90 = 0x0ull;
        item.value_d8 = 0x3a9800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8540), GB_GP(const std::uint8_t, 0x140ce8648));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdfa7d));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdfa89));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdfaa0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdfa58));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x100000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xc35000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8510), GB_GP(const std::uint8_t, 0x140ce8528));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdfbdb));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdfbe8));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdfc00));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdfa58));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x300000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x138800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8400), GB_GP(const std::uint8_t, 0x140ce8508));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdfd39));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdfd46));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdfd58));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdfa58));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.value_90 = 0x400000000ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x0ull;
        sub_1409bb330(&item.vector_98, nullptr, nullptr);
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdfd96));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdfda4));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdfdc0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdfa58));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_90 = 0x500000000ull;
        item.value_d8 = 0x3e800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce83d0), GB_GP(const std::uint8_t, 0x140ce83e8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdfeab));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdfeb9));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdfed8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdfa58));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x600000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x271000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce83b0), GB_GP(const std::uint8_t, 0x140ce83c8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140cdff92));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140cdff9f));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cdffc0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cdfa58));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x700000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x271000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8390), GB_GP(const std::uint8_t, 0x140ce83a8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce007c));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce0090));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce00b8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0158));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_90 = 0x500000000ull;
        item.value_d8 = 0x271000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8370), GB_GP(const std::uint8_t, 0x140ce8388));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce017d));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce018c));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce01b0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0238));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_90 = 0x500000000ull;
        item.value_d8 = 0x4e2000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8350), GB_GP(const std::uint8_t, 0x140ce8368));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce025e));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce0268));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce0278));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0158));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_90 = 0x0ull;
        item.value_d8 = 0x1f4000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8240), GB_GP(const std::uint8_t, 0x140ce8348));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce03a6));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce03af));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce03c8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0158));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x100000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x61a800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8220), GB_GP(const std::uint8_t, 0x140ce8238));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce0474));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce0480));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce0490));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0158));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x300000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x61a800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8200), GB_GP(const std::uint8_t, 0x140ce8218));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce0516));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce0520));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce0538));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0158));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x200000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x1f4000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce8080), GB_GP(const std::uint8_t, 0x140ce8200));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce06c9));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce06d6));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce06e8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0158));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x400000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x4e2000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7fe0), GB_GP(const std::uint8_t, 0x140ce8070));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce0814));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce081f));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce0830));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0158));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x600000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x138800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7ec0), GB_GP(const std::uint8_t, 0x140ce7fe0));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce09bb));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce09c6));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce09d8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0158));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x700000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x3a9800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7e90), GB_GP(const std::uint8_t, 0x140ce7ea8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce0b7a));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce0b85));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce0ba0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0d40));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_90 = 0x0ull;
        item.value_d8 = 0x9c4000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7e70), GB_GP(const std::uint8_t, 0x140ce7e88));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce0d65));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce0d70));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce0d88));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0d40));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x100000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x1f400000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7e50), GB_GP(const std::uint8_t, 0x140ce7e68));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce0efd));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce0f07));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce0f18));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0d40));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x300000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x61a800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7e30), GB_GP(const std::uint8_t, 0x140ce7e48));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce0f91));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce0f9e));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce0fb0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0d40));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x200000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x2ee000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7cc0), GB_GP(const std::uint8_t, 0x140ce7e28));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce10f9));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce1106));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce1118));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0d40));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x400000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x3a9800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7c90), GB_GP(const std::uint8_t, 0x140ce7ca8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce11e4));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce11f2));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce1208));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0d40));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_90 = 0x500000000ull;
        item.value_d8 = 0x3a9800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7c70), GB_GP(const std::uint8_t, 0x140ce7c88));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce12fe));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce1305));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce1320));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0d40));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x600000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x4e2000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7c50), GB_GP(const std::uint8_t, 0x140ce7c68));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce1424));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce142b));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce1440));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0d40));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x700000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x61a800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7c30), GB_GP(const std::uint8_t, 0x140ce7c48));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce14fb));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce150c));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce1528));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce1620));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_90 = 0x0ull;
        item.value_d8 = 0x138800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7b20), GB_GP(const std::uint8_t, 0x140ce7c28));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce1645));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce1652));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cddc8c));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce1620));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.value_90 = 0x100000000ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x0ull;
        sub_1409bb330(&item.vector_98, nullptr, nullptr);
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce1668));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce1676));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce1698));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce1620));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x200000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x271000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7b00), GB_GP(const std::uint8_t, 0x140ce7b18));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce1784));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce178f));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce17a8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce1620));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x300000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x9c4000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7ae0), GB_GP(const std::uint8_t, 0x140ce7af8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce187b));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce1888));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce18a0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce1620));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x400000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x3e800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7ac0), GB_GP(const std::uint8_t, 0x140ce7ad8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce1a0a));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce1a17));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce1a30));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce1620));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_90 = 0x500000000ull;
        item.value_d8 = 0x3a9800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7aa0), GB_GP(const std::uint8_t, 0x140ce7ab8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce1b5d));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce1b68));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce1b78));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce1620));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x600000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x138800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7a80), GB_GP(const std::uint8_t, 0x140ce7a98));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce1c75));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce1c7f));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce1c90));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce1620));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x700000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x271000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce79a0), GB_GP(const std::uint8_t, 0x140ce7a78));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce1dda));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce1de5));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce1df8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce1e98));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x100000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xffffff3800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7980), GB_GP(const std::uint8_t, 0x140ce7998));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce1ebd));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce1ec8));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140cddc8c));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce1e98));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.value_90 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x0ull;
        sub_1409bb330(&item.vector_98, nullptr, nullptr);
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce1ed8));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce1ee2));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce1ef8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce1e98));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x200000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xfffffff600000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7960), GB_GP(const std::uint8_t, 0x140ce7978));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce1f64));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce1f70));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce1f98));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce1e98));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x300000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xffffffce00000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7940), GB_GP(const std::uint8_t, 0x140ce7958));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce203a));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce2047));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce2058));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce1e98));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x400000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xffffff9c00000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7920), GB_GP(const std::uint8_t, 0x140ce7938));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce20c3));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce20ca));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce20d8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce1e98));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_d8 = 0xffffffb500000000ull;
        item.value_90 = 0x500000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7900), GB_GP(const std::uint8_t, 0x140ce7918));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce211f));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce2129));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce2138));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce1e98));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x600000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x138800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7820), GB_GP(const std::uint8_t, 0x140ce78f8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce2258));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce2267));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce2280));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce1e98));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x700000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x3a9800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce77f0), GB_GP(const std::uint8_t, 0x140ce7808));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce23fd));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce2405));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce2418));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce2478));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_90 = 0x0ull;
        item.value_d8 = 0xffffff6a00000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce77d0), GB_GP(const std::uint8_t, 0x140ce77e8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce249e));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce24a2));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce24b8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce2478));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x100000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x753000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce77b0), GB_GP(const std::uint8_t, 0x140ce77c8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce256e));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce257a));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce2590));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce2478));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x200000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x177000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce76c0), GB_GP(const std::uint8_t, 0x140ce77b0));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce2693));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce269e));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce26b8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce2478));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x300000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xffffffe200000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7690), GB_GP(const std::uint8_t, 0x140ce76a8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce2756));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce275e));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce2778));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce2478));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x400000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xc35000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7670), GB_GP(const std::uint8_t, 0x140ce7688));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce27fa));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce2806));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce2818));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce2478));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_d8 = 0xffffffc400000000ull;
        item.value_90 = 0x500000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7650), GB_GP(const std::uint8_t, 0x140ce7668));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce28bf));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce28c9));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce28d8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce2478));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x600000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xc35000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce75c0), GB_GP(const std::uint8_t, 0x140ce7650));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce29e3));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce29f2));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce2a08));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce2478));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x700000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x4e2000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce74a0), GB_GP(const std::uint8_t, 0x140ce75c0));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce2b87));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce2b93));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce2ba8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce2c98));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_90 = 0x0ull;
        item.value_d8 = 0x270f00000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7380), GB_GP(const std::uint8_t, 0x140ce7488));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce2cbe));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce2cd0));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce2cf8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce2c98));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x200000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x38400000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7350), GB_GP(const std::uint8_t, 0x140ce7368));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce2d9e));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce2db0));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce2dd8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce2c98));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x300000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x271000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7330), GB_GP(const std::uint8_t, 0x140ce7348));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce2ec2));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce2ece));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce2ee0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce2c98));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x400000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xffffff3800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7310), GB_GP(const std::uint8_t, 0x140ce7328));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce2f68));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce2f75));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce2f88));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce2c98));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_d8 = 0xffffffa600000000ull;
        item.value_90 = 0x500000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce72f0), GB_GP(const std::uint8_t, 0x140ce7308));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce3061));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce306b));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce3080));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce2c98));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x100000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x753000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce72d0), GB_GP(const std::uint8_t, 0x140ce72e8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce317d));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce3188));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce31a0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce2c98));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x600000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xc35000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce72b0), GB_GP(const std::uint8_t, 0x140ce72c8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce3261));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce326d));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce3280));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce2c98));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x700000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xffffff4c00000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7290), GB_GP(const std::uint8_t, 0x140ce72a8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce32c6));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce32d0));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce32e8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce3470));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_90 = 0x0ull;
        item.value_d8 = 0x1f4000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce71e0), GB_GP(const std::uint8_t, 0x140ce7288));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce3496));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce349d));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce34b0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce3470));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x100000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x61a800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce71b0), GB_GP(const std::uint8_t, 0x140ce71c8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce357b));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce3585));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce3598));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce3470));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x200000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x9c4000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7190), GB_GP(const std::uint8_t, 0x140ce71a8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce367f));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce3688));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce36a0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce3470));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x400000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xffffffe200000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7170), GB_GP(const std::uint8_t, 0x140ce7188));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce37ba));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce37c4));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce37d8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce3470));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x300000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x138800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7150), GB_GP(const std::uint8_t, 0x140ce7168));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce38a5));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce38b0));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce38c0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce3470));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_d8 = 0x138800000000ull;
        item.value_90 = 0x500000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce70c0), GB_GP(const std::uint8_t, 0x140ce7150));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce39e4));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce39f0));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce3a08));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce3470));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x600000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x4e2000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7090), GB_GP(const std::uint8_t, 0x140ce70a8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce3b06));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce3b12));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce3b28));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce3470));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x700000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xffffff8300000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7070), GB_GP(const std::uint8_t, 0x140ce7088));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce3ba6));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce3bb3));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce3bc8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce3c88));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_90 = 0x0ull;
        item.value_d8 = 0xfa000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce7020), GB_GP(const std::uint8_t, 0x140ce7068));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce3cae));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce3cbe));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce3cd8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce3c88));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x100000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x3a9800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6f60), GB_GP(const std::uint8_t, 0x140ce7008));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce3dde));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce3ded));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce3e08));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce3c88));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x200000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xc35000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6f40), GB_GP(const std::uint8_t, 0x140ce6f58));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce3f10));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce3f1d));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce3f30));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce3c88));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x300000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x3a9800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6f20), GB_GP(const std::uint8_t, 0x140ce6f38));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce3fb3));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce3fbc));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce3fd8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce3c88));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x400000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xffffffd800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6f00), GB_GP(const std::uint8_t, 0x140ce6f18));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce40ab));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce40b9));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce40d0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce3c88));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x700000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xffffff3800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6ee0), GB_GP(const std::uint8_t, 0x140ce6ef8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce41d3));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce41df));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce41f0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce3c88));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_90 = 0x500000000ull;
        item.value_d8 = 0x753000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6ec0), GB_GP(const std::uint8_t, 0x140ce6ed8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce428e));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce429e));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce42b8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce3c88));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x600000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x1f4000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6ea0), GB_GP(const std::uint8_t, 0x140ce6eb8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce43e7));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce43f3));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce4408));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce4510));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_90 = 0x0ull;
        item.value_d8 = 0x271000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6e20), GB_GP(const std::uint8_t, 0x140ce6e98));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce4536));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce4542));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce4558));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce4510));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x100000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x271000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6d80), GB_GP(const std::uint8_t, 0x140ce6e10));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce461d));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce4628));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce4638));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce4510));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x200000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xc35000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6d50), GB_GP(const std::uint8_t, 0x140ce6d68));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce468f));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce469f));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce46b8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce4510));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x300000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x138800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6d30), GB_GP(const std::uint8_t, 0x140ce6d48));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce485b));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce4865));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce4878));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce4510));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x400000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x186a000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6d10), GB_GP(const std::uint8_t, 0x140ce6d28));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce4967));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce4971));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce4980));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce4510));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_d8 = 0xffffff9c00000000ull;
        item.value_90 = 0x500000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6cf0), GB_GP(const std::uint8_t, 0x140ce6d08));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce4a6c));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce4a76));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce4a88));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce4510));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x600000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x4e2000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6c60), GB_GP(const std::uint8_t, 0x140ce6cf0));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce4bf9));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce4c02));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce4c10));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce4510));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x700000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x1b5800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6c40), GB_GP(const std::uint8_t, 0x140ce6c58));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce4dbe));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce4dc9));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce4de0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce4eb0));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_90 = 0x0ull;
        item.value_d8 = 0x249f000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6c20), GB_GP(const std::uint8_t, 0x140ce6c38));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce4ed6));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce4ee1));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce4ef8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce4eb0));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x100000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x753000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6a20), GB_GP(const std::uint8_t, 0x140ce6c18));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce4fdd));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce4fe8));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce4ff8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce4eb0));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x200000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x753000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6a00), GB_GP(const std::uint8_t, 0x140ce6a18));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce51a9));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce51b6));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce51d0));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce4eb0));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x300000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xffffff9200000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce69e0), GB_GP(const std::uint8_t, 0x140ce69f8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce53cf));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce53d8));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce53f8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce4eb0));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x400000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x271000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6980), GB_GP(const std::uint8_t, 0x140ce69e0));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce557d));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce558b));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce55a8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce4eb0));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x600000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xc35000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6960), GB_GP(const std::uint8_t, 0x140ce6978));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce5693));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce56a3));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce56b8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce4eb0));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_d8 = 0xfffffffb00000000ull;
        item.value_90 = 0x500000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6940), GB_GP(const std::uint8_t, 0x140ce6958));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce57e8));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce57f2));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce5800));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce4eb0));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x700000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xfffffff600000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6920), GB_GP(const std::uint8_t, 0x140ce6938));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce58bf));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce58c9));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce58e8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0238));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_90 = 0x0ull;
        item.value_d8 = 0x4e2000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce68a0), GB_GP(const std::uint8_t, 0x140ce6918));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce59d4));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce59e1));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce59f8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0238));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x100000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x249f000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6870), GB_GP(const std::uint8_t, 0x140ce6888));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce5b26));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce5b38));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce5b60));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0238));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x200000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x249f000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6850), GB_GP(const std::uint8_t, 0x140ce6868));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce5ceb));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce5cf6));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce5d10));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0238));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x300000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x0u;
        item.value_d8 = 0x30d4000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6820), GB_GP(const std::uint8_t, 0x140ce6850));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce5ea6));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce5eb0));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce5ec8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0238));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x400000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x271000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6760), GB_GP(const std::uint8_t, 0x140ce6808));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce603d));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce6049));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce6060));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0238));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x600000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x30d4000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6740), GB_GP(const std::uint8_t, 0x140ce6758));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce6184));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce6191));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce61a8));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140ce0238));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x700000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x61a800000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce66c0), GB_GP(const std::uint8_t, 0x140ce6738));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce6265));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce626e));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce6280));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cde4e0));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.flag_b0 = 0x1u;
        item.value_48 = 0x0ull;
        item.value_90 = 0x0ull;
        item.value_d8 = 0xffffffec00000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6690), GB_GP(const std::uint8_t, 0x140ce66a8));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce630e));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce6320));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce6348));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cde4e0));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x100000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x249f000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6670), GB_GP(const std::uint8_t, 0x140ce6688));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce641f));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce642d));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce6448));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cde4e0));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x200000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0xc35000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6650), GB_GP(const std::uint8_t, 0x140ce6668));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
    {
        StoreItemTemp item;
        sub_1409b93a0(&item);
        StoreItemTempGuard guard{&item};
        sub_140ad1160(&item.string_08, GB_GP(const char, 0x140ce64f3));
        sub_140ad1160(&item.string_28, GB_GP(const char, 0x140ce6509));
        sub_140ad1160(&item.string_50, GB_GP(const char, 0x140ce6528));
        sub_140ad1160(&item.string_70, GB_GP(const char, 0x140cde4e0));
        sub_140ad1160(&item.string_b8, GB_GP(const char, 0x140cddc8c));
        item.value_00 = 0xau;
        item.value_90 = 0x300000000ull;
        item.value_48 = 0x0ull;
        item.flag_b0 = 0x1u;
        item.value_d8 = 0x6ddd000000000ull;
        sub_1409bb330(&item.vector_98, GB_GP(const std::uint8_t, 0x140ce6630), GB_GP(const std::uint8_t, 0x140ce6648));
        sub_1409b94e0(items, &item);
    }  // ~guard: sub_14063ae30(&item)
}

} // namespace gt::store

GB_HOOK(0x1409bc300, gt::store::sub_1409bc300)
