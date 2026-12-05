// Batch gt-0413 (index 412): gt-app functions at 0x140689040 .. 0x140693642.
//
// Native store catalogue parser and the store session helpers around it:
//   0x140689040  parse the native store catalogue text ("add_button",
//                "set_description_text", "set_back_target", "storefront",
//                "store_tab", "store_product", "store_bulk") into a
//                StoreState (called by 0x14039d4f0)
//   0x14068c270  check that a store rectangle fits the normalized viewport
//                (throws std::invalid_argument)
//   0x14068c380  StoreLayout equality
//   0x14068c770  LayoutEntry move assignment
//   0x14068cb90  std::__pop_heap      <LayoutEntry*, less by s00>
//   0x14068ee40  std::__make_heap     <LayoutEntry*, less by s00>
//   0x140691160  build a StorePage view (button slice) from the session
//   0x1406919c0  session request predicate
//   0x140691a80  accept a store request into the session
//   0x140691cc0  std::vector<uint64_t>::reserve (no length check)
//   0x140691d70  std::vector<uint64_t>::operator=
//   0x140691ec0  copy the session layout snapshot out
//   0x1406926f0  std::__introsort_loop <LayoutEntry*, long long, less by s00>
//
// Translated from the ida-full Hex-Rays output, cross-checked with
// rebuild-asm/text/chunks/140689040.asm (operand widths, unsigned compares of
// the bulk limits, the memcpy/memmove calls of the trivial vector copies,
// the 0x140d06aa0 typeinfo slot of the throw in 0x14068c270).
//
// The original code is libstdc++ (GCC __cxx11 ABI) inlined into these
// functions: std::string, std::vector, std::map / std::set with
// std::less<std::string>.  The same templates are used here on the same
// layouts (batch_412_types.hpp), so allocation, string copy/assign/move,
// element moves, tree operations and the cleanup on exceptions follow the
// original; out-of-line libstdc++ members bind to the original instances.
// Calls to original out-of-line game helpers (split, string == literal,
// string ==, vector<uint64_t>::operator=, __shared_count::operator=) go
// through their sub_<va> entries.

// libstdc++ out-of-line helpers that are not mapped as runtime symbols: bind
// the inline container code to the original instances.  Must precede the
// first declarations in <bits/functexcept.h> / <bits/stl_tree.h>.
namespace std {
[[noreturn]] void __throw_length_error(const char*) __asm__("sub_140b99a30");
[[noreturn]] void __throw_out_of_range(const char*) __asm__("sub_140b99a80");
struct _Rb_tree_node_base;
_Rb_tree_node_base* _Rb_tree_increment(_Rb_tree_node_base*) noexcept __asm__("sub_140aec260");
_Rb_tree_node_base* _Rb_tree_decrement(_Rb_tree_node_base*) noexcept __asm__("sub_140aec1b0");
}  // namespace std

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <map>
#include <new>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_412_types.hpp"

using gt::b412::LayoutEntry;
using gt::b412::LayoutRect;
using gt::b412::RawVec;
using gt::b412::StoreButton;
using gt::b412::StoreLayout;
using gt::b412::StorePage;
using gt::b412::StoreProduct;
using gt::b412::StoreRequest;
using gt::b412::StoreSession;
using gt::b412::StoreState;
using gt::b412::StoreTab;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* ex);                                    // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                 // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                  // ~invalid_argument
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");   // memcpy (CRT import thunk)
void* sub_1409e1478(void* d, const void* s, std::uint64_t n) __asm__("memmove");  // memmove (CRT import thunk)

// game code
void sub_140682680(std::vector<std::string>* out, const std::string* s, char delim);  // split
bool sub_140076850(const std::string* s, const char* lit);       // string == C string
bool sub_140089620(const std::string* a, const std::string* b);  // string == string
void* sub_14008a950(void** dst_count, void* const* src_count);   // __shared_count::operator=

// this batch (called through the original entries)
void sub_14068cb90(LayoutEntry* first, LayoutEntry* last, LayoutEntry* result);
void sub_14068ee40(LayoutEntry* first, LayoutEntry* last);
void sub_140691d70(RawVec* dst, const RawVec* src);
void sub_1406926f0(LayoutEntry* first, LayoutEntry* last, std::int64_t depth_limit);
bool sub_1406919c0(StoreSession** self, StoreRequest* req);
}

namespace gt::store {

namespace {

// Decimal digits only, accumulated in 64 bits, rejected as soon as the value
// exceeds 0xffffffff (the caller has already checked that s is not empty).
inline bool ParseDecimalU32(const std::string& s, std::uint64_t& out) {
    const char* p = s.data();
    const char* e = p + s.size();
    std::uint64_t v = 0;
    do {
        if (static_cast<std::uint8_t>(*p - '0') > 9u) return false;
        v = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<signed char>(*p - '0'))) + 10 * v;
        if (v > 0xffffffffull) return false;
        ++p;
    } while (e != p);
    out = v;
    return true;
}

// strtoll(c_str, &end, 10): no digits -> 0; outside int32 -> failure.
inline bool ParseLongAsInt(const std::string& s, std::int32_t& out) {
    char* end = nullptr;
    long long v = std::strtoll(s.c_str(), &end, 10);
    if (s.c_str() == end) {
        out = 0;
        return true;
    }
    if ((static_cast<std::uint64_t>(v) + 0x80000000ull) >> 32 != 0) return false;
    out = static_cast<std::int32_t>(v);
    return true;
}

inline bool EntryLess(const LayoutEntry& a, const LayoutEntry& b) { return a.s00.compare(b.s00) < 0; }

// std::__adjust_heap followed by the inlined std::__push_heap.
inline void AdjustHeap(LayoutEntry* first, std::int64_t hole, std::int64_t len, LayoutEntry value) {
    const std::int64_t top = hole;
    std::int64_t child = hole;
    while (child < (len - 1) / 2) {
        child = 2 * (child + 1);
        if (EntryLess(first[child], first[child - 1])) child--;
        first[hole] = std::move(first[child]);
        hole = child;
    }
    if ((len & 1) == 0 && child == (len - 2) / 2) {
        child = 2 * (child + 1);
        first[hole] = std::move(first[child - 1]);
        hole = child - 1;
    }
    std::int64_t parent = (hole - 1) / 2;
    while (hole > top && EntryLess(first[parent], value)) {
        first[hole] = std::move(first[parent]);
        hole = parent;
        parent = (hole - 1) / 2;
    }
    first[hole] = std::move(value);
}

inline void IterSwap(LayoutEntry* a, LayoutEntry* b) {
    LayoutEntry tmp(std::move(*a));
    *a = std::move(*b);
    *b = std::move(tmp);
}

// std::vector<T>::operator= for a trivially copyable T kept as a RawVec
// (inlined libstdc++ shape: memcpy into new storage, memmove over the live
// prefix, a single element copied directly, memcpy of the tail).
template <class T>
inline void TrivialVecAssign(RawVec* dst, const RawVec* src) {
    if (src == dst) return;
    char* sb = src->begin;
    char* se = src->end;
    std::int64_t n = se - sb;
    char* db = dst->begin;
    char* new_end;
    if (static_cast<std::uint64_t>(dst->cap - db) < static_cast<std::uint64_t>(n)) {
        std::uint64_t old_cap = static_cast<std::uint64_t>(dst->cap - db);
        char* p = static_cast<char*>(sub_140af2030(static_cast<std::uint64_t>(n)));
        sub_1409e1470(p, sb, static_cast<std::uint64_t>(n));
        if (db != nullptr) sub_140af1ff0(db, old_cap);
        dst->begin = p;
        dst->cap = p + n;
        new_end = p + n;
    } else {
        std::int64_t cur = dst->end - db;
        if (static_cast<std::uint64_t>(cur) < static_cast<std::uint64_t>(n)) {
            if (cur <= static_cast<std::int64_t>(sizeof(T))) {
                if (cur == static_cast<std::int64_t>(sizeof(T)))
                    *reinterpret_cast<T*>(db) = *reinterpret_cast<const T*>(sb);
            } else {
                sub_1409e1478(db, sb, static_cast<std::uint64_t>(cur));
                db = dst->begin;
                se = src->end;
                sb = src->begin;
                cur = dst->end - db;
            }
            const char* tail = sb + cur;
            std::int64_t rest = se - tail;
            new_end = db + n;
            if (rest > 0) {
                sub_1409e1470(dst->end, tail, static_cast<std::uint64_t>(rest));
                new_end = dst->begin + n;
            }
        } else if (n <= static_cast<std::int64_t>(sizeof(T))) {
            new_end = db + n;
            if (n == static_cast<std::int64_t>(sizeof(T)))
                *reinterpret_cast<T*>(db) = *reinterpret_cast<const T*>(sb);
        } else {
            sub_1409e1478(db, sb, static_cast<std::uint64_t>(n));
            new_end = dst->begin + n;
        }
    }
    dst->end = new_end;
}

}  // namespace

// 0x140689040: parse the native store catalogue.  Returns 1 and moves the
// result into *out when the whole text is valid, 0 otherwise (*out is left
// untouched then).
std::uint8_t ParseNativeStoreCatalogue(const std::string* text, StoreState* out) {
    if (text->size() > 0xffff || text->find('\0', 0) != std::string::npos) return 0;

    StoreState st{};
    st.storefront = "SHOP";
    std::map<std::string, StoreProduct> products;  // +0x150 local
    std::set<std::string> tab_ids;                 // +0x120 local
    std::map<std::string, std::uint32_t> bulk;     // +0xf0 local

    {
        std::vector<std::string> lines;
        sub_140682680(&lines, text, '\n');
        for (std::string* lp = lines.data(), *lend = lines.data() + lines.size(); lp != lend; ++lp) {
            std::string line(*lp);
            if (line.size() != 0 && line.data()[line.size() - 1] == '\r') line.erase(line.size() - 1, 1);
            std::vector<std::string> cols;
            sub_140682680(&cols, &line, '|');
            std::string* c = cols.data();
            const std::uint64_t ncols = cols.size();
            if (c[0].size() == 0) continue;

            if (c[0].size() == 10 && std::memcmp(c[0].data(), "add_button", 10) == 0) {
                if (ncols <= 7 || st.buttons.size() > 511) return 0;
                StoreButton b{};
                b.d80 = 0;
                b.d84 = 0;
                b.d88 = 0;
                b.d8c = 0;
                b.d90 = 0x397faaffu;
                b.d94 = 1;
                b.db8 = 1;
                b.id = c[1];
                b.s20 = c[2];
                b.s40 = c[3];
                b.s60 = c[4];
                std::int32_t v;
                if (!ParseLongAsInt(c[5], v)) return 0;
                b.d80 = v;
                if (!ParseLongAsInt(c[6], v)) return 0;
                b.d84 = v;
                if (!ParseLongAsInt(c[7], v)) return 0;
                b.d88 = v;
                st.buttons.push_back(std::move(b));
                continue;
            }
            if (sub_140076850(&c[0], "set_description_text")) {
                if (ncols <= 1) return 0;
                st.description = c[1];
                st.has_description = 1;
                continue;
            }
            if (sub_140076850(&c[0], "set_back_target")) {
                if (ncols <= 1) return 0;
                st.back_target = c[1];
                continue;
            }
            if (sub_140076850(&c[0], "storefront")) {
                if (ncols == 3 && sub_140076850(&c[1], "1") && st.storefront_enabled == 0) {
                    std::uint64_t n = c[2].size();
                    if (n != 0 && n <= 0x40) {
                        st.storefront_enabled = 1;
                        st.storefront = c[2];
                        continue;
                    }
                }
                return 0;
            }
            if (sub_140076850(&c[0], "store_tab")) {
                StoreTab tab{};
                tab.d40 = 1;
                if (ncols != 4 || st.tabs.size() > 7) return 0;
                std::uint64_t idn = c[1].size();
                if (idn == 0) return 0;
                std::uint64_t tn = c[2].size();
                if (tn == 0 || idn > 0x30 || tn > 0x28) return 0;
                if (!tab_ids.insert(c[1]).second) return 0;
                if (c[3].size() == 0) return 0;
                std::uint64_t n;
                if (!ParseDecimalU32(c[3], n)) return 0;
                tab.d40 = static_cast<std::int32_t>(n);
                if (n - 1 > 6) return 0;
                tab.id = c[1];
                tab.title = c[2];
                st.tabs.push_back(std::move(tab));
                continue;
            }
            if (!sub_140076850(&c[0], "store_product")) {
                if (!sub_140076850(&c[0], "store_bulk")) continue;
                // store_bulk|<id>|<quantity 1..200>
                if (ncols != 3) return 0;
                std::uint64_t idn = c[1].size();
                if (idn == 0 || idn > 0x30) return 0;
                if (bulk.size() > 0x7f) return 0;
                if (c[2].size() == 0) return 0;
                std::uint64_t q;
                if (!ParseDecimalU32(c[2], q)) return 0;
                if (q - 1 > 0xc7) return 0;
                auto it = bulk.lower_bound(c[1]);
                if (it != bulk.end() && !(c[1].compare(it->first) < 0)) return 0;
                bulk.emplace_hint(it, c[1], static_cast<std::uint32_t>(q));
                continue;
            }
            // store_product|<id>|<a 1..32767>|<tab id>|<b>|<c 1..200>[|]
            StoreProduct prod{};
            const std::uint64_t n = ncols;
            if (n != 6 && (n != 7 || c[6].size() != 0)) return 0;
            if (products.size() > 0x7f) return 0;
            if (c[1].size() == 0) return 0;
            if (c[2].size() == 0) return 0;
            std::uint64_t a;
            if (!ParseDecimalU32(c[2], a)) return 0;
            prod.a = static_cast<std::uint32_t>(a);
            if (a - 1 > 0x7ffe || c[4].size() == 0) return 0;
            std::uint64_t bv;
            if (!ParseDecimalU32(c[4], bv)) return 0;
            prod.b = static_cast<std::uint32_t>(bv);
            if (c[5].size() == 0) return 0;
            std::uint64_t cv;
            if (!ParseDecimalU32(c[5], cv)) return 0;
            prod.c = static_cast<std::uint32_t>(cv);
            if (static_cast<std::uint32_t>(cv - 1) > 0xc7u) return 0;
            auto it = products.lower_bound(c[1]);
            if (it != products.end() && !(c[1].compare(it->first) < 0)) return 0;
            products.emplace_hint(it, c[1], prod);
            products.at(c[1]).s = c[3];
        }
    }

    if (st.storefront_enabled != 0) {
        if (st.tabs.size() == 0) return 0;
        if (st.buttons.size() > 0x80 || st.buttons.size() != products.size()) return 0;
        std::set<std::string> seen;
        for (StoreButton* b = st.buttons.data(), *be = st.buttons.data() + st.buttons.size(); b != be; ++b) {
            auto pit = products.find(b->id);
            if (pit == products.end()) return 0;
            if (!seen.insert(b->id).second) return 0;
            if (tab_ids.find(pit->second.s) == tab_ids.end()) return 0;
            if (b->d88 <= 0) return 0;
            if (sub_140076850(&b->id, "Buy") || sub_140076850(&b->id, "Back") ||
                sub_140076850(&b->id, "tapjoy") || sub_140076850(&b->id, "video_tapjoy") ||
                b->id.find("_menu", 0, 5) != std::string::npos)
                return 0;
            b->d8c = static_cast<std::int32_t>(pit->second.a);
            b->d90 = pit->second.b;
            b->d94 = static_cast<std::int32_t>(pit->second.c);
            b->s98 = pit->second.s;
            auto bit = bulk.find(b->id);
            if (bit != bulk.end()) {
                std::uint32_t q = bit->second;
                if (0xc8u / static_cast<std::uint32_t>(b->d94) < q) return 0;
                if (static_cast<std::uint32_t>(0x7fffffff / b->d88) < q) return 0;
                b->db8 = static_cast<std::int32_t>(q);
                bulk.erase(bit);
            }
        }
        st.back_target.clear();
    } else if (products.size() != 0 || st.tabs.size() != 0) {
        return 0;
    }
    if (bulk.size() != 0) return 0;

    out->buttons = std::move(st.buttons);
    out->description = std::move(st.description);
    out->back_target = std::move(st.back_target);
    out->storefront = std::move(st.storefront);
    out->has_description = st.has_description;
    out->storefront_enabled = st.storefront_enabled;
    out->tabs = std::move(st.tabs);
    return 1;
}

// 0x14068c270: throws std::invalid_argument unless the rectangle
// (x, y, w, h) is finite, w/h >= 1/65536, and fits into [0, 1].
void CheckNormalizedStoreRect(const double* r) {
    const double kMax = 1.7976931348623157e308;
    const double kMin = 0.0000152587890625;
    double x = r[0], y = r[1], w = r[2], h = r[3];
    if (!(std::fabs(x) <= kMax) || !(std::fabs(y) <= kMax) || !(std::fabs(w) <= kMax) ||
        !(std::fabs(h) <= kMax) || x < 0.0 || y < 0.0 || w < kMin || h < kMin || w > 1.0 || h > 1.0 ||
        x > 1.0 - w || y > 1.0 - h) {
        void* ex = sub_140af2120(16);
        struct ExFreeGuard {
            void* p;
            ~ExFreeGuard() {
                if (p != nullptr) sub_140af2410(p);
            }
        } g{ex};
        sub_140ac6080(ex, "store rectangle must fit normalized viewport");
        g.p = nullptr;
        sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
    }
}

// 0x14068c380: StoreLayout equality.
std::uint8_t StoreLayoutEquals(const StoreLayout* a, const StoreLayout* b) {
    std::uint8_t r = a->kind;
    if (r != b->kind) return 0;
    if (r != 0) {
        if (a->q08 != b->q08 || a->qd8 != b->qd8 || a->qe0 != b->qe0) return 0;
        std::int64_t n = a->vf8.end - a->vf8.begin;
        if (n != b->vf8.end - b->vf8.begin) return 0;
        if (n != 0 && std::memcmp(a->vf8.begin, b->vf8.begin, static_cast<std::size_t>(n)) != 0) return 0;
        if (a->d140 != b->d140 || a->d144 != b->d144) return 0;
        const LayoutEntry* p = a->entries.data();
        const LayoutEntry* pe = p + a->entries.size();
        const LayoutEntry* q = b->entries.data();
        if ((pe - p) != static_cast<std::int64_t>(b->entries.size())) return 0;
        while (p != pe) {
            r = sub_140089620(&p->s00, &q->s00);
            if (r == 0) return r;
            r = sub_140089620(&p->s20, &q->s20);
            if (r == 0) return r;
            if (p->q40 != q->q40) return 0;
            r = sub_140089620(&p->s58, &q->s58);
            if (r == 0) return r;
            r = sub_140089620(&p->s78, &q->s78);
            if (r == 0) return r;
            ++q;
            ++p;
        }
        return r;
    }
    if (a->q08 != b->q08) return r;
    for (int i = 0; i < 16; ++i)
        if (!(a->d18[i] == b->d18[i])) return r;
    std::int64_t na = a->rects.end - a->rects.begin;
    std::int64_t nb = b->rects.end - b->rects.begin;
    if (nb != na) return r;
    const LayoutRect* p = reinterpret_cast<const LayoutRect*>(a->rects.begin);
    const LayoutRect* q = reinterpret_cast<const LayoutRect*>(b->rects.begin);
    std::uint64_t cnt = static_cast<std::uint64_t>(nb / static_cast<std::int64_t>(sizeof(LayoutRect)));
    for (std::uint64_t i = 0; i != cnt; ++i) {
        if (p->q20 != q->q20 || !(p->v[0] == q->v[0]) || !(p->v[1] == q->v[1]) || !(p->v[2] == q->v[2]) ||
            !(p->v[3] == q->v[3]))
            return r;
        ++p;
        ++q;
    }
    return 1;
}

// 0x14068c770: LayoutEntry move assignment (four std::string moves, plain
// copies of the scalar fields).
void LayoutEntryMoveAssign(LayoutEntry* self, LayoutEntry* other) { *self = std::move(*other); }

// 0x14068cb90: std::__pop_heap(first, last, result).
void LayoutEntryPopHeap(LayoutEntry* first, LayoutEntry* last, LayoutEntry* result) {
    LayoutEntry value(std::move(*result));
    *result = std::move(*first);
    AdjustHeap(first, 0, last - first, std::move(value));
}

// 0x14068ee40: std::__make_heap(first, last).
void LayoutEntryMakeHeap(LayoutEntry* first, LayoutEntry* last) {
    const std::int64_t len = last - first;
    if (len < 2) return;
    std::int64_t parent = (len - 2) / 2;
    while (true) {
        LayoutEntry value(std::move(first[parent]));
        AdjustHeap(first, parent, len, std::move(value));
        if (parent == 0) return;
        parent--;
    }
}

// 0x140691160: build the page view of `count` buttons starting at `offset`.
StorePage* BuildStorePage(StorePage* page, StoreSession** self, std::uint64_t offset, std::uint64_t count) {
    StoreSession* s = *self;
    new (page) StorePage{};
    struct PageGuard {
        StorePage* p;
        ~PageGuard() {
            if (p != nullptr) p->~StorePage();
        }
    } g{page};
    std::uint8_t active = s->active;
    page->q08 = s->qe0;
    page->offset = offset;
    page->active = active;
    page->q28 = s->q108;
    if (active == 0) {
        g.p = nullptr;
        return page;
    }
    page->count = s->state.buttons.size();
    page->description = s->state.description;
    page->s50 = s->sb8;
    page->storefront_enabled = s->state.storefront_enabled;
    page->storefront = s->state.storefront;
    page->tabs = s->state.tabs;
    StoreButton* items = s->state.buttons.data();
    std::uint64_t n = s->state.buttons.size();
    for (std::uint64_t i = 0; i < n; ++i) {
        if (items[i].id == s->s98) {
            page->selected = i + 1;
            break;
        }
    }
    std::uint64_t total = page->count;
    if (offset < total) {
        std::uint64_t end = offset + count;
        if (end > total) end = total;
        page->buttons.assign(items + offset, items + end);
    }
    g.p = nullptr;
    return page;
}

// 0x1406919c0: does the session accept this request?
bool StoreSessionAcceptsRequest(StoreSession** self, StoreRequest* req) {
    StoreSession* s = *self;
    if (s->active == 0) return false;
    if (s->d9 != 0) return false;
    if (s->da == 0) return false;
    if (s->qf0 == 0 || s->qf0 != req->q08 || req->q10 != s->qe0) return false;
    if (req->kind == 1) {
        if (req->q18 == 0 && req->s20.size() != 0) return sub_140089620(&req->s20, &s->s98);
    } else if (req->kind == 2) {
        return req->q18 == 0;
    } else if (req->kind == 0) {
        std::uint64_t n = req->q18;
        if (n != 0) return s->state.buttons.size() >= n;
    }
    return false;
}

// 0x140691a80: record a request in the session when it matches the
// session key/identity and the predicate accepts it.
bool StoreSessionSubmitRequest(StoreSession** self, const std::string* key, std::uint64_t q08, std::uint64_t q10,
                               std::int32_t kind, std::uint64_t q18) {
    StoreSession* s = *self;
    if (!(q08 == s->qf0 && s->qf0 != 0)) return false;
    std::uint64_t n = s->s110.size();
    if (n != key->size()) return false;
    if (n != 0 && std::memcmp(s->s110.data(), key->data(), n) != 0) return false;
    if (s->db != 0) return false;
    StoreRequest req;
    req.kind = kind;
    req.q08 = q08;
    req.q10 = q10;
    req.q18 = q18;
    if (kind == 1) req.s20 = s->s98;
    if (!sub_1406919c0(self, &req)) return false;
    s->req_kind = req.kind;
    s->req_q08 = req.q08;
    s->req_q10 = req.q10;
    s->req_q18 = req.q18;
    s->req_s20 = req.s20;
    s->db = 1;
    return true;
}

// 0x140691cc0: std::vector<uint64_t>::reserve(n) (no max_size check).
void VecU64Reserve(RawVec* v, std::uint64_t n) {
    char* old = v->begin;
    std::uint64_t cap_bytes = static_cast<std::uint64_t>(v->cap - old);
    if (static_cast<std::uint64_t>(static_cast<std::int64_t>(cap_bytes) >> 3) >= n) return;
    std::uint64_t bytes = 8 * n;
    char* p = static_cast<char*>(sub_140af2030(bytes));
    std::int64_t size = v->end - old;
    if (size != 0) p = static_cast<char*>(sub_1409e1470(p, old, static_cast<std::uint64_t>(size)));
    if (old != nullptr) sub_140af1ff0(old, cap_bytes);
    v->begin = p;
    v->end = p + size;
    v->cap = p + bytes;
}

// 0x140691d70: std::vector<uint64_t>::operator=.
void VecU64Assign(RawVec* dst, const RawVec* src) { TrivialVecAssign<std::uint64_t>(dst, src); }

// 0x140691ec0: copy the session layout snapshot when it is valid and
// current.  Returns the "layout valid" byte (0 when nothing was copied).
std::uint8_t CopyStoreLayout(StoreSession** self, StoreLayout* out) {
    StoreSession* s = *self;
    if (s->qf0 == 0) return 0;
    std::uint8_t r = s->active;
    if (r == 0) return r;
    r = s->dc;
    if (r == 0) return r;
    const StoreLayout* L = &s->layout;
    if (L->q08 != s->qe0) return 0;
    out->q00 = L->q00;
    out->q08 = L->q08;
    out->q10 = L->q10;
    for (int i = 0; i < 16; ++i) out->d18[i] = L->d18[i];
    TrivialVecAssign<LayoutRect>(&out->rects, &L->rects);
    out->kind = L->kind;
    out->sb8 = L->sb8;
    out->qd8 = L->qd8;
    out->qe0 = L->qe0;
    out->qe8 = L->qe8;
    out->qf0 = L->qf0;
    sub_140691d70(&out->vf8, &L->vf8);
    sub_140691d70(&out->v110, &L->v110);
    out->entries = L->entries;
    out->d140 = L->d140;
    out->d144 = L->d144;
    out->sp_ptr = L->sp_ptr;
    sub_14008a950(&out->sp_cb, &L->sp_cb);
    return r;
}

// 0x1406926f0: std::__introsort_loop (threshold 16 elements).
void LayoutEntryIntrosortLoop(LayoutEntry* first, LayoutEntry* last, std::int64_t depth_limit) {
    while (last - first > 16) {
        if (depth_limit == 0) {
            sub_14068ee40(first, last);
            while (last - first > 1) {
                --last;
                sub_14068cb90(first, last, last);
            }
            return;
        }
        --depth_limit;
        // __unguarded_partition_pivot: median of (first+1, mid, last-1) to *first
        LayoutEntry* a = first + 1;
        LayoutEntry* mid = first + (last - first) / 2;
        LayoutEntry* c = last - 1;
        if (EntryLess(*a, *mid)) {
            if (EntryLess(*mid, *c))
                IterSwap(first, mid);
            else if (EntryLess(*a, *c))
                IterSwap(first, c);
            else
                IterSwap(first, a);
        } else if (EntryLess(*a, *c)) {
            IterSwap(first, a);
        } else if (EntryLess(*mid, *c)) {
            IterSwap(first, c);
        } else {
            IterSwap(first, mid);
        }
        LayoutEntry* lo = first + 1;
        LayoutEntry* hi = last;
        while (true) {
            while (EntryLess(*lo, *first)) ++lo;
            --hi;
            while (EntryLess(*first, *hi)) --hi;
            if (!(lo < hi)) break;
            IterSwap(lo, hi);
            ++lo;
        }
        sub_1406926f0(lo, last, depth_limit);
        last = lo;
    }
}

}  // namespace gt::store

GB_HOOK(0x140689040, gt::store::ParseNativeStoreCatalogue)
GB_HOOK(0x14068c270, gt::store::CheckNormalizedStoreRect)
GB_HOOK(0x14068c380, gt::store::StoreLayoutEquals)
GB_HOOK(0x14068c770, gt::store::LayoutEntryMoveAssign)
GB_HOOK(0x14068cb90, gt::store::LayoutEntryPopHeap)
GB_HOOK(0x14068ee40, gt::store::LayoutEntryMakeHeap)
GB_HOOK(0x140691160, gt::store::BuildStorePage)
GB_HOOK(0x1406919c0, gt::store::StoreSessionAcceptsRequest)
GB_HOOK(0x140691a80, gt::store::StoreSessionSubmitRequest)
GB_HOOK(0x140691cc0, gt::store::VecU64Reserve)
GB_HOOK(0x140691d70, gt::store::VecU64Assign)
GB_HOOK(0x140691ec0, gt::store::CopyStoreLayout)
GB_HOOK(0x1406926f0, gt::store::LayoutEntryIntrosortLoop)
