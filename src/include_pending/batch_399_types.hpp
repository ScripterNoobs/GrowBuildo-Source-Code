// Batch 399 (gt-0400) pending types: custom store catalogue validation,
// prepared server font model (two id+name keyed maps of shared entries),
// Lua runtime fixture and std::map node helpers.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>
#include <gt/types_options.hpp>

namespace gt::b399 {

using gt::RbNodeBase;
using gt::enet::RawStdFunction;
using gt::enet::RawString;
using gt::enet::SpCountedBase;

// Embedded std::map/std::set header block: header node followed by count
// (the tree object starts 8 bytes earlier with the empty comparator).
struct RbHeaderBlock {
    RbNodeBase header;          // +0x00
    std::uint64_t node_count;   // +0x20
};
static_assert(offsetof(RbHeaderBlock, node_count) == 0x20);
static_assert(sizeof(RbHeaderBlock) == 0x28);

// std::map / std::set object (empty comparator + header block).
struct RbTreeObj {
    std::uint8_t compare_00[8];  // +0x00
    RbHeaderBlock impl;          // +0x08
};
static_assert(offsetof(RbTreeObj, impl) == 0x08);
static_assert(sizeof(RbTreeObj) == 0x30);

// std::shared_ptr<T> (element pointer, control block).
struct SharedPtrRaw {
    void* ptr;              // +0x00
    SpCountedBase* cb;      // +0x08
};
static_assert(offsetof(SharedPtrRaw, cb) == 0x08);

// std::weak_ptr<T> element of the model's weak list (16 bytes).
struct WeakPtrRaw {
    void* ptr;              // +0x00
    SpCountedBase* cb;      // +0x08
};
static_assert(sizeof(WeakPtrRaw) == 0x10);

// 16-byte payload copied out of a font entry (+0x40).
struct Value16 {
    std::uint64_t lo;       // +0x00
    std::uint64_t hi;       // +0x08
};
static_assert(sizeof(Value16) == 0x10);

// Owner record referenced by the font model and by each entry.
struct FontOwner {
    std::uint64_t generation;   // +0x00
    std::uint8_t alive;         // +0x08
};
static_assert(offsetof(FontOwner, alive) == 0x08);

// Shared font entry (held in an _Sp_counted_ptr_inplace, i.e. at cb + 0x10).
struct FontEntry {
    FontOwner* owner;               // +0x00 shared_ptr<FontOwner>
    SpCountedBase* owner_cb;        // +0x08
    std::uint64_t generation;       // +0x10
    std::uint8_t unknown_18[8];     // +0x18
    RawString name;                 // +0x20
    Value16 value;                  // +0x40
    RawStdFunction fn_50;           // +0x50
    RawStdFunction validator;       // +0x70 bool(Value16&)
    RawStdFunction releaser;        // +0x90 void(Value16&)
    std::uint8_t released;          // +0xb0
};
static_assert(offsetof(FontEntry, owner_cb) == 0x08);
static_assert(offsetof(FontEntry, generation) == 0x10);
static_assert(offsetof(FontEntry, name) == 0x20);
static_assert(offsetof(FontEntry, value) == 0x40);
static_assert(offsetof(FontEntry, fn_50) == 0x50);
static_assert(offsetof(FontEntry, validator) == 0x70);
static_assert(offsetof(FontEntry, releaser) == 0x90);
static_assert(offsetof(FontEntry, released) == 0xb0);

// _Sp_counted_ptr_inplace<FontEntry>.
struct FontEntryInplace {
    SpCountedBase base;     // +0x00
    FontEntry entry;        // +0x10
};
static_assert(offsetof(FontEntryInplace, entry) == 0x10);

// Node of the model's maps (allocated with 0x60 bytes).
struct FontNode {
    RbNodeBase link;            // +0x00
    std::uint64_t id;           // +0x20
    RawString name;             // +0x28
    std::uint8_t unknown_48[8]; // +0x48
    FontEntry* entry;           // +0x50 shared_ptr<FontEntry>
    SpCountedBase* entry_cb;    // +0x58
};
static_assert(offsetof(FontNode, id) == 0x20);
static_assert(offsetof(FontNode, name) == 0x28);
static_assert(offsetof(FontNode, entry) == 0x50);
static_assert(offsetof(FontNode, entry_cb) == 0x58);
static_assert(sizeof(FontNode) == 0x60);  // proven: operator delete(p, 0x60)

// Prepared server font model ("font model is not reentrant").
struct FontModel {
    FontOwner* owner;                   // +0x00
    std::uint8_t unknown_08[8];         // +0x08
    RawStdFunction callback_10;         // +0x10
    RawStdFunction callback_30;         // +0x30
    RawStdFunction callback_50;         // +0x50
    RbTreeObj map_70;                   // +0x70 (header +0x78, count +0x98)
    RbTreeObj map_a0;                   // +0xa0 (header +0xa8, count +0xc8)
    WeakPtrRaw* weak_begin;             // +0xd0
    WeakPtrRaw* weak_end;               // +0xd8
    WeakPtrRaw* weak_cap;               // +0xe0
    std::uint8_t unknown_e8[8];         // +0xe8
    std::uint64_t generation;           // +0xf0
    std::uint8_t busy;                  // +0xf8
};
static_assert(offsetof(FontModel, callback_10) == 0x10);
static_assert(offsetof(FontModel, callback_30) == 0x30);
static_assert(offsetof(FontModel, callback_50) == 0x50);
static_assert(offsetof(FontModel, map_70.impl.header) == 0x78);
static_assert(offsetof(FontModel, map_70.impl.node_count) == 0x98);
static_assert(offsetof(FontModel, map_a0.impl.header) == 0xa8);
static_assert(offsetof(FontModel, map_a0.impl.node_count) == 0xc8);
static_assert(offsetof(FontModel, weak_begin) == 0xd0);
static_assert(offsetof(FontModel, weak_end) == 0xd8);
static_assert(offsetof(FontModel, generation) == 0xf0);
static_assert(offsetof(FontModel, busy) == 0xf8);

// Three callbacks moved into the model by FontModel reset (0x14063dbf0).
struct FontModelCallbacks {
    RawStdFunction callback_00;   // +0x00
    RawStdFunction callback_20;   // +0x20
    RawStdFunction callback_40;   // +0x40
};
static_assert(offsetof(FontModelCallbacks, callback_20) == 0x20);
static_assert(offsetof(FontModelCallbacks, callback_40) == 0x40);

// ---- custom store catalogue -------------------------------------------------

struct StoreTab {                   // stride 0x48
    RawString id;                   // +0x00
    RawString title;                // +0x20
    std::int32_t kind;              // +0x40 (1..7)
    std::uint8_t unknown_44[4];
};
static_assert(offsetof(StoreTab, title) == 0x20);
static_assert(offsetof(StoreTab, kind) == 0x40);
static_assert(sizeof(StoreTab) == 0x48);  // proven: stride

struct StoreProduct {               // stride 0xb0
    RawString id;                   // +0x00
    RawString tab;                  // +0x20
    RawString title;                // +0x40
    RawString description;          // +0x60
    std::int32_t value_80;          // +0x80 (1..0x7fff, != 0x70)
    std::int32_t value_84;          // +0x84 (1..200)
    std::int32_t value_88;          // +0x88 (> 0)
    std::uint8_t unknown_8c[4];
    RawString kind;                 // +0x90 "item" / "backpack_upgrade"
};
static_assert(offsetof(StoreProduct, tab) == 0x20);
static_assert(offsetof(StoreProduct, title) == 0x40);
static_assert(offsetof(StoreProduct, description) == 0x60);
static_assert(offsetof(StoreProduct, value_80) == 0x80);
static_assert(offsetof(StoreProduct, value_84) == 0x84);
static_assert(offsetof(StoreProduct, value_88) == 0x88);
static_assert(offsetof(StoreProduct, kind) == 0x90);
static_assert(sizeof(StoreProduct) == 0xb0);  // proven: stride

struct StoreCatalogue {
    RawString name;                 // +0x00
    StoreTab* tabs_begin;           // +0x20
    StoreTab* tabs_end;             // +0x28
    StoreTab* tabs_cap;             // +0x30
    StoreProduct* products_begin;   // +0x38
    StoreProduct* products_end;     // +0x40
};
static_assert(offsetof(StoreCatalogue, tabs_begin) == 0x20);
static_assert(offsetof(StoreCatalogue, tabs_end) == 0x28);
static_assert(offsetof(StoreCatalogue, products_begin) == 0x38);
static_assert(offsetof(StoreCatalogue, products_end) == 0x40);

// pair<set<string>::iterator, bool> returned by set::insert (0x14049fbb0).
struct SetInsertResult {
    RbNodeBase* it;                 // +0x00
    std::uint8_t inserted;          // +0x08
    std::uint8_t unknown_09[7];
};
static_assert(offsetof(SetInsertResult, inserted) == 0x08);

// Custom store fixture session (fields read by the clock lambda).
struct StoreSessionInner {
    std::uint8_t unknown_00[0x68];
    std::int32_t state_68;          // +0x68
};
static_assert(offsetof(StoreSessionInner, state_68) == 0x68);

struct StoreSessionOuter {
    std::uint8_t unknown_00[0x280];
    std::uint8_t ready_280;         // +0x280
};
static_assert(offsetof(StoreSessionOuter, ready_280) == 0x280);

struct StoreSession {
    std::uint8_t unknown_000[0xc8];
    StoreSessionOuter** outer_c8;   // +0xc8
    StoreSessionInner** inner_d0;   // +0xd0
    std::uint8_t unknown_0d8[0x1f8 - 0xd8];
    RawString error_1f8;            // +0x1f8 (size at +0x200)
    std::uint8_t unknown_218[0x12];
    std::uint8_t flag_22a;          // +0x22a
    std::uint8_t flag_22b;          // +0x22b
    std::uint8_t unknown_22c;       // +0x22c
    std::uint8_t flag_22d;          // +0x22d
};
static_assert(offsetof(StoreSession, outer_c8) == 0xc8);
static_assert(offsetof(StoreSession, inner_d0) == 0xd0);
static_assert(offsetof(StoreSession, error_1f8) == 0x1f8);
static_assert(offsetof(StoreSession, flag_22a) == 0x22a);
static_assert(offsetof(StoreSession, flag_22b) == 0x22b);
static_assert(offsetof(StoreSession, flag_22d) == 0x22d);

struct StoreFixture {
    StoreSession* session;          // +0x00
    std::uint8_t field_08[0x68];    // +0x08 (passed to 0x1406f5900)
    std::uint64_t clock;            // +0x70
};
static_assert(offsetof(StoreFixture, field_08) == 0x08);
static_assert(offsetof(StoreFixture, clock) == 0x70);

// ---- Lua runtime fixture ----------------------------------------------------

struct LuaRuntime {
    std::uint8_t unknown_000[0x5f8];
    std::int32_t state_5f8;         // +0x5f8
    std::uint8_t unknown_5fc[0x639 - 0x5fc];
    std::uint8_t busy_639;          // +0x639
    std::uint8_t busy_63a;          // +0x63a
};
static_assert(offsetof(LuaRuntime, state_5f8) == 0x5f8);
static_assert(offsetof(LuaRuntime, busy_639) == 0x639);
static_assert(offsetof(LuaRuntime, busy_63a) == 0x63a);

struct LuaRuntimeHolder {           // allocated with 8 bytes
    LuaRuntime* runtime;            // +0x00 (allocated with 0x868 bytes)
};

struct LuaFixtureValue {            // stride 0x68
    std::uint8_t unknown_00[0x10];
    RawString key;                  // +0x10
    union {                         // +0x30 variant storage
        RawString str;
        std::uint8_t raw[0x30];
        struct {
            std::uint8_t unknown_30[0x10];
            void* ptr_40;           // +0x40
        } p;
    } value;
    std::int8_t index;              // +0x60 variant index (-1 = valueless)
    std::uint8_t unknown_61[7];
};
static_assert(offsetof(LuaFixtureValue, key) == 0x10);
static_assert(offsetof(LuaFixtureValue, value) == 0x30);
static_assert(offsetof(LuaFixtureValue, value.p.ptr_40) == 0x40);
static_assert(offsetof(LuaFixtureValue, index) == 0x60);
static_assert(sizeof(LuaFixtureValue) == 0x68);  // proven: stride

struct LuaFixture {
    std::uint8_t unknown_00[0x10];
    LuaRuntimeHolder* holder;       // +0x10 unique_ptr
    void* sp_18;                    // +0x18 shared_ptr element
    SpCountedBase* cb_20;           // +0x20
    void* sp_28;                    // +0x28
    SpCountedBase* cb_30;           // +0x30
    void* sp_38;                    // +0x38
    SpCountedBase* cb_40;           // +0x40
    LuaFixtureValue* values_begin;  // +0x48
    LuaFixtureValue* values_end;    // +0x50
    LuaFixtureValue* values_cap;    // +0x58
};
static_assert(offsetof(LuaFixture, holder) == 0x10);
static_assert(offsetof(LuaFixture, cb_20) == 0x20);
static_assert(offsetof(LuaFixture, cb_30) == 0x30);
static_assert(offsetof(LuaFixture, cb_40) == 0x40);
static_assert(offsetof(LuaFixture, values_begin) == 0x48);
static_assert(offsetof(LuaFixture, values_end) == 0x50);
static_assert(offsetof(LuaFixture, values_cap) == 0x58);

// Record with three strings and a byte vector (0x1406445e0).
struct StringTripleRecord {
    std::uint8_t unknown_00[0x10];
    RawString s_10;                 // +0x10
    RawString s_30;                 // +0x30
    RawString s_50;                 // +0x50
    std::uint8_t* vec_begin;        // +0x70
    std::uint8_t* vec_end;          // +0x78
    std::uint8_t* vec_cap;          // +0x80
};
static_assert(offsetof(StringTripleRecord, s_10) == 0x10);
static_assert(offsetof(StringTripleRecord, s_30) == 0x30);
static_assert(offsetof(StringTripleRecord, s_50) == 0x50);
static_assert(offsetof(StringTripleRecord, vec_begin) == 0x70);
static_assert(offsetof(StringTripleRecord, vec_cap) == 0x80);

// std::map<std::string, ...> node key (string at +0x20).
struct StringKeyNode {
    RbNodeBase link;                // +0x00
    RawString key;                  // +0x20
};
static_assert(offsetof(StringKeyNode, key) == 0x20);

// std::map<uint64_t, ...> node key.
struct U64KeyNode {
    RbNodeBase link;                // +0x00
    std::uint64_t key;              // +0x20
};
static_assert(offsetof(U64KeyNode, key) == 0x20);

// pair<_Base_ptr, _Base_ptr> result of _M_get_insert_*_pos.
struct InsertPos {
    RbNodeBase* first;
    RbNodeBase* second;
};

// Limits read by the PNG validator at 0x140644fd0.
struct PngBudget {
    std::uint8_t unknown_00[0x28];
    std::uint32_t max_dimension;    // +0x28
    std::uint8_t unknown_2c[4];
    std::uint64_t max_pixels;       // +0x30
};
static_assert(offsetof(PngBudget, max_dimension) == 0x28);
static_assert(offsetof(PngBudget, max_pixels) == 0x30);

// std::vector<uint8_t> (begin, end).
struct ByteSpanVec {
    const std::uint8_t* begin;      // +0x00
    const std::uint8_t* end;        // +0x08
};

// std::wstring_view (size, data); wchar_t is 16-bit on this target.
struct WStringView {
    std::uint64_t size;             // +0x00
    const char16_t* data;           // +0x08
};
static_assert(offsetof(WStringView, data) == 0x08);

// std::codecvt_utf8_utf16<wchar_t> constructed on the stack (0x20 bytes).
struct CodecvtUtf8Utf16W {
    void* vptr;                     // +0x00
    std::uint8_t facet_08[0x10];    // +0x08 (std::codecvt<wchar_t, char, mbstate_t> base)
    std::uint32_t maxcode;          // +0x18
    std::uint32_t mode;             // +0x1c
};
static_assert(offsetof(CodecvtUtf8Utf16W, maxcode) == 0x18);
static_assert(offsetof(CodecvtUtf8Utf16W, mode) == 0x1c);
static_assert(sizeof(CodecvtUtf8Utf16W) == 0x20);

}  // namespace gt::b399
