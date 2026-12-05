// batch_412_types.hpp - layouts observed by batch gt-0413 (index 412),
// 0x140689040 .. 0x140693642 (native store catalogue parser, store session
// view helpers, store layout snapshot copy/compare, std::sort helpers for the
// 0x98-byte layout entries).  Pending tree: include from src_pending only.
//
// The layouts use the GCC 16 __cxx11 std::string (0x20 bytes) and std::vector
// (0x18 bytes) directly: the original code manipulates them through the same
// libstdc++ templates, and the out-of-line string members bind to the
// original instances (work/runtime_symbols.tsv).  Objects of these types are
// created by original code; this batch only constructs its own locals.
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace gt::b412 {

// Vector of trivially copyable elements kept as raw pointers (the original
// copies these with memcpy/memmove, see TrivialVecAssign in gt-0413.cpp).
struct RawVec {
    char* begin;  // +0x00
    char* end;    // +0x08
    char* cap;    // +0x10
};
static_assert(sizeof(RawVec) == 0x18);

// 0x98-byte layout entry (element of StoreLayout::entries, sorted by s00 by
// 0x1406926f0; move assignment 0x14068c770).
struct LayoutEntry {
    std::string s00;     // +0x00 (sort key)
    std::string s20;     // +0x20
    std::uint64_t q40;   // +0x40
    std::uint64_t q48;   // +0x48
    std::int32_t d50;    // +0x50
    std::int32_t d54;    // +0x54
    std::string s58;     // +0x58
    std::string s78;     // +0x78
};
static_assert(offsetof(LayoutEntry, s20) == 0x20);
static_assert(offsetof(LayoutEntry, q40) == 0x40);
static_assert(offsetof(LayoutEntry, q48) == 0x48);
static_assert(offsetof(LayoutEntry, d50) == 0x50);
static_assert(offsetof(LayoutEntry, d54) == 0x54);
static_assert(offsetof(LayoutEntry, s58) == 0x58);
static_assert(offsetof(LayoutEntry, s78) == 0x78);
static_assert(sizeof(LayoutEntry) == 0x98);  // element stride

// 0x28-byte rectangle record of StoreLayout::rects (trivially copyable).
struct LayoutRect {
    double v[4];          // +0x00
    std::uint64_t q20;    // +0x20
};
static_assert(sizeof(LayoutRect) == 0x28);  // element stride

// Store layout snapshot (0x158 bytes): compared by 0x14068c380, copied out of
// the session by 0x140691ec0.
struct StoreLayout {
    std::uint64_t q00;                    // +0x000
    std::uint64_t q08;                    // +0x008
    std::uint64_t q10;                    // +0x010
    double d18[16];                       // +0x018
    RawVec rects;                         // +0x098 vector<LayoutRect>
    std::uint8_t kind;                    // +0x0b0
    std::uint8_t unknown_b1[7];
    std::string sb8;                      // +0x0b8
    std::uint64_t qd8;                    // +0x0d8
    std::uint64_t qe0;                    // +0x0e0
    std::uint64_t qe8;                    // +0x0e8
    std::uint64_t qf0;                    // +0x0f0
    RawVec vf8;                           // +0x0f8 vector<uint64_t>
    RawVec v110;                          // +0x110 vector<uint64_t>
    std::vector<LayoutEntry> entries;     // +0x128
    std::int32_t d140;                    // +0x140
    std::int32_t d144;                    // +0x144
    void* sp_ptr;                         // +0x148 shared_ptr stored pointer
    void* sp_cb;                          // +0x150 shared_ptr __shared_count
};
static_assert(offsetof(StoreLayout, d18) == 0x18);
static_assert(offsetof(StoreLayout, rects) == 0x98);
static_assert(offsetof(StoreLayout, kind) == 0xb0);
static_assert(offsetof(StoreLayout, sb8) == 0xb8);
static_assert(offsetof(StoreLayout, qd8) == 0xd8);
static_assert(offsetof(StoreLayout, qf0) == 0xf0);
static_assert(offsetof(StoreLayout, vf8) == 0xf8);
static_assert(offsetof(StoreLayout, v110) == 0x110);
static_assert(offsetof(StoreLayout, entries) == 0x128);
static_assert(offsetof(StoreLayout, d140) == 0x140);
static_assert(offsetof(StoreLayout, d144) == 0x144);
static_assert(offsetof(StoreLayout, sp_ptr) == 0x148);
static_assert(offsetof(StoreLayout, sp_cb) == 0x150);

// "add_button" record of the native store catalogue (0xc0 bytes; copy
// constructor 0x140396bd0, destructor 0x140003fa0).
struct StoreButton {
    std::string id;       // +0x00 column 1
    std::string s20;      // +0x20 column 2
    std::string s40;      // +0x40 column 3
    std::string s60;      // +0x60 column 4
    std::int32_t d80;     // +0x80 column 5 (strtoll)
    std::int32_t d84;     // +0x84 column 6 (strtoll)
    std::int32_t d88;     // +0x88 column 7 (strtoll)
    std::int32_t d8c;     // +0x8c product field a
    std::uint32_t d90;    // +0x90 product field b (default 0x397faaff)
    std::int32_t d94;     // +0x94 product field c (default 1)
    std::string s98;      // +0x98 product string (tab id)
    std::int32_t db8;     // +0xb8 bulk quantity (default 1)
};
static_assert(offsetof(StoreButton, d80) == 0x80);
static_assert(offsetof(StoreButton, d8c) == 0x8c);
static_assert(offsetof(StoreButton, d90) == 0x90);
static_assert(offsetof(StoreButton, d94) == 0x94);
static_assert(offsetof(StoreButton, s98) == 0x98);
static_assert(offsetof(StoreButton, db8) == 0xb8);
static_assert(sizeof(StoreButton) == 0xc0);  // element stride

// "store_tab" record (0x48 bytes).
struct StoreTab {
    std::string id;       // +0x00
    std::string title;    // +0x20
    std::int32_t d40;     // +0x40
};
static_assert(offsetof(StoreTab, title) == 0x20);
static_assert(offsetof(StoreTab, d40) == 0x40);
static_assert(sizeof(StoreTab) == 0x48);  // element stride

// "store_product" value (map<string, StoreProduct>, node size 0x70).
struct StoreProduct {
    std::uint32_t a;      // +0x00
    std::uint32_t b;      // +0x04
    std::uint32_t c;      // +0x08
    std::string s;        // +0x10
};
static_assert(offsetof(StoreProduct, c) == 0x08);
static_assert(offsetof(StoreProduct, s) == 0x10);
static_assert(sizeof(StoreProduct) == 0x30);

// Parsed catalogue (0x98 bytes; owner layout: StoreState in
// src/gt/inventory/NativeStoreMenu_gt-0257_ui.cpp, destructor 0x140004310).
struct StoreState {
    std::vector<StoreButton> buttons;    // +0x00
    std::string description;             // +0x18 set_description_text
    std::string back_target;             // +0x38 set_back_target
    std::string storefront;              // +0x58 ("SHOP")
    std::uint8_t has_description;        // +0x78
    std::uint8_t storefront_enabled;     // +0x79
    std::vector<StoreTab> tabs;          // +0x80
};
static_assert(offsetof(StoreState, description) == 0x18);
static_assert(offsetof(StoreState, back_target) == 0x38);
static_assert(offsetof(StoreState, storefront) == 0x58);
static_assert(offsetof(StoreState, has_description) == 0x78);
static_assert(offsetof(StoreState, storefront_enabled) == 0x79);
static_assert(offsetof(StoreState, tabs) == 0x80);
static_assert(sizeof(StoreState) == 0x98);

// Store session object reached through a captured pointer (*lambda) by
// 0x140691160 / 0x1406919c0 / 0x140691a80 / 0x140691ec0.
struct StoreSession {
    StoreState state;                     // +0x000
    std::string s98;                      // +0x098 selected button id
    std::string sb8;                      // +0x0b8
    std::uint8_t active;                  // +0x0d8
    std::uint8_t d9;                      // +0x0d9
    std::uint8_t da;                      // +0x0da
    std::uint8_t db;                      // +0x0db request pending
    std::uint8_t dc;                      // +0x0dc layout valid
    std::uint8_t unknown_dd[3];
    std::uint64_t qe0;                    // +0x0e0
    std::uint8_t unknown_e8[8];
    std::uint64_t qf0;                    // +0x0f0
    std::uint8_t unknown_f8[0x10];
    std::uint64_t q108;                   // +0x108
    std::string s110;                     // +0x110
    StoreLayout layout;                   // +0x130
    std::int32_t req_kind;                // +0x288
    std::uint8_t unknown_28c[4];
    std::uint64_t req_q08;                // +0x290
    std::uint64_t req_q10;                // +0x298
    std::uint64_t req_q18;                // +0x2a0
    std::string req_s20;                  // +0x2a8
};
static_assert(offsetof(StoreSession, s98) == 0x98);
static_assert(offsetof(StoreSession, sb8) == 0xb8);
static_assert(offsetof(StoreSession, active) == 0xd8);
static_assert(offsetof(StoreSession, db) == 0xdb);
static_assert(offsetof(StoreSession, dc) == 0xdc);
static_assert(offsetof(StoreSession, qe0) == 0xe0);
static_assert(offsetof(StoreSession, qf0) == 0xf0);
static_assert(offsetof(StoreSession, q108) == 0x108);
static_assert(offsetof(StoreSession, s110) == 0x110);
static_assert(offsetof(StoreSession, layout) == 0x130);
static_assert(offsetof(StoreSession, req_kind) == 0x288);
static_assert(offsetof(StoreSession, req_q08) == 0x290);
static_assert(offsetof(StoreSession, req_q18) == 0x2a0);
static_assert(offsetof(StoreSession, req_s20) == 0x2a8);

// Request record checked by 0x1406919c0 (built on the stack by 0x140691a80).
struct StoreRequest {
    std::int32_t kind;                    // +0x00
    std::uint8_t unknown_04[4];
    std::uint64_t q08;                    // +0x08 (== session qf0)
    std::uint64_t q10;                    // +0x10 (== session qe0)
    std::uint64_t q18;                    // +0x18
    std::string s20;                      // +0x20
};
static_assert(offsetof(StoreRequest, q08) == 0x08);
static_assert(offsetof(StoreRequest, q18) == 0x18);
static_assert(offsetof(StoreRequest, s20) == 0x20);
static_assert(sizeof(StoreRequest) == 0x40);

// Page view built by 0x140691160 (0xc8 bytes, destructor 0x140b81690).
struct StorePage {
    std::uint8_t active;                  // +0x00
    std::uint8_t unknown_01[7];
    std::uint64_t q08;                    // +0x08 session qe0
    std::uint64_t count;                  // +0x10 button count
    std::uint64_t offset;                 // +0x18
    std::uint64_t selected;               // +0x20 index+1 of the selected button
    std::uint64_t q28;                    // +0x28 session q108
    std::string description;              // +0x30
    std::string s50;                      // +0x50 session sb8
    std::vector<StoreButton> buttons;     // +0x70
    std::uint8_t storefront_enabled;      // +0x88
    std::uint8_t unknown_89[7];
    std::string storefront;               // +0x90
    std::vector<StoreTab> tabs;           // +0xb0
};
static_assert(offsetof(StorePage, q08) == 0x08);
static_assert(offsetof(StorePage, selected) == 0x20);
static_assert(offsetof(StorePage, q28) == 0x28);
static_assert(offsetof(StorePage, description) == 0x30);
static_assert(offsetof(StorePage, s50) == 0x50);
static_assert(offsetof(StorePage, buttons) == 0x70);
static_assert(offsetof(StorePage, storefront_enabled) == 0x88);
static_assert(offsetof(StorePage, storefront) == 0x90);
static_assert(offsetof(StorePage, tabs) == 0xb0);
static_assert(sizeof(StorePage) == 0xc8);

}  // namespace gt::b412
