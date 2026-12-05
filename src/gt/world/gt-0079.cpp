// Batch gt-0079 (index 78): gt-app functions 0x14015df90..0x140167e70, translated
// from text/chunks/14015df90.asm and the ida-full Hex-Rays output.  Mostly
// libstdc++/boost template instantiations inlined into the app:
//
//   * 0x14015df90: std::set<std::string>::find(key) (.isra clone: key passed
//       as (data, length)); std::string::compare semantics (memcmp of the
//       common prefix, then the length difference clamped to int).
//   * 0x14015e090: std::set<std::string>::insert(std::string&&) ->
//       pair<iterator,bool> (node 0x40, key moved into node+0x20).
//   * 0x14015e3e0: std::function copy constructor.
//   * 0x14015e450: destructor of an object holding two strings (+0x2c8,
//       +0x2e8), eight {string, owned polymorphic object} slots (stride
//       0x48), a member destroyed by 0x140622750 (+0x30) and a boost
//       shared_count (+0x8).
//   * 0x14015e600/660/6c0: forward a moved unique_ptr to 0x1405d2820 on the
//       object behind the .refptr slot 0x140d04a50.
//   * 0x14015e720: std::deque<Elem360>::push_back(Elem360&&) (one element per
//       node; Elem360 = 6 x {u64, std::string, 16 bytes} + 3 x u64).
//   * 0x140160450: std::vector<pair<string,string>>::_M_realloc_append(
//       const string&, const string&).
//   * 0x140160900: std::function invoker of a lambda capturing `this`
//       (two weak sub-object notifications + fish-list owner callback).
//   * 0x140160bc0..0x140160f60: lazily constructed application singleton
//       (0x115f0 bytes, constructor 0x1400111d0) field getters.
//   * 0x140164af0, 0x140167c40..0x140167e70: std::function invokers and
//       managers of capture-only lambdas.
//   * 0x140161010..0x140167210 (11 functions): fully inlined
//       boost::signals2::signal::operator() instantiations - deferred.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>  // RawString (libstdc++ __cxx11 std::string layout)

namespace {
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;
using gt::enet::RawString;
using CellCallback = void (*)(void*, i32*, i32*);
}  // namespace

#define F(T, BASE, OFF) GB_FIELD(T, BASE, OFF)

extern "C" {
int memcmp(const void* a, const void* b, std::size_t n);
void* memmove(void* d, const void* s, std::size_t n);
void* memcpy(void* d, const void* s, std::size_t n);

void* sub_140af2030(u64 size);                                // operator new(size_t)
void sub_140af1ff0(void* p, u64 size);                        // operator delete(void*, size_t)
[[noreturn]] void sub_140b99a30(const char* what);            // std::__throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);        // std::__throw_out_of_range_fmt
void* sub_140af2120(u64 size);                                // __cxa_allocate_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140af2410(void* obj);                                // __cxa_free_exception
void sub_140aa5ba0(void* self, const char* what);             // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* self);                               // std::logic_error::~logic_error

void* sub_14016dbe0(void* out_pair, void* tree, const char* key, u64 len);  // _M_get_insert_unique_pos
void sub_140aecde0(u64 insert_left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
void sub_140622750(void* member);
u64 sub_1405d2820(void* owner, void* moved_ptr);
void sub_1400883a0(void* str, const char* s, u64 n);          // string::_M_construct(s, n)
void sub_140acf650(void* str);                                // std::string destructor
void* sub_140008d50();
void sub_1400111d0(void* app);                                // application object constructor
void sub_1406da0b0(void* obj, i32 x, i32 y);
void sub_1406a0ab0(void* obj);
void sub_140077ce0(void* cb);                                 // _Sp_counted_base::_M_release_last_use_cold
void sub_1400057b0(void* cb);                                 // _Sp_counted_base::_M_release
void sub_140164170(void* signal);
}

namespace gt::world {

namespace {

// libstdc++ basic_string(basic_string&&) as inlined in the original.
inline void MoveString(RawString* dst, RawString* src) {
    dst->p = dst->buf;
    if (src->p != src->buf) {
        dst->p = src->p;
        dst->cap = src->cap;
    } else {
        memcpy(dst->buf, src->buf, src->n + 1);
    }
    dst->n = src->n;
    src->p = src->buf;
    src->n = 0;
    src->buf[0] = 0;
}

// std::string::compare(data, len) result as inlined (memcmp of the common
// prefix, then _S_compare(len_a - len_b)).
inline i32 CompareStr(const char* a, u64 alen, const char* b, u64 blen) {
    u64 n = blen < alen ? blen : alen;
    if (n != 0) {
        i32 r = memcmp(a, b, n);
        if (r != 0) return r;
    }
    i64 d = static_cast<i64>(alen - blen);
    if (d > 0x7fffffff) return 0x7fffffff;
    if (d < static_cast<i64>(0xffffffff80000000ull)) return static_cast<i32>(0x80000000u);
    return static_cast<i32>(d);
}

// boost::detail::sp_counted_base::release() with the devirtualized
// destroy() (0x1400014a0 == "delete this" through the deleting dtor).
inline void BoostRelease(char* cb) {
    if (__atomic_sub_fetch(reinterpret_cast<i32*>(cb + 8), 1, __ATOMIC_ACQ_REL) != 0) return;
    GB_VCALL(void(void*), cb, 0x10)(cb);
    if (__atomic_sub_fetch(reinterpret_cast<i32*>(cb + 0xc), 1, __ATOMIC_ACQ_REL) != 0) return;
    auto destroy = GB_VCALL(void(void*), cb, 0x18);
    if (destroy == GB_FNP(void(void*), 0x1400014a0))
        GB_VCALL(void(void*), cb, 0x8)(cb);
    else
        destroy(cb);
}

struct DeleteGuard {
    void* p;
    u64 size;
    ~DeleteGuard() {
        if (p != nullptr) sub_140af1ff0(p, size);
    }
};

struct ExceptionAllocGuard {
    void* obj;
    ~ExceptionAllocGuard() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

struct StringGuard {
    void* s;
    ~StringGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

// Landing pad of 0x140160900: release the std::shared_ptr control block
// held across the notification call.
struct SpReleaseGuard {
    void* cb;
    ~SpReleaseGuard() {
        if (cb != nullptr) sub_1400057b0(cb);
    }
};

inline char* AppSingleton() {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        {
            DeleteGuard g{app, 0x115f0};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(void**, 0x140d04b70) = app;
    }
    return app;
}

inline u32 AppFieldBySelector() {
    char* sel = static_cast<char*>(sub_140008d50());
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    bool flag = F(u8, sel, 0x1e4) != 0;
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        {
            DeleteGuard g{app, 0x115f0};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(void**, 0x140d04b70) = app;
    }
    return flag ? F(u32, app, 0x1cc) : F(u32, app, 0x1d4);
}

// libstdc++ std::shared_ptr control block (_Sp_counted_base<_S_atomic>):
// +8 use count, +0xc weak count; vtable +0x10 _M_dispose, +0x18 _M_destroy.
inline void SpAddRefCopy(char* cb) {
    if (__atomic_fetch_add(reinterpret_cast<i32*>(cb + 8), 1, __ATOMIC_ACQ_REL) == 0x7fffffff)
        __builtin_trap();
}

inline void SpRelease(char* cb) {
    if (__atomic_load_n(reinterpret_cast<u64*>(cb + 8), __ATOMIC_RELAXED) == 0x100000001ull) {
        F(u64, cb, 8) = 0;
        GB_VCALL(void(void*), cb, 0x10)(cb);
        GB_VCALL(void(void*), cb, 0x18)(cb);
        return;
    }
    if (__atomic_sub_fetch(reinterpret_cast<i32*>(cb + 8), 1, __ATOMIC_ACQ_REL) == 0) sub_140077ce0(cb);
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x14015df90: std::set<std::string>::find(key, len) - lower bound then
// "key < node" check; returns the node or the header (end).
void* SetStringFind(char* tree, const char* key, u64 len) {
    char* end = tree + 8;
    char* x = F(char*, tree, 0x10);
    if (x == nullptr) return end;
    char* y = end;
    do {
        if (CompareStr(F(const char*, x, 0x20), F(u64, x, 0x28), key, len) >= 0) {
            y = x;
            x = F(char*, x, 0x10);
        } else {
            x = F(char*, x, 0x18);
        }
    } while (x != nullptr);
    if (end == y) return y;
    if (CompareStr(key, len, F(const char*, y, 0x20), F(u64, y, 0x28)) < 0) return end;
    return y;
}

// ---------------------------------------------------------------------------
// 0x14015e090: std::set<std::string>::insert(std::string&&).
struct InsertResult {
    void* node;
    u8 inserted;
};

InsertResult* SetStringInsertMove(InsertResult* out, char* tree, RawString* value) {
    u64 len = value->n;
    char* data = value->p;
    void* pos[2];
    sub_14016dbe0(pos, tree, data, len);
    char* x = static_cast<char*>(pos[0]);
    char* p = static_cast<char*>(pos[1]);
    if (p == nullptr) {
        out->node = x;
        out->inserted = 0;
        return out;
    }
    char* header = tree + 8;
    u64 insert_left;
    if (x != nullptr || p == header) {
        insert_left = 1;
    } else {
        insert_left = CompareStr(data, len, F(const char*, p, 0x20), F(u64, p, 0x28)) < 0 ? 1 : 0;
    }
    char* node = static_cast<char*>(sub_140af2030(0x40));
    MoveString(reinterpret_cast<RawString*>(node + 0x20), value);
    sub_140aecde0(insert_left, node, p, header);
    F(u64, tree, 0x28) += 1;
    out->node = node;
    out->inserted = 1;
    return out;
}

// ---------------------------------------------------------------------------
// 0x14015e3e0: std::function<...>::function(const function&).
void FunctionCopy(char* self, const char* other) {
    using Manager = u64 (*)(void*, const void*, i32);
    Manager mgr = F(Manager, other, 0x10);
    F(u64, self, 0x10) = 0;
    F(u64, self, 0x18) = 0;
    F(u64, self, 0x0) = 0;
    F(u64, self, 0x8) = 0;
    if (mgr != nullptr) {
        mgr(self, other, 2);  // __clone_functor
        F(u64, self, 0x10) = F(u64, other, 0x10);
        F(u64, self, 0x18) = F(u64, other, 0x18);
    }
}

// ---------------------------------------------------------------------------
// 0x14015e450: destructor (see file header).
void ObjDestroy(char* self) {
    if (F(char*, self, 0x2e8) != self + 0x2f8) sub_140af1ff0(F(char*, self, 0x2e8), F(u64, self, 0x2f8) + 1);
    if (F(char*, self, 0x2c8) != self + 0x2d8) sub_140af1ff0(F(char*, self, 0x2c8), F(u64, self, 0x2d8) + 1);
    // vtable of the inlined object type (0x14010ba20 is its deleting dtor).
    void* vt = reinterpret_cast<char*>(*GB_G(void**, 0x140d08a90)) + 0x10;
    char* slot = self + 0x2a0;  // address of the string's local buffer
    do {
        char* obj = F(char*, slot, 0x10);
        if (obj != nullptr) {
            auto dtor = GB_VCALL(void(void*), obj, 0x8);
            if (dtor == GB_FNP(void(void*), 0x14010ba20)) {
                char* cb = F(char*, obj, 0x10);
                F(void*, obj, 0) = vt;
                if (cb != nullptr) BoostRelease(cb);
                sub_140af1ff0(obj, 0x18);
            } else {
                dtor(obj);
            }
        }
        char* sp = F(char*, slot, -0x10);
        if (sp != slot) sub_140af1ff0(sp, F(u64, slot, 0) + 1);
        slot -= 0x48;
    } while (self + 0x60 != slot);
    sub_140622750(self + 0x30);
    char* cb = F(char*, self, 0x8);
    if (cb != nullptr) BoostRelease(cb);
}

// ---------------------------------------------------------------------------
// 0x14015e600 / 0x14015e660 / 0x14015e6c0: owner->take(std::move(ptr)).
u64 ForwardUnique_e600(void* /*self*/, void** ptr) {
    void* owner = *GB_GP(void*, 0x140d04a50);
    void* v = *ptr;
    *ptr = nullptr;
    return sub_1405d2820(owner, v);
}
u64 ForwardUnique_e660(void* /*self*/, void** ptr) {
    void* owner = *GB_GP(void*, 0x140d04a50);
    void* v = *ptr;
    *ptr = nullptr;
    return sub_1405d2820(owner, v);
}
u64 ForwardUnique_e6c0(void* /*self*/, void** ptr) {
    void* owner = *GB_GP(void*, 0x140d04a50);
    void* v = *ptr;
    *ptr = nullptr;
    return sub_1405d2820(owner, v);
}

// ---------------------------------------------------------------------------
// 0x14015e720: std::deque<Elem360>::push_back(Elem360&&).
//   deque: +0 map, +8 map_size, +0x10 start{cur,first,last,node},
//          +0x30 finish{cur,first,last,node}
namespace {
inline void MoveElem360(char* dst, char* src) {
    for (int k = 0; k < 6; ++k) {
        char* d = dst + 56 * k;
        char* s = src + 56 * k;
        F(u64, d, 0) = F(u64, s, 0);
        MoveString(reinterpret_cast<RawString*>(d + 8), reinterpret_cast<RawString*>(s + 8));
        F(u64, d, 40) = F(u64, s, 40);
        F(u64, d, 48) = F(u64, s, 48);
    }
    F(u64, dst, 352) = F(u64, src, 352);
    F(u64, dst, 336) = F(u64, src, 336);
    F(u64, dst, 344) = F(u64, src, 344);
}
}  // namespace

u64 DequeElem360PushBack(u64* d, char* value) {
    char* cur = reinterpret_cast<char*>(d[6]);
    if (cur != reinterpret_cast<char*>(d[8]) - 360) {
        MoveElem360(cur, value);
        d[6] = reinterpret_cast<u64>(cur) + 360;
        return d[6];
    }
    // _M_push_back_aux
    char** fnode = reinterpret_cast<char**>(d[9]);
    char** snode = reinterpret_cast<char**>(d[5]);
    i64 node_bytes = reinterpret_cast<char*>(fnode) - reinterpret_cast<char*>(snode);
    u64 node_diff = static_cast<u64>(node_bytes >> 3);
    u64 size = 0x4fa4fa4fa4fa4fa5ull * static_cast<u64>(static_cast<i64>(d[4] - d[2]) >> 3) +
               static_cast<u64>(fnode == nullptr) + node_diff - 1 +
               0x4fa4fa4fa4fa4fa5ull * static_cast<u64>(static_cast<i64>(d[6] - d[7]) >> 3);
    if (size == 0x5b05b05b05b05bull)
        sub_140b99a30(GB_GP(const char, 0x140bdfb00));  // "cannot create std::deque larger than max_size()"
    u64 map_size = d[1];
    if (map_size - static_cast<u64>(static_cast<i64>(reinterpret_cast<char*>(fnode) - reinterpret_cast<char*>(d[0])) >> 3) <= 1) {
        // _M_reallocate_map(1, false)
        u64 new_num_nodes = node_diff + 2;
        i64 copy_bytes = node_bytes + 8;
        char** new_nstart;
        if (2 * new_num_nodes < map_size) {
            new_nstart = reinterpret_cast<char**>(d[0]) + ((map_size - new_num_nodes) >> 1);
            if (copy_bytes > 8)
                memmove(new_nstart, snode, static_cast<std::size_t>(copy_bytes));
            else if (copy_bytes == 8)
                *new_nstart = *snode;
        } else {
            u64 grow = map_size != 0 ? map_size : 1;
            u64 new_map_size = grow + map_size + 2;
            char** new_map = static_cast<char**>(sub_140af2030(8 * new_map_size));
            new_nstart = new_map + ((grow + map_size - node_diff) >> 1);
            if (copy_bytes > 8)
                memmove(new_nstart, snode, static_cast<std::size_t>(copy_bytes));
            else if (copy_bytes == 8)
                *new_nstart = *snode;
            sub_140af1ff0(reinterpret_cast<void*>(d[0]), map_size * 8);
            d[0] = reinterpret_cast<u64>(new_map);
            d[1] = new_map_size;
        }
        char* first = *new_nstart;
        fnode = reinterpret_cast<char**>(reinterpret_cast<char*>(new_nstart) + node_bytes);
        d[5] = reinterpret_cast<u64>(new_nstart);
        d[9] = reinterpret_cast<u64>(fnode);
        d[3] = reinterpret_cast<u64>(first);
        d[4] = reinterpret_cast<u64>(first) + 360;
        char* ffirst = *fnode;
        d[7] = reinterpret_cast<u64>(ffirst);
        d[8] = reinterpret_cast<u64>(ffirst) + 360;
    }
    fnode[1] = static_cast<char*>(sub_140af2030(360));
    MoveElem360(reinterpret_cast<char*>(d[6]), value);
    char** next = reinterpret_cast<char**>(d[9]) + 1;
    char* nfirst = *next;
    d[9] = reinterpret_cast<u64>(next);
    d[7] = reinterpret_cast<u64>(nfirst);
    d[8] = reinterpret_cast<u64>(nfirst) + 360;
    d[6] = reinterpret_cast<u64>(nfirst);
    return reinterpret_cast<u64>(nfirst);
}

// ---------------------------------------------------------------------------
// 0x140160450: std::vector<std::pair<std::string,std::string>>::
// _M_realloc_append(const std::string&, const std::string&).
void VecStrPairReallocAppend(char** v, const RawString* a, const RawString* b) {
    char* old_end = v[1];
    char* old_begin = v[0];
    i64 bytes = old_end - old_begin;
    u64 count = static_cast<u64>(bytes >> 6);
    if (count == 0x1ffffffffffffffull)
        sub_140b99a30(GB_GP(const char, 0x140bdfadf));  // "vector::_M_realloc_append"
    u64 grow = count != 0 ? count : 1;
    u64 new_count = count + grow;
    if (new_count > 0x1ffffffffffffffull) new_count = 0x1ffffffffffffffull;
    u64 new_bytes = new_count << 6;
    char* nb = static_cast<char*>(sub_140af2030(new_bytes));
    char* slot = nb + bytes;
    {
        DeleteGuard storage{nb, new_bytes};
        F(char*, slot, 0) = slot + 0x10;
        sub_1400883a0(slot, a->p, a->n);
        StringGuard first{slot};
        F(char*, slot, 0x20) = slot + 0x30;
        sub_1400883a0(slot + 0x20, b->p, b->n);
        first.s = nullptr;
        storage.p = nullptr;
    }
    char* dst = nb;
    for (char* src = old_begin; src != old_end; src += 0x40, dst += 0x40) {
        MoveString(reinterpret_cast<RawString*>(dst), reinterpret_cast<RawString*>(src));
        MoveString(reinterpret_cast<RawString*>(dst + 0x20), reinterpret_cast<RawString*>(src + 0x20));
        // inlined ~string of the moved-from first member (always local)
        if (F(char*, src, 0) != src + 0x10) sub_140af1ff0(F(char*, src, 0), F(u64, src, 0x10) + 1);
    }
    if (old_begin != nullptr) sub_140af1ff0(old_begin, static_cast<u64>(reinterpret_cast<char*>(v[2]) - old_begin));
    v[0] = nb;
    v[1] = dst + 0x40;
    v[2] = nb + new_bytes;
}

// ---------------------------------------------------------------------------
// 0x140160900: lambda [this](int x, int y) invoker.
void FishListCellNotify(char* const* cap, const i32* px, const i32* py) {
    char* s = *cap;
    i32 x = *px;
    i32 y = *py;
    char** m = F(char**, s, 0x890);
    if (m != nullptr) {
        char* o = *m;
        char* cb = F(char*, o, 0x110);
        void* p = F(void*, o, 0x108);
        if (cb != nullptr) {
            SpAddRefCopy(cb);
            if (p != nullptr) {
                SpReleaseGuard g{cb};
                sub_1406da0b0(p, x, y);
                g.cb = nullptr;
            }
            SpRelease(cb);
            s = *cap;
            m = F(char**, s, 0x890);
        } else if (p != nullptr) {
            sub_1406da0b0(p, x, y);
            s = *cap;
            m = F(char**, s, 0x890);
        }
        if (m != nullptr) {
            o = *m;
            cb = F(char*, o, 0x150);
            void* q = F(void*, o, 0x148);
            if (cb != nullptr) {
                SpAddRefCopy(cb);
                if (q != nullptr) {
                    SpReleaseGuard g{cb};
                    sub_1406a0ab0(q);
                    g.cb = nullptr;
                }
                SpRelease(cb);
                s = *cap;
            } else if (q != nullptr) {
                sub_1406a0ab0(q);
                s = *cap;
            }
        }
    }
    u32 idx = static_cast<u32>(F(i32, s, 0x1068) * y + x);
    char* begin = F(char*, s, 0x1098);
    u64 size = 0xef7bdef7bdef7bdfull * static_cast<u64>((F(char*, s, 0x10a0) - begin) >> 3);
    if (static_cast<u64>(idx) >= size)
        sub_140b99ad0(GB_GP(const char, 0x140bdfb30), static_cast<u64>(idx), size);
    if (F(u16, begin + static_cast<u64>(idx) * 0xf8, 0x14) != 0xbba) return;
    if (F(u64, s, 0x180) == 0) {
        void* exc = sub_140af2120(16);
        {
            ExceptionAllocGuard ge{exc};
            sub_140aa5ba0(exc, GB_GP(const char, 0x140bdfb7a));  // "FishList owner unavailable"
            ge.obj = nullptr;
        }
        sub_140af2760(exc, GB_G(void*, 0x140d06a10), &sub_140aa5e20);
    }
    i32 ax = x;
    i32 ay = y;
    F(CellCallback, s, 0x188)(s + 0x170, &ax, &ay);
}

// ---------------------------------------------------------------------------
// 0x140160bc0 / 0x140160ce0: App()->+0x1cc.
u32 AppField1cc_0bc0() { return F(u32, AppSingleton(), 0x1cc); }
u32 AppField1cc_0ce0() { return F(u32, AppSingleton(), 0x1cc); }

// 0x140160c30 / d50 / e00 / eb0 / f60: selector flag +0x1e4 ? App()->+0x1cc : App()->+0x1d4.
u32 AppFieldSel_0c30(void*, void*) { return AppFieldBySelector(); }
u32 AppFieldSel_0d50(void*, void*) { return AppFieldBySelector(); }
u32 AppFieldSel_0e00(void*, void*) { return AppFieldBySelector(); }
u32 AppFieldSel_0eb0(void*, void*) { return AppFieldBySelector(); }
u32 AppFieldSel_0f60(void*, void*) { return AppFieldBySelector(); }

// ---------------------------------------------------------------------------
// 0x140164af0: lambda invoker -> signal at this->+0x1b0.
void InvokeSignal_1b0(char* const* cap) { sub_140164170(F(void*, *cap, 0x1b0)); }

// std::function<R()> invokers of [this]{ if (this->fn) return this->fn(); }.
using AnyInvoker = u64 (*)(void*);
u64 InvokeMember_438(char* const* cap) {
    char* o = *cap;
    if (F(u64, o, 0x448) == 0) return 0;
    return F(AnyInvoker, o, 0x450)(o + 0x438);
}
u64 InvokeMember_478(char* const* cap) {
    char* o = *cap;
    if (F(u64, o, 0x488) == 0) return reinterpret_cast<u64>(o);
    return F(AnyInvoker, o, 0x490)(o + 0x478);
}
u64 InvokeMember_458(char* const* cap) {
    char* o = *cap;
    if (F(u64, o, 0x468) == 0) return 0;
    return F(AnyInvoker, o, 0x470)(o + 0x458);
}

// std::function _M_manager of locally stored lambdas:
// 0 get_type_info, 1 get_functor_ptr, 2 clone (only for lambdas with a capture).
namespace {
template <u64 TI>
inline u64 ManagerEmpty(void** dest, void* src, i32 op) {
    if (op == 0)
        *dest = GB_GP(char, TI);
    else if (op == 1)
        *dest = src;
    return 0;
}
template <u64 TI>
inline u64 ManagerCapture(void** dest, void** src, i32 op) {
    if (op == 0) {
        *dest = GB_GP(char, TI);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}
}  // namespace

u64 Manager_7c40(void** d, void* s, i32 op) { return ManagerEmpty<0x140be30d8>(d, s, op); }
u64 Manager_7ca0(void** d, void** s, i32 op) { return ManagerCapture<0x140be30c8>(d, s, op); }
u64 Manager_7d10(void** d, void** s, i32 op) { return ManagerCapture<0x140be30b8>(d, s, op); }
u64 Manager_7d80(void** d, void** s, i32 op) { return ManagerCapture<0x140be30a8>(d, s, op); }
u64 Manager_7dc0(void** d, void** s, i32 op) { return ManagerCapture<0x140be3098>(d, s, op); }
u64 Manager_7e00(void** d, void* s, i32 op) { return ManagerEmpty<0x140be3088>(d, s, op); }
u64 Manager_7e30(void** d, void** s, i32 op) { return ManagerCapture<0x140be3078>(d, s, op); }
u64 Manager_7e70(void** d, void** s, i32 op) { return ManagerCapture<0x140be3068>(d, s, op); }

}  // namespace gt::world

GB_HOOK(0x14015df90, gt::world::SetStringFind)
GB_HOOK(0x14015e090, gt::world::SetStringInsertMove)
GB_HOOK(0x14015e3e0, gt::world::FunctionCopy)
GB_HOOK(0x14015e450, gt::world::ObjDestroy)
GB_HOOK(0x14015e600, gt::world::ForwardUnique_e600)
GB_HOOK(0x14015e660, gt::world::ForwardUnique_e660)
GB_HOOK(0x14015e6c0, gt::world::ForwardUnique_e6c0)
GB_HOOK(0x14015e720, gt::world::DequeElem360PushBack)
GB_HOOK(0x140160450, gt::world::VecStrPairReallocAppend)
GB_HOOK(0x140160900, gt::world::FishListCellNotify)
GB_HOOK(0x140160bc0, gt::world::AppField1cc_0bc0)
GB_HOOK(0x140160c30, gt::world::AppFieldSel_0c30)
GB_HOOK(0x140160ce0, gt::world::AppField1cc_0ce0)
GB_HOOK(0x140160d50, gt::world::AppFieldSel_0d50)
GB_HOOK(0x140160e00, gt::world::AppFieldSel_0e00)
GB_HOOK(0x140160eb0, gt::world::AppFieldSel_0eb0)
GB_HOOK(0x140160f60, gt::world::AppFieldSel_0f60)
GB_HOOK(0x140164af0, gt::world::InvokeSignal_1b0)
GB_HOOK(0x140167c40, gt::world::Manager_7c40)
GB_HOOK(0x140167c70, gt::world::InvokeMember_438)
GB_HOOK(0x140167ca0, gt::world::Manager_7ca0)
GB_HOOK(0x140167ce0, gt::world::InvokeMember_478)
GB_HOOK(0x140167d10, gt::world::Manager_7d10)
GB_HOOK(0x140167d50, gt::world::InvokeMember_458)
GB_HOOK(0x140167d80, gt::world::Manager_7d80)
GB_HOOK(0x140167dc0, gt::world::Manager_7dc0)
GB_HOOK(0x140167e00, gt::world::Manager_7e00)
GB_HOOK(0x140167e30, gt::world::Manager_7e30)
GB_HOOK(0x140167e70, gt::world::Manager_7e70)
