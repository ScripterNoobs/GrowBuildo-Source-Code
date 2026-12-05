// Batch gt-0443 (index 442): gt-app functions at 0x140741220 .. 0x14074b280.
//
// Pre-conversion pass. Translated from text/chunks/140741220.asm and the
// ida-full Hex-Rays output. Contents: inventory entry helpers (add / remove /
// count / toggle clothing / serialise), the std::function managers of the
// gt::lua::MakeClientLuaTileBindings lambdas and the destructor of their
// tile-script state, world blob reader helpers ("truncated world"), text
// packet / login field string helpers, world-name hint texts and the
// world-button / join-request action senders.
//
// Not converted in this pass (deferred, see manifest): 0x140741220,
// 0x1407446b0, 0x140745640, 0x140746a30, 0x140748120, 0x140749740 (2.5 KB ..
// 11.6 KB bodies with many Hex-Rays warnings / JUMPOUT / positive sp).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_442_types.hpp"

using gt::b442::ByteVec442;
using gt::b442::Function442;
using gt::b442::InvEntry442;
using gt::b442::InvSource442;
using gt::b442::Inventory442;
using gt::b442::ItemDb442;
using gt::b442::Reader442;
using gt::b442::Str442;
using gt::b442::TileLambda442;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                                 // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                         // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                 // __cxa_allocate_exception
void sub_140af2410(void* e);                                             // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);          // __cxa_throw
void sub_140ac6080(void* e, const char* what);                           // std::runtime_error(const char*)
void sub_140ac61e0(void* e);                                             // ~runtime_error
void sub_140aa9170(void* e, const char* what);                           // std exception ctor (const char*)
void sub_140aa92d0(void* e);                                             // its destructor
[[noreturn]] void sub_140b99a30(const char* what);                       // std::__throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                   // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99cb0();                                       // std::__throw_bad_function_call
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);   // string::_M_create
void sub_140acf650(void* str);                                           // string::_M_dispose
void sub_140ad2260(void* str, std::uint64_t n);                          // string::reserve
Str442* sub_140ad2390(void* str, const char* s, std::uint64_t n);        // string::_M_append
void sub_140ad25d0(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                   std::uint64_t len2);                                  // string::_M_mutate
Str442* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                      std::uint64_t len2);                               // string::_M_replace
void sub_1400883a0(void* str, const char* src, std::uint64_t len);       // string::_M_construct<true>
std::uint64_t sub_140a3ac60(const void* str, const char* s, std::uint64_t pos,
                            std::uint64_t n);                            // string::find(const char*, pos, n)
std::uint64_t sub_140a3ad40(const void* str, char c, std::uint64_t pos); // string::find(char, pos)
std::uint64_t sub_140a3a820(const void* str, const char* s, std::uint64_t pos,
                            std::uint64_t n);                            // string::find_first_of
std::uint64_t sub_140a3aa60(const void* str, const char* s, std::uint64_t pos,
                            std::uint64_t n);                            // string::find_first_not_of
std::uint64_t sub_140a3a950(const void* str, const char* s, std::uint64_t pos,
                            std::uint64_t n);                            // string::find_last_not_of
void sub_140075c40(void* str, const char* s, void* alloc);               // string(const char*, const alloc&)
void sub_140001520(void* out, int v);                                    // std::to_string
void sub_140ae0da0(void* iss, const void* str, int mode);                // istringstream(const string&, mode)
void sub_140ae1a70(void* iss);                                           // ~istringstream
void* sub_140aed5e0(void* is, void* str, char delim);                    // std::getline(is, str, delim)
void sub_1400057b0(void* ctrl);                                          // _Sp_counted_base::_M_release

// original code
void sub_14009cd40(void* vec, const void* elem);                         // vector<InvEntry442>::_M_realloc_append
int sub_14073eb40(void* item, std::uint64_t key);                        // item property (0x62)
std::uint32_t sub_14073eba0(void* item, std::uint64_t key);              // item property (0x40 = body part)
void sub_140933030(void* p);
void sub_1409335e0(void* p);                                             // destructor of the 0x868-byte object
void sub_1406336a0(void* root);                                          // map<..., variant>::_M_erase
void sub_140633530(void* vec);                                           // vector<variant>::~vector
}

namespace gt::world {
namespace {

constexpr std::uint64_t kMaxSize = 0x7ffffffffffffffeull;

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140ac6080(exc, msg);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowAppendLength() { sub_140b99a30("basic_string::append"); }

[[noreturn]] void ThrowSubstr(std::uint64_t pos, std::uint64_t size) {
    sub_140b99ad0(GB_GP(const char, 0x140ca38f0), GB_GP(const char, 0x140ca38db), pos, size);
}

inline void StrInitEmpty(Str442* s) {
    s->p = s->buf;
    s->buf[0] = 0;
    s->n = 0;
}

inline void StrDispose(Str442* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Automatic std::string: disposed on scope exit, including unwinding.
struct LocalStr : Str442 {
    LocalStr() { StrInitEmpty(this); }
    ~LocalStr() { StrDispose(this); }
    LocalStr(const LocalStr&) = delete;
    LocalStr& operator=(const LocalStr&) = delete;
};

// Move-construct dst from src (src left empty).
inline void StrMove(Str442* dst, Str442* src) {
    dst->p = dst->buf;
    if (src->p == src->buf) {
        std::uint64_t k = (src->n + 1) & 0x3f;
        for (std::uint32_t i = 0; i < k; ++i) dst->buf[i] = src->buf[i];
    } else {
        dst->p = src->p;
        dst->cap = src->cap;
    }
    dst->n = src->n;
    src->p = src->buf;
    src->buf[0] = 0;
    src->n = 0;
}

inline Str442* AppendChecked(Str442* s, const char* p, std::uint64_t n) {
    if (kMaxSize - s->n < n) ThrowAppendLength();
    return sub_140ad2390(s, p, n);
}

inline void PushBack(Str442* s, char c) {
    std::uint64_t len = s->n;
    std::uint64_t cap = (s->p == s->buf) ? 15 : s->cap;
    if (cap < len + 1) sub_140ad25d0(s, len, 0, nullptr, 1);
    s->p[len] = c;
    s->p[len + 1] = 0;
    s->n = len + 1;
}

// Construct *r (raw storage) from [src, src + len).
inline void StrConstruct(Str442* r, const char* src, std::uint64_t len) {
    r->p = r->buf;
    std::uint64_t tmp = len;
    char* d = r->buf;
    if (len > 0xf) {
        d = sub_140ad2550(r, &tmp, 0);
        r->p = d;
        r->cap = tmp;
        std::memcpy(d, src, len);
        len = tmp;
        d = r->p;
    } else if (len == 1) {
        r->buf[0] = *src;
    } else if (len != 0) {
        std::memcpy(d, src, len);
        len = tmp;
        d = r->p;
    }
    d[len] = 0;
    r->n = len;
}

inline bool FnEmpty(const Function442* f) { return f->manager == nullptr; }

template <typename Sig>
inline auto FnInvoker(const Function442* f) {
    return reinterpret_cast<Sig*>(f->invoker);
}

}  // namespace

// 0x140744440: count of an inventory item (0 when absent).
std::uint32_t InventoryGetItemCount(const Inventory442* inv, int id) {
    InvEntry442* end = inv->end;
    InvEntry442* it = inv->begin;
    if (end == it) return 0;
    while (static_cast<int>(it->id) != id) {
        ++it;
        if (end == it) return 0;
    }
    return it->count;
}

// 0x140744470: add `amount` of item `id` (capped by the item's max stack).
int InventoryAddItem(Inventory442* inv, std::uint32_t id, std::uint32_t amount, ItemDb442* db) {
    if (id == 0x70 || id == 0) return 0;
    std::uint8_t* items = db->items_begin;
    std::uint64_t idx = id;
    std::uint64_t count = 0xaf8af8af8af8af8bull *
                          static_cast<std::uint64_t>((db->items_end - items) >> 3);
    if (idx >= count || id > 0x7fff || amount > 0xff) return 0;

    InvEntry442* end = inv->end;
    InvEntry442* begin = inv->begin;
    InvEntry442* e = nullptr;
    for (InvEntry442* it = begin; it != end; ++it) {
        if (id == static_cast<std::uint16_t>(it->id)) {
            e = it;
            break;
        }
    }
    if (e == nullptr) {
        if (reinterpret_cast<char*>(end) - reinterpret_cast<char*>(begin) > 0x3e4) return 0;
        if (end == inv->cap) {
            InvEntry442 tmp;
            tmp.id = static_cast<std::int16_t>(id);
            tmp.count = 0;
            tmp.flags = 0;
            sub_14009cd40(&inv->begin, &tmp);
            items = db->items_begin;
            e = inv->end - 1;
        } else {
            end->id = static_cast<std::int16_t>(id);
            e = end;
            end->count = 0;
            end->flags = 0;
            inv->end = end + 1;
        }
    }
    int max = sub_14073eb40(items + 0x118 * idx, 0x62);
    if (max == 0 && amount == 1) {
        e->count = 1;
        return 1;
    }
    int add = max - static_cast<int>(e->count);
    if (add > static_cast<int>(amount)) add = static_cast<int>(amount);
    e->count = static_cast<std::uint8_t>(e->count + add);
    return add;
}

namespace {

// Shared body of the three MakeClientLuaTileBindings lambda managers.
bool TileLambdaManager(TileLambda442** dest, TileLambda442* const* src, int op, void* typeinfo) {
    switch (op) {
    case 0:
        *reinterpret_cast<void**>(dest) = typeinfo;
        return false;
    case 1:
        *dest = *src;
        return false;
    case 2: {
        TileLambda442* from = *src;
        auto* to = static_cast<TileLambda442*>(sub_140af2030(0x30));
        to->tiles = from->tiles;
        to->tiles_ctrl = from->tiles_ctrl;
        if (from->tiles_ctrl != nullptr) {
            int old = __atomic_fetch_add(
                reinterpret_cast<int*>(static_cast<char*>(from->tiles_ctrl) + 8), 1,
                __ATOMIC_ACQ_REL);
            if (old == 0x7fffffff) __builtin_trap();
        }
        struct Guard {
            TileLambda442* obj;
            bool armed;
            ~Guard() {
                if (armed) {
                    if (obj->tiles_ctrl != nullptr) sub_1400057b0(obj->tiles_ctrl);
                    sub_140af1ff0(obj, 0x30);
                }
            }
        } g{to, true};
        to->name.p = to->name.buf;
        sub_1400883a0(&to->name, from->name.p, from->name.n);
        g.armed = false;
        *dest = to;
        return false;
    }
    case 3: {
        TileLambda442* obj = *dest;
        if (obj != nullptr) {
            sub_140acf650(&obj->name);
            if (obj->tiles_ctrl != nullptr) sub_1400057b0(obj->tiles_ctrl);
            sub_140af1ff0(obj, 0x30);
        }
        return false;
    }
    default:
        return false;
    }
}

}  // namespace

// 0x1407450a0: manager of lambda(std::string_view, unsigned long long, gt::lua::Value const&)#1
bool TileBindingsLambda1Manager(TileLambda442** dest, TileLambda442* const* src, int op) {
    return TileLambdaManager(dest, src, op, GB_GP(void, 0x140ca3708));
}

// 0x1407451e0: manager of lambda(unsigned long long)#1
bool TileBindingsLambda2Manager(TileLambda442** dest, TileLambda442* const* src, int op) {
    return TileLambdaManager(dest, src, op, GB_GP(void, 0x140ca36f8));
}

// 0x140745320: manager of lambda(void)#1
bool TileBindingsLambda3Manager(TileLambda442** dest, TileLambda442* const* src, int op) {
    return TileLambdaManager(dest, src, op, GB_GP(void, 0x140ca36e8));
}

// 0x140745460: destructor of the client Lua tile-script state.
// layout: +0x08/+0x18/+0x28 shared_ptr control blocks, +0x30 vector of
// 104-byte {.. +0x10 string key, +0x30 variant storage, +0x60 int8 index},
// +0x48 owned 0x868-byte object.
void ClientLuaTileStateDestroy(char* self) {
    sub_140933030(GB_FIELD(void*, self, 0x48));
    void* obj = GB_FIELD(void*, self, 0x48);
    if (obj != nullptr) {
        sub_1409335e0(obj);
        sub_140af1ff0(obj, 0x868);
    }
    char* end = GB_FIELD(char*, self, 0x38);
    for (char* e = GB_FIELD(char*, self, 0x30); e != end; e += 0x68) {
        std::int64_t index = GB_FIELD(std::int8_t, e, 0x60);
        if (static_cast<std::int8_t>(index) != -1 && static_cast<std::uint64_t>(index) > 3) {
            if (index == 5) {
                char* vb = GB_FIELD(char*, e, 0x30);
                char* ve = GB_FIELD(char*, e, 0x38);
                for (char* v = vb; v != ve; v += 0x38) {
                    std::int64_t vi = GB_FIELD(std::int8_t, v, 0x30);
                    if (static_cast<std::int8_t>(vi) == -1 || static_cast<std::uint64_t>(vi) <= 3)
                        continue;
                    if (vi == 5) {
                        sub_140633530(v);
                    } else if (vi == 6) {
                        sub_1406336a0(GB_FIELD(void*, v, 0x10));
                    } else if (GB_FIELD(char*, v, 0) != v + 0x10) {
                        sub_140af1ff0(GB_FIELD(char*, v, 0), GB_FIELD(std::uint64_t, v, 0x10) + 1);
                    }
                }
                char* vb2 = GB_FIELD(char*, e, 0x30);
                if (vb2 != nullptr) sub_140af1ff0(vb2, GB_FIELD(char*, e, 0x40) - vb2);
            } else if (index == 6) {
                sub_1406336a0(GB_FIELD(void*, e, 0x40));
            } else if (GB_FIELD(char*, e, 0x30) != e + 0x40) {
                sub_140af1ff0(GB_FIELD(char*, e, 0x30), GB_FIELD(std::uint64_t, e, 0x40) + 1);
            }
        }
        if (GB_FIELD(char*, e, 0x10) != e + 0x20)
            sub_140af1ff0(GB_FIELD(char*, e, 0x10), GB_FIELD(std::uint64_t, e, 0x20) + 1);
    }
    char* vb = GB_FIELD(char*, self, 0x30);
    if (vb != nullptr) sub_140af1ff0(vb, GB_FIELD(char*, self, 0x40) - vb);
    if (GB_FIELD(void*, self, 0x28) != nullptr) sub_1400057b0(GB_FIELD(void*, self, 0x28));
    if (GB_FIELD(void*, self, 0x18) != nullptr) sub_1400057b0(GB_FIELD(void*, self, 0x18));
    if (GB_FIELD(void*, self, 0x08) != nullptr) sub_1400057b0(GB_FIELD(void*, self, 0x08));
}

// 0x140743f80: toggle an inventory item as worn clothing.
// fns: +0x00 std::function<ItemDb442*()>, +0x20 std::function<void(std::string&&)> log.
void InventoryToggleClothing(Inventory442* inv, std::uint32_t id, Function442* fns) {
    Function442* owner = &fns[0];
    Function442* log = &fns[1];
    std::uint64_t idx = 0;
    std::uint64_t n = static_cast<std::uint64_t>(
                          reinterpret_cast<char*>(inv->end) - reinterpret_cast<char*>(inv->begin)) >>
                      2;
    for (; idx < n; ++idx) {
        if (static_cast<int>(inv->begin[idx].id) == static_cast<int>(id)) break;
    }
    if (idx == n) {
        if (FnEmpty(log)) ThrowRuntimeError("Original clothing log provider unavailable");
        LocalStr num;
        sub_140001520(&num, static_cast<int>(id));
        Str442* r = sub_140acf670(&num, 0, 0, "Can't toggle item ", 0x12);
        LocalStr head;
        StrMove(&head, r);
        if (kMaxSize - head.n < 0x1b) ThrowAppendLength();
        Str442* r2 = sub_140ad2390(&head, " as clothing, don't have it", 0x1b);
        LocalStr msg;
        StrMove(&msg, r2);
        if (FnEmpty(log)) sub_140b99cb0();
        FnInvoker<void(void*, Str442*)>(log)(log, &msg);
        return;
    }
    if (FnEmpty(owner)) ThrowRuntimeError("Original clothing metadata owner unavailable");
    ItemDb442* db = FnInvoker<ItemDb442*(void*)>(owner)(owner);
    if (db == nullptr ||
        static_cast<std::uint64_t>(id) >=
            0xaf8af8af8af8af8bull *
                static_cast<std::uint64_t>((db->items_end - db->items_begin) >> 3))
        ThrowRuntimeError("Original clothing raw metadata dereference unavailable");
    if (idx >= static_cast<std::uint64_t>(reinterpret_cast<char*>(inv->end) -
                                          reinterpret_cast<char*>(inv->begin)) >>
                   2)
        ThrowRuntimeError("Original clothing inventory node lifetime invalidated");
    InvEntry442* e = &inv->begin[idx];
    std::uint8_t flags = e->flags;
    void* item = db->items_begin + 0x118 * static_cast<std::uint64_t>(id);
    if (flags & 1) {
        e->flags = flags & 0xfe;
        std::uint32_t slot = sub_14073eba0(item, 0x40);
        if (slot > 8) ThrowRuntimeError("Original clothing body-part storage corruption");
        inv->clothing[slot] = 0;
        return;
    }
    std::uint32_t slot = sub_14073eba0(item, 0x40);
    if (slot > 8) ThrowRuntimeError("Original clothing body-part storage corruption");
    std::uint32_t cur = inv->clothing[slot];
    InvEntry442* self;
    if (static_cast<std::uint16_t>(cur) != 0) {
        InvEntry442* it = inv->begin;
        InvEntry442* end = inv->end;
        self = it + idx;
        for (; it != end; ++it) {
            if (static_cast<int>(it->id) == static_cast<int>(cur)) {
                it->flags &= 0xfe;
                flags = self->flags;
                break;
            }
        }
    } else {
        self = inv->begin + idx;
    }
    self->flags = flags | 1;
    inv->clothing[slot] = static_cast<std::uint16_t>(id);
}

// 0x140747c40: atexit destructor of the global std::string at 0x140dedc00.
void GlobalString_140dedc00_Destroy() {
    Str442* s = GB_GP(Str442, 0x140dedc00);
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// 0x140747c70: skip a u32-counted list of 4-byte records in the world blob.
std::uint64_t WorldReaderSkipU32List(Reader442* r) {
    std::uint64_t pos = r->pos;
    std::uint8_t* d = r->data->begin;
    std::uint64_t size = static_cast<std::uint64_t>(r->data->end - d);
    if (size - pos <= 3) ThrowRuntimeError("truncated world");
    std::uint64_t p4 = pos + 4;
    r->pos = p4;
    std::uint32_t cnt = static_cast<std::uint32_t>(d[pos]) |
                        (static_cast<std::uint32_t>(d[pos + 1]) << 8) |
                        (static_cast<std::uint32_t>(d[pos + 2]) << 16) |
                        (static_cast<std::uint32_t>(d[pos + 3]) << 24);
    std::uint64_t rem = size - p4;
    if ((rem >> 2) < cnt) ThrowRuntimeError("world list size");
    std::uint64_t bytes = static_cast<std::uint64_t>(cnt) << 2;
    if (rem < bytes) ThrowRuntimeError("truncated world");
    r->pos = bytes + p4;
    return bytes + p4;
}

// 0x140747d80: remove `amount` of item `id`; returns the remaining count or 0
// (entry erased and quick slots cleared). The original also destroys an
// always-empty local std::function at exit (no observable effect).
std::uint32_t InventoryRemoveItem(Inventory442* inv, int id, int amount) {
    if (id == 0x70) return 0;
    InvEntry442* end = inv->end;
    InvEntry442* begin = inv->begin;
    if (end == begin) return 0;
    InvEntry442* e = begin;
    for (;; ++e) {
        if (e == end) return 0;
        if (id == static_cast<int>(e->id)) break;
    }
    int cnt = e->count;
    if (amount <= cnt) {
        std::uint32_t left = static_cast<std::uint32_t>(cnt - amount);
        if (left != 0) {
            e->count = static_cast<std::uint8_t>(left);
            return left;
        }
    }
    for (int i = 0; i < 4; ++i)
        if (id == static_cast<int>(inv->quick[i])) inv->quick[i] = 0;
    InvEntry442* p = begin;
    while (id != static_cast<int>(p->id)) ++p;
    char* next = reinterpret_cast<char*>(p + 1);
    if (reinterpret_cast<char*>(end) == next) {
        inv->end = p;
        return 0;
    }
    std::int64_t tail = reinterpret_cast<char*>(end) - next;
    if (tail > 4) {
        std::memmove(p, next, static_cast<std::uint64_t>(tail));
        inv->end = inv->end - 1;
        return 0;
    }
    if (tail == 4) *reinterpret_cast<std::uint32_t*>(p) = *reinterpret_cast<std::uint32_t*>(next);
    inv->end = end - 1;
    return 0;
}

// 0x140747fe0: serialise the inventory into a byte vector.
ByteVec442* InventorySerialize(ByteVec442* out, const InvSource442* src) {
    InvEntry442* eend = src->end;
    InvEntry442* ebeg = src->begin;
    std::int64_t bytes = reinterpret_cast<char*>(eend) - reinterpret_cast<char*>(ebeg);
    if (bytes > 0x3fc) {
        void* exc = sub_140af2120(0x10);
        {
            ExcGuard g{exc, true};
            sub_140aa9170(exc, "Too many inventory entries");
            g.armed = false;
        }
        sub_140af2760(exc, GB_G(void*, 0x140d06a50), reinterpret_cast<void*>(&sub_140aa92d0));
    }
    auto* buf = static_cast<std::uint8_t*>(sub_140af2030(static_cast<std::uint64_t>(bytes + 6)));
    std::uint8_t* last = buf + bytes + 6;
    out->begin = buf;
    out->cap = last;
    std::memset(buf + 1, 0, static_cast<std::uint64_t>(bytes + 5));
    out->end = last;
    std::uint8_t ver = src->version;
    buf[5] = static_cast<std::uint8_t>(bytes >> 2);
    buf[0] = ver;
    std::memcpy(buf + 1, &src->value_4, 4);
    if (ebeg != eend) {
        const std::uint8_t* s = reinterpret_cast<const std::uint8_t*>(ebeg);
        std::int64_t stop = bytes + 2;
        for (std::int64_t i = 6;; i += 4) {
            std::uint16_t idw;
            std::memcpy(&idw, s + i - 6, 2);
            out->begin[i] = static_cast<std::uint8_t>(idw);
            out->begin[i + 1] = s[i - 5];
            std::memcpy(&idw, s + i - 6, 2);
            if (idw == 0x12 || idw == 0x20)
                out->begin[i + 2] = 1;
            else
                out->begin[i + 2] = s[i - 4];
            out->begin[i + 3] = s[i - 3];
            if (stop == i) break;
        }
    }
    return out;
}

// 0x140748eb0: value of "key|value" field in a text block (up to "\r\n\0").
Str442* TextFieldValue(Str442* result, const Str442* text, const Str442* key) {
    std::uint64_t klen = key->n;
    const char* kp = key->p;
    std::uint64_t pos;
    {
        LocalStr pat;
        sub_140ad2260(&pat, klen + 1);
        AppendChecked(&pat, kp, klen);
        if (pat.n == kMaxSize) ThrowAppendLength();
        sub_140ad2390(&pat, "|", 1);
        pos = sub_140a3ac60(text, pat.p, 0, pat.n);
    }
    std::uint64_t nul = sub_140a3ad40(text, 0, 0);
    if (pos == ~0ull || (nul != ~0ull && pos >= nul)) {
        StrInitEmpty(result);
        return result;
    }
    std::uint64_t start = key->n + pos + 1;
    std::uint64_t stop;
    {
        LocalStr eol;
        eol.buf[0] = '\r';
        eol.buf[1] = '\n';
        eol.buf[2] = 0;
        eol.buf[3] = 0;
        eol.n = 3;
        stop = sub_140a3a820(text, eol.p, start, 3);
    }
    std::uint64_t sub = (stop != ~0ull) ? start : 0;
    std::uint64_t len = stop - sub;
    std::uint64_t size = text->n;
    if (size < start) ThrowSubstr(start, size);
    std::uint64_t avail = size - start;
    if (avail <= len) len = avail;
    StrConstruct(result, text->p + start, len);
    return result;
}

// 0x140749110: append "name|value\n" to a login request string.
void LoginAppendField(Str442** out, const char* name, const Str442* value) {
    if (sub_140a3a820(value, GB_GP(const char, 0x140ca393e), 0, 3) != ~0ull ||
        sub_140a3ad40(value, 0, 0) != ~0ull)
        ThrowRuntimeError("Invalid login field");
    Str442* s = *out;
    std::uint64_t nl = std::strlen(name);
    if (kMaxSize - s->n < nl) ThrowAppendLength();
    sub_140ad2390(s, name, nl);
    PushBack(*out, '|');
    std::uint64_t vl = value->n;
    if (kMaxSize - (*out)->n < vl) ThrowAppendLength();
    sub_140ad2390(*out, value->p, vl);
    PushBack(*out, '\n');
}

// 0x140749310: integer value of a script variant (kinds 5 and 9).
std::uint32_t VariantGetInteger(const std::uint32_t* v) {
    if (((v[0] - 5) & 0xfffffffbu) == 0) return v[10];
    ThrowRuntimeError("Expected integer variant");
}

// 0x140749370: text payload of a packet [begin + 4, end) up to the first NUL.
Str442* TextPacketPayload(Str442* result, const char* begin, const char* end) {
    if (end - begin <= 4) ThrowRuntimeError("Truncated text packet");
    const char* src = begin + 4;
    std::int64_t len = end - begin - 4;
    if (len > 0) {
        const void* z = std::memchr(src, 0, static_cast<std::uint64_t>(len));
        if (z != nullptr) len = static_cast<const char*>(z) - src;
    }
    result->n = 0;
    StrConstruct(result, src, static_cast<std::uint64_t>(len));
    return result;
}

// 0x1407495d0: validate a relative '/'-separated path.
bool IsValidRelativePath(const Str442* path) {
    std::uint64_t n = path->n;
    if (n == 0 || n > 0x400 || path->p[0] == '/') return false;
    if (sub_140a3ad40(path, 0, 0) != ~0ull) return false;
    if (sub_140a3a820(path, GB_GP(const char, 0x140ca3985), 0, 7) != ~0ull) return false;
    alignas(16) std::uint8_t iss[0x188];
    sub_140ae0da0(iss, path, 8);
    struct IssGuard {
        void* p;
        ~IssGuard() { sub_140ae1a70(p); }
    } ig{iss};
    LocalStr part;
    bool ok;
    for (;;) {
        char* is = static_cast<char*>(sub_140aed5e0(iss, &part, '/'));
        std::int64_t off = *reinterpret_cast<std::int64_t*>(*reinterpret_cast<char**>(is) - 0x18);
        if ((*reinterpret_cast<std::uint8_t*>(is + off + 0x20) & 5) != 0) {
            ok = path->p[path->n - 1] != '/';
            break;
        }
        if (part.n == 0) {
            ok = false;
            break;
        }
        if (part.n == 1) {
            if (part.p[0] == '.') {
                ok = false;
                break;
            }
        } else if (part.n == 2) {
            std::uint16_t w;
            std::memcpy(&w, part.p, 2);
            if (w == 0x2e2e) {
                ok = false;
                break;
            }
        }
    }
    return ok;
}

// 0x14074a800: copy of a string with " \t\r\n" trimmed on both sides.
Str442* TrimWhitespace(Str442* result, const Str442* s) {
    std::uint64_t first = sub_140a3aa60(s, " \t\r\n", 0, 4);
    if (first == ~0ull) {
        StrInitEmpty(result);
        return result;
    }
    std::uint64_t last = sub_140a3a950(s, " \t\r\n", ~0ull, 4);
    std::uint64_t size = s->n;
    std::uint64_t len = last - first + 1;
    if (size < first) ThrowSubstr(first, size);
    std::uint64_t avail = size - first;
    if (avail > len) avail = len;
    StrConstruct(result, s->p + first, avail);
    return result;
}

// 0x14074a940: hint text for the world-name entry box.
Str442* WorldNameHint(Str442* result, const Str442* name, int state) {
    std::uint64_t alloc = 0;
    LocalStr low;
    {
        std::uint64_t len = name->n;
        const char* src = name->p;
        std::uint64_t tmp = len;
        if (len > 0xf) {
            char* d = sub_140ad2550(&low, &tmp, 0);
            low.p = d;
            low.cap = tmp;
        }
        std::memcpy(low.p, src, tmp + 1);
        low.n = tmp;
    }
    if (low.p != low.p + low.n) {
        for (char* c = low.p; c != low.p + low.n; ++c) {
            if (static_cast<std::uint8_t>(*c - 0x41) <= 0x19) *c = static_cast<char>(*c + 0x20);
        }
        if (low.n == 5 && std::memcmp(low.p, "start", 5) == 0) {
            static constexpr char kText[] = "Enter a world name to join friends or create your own!";
            static_assert(sizeof(kText) == 0x37);
            result->p = result->buf;
            std::uint64_t tlen = 0x36;
            char* d = sub_140ad2550(result, &tlen, 0);
            result->p = d;
            result->cap = tlen;
            std::memcpy(d, kText, 0x36);
            result->p[tlen] = 0;
            result->n = tlen;
            return result;
        }
    }
    if (name->n == 0)
        sub_140075c40(result, "Enter a unique name to create a new world!", &alloc);
    else if (state == -1)
        sub_140075c40(result, "Invalid world name - please try again!", &alloc);
    else if (state == 1)
        sub_140075c40(result, "Hit Enter or tap 'Create World' to make this world!", &alloc);
    else
        sub_140075c40(result, "Hit Enter or tap 'Enter World' to join this world!", &alloc);
    return result;
}

// 0x14074ab80: join a world: optional pre-hook, sanitised-name callback,
// "action|join_request" send, "Entering world" status.
// cb: +0x00 bool(), +0x20 void(), +0x40 void(std::string&), +0x60
// void(int, std::string&&), +0x80 void(std::string&).
void WorldJoinRequest(const Str442* name, Function442* cb) {
    if (!FnEmpty(&cb[0]) && FnInvoker<bool(void*)>(&cb[0])(&cb[0]) && !FnEmpty(&cb[1]))
        FnInvoker<void(void*)>(&cb[1])(&cb[1]);
    if (!FnEmpty(&cb[2])) {
        LocalStr clean;
        const char* c = name->p;
        const char* e = c + name->n;
        for (; c != e; ++c) {
            char ch = *c;
            if (static_cast<std::uint8_t>((ch & 0xdf) - 0x41) <= 0x19 ||
                static_cast<std::uint8_t>(ch - 0x30) <= 9)
                PushBack(&clean, ch);
        }
        if (FnEmpty(&cb[2])) sub_140b99cb0();
        FnInvoker<void(void*, Str442*)>(&cb[2])(&cb[2], &clean);
    }
    if (!FnEmpty(&cb[3])) {
        std::uint64_t nlen = name->n;
        const char* np = name->p;
        LocalStr tmp;
        sub_140ad2260(&tmp, nlen + 0x19);
        if (kMaxSize - tmp.n < 0x19) ThrowAppendLength();
        sub_140ad2390(&tmp, GB_GP(const char, 0x140ca3ad3), 0x19);
        AppendChecked(&tmp, np, nlen);
        if (tmp.n == kMaxSize) ThrowAppendLength();
        Str442* r = sub_140ad2390(&tmp, "\n", 1);
        LocalStr msg;
        StrMove(&msg, r);
        int kind = 3;
        if (FnEmpty(&cb[3])) sub_140b99cb0();
        FnInvoker<void(void*, int*, Str442*)>(&cb[3])(&cb[3], &kind, &msg);
    }
    if (!FnEmpty(&cb[4])) {
        LocalStr st;
        std::memcpy(st.buf, "Entering world", 15);
        st.n = 0xe;
        FnInvoker<void(void*, Str442*)>(&cb[4])(&cb[4], &st);
    }
}

// 0x14074af70: send "action|world_button\nname|<name>\n" through fn(3, msg).
void WorldButtonAction(const Str442* name, Function442* fn) {
    if (FnEmpty(fn)) return;
    std::uint64_t nlen = name->n;
    const char* np = name->p;
    LocalStr tmp;
    sub_140ad2260(&tmp, nlen + 0x19);
    if (kMaxSize - tmp.n < 0x19) ThrowAppendLength();
    sub_140ad2390(&tmp, GB_GP(const char, 0x140ca3aef), 0x19);
    AppendChecked(&tmp, np, nlen);
    if (tmp.n == kMaxSize) ThrowAppendLength();
    Str442* r = sub_140ad2390(&tmp, "\n", 1);
    LocalStr msg;
    StrMove(&msg, r);
    int kind = 3;
    if (FnEmpty(fn)) sub_140b99cb0();
    FnInvoker<void(void*, int*, Str442*)>(fn)(fn, &kind, &msg);
}

// 0x14074b160: reset the outgoing packet for a new world-state value.
// layout: self +0x20 u32 net id, +0x2e4 int last value; pkt +0x38 header
// (0x38 bytes), +0x40 vector<uint8_t> extra data.
int PacketResetForValue(char* self, int value, char* pkt) {
    if (GB_FIELD(int, self, 0x2e4) == value) return 0;
    char* hdr = GB_FIELD(char*, pkt, 0x38);
    GB_FIELD(int, self, 0x2e4) = value;
    GB_FIELD(std::uint64_t, hdr, 0x30) = 0;
    std::memset(hdr, 0, 0x30);
    char* old = GB_FIELD(char*, pkt, 0x40);
    char* oldcap = GB_FIELD(char*, pkt, 0x50);
    GB_FIELD(std::uint64_t, pkt, 0x40) = 0;
    GB_FIELD(std::uint64_t, pkt, 0x48) = 0;
    GB_FIELD(std::uint64_t, pkt, 0x50) = 0;
    if (old != nullptr) sub_140af1ff0(old, static_cast<std::uint64_t>(oldcap - old));
    *GB_FIELD(std::uint8_t*, pkt, 0x38) = 0x12;
    GB_FIELD(std::uint32_t, GB_FIELD(char*, pkt, 0x38), 4) = GB_FIELD(std::uint32_t, self, 0x20);
    GB_FIELD(int, GB_FIELD(char*, pkt, 0x38), 0x2c) = value;
    return 1;
}

// 0x14074b200: skip n bytes of the world blob; returns the bytes available.
std::uint64_t WorldReaderSkip(Reader442* r, std::uint64_t n) {
    std::uint64_t pos = r->pos;
    std::uint64_t avail = static_cast<std::uint64_t>(r->data->end - r->data->begin) - pos;
    if (avail < n) ThrowRuntimeError("truncated world");
    r->pos = pos + n;
    return avail;
}

// 0x14074b280: read a u16-length-prefixed string from the world blob.
Str442* WorldReaderString(Str442* result, Reader442* r) {
    std::uint64_t pos = r->pos;
    std::uint8_t* d = r->data->begin;
    std::uint64_t size = static_cast<std::uint64_t>(r->data->end - d);
    if (size - pos <= 1) ThrowRuntimeError("truncated world");
    std::uint64_t p2 = pos + 2;
    r->pos = p2;
    std::uint64_t len = static_cast<std::uint64_t>(d[pos]) |
                        (static_cast<std::uint64_t>(d[pos + 1]) << 8);
    if (size - p2 < len) ThrowRuntimeError("truncated world");
    r->pos = len + p2;
    result->p = result->buf;
    result->n = 0;
    StrConstruct(result, reinterpret_cast<const char*>(d + p2), len);
    return result;
}

}  // namespace gt::world

GB_HOOK(0x140744440, gt::world::InventoryGetItemCount)
GB_HOOK(0x140744470, gt::world::InventoryAddItem)
GB_HOOK(0x1407450a0, gt::world::TileBindingsLambda1Manager)
GB_HOOK(0x1407451e0, gt::world::TileBindingsLambda2Manager)
GB_HOOK(0x140745320, gt::world::TileBindingsLambda3Manager)
GB_HOOK(0x140745460, gt::world::ClientLuaTileStateDestroy)
GB_HOOK(0x140743f80, gt::world::InventoryToggleClothing)
GB_HOOK(0x140747c40, gt::world::GlobalString_140dedc00_Destroy)
GB_HOOK(0x140747c70, gt::world::WorldReaderSkipU32List)
GB_HOOK(0x140747d80, gt::world::InventoryRemoveItem)
GB_HOOK(0x140747fe0, gt::world::InventorySerialize)
GB_HOOK(0x140748eb0, gt::world::TextFieldValue)
GB_HOOK(0x140749110, gt::world::LoginAppendField)
GB_HOOK(0x140749310, gt::world::VariantGetInteger)
GB_HOOK(0x140749370, gt::world::TextPacketPayload)
GB_HOOK(0x1407495d0, gt::world::IsValidRelativePath)
GB_HOOK(0x14074a800, gt::world::TrimWhitespace)
GB_HOOK(0x14074a940, gt::world::WorldNameHint)
GB_HOOK(0x14074ab80, gt::world::WorldJoinRequest)
GB_HOOK(0x14074af70, gt::world::WorldButtonAction)
GB_HOOK(0x14074b160, gt::world::PacketResetForValue)
GB_HOOK(0x14074b200, gt::world::WorldReaderSkip)
GB_HOOK(0x14074b280, gt::world::WorldReaderString)
