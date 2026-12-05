// Batch gt-0177 (index 176): NativeWorldView std::function lambdas.
//
//  0x1402719f0  tile draw/count lambda (NativeWorldView::Update, see below)
//  0x140272e00  lambda(item&, int const&): item+0x1c set and the decoded
//  0x140272f70  record (0x14075c3c0) matches the id or lists it in its vector
//  0x1402730f0..0x1402738f0  App singleton accessors used as std::function
//               invokers (refptr 0x140d04b70 -> 0x140dec030, 0x115f0 bytes,
//               constructor 0x1400111d0, operator delete on ctor unwind).
//  0x140273980  random avatar pick (walks the linked list in a std::map,
//               picks with the RNG helper 0x14075f4c0).
//  0x140273d00..0x1402740c0  std::function managers (typeinfo stores) and
//               trivial invokers of NativeWorldView::Update / DropFromPlayer.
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
void sub_140ac6080(void* e, const char* msg);                    // std::invalid_argument(const char*)
void sub_140aa9330(void* e, const char* msg);                    // std::out_of_range(const char*)
[[noreturn]] void sub_140b99a80(const char* what);                // std::__throw_out_of_range
double sin(double x);                                             // CRT import

// game / engine
void sub_1400111d0(void* app);                                    // App constructor (0x115f0 bytes)
void* sub_140008d50();                                            // App singleton getter
void sub_14075c3c0(void* out_rec, void* entry);                   // decodes an item entry (sret)
void* sub_1401d0bb0(void* ctx);
void sub_14009cc70(void* vec, const std::uint32_t* value);        // vector<u32>::_M_realloc_append
std::int32_t sub_14075f4c0(void* rng, std::int32_t lo, std::int32_t n);
void sub_140001e00(void* rng);                                    // rng (3 std::function) dtor

// used by 0x1402719f0
std::int32_t sub_14073eba0(void* item, std::uint64_t field);      // item int property
std::uint32_t sub_14073eb40(void* item, std::uint64_t field);     // item byte property (al)
std::uint32_t sub_14073ead0(void* item, std::uint64_t field);     // item u16 property
void* sub_1402c4840(void* db, std::uint32_t id, std::int32_t z);
void* sub_14023a460(void* map, const std::uint32_t* key);         // map<u32,32-byte>::operator[]
void* sub_14023a5b0(void* map, const std::uint32_t* key);         // map<u32,32-byte>::operator[]
void sub_1401e6680(void* capture, void* value);
void sub_140250ee0(void* set, const std::int32_t* v);             // set insert
void* sub_140284d60(void* out_pair, void* tree, std::uint32_t key);             // _M_get_insert_unique_pos
void* sub_140270cd0(void* out_pair, void* tree, void* hint, std::uint32_t key); // _M_get_insert_hint_unique_pos
void* sub_1402709e0(void* out_pair, void* tree, void* hint, std::uint32_t key); // _M_get_insert_hint_unique_pos
void sub_140aecde0(bool insert_left, void* node, void* parent, void* header);   // _Rb_tree_insert_and_rebalance
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void* sub_140aec1b0(void* node);                                  // _Rb_tree_decrement
void sub_14009d720(void* root);                                   // set<u32>::_M_erase
int sub_140af2500(void* guard);                                   // __cxa_guard_acquire
void sub_140af2630(void* guard);                                  // __cxa_guard_release
void sub_140af2480(void* guard);                                  // __cxa_guard_abort
int sub_140001460(void (*fn)());                                  // atexit
void sub_1401e3fb0();                                             // static set dtor
void sub_1401e3ff0();                                             // static map dtor
void sub_140305160(const char* fmt, ...);                         // diagnostics logger
void sub_140075c40(void* str, const char* s, void* alloc);        // std::string(const char*, const alloc&)
void sub_140ade620(void* ss, const void* str, std::int32_t mode); // std::stringstream(const string&, mode)
void sub_140adf550(void* ss);                                     // ~stringstream
void sub_140acf650(void* str);                                    // string::_M_dispose
void* sub_140aed5e0(void* is, void* str, char delim);             // std::getline
char* getenv(const char* name);                                   // CRT import
int atoi(const char* s);                                          // CRT import
}

namespace gt::world {
namespace {

template <typename T>
inline T& At(const void* p, std::uint64_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(p) + off);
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

struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};

// layout: result of 0x14075c3c0 (stack frame reserves 0xd0 bytes)
struct DecodedRecord {
    std::uint8_t unknown_00[0x0c];
    std::int32_t id_0c;             // +0x0c
    RawString str_10;               // +0x10
    RawString str_30;               // +0x30
    RawString str_50;               // +0x50
    std::int32_t* vec_begin;        // +0x70
    std::int32_t* vec_end;          // +0x78
    std::int32_t* vec_cap;          // +0x80
    std::uint8_t unknown_88[0x48];
};
static_assert(offsetof(DecodedRecord, id_0c) == 0x0c);
static_assert(offsetof(DecodedRecord, str_10) == 0x10);
static_assert(offsetof(DecodedRecord, str_30) == 0x30);
static_assert(offsetof(DecodedRecord, str_50) == 0x50);
static_assert(offsetof(DecodedRecord, vec_begin) == 0x70);
static_assert(offsetof(DecodedRecord, vec_cap) == 0x80);

inline void DisposeString(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

// Shared body of 0x140272e00 / 0x140272f70.
inline bool EntryMatches(void* entry, const std::int32_t* id_ptr) {
    bool r = false;
    if (At<std::uint8_t>(entry, 0x1c) == 0) return r;
    std::int32_t id = *id_ptr;
    alignas(16) DecodedRecord rec;
    sub_14075c3c0(&rec, entry);
    std::int32_t* begin;
    if (id == rec.id_0c) {
        begin = rec.vec_begin;
        r = true;
    } else {
        begin = rec.vec_begin;
        std::int32_t* end = rec.vec_end;
        std::int32_t* it = begin;
        while (it != end && *it != id) ++it;
        r = end != it;
    }
    if (begin != nullptr)
        sub_140af1ff0(begin, reinterpret_cast<char*>(rec.vec_cap) - reinterpret_cast<char*>(begin));
    DisposeString(&rec.str_50);
    DisposeString(&rec.str_30);
    DisposeString(&rec.str_10);
    return r;
}

// libstdc++ std::function storage (0x20 bytes).
struct FunctionSlot {
    void* store[2];
    bool (*mgr)(void* dst, void* src, int op);
    void* invoker;
};
static_assert(sizeof(FunctionSlot) == 0x20);

struct U32Vec {
    std::uint32_t* begin;
    std::uint32_t* end;
    std::uint32_t* cap;
};

struct ExceptionGuard {
    void* e;
    ~ExceptionGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExceptionGuard g{e};
        sub_140ac6080(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, *GB_G(void**, 0x140d06aa0), GB_GP(void, 0x140ac61e0));
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1402719f0: per-tile lambda of NativeWorldView::Update.  a1 = functor
// (captured context pointer), tile record, x, y, plane (0 = foreground id at
// +0x14, else background id at +0x16), flag bytes, frame triple
// {frame, value, columns}, two more flag bytes and a float.
namespace {

struct TreePair {
    char* pos;
    char* parent;
};

inline void NodeFree(void* p, std::uint64_t n) { sub_140af1ff0(p, n); }

struct SetInitAbort {
    char* set;
    bool armed;
    ~SetInitAbort() {
        if (armed) {
            sub_14009d720(At<void*>(set, 0x10));
            sub_140af2480(GB_GP(void, 0x140dee2a0));
        }
    }
};
struct StrDispose {
    RawString* s;
    ~StrDispose() { sub_140acf650(s); }
};
struct SStreamDtor {
    void* ss;
    ~SStreamDtor() { sub_140adf550(ss); }
};

inline void InitEmptyTree(char* t) {
    char* hdr = t + 8;
    At<std::uint32_t>(t, 0x08) = 0;
    At<char*>(t, 0x20) = hdr;
    At<std::uint64_t>(t, 0x28) = 0;
    At<char*>(t, 0x10) = nullptr;
    At<char*>(t, 0x18) = hdr;
}

}  // namespace

void TileToggleLambda(void** functor, char* tile, const std::int32_t* a_x, const std::int32_t* a_y,
                      const std::uint8_t* a_plane, const std::uint8_t* a_b6, const std::uint32_t* frame3,
                      const std::uint8_t* a_b8, const std::uint8_t* a_b9, const float* a_f) {
    std::uint8_t plane = *a_plane;
    std::uint16_t id = At<std::uint16_t>(tile, 0x16);
    if (plane == 0) id = At<std::uint16_t>(tile, 0x14);
    if (id == 0) return;

    char* ctx = static_cast<char*>(functor[0]);
    {
        char* db = At<char*>(ctx, 0x10);
        std::uint64_t cnt = static_cast<std::uint64_t>((At<char*>(db, 0x10) - At<char*>(db, 0x08)) >> 3) *
                            0xaf8af8af8af8af8bull;
        if (static_cast<std::uint64_t>(id) >= cnt) return;
    }
    if (id == 0xcf4) return;
    if (plane == 0) {
        std::uint8_t k1c = At<std::uint8_t>(tile, 0x1c);
        if ((At<std::uint8_t>(tile, 0xa0) != 0 || k1c != 0) && k1c == 4) return;
    }

    const float fval = *a_f;
    const std::int32_t y = *a_y;
    const std::int32_t x = *a_x;
    std::uint8_t b9 = *a_b9;
    const std::uint8_t b8 = *a_b8;
    const std::uint8_t b6 = *a_b6;
    char* const item = At<char*>(At<char*>(ctx, 0x10), 0x08) + 0x118ull * id;
    char* db0 = At<char*>(ctx, 0);
    std::uint64_t cnt0 = static_cast<std::uint64_t>((At<char*>(db0, 0x10) - At<char*>(db0, 0x08)) >> 3) *
                         0xaf8af8af8af8af8bull;
    const bool only_plane = (plane & (b6 ^ 1)) != 0;

    std::uint32_t flags;  // byte1: kind 0x26, byte2: kind 7/0x18, byte3: id 0xe02
    std::uint32_t w = 0;  // frame3[2] (columns)

    if (static_cast<std::uint64_t>(id) < cnt0) {
        std::int32_t kind = sub_14073eba0(At<char*>(db0, 0x08) + 0x118ull * id, 4);
        if (only_plane) {
            flags = 0;
            goto plane_counts;
        }
        if (b6 != 0 || plane != 0) {
            flags = 0;
            goto b6_path;
        }
        if (*At<void**>(ctx, 0x08) == nullptr) {
            flags = 0;
            if (b9 == 0) return;
        } else {
            flags = (static_cast<std::uint32_t>(kind == 0x26) << 8) |
                    (static_cast<std::uint32_t>(kind == 7 || kind == 0x18) << 16) |
                    (static_cast<std::uint32_t>(id == 0xe02) << 24);
            if (b9 == 0) return;
        }
        w = frame3[2];
        goto fg_checks;
    } else {
        flags = 0;
        if (only_plane) goto plane_counts;
    }

b6_path:
    if (b6 == 0) {
        if (b9 == 0) return;
        w = frame3[2];
        if (plane == 0) goto fg_checks;
        goto frame_path;
    }
    if (At<std::uint8_t>(tile, 0x1c) == 4) return;
    if (sub_14073eba0(item, 0x1c) != 0 &&
        static_cast<std::uint8_t>(sub_14073eba0(item, 4)) != 0x38)
        return;
    if (sub_14073eb40(item, 0x36) & 0x40) return;
    if (plane != 0 && (sub_14073ead0(item, 0x36) & 0x2000) == 0) return;
    if (b9 == 0) return;
    At<std::int32_t>(At<char*>(ctx, 0x20), 0x18f8) += 1;
    return;

plane_counts: {
        if (*At<void**>(ctx, 0x18) != nullptr) {
            char* S;
            bool special = sub_14073eba0(item, 0x1c) == 0x21;
            if (!special) special = sub_14073eba0(item, 0x1c) == 0x29;
            if (special) {
                S = At<char*>(ctx, 0x20);
                if (0.0f > At<float>(At<char*>(S, 0x1900), 0x1f8)) At<std::int32_t>(S, 0x954) += 1;
                At<std::int32_t>(S, 0x950) += 1;
            } else {
                S = At<char*>(ctx, 0x20);
            }
            At<std::int32_t>(S, 0x8cc) += 1;
            if (b8 != 0) {
                At<std::int32_t>(S, 0x8d0) += 1;
                return;
            }
        }
        if (b9 == 0) return;
        w = frame3[2];
        goto frame_path;
    }

fg_checks:
    if (static_cast<std::uint8_t>(sub_14073eba0(item, 4)) == 0x33) {
        char* S = At<char*>(ctx, 0x20);
        At<std::int32_t>(S, 0x9240) += 1;
        At<float>(S, 0x9244) = fval;
        return;
    }
    if (static_cast<std::uint8_t>(sub_14073eba0(item, 4)) == 0x38) return;
    if ((static_cast<std::uint16_t>(id - 0x114e) & 0xfffd) == 0) return;

frame_path: {
        if (w == 0) return;
        char* info = static_cast<char*>(sub_1402c4840(At<void*>(ctx, 0x10), id, 0));
        if (info == nullptr) return;
        const std::uint32_t t = frame3[0];
        const std::uint32_t col = t % w;
        const std::uint32_t row = t / w;
        if (col >= At<std::uint32_t>(info, 0x74)) return;
        if (row >= At<std::uint32_t>(info, 0x78)) return;
        std::uint32_t pos = static_cast<std::uint32_t>(x + y * At<std::int32_t>(At<char*>(ctx, 0x28), 0x38));
        const std::uint32_t uid = id;

        // static std::set<uint32_t> of watched ids from GT_TILE_TOGGLE_WATCH.
        if (__atomic_load_n(GB_GP(std::uint8_t, 0x140dee2a0), __ATOMIC_ACQUIRE) == 0 &&
            sub_140af2500(GB_GP(void, 0x140dee2a0)) != 0) {
            char* set = *GB_G(char**, 0x140d095e0);
            InitEmptyTree(set);
            SetInitAbort abort_guard{set, true};
            const char* env = getenv(GB_GP(const char, 0x140c06645));
            if (env != nullptr) {
                RawString str;
                std::int32_t tmp;
                alignas(16) char ss[0x198];
                sub_140075c40(&str, env, &tmp);
                {
                    StrDispose d{&str};
                    sub_140ade620(ss, &str, 0x18);
                }
                str.buf[0] = 0;
                str.ptr = str.buf;
                str.len = 0;
                {
                    SStreamDtor sd{ss};
                    StrDispose d{&str};
                    for (;;) {
                        char* is = static_cast<char*>(sub_140aed5e0(ss, &str, ','));
                        std::int64_t vb = At<std::int64_t>(At<char*>(is, 0), -0x18);
                        if (At<std::uint8_t>(is + vb, 0x20) & 5) break;
                        tmp = atoi(str.ptr);
                        sub_140250ee0(set, &tmp);
                    }
                }
            }
            sub_140001460(sub_1401e3fb0);
            abort_guard.armed = false;
            sub_140af2630(GB_GP(void, 0x140dee2a0));
        }

        {
            char* set = *GB_G(char**, 0x140d095e0);
            char* xn = At<char*>(set, 0x10);
            if (xn != nullptr) {
                char* yn = set + 8;
                while (xn != nullptr) {
                    if (At<std::uint32_t>(xn, 0x20) < uid) {
                        xn = At<char*>(xn, 0x18);
                    } else {
                        yn = xn;
                        xn = At<char*>(xn, 0x10);
                    }
                }
                if (yn != set + 8 && uid >= At<std::uint32_t>(yn, 0x20)) {
                    // watched: per-cell toggle record in map<u32, 0x18 bytes> at S+0x91e8
                    char* S = At<char*>(ctx, 0x20);
                    const std::uint32_t k2 = static_cast<std::uint32_t>(plane) + pos * 2;
                    char* const hdr = S + 0x91f0;
                    char* hint = hdr;
                    for (char* n = At<char*>(S, 0x91f8); n != nullptr;) {
                        if (At<std::uint32_t>(n, 0x20) < k2) {
                            n = At<char*>(n, 0x18);
                        } else {
                            hint = n;
                            n = At<char*>(n, 0x10);
                        }
                    }
                    char* node;
                    if (hint != hdr && !(k2 < At<std::uint32_t>(hint, 0x20))) {
                        node = hint;
                    } else {
                        char* z = static_cast<char*>(sub_140af2030(0x38));
                        At<std::uint64_t>(z, 0x24) = 0;
                        At<std::uint32_t>(z, 0x20) = k2;
                        At<std::uint64_t>(z, 0x2c) = 0;
                        At<std::uint32_t>(z, 0x34) = 0;
                        TreePair res;
                        bool left;
                        char* parent;
                        if (hint == hdr) {
                            if (At<std::uint64_t>(S, 0x9210) != 0 &&
                                At<std::uint32_t>(At<char*>(S, 0x9208), 0x20) < k2) {
                                res.pos = nullptr;
                                res.parent = At<char*>(S, 0x9208);
                                goto have_pos;
                            }
                            goto unique_pos;
                        }
                        if (k2 < At<std::uint32_t>(hint, 0x20)) {
                            if (At<char*>(S, 0x9200) == hint) {
                                left = true;
                                parent = hint;
                                goto do_insert;
                            }
                            char* before = static_cast<char*>(sub_140aec1b0(hint));
                            if (At<std::uint32_t>(before, 0x20) < k2) {
                                if (At<char*>(before, 0x18) == nullptr) {
                                    res.pos = nullptr;
                                    res.parent = before;
                                    goto have_pos;
                                }
                                left = true;
                                parent = hint;
                                goto do_insert;
                            }
                            goto unique_pos;
                        }
                        if (At<std::uint32_t>(hint, 0x20) < k2) {
                            if (At<char*>(S, 0x9208) == hint) {
                                parent = hint;
                                left = k2 < At<std::uint32_t>(parent, 0x20);
                                goto do_insert;
                            }
                            char* after = static_cast<char*>(sub_140aec260(hint));
                            if (k2 >= At<std::uint32_t>(after, 0x20)) goto unique_pos;
                            if (At<char*>(hint, 0x18) == nullptr) {
                                parent = hint;
                                left = k2 < At<std::uint32_t>(parent, 0x20);
                                goto do_insert;
                            }
                            left = true;
                            parent = after;
                            goto do_insert;
                        }
                        NodeFree(z, 0x38);
                        node = hint;
                        goto have_node;
                    unique_pos:
                        sub_140284d60(&res, S + 0x91e8, k2);
                        if (res.parent == nullptr) {
                            NodeFree(z, 0x38);
                            node = res.pos;
                            goto have_node;
                        }
                    have_pos:
                        parent = res.parent;
                        left = res.pos != nullptr || hdr == parent;
                        if (!left) left = k2 < At<std::uint32_t>(parent, 0x20);
                    do_insert:
                        sub_140aecde0(left, z, parent, hdr);
                        At<std::uint64_t>(S, 0x9210) += 1;
                        node = z;
                    }
                have_node: {
                        std::uint32_t tf = At<std::uint16_t>(tile, 0x1a);
                        std::int32_t active = At<std::int32_t>(node, 0x34);
                        bool log;
                        std::uint32_t bit;
                        const char* plane_name;
                        if (plane == 0) {
                            log = !(active != 0 && t == At<std::uint32_t>(node, 0x24) &&
                                    (tf & 0x40) == (At<std::uint32_t>(node, 0x28) & 0x40));
                            bit = (tf & 0x40) >> 6;
                            plane_name = GB_GP(const char, 0x140c06642);  // "fg"
                        } else {
                            log = !(active != 0 && t == At<std::uint32_t>(node, 0x24) &&
                                    (At<std::uint32_t>(node, 0x28) & 0x100) == (tf & 0x100));
                            bit = (tf & 0x100) >> 8;
                            plane_name = GB_GP(const char, 0x140c0663f);  // "bg"
                        }
                        if (log)
                            sub_140305160(GB_GP(const char, 0x140c06660), plane_name, uid,
                                          static_cast<std::uint32_t>(x), static_cast<std::uint32_t>(y), tf, bit, t,
                                          w);
                        At<std::int32_t>(node, 0x2c) += 1;
                        At<std::uint32_t>(node, 0x24) = t;
                        At<std::uint32_t>(node, 0x28) = At<std::uint16_t>(tile, 0x1a);
                        At<std::uint32_t>(node, 0x30) = uid;
                        At<std::uint32_t>(node, 0x34) = 1;
                    }
                }
            }
        }

        if (plane == 0) {
            if (sub_14073eba0(item, 4) == 3) {
                // per-cell frame record in map<u32, 0x20 bytes> at S+0x91b8
                char* S = At<char*>(ctx, 0x20);
                char* const hdr = S + 0x91c0;
                char* yn = hdr;
                for (char* n = At<char*>(S, 0x91c8); n != nullptr;) {
                    if (At<std::uint32_t>(n, 0x20) < pos) {
                        n = At<char*>(n, 0x18);
                    } else {
                        yn = n;
                        n = At<char*>(n, 0x10);
                    }
                }
                char* rec;
                if (yn != hdr && pos >= At<std::uint32_t>(yn, 0x20)) {
                    rec = yn;
                } else {
                    char* z = static_cast<char*>(sub_140af2030(0x40));
                    At<std::uint64_t>(z, 0x24) = 0;
                    At<std::uint64_t>(z, 0x2c) = 0;
                    At<std::uint64_t>(z, 0x34) = 0;
                    At<std::uint32_t>(z, 0x20) = pos;
                    TreePair res;
                    sub_140270cd0(&res, S + 0x91b8, yn, pos);
                    if (res.parent == nullptr) {
                        NodeFree(z, 0x40);
                        rec = res.pos;
                    } else {
                        bool left = res.pos != nullptr || hdr == res.parent;
                        if (!left) left = pos < At<std::uint32_t>(res.parent, 0x20);
                        sub_140aecde0(left, z, res.parent, hdr);
                        At<std::uint64_t>(S, 0x91e0) += 1;
                        rec = z;
                    }
                }
                At<std::uint32_t>(rec, 0x28) = row;
                At<std::uint32_t>(rec, 0x24) = col;
                At<std::uint32_t>(rec, 0x2c) = w;
                std::uint8_t base = static_cast<std::uint8_t>(sub_14073eb40(item, 0x24));
                std::uint8_t rowsel = static_cast<std::uint8_t>(sub_14073eb40(item, 0x25));
                At<std::uint32_t>(rec, 0x30) = rowsel * w + base;
                std::uint32_t v1 = frame3[1];
                At<std::int32_t>(rec, 0x38) += 1;
                At<std::uint32_t>(rec, 0x34) = v1;
            }
            if (At<std::uint8_t>(At<char*>(ctx, 0x20), 0x848) != 0) {
                bool watch = false;
                if (sub_14073eba0(item, 4) == 0x1b || sub_14073eba0(item, 4) == 0x1f ||
                    sub_14073eba0(item, 4) == 0x45 || sub_14073eba0(item, 4) == 0x46 ||
                    sub_14073eba0(item, 4) == 0x47 || sub_14073eba0(item, 4) == 0x4f) {
                    watch = true;
                } else if (id > 0xebc) {
                    watch = false;
                } else if (id > 0xe8b) {
                    watch = ((0x1400000000005ull >> ((id - 0xe8c) & 63)) & 1) != 0;
                } else if (id == 0xdaa) {
                    watch = true;
                } else if (id > 0xdaa) {
                    watch = id == 0xe08;
                } else {
                    watch = id == 0xcc6 || id == 0xda8;
                }
                if (watch) {
                    // static std::map<u32, u64> of last logged frame state.
                    if (__atomic_load_n(GB_GP(std::uint8_t, 0x140dee298), __ATOMIC_ACQUIRE) == 0 &&
                        sub_140af2500(GB_GP(void, 0x140dee298)) != 0) {
                        InitEmptyTree(*GB_G(char**, 0x140d095d0));
                        sub_140001460(sub_1401e3ff0);
                        sub_140af2630(GB_GP(void, 0x140dee298));
                    }
                    char* M = *GB_G(char**, 0x140d095d0);
                    const std::uint32_t tf = At<std::uint16_t>(tile, 0x1a);
                    const std::uint32_t masked = tf & 0x260;
                    const std::uint64_t state = (static_cast<std::uint64_t>(masked) << 32) | t;
                    char* const hdr = M + 8;
                    char* root = At<char*>(M, 0x10);
                    char* yn = hdr;
                    bool skip_log = false;
                    if (root != nullptr) {
                        for (char* n = root; n != nullptr;) {
                            if (At<std::uint32_t>(n, 0x20) < pos) {
                                n = At<char*>(n, 0x18);
                            } else {
                                yn = n;
                                n = At<char*>(n, 0x10);
                            }
                        }
                        if (yn != hdr) {
                            if (pos >= At<std::uint32_t>(yn, 0x20) && At<std::uint64_t>(yn, 0x24) == state)
                                skip_log = true;
                            yn = hdr;
                        }
                        if (!skip_log) {
                            for (char* n = root; n != nullptr;) {
                                if (At<std::uint32_t>(n, 0x20) < pos) {
                                    n = At<char*>(n, 0x18);
                                } else {
                                    yn = n;
                                    n = At<char*>(n, 0x10);
                                }
                            }
                        }
                    }
                    if (!skip_log) {
                        char* rec;
                        if (yn != hdr && pos >= At<std::uint32_t>(yn, 0x20)) {
                            rec = yn;
                        } else {
                            char* z = static_cast<char*>(sub_140af2030(0x30));
                            At<std::uint64_t>(z, 0x24) = 0;
                            At<std::uint32_t>(z, 0x20) = pos;
                            TreePair res;
                            sub_1402709e0(&res, *GB_G(char**, 0x140d095d0), yn, pos);
                            if (res.parent == nullptr) {
                                NodeFree(z, 0x30);
                                rec = res.pos;
                            } else {
                                char* M2 = *GB_G(char**, 0x140d095d0);
                                bool left = res.pos != nullptr || res.parent == M2 + 8;
                                if (!left) left = pos < At<std::uint32_t>(res.parent, 0x20);
                                sub_140aecde0(left, z, res.parent, M2 + 8);
                                M2 = *GB_G(char**, 0x140d095d0);
                                At<std::uint64_t>(M2, 0x28) += 1;
                                rec = z;
                            }
                        }
                        At<std::uint64_t>(rec, 0x24) = state;
                        std::uint8_t base = static_cast<std::uint8_t>(sub_14073eb40(item, 0x24));
                        std::uint8_t rowsel = static_cast<std::uint8_t>(sub_14073eb40(item, 0x25));
                        sub_140305160(GB_GP(const char, 0x140c066b8), uid, static_cast<std::uint32_t>(x),
                                      static_cast<std::uint32_t>(y), static_cast<std::uint32_t>(At<std::uint16_t>(tile, 0x1a)),
                                      (masked >> 6) & 1, t, rowsel * w + base, w);
                    }
                }
            }
        }

        // LABEL_70: statistics / per-id records
        if ((flags >> 24) != 0) {
            char* S = At<char*>(ctx, 0x20);
            At<std::int32_t>(S, 0x658) += 1;
            At<std::uint32_t>(S, 0x65c) = frame3[0];
            At<std::uint32_t>(S, 0x660) = At<std::uint16_t>(tile, 0x1a);
            At<std::uint32_t>(S, 0x664) = w;
        }
        if (static_cast<std::uint8_t>(flags >> 16) != 0) {
            struct Capture {
                char* item;
                std::uint32_t* w;
                const std::uint32_t* frame3;
                char* tile;
            } cap{item, &w, frame3, tile};
            std::uint32_t key = uid;
            void* v = sub_14023a460(At<char*>(ctx, 0x20) + 0x1d00, &key);
            sub_1401e6680(&cap, v);
            v = sub_14023a5b0(At<char*>(ctx, 0x20) + 0x1d30, &pos);
            sub_1401e6680(&cap, v);
        }
        if (static_cast<std::uint8_t>(flags >> 8) == 0) return;
        {
            std::uint32_t key = uid;
            std::uint32_t* rec = static_cast<std::uint32_t*>(sub_14023a460(At<char*>(ctx, 0x20) + 0x1ca0, &key));
            rec[0] += 1;
            rec[1] = frame3[0];
            rec[2] = w;
            std::uint32_t tf = At<std::uint16_t>(tile, 0x1a);
            char* p = At<char*>(tile, 0x28);
            std::uint32_t has;
            if (p != nullptr) {
                rec[3] = At<std::uint32_t>(p, 0x8c);
                rec[4] = At<std::uint32_t>(p, 0x88);
                has = 1;
            } else {
                At<std::uint64_t>(rec, 0xc) = 0;
                has = 0;
            }
            rec[5] = At<std::uint32_t>(tile, 0xe8);
            rec[7] = has;
            rec[6] = tf;
            std::uint64_t* dst = static_cast<std::uint64_t*>(sub_14023a5b0(At<char*>(ctx, 0x20) + 0x1cd0, &pos));
            std::uint64_t q0 = reinterpret_cast<std::uint64_t*>(rec)[0];
            std::uint64_t q1 = reinterpret_cast<std::uint64_t*>(rec)[1];
            dst[0] = q0;
            dst[1] = q1;
            std::uint64_t q2 = reinterpret_cast<std::uint64_t*>(rec)[2];
            std::uint64_t q3 = reinterpret_cast<std::uint64_t*>(rec)[3];
            dst[2] = q2;
            dst[3] = q3;
        }
    }
}

// 0x140272e00
bool sub_140272e00(void* /*functor*/, void* entry, const std::int32_t* id) {
    return EntryMatches(entry, id);
}

// 0x140272f70: entry = ctx[0]->(+0x68 vector of 248-byte entries)[*index]
bool sub_140272f70(void** functor, const std::uint64_t* index, const std::int32_t* id) {
    char* entry = At<char*>(functor[0], 0x68) + 0xf8 * *index;
    return EntryMatches(entry, id);
}

// 0x1402730f0 / 0x140273880
void* AppSingleton() { return App(); }
void* AppSingleton2() { return App(); }

// 0x140273160
void* AppField810() { return App() + 0x810; }

// 0x1402731d0 / 0x140273600
std::uint32_t AppSelectByFlag1e4_ViaGetter() {
    char* app = App();
    if (At<std::uint8_t>(app, 0x1e4) == 0) {
        char* a = static_cast<char*>(sub_140008d50());
        return At<std::uint32_t>(a, 0x1d4);
    }
    char* a = static_cast<char*>(sub_140008d50());
    return At<std::uint32_t>(a, 0x1cc);
}
std::uint32_t AppSelectByFlag1e4_ViaGetter2() {
    char* app = App();
    if (At<std::uint8_t>(app, 0x1e4) == 0) {
        char* a = static_cast<char*>(sub_140008d50());
        return At<std::uint32_t>(a, 0x1d4);
    }
    char* a = static_cast<char*>(sub_140008d50());
    return At<std::uint32_t>(a, 0x1cc);
}

// 0x140273260
std::uint32_t AppField1e8() { return At<std::uint32_t>(App(), 0x1e8); }

// 0x1402732d0: sin(2 * C * ((app+0x1cc % period) / period))
float AppPhaseSin(void* /*functor*/, const std::uint32_t* period_ptr) {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    std::uint32_t period = *period_ptr;
    if (app == nullptr) app = App();
    std::uint32_t t = At<std::uint32_t>(app, 0x1cc);
    std::uint32_t rem = t % period;
    float fp = static_cast<float>(static_cast<std::int32_t>(period));
    float fr = static_cast<float>(static_cast<std::int32_t>(rem));
    double d = static_cast<double>(fr / fp);
    d = d * GB_G(const double, 0x140c0a8a8);
    d = d + d;
    return static_cast<float>(sin(d));
}

// 0x140273380
std::uint32_t AppNotFlag1e4() { return static_cast<std::uint8_t>(At<std::uint8_t>(App(), 0x1e4) ^ 1); }

// 0x1402733f0 / 0x140273480 / 0x140273770 / 0x1402738f0
static inline std::uint32_t AppSelectByArg(const std::int32_t* sel) {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    std::int32_t s = *sel;
    if (app == nullptr) app = App();
    if (s == 0) return At<std::uint32_t>(app, 0x1cc);
    return At<std::uint32_t>(app, 0x1d4);
}
std::uint32_t AppSelectByArgA(void*, const std::int32_t* sel) { return AppSelectByArg(sel); }
std::uint32_t AppSelectByArgB(void*, const std::int32_t* sel) { return AppSelectByArg(sel); }
std::uint32_t AppSelectByArgC(void*, const std::int32_t* sel) { return AppSelectByArg(sel); }
std::uint32_t AppSelectByArgD(void*, const std::int32_t* sel) { return AppSelectByArg(sel); }

// 0x140273510 / 0x140273690 / 0x140273700
std::uint32_t AppField1ccA() { return At<std::uint32_t>(App(), 0x1cc); }
std::uint32_t AppField1ccB() { return At<std::uint32_t>(App(), 0x1cc); }
std::uint32_t AppField1ccC() { return At<std::uint32_t>(App(), 0x1cc); }

// 0x140273580
std::uint32_t AppSelectByFlag1e4() {
    char* app = App();
    if (At<std::uint8_t>(app, 0x1e4) == 0) return At<std::uint32_t>(app, 0x1d4);
    return At<std::uint32_t>(app, 0x1cc);
}

// 0x140273800
float AppField1ecUnlessFlag() {
    char* app = App();
    if (At<std::uint8_t>(app, 0x1e4) == 0) return At<float>(app, 0x1ec);
    return 0.0f;
}

// 0x140273980: random avatar from the linked list kept in the map at obj+0x18
// (node key +0x20, value +0x28, next key +0x24); result looked up in the map
// at obj+0x48 (value pointer, u32 at +0x50).
std::uint32_t PickRandomAvatar(void** functor) {
    char* obj = static_cast<char*>(sub_1401d0bb0(functor[0]));
    char* const hdr = obj + 0x18;

    FunctionSlot rng[3];
    std::memset(rng, 0, sizeof rng);
    U32Vec vec{nullptr, nullptr, nullptr};

    struct RngGuard {
        FunctionSlot* rng;
        bool armed;
        ~RngGuard() {
            if (armed) sub_140001e00(rng);
        }
    } g_rng{rng, true};
    struct VecGuard {
        U32Vec* v;
        bool armed;
        ~VecGuard() {
            if (armed && v->begin != nullptr)
                sub_140af1ff0(v->begin, reinterpret_cast<char*>(v->cap) - reinterpret_cast<char*>(v->begin));
        }
    } g_vec{&vec, true};

    std::uint32_t key = At<std::uint32_t>(obj, 0);
    while (key != At<std::uint32_t>(obj, 8)) {
        char* x = At<char*>(obj, 0x20);
        char* y = hdr;
        if (x == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140c06710));
        while (x != nullptr) {
            if (At<std::uint32_t>(x, 0x20) < key) {
                x = At<char*>(x, 0x18);
            } else {
                y = x;
                x = At<char*>(x, 0x10);
            }
        }
        if (y == hdr || key < At<std::uint32_t>(y, 0x20))
            ThrowInvalidArgument(GB_GP(const char, 0x140c06710));
        if (vec.cap != vec.end) {
            *vec.end = At<std::uint32_t>(y, 0x28);
            ++vec.end;
        } else {
            sub_14009cc70(&vec, &At<std::uint32_t>(y, 0x28));
        }
        key = At<std::uint32_t>(y, 0x24);
        if (reinterpret_cast<char*>(vec.end) - reinterpret_cast<char*>(vec.begin) > 4000000)
            ThrowInvalidArgument(GB_GP(const char, 0x140c06740));
    }

    std::uint32_t picked;
    if (vec.end == vec.begin) {
        picked = 0;
    } else {
        std::int64_t count = (reinterpret_cast<char*>(vec.end) - reinterpret_cast<char*>(vec.begin)) >> 2;
        std::int32_t idx = sub_14075f4c0(rng, 0, static_cast<std::int32_t>(count));
        std::int64_t idx64 = idx;
        if (idx < 0 || static_cast<std::uint64_t>(idx64) >= static_cast<std::uint64_t>(count)) {
            void* e = sub_140af2120(0x10);
            {
                ExceptionGuard g{e};
                sub_140aa9330(e, GB_GP(const char, 0x140c06768));
                g.e = nullptr;
            }
            sub_140af2760(e, *GB_G(void**, 0x140d06a60), GB_GP(void, 0x140aa9490));
        }
        picked = vec.begin[idx64];
    }

    g_vec.armed = false;
    if (vec.begin != nullptr)
        sub_140af1ff0(vec.begin, reinterpret_cast<char*>(vec.cap) - reinterpret_cast<char*>(vec.begin));
    g_rng.armed = false;
    if (rng[2].mgr != nullptr) rng[2].mgr(&rng[2], &rng[2], 3);
    if (rng[1].mgr != nullptr) rng[1].mgr(&rng[1], &rng[1], 3);
    if (rng[0].mgr != nullptr) rng[0].mgr(&rng[0], &rng[0], 3);

    if (picked == 0) return 0;
    char* const hdr2 = obj + 0x48;
    char* x = At<char*>(obj, 0x50);
    if (x != nullptr) {
        char* y = hdr2;
        while (x != nullptr) {
            if (At<std::uint32_t>(x, 0x20) < picked) {
                x = At<char*>(x, 0x18);
            } else {
                y = x;
                x = At<char*>(x, 0x10);
            }
        }
        if (y != hdr2 && picked >= At<std::uint32_t>(y, 0x20))
            return At<std::uint32_t>(At<char*>(y, 0x28), 0x50);
    }
    sub_140b99a80(GB_GP(const char, 0x140c0630a));  // "map::at"
}

// std::function managers for locally stored functors (op 0: typeinfo,
// op 1: functor pointer, op 2: clone where the functor is copyable inline).
namespace {
inline bool ManagerPtrOnly(void** dst, void* src, int op, void* ti) {
    if (op == 0) {
        *dst = ti;
        return false;
    }
    if (op == 1) *dst = src;
    return false;
}
inline bool ManagerCopy8(void** dst, void** src, int op, void* ti) {
    if (op == 0) {
        *dst = ti;
        return false;
    }
    if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        *dst = *src;
    }
    return false;
}
inline bool ManagerCopy16(void** dst, void** src, int op, void* ti) {
    if (op == 0) {
        *dst = ti;
        return false;
    }
    if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        std::uint64_t a = reinterpret_cast<std::uint64_t*>(src)[0];
        std::uint64_t b = reinterpret_cast<std::uint64_t*>(src)[1];
        reinterpret_cast<std::uint64_t*>(dst)[0] = a;
        reinterpret_cast<std::uint64_t*>(dst)[1] = b;
    }
    return false;
}
}  // namespace

// 0x140273d00  Update(...)::{lambda(unsigned int)#1}
bool Mgr_Update_LambdaU32_1(void** d, void* s, int op) { return ManagerPtrOnly(d, s, op, GB_GP(void, 0x140c0f938)); }
// 0x140273d30
std::uint32_t Inv_Update_App1e8(void*, void** arg) { return At<std::uint32_t>(*arg, 0x1e8); }
// 0x140273d40  Update(...)::{lambda(unsigned long long)#2}
bool Mgr_Update_LambdaU64_2(void** d, void* s, int op) { return ManagerPtrOnly(d, s, op, GB_GP(void, 0x140c0f928)); }
// 0x140273d70: 48-bit LCG (drand48 constants) on the state behind refptr 0x140d04bc0
std::uint64_t Lcg48Next() {
    std::uint64_t* st = *GB_G(std::uint64_t**, 0x140d04bc0);
    std::uint64_t v = (*st * 0x5deece66dull + 0xb) & 0xffffffffffffull;
    *st = v;
    return v >> 17;
}
// 0x140273da0  Update(...)::{lambda()#4}
bool Mgr_Update_Lambda_4(void** d, void* s, int op) { return ManagerPtrOnly(d, s, op, GB_GP(void, 0x140c0f918)); }
// 0x140273dd0
char* Inv_Ctx1e38(void** functor) { return static_cast<char*>(functor[0]) + 0x1e38; }
// 0x140273de0  Update(...)::{lambda()#5}
bool Mgr_Update_Lambda_5(void** d, void** s, int op) { return ManagerCopy8(d, s, op, GB_GP(void, 0x140c0f908)); }
// 0x140273e20  Update(...)::{lambda(float,float,std::string const&)#1}
bool Mgr_Update_LambdaFFS_1(void** d, void** s, int op) { return ManagerCopy8(d, s, op, GB_GP(void, 0x140c0f8f8)); }
// 0x140273e60 (typeinfo through refptr 0x140d07290)
bool Mgr_Copy16_A(void** d, void** s, int op) { return ManagerCopy16(d, s, op, *GB_G(void**, 0x140d07290)); }
// 0x140273ea0 (typeinfo through refptr 0x140d07280)
bool Mgr_Copy16_B(void** d, void** s, int op) { return ManagerCopy16(d, s, op, *GB_G(void**, 0x140d07280)); }

// 0x140273ee0 / 0x1402740c0: std::map<int, T> at ctx+0x148 find -> &value or nullptr
static inline char* MapFind148(void** functor, const std::int32_t* key_ptr) {
    char* ctx = static_cast<char*>(functor[0]);
    char* x = At<char*>(ctx, 0x150);
    if (x == nullptr) return x;
    char* const hdr = ctx + 0x148;
    std::int32_t key = *key_ptr;
    char* y = hdr;
    do {
        if (key > At<std::int32_t>(x, 0x20)) {
            x = At<char*>(x, 0x18);
        } else {
            y = x;
            x = At<char*>(x, 0x10);
        }
    } while (x != nullptr);
    if (hdr == y) return x;
    if (key >= At<std::int32_t>(y, 0x20)) return y + 0x28;
    return x;
}
char* Inv_MapFind148_A(void** f, const std::int32_t* k) { return MapFind148(f, k); }
char* Inv_MapFind148_B(void** f, const std::int32_t* k) { return MapFind148(f, k); }

// 0x140273f60  DropFromPlayer(...)::{lambda(int)#1}
bool Mgr_Drop_LambdaInt_1(void** d, void** s, int op) { return ManagerCopy8(d, s, op, GB_GP(void, 0x140c0f8d8)); }
// 0x140273fa0  DropFromPlayer(...)::{lambda()#1}
bool Mgr_Drop_Lambda_1(void** d, void* s, int op) { return ManagerPtrOnly(d, s, op, GB_GP(void, 0x140c0f8c8)); }
// 0x140273fd0  DropFromPlayer(...)::{lambda(unsigned int)#1}
bool Mgr_Drop_LambdaU32_1(void** d, void* s, int op) { return ManagerPtrOnly(d, s, op, GB_GP(void, 0x140c0f8b8)); }
// 0x140274000  DropFromPlayer(...)::{lambda()#2}
bool Mgr_Drop_Lambda_2(void** d, void* s, int op) { return ManagerPtrOnly(d, s, op, GB_GP(void, 0x140c0f8a8)); }
// 0x140274030
void* Inv_Deref(void** functor) { return functor[0]; }
// 0x140274040  DropFromPlayer(...)::{lambda()#3}
bool Mgr_Drop_Lambda_3(void** d, void** s, int op) { return ManagerCopy8(d, s, op, GB_GP(void, 0x140c0f898)); }
// 0x140274080
bool Mgr_Copy8_C0f888(void** d, void** s, int op) { return ManagerCopy8(d, s, op, GB_GP(void, 0x140c0f888)); }

}  // namespace gt::world

GB_HOOK(0x1402719f0, gt::world::TileToggleLambda)
GB_HOOK(0x140272e00, gt::world::sub_140272e00)
GB_HOOK(0x140272f70, gt::world::sub_140272f70)
GB_HOOK(0x1402730f0, gt::world::AppSingleton)
GB_HOOK(0x140273160, gt::world::AppField810)
GB_HOOK(0x1402731d0, gt::world::AppSelectByFlag1e4_ViaGetter)
GB_HOOK(0x140273260, gt::world::AppField1e8)
GB_HOOK(0x1402732d0, gt::world::AppPhaseSin)
GB_HOOK(0x140273380, gt::world::AppNotFlag1e4)
GB_HOOK(0x1402733f0, gt::world::AppSelectByArgA)
GB_HOOK(0x140273480, gt::world::AppSelectByArgB)
GB_HOOK(0x140273510, gt::world::AppField1ccA)
GB_HOOK(0x140273580, gt::world::AppSelectByFlag1e4)
GB_HOOK(0x140273600, gt::world::AppSelectByFlag1e4_ViaGetter2)
GB_HOOK(0x140273690, gt::world::AppField1ccB)
GB_HOOK(0x140273700, gt::world::AppField1ccC)
GB_HOOK(0x140273770, gt::world::AppSelectByArgC)
GB_HOOK(0x140273800, gt::world::AppField1ecUnlessFlag)
GB_HOOK(0x140273880, gt::world::AppSingleton2)
GB_HOOK(0x1402738f0, gt::world::AppSelectByArgD)
GB_HOOK(0x140273980, gt::world::PickRandomAvatar)
GB_HOOK(0x140273d00, gt::world::Mgr_Update_LambdaU32_1)
GB_HOOK(0x140273d30, gt::world::Inv_Update_App1e8)
GB_HOOK(0x140273d40, gt::world::Mgr_Update_LambdaU64_2)
GB_HOOK(0x140273d70, gt::world::Lcg48Next)
GB_HOOK(0x140273da0, gt::world::Mgr_Update_Lambda_4)
GB_HOOK(0x140273dd0, gt::world::Inv_Ctx1e38)
GB_HOOK(0x140273de0, gt::world::Mgr_Update_Lambda_5)
GB_HOOK(0x140273e20, gt::world::Mgr_Update_LambdaFFS_1)
GB_HOOK(0x140273e60, gt::world::Mgr_Copy16_A)
GB_HOOK(0x140273ea0, gt::world::Mgr_Copy16_B)
GB_HOOK(0x140273ee0, gt::world::Inv_MapFind148_A)
GB_HOOK(0x140273f60, gt::world::Mgr_Drop_LambdaInt_1)
GB_HOOK(0x140273fa0, gt::world::Mgr_Drop_Lambda_1)
GB_HOOK(0x140273fd0, gt::world::Mgr_Drop_LambdaU32_1)
GB_HOOK(0x140274000, gt::world::Mgr_Drop_Lambda_2)
GB_HOOK(0x140274030, gt::world::Inv_Deref)
GB_HOOK(0x140274040, gt::world::Mgr_Drop_Lambda_3)
GB_HOOK(0x140274080, gt::world::Mgr_Copy8_C0f888)
GB_HOOK(0x1402740c0, gt::world::Inv_MapFind148_B)
