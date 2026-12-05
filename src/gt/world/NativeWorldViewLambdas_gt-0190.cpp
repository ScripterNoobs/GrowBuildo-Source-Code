// Batch gt-0190 (index 189): NativeWorldView std::map internals, door-contact
// lambda, sign settings lambda, App accessor std::function invokers.
//
//  0x140283ce0..0x140283fe0  std::_Rb_tree<int, 16-byte value>::_M_copy (4 maps,
//               0x30-byte nodes; catch(...) erases the partial copy, rethrows)
//  0x1402840e0  _M_get_insert_unique_pos, int key
//  0x140284d60, 0x140284e20, 0x140284fa0  _M_get_insert_unique_pos, unsigned key
//  0x1402841a0, 0x140284350, 0x140284bb0  _M_erase, 0x30-byte nodes
//  0x140284500  _M_erase, 0x70-byte nodes holding two std::function (+0x30, +0x50)
//  0x1402848d0  _M_erase, 0x58-byte nodes holding a std::string (+0x30)
//  0x140284ee0  _M_erase, 0x30-byte nodes owning a 0x170-byte object (+0x28)
//  0x140285060  std::copy(deque<T>::iterator...) into a deque iterator, T = 48 bytes
//               { std::string; int; int; int; } (LTO-scalarised iterators)
//  0x140285310  door contact lambda ("door contact extra unavailable", ...)
//  0x140285ab0  tile/item id match lambda
//  0x140285ca0  sign lambda: App settings "Client" flag test
//  0x140285e00..0x140286340  App singleton std::function invokers
//  0x1402863c0  lambda appending a rect (4 u32, qword-swapped) and an id
//  0x140286600  std::function manager of
//               NativeWorldView::ProcessAvatarSurface(...)::{lambda(unsigned,unsigned)#1}
//  0x140286640..0x140286660  empty functions
//  0x140286670  std::_Bind of a member function pointer, invoked with no args
//  0x140286690..0x1402866d0  sized operator delete wrappers
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // ~logic_error
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);            // std::__throw_out_of_range_fmt
void* sub_140aec1b0(void* node);                                  // _Rb_tree_decrement
void sub_140acf650(void* str);                                    // string::_M_dispose
void sub_140ad2440(void* dst, const void* src);                   // string::_M_assign
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);   // string::_M_append
void* sub_140ad0ee0(void* str, const char* s);                    // string::append(const char*)
void* sub_140ad1160(void* str, const char* s);                    // string::assign(const char*)
void* sub_140ad3540(void* dst, void* src);                        // string::operator=(string&&)
void sub_140ad27c0(void* dst, void* src);                         // string(string&&)
void* sub_140085a30(void* out, const char* lhs, const void* rhs); // operator+(const char*, const string&)

// game / engine
void sub_140245e20(void* node);                                   // _M_erase of the 0x140283ce0 map
void sub_140245fd0(void* node);                                   // _M_erase of the 0x140283de0 map
void sub_140246180(void* node);                                   // _M_erase of the 0x140283ee0 map
void sub_140246330(void* node);                                   // _M_erase of the 0x140283fe0 map
void* sub_140283ce0(void* x, void* p);
void* sub_140283de0(void* x, void* p);
void* sub_140283ee0(void* x, void* p);
void* sub_140283fe0(void* x, void* p);
void sub_1402841a0(void* x);
void sub_140284350(void* x);
void sub_140284500(void* x);
void sub_1402848d0(void* x);
void sub_140284bb0(void* x);
void sub_140284ee0(void* x);
std::uint32_t sub_1407a7e70(void* obj, std::uint32_t id);
void sub_1407ab180(void* mgr, std::uint32_t handle);
void sub_1407a7ee0(void* obj, std::uint32_t id, std::uint32_t value);
void* sub_140288f20(void* out_it, void* first, void* last, void* result_it);  // copy range -> deque it
std::int32_t sub_14073eba0(void* item, std::uint64_t field);      // item int property
std::uint32_t sub_14073e870(void* p);                             // stored u32 getter
void sub_14073e880(void* p, std::uint32_t v);                     // stored u32 setter
void sub_14075c3c0(void* out_rec, void* entry);                   // decodes an item entry (sret)
void* sub_1405cf700(void* cfg, void* key, void* variant);         // VariantDB get-with-default
void sub_140088ca0(void* sig, void* variant);                     // Variant changed signal
void sub_140622750(void* variant);                                // Variant destructor
void sub_1400111d0(void* app);                                    // App constructor (0x115f0 bytes)
void* sub_140008d50();                                            // App singleton getter
std::uint64_t sub_1405d58c0(void* p, void* a, std::uint32_t b);
void sub_14009cc70(void* vec, const void* value);                 // vector<u32>::_M_realloc_append
}

namespace gt::world {
namespace {

template <typename T>
inline T& At(const void* p, std::uint64_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(p) + off);
}
inline char* P(const void* p, std::uint64_t off) {
    return reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(p) + off);
}

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};
[[noreturn]] void ThrowLogicError(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}
#define GB190_THROW(VA) ThrowLogicError(GB_GP(const char, VA))

// std::__cxx11::string as laid out by the original
struct Str190 {
    char* ptr;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
struct StrGuard {
    Str190* s;
    ~StrGuard() { sub_140acf650(s); }
};
inline void StrInitEmpty(Str190* s) {
    s->ptr = s->buf;
    s->len = 0;
    s->buf[0] = 0;
}

// App singleton through the original refptr slot (0x140d04b70 -> 0x140dec030).
struct AppAllocGuard {
    void* p;
    ~AppAllocGuard() {
        if (p != nullptr) sub_140af1ff0(p, 0x115f0);
    }
};
inline char* App() {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        AppAllocGuard g{app};
        sub_1400111d0(app);
        g.p = nullptr;
        *GB_G(void**, 0x140d04b70) = app;
    }
    return app;
}

// std::function call through the original layout (functor +0, manager +0x10,
// invoker +0x18) at byte offset `off` of the capture block.
template <typename R, typename... A>
inline R CallFn(char* fns, std::uint64_t off, A... a) {
    if (At<void*>(fns, off + 0x10) == nullptr) sub_140b99cb0();
    return At<R (*)(void*, A...)>(fns, off + 0x18)(fns + off, a...);
}
// Invoker only (the caller has already checked the manager).
template <typename R, typename... A>
inline R InvokeFn(char* fns, std::uint64_t off, A... a) {
    return At<R (*)(void*, A...)>(fns, off + 0x18)(fns + off, a...);
}

// ---------------------------------------------------------------- _M_copy
// node: color +0, parent +8, left +0x10, right +0x18, value (16 bytes) +0x20
inline char* CloneNode30(const char* x) {
    char* n = static_cast<char*>(sub_140af2030(0x30));
    std::memcpy(n + 0x20, x + 0x20, 16);
    At<std::int32_t>(n, 0) = At<std::int32_t>(x, 0);
    At<char*>(n, 0x18) = nullptr;
    At<char*>(n, 0x10) = nullptr;
    return n;
}

template <void* (*Self)(void*, void*), void (*Erase)(void*)>
char* RbCopy30(char* x, char* p) {
    char* top = CloneNode30(x);
    At<char*>(top, 8) = p;
    try {
        if (At<char*>(x, 0x18) != nullptr) At<char*>(top, 0x18) = static_cast<char*>(Self(At<char*>(x, 0x18), top));
        p = top;
        x = At<char*>(x, 0x10);
        while (x != nullptr) {
            char* y = CloneNode30(x);
            At<char*>(p, 0x10) = y;
            At<char*>(y, 8) = p;
            if (At<char*>(x, 0x18) != nullptr) At<char*>(y, 0x18) = static_cast<char*>(Self(At<char*>(x, 0x18), y));
            p = y;
            x = At<char*>(x, 0x10);
        }
    } catch (...) {
        Erase(top);
        throw;
    }
    return top;
}

// ------------------------------------------------ _M_get_insert_unique_pos
struct NodePair {
    void* first;
    void* second;
};

template <typename K>
NodePair* GetInsertUniquePos(NodePair* out, char* tree, K key) {
    char* x = At<char*>(tree, 0x10);
    char* y = tree + 8;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = key < At<K>(x, 0x20);
        x = comp ? At<char*>(x, 0x10) : At<char*>(x, 0x18);
    }
    char* j = y;
    if (comp) {
        if (j == At<char*>(tree, 0x18)) {
            out->second = y;
            out->first = nullptr;
            return out;
        }
        j = static_cast<char*>(sub_140aec1b0(j));
    }
    if (At<K>(j, 0x20) < key) {
        out->second = y;
        out->first = nullptr;
    } else {
        out->second = nullptr;
        out->first = j;
    }
    return out;
}

}  // namespace

// 0x140283ce0 .. 0x140283fe0
void* RbCopy_283ce0(void* x, void* p) {
    return RbCopy30<sub_140283ce0, sub_140245e20>(static_cast<char*>(x), static_cast<char*>(p));
}
void* RbCopy_283de0(void* x, void* p) {
    return RbCopy30<sub_140283de0, sub_140245fd0>(static_cast<char*>(x), static_cast<char*>(p));
}
void* RbCopy_283ee0(void* x, void* p) {
    return RbCopy30<sub_140283ee0, sub_140246180>(static_cast<char*>(x), static_cast<char*>(p));
}
void* RbCopy_283fe0(void* x, void* p) {
    return RbCopy30<sub_140283fe0, sub_140246330>(static_cast<char*>(x), static_cast<char*>(p));
}

// 0x1402840e0 (int key), 0x140284d60 / 0x140284e20 / 0x140284fa0 (unsigned key)
NodePair* GetInsertUniquePos_2840e0(NodePair* out, char* tree, std::int32_t key) {
    return GetInsertUniquePos<std::int32_t>(out, tree, key);
}
NodePair* GetInsertUniquePos_284d60(NodePair* out, char* tree, std::uint32_t key) {
    return GetInsertUniquePos<std::uint32_t>(out, tree, key);
}
NodePair* GetInsertUniquePos_284e20(NodePair* out, char* tree, std::uint32_t key) {
    return GetInsertUniquePos<std::uint32_t>(out, tree, key);
}
NodePair* GetInsertUniquePos_284fa0(NodePair* out, char* tree, std::uint32_t key) {
    return GetInsertUniquePos<std::uint32_t>(out, tree, key);
}

// ---------------------------------------------------------------- _M_erase
void RbErase_2841a0(char* x) {
    while (x != nullptr) {
        sub_1402841a0(At<char*>(x, 0x18));
        char* y = At<char*>(x, 0x10);
        sub_140af1ff0(x, 0x30);
        x = y;
    }
}
void RbErase_284350(char* x) {
    while (x != nullptr) {
        sub_140284350(At<char*>(x, 0x18));
        char* y = At<char*>(x, 0x10);
        sub_140af1ff0(x, 0x30);
        x = y;
    }
}
void RbErase_284bb0(char* x) {
    while (x != nullptr) {
        sub_140284bb0(At<char*>(x, 0x18));
        char* y = At<char*>(x, 0x10);
        sub_140af1ff0(x, 0x30);
        x = y;
    }
}

// 0x140284500: nodes of 0x70 bytes, value holds two std::function (+0x30, +0x50)
void RbErase_284500(char* x) {
    using Mgr = void (*)(void*, void*, std::int32_t);
    while (x != nullptr) {
        sub_140284500(At<char*>(x, 0x18));
        Mgr m2 = At<Mgr>(x, 0x60);
        char* y = At<char*>(x, 0x10);
        if (m2 != nullptr) m2(x + 0x50, x + 0x50, 3);
        Mgr m1 = At<Mgr>(x, 0x40);
        if (m1 != nullptr) m1(x + 0x30, x + 0x30, 3);
        sub_140af1ff0(x, 0x70);
        x = y;
    }
}

// 0x1402848d0: nodes of 0x58 bytes, value holds a std::string at +0x30
void RbErase_2848d0(char* x) {
    while (x != nullptr) {
        sub_1402848d0(At<char*>(x, 0x18));
        char* s = At<char*>(x, 0x30);
        char* y = At<char*>(x, 0x10);
        if (s != x + 0x40) sub_140af1ff0(s, At<std::uint64_t>(x, 0x40) + 1);
        sub_140af1ff0(x, 0x58);
        x = y;
    }
}

namespace {
// inlined noexcept destructor + sized delete of the 0x170-byte object
void DeleteObj170(char* o) noexcept {
    struct Del {
        char* o;
        ~Del() { sub_140af1ff0(o, 0x170); }
    } d{o};
    if (At<void*>(o, 0x168) != nullptr) {
        std::uint32_t h = sub_1407a7e70(o, 0xa4);
        if (h != 0) {
            sub_1407ab180(At<void*>(o, 0x168), h);
            sub_1407a7ee0(o, 0xa4, 0);
        }
    }
}
}  // namespace

// 0x140284ee0: nodes of 0x30 bytes owning a 0x170-byte object at +0x28
void RbErase_284ee0(char* x) {
    while (x != nullptr) {
        sub_140284ee0(At<char*>(x, 0x18));
        char* o = At<char*>(x, 0x28);
        char* y = At<char*>(x, 0x10);
        if (o != nullptr) DeleteObj170(o);
        sub_140af1ff0(x, 0x30);
        x = y;
    }
}

// ---------------------------------------------------------------- deque copy
struct DequeIt190 {
    char* cur;
    char* first;
    char* last;
    char** node;
};

namespace {
inline std::int64_t Div48(std::int64_t bytes) {
    return static_cast<std::int64_t>(static_cast<std::uint64_t>(bytes >> 4) * 0xaaaaaaaaaaaaaaabull);
}
}  // namespace

// 0x140285060: std::__copy_move_dit for deque<{string, int, int, int}> (10 per node)
DequeIt190* DequeCopy_285060(DequeIt190* out, char* f_cur, char* f_first, char* f_last, char** f_node,
                             char* l_cur, char* l_first, char* l_last, char** l_node, char* r_cur,
                             char* r_first, char* r_last, char** r_node) {
    (void)f_first;
    (void)l_last;
    if (l_node == f_node) {
        DequeIt190 r{r_cur, r_first, r_last, r_node};
        DequeIt190 t;
        sub_140288f20(&t, f_cur, l_cur, &r);
        *out = t;
        return out;
    }
    DequeIt190 r{r_cur, r_first, r_last, r_node};
    DequeIt190 res;
    sub_140288f20(&res, f_cur, f_last, &r);
    char* cur = res.cur;
    char* first = res.first;
    char* last = res.last;
    char** node = res.node;
    for (char** n = f_node + 1; n != l_node; ++n) {
        char* src = *n;
        std::int64_t len = 10;
        do {
            std::int64_t clen = Div48(last - cur);
            if (clen > len) clen = len;
            char* send = src + 48 * clen;
            char* d = cur;
            for (char* s = src; s != send;) {
                char* ds = d;
                char* ss = s;
                s += 48;
                d += 48;
                sub_140ad2440(ds, ss);
                At<std::int32_t>(d, -16) = At<std::int32_t>(s, -16);
                At<std::int32_t>(d, -12) = At<std::int32_t>(s, -12);
                At<std::int32_t>(d, -8) = At<std::int32_t>(s, -8);
            }
            src = send;
            std::int64_t off = clen + Div48(cur - first);
            if (off >= 0 && off <= 9) {
                cur += 48 * clen;
            } else {
                std::int64_t node_off;
                if (off < 0)
                    node_off = static_cast<std::int64_t>(~(~static_cast<std::uint64_t>(off) / 10u));
                else
                    node_off = static_cast<std::int64_t>(static_cast<std::uint64_t>(off) / 10u);
                node += node_off;
                first = *node;
                last = first + 480;
                cur = first + 48 * (off - 10 * node_off);
            }
            len -= clen;
        } while (len > 0);
    }
    DequeIt190 r2{cur, first, last, node};
    DequeIt190 t;
    sub_140288f20(&t, l_first, l_cur, &r2);
    *out = t;
    return out;
}

// ---------------------------------------------------------------- door contact
// 0x140285310: lambda(world&, tile&) -> bool.  The capture points at a block of
// std::function objects:
//   +0x000 extra(tile&)            +0x020 world()              +0x040 f(tile&, int&)
//   +0x060 label(world&, tile&, string&, int&, int&, int&)     +0x080 color(p&, u32&, u32&)
//   +0x0a0 item db()               +0x180 obelisk count()      +0x1a0 activate(w&, tile&, int&)
bool DoorContact_285310(char** functor, char* world, char* tile) {
    std::uint8_t rb = static_cast<std::uint8_t>(At<std::uint8_t>(tile, 0x1c) == 1) & At<std::uint8_t>(tile, 0xa0);
    if (rb == 0) return false;
    char* fns = *functor;
    char* extra = CallFn<char*>(fns, 0x00, tile);
    if (extra == nullptr) GB190_THROW(0x140c0fdd0);  // "door contact extra unavailable"
    std::uint32_t locked = 0;
    if ((At<std::uint8_t>(extra, 9) & 8) != 0) {
        std::uint32_t v = sub_14073e870(world + 0x104);
        char* w = CallFn<char*>(fns, 0x20);
        if (At<void*>(w, 8) == nullptr) GB190_THROW(0x140c0fdf0);  // "door contact world unavailable"
        std::uint32_t tmp = v;
        locked = CallFn<std::uint32_t>(fns, 0x40, tile, &tmp) ^ 1u;
        extra = CallFn<char*>(fns, 0x00, tile);
        if (extra == nullptr) GB190_THROW(0x140c0fe10);  // "door contact extra invalidated"
    }
    char* label = nullptr;
    if (At<void*>(extra, 0x18) != nullptr) {
        char* w = CallFn<char*>(fns, 0x20);
        char* e2 = CallFn<char*>(fns, 0x00, tile);
        if (e2 == nullptr) GB190_THROW(0x140c0fe10);
        Str190 s1;
        sub_140085a30(&s1, GB_GP(const char, 0x140c0fe2f), e2 + 0x10);  // "`w" + name
        StrGuard g1{&s1};
        if (s1.len - 0x7ffffffffffffffdull <= 1) sub_140b99a30(GB_GP(const char, 0x140c0fe32));
        Str190* a = static_cast<Str190*>(sub_140ad2390(&s1, GB_GP(const char, 0x140c0fe47), 2));
        Str190 s2;
        s2.ptr = s2.buf;
        std::uint64_t n;
        if (a->ptr == a->buf) {
            n = a->len;
            std::uint32_t cnt = static_cast<std::uint32_t>(n + 1) & 0x3f;
            if (cnt != 0) {
                std::uint32_t i = 0;
                do {
                    std::uint32_t k = i++;
                    s2.buf[k] = a->buf[k];
                } while (i < cnt);
                n = a->len;
            }
        } else {
            s2.ptr = a->ptr;
            s2.cap = a->cap;
            n = a->len;
        }
        a->ptr = a->buf;
        a->len = 0;
        s2.len = n;
        a->buf[0] = 0;
        StrGuard g2{&s2};
        std::int32_t i48 = 1, i4c = 0, i50 = 1;
        label = CallFn<char*>(fns, 0x60, w, tile, &s2, &i48, &i4c, &i50);
    } else {
        char* e3 = CallFn<char*>(fns, 0x00, tile);
        if (e3 == nullptr) GB190_THROW(0x140c0fe10);
        label = At<char*>(e3, 0x38);
        if (label != nullptr) {
            char* w = CallFn<char*>(fns, 0x20);
            Str190 s3;
            StrInitEmpty(&s3);
            StrGuard g3{&s3};
            if (locked == 1) {
                sub_140ad1160(&s3, GB_GP(const char, 0x140c0fe4a));  // "`w<Locked>``"
            } else {
                char* e4 = CallFn<char*>(fns, 0x00, tile);
                if (e4 == nullptr) GB190_THROW(0x140c0fe10);
                Str190 t;
                sub_140085a30(&t, GB_GP(const char, 0x140c0fe2f), e4 + 0x30);
                StrGuard gt{&t};
                void* rr = sub_140ad0ee0(&t, GB_GP(const char, 0x140c0fe47));
                Str190 s4;
                sub_140ad27c0(&s4, rr);
                StrGuard g4{&s4};
                sub_140ad3540(&s3, &s4);
            }
            std::int32_t i4c = 1, i70 = 0, i90 = 1;
            label = CallFn<char*>(fns, 0x60, w, tile, &s3, &i4c, &i70, &i90);
        }
    }

    bool activate = false;
    {
        char* db = CallFn<char*>(fns, 0xa0);
        std::uint64_t idx = At<std::uint16_t>(tile, 0x14);
        char* begin = At<char*>(db, 8);
        std::uint64_t cnt = static_cast<std::uint64_t>(static_cast<std::int64_t>(At<char*>(db, 0x10) - begin) >> 3) *
                            0xaf8af8af8af8af8bull;
        if (idx >= cnt) sub_140b99ad0(GB_GP(const char, 0x140c0fa00), idx, cnt);
        if (sub_14073eba0(begin + idx * 0x118, 4) == 26) {
            activate = true;
        } else {
            char* db2 = CallFn<char*>(fns, 0xa0);
            std::uint64_t idx2 = At<std::uint16_t>(tile, 0x14);
            char* begin2 = At<char*>(db2, 8);
            std::uint64_t cnt2 =
                static_cast<std::uint64_t>(static_cast<std::int64_t>(At<char*>(db2, 0x10) - begin2) >> 3) *
                0xaf8af8af8af8af8bull;
            if (idx2 >= cnt2) sub_140b99ad0(GB_GP(const char, 0x140c0fa00), idx2, cnt2);
            if (sub_14073eba0(begin2 + idx2 * 0x118, 4) == 43) {
                if (At<void*>(fns, 0x190) == nullptr) GB190_THROW(0x140c0fe58);  // "door obelisk owner unavailable"
                if (InvokeFn<std::int32_t>(fns, 0x180) > 6) activate = true;
            }
        }
    }
    if (activate) {
        std::uint32_t want = At<std::uint16_t>(tile, 2);
        std::uint32_t cur = sub_14073e870(world + 0x1a0);
        if (want != cur && cur != 0xfffffffeu) {
            sub_14073e880(world + 0x1a0, want);
            if (At<void*>(fns, 0x1b0) == nullptr)
                GB190_THROW(0x140c0fe78);  // "automatic door activation owner unavailable"
            std::int32_t one = 1;
            InvokeFn<void>(fns, 0x1a0, world, tile, &one);
        }
    }

    if (label == nullptr) return true;
    if (locked == 1) {
        char* lp = label;
        std::uint32_t c1 = 0x5245b5ffu, c2 = 0x1a05b9ffu;
        CallFn<void>(fns, 0x80, &lp, &c1, &c2);
    } else {
        char* lp = label;
        std::uint32_t c1 = 0x7e1e84ffu, c2 = 0xd733e1ffu;
        CallFn<void>(fns, 0x80, &lp, &c1, &c2);
    }
    return true;
}

// ---------------------------------------------------------------- id match
// 0x140285ab0: lambda(tile&, int& id, world&) -> bool
std::uint32_t IdMatch_285ab0(void* functor, char* tile, std::int32_t* id, char* world) {
    (void)functor;
    if (At<std::uint8_t>(tile, 0x1c) != 3) {
        std::uint64_t idx = At<std::uint16_t>(tile, 0x18);
        if (static_cast<std::uint16_t>(idx) == 0) {
            std::uint32_t v = At<std::uint32_t>(world, 0xe8);
            if (static_cast<std::int32_t>(v) < 0) return 1;
            idx = v;
        }
        char* base = At<char*>(world, 0x68);
        std::uint64_t cnt = static_cast<std::uint64_t>(static_cast<std::int64_t>(At<char*>(world, 0x70) - base) >> 3) *
                            0xef7bdef7bdef7bdfull;
        if (idx >= cnt) return 0;
        std::uintptr_t t = reinterpret_cast<std::uintptr_t>(base) + idx * 0xf8;
        if (t == 0) return 0;
        tile = reinterpret_cast<char*>(t);
        if (At<std::uint8_t>(tile, 0x1c) == 0) return 0;
    }
    std::int32_t want = *id;
    alignas(16) char rec[0xd0];
    sub_14075c3c0(rec, tile);
    std::uint32_t res;
    std::int32_t* vb = At<std::int32_t*>(rec, 0x70);
    if ((At<std::uint8_t>(tile, 0x1a) & 0x80) != 0 || want == At<std::int32_t>(rec, 0x0c)) {
        res = 1;
    } else {
        std::int32_t* ve = At<std::int32_t*>(rec, 0x78);
        std::int32_t* p = vb;
        while (p != ve && *p != want) ++p;
        res = (p != ve) ? 1u : 0u;
    }
    if (vb != nullptr)
        sub_140af1ff0(vb, static_cast<std::uint64_t>(At<char*>(rec, 0x80) - reinterpret_cast<char*>(vb)));
    if (At<char*>(rec, 0x50) != rec + 0x60) sub_140af1ff0(At<char*>(rec, 0x50), At<std::uint64_t>(rec, 0x60) + 1);
    if (At<char*>(rec, 0x30) != rec + 0x40) sub_140af1ff0(At<char*>(rec, 0x30), At<std::uint64_t>(rec, 0x40) + 1);
    if (At<char*>(rec, 0x10) != rec + 0x20) sub_140af1ff0(At<char*>(rec, 0x10), At<std::uint64_t>(rec, 0x20) + 1);
    return res;
}

// ---------------------------------------------------------------- sign settings
namespace {
struct VariantGuard190 {
    void* v;
    ~VariantGuard190() { sub_140622750(v); }
};
}  // namespace

// 0x140285ca0: lambda(u32& mask): settings "Client" (uint32 variant) & mask != 0
std::uint32_t SignClientFlag_285ca0(char** functor, std::uint32_t* mask) {
    std::uint32_t m = *mask;
    void* settings = At<void*>(*functor, 0x1a10);
    if (settings == nullptr) GB190_THROW(0x140c0fea4);  // "sign App settings unavailable"
    alignas(16) char var[0x48];
    At<std::int32_t>(var, 0) = 5;  // TYPE_UINT32
    At<std::uint32_t>(var, 0x10) = 0;
    At<char*>(var, 0x20) = var + 0x30;
    At<std::uint64_t>(var, 0x28) = 0;
    At<char>(var, 0x30) = 0;
    At<void*>(var, 0x40) = nullptr;
    VariantGuard190 gv{var};
    Str190 key;
    key.ptr = key.buf;
    std::memcpy(key.buf, "Client", 7);
    key.len = 6;
    StrGuard gk{&key};
    char* p = static_cast<char*>(sub_1405cf700(settings, &key, var));
    std::uint32_t res = 0;
    if (At<std::int32_t>(p, 0) != 0) {
        res = (m & At<std::uint32_t>(p, 0x10)) != 0;
    } else {
        char* sig = At<char*>(p, 0x40);
        At<std::int32_t>(p, 0) = 5;
        At<std::uint32_t>(p, 0x10) = 0;
        if (sig != nullptr) {
            sub_140088ca0(At<void*>(sig, 8), p);
            res = (m & At<std::uint32_t>(p, 0x10)) != 0;
        }
    }
    return res;
}

// ---------------------------------------------------------------- App accessors
std::uint32_t AppValue_285e00() {
    char* app = App();
    if (At<std::uint8_t>(app, 0x1e4) != 0) return At<std::uint32_t>(app, 0x1cc);
    return At<std::uint32_t>(app, 0x1d4);
}
std::uint32_t AppValue_285e80() {
    char* app = App();
    if (At<std::uint8_t>(app, 0x1e4) != 0) return At<std::uint32_t>(app, 0x1cc);
    return At<std::uint32_t>(app, 0x1d4);
}
std::uint32_t AppValue_285f00() {
    char* app = App();
    if (At<std::uint8_t>(app, 0x1e4) != 0) return At<std::uint32_t>(app, 0x1cc);
    return At<std::uint32_t>(app, 0x1d4);
}
std::uint32_t* AppStore_285f80(std::uint32_t** functor) {
    char* app = App();
    std::uint32_t* out = *functor;
    *out = At<std::uint32_t>(app, 0x1cc);
    return out;
}
namespace {
inline std::uint32_t AppValueViaGetter() {
    char* app = App();
    if (At<std::uint8_t>(app, 0x1e4) != 0) return At<std::uint32_t>(sub_140008d50(), 0x1cc);
    return At<std::uint32_t>(sub_140008d50(), 0x1d4);
}
}  // namespace
std::uint32_t AppValue_286000() { return AppValueViaGetter(); }
std::uint32_t AppValue_286090() { return AppValueViaGetter(); }
std::uint32_t AppValue_286120() { return AppValueViaGetter(); }
std::uint32_t AppValue_2861b0() { return AppValueViaGetter(); }
std::uint32_t AppValue_286240() { return AppValueViaGetter(); }
std::uint32_t AppValue_2862d0() { return At<std::uint32_t>(App(), 0x1cc); }
std::uint64_t AppCall_286340(void* functor, void* a, std::uint8_t* b) {
    (void)functor;
    std::uint8_t v = *b;
    char* app = App();
    return sub_1405d58c0(app + 0x810, a, v);
}

// ---------------------------------------------------------------- rect append
// 0x1402863c0: lambda(entry&): rects->insert(end, 4 u32 of entry+8 qword-swapped);
//              ids->push_back(entry+0x24)
void AppendRect_2863c0(char** functor, char* e) {
    char* v = functor[0];
    std::uint32_t q[4];
    q[0] = At<std::uint32_t>(e, 0x10);
    q[1] = At<std::uint32_t>(e, 0x14);
    q[2] = At<std::uint32_t>(e, 0x08);
    q[3] = At<std::uint32_t>(e, 0x0c);
    char* end = At<char*>(v, 8);
    if (static_cast<std::uint64_t>(At<char*>(v, 0x10) - end) > 0xf) {
        std::memcpy(end, q, 16);
        At<char*>(v, 8) = end + 16;
    } else {
        char* begin = At<char*>(v, 0);
        std::int64_t bytes = end - begin;
        std::uint64_t size = static_cast<std::uint64_t>(bytes >> 2);
        if (size + 0xe000000000000004ull <= 3) sub_140b99a30(GB_GP(const char, 0x140c0fce2));
        std::uint64_t n = 4;
        if (size >= n) n = size;
        n += size;
        if (n > 0x1fffffffffffffffull) n = 0x1fffffffffffffffull;
        std::uint64_t nbytes = n << 2;
        char* nb = static_cast<char*>(sub_140af2030(nbytes));
        char* nend;
        if (end == begin) {
            std::memcpy(nb, q, 16);
            nend = nb + 16;
        } else {
            for (std::int64_t i = 0; i != bytes; i += 4) At<std::uint32_t>(nb, i) = At<std::uint32_t>(begin, i);
            std::memcpy(nb + bytes, q, 16);
            nend = nb + bytes + 16;
        }
        if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(At<char*>(v, 0x10) - begin));
        At<char*>(v, 0) = nb;
        At<char*>(v, 8) = nend;
        At<char*>(v, 0x10) = nb + nbytes;
    }
    char* ids = functor[1];
    char* ie = At<char*>(ids, 8);
    if (ie != At<char*>(ids, 0x10)) {
        At<std::uint32_t>(ie, 0) = At<std::uint32_t>(e, 0x24);
        At<char*>(ids, 8) = ie + 4;
        return;
    }
    sub_14009cc70(ids, e + 0x24);
}

// ---------------------------------------------------------------- misc
// 0x140286600: _Function_handler manager for a locally stored 8-byte lambda
std::uint32_t LambdaManager_286600(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c14c60);  // typeinfo of ProcessAvatarSurface lambda#1
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}


// 0x140286670: std::_Bind<(T::*pmf)()(T*)> invoked with no arguments
std::uint64_t BindInvoke_286670(std::uint64_t* b) {
    std::uint64_t fn = b[0];
    char* obj = reinterpret_cast<char*>(b[2] + b[1]);
    if ((fn & 1) != 0) fn = At<std::uint64_t>(At<char*>(obj, 0), fn - 1);
    return reinterpret_cast<std::uint64_t (*)(void*)>(fn)(obj);
}

void Delete18_286690(void* p) { sub_140af1ff0(p, 0x18); }
void Delete18_2866a0(void* p) { sub_140af1ff0(p, 0x18); }
void Delete28d0_2866b0(void* p) { sub_140af1ff0(p, 0x28d0); }
void Delete28d0_2866c0(void* p) { sub_140af1ff0(p, 0x28d0); }
void Delete18_2866d0(void* p) { sub_140af1ff0(p, 0x18); }

}  // namespace gt::world

GB_HOOK(0x140283ce0, gt::world::RbCopy_283ce0)
GB_HOOK(0x140283de0, gt::world::RbCopy_283de0)
GB_HOOK(0x140283ee0, gt::world::RbCopy_283ee0)
GB_HOOK(0x140283fe0, gt::world::RbCopy_283fe0)
GB_HOOK(0x1402840e0, gt::world::GetInsertUniquePos_2840e0)
GB_HOOK(0x1402841a0, gt::world::RbErase_2841a0)
GB_HOOK(0x140284350, gt::world::RbErase_284350)
GB_HOOK(0x140284500, gt::world::RbErase_284500)
GB_HOOK(0x1402848d0, gt::world::RbErase_2848d0)
GB_HOOK(0x140284bb0, gt::world::RbErase_284bb0)
GB_HOOK(0x140284d60, gt::world::GetInsertUniquePos_284d60)
GB_HOOK(0x140284e20, gt::world::GetInsertUniquePos_284e20)
GB_HOOK(0x140284ee0, gt::world::RbErase_284ee0)
GB_HOOK(0x140284fa0, gt::world::GetInsertUniquePos_284fa0)
GB_HOOK(0x140285060, gt::world::DequeCopy_285060)
GB_HOOK(0x140285310, gt::world::DoorContact_285310)
GB_HOOK(0x140285ab0, gt::world::IdMatch_285ab0)
GB_HOOK(0x140285ca0, gt::world::SignClientFlag_285ca0)
GB_HOOK(0x140285e00, gt::world::AppValue_285e00)
GB_HOOK(0x140285e80, gt::world::AppValue_285e80)
GB_HOOK(0x140285f00, gt::world::AppValue_285f00)
GB_HOOK(0x140285f80, gt::world::AppStore_285f80)
GB_HOOK(0x140286000, gt::world::AppValue_286000)
GB_HOOK(0x140286090, gt::world::AppValue_286090)
GB_HOOK(0x140286120, gt::world::AppValue_286120)
GB_HOOK(0x1402861b0, gt::world::AppValue_2861b0)
GB_HOOK(0x140286240, gt::world::AppValue_286240)
GB_HOOK(0x1402862d0, gt::world::AppValue_2862d0)
GB_HOOK(0x140286340, gt::world::AppCall_286340)
GB_HOOK(0x1402863c0, gt::world::AppendRect_2863c0)
GB_HOOK(0x140286600, gt::world::LambdaManager_286600)
GB_HOOK(0x140286670, gt::world::BindInvoke_286670)
GB_HOOK(0x140286690, gt::world::Delete18_286690)
GB_HOOK(0x1402866a0, gt::world::Delete18_2866a0)
GB_HOOK(0x1402866b0, gt::world::Delete28d0_2866b0)
GB_HOOK(0x1402866c0, gt::world::Delete28d0_2866c0)
GB_HOOK(0x1402866d0, gt::world::Delete18_2866d0)
