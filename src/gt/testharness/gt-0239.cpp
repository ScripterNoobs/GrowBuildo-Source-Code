// Batch gt-0239 (work/batches.json index 238): gt-app functions at
// 0x14034a660..0x14035168b.
//
// Translated from rebuild-asm/text/chunks/14034a660.asm (lines 5-623 and
// 4692-5476), out/cache/text.dis and the LSDA of each function (parsed from
// .xdata); Hex-Rays was used as a hint only.
//
//   * 0x14034a660  cached per-key tile-frame info (std::unordered_map<u64,
//                  Entry> at +0x3c0 with lazy compute through the
//                  std::function at +0x138 and 0x140848390; catch (const
//                  std::exception&) counts failures at +0xbc).
//   * 0x14034af50 / 0x14034b040  "TileExtra::GetGrowth" /
//                  "Tile::GetFruitBloomProgressPercent" adapters; throw
//                  std::logic_error through the original runtime.
//   * 0x140350c10..0x140350f70  application-singleton accessors used as plain
//                  function pointers inside std::function (invoker 0x140351000
//                  = jmp [rcx]); the singleton is the 0x115f0-byte object behind
//                  the .refptr slot 0x140d04b70 (ctor 0x1400111d0).
//   * 0x140351010..0x140351680  std::function managers / invokers of small
//                  lambdas (libstdc++ _M_manager protocol: 0 = get type_info,
//                  1 = get functor ptr, 2 = clone, 3 = destroy).
//
// Not converted: 0x14034b1b0 (23 KB "Native world camera" verification
// harness), see the manifest.
#include <cstdint>
#include <cstring>
#include <exception>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

// catch (const std::exception&) needs the COMDAT typeinfo for std::exception,
// whose vptr is __cxxabiv1::__class_type_info's vtable.  Same linkonce replica
// as src/gt/ui/gt-0075.cpp (slots point at the ORIGINAL members, original
// vtable at 0x140d10e70); libsupc++ compares type_info by name, so it matches
// the original std::exception typeinfo 0x140ba6cc0 used by the LSDA of
// 0x14034a660.
__asm__(".section .rdata$_ZTVN10__cxxabiv117__class_type_infoE,\"dr\"\n"
        ".linkonce discard\n"
        ".globl _ZTVN10__cxxabiv117__class_type_infoE\n"
        ".p2align 4\n"
        "_ZTVN10__cxxabiv117__class_type_infoE:\n"
        ".quad 0\n"
        ".quad gb_image_base + 0xd0c5d0\n"   // typeinfo for __cxxabiv1::__class_type_info
        ".quad gb_image_base + 0xa26bc0\n"   // ~__class_type_info (D1)
        ".quad gb_image_base + 0xa26b90\n"   // ~__class_type_info (D0)
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_pointer_p
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_function_p
        ".quad gb_image_base + 0xa293a0\n"   // __do_catch
        ".quad gb_image_base + 0xa29440\n"   // __do_upcast(const __class_type_info*, void**)
        ".quad gb_image_base + 0xa29410\n"   // __do_upcast(..., __upcast_result&)
        ".quad gb_image_base + 0xa294d0\n"   // __do_dyncast
        ".quad gb_image_base + 0xa29550\n"   // __do_find_public_src
        ".text\n");

namespace gt::testharness {
struct Fn239;
}

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                  // __cxa_allocate_exception
void sub_140af2410(void* obj);                            // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* obj, void* ti, void (*dtor)(void*));  // __cxa_throw
void sub_140aa5ba0(void* obj, const char* what);          // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* obj);                            // std::logic_error::~logic_error
[[noreturn]] void sub_140b99cb0();                        // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);        // std::__throw_length_error
void* memcpy(void* dst, const void* src, std::uint64_t n);  // CRT import (thunk 0x1409e1470)
double sin(double);                                        // CRT import (thunk 0x1409e1568)
void sub_1400057b0(void* ctrl);                           // _Sp_counted_base::_M_release
void sub_140ad2440(void* dst, const void* src);           // basic_string::_M_assign
void sub_140ad3540(void* dst, void* src);                 // basic_string::operator=(basic_string&&)
void sub_140acf650(void* str);                            // basic_string::_M_dispose
// _Prime_rehash_policy::_M_need_rehash (pair<bool,size_t> by hidden pointer)
void sub_140a71b40(void* result, const void* policy, std::uint64_t n_bkt, std::uint64_t n_elt,
                   std::uint64_t n_ins);
void** sub_140289520(std::uint64_t n);                    // _M_allocate_buckets (zeroed)
// application singleton
void sub_1400111d0(void* self);                           // ctor (object size 0x115f0)
char* sub_140008d50();                                    // singleton getter
// game / harness code
void* sub_140848390(void* out_shared_ptr, void* info, void* param);
void sub_140349c70(void* param);                          // param destructor
void sub_1407953a0(void* tile_extra, gt::testharness::Fn239* fn);
float sub_140795790(void* frame_pair, void* tile, gt::testharness::Fn239* fn);
// this batch (std::function pieces stored by 0x14034a660/af50/b040)
std::uint32_t sub_140350c10(void* functor, void* arg);    // plain function stored in the functor
std::uint64_t sub_140351010(void* dest, void* src, int op);  // its manager
void sub_140351000();                                     // invoker thunk: jmp qword [rcx]
}

namespace gt::testharness {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

// libstdc++ std::function layout (_Any_data, _M_manager, _M_invoker).
struct Fn239 {
    void* store[2];
    u64 (*manager)(void*, void*, int);
    void* invoker;
};
static_assert(sizeof(Fn239) == 0x20);

// layout: std::__cxx11::basic_string<char> (GCC 16 ABI)
struct Str239 {
    char* p;
    u64 len;
    union {
        u64 cap;
        char buf[16];
    };
};
static_assert(sizeof(Str239) == 0x20);

// Value of the map at owner+0x3c0 (node + 0x10); the same layout is built on
// the stack as the temporary at rsp+0x80.
struct Entry239 {
    void* sp_ptr;       // +0x00 shared_ptr<T>
    void* sp_ctrl;      // +0x08
    u8 b10;             // +0x10 <- info[+0x09]
    u8 b11;             // +0x11 <- info[+0x94]
    u8 unknown_12[2];
    u32 i14[4];         // +0x14 <- info[+0x0c], [+0x88], [+0x90], [+0x8c]
    u8 unknown_24[4];
    Str239 str;         // +0x28 <- info[+0x10]
    i32 i48;            // +0x48 frame-list index
    u8 unknown_4c[4];
};
static_assert(offsetof(Entry239, b10) == 0x10);
static_assert(offsetof(Entry239, i14) == 0x14);
static_assert(offsetof(Entry239, str) == 0x28);
static_assert(offsetof(Entry239, i48) == 0x48);

struct Node239 {
    Node239* next;      // +0x00
    u64 key;            // +0x08
    Entry239 v;         // +0x10
};
static_assert(sizeof(Node239) == 0x60);

// Parameter block passed to 0x140848390, destroyed by 0x140349c70.
struct Param239 {
    Fn239 fn0;          // +0x00
    i32 v20;            // +0x20
    u8 unknown_24[4];
    Fn239 fn28;         // +0x28
    u64 v48;            // +0x48 <- owner[+0x108]
    Fn239 fn50;         // +0x50
    Fn239 fn70;         // +0x70
    Str239 str90;       // +0x90
    u8 b0;              // +0xb0
    u8 unknown_b1[7];
};
static_assert(offsetof(Param239, fn28) == 0x28);
static_assert(offsetof(Param239, v48) == 0x48);
static_assert(offsetof(Param239, fn70) == 0x70);
static_assert(offsetof(Param239, str90) == 0x90);
static_assert(offsetof(Param239, b0) == 0xb0);

namespace {

template <class T>
inline T& F(const void* base, u64 off) {
    return *reinterpret_cast<T*>(const_cast<char*>(static_cast<const char*>(base)) + off);
}

// Lazily constructed application singleton (.refptr slot 0x140d04b70).
struct AppDeleteGuard {
    void* p;
    ~AppDeleteGuard() {
        if (p != nullptr) sub_140af1ff0(p, 0x115f0);
    }
};
inline char* App() {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        {
            AppDeleteGuard g{app};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(void**, 0x140d04b70) = app;
    }
    return app;
}

struct ExceptionAllocGuard {
    void* obj;
    ~ExceptionAllocGuard() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

[[noreturn]] void ThrowLogicError(const char* what) {
    void* obj = sub_140af2120(0x10);
    {
        ExceptionAllocGuard g{obj};
        sub_140aa5ba0(obj, what);
        g.obj = nullptr;
    }
    sub_140af2760(obj, GB_G(void*, 0x140d06a10), sub_140aa5e20);
}

// std::function<...>(&sub_140350c10): functor = {fn ptr, 0}, manager
// 0x140351010 (read by the original from the .rdata slot 0x140c2b258),
// invoker 0x140351000.
struct FnGuard {
    Fn239 f;
    FnGuard() {
        f.store[0] = reinterpret_cast<void*>(&sub_140350c10);
        f.store[1] = nullptr;
        f.manager = &sub_140351010;
        f.invoker = reinterpret_cast<void*>(&sub_140351000);
    }
    ~FnGuard() {
        if (f.manager != nullptr) f.manager(&f, &f, 3);
    }
};

inline void StrFree(Str239* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Temporary entry at rsp+0x80; destructor = landing pad 0x14034aeca and the
// normal-exit cleanup (string first, then the shared_ptr control block).
struct TmpEntry {
    Entry239 e;
    ~TmpEntry() {
        StrFree(&e.str);
        if (e.sp_ctrl != nullptr) sub_1400057b0(e.sp_ctrl);
    }
};

struct ParamHolder {
    Param239 p;
    ~ParamHolder() { sub_140349c70(&p); }
};

// Move the computed shared_ptr into the temporary (non-throwing in the
// original: the release call has no call-site entry).
void TakeResult(Entry239* tmp, void* const* res) noexcept {
    void* old = tmp->sp_ctrl;
    tmp->sp_ptr = res[0];
    tmp->sp_ctrl = res[1];
    if (old != nullptr) sub_1400057b0(old);
}

// Landing pad 0x14034ae99: restore _M_next_resize, destroy the new node.
struct NodeGuard {
    char* owner;
    u64 saved_next_resize;
    Node239* node;
    ~NodeGuard() {
        if (node == nullptr) return;
        F<u64>(owner, 0x3e8) = saved_next_resize;
        sub_140acf650(&node->v.str);
        if (node->v.sp_ctrl != nullptr) sub_1400057b0(node->v.sp_ctrl);
        sub_140af1ff0(node, 0x60);
    }
};

inline Entry239* EntryResult(Node239* n) {
    return n->v.sp_ptr != nullptr ? &n->v : nullptr;
}

}  // namespace

// 0x14034a660: look up (or compute and cache) the entry for `key`.
// Map at owner+0x3c0 (buckets), +0x3c8 (bucket_count), +0x3d0 (before_begin),
// +0x3d8 (element_count), +0x3e0 (rehash policy), +0x3f0 (single bucket);
// vector<void*> at +0x3f8; std::function<void*(u64*)> at +0x138.
Entry239* sub_14034a660(char* owner, u64 key) {
    // --- lookup (_M_find_before_node, small-size path when empty) ---
    if (F<u64>(owner, 0x3d8) != 0) {
        u64 n = F<u64>(owner, 0x3c8);
        u64 bkt = key % n;
        Node239* prev = F<Node239**>(owner, 0x3c0)[bkt];
        if (prev != nullptr) {
            Node239* p = prev->next;
            u64 k = p->key;
            while (k != key) {
                Node239* nx = p->next;
                if (nx == nullptr) goto miss;
                k = nx->key;
                prev = p;
                if (bkt != k % n) goto miss;
                p = nx;
            }
            Node239* found = prev->next;
            if (found != nullptr) return EntryResult(found);
        }
    } else {
        Node239* p = F<Node239*>(owner, 0x3d0);
        if (p != nullptr) {
            Node239* prev = reinterpret_cast<Node239*>(owner + 0x3d0);
            while (p->key != key) {
                Node239* nx = p->next;
                prev = p;
                if (nx == nullptr) goto miss;
                p = nx;
            }
            Node239* found = prev->next;
            if (found != nullptr) return EntryResult(found);
        }
    }
miss:
    TmpEntry tmp;
    tmp.e.sp_ptr = nullptr;
    tmp.e.sp_ctrl = nullptr;
    tmp.e.b10 = 0;
    tmp.e.b11 = 0;
    tmp.e.str.p = tmp.e.str.buf;
    tmp.e.str.len = 0;
    tmp.e.str.buf[0] = 0;
    tmp.e.i48 = 0;
    u64 keycopy = key;
    tmp.e.i14[0] = 0;
    tmp.e.i14[1] = 0;
    tmp.e.i14[2] = 0;
    tmp.e.i14[3] = 0;

    if (F<void*>(owner, 0x148) == nullptr) sub_140b99cb0();
    void* info = F<void* (*)(void*, u64*)>(owner, 0x150)(owner + 0x138, &keycopy);
    if (info != nullptr) {
        u8 kind = F<u8>(info, 0x1c);
        bool go = F<u8>(info, 0xa0) != 0 ? kind != 4 : kind != 0;
        if (go) {
            try {
                ParamHolder ph;
                Param239& p = ph.p;
                p.v20 = 0x21;
                p.fn28.store[0] = nullptr;
                p.fn28.store[1] = nullptr;
                p.fn50.store[0] = nullptr;
                p.fn50.store[1] = nullptr;
                p.fn70.store[0] = nullptr;
                p.fn70.store[1] = nullptr;
                p.str90.p = p.str90.buf;
                p.fn0.store[0] = reinterpret_cast<void*>(&sub_140350c10);
                p.fn0.store[1] = nullptr;
                p.v48 = F<u64>(owner, 0x108);
                p.fn28.manager = nullptr;
                p.fn28.invoker = nullptr;
                p.fn50.manager = nullptr;
                p.fn50.invoker = nullptr;
                p.fn70.manager = nullptr;
                p.fn70.invoker = nullptr;
                p.str90.buf[0] = 0;
                p.str90.len = 0;
                p.b0 = 0;
                p.fn0.manager = &sub_140351010;
                p.fn0.invoker = reinterpret_cast<void*>(&sub_140351000);
                void* res[2];  // shared_ptr returned by hidden pointer
                sub_140848390(res, info, &p);
                TakeResult(&tmp.e, res);
            } catch (const std::exception&) {
                F<i32>(owner, 0xbc) += 1;
            }
        }
    }

    char* src = static_cast<char*>(tmp.e.sp_ptr);
    if (src != nullptr) {
        tmp.e.b10 = F<u8>(src, 0x9);
        tmp.e.b11 = F<u8>(src, 0x94);
        tmp.e.i14[0] = F<u32>(src, 0xc);
        tmp.e.i14[1] = F<u32>(src, 0x88);
        tmp.e.i14[2] = F<u32>(src, 0x90);
        tmp.e.i14[3] = F<u32>(src, 0x8c);
        sub_140ad2440(&tmp.e.str, src + 0x10);
        if (F<u8>(src, 0xac) != 0) {
            void* value = src + 0xb0;
            void** end = F<void**>(owner, 0x400);
            void** cap = F<void**>(owner, 0x408);
            void** begin = F<void**>(owner, 0x3f8);
            if (end != cap) {
                *end = value;
                end += 1;
                F<void**>(owner, 0x400) = end;
            } else {
                // vector<void*>::_M_realloc_append
                u64 bytes = reinterpret_cast<char*>(end) - reinterpret_cast<char*>(begin);
                i64 cnt = static_cast<i64>(bytes) >> 3;
                if (cnt == 0x0fffffffffffffffLL) sub_140b99a30(GB_GP(const char, 0x140c2a6c0));
                u64 grow = cnt != 0 ? static_cast<u64>(cnt) : 1;
                u64 len = static_cast<u64>(cnt) + grow;
                if (len > 0x0fffffffffffffffULL) len = 0x0fffffffffffffffULL;
                char* nb = static_cast<char*>(sub_140af2030(len * 8));
                *reinterpret_cast<void**>(nb + bytes) = value;
                if (bytes != 0) nb = static_cast<char*>(memcpy(nb, begin, bytes));
                void** ne = reinterpret_cast<void**>(nb + bytes + 8);
                if (begin != nullptr)
                    sub_140af1ff0(begin, reinterpret_cast<char*>(cap) - reinterpret_cast<char*>(begin));
                F<char*>(owner, 0x3f8) = nb;
                begin = reinterpret_cast<void**>(nb);
                F<void**>(owner, 0x400) = ne;
                F<char*>(owner, 0x408) = nb + len * 8;
                end = ne;
            }
            tmp.e.i48 = static_cast<i32>((reinterpret_cast<char*>(end) - reinterpret_cast<char*>(begin)) >> 3);
        }
    }

    // --- find or insert the node (operator[] / _M_insert_unique_node) ---
    Entry239* dst;
    {
        u64 n = F<u64>(owner, 0x3c8);
        u64 bkt = key % n;
        u64 bkt_off = bkt * 8;
        Node239* prev = F<Node239**>(owner, 0x3c0)[bkt];
        Node239* found = nullptr;
        if (prev != nullptr) {
            Node239* p = prev->next;
            u64 k = p->key;
            bool hit = true;
            while (k != key) {
                Node239* nx = p->next;
                if (nx == nullptr) { hit = false; break; }
                k = nx->key;
                prev = p;
                if (bkt != k % n) { hit = false; break; }
                p = nx;
            }
            if (hit) found = prev->next;
        }
        if (found != nullptr) {
            dst = &found->v;
        } else {
            Node239* node = static_cast<Node239*>(sub_140af2030(0x60));
            node->key = key;
            node->v.sp_ptr = nullptr;
            node->v.sp_ctrl = nullptr;
            u64 saved = F<u64>(owner, 0x3e8);
            node->next = nullptr;
            std::memset(reinterpret_cast<char*>(node) + 0x20, 0, 0x40);
            node->v.str.p = node->v.str.buf;
            struct {
                u8 need;
                u8 pad[7];
                u64 count;
            } rh;
            sub_140a71b40(&rh, owner + 0x3e0, n, F<u64>(owner, 0x3d8), 1);
            char* buckets;
            if (rh.need != 0) {
                u64 nn = rh.count;
                char* single = owner + 0x3f0;
                {
                    NodeGuard g{owner, saved, node};
                    if (nn == 1) {
                        F<u64>(owner, 0x3f0) = 0;
                        buckets = single;
                    } else {
                        buckets = reinterpret_cast<char*>(sub_140289520(nn));
                    }
                    g.node = nullptr;
                }
                // _M_rehash_aux (unique keys)
                Node239* p = F<Node239*>(owner, 0x3d0);
                F<Node239*>(owner, 0x3d0) = nullptr;
                u64 bbegin_bkt = 0;
                while (p != nullptr) {
                    Node239* cur = p;
                    p = p->next;
                    u64 b = cur->key % nn;
                    Node239** slot = reinterpret_cast<Node239**>(buckets + b * 8);
                    Node239* head = *slot;
                    if (head != nullptr) {
                        cur->next = head->next;
                        (*slot)->next = cur;
                    } else {
                        cur->next = F<Node239*>(owner, 0x3d0);
                        F<Node239*>(owner, 0x3d0) = cur;
                        *slot = reinterpret_cast<Node239*>(owner + 0x3d0);
                        if (cur->next != nullptr)
                            *reinterpret_cast<Node239**>(buckets + bbegin_bkt * 8) = cur;
                        bbegin_bkt = b;
                    }
                }
                char* old = F<char*>(owner, 0x3c0);
                if (single != old) sub_140af1ff0(old, F<u64>(owner, 0x3c8) * 8);
                F<u64>(owner, 0x3c8) = nn;
                F<char*>(owner, 0x3c0) = buckets;
                bkt_off = (key % nn) * 8;
            } else {
                buckets = F<char*>(owner, 0x3c0);
            }
            // _M_insert_bucket_begin
            Node239** slot = reinterpret_cast<Node239**>(buckets + bkt_off);
            if (*slot != nullptr) {
                node->next = (*slot)->next;
                (*slot)->next = node;
            } else {
                Node239* first = F<Node239*>(owner, 0x3d0);
                F<Node239*>(owner, 0x3d0) = node;
                node->next = first;
                if (first != nullptr) {
                    u64 b = first->key % F<u64>(owner, 0x3c8);
                    *reinterpret_cast<Node239**>(buckets + b * 8) = node;
                }
                *slot = reinterpret_cast<Node239*>(owner + 0x3d0);
            }
            F<u64>(owner, 0x3d8) += 1;
            dst = &node->v;
        }
    }

    // --- move the temporary into the entry ---
    void* sp_ptr = tmp.e.sp_ptr;
    void* sp_ctrl = tmp.e.sp_ctrl;
    tmp.e.sp_ptr = nullptr;
    tmp.e.sp_ctrl = nullptr;
    void* old_ctrl = dst->sp_ctrl;
    dst->sp_ptr = sp_ptr;
    dst->sp_ctrl = sp_ctrl;
    if (old_ctrl != nullptr) sub_1400057b0(old_ctrl);
    dst->b10 = tmp.e.b10;
    dst->b11 = tmp.e.b11;
    dst->i14[0] = tmp.e.i14[0];
    dst->i14[1] = tmp.e.i14[1];
    dst->i14[2] = tmp.e.i14[2];
    dst->i14[3] = tmp.e.i14[3];
    sub_140ad3540(&dst->str, &tmp.e.str);
    dst->i48 = tmp.e.i48;
    return dst->sp_ptr == nullptr ? nullptr : dst;
    // ~TmpEntry: free the moved-from string, release the (now null) control block.
}

// 0x14034af50: TileExtra::GetGrowth adapter -> u32 at tile+0x8c after the
// update call 0x1407953a0.
u32 sub_14034af50(char* owner, const u64* key) {
    void** e = reinterpret_cast<void**>(sub_14034a660(owner, *key));
    if (e == nullptr) ThrowLogicError(GB_GP(const char, 0x140c2a6e0));
    char* tile = static_cast<char*>(*e);
    FnGuard fn;
    sub_1407953a0(tile, &fn.f);
    u32 r = F<u32>(tile, 0x8c);
    return r;
}

// 0x14034b040: Tile::GetFruitBloomProgressPercent adapter.
float sub_14034b040(char* owner, const u64* key) {
    void** e = reinterpret_cast<void**>(sub_14034a660(owner, *key));
    if (e == nullptr) ThrowLogicError(GB_GP(const char, 0x140c2a720));
    u64 v108 = F<u64>(owner, 0x108);
    u64 keycopy = *key;
    if (F<void*>(owner, 0x148) == nullptr) sub_140b99cb0();
    void* frame = F<void* (*)(void*, u64*)>(owner, 0x150)(owner + 0x138, &keycopy);
    if (frame == nullptr) ThrowLogicError(GB_GP(const char, 0x140c2a3f0));
    struct {
        void* frame;
        u64 v108;
    } pair{frame, v108};
    FnGuard fn;
    return sub_140795790(&pair, *e, &fn.f);
}

// 0x140350c10: app[+0x1e4] ? app[+0x1cc] : app[+0x1d4] (second read through
// the getter 0x140008d50).
u32 sub_140350c10_impl(void* /*functor*/, void* /*arg*/) {
    char* app = App();
    if (F<u8>(app, 0x1e4) != 0) return F<u32>(sub_140008d50(), 0x1cc);
    return F<u32>(sub_140008d50(), 0x1d4);
}

namespace {
inline float Wave(u32 value, u32 period) {
    float denom = static_cast<float>(static_cast<i32>(period));
    float num = static_cast<float>(static_cast<i32>(value % period));
    double d = static_cast<double>(num / denom) * GB_G(const double, 0x140c2b280);  // pi
    d = d + d;
    return static_cast<float>(sin(d));
}
}  // namespace

// 0x140350ca0: sin(2*pi*(app[+0x1cc] % period) / period).
float sub_140350ca0(void* /*functor*/, u32 period) {
    char* app = App();
    return Wave(F<u32>(app, 0x1cc), period);
}

// 0x140350d50: same with app[+0x1d4].
float sub_140350d50(void* /*functor*/, u32 period) {
    char* app = App();
    return Wave(F<u32>(app, 0x1d4), period);
}

// 0x140350e00: !app[+0x1e4].
u32 sub_140350e00(void* /*functor*/) {
    char* app = App();
    return static_cast<u8>(F<u8>(app, 0x1e4) ^ 1);
}

// 0x140350e70: which == 0 ? app[+0x1cc] : app[+0x1d4].
u32 sub_140350e70(void* /*functor*/, i32 which) {
    char* app = App();
    if (which == 0) return F<u32>(app, 0x1cc);
    return F<u32>(app, 0x1d4);
}

// 0x140350f00 / 0x140350f70
u32 sub_140350f00(void* /*functor*/) { return F<u32>(App(), 0x1d4); }
u32 sub_140350f70(void* /*functor*/) { return F<u32>(App(), 0x1cc); }

namespace {
// Manager for a locally stored 8-byte trivially copyable functor.
inline u64 ManageLocal8(void** dest, void** src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}
// Manager for an empty functor (no clone/destroy work).
inline u64 ManageEmpty(void** dest, void* src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}
}  // namespace

#define GB239_MGR8(VA, TI)                                                  \
    u64 sub_##VA(void** dest, void** src, int op) {                         \
        return ManageLocal8(dest, src, op, GB_GP(void, TI));                \
    }
#define GB239_MGR8_SLOT(VA, SLOT)                                           \
    u64 sub_##VA(void** dest, void** src, int op) {                         \
        return ManageLocal8(dest, src, op, GB_G(void*, SLOT));              \
    }
#define GB239_MGR0(VA, TI)                                                  \
    u64 sub_##VA(void** dest, void* src, int op) {                          \
        return ManageEmpty(dest, src, op, GB_GP(void, TI));                 \
    }

GB239_MGR8(140351010_impl, 0x140c2db80)
GB239_MGR8(140351060, 0x140c2db70)
GB239_MGR8(1403510b0, 0x140c2db60)
GB239_MGR8(140351120, 0x140c2db50)
GB239_MGR8(140351160, 0x140c2db40)
GB239_MGR8(1403511b0, 0x140c2db30)
GB239_MGR8(1403511f0, 0x140c2db20)
GB239_MGR8_SLOT(140351270, 0x140d07920)
GB239_MGR8(1403512b0, 0x140c2db10)
GB239_MGR8(1403513e0, 0x140c2dad0)
GB239_MGR8(1403514f0, 0x140c2dac0)
GB239_MGR8(140351540, 0x140c2dab0)
GB239_MGR8_SLOT(140351640, 0x140d078e0)
GB239_MGR0(140351300, 0x140c2db00)
GB239_MGR0(140351380, 0x140c2daf0)
GB239_MGR0(1403513b0, 0x140c2dae0)

// 0x140351240: empty-functor manager, type_info from the slot 0x140d07910.
u64 sub_140351240(void** dest, void* src, int op) {
    return ManageEmpty(dest, src, op, GB_G(void*, 0x140d07910));
}

// 0x140351580: manager for a locally stored 16-byte functor.
u64 sub_140351580(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d07900);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        void* a = src[0];
        void* b = src[1];
        dest[0] = a;
        dest[1] = b;
    }
    return 0;
}

// 0x140351050: (*functor)[+0x108].
u64 sub_140351050(char* const* functor) { return F<u64>(*functor, 0x108); }

// 0x1403510a0 / 0x1403511a0: return the captured pointer.
void* sub_1403510a0(void* const* functor) { return *functor; }
void* sub_1403511a0(void* const* functor) { return *functor; }

// 0x1403510f0: address of tile (x, y): grid = (*functor)[+0x110];
// grid[+0x68] + (y * width(+0x38) + x) * 0xf8.
char* sub_1403510f0(char* const* functor, const i32* x, const i32* y) {
    i64 xx = *x;
    char* grid = F<char*>(*functor, 0x110);
    i64 yy = *y;
    u64 width = F<u32>(grid, 0x38);
    i64 idx = yy * static_cast<i64>(width) + xx;
    return F<char*>(grid, 0x68) + idx * 0xf8;
}

// 0x140351230: returns 0.
u64 sub_140351230() { return 0; }

// 0x1403512f0: obj ? obj[+0x74] : 0.
u32 sub_1403512f0(void* /*functor*/, char* const* obj) {
    char* o = *obj;
    if (o == nullptr) return 0;
    return F<u32>(o, 0x74);
}

// 0x140351330: set the cell size of a grid-like object from (w, h).
void sub_140351330(void* /*functor*/, char* const* obj, const i32* w, const i32* h) {
    char* o = *obj;
    if (o == nullptr) return;
    i32 hh = *h;
    i32 total = F<i32>(o, 0x24);
    i32 ww = *w;
    i32 q1 = total / ww;
    F<float>(o, 0x7c) = static_cast<float>(ww);
    F<float>(o, 0x80) = static_cast<float>(hh);
    F<i32>(o, 0x74) = q1;
    F<i32>(o, 0x78) = total / hh;
}

namespace {
// Saturating float->int->float truncation used by 0x140351420.
inline float TruncSat(float v) {
    if (__builtin_isnan(v)) return 0.0f;
    if (v >= 2147483648.0f) return 2147483648.0f;
    if (-2147483648.0f >= v) return -2147483648.0f;
    return static_cast<float>(static_cast<i32>(v));
}
}  // namespace

// 0x140351420: world -> cell transform of a point; returns a packed vec2.
u64 sub_140351420(float* const* functor, const float* pt) {
    const float* m = *functor;
    float x = pt[0];
    float y = pt[1];
    x = x - m[0];
    x = x + m[4];
    x = x * m[2];
    y = y - m[1];
    y = y + m[5];
    y = y * m[3];
    float rx = TruncSat(x);
    float ry = TruncSat(y);
    u32 bx;
    u32 by;
    std::memcpy(&bx, &rx, 4);
    std::memcpy(&by, &ry, 4);
    return static_cast<u64>(bx) | (static_cast<u64>(by) << 32);
}

// 0x140351530: (*functor)[+0x8] as float.
float sub_140351530(float* const* functor) { return (*functor)[2]; }

// 0x1403515c0: forward a record to the std::function at obj+0x360 and count
// it (+0xd0), or count a drop (+0xb8) when that function is empty.
void sub_1403515c0(char* const* functor, const char* rec) {
    char* o = *functor;
    if (F<void*>(o, 0x370) == nullptr) {
        F<i32>(o, 0xb8) += 1;
        return;
    }
    u64 a48 = F<u64>(rec, 0x8);
    float a40 = F<float>(rec, 0x4);
    i32 a44 = F<i32>(rec, 0x10);
    i32 a3c = F<i32>(rec, 0x0);
    F<void (*)(void*, i32*, float*, u64*, i32*)>(o, 0x378)(o + 0x360, &a3c, &a40, &a48, &a44);
    F<i32>(*functor, 0xd0) += 1;
}

// 0x140351680: ++(*functor)[+0xb8].
void sub_140351680(char* const* functor) { F<i32>(*functor, 0xb8) += 1; }

}  // namespace gt::testharness

GB_HOOK(0x14034a660, gt::testharness::sub_14034a660)
GB_HOOK(0x14034af50, gt::testharness::sub_14034af50)
GB_HOOK(0x14034b040, gt::testharness::sub_14034b040)
GB_HOOK(0x140350c10, gt::testharness::sub_140350c10_impl)
GB_HOOK(0x140350ca0, gt::testharness::sub_140350ca0)
GB_HOOK(0x140350d50, gt::testharness::sub_140350d50)
GB_HOOK(0x140350e00, gt::testharness::sub_140350e00)
GB_HOOK(0x140350e70, gt::testharness::sub_140350e70)
GB_HOOK(0x140350f00, gt::testharness::sub_140350f00)
GB_HOOK(0x140350f70, gt::testharness::sub_140350f70)
GB_HOOK(0x140351010, gt::testharness::sub_140351010_impl)
GB_HOOK(0x140351050, gt::testharness::sub_140351050)
GB_HOOK(0x140351060, gt::testharness::sub_140351060)
GB_HOOK(0x1403510a0, gt::testharness::sub_1403510a0)
GB_HOOK(0x1403510b0, gt::testharness::sub_1403510b0)
GB_HOOK(0x1403510f0, gt::testharness::sub_1403510f0)
GB_HOOK(0x140351120, gt::testharness::sub_140351120)
GB_HOOK(0x140351160, gt::testharness::sub_140351160)
GB_HOOK(0x1403511a0, gt::testharness::sub_1403511a0)
GB_HOOK(0x1403511b0, gt::testharness::sub_1403511b0)
GB_HOOK(0x1403511f0, gt::testharness::sub_1403511f0)
// 0x140351230 not hooked: 3-byte entry, --check cannot patch it.
GB_HOOK(0x140351240, gt::testharness::sub_140351240)
GB_HOOK(0x140351270, gt::testharness::sub_140351270)
GB_HOOK(0x1403512b0, gt::testharness::sub_1403512b0)
GB_HOOK(0x1403512f0, gt::testharness::sub_1403512f0)
GB_HOOK(0x140351300, gt::testharness::sub_140351300)
GB_HOOK(0x140351330, gt::testharness::sub_140351330)
GB_HOOK(0x140351380, gt::testharness::sub_140351380)
GB_HOOK(0x1403513b0, gt::testharness::sub_1403513b0)
GB_HOOK(0x1403513e0, gt::testharness::sub_1403513e0)
GB_HOOK(0x140351420, gt::testharness::sub_140351420)
GB_HOOK(0x1403514f0, gt::testharness::sub_1403514f0)
GB_HOOK(0x140351530, gt::testharness::sub_140351530)
GB_HOOK(0x140351540, gt::testharness::sub_140351540)
GB_HOOK(0x140351580, gt::testharness::sub_140351580)
GB_HOOK(0x1403515c0, gt::testharness::sub_1403515c0)
GB_HOOK(0x140351640, gt::testharness::sub_140351640)
GB_HOOK(0x140351680, gt::testharness::sub_140351680)
