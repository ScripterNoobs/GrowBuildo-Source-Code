// batch_342_types.hpp - layouts used by src_pending/gt/ui/gt-0343.cpp
// (batch index 342, gt-0343, 0x140558640 .. 0x140562540): radar HUD /
// "boss barrier" test-harness helpers (LUA_BOSS_BARRIER / LUA_BOSS_GATE log
// lines, "RADAR ACTIVE | " clock label, custom.my_feature HUD entries).
//
// Only layouts observed in this batch.  The process-wide boss-barrier state
// (reached through the pointer stored at 0x140d04a90, i.e. 0x140dee3c0) is
// accessed with explicit offsets in the .cpp (see its header comment).
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::ui::b342 {

// std::__cxx11::basic_string<char> (GCC layout).
struct RawStr {
    char* p;             // +0x00
    std::uint64_t len;   // +0x08
    union {
        std::uint64_t cap;
        char buf[16];
    };                   // +0x10
};
static_assert(offsetof(RawStr, len) == 0x08);
static_assert(offsetof(RawStr, cap) == 0x10);
static_assert(offsetof(RawStr, buf) == 0x10);
static_assert(sizeof(RawStr) == 0x20);

// std::vector<T> (begin / end / end_of_storage).
struct RawVec {
    std::uint8_t* begin;
    std::uint8_t* end;
    std::uint8_t* cap;
};
static_assert(sizeof(RawVec) == 0x18);

// std::shared_ptr / std::weak_ptr (ptr, _Sp_counted_base*: vtable +0,
// use count +8, weak count +0xc).
struct StdPtrPair {
    void* px;
    std::uint8_t* ctrl;
};
static_assert(sizeof(StdPtrPair) == 0x10);

// HUD layout entry, 0x108 bytes (vector stride from 0x140671d10; also the
// first 0x108 bytes of RadarHudConfig).
struct RadarLayoutEntry {
    std::uint64_t value_00;   // +0x00
    std::uint64_t value_08;   // +0x08
    std::uint64_t value_10;   // +0x10  must be non-zero for the radar entry
    std::uint64_t value_18;   // +0x18
    std::uint64_t value_20;   // +0x20
    RawStr feature_28;        // +0x28  "custom.my_feature"
    std::int32_t kind_48;     // +0x48  == 1
    std::uint8_t unknown_4c[4];
    std::uint64_t value_50;   // +0x50
    std::int32_t value_58;    // +0x58  == 0
    std::uint8_t unknown_5c[4];
    RawStr name_60;           // +0x60
    std::int32_t value_80;    // +0x80
    std::uint8_t unknown_84[4];
    RawStr id_88;             // +0x88  "radar.menu"
    RawStr anchor_a8;         // +0xa8  "friends"
    RawStr order_c8;          // +0xc8  "after"
    std::int32_t value_e8;    // +0xe8  == 0x14
    std::uint8_t unknown_ec[4];
    std::uint64_t value_f0;   // +0xf0  double bits (default 0x3ff0590b21642c86)
    std::int32_t value_f8;    // +0xf8  default -1
    std::uint8_t flag_fc;     // +0xfc  default 1
    std::uint8_t flag_fd;     // +0xfd  default 1
    std::uint8_t unknown_fe[2];
    std::uint8_t flag_100;    // +0x100 default 0
    std::uint8_t unknown_101[7];
};
static_assert(offsetof(RadarLayoutEntry, feature_28) == 0x28);
static_assert(offsetof(RadarLayoutEntry, kind_48) == 0x48);
static_assert(offsetof(RadarLayoutEntry, value_50) == 0x50);
static_assert(offsetof(RadarLayoutEntry, value_58) == 0x58);
static_assert(offsetof(RadarLayoutEntry, name_60) == 0x60);
static_assert(offsetof(RadarLayoutEntry, value_80) == 0x80);
static_assert(offsetof(RadarLayoutEntry, id_88) == 0x88);
static_assert(offsetof(RadarLayoutEntry, anchor_a8) == 0xa8);
static_assert(offsetof(RadarLayoutEntry, order_c8) == 0xc8);
static_assert(offsetof(RadarLayoutEntry, value_e8) == 0xe8);
static_assert(offsetof(RadarLayoutEntry, value_f0) == 0xf0);
static_assert(offsetof(RadarLayoutEntry, value_f8) == 0xf8);
static_assert(offsetof(RadarLayoutEntry, flag_fc) == 0xfc);
static_assert(offsetof(RadarLayoutEntry, flag_fd) == 0xfd);
static_assert(offsetof(RadarLayoutEntry, flag_100) == 0x100);
static_assert(sizeof(RadarLayoutEntry) == 0x108);

// HUD overlay entry, 0x198 bytes (vector stride from 0x140678810; also
// RadarHudConfig +0x108).
struct RadarClockEntry {
    std::uint64_t value_00;   // +0x00
    std::uint64_t value_08;   // +0x08
    std::uint64_t value_10;   // +0x10
    RawStr feature_18;        // +0x18  "custom.my_feature"
    RawStr kind_38;           // +0x38  "label"
    RawStr str_58;            // +0x58
    RawStr text_78;           // +0x78  starts with "RADAR ACTIVE | "
    RawStr str_98;            // +0x98
    RawStr str_b8;            // +0xb8
    RawStr str_d8;            // +0xd8
    std::uint8_t raw_f8[0x30];  // +0xf8  copied as three 16-byte blocks
    std::uint64_t value_128;  // +0x128 (double bits)
    std::uint64_t value_130;  // +0x130
    std::uint64_t value_138;  // +0x138
    std::uint64_t value_140;  // +0x140
    std::uint64_t value_148;  // +0x148
    std::int32_t value_150;   // +0x150
    std::int32_t value_154;   // +0x154
    std::int32_t value_158;   // +0x158
    std::uint8_t flag_15c;    // +0x15c
    std::uint8_t flag_15d;    // +0x15d
    std::uint8_t flag_15e;    // +0x15e
    std::uint8_t flag_15f;    // +0x15f
    RawStr str_160;           // +0x160
    std::uint64_t value_180;  // +0x180
    std::uint64_t ptr_188;    // +0x188 shared_ptr element
    std::uint8_t* ctrl_190;   // +0x190 shared_ptr control block
};
static_assert(offsetof(RadarClockEntry, feature_18) == 0x18);
static_assert(offsetof(RadarClockEntry, kind_38) == 0x38);
static_assert(offsetof(RadarClockEntry, str_58) == 0x58);
static_assert(offsetof(RadarClockEntry, text_78) == 0x78);
static_assert(offsetof(RadarClockEntry, str_98) == 0x98);
static_assert(offsetof(RadarClockEntry, str_b8) == 0xb8);
static_assert(offsetof(RadarClockEntry, str_d8) == 0xd8);
static_assert(offsetof(RadarClockEntry, raw_f8) == 0xf8);
static_assert(offsetof(RadarClockEntry, value_128) == 0x128);
static_assert(offsetof(RadarClockEntry, value_148) == 0x148);
static_assert(offsetof(RadarClockEntry, value_150) == 0x150);
static_assert(offsetof(RadarClockEntry, value_158) == 0x158);
static_assert(offsetof(RadarClockEntry, flag_15c) == 0x15c);
static_assert(offsetof(RadarClockEntry, flag_15f) == 0x15f);
static_assert(offsetof(RadarClockEntry, str_160) == 0x160);
static_assert(offsetof(RadarClockEntry, value_180) == 0x180);
static_assert(offsetof(RadarClockEntry, ptr_188) == 0x188);
static_assert(offsetof(RadarClockEntry, ctrl_190) == 0x190);
static_assert(sizeof(RadarClockEntry) == 0x198);

// Object built by 0x14055c400 and destroyed by 0x14055c1d0.
struct RadarHudConfig {
    RadarLayoutEntry layout;   // +0x000
    RadarClockEntry clock;     // +0x108
    std::uint8_t has_clock;    // +0x2a0
    std::uint8_t unknown_2a1[7];
};
static_assert(offsetof(RadarHudConfig, clock) == 0x108);
static_assert(offsetof(RadarHudConfig, has_clock) == 0x2a0);

// boost::function<...> as laid out on the stack: tagged vtable pointer
// (bit 0 = trivially copyable functor) + 3-word function_buffer.
struct BoostFunction {
    std::uint64_t vtable;
    std::uint64_t functor[3];
};
static_assert(sizeof(BoostFunction) == 0x20);

// boost::signals2 slot temporary (0x80..0xb8 in 0x140562540's frame):
// three zero-initialised words, then the slot's boost::function at +0x18.
struct SlotTemp {
    std::uint64_t value_00;
    std::uint64_t value_08;
    std::uint64_t value_10;
    BoostFunction fn_18;
    std::uint64_t unknown_38;
};
static_assert(offsetof(SlotTemp, fn_18) == 0x18);

// boost::signals2::detail::garbage_collecting_lock<connection_body_base>:
// auto_buffer<shared_ptr<void>, store_n_objects<10>> + unique_lock<mutex>.
struct GcLock {
    std::uint8_t storage[0xa0];   // 10 x boost::shared_ptr<void> (px, pn)
    std::uint64_t capacity;       // +0xa0
    std::uint8_t* buffer;         // +0xa8
    std::uint64_t size;           // +0xb0
    std::uint8_t* mutex;          // +0xb8 (the connection body; lock = vtable +0x18, unlock = +0x20)
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, buffer) == 0xa8);
static_assert(offsetof(GcLock, size) == 0xb0);
static_assert(offsetof(GcLock, mutex) == 0xb8);
static_assert(sizeof(GcLock) == 0xc0);

}  // namespace gt::ui::b342
