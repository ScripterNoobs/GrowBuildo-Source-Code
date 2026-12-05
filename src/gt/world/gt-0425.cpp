// Batch gt-0425 (index 424), world part: native tile world
// (std::map<std::uint64_t, TileRecord> + source resolver / item check
// std::function objects), 0x1406d88c0..0x1406da275.
//
// Translated from the disassembly (out/cache/text.dis) with the ida-full
// Hex-Rays output as a hint.
//   0x1406d88c0  getter: *(u64*)(self + 8)
//   0x1406d88d0  resolve a tile's native source (hidden 12-byte result) and validate it
//   0x1406d8b00  replace both resolver std::functions (only while no records exist)
//   0x1406d8c50  map _M_erase (recursive)
//   0x1406d9090  erase one record by key + name, then prune orphans
//   0x1406d92b0  erase every record with name + owner, then prune orphans
//   0x1406d94a0  drop stale records (generation, missing parent, vanished source)
//   0x1406d9640  advance generation / clock and interpolate moving platforms
//   0x1406d98c0  copy one record out by key + name
//   0x1406d9ae0  update one record by key + name (platform motion rules)
//   0x1406da0b0  erase records at tile (x, y) with flag_0a, then prune orphans
// Not converted: 0x1406da280, 0x1406db7f0 (see manifest).
// Layouts: ../../include_pending/batch_424_types.hpp.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_424_types.hpp"

using gt::b424::FnManager;
using gt::b424::RbNode;
using gt::b424::StdFunction;
using gt::b424::Str;
using gt::b424::TileNode;
using gt::b424::TileRecord;
using gt::b424::TileSourceResult;
using gt::b424::TileSpec;
using gt::b424::TileWorld;

extern "C" {
// runtime / imports
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                  // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                   // ~invalid_argument
void sub_140aa5ba0(void* self, const char* msg);                  // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                   // ~logic_error
void sub_140abd5c0(void* self, const char* msg);                  // std::runtime_error(const char*)
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
RbNode* sub_140aec260(RbNode* x);                                 // _Rb_tree_increment
RbNode* sub_140aec890(RbNode* z, RbNode* header);                 // _Rb_tree_rebalance_for_erase
void sub_140ad2440(Str* dst, const Str* src);                     // string::_M_assign
int sub_1409e1468(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");  // memcmp (import thunk)
double hypot(double x, double y);                                 // import thunk 0x1409e1528

// original code
void sub_1406c76b0(void* self);                                   // ~native tile error
void sub_1406c9050(std::int32_t kind, TileSpec* spec);            // tile spec validation
TileSourceResult* sub_1406d88d0(TileSourceResult* r, TileWorld* w, std::int32_t mode, const TileSpec* spec);
void sub_1406d8c50(TileNode* x);                                  // map _M_erase
void sub_1406d94a0(TileWorld** self);
}

namespace gt::world {

namespace {

struct ExFreeGuard424w {
    void* p;
    ~ExFreeGuard424w() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowInvalidArgument424w(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard424w g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowLogicError424w(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard424w g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// runtime_error-derived native tile error: vptr = *(0x140d08200) + 0x10,
// typeinfo *(0x140d06950), destructor 0x1406c76b0.
[[noreturn]] void ThrowNativeTileError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard424w g{ex};
    sub_140abd5c0(ex, msg);
    g.p = nullptr;
    *static_cast<char**>(ex) = GB_G(char*, 0x140d08200) + 0x10;
    sub_140af2760(ex, GB_G(void*, 0x140d06950), reinterpret_cast<void*>(&sub_1406c76b0));
}

inline TileNode* AsNode(RbNode* n) { return reinterpret_cast<TileNode*>(n); }

inline void DisposeInline(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Destroy the value of an erased node and free it (inlined ~pair + deallocate).
inline void DropNode(RbNode* n) {
    TileNode* t = AsNode(n);
    DisposeInline(&t->value.spec.collider);
    DisposeInline(&t->value.name);
    sub_140af1ff0(t, 0x150);
}

// lower_bound on the key; returns the header when the key is not present.
inline RbNode* FindKey(TileWorld* w, std::uint64_t key) {
    RbNode* header = &w->header;
    RbNode* x = header->parent;
    RbNode* y = header;
    while (x != nullptr) {
        RbNode* l = x->left;
        RbNode* r = x->right;
        if (AsNode(x)->key < key) {
            x = r;
        } else {
            y = x;
            x = l;
        }
    }
    if (y == header || key < AsNode(y)->key) return header;
    return y;
}

inline bool NameEquals(const Str* a, const Str* b) {
    std::uint64_t n = a->n;
    if (n != b->n) return false;
    if (n == 0) return true;
    return sub_1409e1468(a->p, b->p, n) == 0;
}

// Erase every record whose parent key is set but no longer present.
void PruneOrphans(TileWorld* w) {
    RbNode* header = &w->header;
    RbNode* c = header->left;
    while (c != header) {
        std::uint64_t parent = AsNode(c)->value.spec.parent;
        if (parent != 0) {
            RbNode* x = w->header.parent;
            if (x != nullptr) {
                RbNode* y = header;
                do {
                    RbNode* l = x->left;
                    RbNode* r = x->right;
                    if (AsNode(x)->key < parent) {
                        x = r;
                    } else {
                        y = x;
                        x = l;
                    }
                } while (x != nullptr);
                if (y != header && parent >= AsNode(y)->key) {
                    c = sub_140aec260(c);
                    continue;
                }
            }
            RbNode* next = sub_140aec260(c);
            RbNode* n = sub_140aec890(c, header);
            DropNode(n);
            c = next;
            --w->count;
            continue;
        }
        c = sub_140aec260(c);
    }
}

using SourceInvoker = bool (*)(void* functor, std::uint32_t* x, std::uint32_t* y, std::uint8_t* flag,
                               TileSourceResult* out);
using ItemInvoker = bool (*)(void* functor, std::uint32_t* item);

// std::function move-assign of *src into *dst (0x1406d8b00, inlined twice).
inline void MoveAssignFunction(StdFunction* dst, StdFunction* src) {
    FnManager m = src->manager;
    void* inv = src->invoker;
    StdFunction tmp;
    tmp.functor[0] = nullptr;
    tmp.functor[1] = nullptr;
    if (m != nullptr) {
        tmp.functor[0] = src->functor[0];
        tmp.functor[1] = src->functor[1];
        src->manager = nullptr;
        src->invoker = nullptr;
    }
    void* f0 = tmp.functor[0];
    void* f1 = tmp.functor[1];
    tmp.functor[0] = dst->functor[0];
    tmp.functor[1] = dst->functor[1];
    FnManager old = dst->manager;
    dst->functor[0] = f0;
    dst->functor[1] = f1;
    tmp.manager = old;
    dst->manager = m;
    tmp.invoker = dst->invoker;
    dst->invoker = inv;
    if (old != nullptr) old(&tmp, &tmp, 3);
}

}  // namespace

// 0x1406d88c0
std::uint64_t Field8_Get(const void* self) {
    return *reinterpret_cast<const std::uint64_t*>(static_cast<const char*>(self) + 8);
}

// 0x1406d88d0: resolve and validate the native source tile of a record (mode 2 skips).
TileSourceResult* TileWorld_ResolveSource(TileSourceResult* r, TileWorld* w, std::int32_t mode, const TileSpec* spec) {
    r->tile_id = 0;
    r->width = 0;
    r->height = 0;
    if (mode == 2) return r;
    if (w->source_resolver.manager == nullptr || w->item_exists.manager == nullptr)
        ThrowNativeTileError(GB_GP(const char, 0x140c9c620));  // "native tile source resolver is unavailable"
    std::uint32_t item = spec->item;
    if (!reinterpret_cast<ItemInvoker>(w->item_exists.invoker)(&w->item_exists, &item))
        // "render item does not exist in native item definitions"
        ThrowInvalidArgument424w(GB_GP(const char, 0x140c9c650));
    std::uint8_t flag = spec->flag_08;
    std::uint32_t y = spec->y;
    std::uint32_t x = spec->x;
    if (w->source_resolver.manager == nullptr) sub_140b99cb0();
    bool ok = reinterpret_cast<SourceInvoker>(w->source_resolver.invoker)(&w->source_resolver, &x, &y, &flag, r);
    const char* removed = GB_GP(const char, 0x140c9c6c0);  // "native source tile was removed or replaced"
    std::uint32_t width = r->width;
    if (width == 0) ThrowNativeTileError(removed);
    std::uint32_t height = r->height;
    if (height == 0) ThrowNativeTileError(removed);
    if (spec->x >= width || spec->y >= height)
        // "source tile coordinate is outside active native map"
        ThrowInvalidArgument424w(GB_GP(const char, 0x140c9c688));
    if (!ok) ThrowNativeTileError(removed);
    std::uint32_t id = r->tile_id;
    if (id == 0) ThrowNativeTileError(removed);
    std::uint32_t want = spec->tile_id;
    if (id != want && want != 0) ThrowNativeTileError(removed);
    if (mode != 1) return r;
    if (id != spec->item) ThrowNativeTileError(removed);
    double scale = GB_G(double, 0x140c9cde8);  // 32.0
    double ex = spec->size_x + spec->pos_x;
    if (ex > static_cast<double>(width) * scale)
        ThrowInvalidArgument424w(GB_GP(const char, 0x140c9c6f0));  // "platform geometry must fit the native world"
    double ey = spec->size_y + spec->pos_y;
    if (ey > static_cast<double>(height) * scale)
        ThrowInvalidArgument424w(GB_GP(const char, 0x140c9c6f0));
    return r;
}

// 0x1406d8b00: replace the source resolver and item check functions.
void TileWorld_SetResolvers(TileWorld** self, StdFunction* resolver, StdFunction* item_exists) {
    TileWorld* w = *self;
    if (w->count != 0)
        // "retire tile resources before replacing native source resolver"
        ThrowLogicError424w(GB_GP(const char, 0x140c9c720));
    MoveAssignFunction(&w->source_resolver, resolver);
    MoveAssignFunction(&(*self)->item_exists, item_exists);
}

// 0x1406d8c50: std::map<u64, TileRecord>::_M_erase
void TileMap_Erase(TileNode* x) {
    while (x != nullptr) {
        sub_1406d8c50(AsNode(x->rb.right));
        TileNode* left = AsNode(x->rb.left);
        DisposeInline(&x->value.spec.collider);
        DisposeInline(&x->value.name);
        sub_140af1ff0(x, 0x150);
        x = left;
    }
}

// 0x1406d9090: erase the record `key` when its name matches, then prune orphans.
bool TileWorld_EraseKey(TileWorld** self, const Str* name, std::uint64_t key) {
    TileWorld* w = *self;
    RbNode* header = &w->header;
    RbNode* n = FindKey(w, key);
    if (n == header) return false;
    if (!NameEquals(&AsNode(n)->value.name, name)) return false;
    RbNode* z = sub_140aec890(n, header);
    DropNode(z);
    --w->count;
    PruneOrphans(*self);
    return true;
}

// 0x1406d92b0: erase every record with this name and owner, then prune orphans.
void TileWorld_EraseOwner(TileWorld** self, const Str* name, std::uint64_t owner) {
    TileWorld* w = *self;
    RbNode* header = &w->header;
    RbNode* c = header->left;
    if (c == header) return;
    do {
        TileRecord* v = &AsNode(c)->value;
        if (NameEquals(&v->name, name) && v->owner == owner) {
            RbNode* next = sub_140aec260(c);
            RbNode* z = sub_140aec890(c, header);
            DropNode(z);
            c = next;
            --w->count;
        } else {
            c = sub_140aec260(c);
        }
    } while (c != header);
    PruneOrphans(*self);
}

// 0x1406d94a0: drop records of an old generation, with a missing parent or whose
// native source tile changed.
void TileWorld_DropStale(TileWorld** self) {
    TileWorld* w = *self;
    RbNode* header = &w->header;
    RbNode* c = header->left;
    while (c != header) {
        TileNode* t = AsNode(c);
        TileSourceResult res;
        res.height = 0;
        res.tile_id = 0;
        res.width = 0;
        bool keep = false;
        std::uint64_t gen = w->generation;
        if (gen != 0 && gen == t->value.generation) {
            std::uint64_t parent = t->value.spec.parent;
            bool parent_ok = true;
            if (parent != 0) {
                RbNode* x = w->header.parent;
                if (x == nullptr) {
                    parent_ok = false;
                } else {
                    RbNode* y = header;
                    do {
                        RbNode* l = x->left;
                        RbNode* r = x->right;
                        if (AsNode(x)->key >= parent) {
                            y = x;
                            x = l;
                        } else {
                            x = r;
                        }
                    } while (x != nullptr);
                    parent_ok = !(y == header || parent < AsNode(y)->key);
                }
            }
            if (parent_ok) {
                if (t->value.kind == 2) {
                    keep = true;
                } else if (w->source_resolver.manager != nullptr) {
                    std::uint32_t y = t->value.spec.y;
                    std::uint32_t x = t->value.spec.x;
                    std::uint8_t flag = t->value.spec.flag_08;
                    if (reinterpret_cast<SourceInvoker>(w->source_resolver.invoker)(&w->source_resolver, &x, &y,
                                                                                     &flag, &res) &&
                        t->value.source_tile == res.tile_id) {
                        keep = true;
                    }
                }
            }
        }
        if (keep) {
            c = sub_140aec260(c);
            continue;
        }
        RbNode* next = sub_140aec260(c);
        RbNode* z = sub_140aec890(c, header);
        DropNode(z);
        c = next;
        --w->count;
    }
}

// 0x1406d9640: set generation and clock; moving platforms are interpolated.
void TileWorld_Advance(TileWorld** self, std::int64_t generation, std::uint64_t clock) {
    TileWorld* w = *self;
    if (generation < 0)
        ThrowInvalidArgument424w(GB_GP(const char, 0x140c9c760));  // "tile world generation must fit signed64"
    if (w->generation != static_cast<std::uint64_t>(generation)) {
        TileNode* x = AsNode(w->header.parent);
        while (x != nullptr) {
            sub_1406d8c50(AsNode(x->rb.right));
            TileNode* left = AsNode(x->rb.left);
            DisposeInline(&x->value.spec.collider);
            DisposeInline(&x->value.name);
            sub_140af1ff0(x, 0x150);
            x = left;
        }
        w->generation = static_cast<std::uint64_t>(generation);
        w->header.parent = nullptr;
        w->header.left = &w->header;
        w->header.right = &w->header;
        w->count = 0;
        w->clock = clock;
        return;
    }
    std::uint64_t old = w->clock;
    if (clock < old)
        ThrowInvalidArgument424w(GB_GP(const char, 0x140c9c788));  // "tile world clock decreased"
    if (clock != old) {
        RbNode* header = &w->header;
        RbNode* first = header->left;
        if (first == header) {
            w->clock = clock;
        } else {
            RbNode* s = first;
            do {
                TileRecord* v = &AsNode(s)->value;
                std::memcpy(v->prev, &v->spec.pos_x, 16);
                s = sub_140aec260(s);
            } while (s != header);
            w->clock = clock;
            double one = GB_G(double, 0x140c9ce00);  // 1.0
            RbNode* b = first;
            do {
                TileRecord* v = &AsNode(b)->value;
                if (v->kind == 1) {
                    std::uint32_t dur = v->spec.duration;
                    double t = one;
                    if (dur != 0) {
                        std::uint64_t d = clock - v->start;
                        double dd = static_cast<double>(d);
                        double q = dd / static_cast<double>(dur);
                        t = (q < one) ? q : one;  // minsd
                    }
                    double fx = v->from[0];
                    double fy = v->from[1];
                    double rx = v->to[0] - fx;
                    double ry = v->to[1] - fy;
                    rx = rx * t;
                    ry = ry * t;
                    v->spec.pos_x = rx + fx;
                    v->spec.pos_y = ry + fy;
                }
                b = sub_140aec260(b);
            } while (s != b);
        }
    }
    sub_1406d94a0(self);
}

// 0x1406d98c0: copy the record `key` (name must match) into *out (0xf8 bytes).
bool TileWorld_Get(TileWorld** self, const Str* name, std::uint64_t key, TileRecord* out) {
    sub_1406d94a0(self);
    TileWorld* w = *self;
    RbNode* n = FindKey(w, key);
    if (n == &w->header) return false;
    TileRecord* v = &AsNode(n)->value;
    if (!NameEquals(&v->name, name)) return false;
    out->value_00 = v->value_00;
    out->owner = v->owner;
    out->generation = v->generation;
    sub_140ad2440(&out->name, &v->name);
    out->kind = v->kind;
    out->spec.x = v->spec.x;
    out->spec.y = v->spec.y;
    out->spec.flag_08 = v->spec.flag_08;
    out->spec.flag_09 = v->spec.flag_09;
    out->spec.flag_0a = v->spec.flag_0a;
    out->spec.flag_0b = v->spec.flag_0b;
    out->spec.flag_0c = v->spec.flag_0c;
    out->spec.parent = v->spec.parent;
    out->spec.item = v->spec.item;
    out->spec.tile_id = v->spec.tile_id;
    out->spec.value_20 = v->spec.value_20;
    out->spec.value_24 = v->spec.value_24;
    out->spec.value_28 = v->spec.value_28;
    out->spec.value_30 = v->spec.value_30;
    out->spec.value_38 = v->spec.value_38;
    out->spec.value_40 = v->spec.value_40;
    out->spec.value_48 = v->spec.value_48;
    out->spec.pos_x = v->spec.pos_x;
    out->spec.pos_y = v->spec.pos_y;
    out->spec.size_x = v->spec.size_x;
    out->spec.size_y = v->spec.size_y;
    out->spec.value_70 = v->spec.value_70;
    out->spec.value_78 = v->spec.value_78;
    out->spec.duration = v->spec.duration;
    sub_140ad2440(&out->spec.collider, &v->spec.collider);
    out->prev[0] = v->prev[0];
    out->prev[1] = v->prev[1];
    return true;
}

namespace {

// Field copy shared by the update paths of 0x1406d9ae0 (all but x/y/flag_08/parent).
inline void CopySpecBody(TileSpec* d, const TileSpec* s) {
    d->flag_09 = s->flag_09;
    d->flag_0a = s->flag_0a;
    d->flag_0b = s->flag_0b;
    d->flag_0c = s->flag_0c;
    d->item = s->item;
    d->tile_id = s->tile_id;
    d->value_20 = s->value_20;
    d->value_24 = s->value_24;
    d->value_28 = s->value_28;
    d->value_30 = s->value_30;
    d->value_38 = s->value_38;
    d->value_40 = s->value_40;
    d->value_48 = s->value_48;
    d->pos_x = s->pos_x;
    d->pos_y = s->pos_y;
    d->size_x = s->size_x;
    d->size_y = s->size_y;
    d->value_70 = s->value_70;
    d->value_78 = s->value_78;
    d->duration = s->duration;
}

}  // namespace

// 0x1406d9ae0: update the record `key` (name must match) from *spec.
bool TileWorld_Update(TileWorld** self, const Str* name, std::uint64_t key, TileSpec* spec) {
    sub_1406d94a0(self);
    TileWorld* w = *self;
    RbNode* n = FindKey(w, key);
    if (n == &w->header) return false;
    TileRecord* v = &AsNode(n)->value;
    if (!NameEquals(&v->name, name)) return false;
    sub_1406c9050(v->kind, spec);
    TileSourceResult tmp;
    sub_1406d88d0(&tmp, w, v->kind, spec);
    // "tile source and platform collider identity are immutable"
    const char* immutable = GB_GP(const char, 0x140c9c7a8);
    std::uint32_t x = spec->x;
    if (x != v->spec.x || spec->y != v->spec.y) ThrowInvalidArgument424w(immutable);
    std::uint8_t flag = spec->flag_08;
    if (flag != v->spec.flag_08 || spec->tile_id != v->spec.tile_id || spec->flag_0a != v->spec.flag_0a)
        ThrowInvalidArgument424w(immutable);
    std::uint64_t parent = spec->parent;
    if (parent != v->spec.parent) ThrowInvalidArgument424w(immutable);
    if (v->kind != 1) {
        CopySpecBody(&v->spec, spec);
        sub_140ad2440(&v->spec.collider, &spec->collider);
        return true;
    }
    if (spec->item != v->spec.item) ThrowInvalidArgument424w(immutable);
    if (!(spec->size_x == v->spec.size_x)) ThrowInvalidArgument424w(immutable);
    if (!(spec->size_y == v->spec.size_y)) ThrowInvalidArgument424w(immutable);
    std::uint64_t cn = spec->collider.n;
    if (cn != v->spec.collider.n) ThrowInvalidArgument424w(immutable);
    if (cn != 0 && sub_1409e1468(spec->collider.p, v->spec.collider.p, cn) != 0) ThrowInvalidArgument424w(immutable);
    if (v->spec.flag_0b != spec->flag_0b || v->spec.flag_0c != spec->flag_0c) ThrowInvalidArgument424w(immutable);
    double cur_x = v->spec.pos_x;
    double cur_y = v->spec.pos_y;
    double dx = spec->pos_x - cur_x;
    double dy = spec->pos_y - cur_y;
    double dist = hypot(dx, dy);
    double eps = GB_G(double, 0x140c9cdf0);  // 1e-06
    if (dist > eps) {
        std::uint32_t dur = spec->duration;
        // "platform motion needs positive duration and speed at most 256 pixels/second"
        const char* motion = GB_GP(const char, 0x140c9c7e8);
        if (dur == 0) ThrowInvalidArgument424w(motion);
        double lim = static_cast<double>(dur) * GB_G(double, 0x140c9cdf8);  // 0.256
        lim = lim + eps;
        if (dist > lim) ThrowInvalidArgument424w(motion);
        std::uint64_t now = w->clock;
        v->from[0] = cur_x;
        v->from[1] = cur_y;
        v->to[0] = spec->pos_x;
        v->to[1] = spec->pos_y;
        v->spec.x = x;
        v->start = now;
        v->spec.y = spec->y;
        v->spec.flag_08 = flag;
        v->spec.parent = spec->parent;
        CopySpecBody(&v->spec, spec);
        sub_140ad2440(&v->spec.collider, &spec->collider);
        v->spec.pos_x = v->from[0];
        v->spec.pos_y = v->from[1];
        return true;
    }
    v->spec.x = x;
    std::uint32_t saved_duration = v->spec.duration;
    v->spec.flag_08 = flag;
    v->spec.y = spec->y;
    v->spec.parent = parent;
    CopySpecBody(&v->spec, spec);
    sub_140ad2440(&v->spec.collider, &spec->collider);
    v->spec.duration = saved_duration;
    return true;
}

// 0x1406da0b0: erase records at tile (x, y) that have flag_0a set, then prune orphans.
void TileWorld_EraseAt(TileWorld** self, std::int32_t x, std::int32_t y) {
    TileWorld* w = *self;
    RbNode* header = &w->header;
    RbNode* c = header->left;
    if (c == header) return;
    do {
        std::uint8_t f = AsNode(c)->value.spec.flag_0a;
        RbNode* s = c;
        c = sub_140aec260(c);
        if (f != 0 && static_cast<std::int32_t>(AsNode(s)->value.spec.x) == x &&
            static_cast<std::int32_t>(AsNode(s)->value.spec.y) == y) {
            RbNode* z = sub_140aec890(s, header);
            DropNode(z);
            --w->count;
        }
    } while (header != c);
    PruneOrphans(*self);
}

}  // namespace gt::world

GB_HOOK(0x1406d88c0, gt::world::Field8_Get)
GB_HOOK(0x1406d88d0, gt::world::TileWorld_ResolveSource)
GB_HOOK(0x1406d8b00, gt::world::TileWorld_SetResolvers)
GB_HOOK(0x1406d8c50, gt::world::TileMap_Erase)
GB_HOOK(0x1406d9090, gt::world::TileWorld_EraseKey)
GB_HOOK(0x1406d92b0, gt::world::TileWorld_EraseOwner)
GB_HOOK(0x1406d94a0, gt::world::TileWorld_DropStale)
GB_HOOK(0x1406d9640, gt::world::TileWorld_Advance)
GB_HOOK(0x1406d98c0, gt::world::TileWorld_Get)
GB_HOOK(0x1406d9ae0, gt::world::TileWorld_Update)
GB_HOOK(0x1406da0b0, gt::world::TileWorld_EraseAt)
