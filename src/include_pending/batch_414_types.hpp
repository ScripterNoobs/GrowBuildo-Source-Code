// batch_414_types.hpp - helpers/layout notes for batch gt-0415 (index 414),
// 0x140693e20 .. 0x14069ee19.  Pending tree: include from src_pending only.
//
// The objects touched by this batch are reached through GB_FIELD with the
// offsets documented next to each access in gt-0415.cpp; no new shared struct
// owners are introduced here.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace gt::b414 {

using gt::enet::RawString;

static_assert(offsetof(RawString, p) == 0x0);
static_assert(offsetof(RawString, n) == 0x8);
static_assert(offsetof(RawString, buf) == 0x10);
static_assert(sizeof(RawString) == 0x20);

}  // namespace gt::b414
