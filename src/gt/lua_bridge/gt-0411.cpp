// Batch gt-0411 (work/batches.json index 410): gt-app functions at
// 0x14067dfe0..0x1406876d0 around the client Lua UI / world-projection
// bindings (gt::lua::MakeClientLuaUIBindings, names from the RTTI typeinfo
// of the lambdas whose std::function managers live here).
// Translated from rebuild-asm/text/chunks/14067dfe0.asm; Hex-Rays (ida-full)
// only as a hint.
//
// Converted here:
//   0x14067dfe0  store native Lua world/player projection snapshot (validated)
//   0x14067e270  _Rb_tree::_M_erase, node 0x1a8 (7 strings)
//   0x14067e3a0  _Rb_tree::_M_erase, node 0x1c0 (string + sub_1403d7940 member)
//   0x14067e6e0  _Rb_tree::_M_erase, node 0x50 (string key)
//   0x14067e9c0  map<string,...>::find(string_view)
//   0x14067f4d0  deque<{string,string,...}> (elem 0x60) _M_destroy_data_aux
//   0x14067fef0  map<u64,...>::_M_get_insert_hint_unique_pos
//   0x1406801d0  map<string,...>::_M_get_insert_unique_pos(string_view)
//   0x140682680  split(string, char) -> vector<string>
//   0x1406827f0  {int, string, string, string, int} constructor
//   0x140682870  reject client UI fields not in the allowed list
//   0x140682970  client UI field lookup ("missing client UI field: ")
//   0x1406864b0  forwarder into 0x140683260
//   0x140686f20  std::function manager, UI lambda(string_view,u64,Value const&) [sp, string]
//   0x140687060  std::function manager, UI lambda(u64)                         [sp, string]
//   0x1406871a0  std::function manager, UI lambda()                            [sp, string]
//   0x1406872e0  _Rb_tree::_M_erase, node 0x70 (two strings)
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_410_types.hpp"

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* ex);                                    // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor); // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                 // std::invalid_argument(const char*)
void sub_140ac60b0(void* self, const void* str);                 // std::invalid_argument(const string&)
void sub_140ac61e0(void* self);                                  // std::invalid_argument::~invalid_argument
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);           // std::__throw_out_of_range_fmt
void sub_140acf650(void* str);                                   // string::_M_dispose
void sub_140ad2440(void* str, const void* src);                  // string::_M_assign(const string&)
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_1400883a0(void* str, const char* src, std::uint64_t len);          // string::_M_construct
std::uint64_t sub_140a3ad40(const void* str, char c, std::uint64_t pos);    // string::find(char, pos)
void* sub_140085a30(void* out, const char* lhs, const void* rhs);           // operator+(const char*, const string&)
void* sub_140aec1b0(void* node);                                 // _Rb_tree_decrement
void* sub_140aec260(void* node);                                 // _Rb_tree_increment
void sub_1400057b0(void* ctrl);                                  // _Sp_counted_base::_M_release
int gb410_memcmp(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");  // import thunk
void* gb410_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");      // import thunk

// original code
void sub_1403d7940(void* obj);
void sub_14015d8b0(void* vec, void* str);       // vector<string>::emplace_back(string&&)
void sub_1400776c0(void* vec);                  // vector<string>::~vector
void sub_1400ab650(void* rec);                  // destructor of the 0x1406827f0 record
void* sub_140666100(void* map, const char* key, std::uint64_t len);  // map<string,...>::find
void sub_140683260(void* result, std::uint64_t a2, std::uint64_t a3, void* a4, std::uint64_t a5,
                   std::uint64_t a6);
}

namespace gt::lua_bridge {

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;
using b410::ClosureSpStr;
using b410::DequeIter;
using b410::ProjectionSnapshot;
using b410::RbNode;
using b410::RbPair;
using b410::RbTree;
using b410::StrRep;
using b410::StrView;
using b410::StrViewSpan;
using b410::UiFieldRecord;

template <class T>
inline T& F(const void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

inline void* ExTypeinfo() { return GB_G(void*, 0x140d06aa0); }
inline void* ExDtor() { return reinterpret_cast<void*>(&sub_140ac61e0); }

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

struct StrDisposeGuard {
    StrRep* s;
    ~StrDisposeGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

// throw std::invalid_argument(msg)  (const char* constructor)
[[noreturn]] void ThrowInvalid(const char* msg) {
    void* ex = sub_140af2120(0x10);
    {
        ExFreeGuard g{ex};
        sub_140ac6080(ex, msg);
        g.p = nullptr;
    }
    sub_140af2760(ex, ExTypeinfo(), ExDtor());
}

// throw std::invalid_argument(prefix + key)
[[noreturn]] void ThrowInvalidConcat(const char* prefix, const void* key) {
    void* ex = sub_140af2120(0x10);
    {
        ExFreeGuard g{ex};
        StrRep tmp;
        sub_140085a30(&tmp, prefix, key);
        {
            StrDisposeGuard tg{&tmp};
            sub_140ac60b0(ex, &tmp);
        }  // normal path also calls _M_dispose
        g.p = nullptr;
    }
    sub_140af2760(ex, ExTypeinfo(), ExDtor());
}

inline void StrFree(StrRep* s) {
    if (s->ptr_00 != s->buf_10) sub_140af1ff0(s->ptr_00, s->cap_10 + 1);
}
inline void StrFreeAt(void* node, u64 off) { StrFree(&F<StrRep>(node, off)); }

// basic_string::compare-style three-way result of (a, alen) vs (b, blen):
// memcmp on the common prefix, then the length difference clamped to int.
inline int Cmp3(const char* a, u64 alen, const char* b, u64 blen) {
    u64 n = blen;
    if (alen <= blen) n = alen;  // cmova/cmovna: min
    if (n != 0) {
        int r = gb410_memcmp(a, b, n);
        if (r != 0) return r;
    }
    i64 d = static_cast<i64>(alen - blen);
    if (d > 0x7fffffffll) return 1;
    if (d < -0x80000000ll) return -1;
    return static_cast<int>(d);
}

inline const char* KeyPtr(const RbNode* n) { return F<const char*>(n, 0x20); }
inline u64 KeyLen(const RbNode* n) { return F<u64>(n, 0x28); }

// shared_ptr copy: lock xadd +1 on use_count, ud2 when the old count was INT_MAX.
inline void AddRef(u64 ctrl) {
    if (ctrl != 0) {
        std::int32_t old = __atomic_fetch_add(reinterpret_cast<std::int32_t*>(ctrl + 8), 1, __ATOMIC_ACQ_REL);
        if (old == 0x7fffffff) __builtin_trap();
    }
}

struct SpStrCloneGuard {
    ClosureSpStr* c;
    ~SpStrCloneGuard() {
        if (c != nullptr) {
            if (c->sp_00.hi_08 != 0) sub_1400057b0(reinterpret_cast<void*>(c->sp_00.hi_08));
            sub_140af1ff0(c, 0x30);
        }
    }
};

u64 ManagerSpStr(void** dest, void* const* src, int op, const void* ti) {
    switch (op) {
    case 0:
        *dest = const_cast<void*>(ti);
        return 0;
    case 1:
        *dest = *src;
        return 0;
    case 2: {
        const ClosureSpStr* from = static_cast<const ClosureSpStr*>(*src);
        ClosureSpStr* c = static_cast<ClosureSpStr*>(sub_140af2030(0x30));
        c->sp_00 = from->sp_00;
        AddRef(c->sp_00.hi_08);
        u64 n = from->str_10.len_08;
        c->str_10.ptr_00 = c->str_10.buf_10;
        SpStrCloneGuard g{c};
        sub_1400883a0(&c->str_10, from->str_10.ptr_00, n);
        g.c = nullptr;
        *dest = c;
        return 0;
    }
    default:
        break;
    }
    if (op == 3) {
        ClosureSpStr* c = static_cast<ClosureSpStr*>(*dest);
        if (c != nullptr) {
            sub_140acf650(&c->str_10);
            if (c->sp_00.hi_08 != 0) sub_1400057b0(reinterpret_cast<void*>(c->sp_00.hi_08));
            sub_140af1ff0(c, 0x30);
        }
    }
    return 0;
}

inline double Abs(double v) { return __builtin_fabs(v); }

}  // namespace

// 0x14067dfe0: validate a native Lua world projection snapshot and store it
// into the object at *holder (+0x198..+0x1e7).  NaN/inf fail the
// `ucomisd DBL_MAX, |v|; jc` checks.
void* StoreWorldProjection(void** holder, const ProjectionSnapshot* s) {
    const double kMax = GB_G(double, 0x140c97a30);    // DBL_MAX
    const double kCoord = GB_G(double, 0x140c97a38);  // 1e9
    u8 valid = 0;
    i64 count = 0;
    double x = 0.0, y = 0.0, z = 1.0;
    u8 has_player = 0;
    double px = 0.0, py = 0.0, pw = 0.0, ph = 0.0;
    if (s->valid_00 != 0) {
        count = s->count_08;
        x = s->x_10;
        y = s->y_18;
        double ax = Abs(x);
        double ay = Abs(y);
        bool bad = count <= 0 || !(kMax >= ax) || !(kMax >= ay) || ax > kCoord || ay > kCoord;
        if (!bad) {
            z = s->z_20;
            bad = !(kMax >= Abs(z)) || GB_G(double, 0x140c97a40) > z || z > GB_G(double, 0x140c97a48);
        }
        if (bad) {
            ThrowInvalid(GB_GP(const char, 0x140c971b0));  // "native Lua world projection snapshot is invalid"
        }
        px = s->player_x_30;
        if (s->has_player_28 != 0) {
            double apx = Abs(px);
            double apy = Abs(s->player_y_38);
            bool pbad = !(kMax >= apx) || !(kMax >= apy) || apx > kCoord || apy > kCoord;
            if (!pbad) {
                double w = s->player_w_40;
                double h = s->player_h_48;
                const double kSize = GB_G(double, 0x140c97a50);  // 1048576
                pbad = !(kMax >= Abs(w)) || !(kMax >= Abs(h)) || !(0.0 < w) || !(0.0 < h) || w > kSize ||
                       h > kSize;
            }
            if (pbad) {
                ThrowInvalid(GB_GP(const char, 0x140c971e0));  // "native Lua player projection bounds are invalid"
            }
        }
        py = s->player_y_38;
        pw = s->player_w_40;
        ph = s->player_h_48;
        valid = s->valid_00;
        has_player = s->has_player_28;
        if (has_player == 0) {
            px = 0.0;
            py = 0.0;
            pw = 0.0;
            ph = 0.0;
        }
    } else {
        x = 0.0;
        y = 0.0;
    }
    char* o = static_cast<char*>(*holder);
    F<u8>(o, 0x198) = valid;
    F<i64>(o, 0x1a0) = count;
    F<u8>(o, 0x1c0) = has_player;
    F<double>(o, 0x1a8) = x;
    F<double>(o, 0x1b0) = y;
    F<double>(o, 0x1b8) = z;
    F<double>(o, 0x1c8) = px;
    F<double>(o, 0x1d0) = py;
    F<double>(o, 0x1d8) = pw;
    F<double>(o, 0x1e0) = ph;
    return o;
}

// 0x14067e270: _Rb_tree::_M_erase, node 0x1a8 bytes with seven strings.
void EraseTree1a8(RbNode* x) {
    while (x != nullptr) {
        RbNode* n = x;
        EraseTree1a8(x->right_18);
        x = x->left_10;
        StrFreeAt(n, 0x160);
        StrFreeAt(n, 0x140);
        StrFreeAt(n, 0xf0);
        StrFreeAt(n, 0xd0);
        StrFreeAt(n, 0xb0);
        StrFreeAt(n, 0x88);
        StrFreeAt(n, 0x50);
        sub_140af1ff0(n, 0x1a8);
    }
}

// 0x14067e3a0: _Rb_tree::_M_erase, node 0x1c0 bytes: member at +0x60
// destroyed by sub_1403d7940, string at +0x40.  (The binary unrolls the
// right-subtree recursion eight levels; the destruction order is the same.)
void EraseTree1c0(RbNode* x) {
    while (x != nullptr) {
        RbNode* n = x;
        EraseTree1c0(x->right_18);
        x = x->left_10;
        sub_1403d7940(reinterpret_cast<char*>(n) + 0x60);
        StrFreeAt(n, 0x40);
        sub_140af1ff0(n, 0x1c0);
    }
}

// 0x14067e6e0: _Rb_tree::_M_erase, node 0x50 bytes, string key at +0x20.
void EraseTree50(RbNode* x) {
    while (x != nullptr) {
        RbNode* n = x;
        EraseTree50(x->right_18);
        x = x->left_10;
        StrFreeAt(n, 0x20);
        sub_140af1ff0(n, 0x50);
    }
}

// 0x14067e9c0: map<std::string, ...>::find(std::string_view{key, len}).
RbNode* MapFindStr(RbTree* map, const char* key, u64 len) {
    RbNode* end = &map->header_08;
    RbNode* x = map->header_08.parent_08;
    if (x == nullptr) return end;
    RbNode* y = end;
    while (x != nullptr) {
        if (Cmp3(KeyPtr(x), KeyLen(x), key, len) < 0) {
            x = x->right_18;
        } else {
            y = x;
            x = x->left_10;
        }
    }
    if (end == y) return y;
    if (Cmp3(key, len, KeyPtr(y), KeyLen(y)) >= 0) return y;
    return end;
}

// 0x14067f4d0: deque<T>::_M_destroy_data_aux(first, last), sizeof(T) = 0x60
// (strings at +0x20 and +0x00), 5 elements per node buffer.
namespace {
inline void DestroyElem60(char* e) {
    StrFreeAt(e, 0x20);
    StrFreeAt(e, 0x00);
}
}  // namespace

void DequeDestroy60(DequeIter* first, DequeIter* last) {
    char** fnode = first->node_18;
    char** lnode = last->node_18;
    for (char** n = fnode + 1; n < lnode; ++n) {
        char* e = *n;
        char* stop = e + 0x1e0;
        do {
            DestroyElem60(e);
            e += 0x60;
        } while (e != stop);
        lnode = last->node_18;
    }
    fnode = first->node_18;
    char* e = first->cur_00;
    if (fnode == lnode) {
        char* stop = last->cur_00;
        for (; stop != e; e += 0x60) DestroyElem60(e);
    } else {
        char* stop = first->last_10;
        for (; stop != e; e += 0x60) DestroyElem60(e);
        char* lc = last->cur_00;
        for (char* f = last->first_08; lc != f; f += 0x60) DestroyElem60(f);
    }
}

// 0x14067fef0: map<u64, ...>::_M_get_insert_hint_unique_pos(pos, key).
namespace {
inline u64 Key64(const RbNode* n) { return F<u64>(n, 0x20); }

RbPair* InsertUniquePos64(RbPair* res, RbTree* map, u64 k) {
    RbNode* header = &map->header_08;
    RbNode* x = map->header_08.parent_08;
    RbNode* y = header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < Key64(x);
        x = comp ? x->left_10 : x->right_18;
    }
    RbNode* j = y;
    if (comp) {
        if (j == map->header_08.left_10) {
            res->first_00 = nullptr;
            res->second_08 = y;
            return res;
        }
        j = static_cast<RbNode*>(sub_140aec1b0(j));
    }
    if (Key64(j) < k) {
        res->first_00 = nullptr;
        res->second_08 = y;
    } else {
        res->first_00 = j;
        res->second_08 = nullptr;
    }
    return res;
}
}  // namespace

RbPair* MapInsertHintPos64(RbPair* res, RbTree* map, RbNode* pos, u64 k) {
    RbNode* header = &map->header_08;
    if (pos == header) {
        if (map->count_28 != 0) {
            RbNode* rm = map->header_08.right_18;
            if (Key64(rm) < k) {
                res->first_00 = nullptr;
                res->second_08 = rm;
                return res;
            }
        }
        return InsertUniquePos64(res, map, k);
    }
    if (k < Key64(pos)) {
        RbNode* lm = map->header_08.left_10;
        if (pos == lm) {
            res->first_00 = pos;
            res->second_08 = lm;
            return res;
        }
        RbNode* before = static_cast<RbNode*>(sub_140aec1b0(pos));
        if (Key64(before) < k) {
            if (before->right_18 == nullptr) {
                res->first_00 = nullptr;
                res->second_08 = before;
            } else {
                res->first_00 = pos;
                res->second_08 = pos;
            }
            return res;
        }
        return InsertUniquePos64(res, map, k);
    }
    if (Key64(pos) < k) {
        RbNode* rm = map->header_08.right_18;
        if (pos == rm) {
            res->first_00 = nullptr;
            res->second_08 = rm;
            return res;
        }
        RbNode* after = static_cast<RbNode*>(sub_140aec260(pos));
        if (k < Key64(after)) {
            if (pos->right_18 != nullptr) {
                res->first_00 = after;
                res->second_08 = after;
            } else {
                res->first_00 = nullptr;
                res->second_08 = pos;
            }
            return res;
        }
        return InsertUniquePos64(res, map, k);
    }
    res->first_00 = pos;
    res->second_08 = nullptr;
    return res;
}

// 0x1406801d0: map<std::string, ...>::_M_get_insert_unique_pos(string_view).
RbPair* MapInsertUniquePosStr(RbPair* res, RbTree* map, const char* key, u64 len) {
    RbNode* x = map->header_08.parent_08;
    RbNode* y;
    RbNode* j;
    bool comp;
    if (x == nullptr) {
        y = &map->header_08;
        comp = true;
    } else {
        for (;;) {
            y = x;
            if (Cmp3(key, len, KeyPtr(x), KeyLen(x)) < 0) {
                comp = true;
                x = x->left_10;
            } else {
                comp = false;
                x = x->right_18;
            }
            if (x == nullptr) break;
        }
    }
    j = y;
    if (comp) {
        if (map->header_08.left_10 == y) {
            res->first_00 = nullptr;
            res->second_08 = y;
            return res;
        }
        j = static_cast<RbNode*>(sub_140aec1b0(y));
    }
    if (Cmp3(KeyPtr(j), KeyLen(j), key, len) < 0) {
        res->first_00 = nullptr;
        res->second_08 = y;
    } else {
        res->first_00 = j;
        res->second_08 = nullptr;
    }
    return res;
}

// 0x140682680: split `s` at every `sep` into a vector<std::string>.
namespace {
struct VecGuard {
    void* v;
    ~VecGuard() {
        if (v != nullptr) sub_1400776c0(v);
    }
};
}  // namespace

void* SplitString(void* result, const StrRep* s, char sep) {
    F<u64>(result, 0x00) = 0;
    F<u64>(result, 0x08) = 0;
    F<u64>(result, 0x10) = 0;
    VecGuard vg{result};
    u64 pos = 0;
    for (;;) {
        u64 idx = sub_140a3ad40(s, sep, pos);
        u64 size = s->len_08;
        u64 n = idx - pos;
        if (size < pos) {
            sub_140b99ad0(GB_GP(const char, 0x140c97340),  // "%s: __pos (which is %zu) > this->size() (which is %zu)"
                          GB_GP(const char, 0x140c97324),  // "basic_string::substr"
                          pos, size);
        }
        const char* src = s->ptr_00 + pos;
        u64 rlen = size - pos;
        if (rlen > n) rlen = n;
        StrRep tmp;
        tmp.ptr_00 = tmp.buf_10;
        {
            StrDisposeGuard tg{&tmp};
            u64 cap = rlen;
            char* d;
            if (rlen > 0xf) {
                d = static_cast<char*>(sub_140ad2550(&tmp, &cap, 0));
                tmp.ptr_00 = d;
                tmp.cap_10 = cap;
                gb410_memcpy(d, src, rlen);
                rlen = cap;
                d = tmp.ptr_00;
            } else if (rlen == 1) {
                tmp.buf_10[0] = *src;
                d = tmp.buf_10;
            } else {
                if (rlen != 0) gb410_memcpy(tmp.buf_10, src, rlen);
                d = tmp.buf_10;
            }
            d[rlen] = 0;
            tmp.len_08 = rlen;
            sub_14015d8b0(result, &tmp);
            tg.s = nullptr;
        }
        StrFree(&tmp);
        if (idx == ~0ull) break;
        pos = idx + 1;
    }
    vg.v = nullptr;
    return result;
}

// 0x1406827f0: construct {id, string (assigned from src), "", "", value}.
namespace {
struct RecGuard {
    UiFieldRecord* r;
    ~RecGuard() {
        if (r != nullptr) sub_1400ab650(r);
    }
};
}  // namespace

UiFieldRecord* UiFieldRecordInit(UiFieldRecord* self, std::int32_t id, const StrRep* src, std::int32_t value) {
    self->str_08.buf_10[0] = 0;
    self->str_08.ptr_00 = self->str_08.buf_10;
    self->str_28.ptr_00 = self->str_28.buf_10;
    self->str_08.len_08 = 0;
    self->str_28.buf_10[0] = 0;
    self->str_28.len_08 = 0;
    self->str_48.ptr_00 = self->str_48.buf_10;
    self->str_48.buf_10[0] = 0;
    self->str_48.len_08 = 0;
    self->value_68 = 0;
    self->id_00 = id;
    {
        RecGuard g{self};
        sub_140ad2440(&self->str_08, src);
        g.r = nullptr;
    }
    self->value_68 = value;
    return self;
}

// 0x140682870: every key of the map must be one of `allowed`; otherwise
// throw std::invalid_argument("unknown client UI field: " + key).
void RejectUnknownUiFields(RbTree* map, const StrViewSpan* allowed) {
    RbNode* n = map->header_08.left_10;
    const StrView* begin = allowed->data_00;
    u64 count = allowed->count_08;
    RbNode* end = &map->header_08;
    if (end == n) return;
    const StrView* stop = begin + count;
    do {
        bool found = false;
        if (stop != begin) {
            u64 len = KeyLen(n);
            const char* key = KeyPtr(n);
            for (const StrView* v = begin; stop != v; ++v) {
                if (len == v->len_00) {
                    if (len == 0 || gb410_memcmp(v->ptr_08, key, len) == 0) {
                        found = true;
                        break;
                    }
                }
            }
        }
        if (!found) {
            ThrowInvalidConcat(GB_GP(const char, 0x140c97377),  // "unknown client UI field: "
                               reinterpret_cast<char*>(n) + 0x20);
        }
        n = static_cast<RbNode*>(sub_140aec260(n));
    } while (end != n);
}

// 0x140682970: value of client UI field `key` (map<string, T>, value at
// node+0x40); throws std::invalid_argument("missing client UI field: " + key).
void* GetUiField(void* map, const StrRep* key) {
    char* node = static_cast<char*>(sub_140666100(map, key->ptr_00, key->len_08));
    if (node == static_cast<char*>(map) + 8) {
        ThrowInvalidConcat(GB_GP(const char, 0x140c97391), key);  // "missing client UI field: "
    }
    return node + 0x40;
}

// 0x1406864b0: forwards to 0x140683260 with (*a2, *a2 + 0x10, copy of *a3, *a4, a5).
void* UiCallForward(void* result, const u64* a2, const b410::Pair16* a3, const u64* a4, u64 a5) {
    u64 p = *a2;
    alignas(16) b410::Pair16 copy = *a3;
    sub_140683260(result, p, p + 0x10, &copy, *a4, a5);
    return result;
}

// 0x140686f20 / 0x140687060 / 0x1406871a0: _M_manager of the
// MakeClientLuaUIBindings(shared_ptr<ClientLuaUI>, string) lambdas.
u64 UiManagerSvU64Value(void** dest, void* const* src, int op) {
    return ManagerSpStr(dest, src, op, GB_GP(const char, 0x140c97a08));
}
u64 UiManagerU64(void** dest, void* const* src, int op) {
    return ManagerSpStr(dest, src, op, GB_GP(const char, 0x140c979f8));
}
u64 UiManagerVoid(void** dest, void* const* src, int op) {
    return ManagerSpStr(dest, src, op, GB_GP(const char, 0x140c979e8));
}

// 0x1406872e0: _Rb_tree::_M_erase, node 0x70 bytes (strings at +0x50, +0x20).
void EraseTree70(RbNode* x) {
    while (x != nullptr) {
        RbNode* n = x;
        EraseTree70(x->right_18);
        x = x->left_10;
        StrFreeAt(n, 0x50);
        StrFreeAt(n, 0x20);
        sub_140af1ff0(n, 0x70);
    }
}

}  // namespace gt::lua_bridge

GB_HOOK(0x14067dfe0, gt::lua_bridge::StoreWorldProjection)
GB_HOOK(0x14067e270, gt::lua_bridge::EraseTree1a8)
GB_HOOK(0x14067e3a0, gt::lua_bridge::EraseTree1c0)
GB_HOOK(0x14067e6e0, gt::lua_bridge::EraseTree50)
GB_HOOK(0x14067e9c0, gt::lua_bridge::MapFindStr)
GB_HOOK(0x14067f4d0, gt::lua_bridge::DequeDestroy60)
GB_HOOK(0x14067fef0, gt::lua_bridge::MapInsertHintPos64)
GB_HOOK(0x1406801d0, gt::lua_bridge::MapInsertUniquePosStr)
GB_HOOK(0x140682680, gt::lua_bridge::SplitString)
GB_HOOK(0x1406827f0, gt::lua_bridge::UiFieldRecordInit)
GB_HOOK(0x140682870, gt::lua_bridge::RejectUnknownUiFields)
GB_HOOK(0x140682970, gt::lua_bridge::GetUiField)
GB_HOOK(0x1406864b0, gt::lua_bridge::UiCallForward)
GB_HOOK(0x140686f20, gt::lua_bridge::UiManagerSvU64Value)
GB_HOOK(0x140687060, gt::lua_bridge::UiManagerU64)
GB_HOOK(0x1406871a0, gt::lua_bridge::UiManagerVoid)
GB_HOOK(0x1406872e0, gt::lua_bridge::EraseTree70)
