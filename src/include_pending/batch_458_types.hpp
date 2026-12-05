// batch_458_types.hpp - layouts observed by batch gt-0459 (index 458).
// Pending header; the importer merges it into include/gt/.
// No shared struct was introduced: every object of this batch is reached
// through GB_FIELD with the observed offset (see the comments in
// src_pending/gt/world/gt-0459.cpp).
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world::b458 {

// libstdc++ std::vector<T> header (begin / end / end_of_storage).
struct VectorHeader {
    unsigned char* begin;  // +0x00
    unsigned char* end;    // +0x08
    unsigned char* cap;    // +0x10
};
static_assert(offsetof(VectorHeader, begin) == 0x00);
static_assert(offsetof(VectorHeader, end) == 0x08);
static_assert(offsetof(VectorHeader, cap) == 0x10);
static_assert(sizeof(VectorHeader) == 0x18);

}  // namespace gt::world::b458
