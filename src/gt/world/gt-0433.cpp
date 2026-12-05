// Batch gt-0433 (work/batches.json index 432): gt-app functions at
// 0x1406ff6c0 .. 0x1407092c0.
//
// Pre-conversion pass. Translated from text/chunks/1406ff6c0.asm with the
// ida-full Hex-Rays output as a hint. These functions belong to the replica
// watch / pull machinery (event name "gt.replica.watch", payload keys "view",
// "reset", "active", "generation", "name", "scope"); payloads are
// gt::lua::Value objects (std::variant, index byte at +0x30).
//
// Converted here:
//   0x140706fa0  emit the "gt.replica.watch" event through the std::function at +0x130
//   0x140707710  build the Value map { generation, name [, scope] }
//   0x140707be0  poll the next replica message (alternating pull callback / queue)
//   0x140708280  replica session destructor
//
// Not converted in this pass (deferred, see manifest): 0x1406ff6c0,
// 0x1407017a0 (8.4 KB / 19.8 KB client Lua scripting bodies),
// 0x1407064f0, 0x140708680, 0x1407092c0 (2.2 .. 3.1 KB bodies with local
// std::function lambdas / shared_ptr captures and many Hex-Rays warnings).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_432_types.hpp"

using gt::b432::DequeIter432;
using gt::b432::OptReplicaMsg432;
using gt::b432::RbNode432;
using gt::b432::ReplicaDeque432;
using gt::b432::ReplicaEvent432;
using gt::b432::ReplicaHost432;
using gt::b432::ReplicaKey432;
using gt::b432::ReplicaMsg432;
using gt::b432::ReplicaSession432;
using gt::b432::Str432;
using gt::b432::StrValuePair432;
using gt::b432::StrValuePairList432;
using gt::b432::Value432;
using gt::b432::ValueMap432;

extern "C" {
// runtime (bound to the original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                          // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);    // string::_M_create
void sub_1400883a0(void* str, const char* src, std::uint64_t len);        // string::_M_construct
void sub_140ad27c0(void* dst, void* src);                                 // string(string&&)
void* sub_140ad3540(void* dst, void* src);                                // string::operator=(string&&)
void sub_1400057b0(void* ctrl);                                           // _Sp_counted_base::_M_release
[[noreturn]] void sub_140b99cb0();                                        // std::__throw_bad_function_call

// gt::lua::Value helpers
void sub_140633600(void* v);                                              // Value: destroy active alternative
void sub_140633200(void* dst, void* src);                                 // Value: move-construct alternative
void sub_140633530(void* vec);                                            // vector<Value>::~vector
void sub_1406336a0(void* root);                                           // map<string, Value>::_M_erase
void sub_140632e20(void* pair, const char* key, void* value);             // pair<const string, Value>(const char*, Value&&)
void sub_1406348f0(void* map, void* il);                                  // map<string, Value>(initializer_list)
void sub_1406c8900(void* map, const char* key, void* value);              // map insert ("scope")
void sub_1406f4190(void* visitor, void* src);                             // Value move-assign visitor
void sub_140b811e0(void* ev);                                             // ReplicaEvent432 destructor
void sub_140b81cb0(void* msg);                                            // ReplicaMsg432 destructor

// original code
std::uint32_t sub_1407064f0(void* host, void* session);
void sub_1406f51f0(void* opt, std::uint64_t arg);
std::uint8_t sub_1408fa370(void* client, std::uint64_t tail_78);
void sub_140938f90(void* client, void* name_view, void* value, void* tail);
void sub_140933030(void* p);
void sub_1409335e0(void* p);                                              // destructor of the 0x868-byte object
std::uint64_t sub_14062e910(void* self);                                  // base part destructor
}

namespace gt::world {

namespace {

inline bool StrIsLocal(const Str432* s) { return s->p == s->buf; }

// Inline std::string destructor.
inline void StrDispose(Str432* s) {
    if (!StrIsLocal(s)) sub_140af1ff0(s->p, s->cap + 1);
}

// Inline gt::lua::Value destructor.
inline void ValueDispose(Value432* v) {
    if (v->index != 0xff) sub_140633600(v);
}

// Inline ~pair<const std::string, Value>.
inline void PairDispose(StrValuePair432* pr) {
    ValueDispose(&pr->value);
    StrDispose(&pr->key);
}

// Inline destructor of one queued replica message (variant visit + string).
inline void MsgDispose(ReplicaMsg432* m) {
    std::int64_t idx = static_cast<std::int8_t>(m->value.index);
    if (static_cast<std::uint8_t>(idx) != 0xff && static_cast<std::uint64_t>(idx) > 3) {
        if (idx == 5) {
            sub_140633530(&m->value);
        } else if (idx == 6) {
            sub_1406336a0(m->value.map.header.parent);
        } else {
            Str432* s = &m->value.str;
            if (s->p != reinterpret_cast<char*>(&m->value.storage[0x10]))
                sub_140af1ff0(s->p, s->cap + 1);
        }
    }
    StrDispose(&m->name);
}

// std::map move: steal the tree of src into the (uninitialised) header of dst.
inline void MapMoveConstruct(ValueMap432* dst, ValueMap432* src) {
    RbNode432* root = src->header.parent;
    if (root != nullptr) {
        dst->header.color = src->header.color;
        dst->header.parent = root;
        dst->header.left = src->header.left;
        dst->header.right = src->header.right;
        root->parent = &dst->header;
        dst->count = src->count;
        src->count = 0;
        src->header.right = &src->header;
        src->header.parent = nullptr;
        src->header.left = &src->header;
    } else {
        dst->header.color = 0;
        dst->header.parent = nullptr;
        dst->header.left = &dst->header;
        dst->header.right = &dst->header;
        dst->count = 0;
    }
}

// libstdc++ basic_string::operator=(basic_string&&) as inlined here.
inline void StrMoveAssign(Str432* dst, Str432* src) {
    if (StrIsLocal(dst)) {
        if (!StrIsLocal(src)) {
            dst->p = src->p;
            dst->len = src->len;
            dst->cap = src->cap;
            src->p = src->buf;
            src->p[0] = 0;
            return;
        }
    } else if (!StrIsLocal(src)) {
        char* old = dst->p;
        std::uint64_t old_cap = dst->cap;
        dst->p = src->p;
        dst->len = src->len;
        dst->cap = src->cap;
        if (old != nullptr) {
            src->p = old;
            src->cap = old_cap;
        } else {
            src->p = src->buf;
        }
        src->p[0] = 0;
        return;
    }
    std::uint64_t n = src->len;
    if (n != 0) {
        if (n == 1)
            dst->p[0] = src->p[0];
        else
            std::memcpy(dst->p, src->buf, n);
        n = src->len;
    }
    dst->p[n] = 0;
    dst->len = n;
    src->p[0] = 0;
}

}  // namespace

// 0x140706fa0: build a "gt.replica.watch" event with the payload
// { view = <view>, reset = false, active = false } and pass it, together with a
// copy of the 16-byte key, to the std::function at host+0x130. Any exception is
// swallowed after destroying the event.
void ReplicaEmitWatch(ReplicaHost432* host, const std::uint64_t key[2], std::int64_t view) {
    std::uint64_t key_copy0 = key[0];
    std::uint64_t key_copy1 = key[1];
    if (host->watch.manager == nullptr) return;

    ReplicaEvent432 ev;
    ev.name.p = ev.name.buf;
    ev.name.len = 0;
    ev.name.buf[0] = 0;
    ev.payload.index = 0;
    ev.value_00 = 0;
    ev.value_08 = 0;
    try {
        StrValuePair432 pairs[3];
        Str432* tmp = &pairs[0].key;   // the temporary string shares the slot of pairs[0]
        tmp->p = tmp->buf;
        std::uint64_t cap = 0x10;
        char* p = sub_140ad2550(tmp, &cap, 0);
        tmp->p = p;
        tmp->cap = cap;
        std::memcpy(p, GB_GP(const char, 0x140c9eb20), 16);   // "gt.replica.watch"
        std::uint64_t n = cap;
        tmp->p[n] = 0;
        tmp->len = n;
        StrMoveAssign(&ev.name, tmp);
        if (!StrIsLocal(tmp)) sub_140af1ff0(tmp->p, tmp->cap + 1);

        Value432 v_view;
        v_view.i64 = view;
        v_view.index = 2;
        Value432 v_reset;
        Value432 v_active;
        try {
            sub_140632e20(&pairs[0], GB_GP(const char, 0x140c9e9ab), &v_view);   // "view"
            int built = 1;
            try {
                std::memset(v_reset.storage, 0, sizeof(v_reset.storage));
                *reinterpret_cast<std::uint64_t*>(&v_reset.index) = 0;
                v_reset.index = 1;
                sub_140632e20(&pairs[1], GB_GP(const char, 0x140c9e9b0), &v_reset);  // "reset"
                built = 2;
                std::memset(v_active.storage, 0, sizeof(v_active.storage));
                *reinterpret_cast<std::uint64_t*>(&v_active.index) = 0;
                v_active.index = 1;
                sub_140632e20(&pairs[2], GB_GP(const char, 0x140c9e9b6), &v_active);  // "active"
                built = 3;

                ValueMap432 tmp_map;
                StrValuePairList432 il{pairs, 3};
                sub_1406348f0(&tmp_map, &il);

                Value432 mv;
                MapMoveConstruct(&mv.map, &tmp_map);
                mv.index = 6;
                if (ev.payload.index == 6) {
                    sub_1406336a0(ev.payload.map.header.parent);
                    ev.payload.map.count = 0;
                    ev.payload.map.header.right = &ev.payload.map.header;
                    ev.payload.map.header.parent = nullptr;
                    ev.payload.map.header.left = &ev.payload.map.header;
                    if (mv.map.header.parent != nullptr) MapMoveConstruct(&ev.payload.map, &mv.map);
                } else {
                    if (ev.payload.index != 0xff) sub_140633600(&ev.payload);
                    MapMoveConstruct(&ev.payload.map, &mv.map);
                    ev.payload.index = 6;
                }
                ValueDispose(&mv);
                sub_1406336a0(tmp_map.header.parent);
                for (StrValuePair432* it = pairs + 3; it != pairs;) {
                    --it;
                    PairDispose(it);
                }
            } catch (...) {
                for (StrValuePair432* it = pairs + built; it != pairs;) {
                    --it;
                    PairDispose(it);
                }
                throw;
            }
        } catch (...) {
            ValueDispose(&v_active);
            ValueDispose(&v_reset);
            ValueDispose(&v_view);
            throw;
        }
        ValueDispose(&v_active);
        ValueDispose(&v_reset);
        ValueDispose(&v_view);

        std::uint64_t arg[2] = {key_copy0, key_copy1};
        if (host->watch.manager == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*, void*, void*)>(host->watch.invoker)(&host->watch, arg, &ev);
        ValueDispose(&ev.payload);
        StrDispose(&ev.name);
    } catch (...) {
        sub_140b811e0(&ev);
    }
}

// 0x140707710: Value(map{ {"generation", key.generation}, {"name", key.name} })
// plus {"scope", scope} when scope != 0.
Value432* ReplicaMakeKeyValue(Value432* out, const ReplicaKey432* key, std::int64_t scope) {
    Value432 v_gen;
    v_gen.i64 = key->generation;
    v_gen.index = 2;
    StrValuePair432 pairs[2];
    Value432 v_name;
    ValueMap432 tmp_map;
    try {
        sub_140632e20(&pairs[0], GB_GP(const char, 0x140c9e9a0), &v_gen);   // "generation"
        try {
            v_name.str.p = v_name.str.buf;
            sub_1400883a0(&v_name.str, key->name.p, key->name.len);
        } catch (...) {
            PairDispose(&pairs[0]);
            throw;
        }
        v_name.index = 4;
        // pair<const string, Value>("name", std::move(v_name)), inlined
        StrValuePair432* pr = &pairs[1];
        pr->key.p = pr->key.buf;
        std::memcpy(pr->key.buf, "name", 5);
        pr->key.len = 4;
        Str432* d = &pr->value.str;
        d->p = d->buf;
        std::uint64_t len = v_name.str.len;
        if (v_name.str.p == v_name.str.buf) {
            std::memcpy(d->buf, v_name.str.buf, len + 1);
        } else {
            d->p = v_name.str.p;
            d->cap = v_name.str.cap;
        }
        d->len = len;
        v_name.str.p = v_name.str.buf;
        v_name.str.buf[0] = 0;
        v_name.str.len = 0;
        pr->value.index = 4;
        try {
            StrValuePairList432 il{pairs, 2};
            sub_1406348f0(&tmp_map, &il);
        } catch (...) {
            PairDispose(&pairs[1]);
            PairDispose(&pairs[0]);
            ValueDispose(&v_name);
            throw;
        }
        for (StrValuePair432* it = pairs + 2; it != pairs;) {
            --it;
            PairDispose(it);
        }
        ValueDispose(&v_name);
    } catch (...) {
        ValueDispose(&v_gen);
        throw;
    }
    ValueDispose(&v_gen);

    if (scope != 0) {
        Value432 v_scope;
        v_scope.i64 = scope;
        v_scope.index = 2;
        try {
            sub_1406c8900(&tmp_map, GB_GP(const char, 0x140c9e9bd), &v_scope);   // "scope"
        } catch (...) {
            ValueDispose(&v_scope);
            sub_1406336a0(tmp_map.header.parent);
            throw;
        }
        ValueDispose(&v_scope);
    }
    MapMoveConstruct(&out->map, &tmp_map);
    out->index = 6;
    sub_1406336a0(nullptr);
    return out;
}

// 0x140707be0: fetch the next replica message, alternating between the pull
// callback (host+0x110) and the session queue, and deliver it to the client.
// The helper 0x1407064f0 runs before (or after) depending on the session's
// +0xf5 toggle.
std::uint32_t ReplicaPollNext(ReplicaHost432* host, ReplicaSession432* s, std::uint8_t* stats) {
    std::uint8_t first = s->toggle_f5;
    s->poll_count_1b0 += 1;
    s->toggle_f5 = static_cast<std::uint8_t>(first ^ 1);
    if (first != 0) {
        std::uint32_t r = sub_1407064f0(host, s);
        if (static_cast<std::uint8_t>(r) != 0) return r;
    }
    OptReplicaMsg432 opt;
    try {
        int round = 2;
        for (;;) {
            std::uint8_t from_pull = s->toggle_f4;
            std::memset(&opt, 0, sizeof(opt));
            s->toggle_f4 = static_cast<std::uint8_t>(from_pull ^ 1);
            std::uint8_t engaged;
            if (from_pull != 0) {
                if (host->pull.manager == nullptr) goto next_round;
                OptReplicaMsg432 res;
                std::uint64_t arg[2] = {s->value_08, s->value_00};
                reinterpret_cast<void (*)(void*, void*, void*)>(host->pull.invoker)(&res, &host->pull, arg);
                std::uint8_t res_engaged = res.engaged;
                if (opt.engaged != 0) {
                    if (res_engaged != 0) {
                        sub_140ad3540(&opt.msg.name, &res.msg.name);
                        void* visitor = &opt.msg.value;
                        sub_1406f4190(&visitor, &res.msg.value);
                        opt.msg.tail_58[0] = res.msg.tail_58[0];
                        opt.msg.tail_58[1] = res.msg.tail_58[1];
                        opt.msg.tail_78 = res.msg.tail_78;
                        opt.msg.tail_68[0] = res.msg.tail_68[0];
                        opt.msg.tail_68[1] = res.msg.tail_68[1];
                    } else {
                        opt.engaged = 0;
                        ValueDispose(&opt.msg.value);
                        StrDispose(&opt.msg.name);
                    }
                } else {
                    if (res_engaged == 0) goto next_round;
                    // move-construct the optional's string from res
                    std::uint64_t len = res.msg.name.len;
                    opt.msg.name.p = opt.msg.name.buf;
                    if (res.msg.name.p == res.msg.name.buf) {
                        std::uint32_t cnt = static_cast<std::uint32_t>(len + 1) & 0x3f;
                        for (std::uint32_t i = 0; i < cnt; ++i)
                            opt.msg.name.buf[i] = res.msg.name.buf[i];
                    } else {
                        opt.msg.name.p = res.msg.name.p;
                        opt.msg.name.cap = res.msg.name.cap;
                    }
                    opt.msg.name.len = len;
                    res.msg.name.p = res.msg.name.buf;
                    res.msg.name.buf[0] = 0;
                    res.msg.name.len = 0;
                    opt.msg.value.index = 0xff;
                    sub_140633200(&opt.msg.value, &res.msg.value);
                    opt.engaged = 1;
                    opt.msg.value.index = res.msg.value.index;
                    opt.msg.tail_58[0] = res.msg.tail_58[0];
                    opt.msg.tail_58[1] = res.msg.tail_58[1];
                    opt.msg.tail_78 = res.msg.tail_78;
                    opt.msg.tail_68[0] = res.msg.tail_68[0];
                    opt.msg.tail_68[1] = res.msg.tail_68[1];
                }
                if (res.engaged != 0) {
                    res.engaged = 0;
                    ValueDispose(&res.msg.value);
                    StrDispose(&res.msg.name);
                }
                engaged = opt.engaged;
            } else {
                ReplicaDeque432* q = &s->queue;
                ReplicaMsg432* e = q->start.cur;
                if (q->finish.cur == e) goto next_round;
                sub_140ad27c0(&opt.msg.name, &e->name);
                opt.msg.value.index = 0xff;
                sub_140633200(&opt.msg.value, &e->value);
                opt.msg.tail_58[0] = e->tail_58[0];
                opt.msg.tail_58[1] = e->tail_58[1];
                std::uint8_t idx = e->value.index;
                opt.msg.value.index = idx;
                opt.msg.tail_78 = e->tail_78;
                opt.engaged = 1;
                opt.msg.tail_68[0] = e->tail_68[0];
                opt.msg.tail_68[1] = e->tail_68[1];
                e = q->start.cur;
                if (e == q->start.last - 1) {
                    if (e->value.index != 0xff) sub_140633600(&e->value);
                    StrDispose(&e->name);
                    sub_140af1ff0(q->start.first, 0x200);
                    ReplicaMsg432** node = q->start.node + 1;
                    ReplicaMsg432* nf = *node;
                    q->start.node = node;
                    q->start.first = nf;
                    q->start.last = nf + 4;
                    q->start.cur = nf;
                } else {
                    if (e->value.index != 0xff) sub_140633600(&e->value);
                    StrDispose(&e->name);
                    q->start.cur += 1;
                }
                engaged = opt.engaged;
            }
            if (engaged == 0) goto next_round;
            sub_1406f51f0(&opt, host->value_30);
            {
                std::uint8_t r10;
                if (opt.msg.tail_78 == 0) {
                    r10 = opt.engaged;
                } else {
                    std::uint8_t ok = sub_1408fa370(*s->client_e8, opt.msg.tail_78);
                    r10 = opt.engaged;
                    if (ok == 0) {
                        if (r10 != 0) {
                            opt.engaged = 0;
                            ValueDispose(&opt.msg.value);
                            StrDispose(&opt.msg.name);
                        }
                        goto next_round;
                    }
                }
                if (r10 == 0) break;
                std::uint64_t name_view[2] = {opt.msg.name.len,
                                              reinterpret_cast<std::uint64_t>(opt.msg.name.p)};
                std::uint64_t tail[4] = {opt.msg.tail_58[0], opt.msg.tail_58[1], opt.msg.tail_68[0],
                                         opt.msg.tail_68[1]};
                sub_140938f90(s->client_e8, name_view, &opt.msg.value, tail);
                *reinterpret_cast<std::uint64_t*>(stats + 0x20) += 1;
                if (opt.engaged != 0) {
                    opt.engaged = 0;
                    ValueDispose(&opt.msg.value);
                    StrDispose(&opt.msg.name);
                }
                return r10;
            }
        next_round:
            if (round == 1) break;
            round = 1;
        }
    } catch (...) {
        if (opt.engaged != 0) {
            opt.engaged = 0;
            sub_140b81cb0(&opt);
        }
        throw;
    }
    if (first == 0) return sub_1407064f0(host, s);
    return 0;
}

// 0x140708280: replica session destructor (queue, optional strings, client
// box, shared_ptr), then the base part destructor 0x14062e910.
std::uint64_t ReplicaSession_Destroy(ReplicaSession432* s) {
    if (s->shared_ctrl_1c8 != nullptr) sub_1400057b0(s->shared_ctrl_1c8);

    ReplicaDeque432* q = &s->queue;
    ReplicaMsg432* finish_cur = q->finish.cur;
    ReplicaMsg432** finish_node = q->finish.node;
    ReplicaMsg432* finish_first = q->finish.first;
    ReplicaMsg432* start_cur = q->start.cur;
    ReplicaMsg432* start_last = q->start.last;
    ReplicaMsg432** start_node = q->start.node;

    bool partial = true;
    if (start_node + 1 < finish_node) {
        for (ReplicaMsg432** n = start_node + 1; n < finish_node; ++n) {
            ReplicaMsg432* e = *n;
            ReplicaMsg432* end = e + 4;
            do {
                std::int64_t idx = static_cast<std::int8_t>(e->value.index);
                if (static_cast<std::uint8_t>(idx) != 0xff && static_cast<std::uint64_t>(idx) > 3) {
                    if (idx == 5) {
                        // inlined vector<Value>::~vector
                        Value432* vb = reinterpret_cast<Value432*>(e->value.str.p);
                        Value432* ve = *reinterpret_cast<Value432**>(&e->value.storage[0x08]);
                        for (Value432* it = vb; ve != it; ++it) {
                            if (it->index != 0xff) sub_140633600(it);
                        }
                        Value432* vb2 = reinterpret_cast<Value432*>(e->value.str.p);
                        if (vb2 != nullptr)
                            sub_140af1ff0(vb2, *reinterpret_cast<std::uint64_t*>(&e->value.storage[0x10]) -
                                                   reinterpret_cast<std::uint64_t>(vb2));
                    } else if (idx == 6) {
                        sub_1406336a0(e->value.map.header.parent);
                    } else {
                        Str432* vs = &e->value.str;
                        if (vs->p != reinterpret_cast<char*>(&e->value.storage[0x10]))
                            sub_140af1ff0(vs->p, vs->cap + 1);
                    }
                }
                StrDispose(&e->name);
                ++e;
            } while (e != end);
        }
    } else if (finish_node == start_node) {
        for (ReplicaMsg432* e = start_cur; finish_cur != e; ++e) {
            if (e->value.index != 0xff) sub_140633600(&e->value);
            StrDispose(&e->name);
        }
        partial = false;
    }
    if (partial) {
        for (ReplicaMsg432* e = start_cur; start_last != e; ++e) MsgDispose(e);
        for (ReplicaMsg432* e = finish_first; finish_cur != e; ++e) MsgDispose(e);
    }

    if (q->map != nullptr) {
        ReplicaMsg432** n = q->start.node;
        ReplicaMsg432** stop = q->finish.node + 1;
        for (; n < stop; ++n) sub_140af1ff0(*n, 0x200);
        sub_140af1ff0(q->map, q->map_size * 8);
    }
    if (s->opt_str_138_set != 0) StrDispose(&s->opt_str_138);
    if (s->opt_str_108_set != 0) StrDispose(&s->opt_str_108);
    void** box = s->client_e8;
    if (box != nullptr) {
        sub_140933030(*box);
        void* obj = *box;
        if (obj != nullptr) {
            sub_1409335e0(obj);
            sub_140af1ff0(obj, 0x868);
        }
        sub_140af1ff0(box, 8);
    }
    return sub_14062e910(s);
}

}  // namespace gt::world

GB_HOOK(0x140706fa0, gt::world::ReplicaEmitWatch)
GB_HOOK(0x140707710, gt::world::ReplicaMakeKeyValue)
GB_HOOK(0x140707be0, gt::world::ReplicaPollNext)
GB_HOOK(0x140708280, gt::world::ReplicaSession_Destroy)
