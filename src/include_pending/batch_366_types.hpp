// Types for batch gt-0367 (index 366). Pending; owner: this batch.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_options.hpp>  // gt::RawVector<T> (begin, end, end_of_storage)

namespace gt::world {

// Trivially copyable 0x90-byte element of a std::vector copied by
// sub_1405d9680 (the single-element case is an inlined 9 x 16-byte copy).
struct Pod90 {
    std::uint8_t bytes[0x90];
};
static_assert(sizeof(Pod90) == 0x90);  // proven: inlined single-element copy size

}  // namespace gt::world
