// batch_523_types.hpp - layouts used by gt-0524 (custom store layout helpers,
// 0x1408eb090..0x1408f3a2a).  Pending header: the importer merges it.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::store {

// 0x120-byte layout record filled by 0x1408ed0d0 (memset to 0 first, then
// every field below written).  Callers keep it on the stack and read single
// fields (0x1408ed6c0: +0x60..+0x7f, 0x1408f2a30: +0x08/+0x18/+0x30/+0x78/
// +0x118, 0x1408f3970: +0x00/+0x78/+0xe0..+0xf0/+0x118).
struct CustomStoreLayout {
    double value_00;  // ui scale: min(height/908, width/1680)
    double value_08;
    double value_10;
    double value_18;
    double value_20;
    double value_28;
    std::uint32_t count_30;  // copy of owner +0x1a0
    std::uint32_t pad_34;
    std::uint64_t index_38;
    double value_40;
    double value_48;
    double value_50;
    double value_58;
    double value_60;
    double value_68;
    double value_70;
    double value_78;
    double value_80;
    double value_88;
    double value_90;
    double value_98;
    double value_a0;
    double value_a8;
    double value_b0;
    double value_b8;
    double value_c0;
    double value_c8;
    double value_d0;
    double value_d8;
    double value_e0;
    double value_e8;
    double value_f0;
    double value_f8;
    double value_100;
    double value_108;
    double value_110;
    double value_118;
};
static_assert(sizeof(CustomStoreLayout) == 0x120, "memset size 0x120");
static_assert(offsetof(CustomStoreLayout, count_30) == 0x30);
static_assert(offsetof(CustomStoreLayout, index_38) == 0x38);
static_assert(offsetof(CustomStoreLayout, value_40) == 0x40);
static_assert(offsetof(CustomStoreLayout, value_78) == 0x78);
static_assert(offsetof(CustomStoreLayout, value_e0) == 0xe0);
static_assert(offsetof(CustomStoreLayout, value_100) == 0x100);
static_assert(offsetof(CustomStoreLayout, value_118) == 0x118);

// Two packed double pairs returned through a hidden result pointer
// (0x1408ed6c0, 0x1408f3970).
struct CustomStoreRect32 {
    double value_00;
    double value_08;
    double value_10;
    double value_18;
};
static_assert(sizeof(CustomStoreRect32) == 0x20);

// Raw std::vector<T> (begin / end / end-of-storage) as the original
// manipulates it.
struct CustomStoreRawVecU64 {
    std::uint64_t* begin;
    std::uint64_t* end;
    std::uint64_t* cap;
};
static_assert(sizeof(CustomStoreRawVecU64) == 0x18);

// Raw std::__cxx11::string.
struct CustomStoreRawString {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t capacity;
    };
};
static_assert(offsetof(CustomStoreRawString, buf) == 0x10);
static_assert(sizeof(CustomStoreRawString) == 0x20);

}  // namespace gt::store
