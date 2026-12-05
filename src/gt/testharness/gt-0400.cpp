// Batch gt-0400 (index 399): gt-app functions at 0x14063af00..0x14064564b.
//
// Translated from the disassembly (out/cache/text.dis, rebuild-asm chunk
// 14063af00.asm) with the ida-full Hex-Rays output as a hint; exception
// ranges taken from the LSDA call-site tables.  Contents:
//   * custom store catalogue validator and the fixture clock lambda;
//   * prepared server font model ("font model is not reentrant"): erase /
//     lookup by (id, name) in two std::map<uint64_t, ...> trees of
//     shared_ptr<FontEntry>, reset with three std::function callbacks,
//     clear, _M_erase of both trees, FontEntry inplace dispose;
//   * Lua runtime fixture destructor ("Lua runtime entry is not reentrant");
//   * prepared server font file parser (RGBA atlas + glyph table);
//   * std::map helpers (_M_get_insert_unique_pos for string keys,
//     _M_get_insert_hint_unique_pos for uint64_t keys, string lower_bound);
//   * PNG chunk validator.
// Throwing helpers go through the original runtime (__cxa_allocate_exception,
// the original exception constructors, __cxa_throw with the original
// typeinfo pointers); landing pads that free the exception object, destroy
// local sets or clear the busy flag are reproduced with RAII guards.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_399_types.hpp"

using gt::b399::FontEntry;
using gt::b399::FontEntryInplace;
using gt::b399::FontModel;
using gt::b399::FontModelCallbacks;
using gt::b399::FontNode;
using gt::b399::FontOwner;
using gt::b399::InsertPos;
using gt::b399::LuaFixture;
using gt::b399::LuaFixtureValue;
using gt::b399::LuaRuntime;
using gt::b399::LuaRuntimeHolder;
using gt::b399::RawStdFunction;
using gt::b399::RawString;
using gt::b399::RbHeaderBlock;
using gt::b399::RbNodeBase;
using gt::b399::RbTreeObj;
using gt::b399::SetInsertResult;
using gt::b399::SharedPtrRaw;
using gt::b399::SpCountedBase;
using gt::b399::StoreCatalogue;
using gt::b399::StoreFixture;
using gt::b399::StoreProduct;
using gt::b399::StoreSession;
using gt::b399::StoreTab;
using gt::b399::StringKeyNode;
using gt::b399::StringTripleRecord;
using gt::b399::U64KeyNode;
using gt::b399::Value16;
using gt::b399::WeakPtrRaw;
using gt::b399::ByteSpanVec;
using gt::b399::PngBudget;
using gt::b399::CodecvtUtf8Utf16W;
using gt::b399::WStringView;

// CRT imports bound to the original import thunks (asm labels keep GCC from
// treating them as builtins).
extern "C" int gb399_memcmp(const void* a, const void* b, std::size_t n) noexcept __asm__("memcmp");
extern "C" void* gb399_memcpy(void* d, const void* s, std::size_t n) noexcept __asm__("memcpy");
extern "C" void* gb399_memmove(void* d, const void* s, std::size_t n) noexcept __asm__("memmove");

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size) noexcept;                  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                                    // operator new(size_t)
void* sub_140af2120(std::uint64_t size) noexcept;                           // __cxa_allocate_exception
void sub_140af2410(void* obj) noexcept;                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140ac6080(void* self, const char* what);                           // exception ctor (const char*)
void sub_140ac61e0(void* self);                                             // its dtor
void sub_140aa5ba0(void* self, const char* what);                           // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                             // std::logic_error::~logic_error
void sub_140abd6b0(void* self, const RawString* what);                      // std::runtime_error(const string&)
void sub_140abd840(void* self);                                             // std::runtime_error::~runtime_error
void sub_140acf650(RawString* s) noexcept;                                  // string::_M_dispose
void sub_140085a30(RawString* result, const char* lhs, const RawString* rhs);  // operator+(const char*, const string&)
std::uint64_t sub_140a3ac60(const RawString* s, const char* p, std::uint64_t pos, std::uint64_t n) noexcept;  // string::find
[[noreturn]] void sub_140b99a30(const char* what);                          // std::__throw_length_error
// shared_ptr
void sub_1400057b0(SpCountedBase* cb) noexcept;                              // _Sp_counted_base::_M_release
void sub_140077ce0(SpCountedBase* cb) noexcept;                              // _M_release_last_use_cold
void sub_140077e00(SpCountedBase** dst, SpCountedBase* const* src) noexcept;  // __shared_count copy
// rb-tree
RbNodeBase* sub_140aec890(RbNodeBase* z, RbNodeBase* header) noexcept;     // _Rb_tree_rebalance_for_erase
RbNodeBase* sub_140aec1b0(RbNodeBase* x) noexcept;                         // _Rb_tree_decrement
RbNodeBase* sub_140aec260(RbNodeBase* x) noexcept;                         // _Rb_tree_increment
void sub_14008c280(RbNodeBase* x) noexcept;                                // set<string>::_M_erase
void sub_14049fbb0(SetInsertResult* result, RbTreeObj* set, const RawString* v);  // set<string>::insert
RbNodeBase* sub_140478300(RbTreeObj* set, const char* p, std::uint64_t n) noexcept;  // set<string>::find
// this file (recursion goes through the original entries)
void sub_14063d490(FontNode* x) noexcept;
void sub_14063d840(FontNode* x) noexcept;
// custom store fixture
void sub_1406f5900(StoreFixture* f, void* field_08);
// Lua runtime
void sub_140933030(LuaRuntime* rt);
void sub_1409335e0(LuaRuntime* rt) noexcept;
void sub_140633530(void* value);
void sub_1406336a0(void* p);
// checks
void sub_140493710(bool ok, const char* what);                              // require(ok, what): throws when false
bool sub_140076850(const RawString* s, const char* lit);                     // operator==(const string&, const char*)
// std::codecvt_utf8_utf16<wchar_t>
void sub_140ae5f50(void* self, std::uint64_t refs) noexcept;                 // codecvt<wchar_t, char, mbstate_t>(refs)
void sub_140ac9a80(void* self) noexcept;                                     // ~codecvt<wchar_t, char, mbstate_t>
int sub_140a362a0(const void* self) noexcept;                                // __codecvt_utf8_utf16_base<wchar_t>::do_max_length
void sub_140ad1790(RawString* s, std::uint64_t n, char c);                   // string::resize(n, c)
[[noreturn]] void sub_140b810b5();                                           // wstring_convert::to_bytes failure (throws)
}

namespace gt::testharness {
namespace {

// Frees an allocated exception object when its constructor throws.
struct ExceptionGuard {
    void* obj;
    ~ExceptionGuard() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

// Throws the custom store / font exception type (typeinfo at *0x140d06aa0).
[[noreturn]] __attribute__((noinline)) void ThrowStoreError(const char* what) {
    void* ex = sub_140af2120(0x10);
    ExceptionGuard g{ex};
    sub_140ac6080(ex, what);
    g.obj = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

// throw std::logic_error(what) (typeinfo at *0x140d06a10).
[[noreturn]] __attribute__((noinline)) void ThrowLogicError(const char* what) {
    void* ex = sub_140af2120(0x10);
    ExceptionGuard g{ex};
    sub_140aa5ba0(ex, what);
    g.obj = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), &sub_140aa5e20);
}

inline void DisposeString(RawString* s) noexcept {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// _Sp_counted_base::_M_release as inlined in the original (single-owner
// fast path, then the atomic decrement).
inline void ReleaseInline(SpCountedBase* cb) noexcept {
    auto* both = reinterpret_cast<std::uint64_t*>(&cb->use_count);
    if (*both == 0x100000001ull) {
        *both = 0;
        GB_VCALL(void(SpCountedBase*), cb, 0x10)(cb);
        GB_VCALL(void(SpCountedBase*), cb, 0x18)(cb);
    } else if (__atomic_sub_fetch(&cb->use_count, 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(cb);
    }
}

// _Sp_counted_base::_M_add_ref_copy with the overflow trap.
inline void AddRefCopy(SpCountedBase* cb) noexcept {
    int old = __atomic_fetch_add(&cb->use_count, 1, __ATOMIC_ACQ_REL);
    if (old == 0x7fffffff) __builtin_trap();
}

// _Sp_counted_base::_M_weak_release.
inline void WeakRelease(SpCountedBase* cb) noexcept {
    if (__atomic_sub_fetch(&cb->weak_count, 1, __ATOMIC_ACQ_REL) == 0)
        GB_VCALL(void(SpCountedBase*), cb, 0x18)(cb);
}

inline bool IsDelimiter(unsigned char c) {
    return c <= 0x1f || c == 0x7f || c == 0x7c;
}

inline bool IsIdentChar(unsigned char c) {
    bool not_lower = static_cast<unsigned char>(c - 0x61) > 0x19;
    bool not_digit = static_cast<unsigned char>(c - 0x30) > 9;
    return !(not_lower && not_digit) || c == 0x5f;
}

inline bool Equals(const char* p, const char* lit, std::uint64_t n) {
    for (std::uint64_t i = 0; i < n; ++i)
        if (p[i] != lit[i]) return false;
    return true;
}

// Local std::set<std::string> (header-only init, _M_erase on destruction).
struct LocalStringSet {
    RbTreeObj tree;
    LocalStringSet() {
        tree.impl.header.color = 0;
        tree.impl.header.parent = nullptr;
        tree.impl.header.left = &tree.impl.header;
        tree.impl.header.right = &tree.impl.header;
        tree.impl.node_count = 0;
    }
    ~LocalStringSet() { sub_14008c280(tree.impl.header.parent); }
};

// Clears FontModel::busy on scope exit.
struct BusyGuard {
    FontModel* m;
    ~BusyGuard() { m->busy = 0; }
};

// Releases a shared_ptr control block copy on scope exit.
struct CountRef {
    SpCountedBase* cb;
    ~CountRef() {
        if (cb != nullptr) ReleaseInline(cb);
    }
};

inline RbNodeBase* FontLowerBound(RbHeaderBlock* impl, std::uint64_t id) {
    RbNodeBase* hdr = &impl->header;
    RbNodeBase* y = hdr;
    RbNodeBase* x = impl->header.parent;
    while (x != nullptr) {
        if (reinterpret_cast<FontNode*>(x)->id < id) {
            x = x->right;
        } else {
            y = x;
            x = x->left;
        }
    }
    return y;
}

inline bool NameEquals(const FontNode* n, const RawString* name) {
    std::uint64_t len = n->name.n;
    if (len != name->n) return false;
    if (len == 0) return true;
    return gb399_memcmp(n->name.p, name->p, len) == 0;
}

using ValidatorInvoker = bool (*)(const void* functor, Value16* value);
using ReleaserInvoker = void (*)(const void* functor, Value16* value);
using ManagerFn = bool (*)(void* dest, const void* src, int op);

inline void DestroyFunction(RawStdFunction* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

// Shared erase-by-(id, name) of 0x14063c860 / 0x14063cb90.
bool FontModelEraseIn(FontModel* m, RbHeaderBlock* impl, const RawString* name, std::uint64_t id) {
    if (m->busy != 0) ThrowLogicError("font model is not reentrant");
    m->busy = 1;
    bool result = false;
    RbNodeBase* hdr = &impl->header;
    RbNodeBase* y = FontLowerBound(impl, id);
    if (y != hdr && id >= reinterpret_cast<FontNode*>(y)->id && NameEquals(reinterpret_cast<FontNode*>(y), name)) {
        auto* node = reinterpret_cast<FontNode*>(sub_140aec890(y, hdr));
        if (node->entry_cb != nullptr) sub_1400057b0(node->entry_cb);
        DisposeString(&node->name);
        sub_140af1ff0(node, 0x60);
        std::uint64_t gen = m->generation;
        impl->node_count -= 1;
        if (gen != ~0ull) m->generation = gen + 1;
        result = true;
    }
    m->busy = 0;
    return result;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x14063af00: validate a custom store catalogue (throws on the first error).
void ValidateCustomStoreCatalogue(StoreCatalogue* cat) {
    {
        std::uint64_t n = cat->name.n;
        if (n == 0 || n > 0x40) ThrowStoreError("custom store text length");
        for (const char* p = cat->name.p; p != cat->name.p + n; ++p)
            if (IsDelimiter(static_cast<unsigned char>(*p))) ThrowStoreError("custom store text delimiter");
    }
    StoreTab* tab = cat->tabs_begin;
    StoreTab* tabs_end = cat->tabs_end;
    if (tab == tabs_end || reinterpret_cast<char*>(tabs_end) - reinterpret_cast<char*>(tab) > 0x240 ||
        cat->products_begin == cat->products_end ||
        reinterpret_cast<char*>(cat->products_end) - reinterpret_cast<char*>(cat->products_begin) > 0x5800)
        ThrowStoreError("custom store catalogue size");

    LocalStringSet tab_ids;      // rsp+0x60
    LocalStringSet product_ids;  // rsp+0x30
    SetInsertResult ins;

    do {
        std::uint64_t n = tab->id.n;
        const char* s = tab->id.p;
        if (n == 0 || n > 0x30) ThrowStoreError("custom store text length");
        for (const char* p = s; p != s + n; ++p)
            if (IsDelimiter(static_cast<unsigned char>(*p))) ThrowStoreError("custom store text delimiter");
        for (const char* p = s; p != s + n; ++p)
            if (!IsIdentChar(static_cast<unsigned char>(*p))) ThrowStoreError("custom store identifier");
        n = tab->title.n;
        s = tab->title.p;
        if (n == 0 || n > 0x20) ThrowStoreError("custom store text length");
        for (const char* p = s; p != s + n; ++p)
            if (IsDelimiter(static_cast<unsigned char>(*p))) ThrowStoreError("custom store text delimiter");
        if (static_cast<std::uint32_t>(tab->kind - 1) > 6) ThrowStoreError("custom store tab");
        sub_14049fbb0(&ins, &tab_ids.tree, &tab->id);
        if (ins.inserted == 0) ThrowStoreError("custom store tab");
        ++tab;
    } while (tabs_end != tab);

    StoreProduct* prod = cat->products_begin;
    StoreProduct* prod_end = cat->products_end;
    for (; prod != prod_end; ++prod) {
        std::uint64_t n = prod->id.n;
        const char* id = prod->id.p;
        if (n == 0 || n > 0x30) ThrowStoreError("custom store text length");
        for (const char* p = id; p != id + n; ++p)
            if (IsDelimiter(static_cast<unsigned char>(*p))) ThrowStoreError("custom store text delimiter");
        for (const char* p = id; p != id + n; ++p)
            if (!IsIdentChar(static_cast<unsigned char>(*p))) ThrowStoreError("custom store identifier");
        std::uint64_t tn = prod->title.n;
        const char* ts = prod->title.p;
        if (tn == 0 || tn > 0x60) ThrowStoreError("custom store text length");
        for (const char* p = ts; p != ts + tn; ++p)
            if (IsDelimiter(static_cast<unsigned char>(*p))) ThrowStoreError("custom store text delimiter");
        std::uint64_t dn = prod->description.n;
        const char* ds = prod->description.p;
        if (dn > 0x100) ThrowStoreError("custom store text length");
        for (const char* p = ds; p != ds + dn; ++p)
            if (IsDelimiter(static_cast<unsigned char>(*p))) ThrowStoreError("custom store text delimiter");

        bool reserved;
        switch (n) {
        case 3: reserved = Equals(id, "iap", 3) || Equals(id, "buy", 3); break;
        case 4: reserved = Equals(id, "main", 4) || Equals(id, "back", 4); break;
        case 5: reserved = Equals(id, "locks", 5) || Equals(id, "token", 5); break;
        case 6: reserved = Equals(id, "tapjoy", 6); break;
        case 7: reserved = Equals(id, "weather", 7); break;
        case 8: reserved = Equals(id, "itempack", 8) || Equals(id, "bigitems", 8); break;
        case 12: reserved = Equals(id, "video_tapjoy", 12); break;
        case 16: reserved = Equals(id, "upgrade_backpack", 16); break;
        default: reserved = false; break;
        }
        if (reserved) ThrowStoreError("reserved custom store code");
        if (sub_140a3ac60(&prod->id, "_menu", 0, 5) != ~0ull) ThrowStoreError("reserved custom store code");

        sub_14049fbb0(&ins, &product_ids.tree, &prod->id);
        if (ins.inserted == 0 ||
            &tab_ids.tree.impl.header == sub_140478300(&tab_ids.tree, prod->tab.p, prod->tab.n))
            ThrowStoreError("custom store product");
        std::int32_t v80 = prod->value_80;
        if (static_cast<std::uint32_t>(v80 - 1) > 0x7ffe || v80 == 0x70) ThrowStoreError("custom store product");
        std::int32_t v84 = prod->value_84;
        if (static_cast<std::uint32_t>(v84 - 1) > 0xc7) ThrowStoreError("custom store product");
        std::int32_t v88 = prod->value_88;
        if (v88 <= 0) ThrowStoreError("custom store product");
        std::uint64_t kn = prod->kind.n;
        if (kn == 4) {
            if (!Equals(prod->kind.p, "item", 4)) ThrowStoreError("custom store product kind");
        } else if (kn == 16) {
            if (!Equals(prod->kind.p, "backpack_upgrade", 16)) ThrowStoreError("custom store product kind");
            if (!(v84 == 1 && v88 == 1)) ThrowStoreError("native backpack economics cannot be overridden");
        } else {
            ThrowStoreError("custom store product kind");
        }
    }
}

// 0x14063b9b0: custom store fixture clock lambda (captures StoreFixture**).
void StoreFixtureAdvanceClock(StoreFixture*** closure, const std::uint64_t* now) {
    StoreFixture* f = **closure;
    std::uint64_t t = *now;
    if (t < f->clock) ThrowStoreError("custom store fixture clock decreased");
    f->clock = t;
    sub_1406f5900(f, f->field_08);
    StoreSession* s = f->session;
    bool ok = s->outer_c8 != nullptr && (*s->outer_c8)->ready_280 != 0 && s->flag_22a == 0 && s->flag_22d == 0;
    if (ok && s->flag_22b != 0)
        ok = s->inner_d0 != nullptr && (*s->inner_d0)->state_68 == 7;
    if (ok && s->error_1f8.n == 0) return;
    void* ex = sub_140af2120(0x10);
    ExceptionGuard g{ex};
    RawString msg;
    sub_140085a30(&msg, "custom store session: ", &f->session->error_1f8);
    struct StringGuard {
        RawString* s;
        ~StringGuard() {
            if (s != nullptr) sub_140acf650(s);
        }
    } sg{&msg};
    sub_140abd6b0(ex, &msg);
    g.obj = nullptr;
    sg.s = nullptr;
    sub_140acf650(&msg);
    sub_140af2760(ex, GB_G(void*, 0x140d06a80), &sub_140abd840);
}

// 0x14063bb10 / 0x1406445c0: empty functions (entries too small to patch: not hooked).
void Nullsub_14063bb10() {}
void Nullsub_1406445c0() {}

// 0x14063c860: erase entry (id, name) from the first map.
bool FontModelEraseA(FontModel** self, const RawString* name, std::uint64_t id) {
    FontModel* m = *self;
    return FontModelEraseIn(m, &m->map_70.impl, name, id);
}

// 0x14063cb90: erase entry (id, name) from the second map.
bool FontModelEraseB(FontModel** self, const RawString* name, std::uint64_t id) {
    FontModel* m = *self;
    return FontModelEraseIn(m, &m->map_a0.impl, name, id);
}

// 0x14063c9d0: look up a valid entry in the first map and copy its value.
bool FontModelGetValue(FontModel** self, const RawString* name, std::uint64_t id, Value16* out) {
    FontModel* m = *self;
    if (m->busy != 0) ThrowLogicError("font model is not reentrant");
    m->busy = 1;
    BusyGuard guard{m};
    RbHeaderBlock* impl = &m->map_70.impl;
    RbNodeBase* y = FontLowerBound(impl, id);
    if (y == &impl->header) return false;
    auto* node = reinterpret_cast<FontNode*>(y);
    if (id < node->id || !NameEquals(node, name)) return false;
    FontEntry* e = node->entry;
    if (e->released != 0) return false;
    FontOwner* o = e->owner;
    if (o == nullptr) return false;
    bool alive = o->alive != 0;
    if (!alive) return false;
    if (e->generation != o->generation || e->value.lo == 0 || e->value.hi == 0 || e->validator.manager == nullptr)
        return false;
    bool ok;
    try {
        ok = reinterpret_cast<ValidatorInvoker>(e->validator.invoker)(&e->validator, &e->value);
    } catch (...) {
        return false;
    }
    if (!ok) return false;
    FontEntry* p = node->entry;
    SpCountedBase* cb;
    sub_140077e00(&cb, &node->entry_cb);
    bool result = false;
    if (p != nullptr) {
        result = alive;
        *out = p->value;
    }
    if (cb != nullptr) sub_1400057b0(cb);
    return result;
}

// 0x14063cd10: Lua runtime fixture destructor.
void LuaFixtureDestroy(LuaFixture* self) noexcept {
    LuaRuntimeHolder* h = self->holder;
    if (h != nullptr) {
        LuaRuntime* rt = h->runtime;
        if (rt->busy_639 != 0 || rt->busy_63a != 0) ThrowLogicError("Lua runtime entry is not reentrant");
        sub_140933030(rt);
        h->runtime->state_5f8 = 3;
    }
    LuaFixtureValue* end = self->values_end;
    LuaFixtureValue* v = self->values_begin;
    if (v != end) {
        for (; v != end; ++v) {
            std::int8_t idx = v->index;
            if (idx != -1) {
                std::uint64_t k = static_cast<std::uint64_t>(static_cast<std::int64_t>(idx));
                if (k > 3) {
                    if (k == 5) {
                        sub_140633530(&v->value);
                    } else if (k == 6) {
                        sub_1406336a0(v->value.p.ptr_40);
                    } else {
                        DisposeString(&v->value.str);
                    }
                }
            }
            DisposeString(&v->key);
        }
        v = self->values_begin;
    }
    if (v != nullptr)
        sub_140af1ff0(v, reinterpret_cast<char*>(self->values_cap) - reinterpret_cast<char*>(v));
    if (self->cb_40 != nullptr) ReleaseInline(self->cb_40);
    if (self->cb_30 != nullptr) ReleaseInline(self->cb_30);
    if (self->cb_20 != nullptr) ReleaseInline(self->cb_20);
    h = self->holder;
    if (h != nullptr) {
        sub_140933030(h->runtime);
        LuaRuntime* rt = h->runtime;
        if (rt != nullptr) {
            sub_1409335e0(rt);
            sub_140af1ff0(rt, 0x868);
        }
        sub_140af1ff0(h, 8);
    }
}

// 0x14063cfa0: look up a valid entry in the first map and copy the shared_ptr.
bool FontModelGetEntry(FontModel** self, const RawString* name, std::uint64_t id, SharedPtrRaw* out) {
    FontModel* m = *self;
    if (m->busy != 0) ThrowLogicError("font model is not reentrant");
    m->busy = 1;
    BusyGuard guard{m};
    RbHeaderBlock* impl = &m->map_70.impl;
    RbNodeBase* y = FontLowerBound(impl, id);
    if (y == &impl->header) return false;
    auto* node = reinterpret_cast<FontNode*>(y);
    if (id < node->id || !NameEquals(node, name)) return false;
    FontEntry* e = node->entry;
    if (e->released != 0) return false;
    FontOwner* o = e->owner;
    if (o == nullptr) return false;
    bool r = o->alive != 0;
    if (!r) return false;
    if (e->generation != o->generation || e->value.lo == 0 || e->value.hi == 0 || e->validator.manager == nullptr)
        return false;
    try {
        r = reinterpret_cast<ValidatorInvoker>(e->validator.invoker)(&e->validator, &e->value);
    } catch (...) {
        return false;
    }
    if (!r) return false;
    SpCountedBase* cb = node->entry_cb;
    FontEntry* p = node->entry;
    if (cb != nullptr) {
        AddRefCopy(cb);
        if (p == nullptr) {
            r = false;
        } else {
            SpCountedBase* old = out->cb;
            out->ptr = p;
            if (old != cb) {
                AddRefCopy(cb);
                if (out->cb != nullptr) sub_1400057b0(out->cb);
                out->cb = cb;
            }
        }
        ReleaseInline(cb);
        return r;
    }
    if (p == nullptr) return false;
    out->ptr = p;
    if (out->cb != nullptr) {
        sub_1400057b0(out->cb);
        out->cb = nullptr;
    }
    return r;
}

// 0x14063d270: validate a held entry and copy its value.
bool FontModelEntryValue(FontModel** self, const SharedPtrRaw* sp, Value16* out) {
    FontModel* m = *self;
    if (m->busy != 0) ThrowLogicError("font model is not reentrant");
    m->busy = 1;
    BusyGuard guard{m};
    auto* e = static_cast<FontEntry*>(sp->ptr);
    if (e == nullptr) return false;
    SpCountedBase* cb = sp->cb;
    if (cb != nullptr) AddRefCopy(cb);
    CountRef ref{cb};
    FontOwner* o = m->owner;
    if (e->owner != o || o == nullptr || e->released != 0 || o->alive == 0) return false;
    if (e->generation != o->generation || e->value.lo == 0) return false;
    if (e->value.hi == 0 || e->validator.manager == nullptr) return false;
    bool ok;
    try {
        ok = reinterpret_cast<ValidatorInvoker>(e->validator.invoker)(&e->validator, &e->value);
    } catch (...) {
        return false;
    }
    if (ok) *out = e->value;
    return ok;
}

// 0x14063d490: _Rb_tree::_M_erase of the first map.
void FontMapEraseA(FontNode* x) noexcept {
    while (x != nullptr) {
        FontMapEraseA(reinterpret_cast<FontNode*>(x->link.right));
        auto* left = reinterpret_cast<FontNode*>(x->link.left);
        if (x->entry_cb != nullptr) sub_1400057b0(x->entry_cb);
        DisposeString(&x->name);
        sub_140af1ff0(x, 0x60);
        x = left;
    }
}

// 0x14063d840: _Rb_tree::_M_erase of the second map.
void FontMapEraseB(FontNode* x) noexcept {
    while (x != nullptr) {
        FontMapEraseB(reinterpret_cast<FontNode*>(x->link.right));
        auto* left = reinterpret_cast<FontNode*>(x->link.left);
        if (x->entry_cb != nullptr) sub_1400057b0(x->entry_cb);
        DisposeString(&x->name);
        sub_140af1ff0(x, 0x60);
        x = left;
    }
}

namespace {

// Clears both maps and the weak list (shared by reset and clear).
inline void FontModelClearContents(FontModel* m) {
    m->owner->generation += 1;
    std::uint64_t gen = m->generation;
    if (gen != ~0ull) m->generation = gen + 1;
    auto* x = reinterpret_cast<FontNode*>(m->map_a0.impl.header.parent);
    while (x != nullptr) {
        sub_14063d840(reinterpret_cast<FontNode*>(x->link.right));
        auto* left = reinterpret_cast<FontNode*>(x->link.left);
        if (x->entry_cb != nullptr) ReleaseInline(x->entry_cb);
        DisposeString(&x->name);
        sub_140af1ff0(x, 0x60);
        x = left;
    }
    m->map_a0.impl.header.parent = nullptr;
    m->map_a0.impl.header.left = &m->map_a0.impl.header;
    m->map_a0.impl.header.right = &m->map_a0.impl.header;
    m->map_a0.impl.node_count = 0;
    x = reinterpret_cast<FontNode*>(m->map_70.impl.header.parent);
    while (x != nullptr) {
        sub_14063d490(reinterpret_cast<FontNode*>(x->link.right));
        auto* left = reinterpret_cast<FontNode*>(x->link.left);
        if (x->entry_cb != nullptr) sub_1400057b0(x->entry_cb);
        DisposeString(&x->name);
        sub_140af1ff0(x, 0x60);
        x = left;
    }
    WeakPtrRaw* wb = m->weak_begin;
    WeakPtrRaw* we = m->weak_end;
    m->map_70.impl.header.parent = nullptr;
    m->map_70.impl.header.left = &m->map_70.impl.header;
    m->map_70.impl.header.right = &m->map_70.impl.header;
    m->map_70.impl.node_count = 0;
    if (wb != we) {
        for (WeakPtrRaw* w = wb; w != we; ++w)
            if (w->cb != nullptr) WeakRelease(w->cb);
        m->weak_end = wb;
    }
}

// this->f = std::move(src) for a libstdc++ std::function.
inline void MoveAssignFunction(RawStdFunction* dst, RawStdFunction* src) {
    RawStdFunction tmp;
    tmp.storage[0] = 0;
    tmp.storage[1] = 0;
    tmp.manager = nullptr;
    void* inv = src->invoker;
    if (src->manager != nullptr) {
        tmp.storage[0] = src->storage[0];
        tmp.storage[1] = src->storage[1];
        tmp.manager = src->manager;
        src->manager = nullptr;
        src->invoker = nullptr;
    }
    std::uint64_t s0 = tmp.storage[0], s1 = tmp.storage[1];
    tmp.storage[0] = dst->storage[0];
    tmp.storage[1] = dst->storage[1];
    gt::enet::StdFunctionManager mgr = dst->manager;
    dst->storage[0] = s0;
    dst->storage[1] = s1;
    dst->manager = tmp.manager;
    tmp.manager = mgr;
    tmp.invoker = dst->invoker;
    dst->invoker = inv;
    if (mgr != nullptr) mgr(&tmp, &tmp, 3);
}

}  // namespace

// 0x14063dbf0: reset the model and install new callbacks.
void FontModelReset(FontModel** self, FontModelCallbacks* cbs) {
    FontModel* m = *self;
    if (m->busy != 0) ThrowLogicError("font model is not reentrant");
    m->busy = 1;
    FontModelClearContents(m);
    MoveAssignFunction(&m->callback_10, &cbs->callback_00);
    MoveAssignFunction(&m->callback_30, &cbs->callback_20);
    MoveAssignFunction(&m->callback_50, &cbs->callback_40);
    m->busy = 0;
}

// 0x14063df80: clear the model (no-op while busy).
void FontModelClear(FontModel** self) {
    FontModel* m = *self;
    if (m->busy != 0) return;
    m->busy = 1;
    FontModelClearContents(m);
    (*self)->busy = 0;
}

// 0x14063e130: _Sp_counted_ptr_inplace<FontEntry>::_M_dispose.
void FontEntryInplaceDispose(FontEntryInplace* self) {
    FontEntry* e = &self->entry;
    if (e->value.lo != 0) {
        if (e->releaser.manager == nullptr) goto destroy_rest;
        try {
            reinterpret_cast<ReleaserInvoker>(e->releaser.invoker)(&e->releaser, &e->value);
        } catch (...) {
        }
    }
    DestroyFunction(&e->releaser);
destroy_rest:
    DestroyFunction(&e->validator);
    DestroyFunction(&e->fn_50);
    DisposeString(&e->name);
    if (e->owner_cb != nullptr) ReleaseInline(e->owner_cb);
}

// 0x1406445d0 / 0x140644660: deleting-destructor tail, operator delete(p, 0xf0).
void DeleteF0_1406445d0(void* p) { sub_140af1ff0(p, 0xf0); }
void DeleteF0_140644660(void* p) { sub_140af1ff0(p, 0xf0); }

// 0x1406445e0: destructor of a record with three strings and a byte vector.
void StringTripleRecordDestroy(StringTripleRecord* r) {
    if (r->vec_begin != nullptr) sub_140af1ff0(r->vec_begin, r->vec_cap - r->vec_begin);
    DisposeString(&r->s_50);
    DisposeString(&r->s_30);
    DisposeString(&r->s_10);
}

namespace {

// basic_string::compare result for (a, alen) vs (b, blen).
inline int StringCompare(const char* a, std::uint64_t alen, const char* b, std::uint64_t blen) {
    std::uint64_t n = alen < blen ? alen : blen;
    if (n != 0) {
        int r = gb399_memcmp(a, b, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(alen - blen);
    if (d > 0x7fffffff) return 0x7fffffff;
    if (d < -0x80000000LL) return static_cast<int>(-0x80000000LL);
    return static_cast<int>(d);
}

}  // namespace

// 0x140644670: std::map<std::string, ...>::find(string_view).
RbNodeBase* StringMapFind(RbTreeObj* tree, const char* k, std::uint64_t klen) {
    RbNodeBase* hdr = &tree->impl.header;
    RbNodeBase* x = tree->impl.header.parent;
    RbNodeBase* y = hdr;
    while (x != nullptr) {
        auto* n = reinterpret_cast<StringKeyNode*>(x);
        if (StringCompare(n->key.p, n->key.n, k, klen) < 0) {
            x = x->right;
        } else {
            y = x;
            x = x->left;
        }
    }
    if (y == hdr) return hdr;
    auto* n = reinterpret_cast<StringKeyNode*>(y);
    return StringCompare(k, klen, n->key.p, n->key.n) < 0 ? hdr : y;
}

namespace {

inline InsertPos* StringMapGetInsertUniquePos(InsertPos* res, RbTreeObj* tree, const char* k, std::uint64_t klen) {
    RbNodeBase* x = tree->impl.header.parent;
    RbNodeBase* y = &tree->impl.header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        auto* n = reinterpret_cast<StringKeyNode*>(x);
        comp = StringCompare(k, klen, n->key.p, n->key.n) < 0;
        x = comp ? x->left : x->right;
    }
    RbNodeBase* j = y;
    if (comp) {
        if (j == tree->impl.header.left) {
            res->first = nullptr;
            res->second = y;
            return res;
        }
        j = sub_140aec1b0(j);
    }
    auto* jn = reinterpret_cast<StringKeyNode*>(j);
    if (StringCompare(jn->key.p, jn->key.n, k, klen) < 0) {
        res->first = nullptr;
        res->second = y;
    } else {
        res->first = j;
        res->second = nullptr;
    }
    return res;
}

inline InsertPos* U64MapGetInsertUniquePos(InsertPos* res, RbTreeObj* tree, std::uint64_t k) {
    RbNodeBase* x = tree->impl.header.parent;
    RbNodeBase* y = &tree->impl.header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < reinterpret_cast<U64KeyNode*>(x)->key;
        x = comp ? x->left : x->right;
    }
    RbNodeBase* j = y;
    if (comp) {
        if (j == tree->impl.header.left) {
            res->first = nullptr;
            res->second = y;
            return res;
        }
        j = sub_140aec1b0(j);
    }
    if (reinterpret_cast<U64KeyNode*>(j)->key < k) {
        res->first = nullptr;
        res->second = y;
    } else {
        res->first = j;
        res->second = nullptr;
    }
    return res;
}

inline InsertPos* U64MapGetInsertHintUniquePos(InsertPos* res, RbTreeObj* tree, RbNodeBase* pos, std::uint64_t k) {
    RbNodeBase* hdr = &tree->impl.header;
    if (pos == hdr) {
        if (tree->impl.node_count != 0 && reinterpret_cast<U64KeyNode*>(tree->impl.header.right)->key < k) {
            res->first = nullptr;
            res->second = tree->impl.header.right;
            return res;
        }
        return U64MapGetInsertUniquePos(res, tree, k);
    }
    std::uint64_t pk = reinterpret_cast<U64KeyNode*>(pos)->key;
    if (k < pk) {
        RbNodeBase* leftmost = tree->impl.header.left;
        if (pos == leftmost) {
            res->first = leftmost;
            res->second = leftmost;
            return res;
        }
        RbNodeBase* before = sub_140aec1b0(pos);
        if (reinterpret_cast<U64KeyNode*>(before)->key < k) {
            if (before->right == nullptr) {
                res->first = nullptr;
                res->second = before;
            } else {
                res->first = pos;
                res->second = pos;
            }
            return res;
        }
        return U64MapGetInsertUniquePos(res, tree, k);
    }
    if (pk < k) {
        RbNodeBase* rightmost = tree->impl.header.right;
        if (pos == rightmost) {
            res->first = nullptr;
            res->second = rightmost;
            return res;
        }
        RbNodeBase* after = sub_140aec260(pos);
        if (k < reinterpret_cast<U64KeyNode*>(after)->key) {
            if (pos->right == nullptr) {
                res->first = nullptr;
                res->second = pos;
            } else {
                res->first = after;
                res->second = after;
            }
            return res;
        }
        return U64MapGetInsertUniquePos(res, tree, k);
    }
    res->first = pos;
    res->second = nullptr;
    return res;
}

}  // namespace

// 0x140644770 / 0x1406448c0: _M_get_insert_unique_pos for string keys.
InsertPos* StringMapInsertPosA(InsertPos* res, RbTreeObj* tree, const char* k, std::uint64_t klen) {
    return StringMapGetInsertUniquePos(res, tree, k, klen);
}
InsertPos* StringMapInsertPosB(InsertPos* res, RbTreeObj* tree, const char* k, std::uint64_t klen) {
    return StringMapGetInsertUniquePos(res, tree, k, klen);
}

// 0x140644a10 / 0x140644cf0: _M_get_insert_hint_unique_pos for uint64_t keys.
InsertPos* U64MapInsertHintPosA(InsertPos* res, RbTreeObj* tree, RbNodeBase* pos, std::uint64_t k) {
    return U64MapGetInsertHintUniquePos(res, tree, pos, k);
}
InsertPos* U64MapInsertHintPosB(InsertPos* res, RbTreeObj* tree, RbNodeBase* pos, std::uint64_t k) {
    return U64MapGetInsertHintUniquePos(res, tree, pos, k);
}

// 0x140644fd0: validate the PNG chunk sequence; returns height << 32 | width.
std::uint64_t ValidatePngChunks(const ByteSpanVec* data, const PngBudget* budget) {
    bool sig = false;
    const std::uint8_t* b0 = data->begin;
    if (data->end - b0 > 0x2c) sig = *reinterpret_cast<const std::uint64_t*>(b0) == 0x0a1a0a0d474e5089ull;
    sub_140493710(sig, "invalid PNG signature/length");
    std::int64_t size = data->end - data->begin;
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    bool complete = false;
    if (size > 8) {
        std::uint64_t pos = 8;
        bool seen_ihdr = false;
        bool seen_idat = false;   // rsp+0x2c
        bool seen_iend = false;   // rsp+0x2d
        bool idat_closed = false; // rsp+0x2e
        do {
            const std::uint8_t* base = data->begin;
            std::uint64_t rem = static_cast<std::uint64_t>(size) - pos;
            if (rem <= 0xb) ThrowStoreError("truncated PNG chunk");
            std::uint32_t raw_len = *reinterpret_cast<const std::uint32_t*>(base + pos);
            const std::uint8_t* type = base + pos + 4;
            std::uint32_t len = __builtin_bswap32(raw_len);
            if (rem - 12 < static_cast<std::uint64_t>(len)) ThrowStoreError("invalid PNG chunk length");
            for (int i = 0; i < 4; ++i)
                if (static_cast<std::uint8_t>((type[i] & 0xdf) - 0x41) > 0x19) ThrowStoreError("invalid PNG chunk name");
            std::uint32_t crc = 0xffffffffu;
            for (const std::uint8_t* q = type; q != type + 4 + static_cast<std::uint64_t>(len); ++q) {
                crc ^= *q;
                for (int k = 0; k < 8; ++k) crc = (crc >> 1) ^ (-(crc & 1u) & 0xedb88320u);
            }
            std::uint32_t stored = __builtin_bswap32(*reinterpret_cast<const std::uint32_t*>(type + 4 + static_cast<std::uint64_t>(len)));
            if (~crc != stored) ThrowStoreError("PNG chunk CRC mismatch");

            RawString name;
            name.p = name.buf;
            std::uint32_t tag = *reinterpret_cast<const std::uint32_t*>(type);
            *reinterpret_cast<std::uint32_t*>(name.buf) = tag;
            name.buf[4] = 0;
            name.n = 4;
            struct NameGuard {
                RawString* s;
                ~NameGuard() { DisposeString(s); }
            } ng{&name};

            if (tag == 0x52444849u) {  // "IHDR"
                if (!(!seen_ihdr && pos == 8)) ThrowStoreError("invalid PNG IHDR");
                seen_ihdr = true;
                if (raw_len != 0x0d000000u) ThrowStoreError("invalid PNG IHDR");
                std::uint32_t w_raw = *reinterpret_cast<const std::uint32_t*>(type + 4);
                if (w_raw == 0) ThrowStoreError("PNG dimensions/pixels exceed budget");
                std::uint32_t h_raw = *reinterpret_cast<const std::uint32_t*>(type + 8);
                if (h_raw == 0) ThrowStoreError("PNG dimensions/pixels exceed budget");
                width = __builtin_bswap32(w_raw);
                std::uint32_t maxd = budget->max_dimension;
                if (maxd < width) ThrowStoreError("PNG dimensions/pixels exceed budget");
                height = __builtin_bswap32(h_raw);
                if (maxd < height) ThrowStoreError("PNG dimensions/pixels exceed budget");
                if (budget->max_pixels < static_cast<std::uint64_t>(width) * static_cast<std::uint64_t>(height))
                    ThrowStoreError("PNG dimensions/pixels exceed budget");
                if (type[0xc] != 8 || (type[0xd] & 0xfb) != 2 || type[0xe] != 0 || type[0xf] != 0 || type[0x10] > 1)
                    ThrowStoreError("unsupported PNG format");
                pos = static_cast<std::uint64_t>(len) + 0x14;
                continue;
            }
            if (tag == 0x54414449u) {  // "IDAT"
                bool ok = !seen_iend && seen_ihdr;
                if (ok) ok = !idat_closed && raw_len != 0;
                sub_140493710(ok, "invalid PNG IDAT sequence");
                seen_idat = true;
            } else if (tag == 0x444e4549u) {  // "IEND"
                bool ok = seen_idat && seen_ihdr && raw_len == 0;
                if (ok) ok = pos + 12 == static_cast<std::uint64_t>(size);
                sub_140493710(ok, "invalid PNG IEND");
                seen_iend = true;
            } else {
                bool ok;
                if (!seen_ihdr || seen_iend || tag == 0x4c546361u) {  // "acTL"
                    ok = false;
                } else if (sub_140076850(&name, "fcTL")) {
                    ok = false;
                } else {
                    ok = !sub_140076850(&name, "fdAT");
                }
                sub_140493710(ok, "unsupported animated PNG");
                bool crit = true;
                if ((type[0] & 0x20) == 0) {
                    crit = false;
                    if (name.n == 4) crit = *reinterpret_cast<const std::uint32_t*>(name.p) == 0x45544c50u;  // "PLTE"
                }
                sub_140493710(crit, "unsupported critical PNG chunk");
                bool update_closed = true;
                if (name.n == 4 && *reinterpret_cast<const std::uint32_t*>(name.p) == 0x45544c50u) {
                    if (seen_idat || raw_len == 0) {
                        sub_140493710(false, "invalid PNG palette");
                    } else {
                        if (len > 0x300 || len * 0xaaaaaaabu > 0x55555555u)
                            sub_140493710(false, "invalid PNG palette");
                        else
                            sub_140493710(true, "invalid PNG palette");
                        seen_idat = false;
                        update_closed = false;
                    }
                }
                if (update_closed && seen_idat) idat_closed = seen_idat;
            }
            pos += static_cast<std::uint64_t>(len) + 12;
        } while (pos < static_cast<std::uint64_t>(data->end - data->begin));
        complete = seen_idat && seen_iend && seen_ihdr;
    }
    sub_140493710(complete, "incomplete PNG");
    return (static_cast<std::uint64_t>(height) << 32) | width;
}

// 0x140643810: UTF-16 wstring_view -> UTF-8 std::string through
// std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>>::to_bytes.
RawString* WideToUtf8(RawString* result, const WStringView* in) {
    std::uint64_t count = in->size;
    const char16_t* first = in->data;
    if (count == 0) {
        result->buf[0] = 0;
        result->p = result->buf;
        result->n = 0;
        return result;
    }
    CodecvtUtf8Utf16W cvt;
    sub_140ae5f50(&cvt, 0);
    const char16_t* last = first + count;
    cvt.maxcode = 0x10ffff;
    cvt.mode = 0;
    cvt.vptr = GB_G(char*, 0x140d09010) + 0x10;
    struct CvtGuard {
        CodecvtUtf8Utf16W* c;
        ~CvtGuard() {
            c->vptr = GB_G(char*, 0x140d09010) + 0x10;
            sub_140ac9a80(c);
        }
    } cg{&cvt};
    RawString out;
    out.buf[0] = 0;
    out.n = 0;
    out.p = out.buf;
    struct OutGuard {
        RawString* s;
        ~OutGuard() {
            if (s != nullptr) sub_140acf650(s);
        }
    } og{&out};
    std::uint64_t state = 0;
    std::uint64_t len;
    if (last != first) {
        const char16_t* next = first;
        std::int64_t outchars = 0;
        std::int64_t maxlen = static_cast<std::int64_t>(sub_140a362a0(&cvt) + 1);
        int res;
        for (;;) {
            std::int64_t remaining = (reinterpret_cast<const char*>(last) - reinterpret_cast<const char*>(next)) >> 1;
            sub_140ad1790(&out, out.n + static_cast<std::uint64_t>(remaining * maxlen), 0);
            char* outnext = out.p + outchars;
            res = GB_VCALL(int(void*, std::uint64_t*, const char16_t*, const char16_t*, const char16_t**, char*, char*, char**),
                           &cvt, 0x10)(&cvt, &state, next, last, &next, outnext, out.p + out.n, &outnext);
            outchars = outnext - out.p;
            if (res != 1) break;
            if (last == next) break;
            if (!(maxlen > static_cast<std::int64_t>(out.n - outchars))) break;
        }
        if (res == 2) sub_140b810b5();
        sub_140ad1790(&out, static_cast<std::uint64_t>(outchars), 0);
        if (static_cast<std::uint64_t>(reinterpret_cast<const char*>(next) - reinterpret_cast<const char*>(first)) != count * 2)
            sub_140b810b5();
        len = out.n;
        if (out.p != out.buf) {
            result->p = out.p;
            result->cap = out.cap;
            result->n = len;
            og.s = nullptr;
            return result;
        }
    } else {
        len = 0;
    }
    result->p = result->buf;
    for (std::uint64_t i = 0; i < len + 1; ++i) result->buf[i] = out.buf[i];
    result->n = len;
    og.s = nullptr;
    return result;
}

}  // namespace gt::testharness

GB_HOOK(0x14063af00, gt::testharness::ValidateCustomStoreCatalogue)
GB_HOOK(0x14063b9b0, gt::testharness::StoreFixtureAdvanceClock)
GB_HOOK(0x14063c860, gt::testharness::FontModelEraseA)
GB_HOOK(0x14063c9d0, gt::testharness::FontModelGetValue)
GB_HOOK(0x14063cb90, gt::testharness::FontModelEraseB)
GB_HOOK(0x14063cd10, gt::testharness::LuaFixtureDestroy)
GB_HOOK(0x14063cfa0, gt::testharness::FontModelGetEntry)
GB_HOOK(0x14063d270, gt::testharness::FontModelEntryValue)
GB_HOOK(0x14063d490, gt::testharness::FontMapEraseA)
GB_HOOK(0x14063d840, gt::testharness::FontMapEraseB)
GB_HOOK(0x14063dbf0, gt::testharness::FontModelReset)
GB_HOOK(0x14063df80, gt::testharness::FontModelClear)
GB_HOOK(0x14063e130, gt::testharness::FontEntryInplaceDispose)
GB_HOOK(0x1406445d0, gt::testharness::DeleteF0_1406445d0)
GB_HOOK(0x1406445e0, gt::testharness::StringTripleRecordDestroy)
GB_HOOK(0x140644660, gt::testharness::DeleteF0_140644660)
GB_HOOK(0x140644670, gt::testharness::StringMapFind)
GB_HOOK(0x140644770, gt::testharness::StringMapInsertPosA)
GB_HOOK(0x1406448c0, gt::testharness::StringMapInsertPosB)
GB_HOOK(0x140644a10, gt::testharness::U64MapInsertHintPosA)
GB_HOOK(0x140644cf0, gt::testharness::U64MapInsertHintPosB)
GB_HOOK(0x140643810, gt::testharness::WideToUtf8)
GB_HOOK(0x140644fd0, gt::testharness::ValidatePngChunks)
