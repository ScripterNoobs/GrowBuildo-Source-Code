// Batch gt-0523 (index 522): gt-app functions 0x1408e9080..0x1408ea34f,
// translated from the original disassembly (out/cache/text.dis,
// rebuild-asm/text/chunks/1408dea00.asm) with ida-full Hex-Rays as a guide.
//
//   0x1408e9080  cell rectangle of grid slot `slot` (column/row from
//                slot % columns, slot / columns), shrunk around its centre by
//                a per-entry scale (0.985 when the owner marks the entry as
//                the selected one, else 1.0 + 0.012 * values[index]).
//                Returns a 32-byte {x, y, w, h} by hidden pointer.
//   0x1408e91e0  std::swap<NamedKey> ({std::string name; uint64_t key;})
//   0x1408e9420  std::__insertion_sort<NamedKey*> with comparator
//                (a.key != b.key ? a.key > b.key : a.name.compare(b.name) > 0)
//   0x1408e9b70  std::__adjust_heap<NamedKey*, long long, NamedKey> with the
//                same comparator (value passed by invisible reference, caller
//                destroys it; the even-length step uses the out-of-line
//                basic_string move assignment 0x140ad3540).
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <utility>
#include <algorithm>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_522_types.hpp"

extern "C" std::string* sub_140ad3540(std::string* self, std::string* other);  // basic_string::operator=(basic_string&&)

namespace gt::adventure {

using b522::GridOwner;
using b522::GridConfig;
using b522::RectD;
using b522::NamedKey;

namespace {
struct NamedKeyGreater {
    bool operator()(const NamedKey& a, const NamedKey& b) const {
        if (a.key != b.key)
            return a.key > b.key;
        return a.name.compare(b.name) > 0;
    }
};
}  // namespace

// 0x1408e9080
RectD* GridSlotRect(RectD* out, const GridOwner* owner, std::uint64_t slot,
                    std::uint64_t index, const GridConfig* cfg) {
    double value = 0.0;
    const double* vb = owner->values_begin;
    std::uint64_t count = static_cast<std::uint64_t>(
        (reinterpret_cast<const char*>(owner->values_end) - reinterpret_cast<const char*>(vb)) >> 3);
    if (index < count)
        value = vb[index];

    bool selected = owner->flag_1aa != 0;
    if (selected) {
        if (owner->flag_1ab != 0)
            selected = false;
        else if (owner->mode_1b0 == 1)
            selected = owner->index_1b8 == index;
        else
            selected = false;
    }

    std::uint64_t columns = cfg->columns_30;
    std::uint64_t row = slot / columns;
    std::uint64_t col = slot % columns;
    double spacing = cfg->spacing_08;
    double w = cfg->cell_w_10;
    double h = cfg->cell_h_18;
    double x = (w + spacing) * static_cast<double>(static_cast<std::int64_t>(col));
    double y = static_cast<double>(row) * (h + spacing);
    x = x + cfg->origin_x_60;
    y = y + cfg->origin_y_20;

    double s;
    if (selected)
        s = 0.985;
    else
        s = value * 0.012 + 1.0;

    double sw = s * w;
    double sh = s * h;
    out->w = sw;
    out->h = sh;
    out->x = (w - sw) * 0.5 + x;
    out->y = (h - sh) * 0.5 + y;
    return out;
}

// 0x1408e91e0
void SwapNamedKey(NamedKey* a, NamedKey* b) {
    std::swap(*a, *b);
}

// 0x1408e9420
void InsertionSortNamedKey(NamedKey* first, NamedKey* last) {
    std::__insertion_sort(first, last, NamedKeyGreater{});
}

// 0x1408e9b70
void AdjustHeapNamedKey(NamedKey* first, long long holeIndex, long long len, NamedKey value) {
    NamedKeyGreater comp;
    const long long topIndex = holeIndex;
    long long secondChild = holeIndex;
    while (secondChild < (len - 1) / 2) {
        secondChild = 2 * (secondChild + 1);
        if (comp(first[secondChild], first[secondChild - 1]))
            secondChild--;
        first[holeIndex] = std::move(first[secondChild]);
        holeIndex = secondChild;
    }
    if ((len & 1) == 0 && secondChild == (len - 2) / 2) {
        secondChild = 2 * (secondChild + 1);
        sub_140ad3540(&first[holeIndex].name, &first[secondChild - 1].name);
        first[holeIndex].key = first[secondChild - 1].key;
        holeIndex = secondChild - 1;
    }
    // std::__push_heap(first, holeIndex, topIndex, std::move(value), comp)
    NamedKey v = std::move(value);
    long long parent = (holeIndex - 1) / 2;
    while (holeIndex > topIndex && comp(first[parent], v)) {
        first[holeIndex] = std::move(first[parent]);
        holeIndex = parent;
        parent = (holeIndex - 1) / 2;
    }
    first[holeIndex] = std::move(v);
}

}  // namespace gt::adventure

GB_HOOK(0x1408e9080, gt::adventure::GridSlotRect)
GB_HOOK(0x1408e91e0, gt::adventure::SwapNamedKey)
GB_HOOK(0x1408e9420, gt::adventure::InsertionSortNamedKey)
GB_HOOK(0x1408e9b70, gt::adventure::AdjustHeapNamedKey)
