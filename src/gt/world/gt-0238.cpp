// Batch gt-0238 (index 237): gt::NativeDrawTileHost (vtable 0x140c2b078,
// typeinfo 0x140c2af80 "N2gt18NativeDrawTileHostE", base gt::DrawTileHost)
// members and helpers at 0x140344d10..0x14034a651: ChooseVisual_SmartEdge,
// DrawObject, the string-keyed config map (std::map<std::string,std::string>)
// internals, the tile record deque/map bookkeeping, the callbacks struct
// move-assignment, constructor and destructors.
// Translated from out/cache/text.dis (objdump of out/base.exe); the ida-full
// Hex-Rays output was used as a hint only.  Object layouts are only partially
// known, so fields are reached by offset (GB_FIELD) with "layout:" comments.
//
// std::function layout (GCC): _Any_data storage[16] +0x00, _M_manager +0x10,
// _M_invoker +0x18.  Manager op 3 = destroy functor.
#include <cstdint>
#include <cstring>
#include <new>
#include <string>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime (original instances)
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // std::logic_error::~logic_error
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
void* sub_140aec1b0(void* node);                                  // std::_Rb_tree_decrement
void* sub_140aec260(void* node);                                  // std::_Rb_tree_increment
void sub_140aecde0(bool insert_left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
void sub_140acf650(void* str);                                    // std::string::_M_dispose
void sub_140077ce0(void* ctrl);                                   // _Sp_counted_base::_M_release_last_use_cold
int rand();                                                       // import thunk 0x1409e11d0
double sin(double);                                               // import thunk 0x1409e1568
void* memmove(void*, const void*, std::size_t);                   // import thunk 0x1409e1478

// original code
std::uint64_t sub_14079b0c0(void* pair);
std::uint32_t sub_140755500(void* ctx);
float sub_14082a070(void* frame, void* fn);
std::uint32_t sub_1405c0fd0(void* rng, std::uint32_t n);
void sub_140787fe0(float a, float b, float c, std::int32_t* o1, std::int32_t* o2, std::int32_t* o3);
int sub_1409d5840(char* buf, std::uint64_t size, const char* fmt, ...);  // snprintf
void sub_14015e090(void* out_pair, void* set, void* str);                // std::set<std::string>::insert(string&&)
void sub_140305160(const char* fmt, ...);                                // LogMsg
void sub_14002e8e0(void* obj);                                           // ~SmartEdgeContext
void sub_14009cac0(void* node);
void sub_14009c910(void* node);
void** sub_1403433b0(void** out, void* tree, const char* kd, std::uint64_t kl);  // _M_get_insert_unique_pos
void** sub_140347eb0(void** out, void* tree, void* hint, const char* kd, std::uint64_t kl);
void* sub_140348180(void* tree, void* hint, void* key_tuple);
void* sub_1403538a0(void** out, void* tree, std::uint64_t key);           // map<u64,..>::_M_get_insert_unique_pos
void* sub_140353960(void** out, void* tree, std::uint64_t key);
std::uint64_t sub_140348ff0(void* self, void* obj);
void sub_140343050(void* node);
void sub_140343200(void* node);
void sub_140330cd0(void* callbacks);
void sub_14008c280(void* node);
void sub_14034a3e0(void* self);

// std::function managers / invokers of the original (stored by address)
std::uint64_t sub_140350c10();
std::uint64_t sub_140351010(void*, void*, int);
std::uint64_t sub_140351000(void*);
std::uint64_t sub_140351060(void*, void*, int);
std::uint64_t sub_140351050();
std::uint64_t sub_1403510b0(void*, void*, int);
std::uint64_t sub_1403510a0();
std::uint64_t sub_140351120(void*, void*, int);
std::uint64_t sub_1403510f0();
std::uint64_t sub_140351160(void*, void*, int);
std::uint64_t sub_140352490();
void sub_14002e760(void* ctx);                                           // destroys two std::function (+0x20, +0x0)
void sub_14084b000(void* ctx, void* tex, std::int32_t a3, std::int32_t a4, float a5, float a6,
                   std::uint32_t color, float a8);                       // draw helper
std::uint32_t sub_14073eba0(void* rec, std::uint64_t off);               // item int field
std::uint32_t sub_14073eb40(void* rec, std::uint64_t off);               // item byte field (zero-extended)
std::uint32_t sub_14083d120(void* rec);
std::uint32_t sub_1405c4700(std::uint32_t color, float alpha);
void sub_140075c40(void* str, const char* s, void* alloc);              // std::string(const char*)
std::uint64_t sub_1403511b0(void*, void*, int);
void sub_1403511a0();
std::uint64_t sub_1403511f0(void*, void*, int);
void sub_1403524b0();
std::uint64_t sub_140351240(void*, void*, int);
void sub_140351230();
std::uint64_t sub_140351270(void*, void*, int);
void sub_1403525f0();
std::uint64_t sub_1403512b0(void*, void*, int);
void sub_140352640();
std::uint64_t sub_140351300(void*, void*, int);
void sub_1403512f0();
std::uint64_t sub_140351380(void*, void*, int);
void sub_140351330();
std::uint64_t sub_1403513b0(void*, void*, int);
void sub_140352740();
std::uint64_t sub_1403513e0(void*, void*, int);
void sub_140352760();
std::uint64_t sub_1403514f0(void*, void*, int);
void sub_140351420();
std::uint64_t sub_140351540(void*, void*, int);
void sub_140351530();
std::uint64_t sub_140351580(void*, void*, int);
void sub_140352790();
std::uint64_t sub_140351640(void*, void*, int);
void sub_1403515c0();
std::uint64_t sub_140351690(void*, void*, int);
void sub_140351680();
std::uint64_t sub_140338f00(void*, void*, int);
std::uint64_t sub_140338f90(void*, void*, int);
std::uint64_t sub_140338fd0(void*, void*, int);
std::uint64_t sub_1403fd5e0(void*, void*, int);
std::uint64_t sub_1403391c0(void*, void*, int);
std::uint64_t sub_1403394e0(void*, void*, int);
}

namespace gt::world {
namespace {

#define F(T, B, O) GB_FIELD(T, B, O)

using Mgr = std::uint64_t (*)(void*, void*, int);

// GCC std::function
struct StdFn {
    void* s0;
    void* s1;
    Mgr mgr;
    void* inv;
};
static_assert(sizeof(StdFn) == 0x20);

inline void DestroyFn(StdFn* f) {
    if (f->mgr != nullptr) f->mgr(f, f, 3);
}

// Local std::function: destroyed at scope exit (also on unwind).
struct LocalFn : StdFn {
    ~LocalFn() { DestroyFn(this); }
};

// function& operator=(function&& src): move src into dst, destroy the old
// functor unless its manager is the known trivial one (skip).
inline void MoveAssignFn(StdFn* dst, StdFn* src, Mgr skip) {
    Mgr m = src->mgr;
    void* inv = src->inv;
    void* t0 = nullptr;
    void* t1 = nullptr;
    if (m != nullptr) {
        t0 = src->s0;
        t1 = src->s1;
        src->mgr = nullptr;
        src->inv = nullptr;
    }
    StdFn old;
    old.s0 = dst->s0;
    old.s1 = dst->s1;
    dst->s0 = t0;
    dst->s1 = t1;
    old.mgr = dst->mgr;
    old.inv = dst->inv;
    dst->mgr = m;
    dst->inv = inv;
    if (old.mgr != nullptr && old.mgr != skip) old.mgr(&old, &old, 3);
}

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowLogicError(std::uint64_t msg_va) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, GB_GP(const char, msg_va));
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// std::string::compare core on (data, length) pairs (memcmp, then clamped
// length difference).
std::int32_t StrCompare(const char* ad, std::uint64_t al, const char* bd, std::uint64_t bl) {
    std::uint64_t n = bl <= al ? bl : al;
    if (n != 0) {
        std::int32_t r = std::memcmp(ad, bd, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(al - bl);
    if (d > 0x7fffffffLL) return 0x7fffffff;
    if (d < -0x80000000LL) return static_cast<std::int32_t>(0x80000000u);
    return static_cast<std::int32_t>(d);
}

inline const char* NodeKeyData(char* n) { return F(const char*, n, 0x20); }
inline std::uint64_t NodeKeyLen(char* n) { return F(std::uint64_t, n, 0x28); }

// Locals of ChooseVisual_SmartEdge (0x160 bytes, destructor 0x14002e8e0).
struct SmartEdgeContext {
    StdFn a;                // +0x00
    StdFn b;                // +0x20
    StdFn c;                // +0x40
    StdFn d;                // +0x60
    std::uint64_t cmp1;     // +0x80 (std::less, unused)
    std::uint32_t color1;   // +0x88 rb-tree header
    std::uint32_t pad1;
    void* root1;            // +0x90
    void* left1;            // +0x98
    void* right1;           // +0xa0
    std::uint64_t count1;   // +0xa8
    StdFn e;                // +0xb0
    std::uint64_t cmp2;     // +0xd0
    std::uint32_t color2;   // +0xd8
    std::uint32_t pad2;
    void* root2;            // +0xe0
    void* left2;            // +0xe8
    void* right2;           // +0xf0
    std::uint64_t count2;   // +0xf8
    StdFn f;                // +0x100
    StdFn g;                // +0x120
    StdFn h;                // +0x140
    ~SmartEdgeContext() { sub_14002e8e0(this); }
};
static_assert(sizeof(SmartEdgeContext) == 0x160);

// Argument block handed to sub_140755500: neighbour flags + lookups.
struct SmartEdgeArgs {
    std::uint8_t nb[8];       // +0x00 one flag per neighbour
    std::uint8_t zero[16];    // +0x08
    std::uint64_t unset_18;   // +0x18 (not written by the original)
    std::int32_t w;           // +0x20
    std::int32_t h;           // +0x24
    StdFn getter;             // +0x28 Tile*(int* x, int* y)
    StdFn pred;               // +0x48 int(Tile*)
    ~SmartEdgeArgs() {
        DestroyFn(&pred);
        DestroyFn(&getter);
    }
};
static_assert(sizeof(SmartEdgeArgs) == 0x68);

// Shared-pointer control block release (GCC _Sp_counted_base::_M_release).
inline void SpRelease(char* cb) {
    if (F(std::uint64_t, cb, 0x8) == 0x100000001ull) {
        F(std::uint64_t, cb, 0x8) = 0;
        GB_VCALL(void(void*), cb, 0x10)(cb);
        GB_VCALL(void(void*), cb, 0x18)(cb);
    } else if (__atomic_sub_fetch(&F(std::int32_t, cb, 0x8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(cb);
    }
}

// layout: NativeDrawTileHost +0x3c0 std::unordered_map (buckets +0x3c0,
// bucket count +0x3c8, before_begin +0x3d0, single bucket +0x3f0); node 0x60:
// next +0x0, shared_ptr control +0x18, std::string +0x38.
void DestroyHashNodes(char* self) {
    char* n = F(char*, self, 0x3d0);
    while (n != nullptr) {
        char* cur = n;
        n = F(char*, n, 0x0);
        char* s = F(char*, cur, 0x38);
        if (s != cur + 0x48) sub_140af1ff0(s, F(std::uint64_t, cur, 0x48) + 1);
        char* cb = F(char*, cur, 0x18);
        if (cb != nullptr) SpRelease(cb);
        sub_140af1ff0(cur, 0x60);
    }
}

void DestroyHashBuckets(char* self) {
    char* b = F(char*, self, 0x3c0);
    if (b != self + 0x3f0) sub_140af1ff0(b, F(std::uint64_t, self, 0x3c8) * 8);
}

void DestroyVector(char* self, std::uint64_t off) {
    char* p = F(char*, self, off);
    if (p != nullptr) sub_140af1ff0(p, F(char*, self, off + 0x10) - p);
}

// layout: deque<Rec(24 bytes)> at +0x410: map +0x410, map size +0x418,
// start {cur +0x420, first +0x428, last +0x430, node +0x438},
// finish {cur +0x440, first +0x448, last +0x450, node +0x458}.
void DestroyDeque(char* self) {
    if (F(void*, self, 0x410) == nullptr) return;
    char** node = F(char**, self, 0x438);
    char** end = F(char**, self, 0x458) + 1;
    while (node < end) {
        sub_140af1ff0(*node, 0x1f8);
        ++node;
    }
    sub_140af1ff0(F(void*, self, 0x410), F(std::uint64_t, self, 0x418) * 8);
}

// Members destroyed by the constructor's outer cleanup (and the destructor).
void DestroyCommonMembers(char* self) {
    DestroyVector(self, 0x3f8);
    DestroyHashNodes(self);
    DestroyHashBuckets(self);
    DestroyVector(self, 0x3a0);
    DestroyVector(self, 0x388);
    sub_140330cd0(self + 0x108);
    sub_14008c280(F(void*, self, 0xe8));
}

// std::map<std::uint64_t, T*>::operator[] node lookup/creation as inlined in
// 0x140348ff0 (node 0x30: key +0x20, value +0x28; header = tree + 8).
using GetPosFn = void* (*)(void**, void*, std::uint64_t);
char* MapSubscriptNode(char* tree, std::uint64_t key, GetPosFn getpos) {
    char* header = tree + 0x8;
    char* x = F(char*, tree, 0x10);
    char* y = header;
    while (x != nullptr) {
        if (F(std::uint64_t, x, 0x20) >= key) {
            y = x;
            x = F(char*, x, 0x10);
        } else {
            x = F(char*, x, 0x18);
        }
    }
    if (y != header && key >= F(std::uint64_t, y, 0x20)) return y;

    char* node = static_cast<char*>(sub_140af2030(0x30));
    F(std::uint64_t, node, 0x28) = 0;
    F(std::uint64_t, node, 0x20) = key;
    // _M_get_insert_hint_unique_pos(hint = y, key)
    void* pos[2];
    if (y == header) {
        if (F(std::uint64_t, tree, 0x28) != 0 && F(std::uint64_t, F(char*, tree, 0x20), 0x20) < key) {
            pos[0] = nullptr;
            pos[1] = F(char*, tree, 0x20);
        } else {
            getpos(pos, tree, key);
        }
    } else if (key < F(std::uint64_t, y, 0x20)) {
        if (F(char*, tree, 0x18) == y) {
            pos[0] = y;
            pos[1] = y;
        } else {
            char* before = static_cast<char*>(sub_140aec1b0(y));
            if (F(std::uint64_t, before, 0x20) < key) {
                if (F(void*, before, 0x18) == nullptr) {
                    pos[0] = nullptr;
                    pos[1] = before;
                } else {
                    pos[0] = y;
                    pos[1] = y;
                }
            } else {
                getpos(pos, tree, key);
            }
        }
    } else if (F(std::uint64_t, y, 0x20) < key) {
        if (F(char*, tree, 0x20) == y) {
            pos[0] = nullptr;
            pos[1] = y;
        } else {
            char* after = static_cast<char*>(sub_140aec260(y));
            if (key < F(std::uint64_t, after, 0x20)) {
                if (F(void*, y, 0x18) == nullptr) {
                    pos[0] = nullptr;
                    pos[1] = y;
                } else {
                    pos[0] = after;
                    pos[1] = after;
                }
            } else {
                getpos(pos, tree, key);
            }
        }
    } else {
        pos[0] = y;
        pos[1] = nullptr;
    }
    if (pos[1] != nullptr) {
        char* p = static_cast<char*>(pos[1]);
        bool left = pos[0] != nullptr || p == header || key < F(std::uint64_t, p, 0x20);
        sub_140aecde0(left, node, p, header);
        ++F(std::uint64_t, tree, 0x28);
        return node;
    }
    sub_140af1ff0(node, 0x30);
    return static_cast<char*>(pos[0]);
}

}  // namespace

// 0x140344d10: skin colour of avatar data entry idx (1-based) of the vector
// at +0x3f8; idx 0 or out of range throws (the original faulted there).
std::uint32_t GetSkinColor(char* self, std::uint32_t idx) {
    if (idx != 0) {
        char* begin = F(char*, self, 0x3f8);
        std::uint64_t count =
            static_cast<std::uint64_t>(static_cast<std::int64_t>(F(char*, self, 0x400) - begin) >> 3);
        if (count >= idx) return F(std::uint32_t, F(char*, begin + static_cast<std::uint64_t>(idx - 1) * 8, 0), 0x8);
    }
    // "AvatarData::GetSkinColor on a null Tile+0x38 (original fault)"
    ThrowLogicError(0x140c2a4a8);
}

// 0x140344d90 (vtable slot 21): calls 0x14079b0c0 with the swapped pair.
std::uint64_t SwappedPairCall(void*, const std::uint64_t* p) {
    std::uint64_t q[2];
    q[0] = p[1];
    q[1] = p[0];
    return sub_14079b0c0(q);
}

// 0x140344dc0: animation scale of a tile frame (1.0 when not animating).
float TileFrameAnimScale(char* self, const std::uint64_t* key_in) {
    LocalFn f1;
    f1.s0 = reinterpret_cast<void*>(&sub_140350c10);
    f1.s1 = nullptr;
    f1.mgr = &sub_140351010;
    f1.inv = reinterpret_cast<void*>(&sub_140351000);
    LocalFn f2;
    f2.s0 = self;
    f2.s1 = nullptr;
    f2.mgr = &sub_140351060;
    f2.inv = reinterpret_cast<void*>(&sub_140351050);
    std::uint64_t key = *key_in;
    if (F(void*, self, 0x148) == nullptr) sub_140b99cb0();
    char* fr = reinterpret_cast<char* (*)(void*, std::uint64_t*)>(F(void*, self, 0x150))(self + 0x138, &key);
    if (fr == nullptr) ThrowLogicError(0x140c2a3f0);  // "DrawTile tile index outside the frame list"
    float r = 1.0f;
    if (F(std::uint8_t, fr, 0xc0) != 0) {
        std::uint32_t cur = F(std::uint32_t, fr, 0xdc);
        if (f1.mgr == nullptr) sub_140b99cb0();
        std::uint32_t lim = reinterpret_cast<std::uint32_t (*)(void*)>(f1.inv)(&f1);
        if (cur < lim) {
            F(std::uint8_t, fr, 0xc0) = 0;
            F(std::uint32_t, fr, 0xdc) = 0;
        } else {
            r = sub_14082a070(fr, &f2);
        }
    }
    return r;
}

// 0x140344f80: ChooseVisual_SmartEdge(tile, type) for DrawTile (type 2 only).
std::uint32_t ChooseVisualSmartEdge(char* self, char* tile, std::int32_t type) {
    if (tile == nullptr) ThrowLogicError(0x140c2a4e8);  // "ChooseVisual_SmartEdge(null) ..."
    if (type != 2) ThrowLogicError(0x140c2a528);        // "... only eChooseVisualType 2 ..."

    std::uint64_t p30[2];
    p30[0] = 0;
    p30[1] = F(std::uint64_t, self, 0x108);

    SmartEdgeContext obj;
    std::memset(static_cast<void*>(&obj), 0, sizeof(obj));
    obj.root1 = nullptr;
    obj.left1 = &obj.color1;
    obj.right1 = &obj.color1;
    obj.count1 = 0;
    obj.e.s0 = p30;
    obj.e.s1 = nullptr;
    obj.e.mgr = &sub_1403510b0;
    obj.e.inv = reinterpret_cast<void*>(&sub_1403510a0);
    obj.root2 = nullptr;
    obj.left2 = &obj.color2;
    obj.right2 = &obj.color2;
    obj.count2 = 0;

    SmartEdgeArgs args;
    std::memset(args.nb, 0, sizeof(args.nb));
    std::memset(args.zero, 0, sizeof(args.zero));
    std::uint64_t dims = F(std::uint64_t, F(char*, self, 0x110), 0x38);
    std::memcpy(&args.w, &dims, 8);
    args.getter.s0 = self;
    args.getter.s1 = nullptr;
    args.getter.mgr = &sub_140351120;
    args.getter.inv = reinterpret_cast<void*>(&sub_1403510f0);
    args.pred.s0 = &obj;
    args.pred.s1 = nullptr;
    args.pred.mgr = &sub_140351160;
    args.pred.inv = reinterpret_cast<void*>(&sub_140352490);

    const std::int32_t* dx = GB_GP(const std::int32_t, 0x140c2b020);
    const std::int32_t* dy = GB_GP(const std::int32_t, 0x140c2b000);
    std::uint16_t xy = F(std::uint16_t, tile, 0xe);
    std::int32_t tx = xy & 0xff;
    std::int32_t ty = xy >> 8;
    for (int i = 0; i < 8; ++i) {
        std::int32_t x = dx[i] + tx;
        std::int32_t y = dy[i] + ty;
        std::uint8_t bad = (x == -1) | (y == -1);
        if (bad || x >= args.w || y >= args.h) continue;
        std::int32_t ax = x;
        std::int32_t ay = y;
        if (args.getter.mgr == nullptr) sub_140b99cb0();
        char* t = reinterpret_cast<char* (*)(void*, std::int32_t*, std::int32_t*)>(args.getter.inv)(
            &args.getter, &ax, &ay);
        if (t == nullptr) continue;
        std::uint16_t id = F(std::uint16_t, t, 0x14);
        if (id != 0 && (id & 1) == 0 && (F(std::uint8_t, t, 0x1b) & 8) != 0) {
            args.nb[i] = 1;
            continue;
        }
        if (args.pred.mgr == nullptr) sub_140b99cb0();
        std::uint8_t flag = bad;
        if (reinterpret_cast<std::uint32_t (*)(void*, char*)>(args.pred.inv)(&args.pred, t) == 1 &&
            F(std::int32_t, t, 0xc8) == 1) {
            flag = F(std::uint16_t, t, 0x14) != 0xdaa;
        }
        args.nb[i] = flag;
    }
    return sub_140755500(&args);
}

// 0x140345590 (vtable slot 22): rand() % n, 0 for n == 0.
std::uint32_t RandomMod(void*, std::uint32_t n) {
    if (n == 0) return n;
    return static_cast<std::uint32_t>(rand() % static_cast<std::int32_t>(n));
}

// 0x1403455b0 (vtable slot 23): lo + rand() % (hi - lo), lo when equal.
std::int32_t RandomRange(void*, std::int32_t lo, std::int32_t hi) {
    if (lo == hi) return lo;
    return rand() % (hi - lo) + lo;
}

// 0x1403455e0: lo + rng(+0x4c0)(hi - lo), lo when equal.
std::int32_t RandomRangeRng(char* self, std::int32_t lo, std::int32_t hi) {
    std::uint32_t d = static_cast<std::uint32_t>(hi - lo);
    if (d != 0) d = sub_1405c0fd0(F(void*, self, 0x4c0), d);
    return lo + static_cast<std::int32_t>(d);
}

// 0x140345610: sin(2*pi * (t % period) / period) as float.
float PhaseSin(void*, std::uint32_t period, std::uint32_t t) {
    std::uint32_t rem = t % period;
    float f = static_cast<float>(static_cast<std::int32_t>(rem)) /
              static_cast<float>(static_cast<std::int32_t>(period));
    double v = static_cast<double>(f) * GB_G(double, 0x140c2b280);
    v = v + v;
    return static_cast<float>(sin(v));
}

// 0x140345650: converts three floats to three ints through 0x140787fe0.
std::int32_t* ConvertColor3(void*, float a, float b, float c, std::int32_t* o1, std::int32_t* o2,
                            std::int32_t* o3) {
    std::int32_t r1 = 0;
    std::int32_t r2 = 0;
    std::int32_t r3 = 0;
    sub_140787fe0(a, b, c, &r1, &r2, &r3);
    *o1 = r1;
    *o2 = r2;
    *o3 = r3;
    return o3;
}

// 0x1403456c0: logs a message once per distinct text (set<string> at +0xd8).
void LogOnce(char* self, const char* text, std::uint8_t raw) {
    char buf[256];
    if (raw != 0)
        sub_1409d5840(buf, 0x100, text);
    else
        sub_1409d5840(buf, 0x100, GB_GP(const char, 0x140c2a56f), text);  // "%s"
    std::uint8_t inserted;
    {
        std::string s(buf);
        struct {
            void* it;
            std::uint8_t inserted;
        } res;
        sub_14015e090(&res, self + 0xd8, &s);
        inserted = res.inserted;
    }
    if (inserted != 0) sub_140305160(GB_GP(const char, 0x140c2a56f), buf);
}

// ---------------------------------------------------------------------------
// 0x140345980: gt::NativeDrawTileHost::DrawObject
// ---------------------------------------------------------------------------
namespace {

// Locals of DrawObject: two base std::function members (destroyed by
// 0x14002e760), a float/pointer pair and twelve more std::function members.
struct DrawObjectContext {
    StdFn fn0;            // +0x00 (object, 0x1403511b0/0x1403511a0)
    StdFn fn1;            // +0x20 (self, 0x1403511f0/0x1403524b0)
    std::uint64_t f40;    // +0x40 float self->+0x84 in the low half
    void* p48;            // +0x48 result of self's std::function at +0x340
    StdFn fn[12];         // +0x50 .. +0x1d0 (fn2 .. fn13)
    ~DrawObjectContext() {
        for (int i = 11; i >= 0; --i) DestroyFn(&fn[i]);
        sub_14002e760(this);
    }
};
static_assert(sizeof(DrawObjectContext) == 0x1d0);

// function = lambda: function(lambda).swap(*this), destroy the previous
// functor unless its manager is the known trivial one (skip).
inline void AssignFn(StdFn* f, void* s0, void* s1, Mgr mgr, void* inv, Mgr skip) {
    StdFn old = *f;
    f->s0 = s0;
    f->s1 = s1;
    f->mgr = mgr;
    f->inv = inv;
    if (old.mgr != nullptr && old.mgr != skip) old.mgr(&old, &old, 3);
}

// Result block filled by the draw helper (+0x150 in the original frame).
struct DrawResult {
    std::uint8_t flag;     // +0x00
    std::uint8_t pad[7];
    const char* msg;       // +0x08
    std::uint64_t q10;     // +0x10 (dword at +0x14 counts sub-draws)
    std::uint64_t q18;     // +0x18
};
static_assert(sizeof(DrawResult) == 0x20);

// std::string storage in the original frame, disposed through the original
// _M_dispose (also on unwind).
struct RawString {
    alignas(8) unsigned char b[0x20];
    bool live = false;
    ~RawString() {
        if (live) sub_140acf650(b);
    }
    void Dispose() {
        live = false;
        sub_140acf650(b);
    }
};

// Saturating float -> int32 conversion as inlined by the original
// (NaN -> 0, >= 2^31 -> INT_MAX, <= -2^31 -> INT_MIN).
inline std::uint32_t SatI32(float v) {
    if (__builtin_isnan(v)) return 0;
    if (v >= 2147483648.0f) return 0x7fffffffu;
    if (-2147483648.0f >= v) return 0x80000000u;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(v));
}

}  // namespace

void DrawObject(char* self, std::int32_t idx, float x, float y, float ox, float oy, std::uint8_t flags7,
                float scale, std::uint8_t a9, std::int32_t a10, std::int32_t a11, std::uint8_t a12,
                std::uint8_t a13) {
    ++F(std::int32_t, self, 0xcc);
    if (F(void*, self, 0x330) == nullptr) {
        ++F(std::int32_t, self, 0xb8);
        return;
    }
    void* obj = reinterpret_cast<void* (*)(void*)>(F(void*, self, 0x338))(self + 0x320);
    if (a11 != 0 || F(void*, self, 0x108) == nullptr || obj == nullptr || F(void*, self, 0x1b0) == nullptr ||
        F(void*, self, 0x1d0) == nullptr || F(void*, self, 0x1f0) == nullptr) {
        ++F(std::int32_t, self, 0xb8);
        return;
    }

    void* v118 = obj;     // +0x118 in the original frame
    float pos108[2];      // +0x108 {ox, oy}
    float pos110[2];      // +0x110 {x, y}
    void* pair120[2];     // +0x120
    void* draw130[3];     // +0x130 draw-helper context
    DrawResult res;       // +0x150
    alignas(8) unsigned char t170[0x18];  // +0x170 scratch
    union {
        float f;
        std::int32_t i;
        std::uint8_t b;
    } v104;               // +0x104 scratch
    std::int32_t v100;    // +0x100 scratch

    DrawObjectContext ctx;
    ctx.fn0.s0 = obj;
    ctx.fn0.s1 = nullptr;
    ctx.fn0.mgr = &sub_1403511b0;
    ctx.fn0.inv = reinterpret_cast<void*>(&sub_1403511a0);
    ctx.fn1.s0 = self;
    ctx.fn1.s1 = nullptr;
    ctx.fn1.mgr = &sub_1403511f0;
    ctx.fn1.inv = reinterpret_cast<void*>(&sub_1403524b0);
    ctx.f40 = reinterpret_cast<std::uint64_t>(self);
    ctx.p48 = nullptr;
    std::memset(static_cast<void*>(ctx.fn), 0, sizeof(ctx.fn));
    pos108[0] = ox;
    pos108[1] = oy;
    pos110[0] = x;
    pos110[1] = y;
    {
        float f84 = F(float, self, 0x84);
        std::memcpy(&ctx.f40, &f84, 4);
    }
    if (F(void*, self, 0x350) != nullptr)
        ctx.p48 = reinterpret_cast<void* (*)(void*)>(F(void*, self, 0x358))(self + 0x340);

    AssignFn(&ctx.fn[0], nullptr, nullptr, &sub_140351240, reinterpret_cast<void*>(&sub_140351230),
             &sub_140351240);
    AssignFn(&ctx.fn[1], self, nullptr, &sub_140351270, reinterpret_cast<void*>(&sub_1403525f0), &sub_140351270);
    AssignFn(&ctx.fn[2], self, nullptr, &sub_1403512b0, reinterpret_cast<void*>(&sub_140352640), nullptr);
    AssignFn(&ctx.fn[3], nullptr, nullptr, &sub_140351300, reinterpret_cast<void*>(&sub_1403512f0), nullptr);
    AssignFn(&ctx.fn[4], nullptr, nullptr, &sub_140351380, reinterpret_cast<void*>(&sub_140351330), nullptr);
    AssignFn(&ctx.fn[5], nullptr, nullptr, &sub_1403513b0, reinterpret_cast<void*>(&sub_140352740), nullptr);
    AssignFn(&ctx.fn[6], self, nullptr, &sub_1403513e0, reinterpret_cast<void*>(&sub_140352760), nullptr);
    AssignFn(&ctx.fn[7], v118, nullptr, &sub_1403514f0, reinterpret_cast<void*>(&sub_140351420), nullptr);
    AssignFn(&ctx.fn[8], v118, nullptr, &sub_140351540, reinterpret_cast<void*>(&sub_140351530), nullptr);
    AssignFn(&ctx.fn[9], &v118, &ctx, &sub_140351580, reinterpret_cast<void*>(&sub_140352790), &sub_140351580);
    AssignFn(&ctx.fn[10], self, nullptr, &sub_140351640, reinterpret_cast<void*>(&sub_1403515c0), &sub_140351640);
    AssignFn(&ctx.fn[11], self, nullptr, &sub_140351690, reinterpret_cast<void*>(&sub_140351680), &sub_140351690);
    StdFn& fn3 = ctx.fn[1];   // tex*(u16* id, u8* flag)
    StdFn& fn4 = ctx.fn[2];   // tex*(std::string*)
    StdFn& fn5 = ctx.fn[3];   // int(void** tex)
    StdFn& fn6 = ctx.fn[4];   // void(void** tex, int*, int*)
    StdFn& fn7 = ctx.fn[5];   // void(void** tex, u8*)
    StdFn& fn8 = ctx.fn[6];   // int(int*, int*)
    StdFn& fn9 = ctx.fn[7];   // void*(float* pos)
    StdFn& fn10 = ctx.fn[8];  // float()
    StdFn& fn12 = ctx.fn[10]; // void(record*)

    std::memset(&res, 0, sizeof(res));
    char* list = F(char*, self, 0x108);  // vector<item(0x118)> at +0x8
    if (idx <= 0) return;

    const float zoff = a13 != 0 ? -10.0f : 0.0f;  // xmm6
    if (0.1 > static_cast<double>(scale)) return;

    auto draw = &sub_14084b000;
    auto count = [&]() -> std::uint64_t {
        return static_cast<std::uint64_t>(
            (static_cast<std::int64_t>(F(char*, list, 0x10) - F(char*, list, 0x8)) >> 3) *
            static_cast<std::int64_t>(0xaf8af8af8af8af8bull));
    };

    const std::uint64_t uidx = static_cast<std::uint32_t>(idx);
    std::uint64_t off = 0;
    char* rec = nullptr;
    std::int32_t v40 = 0, v50 = 0;
    void* tex70 = nullptr;
    std::uint8_t b78 = 0;
    float sc = 0.0f;
    std::uint32_t r8 = 0, r11 = 0, r13 = 0, r14 = 0, alpha = 0;
    std::uint32_t cr = 0, cg = 0, cb = 0;
    std::int32_t t = 0;
    void* tex = nullptr;
    void* rec170 = nullptr;
    float hx = 0.0f, hy = 0.0f;
    RawString str;

    if (!(uidx < count())) {
        res.flag = 1;
        res.msg = GB_GP(const char, 0x140c2a578);  // "DrawObject item id outside the item table ..."
        goto L_err;
    }

    // L_67d0
    off = uidx * 0x118;
    rec = F(char*, list, 0x8) + off;
    t = static_cast<std::int32_t>(sub_14073eba0(rec, 4));
    v50 = t;
    pair120[0] = pos108;
    pair120[1] = pos110;
    draw130[0] = pair120;
    draw130[1] = &ctx.f40;
    draw130[2] = &res;
    if (t == 0x13) goto L_6e9c;
L_6866:
    if (a9 != 0) goto L_7025;
L_6874:
    std::memcpy(t170, &idx, 2);
    v104.b = 1;
    if (fn3.mgr == nullptr) sub_140b99cb0();
    tex70 = reinterpret_cast<void* (*)(void*, void*, void*)>(fn3.inv)(&fn3, t170, &v104);
    r13 = sub_14073eb40(rec, 0x24);
    v40 = sub_14073eb40(rec, 0x25);
    switch (static_cast<std::uint32_t>(sub_14073eba0(rec, 0x28))) {
        case 1:
        case 6:
            break;
        case 2:
        case 5:
            v40 += 1;
            r13 += 4;
            break;
        case 3:
        case 7:
        case 8:
        case 9:
            r13 += 3;
            break;
        case 4:
            r13 += 4;
            break;
        default:  // 0, > 9
            r11 = 0;
            r13 = 0;
            v40 = 0;
            break;
    }
    // L_6919
    if (v50 == 0x14) {
        v40 = static_cast<std::int32_t>(static_cast<std::uint32_t>(v40) << ((sub_14073eba0(rec, 0x40) == 3) ? 1 : 0));
    }
    {
        std::int32_t k = static_cast<std::int32_t>(sub_14073eba0(rec, 0));
        v50 = static_cast<std::int32_t>(r13 + ((k == 0xc80) | (k == 0xc58)));
    }
L_6959:
    if (a10 == 0) goto L_6c10;
    r11 = sub_14073eba0(rec, 0x1c);
    b78 = r11 == 0x19;
    if ((flags7 & 8) != 0 && a12 != 0) {
        // L_78c1
        r13 = static_cast<std::uint32_t>(a10);
        r14 = 0;
        goto L_7665;
    }
    r13 = static_cast<std::uint32_t>(a10);
    r14 = r11 == 0x24;
    r8 = r13;
L_69bd:
    v104.f = 0.5f * scale;
    sc = v104.f;
    if (r11 - 0x14 <= 0x13) goto L_70b6;
    if (r11 == 6) goto L_7373;
    if (a13 == 0) goto L_73c2;
L_6a05:
    r13 = r8;
L_6a08:
    alpha = SatI32(static_cast<float>(r13 & 0xff) * 0.7f);
    r13 = (r13 & 0xffffff00u) + alpha;
L_6a63:
    if (r11 == 0x1a) {
        // L_7aad
        draw(draw130, tex70, v50, v40 + 1, sc, sc, r13, zoff);
    }
L_6a7a:
    draw(draw130, tex70, v50, v40, sc, sc, r13, zoff);
    if (idx == 0x7fc) {
        // L_7a59
        draw(draw130, tex70, v50 + 1, v40, sc, sc, r13, zoff);
        if (a10 == 0) goto L_72a5;
        if (a9 != 0) goto L_6ae5;
        goto L_72c0;
    }
L_6ac8:
    if (a10 == 0) goto L_72a5;
L_6ad7:
    if (a9 == 0) goto L_72c0;
L_6ae5:
    if (res.flag != 0) goto L_err;
    return;

L_72a5:
    if (r14 != 0 || b78 != 0) r13 = 0xffffffffu;
    goto L_6ad7;

L_72c0:
    if (idx == 0x70 || idx == 0x263 || idx == 0x65a || idx == 0x7f2 || idx == 0x7f4 || idx == 0x1167 ||
        idx == 0x118a)
        goto L_6ae5;
    if (a13 != 0) goto L_6ae5;
    {
        std::int32_t kind = static_cast<std::int32_t>(sub_14083d120(rec));
        draw(draw130, ctx.p48, kind, 0, scale, scale, r13, 0.0f);
    }
    goto L_6ae5;

L_6c10:  // a10 == 0
    r11 = sub_14073eba0(rec, 0x1c);
    r14 = ((flags7 >> 3) & 1) & a12;
    if (r11 != 0x19) {
        // L_7c3e
        b78 = 0;
        if (r14 != 0) {
            r13 = 0xffffffffu;
            goto L_7665;
        }
        if (r11 == 0x24) goto L_77dd;
        if (idx == 0x65a) goto L_75b2;
        r13 = 0xffffffffu;
        r8 = 0xffffffffu;
        goto L_69bd;
    }
    {
        // Hue cycle over ctx.f40 (degrees): six 60-degree sectors.
        float h;
        std::memcpy(&h, &ctx.f40, 4);
        float f1 = 0.0f;  // xmm1 (rising)
        float f2 = 0.0f;  // xmm2 (falling)
        std::uint32_t sector;
        if (!(360.0f > h)) {
            // L_736a: sector 0 with a rising value of 0
            cg = SatI32(0.0f * 255.0f);
            cr = 0;
            cb = 0xff;
            goto L_color;
        }
        h = h / 60.0f;
        if (-2147483648.0f >= h) {
            // L_78e1: cvttss2si overflow; fraction against INT_MIN
            h = h + 2147483648.0f;
            f2 = 1.0f - h;
            sector = 5;
        } else {
            std::int32_t s = static_cast<std::int32_t>(h);
            h = h - static_cast<float>(s);
            f2 = 1.0f - h;
            f1 = 1.0f - f2;
            sector = static_cast<std::uint32_t>(s);
        }
        switch (sector) {
            case 0:
                cr = 0;
                cg = SatI32(f1 * 255.0f);
                cb = 0xff;
                break;
            case 1:
                cr = 0;
                cg = 0xff;
                cb = SatI32(f2 * 255.0f);
                break;
            case 2:
                cr = SatI32(f1 * 255.0f);
                cg = 0xff;
                cb = 0;
                break;
            case 3:
                cr = 0xff;
                cg = SatI32(f2 * 255.0f);
                cb = 0;
                break;
            case 4:
                cr = 0xff;
                cg = 0;
                cb = SatI32(f1 * 255.0f);
                break;
            default:
                cr = SatI32(f2 * 255.0f);
                cg = 0;
                cb = 0xff;
                break;
        }
    }
L_color:  // L_6d01
    if (r14 != 0) {
        b78 = static_cast<std::uint8_t>(r14);
        r13 = 0xffffffffu;
        goto L_7665;
    }
    if (idx == 0x65a) goto L_75b2;
    v104.f = scale * 0.5f;
    sc = v104.f;
    r13 = ((cg << 16) + (cr << 24) + (cb << 8)) | 0xffu;
    if (a13 != 0) {
        // L_7649
        b78 = a13;
        goto L_6a08;
    }
    b78 = 1;
    goto L_6a7a;

L_7665:
    v104.i = 0;
    {
        std::int32_t c = 0xff;
        std::memcpy(t170, &c, 4);
    }
    if (fn8.mgr == nullptr) sub_140b99cb0();
    {
        using Fn8 = std::int32_t (*)(void*, void*, void*);
        std::int32_t first = reinterpret_cast<Fn8>(fn8.inv)(&fn8, &v104, t170);
        std::int32_t two = 2;
        v104.i = -2;
        std::memcpy(t170, &two, 4);
        if (fn8.mgr == nullptr) sub_140b99cb0();
        std::int32_t dx = reinterpret_cast<Fn8>(fn8.inv)(&fn8, &v104, t170);
        v104.i = -2;
        pos108[0] = static_cast<float>(dx) + pos108[0];
        std::memcpy(t170, &two, 4);
        if (fn8.mgr == nullptr) sub_140b99cb0();
        std::int32_t dy = reinterpret_cast<Fn8>(fn8.inv)(&fn8, &v104, t170);
        r8 = static_cast<std::uint32_t>(first) - 0x100;
        pos108[1] = static_cast<float>(dy) + pos108[1];
        std::uint32_t is24 = r11 == 0x24;
        if (r11 != 0x24 || r14 == 0) {
            // L_7c04
            if (idx == 0x65a && a10 == 0) goto L_75b2;
            r14 = is24;
            goto L_69bd;
        }
    }
L_77dd:
    if (uidx + 1 < count()) {
        // L_7853
        r13 = sub_14073eba0(F(char*, list, 0x8) + off + 0x118, 0x4c);
        if (idx == 0x65a && a10 == 0) goto L_75b2;
        goto L_787c;
    }
    if (idx == 0x65a && a10 == 0) goto L_75b2;
    // L_780f
    r13 = 0;
L_787c:
    v104.f = scale * 0.5f;
    sc = v104.f;
    if (a13 != 0) {
        // L_783f
        r14 = a13;
        r11 = 0x24;
        goto L_6a08;
    }
    r14 = 1;
    goto L_6a7a;

L_70b6:
    if (((0xc0085u >> (r11 - 0x14)) & 1) == 0) goto L_798f;
    if (a9 != 0) {
        // L_793e
        if ((sub_14073eb40(rec, 0x37) & 8) != 0) goto L_798f;
    }
    if (a10 == 0) {
        // L_75ce
        r8 = 0;
        if (uidx + 1 < count()) r8 = sub_14073eba0(F(char*, list, 0x8) + off + 0x118, 0x48);
    }
    // L_70e1
    if (a13 != 0) {
        std::uint32_t a = SatI32(static_cast<float>(r8 & 0xff) * 0.7f);
        a11 = static_cast<std::int32_t>(a);
        r8 = (r8 & 0xffffff00u) + static_cast<std::uint32_t>(a11);
    }
    draw(draw130, tex70, v50, v40, sc, sc, r8, zoff);
    if (a10 != 0) goto L_6ad7;
    if (r11 == 0x26) {
        a10 = -1;
    } else if (uidx + 1 < count()) {
        a10 = static_cast<std::int32_t>(sub_14073eba0(F(char*, list, 0x8) + off + 0x118, 0x4c));
    }
    // L_71fa
    if (a13 != 0) {
        std::uint32_t a = SatI32(static_cast<float>(static_cast<std::uint32_t>(a10) & 0xff) * 0.7f);
        a10 = static_cast<std::int32_t>((static_cast<std::uint32_t>(a10) & 0xffffff00u) + a);
    }
    draw(draw130, tex70, v50 + 1, v40, sc, sc, static_cast<std::uint32_t>(a10), zoff);
    goto L_72a5;

L_798f:
    r13 = r8;
    if (a13 == 0) goto L_6a63;
    goto L_6a05;

L_7373:  // r11 == 6
    {
        std::uint32_t k = sub_14073eba0(rec, 0x6c) - 0x19;
        if (k > 1) {
            if (a13 != 0) goto L_6a05;
            goto L_73c2;
        }
    }
    // L_73fd
    {
        float s16 = scale * 16.0f;
        float half = 0.5f * s16;
        hx = pos108[0] + pos110[0];
        hy = half + pos110[1];
        hy = hy + pos108[1];
        float hp[2] = {hx, hy};
        std::memcpy(t170, hp, 8);
        if (fn9.mgr == nullptr) sub_140b99cb0();
        v40 = static_cast<std::int32_t>(r8);
        rec170 = reinterpret_cast<void* (*)(void*, void*)>(fn9.inv)(&fn9, t170);
        std::memset(t170, 0, 0x14);
        std::int32_t id0 = static_cast<std::int32_t>(sub_14073eba0(rec, 0));
        std::memcpy(t170, &id0, 4);
        if (fn10.mgr == nullptr) sub_140b99cb0();
        float r = reinterpret_cast<float (*)(void*)>(fn10.inv)(&fn10);
        r = r * scale;
        std::memcpy(t170 + 8, &rec170, 8);
        std::memcpy(t170 + 0x10, &a10, 4);
        float hs = 0.5f * r;
        std::memcpy(t170 + 4, &hs, 4);
        if (fn12.mgr == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*, void*)>(fn12.inv)(&fn12, t170);
        ++F(std::int32_t, &res, 0x14);
        r13 = static_cast<std::uint32_t>(v40);
    }
    goto L_6ac8;

L_73c2:
    r13 = r8;
    goto L_6a7a;

L_7025:  // a9 != 0
    if ((sub_14073eb40(rec, 0x37) & 8) == 0) goto L_6874;
    v104.b = 0;
    {
        std::uint16_t two = 2;
        std::memcpy(t170, &two, 2);
    }
    if (fn3.mgr == nullptr) sub_140b99cb0();
    tex70 = reinterpret_cast<void* (*)(void*, void*, void*)>(fn3.inv)(&fn3, t170, &v104);
    v40 = 7;
    v50 = 0xc;
    goto L_6959;

L_6e9c:  // item kind 0x13 (seed)
    if (idx == 0x263 || idx == 0x1167) goto L_6866;
    sub_140075c40(str.b, GB_GP(const char, 0x140c2a5ce), &v104);  // "game/seed.rttex"
    str.live = true;
    if (fn4.mgr == nullptr) sub_140b99cb0();
    tex = reinterpret_cast<void* (*)(void*, void*)>(fn4.inv)(&fn4, str.b);
    str.Dispose();
    std::memcpy(t170, &tex, 8);
    if (fn5.mgr == nullptr) sub_140b99cb0();
    if (reinterpret_cast<std::int32_t (*)(void*, void*)>(fn5.inv)(&fn5, t170) == 1) {
        // L_79d2
        std::memcpy(t170, &tex, 8);
        v100 = 0x10;
        v104.i = 0x10;
        if (fn6.mgr == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*, void*, void*, void*)>(fn6.inv)(&fn6, t170, &v100, &v104);
        std::memcpy(t170, &tex, 8);
        v104.b = 0;
        if (fn7.mgr == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*, void*, void*)>(fn7.inv)(&fn7, t170, &v104);
    }
    {
        // L_6f3c
        std::uint32_t color = static_cast<std::uint32_t>(a10);
        if (a10 == 0) color = sub_14073eba0(rec, 0x48);
        if (a13 != 0) color = sub_1405c4700(color, 0.7f);
        std::int32_t frame = sub_14073eb40(rec, 0x44);
        draw(draw130, tex, frame, 0, scale, scale, color, zoff);
        if (a10 != 0) goto L_6ae5;
        std::uint32_t c2 = sub_1405c4700(sub_14073eba0(rec, 0x4c), 0.6f);
        std::int32_t frame2 = sub_14073eb40(rec, 0x45);
        draw(draw130, tex, frame2, 1, scale, scale, c2, zoff);
    }
    goto L_6ae5;

L_75b2:
    res.flag = 1;
    res.msg = GB_GP(const char, 0x140c2a5e0);  // "DrawObject 0x65a without a WorldObject ..."
L_err:  // L_63c4
    ++F(std::int32_t, self, 0xd4);
    {
        const char* msg = res.msg;
        RawString s;
        sub_140075c40(s.b, msg, draw130);
        s.live = true;
        struct {
            void* it;
            std::uint8_t inserted;
        } ins;
        sub_14015e090(&ins, self + 0xd8, s.b);
        s.Dispose();
        if (ins.inserted != 0) sub_140305160(GB_GP(const char, 0x140c2a644), msg, idx);  // "%s (item %d)"
    }
    return;
}

// 0x140347eb0: std::map<std::string, std::string>::_M_get_insert_hint_unique_pos
// (key passed as data/length).  tree: header +0x8, leftmost +0x18,
// rightmost +0x20, count +0x28.
void** MapStrGetInsertHintPos(void** out, char* tree, char* pos, const char* kd, std::uint64_t kl) {
    char* header = tree + 0x8;
    if (pos == header) {
        if (F(std::uint64_t, tree, 0x28) != 0) {
            char* r = F(char*, tree, 0x20);
            if (StrCompare(NodeKeyData(r), NodeKeyLen(r), kd, kl) < 0) {
                out[0] = nullptr;
                out[1] = r;
                return out;
            }
        }
        sub_1403433b0(out, tree, kd, kl);
        return out;
    }
    if (StrCompare(kd, kl, NodeKeyData(pos), NodeKeyLen(pos)) < 0) {
        if (F(char*, tree, 0x18) == pos) {
            out[0] = pos;
            out[1] = pos;
            return out;
        }
        char* before = static_cast<char*>(sub_140aec1b0(pos));
        if (StrCompare(NodeKeyData(before), NodeKeyLen(before), kd, kl) < 0) {
            if (F(void*, before, 0x18) == nullptr) {
                out[0] = nullptr;
                out[1] = before;
            } else {
                out[0] = pos;
                out[1] = pos;
            }
            return out;
        }
        sub_1403433b0(out, tree, kd, kl);
        return out;
    }
    if (StrCompare(NodeKeyData(pos), NodeKeyLen(pos), kd, kl) < 0) {
        if (F(char*, tree, 0x20) == pos) {
            out[0] = nullptr;
            out[1] = pos;
            return out;
        }
        char* after = static_cast<char*>(sub_140aec260(pos));
        if (StrCompare(kd, kl, NodeKeyData(after), NodeKeyLen(after)) < 0) {
            if (F(void*, pos, 0x18) == nullptr) {
                out[0] = nullptr;
                out[1] = pos;
            } else {
                out[0] = after;
                out[1] = after;
            }
            return out;
        }
        sub_1403433b0(out, tree, kd, kl);
        return out;
    }
    out[0] = pos;
    out[1] = nullptr;
    return out;
}

// 0x140348180: std::map<std::string, std::string>::_M_emplace_hint_unique
// (piecewise_construct, forward_as_tuple(std::move(key)), tuple<>()).
// Node 0x60: key string +0x20, mapped string +0x40.
char* MapStrEmplaceHint(char* tree, char* hint, std::string** key_tuple) {
    char* node = static_cast<char*>(sub_140af2030(0x60));
    std::string* key = new (node + 0x20) std::string(std::move(**key_tuple));
    new (node + 0x40) std::string();
    const char* kd = key->data();
    std::uint64_t kl = key->size();
    void* pos[2];
    sub_140347eb0(pos, tree, hint, kd, kl);
    char* parent = static_cast<char*>(pos[1]);
    if (parent != nullptr) {
        bool left = true;
        if (pos[0] == nullptr && parent != tree + 0x8)
            left = StrCompare(kd, kl, NodeKeyData(parent), NodeKeyLen(parent)) < 0;
        sub_140aecde0(left, node, parent, tree + 0x8);
        ++F(std::uint64_t, tree, 0x28);
        return node;
    }
    key->~basic_string();
    sub_140af1ff0(node, 0x60);
    return static_cast<char*>(pos[0]);
}

// 0x140348490: std::map<std::string, std::string>::operator[](std::string&&).
std::string* MapStrSubscript(char* tree, std::string* key) {
    char* header = tree + 0x8;
    char* x = F(char*, tree, 0x10);
    char* y = header;
    const char* kd = key->data();
    std::uint64_t kl = key->size();
    while (x != nullptr) {
        if (StrCompare(NodeKeyData(x), NodeKeyLen(x), kd, kl) < 0) {
            x = F(char*, x, 0x18);
        } else {
            y = x;
            x = F(char*, x, 0x10);
        }
    }
    if (y == header || StrCompare(kd, kl, NodeKeyData(y), NodeKeyLen(y)) < 0) {
        std::string* tup = key;
        y = static_cast<char*>(sub_140348180(tree, y, &tup));
    }
    return reinterpret_cast<std::string*>(y + 0x40);
}

// 0x1403485a0: move-assignment of the 0x278-byte callbacks struct (48 bytes
// of plain data, an int at +0x90 and 18 std::function members).
void CallbacksMoveAssign(char* dst, char* src) {
    {
        unsigned char head[0x30];  // loaded completely before storing, as the original
        std::memcpy(head, src, 0x30);
        std::memcpy(dst, head, 0x30);
    }
    MoveAssignFn(reinterpret_cast<StdFn*>(dst + 0x30), reinterpret_cast<StdFn*>(src + 0x30), &sub_140338f00);
    MoveAssignFn(reinterpret_cast<StdFn*>(dst + 0x50), reinterpret_cast<StdFn*>(src + 0x50), nullptr);
    MoveAssignFn(reinterpret_cast<StdFn*>(dst + 0x70), reinterpret_cast<StdFn*>(src + 0x70), nullptr);
    F(std::int32_t, dst, 0x90) = F(std::int32_t, src, 0x90);
    MoveAssignFn(reinterpret_cast<StdFn*>(dst + 0x98), reinterpret_cast<StdFn*>(src + 0x98), &sub_140338f90);
    MoveAssignFn(reinterpret_cast<StdFn*>(dst + 0xb8), reinterpret_cast<StdFn*>(src + 0xb8), &sub_140338fd0);
    MoveAssignFn(reinterpret_cast<StdFn*>(dst + 0xd8), reinterpret_cast<StdFn*>(src + 0xd8), nullptr);
    MoveAssignFn(reinterpret_cast<StdFn*>(dst + 0xf8), reinterpret_cast<StdFn*>(src + 0xf8), &sub_1403fd5e0);
    MoveAssignFn(reinterpret_cast<StdFn*>(dst + 0x118), reinterpret_cast<StdFn*>(src + 0x118), &sub_1403fd5e0);
    MoveAssignFn(reinterpret_cast<StdFn*>(dst + 0x138), reinterpret_cast<StdFn*>(src + 0x138), &sub_1403fd5e0);
    MoveAssignFn(reinterpret_cast<StdFn*>(dst + 0x158), reinterpret_cast<StdFn*>(src + 0x158), nullptr);
    MoveAssignFn(reinterpret_cast<StdFn*>(dst + 0x178), reinterpret_cast<StdFn*>(src + 0x178), nullptr);
    MoveAssignFn(reinterpret_cast<StdFn*>(dst + 0x198), reinterpret_cast<StdFn*>(src + 0x198), nullptr);
    MoveAssignFn(reinterpret_cast<StdFn*>(dst + 0x1b8), reinterpret_cast<StdFn*>(src + 0x1b8), nullptr);
    MoveAssignFn(reinterpret_cast<StdFn*>(dst + 0x1d8), reinterpret_cast<StdFn*>(src + 0x1d8), &sub_1403391c0);
    MoveAssignFn(reinterpret_cast<StdFn*>(dst + 0x1f8), reinterpret_cast<StdFn*>(src + 0x1f8), nullptr);
    MoveAssignFn(reinterpret_cast<StdFn*>(dst + 0x218), reinterpret_cast<StdFn*>(src + 0x218), nullptr);
    MoveAssignFn(reinterpret_cast<StdFn*>(dst + 0x238), reinterpret_cast<StdFn*>(src + 0x238), &sub_1403fd5e0);
    MoveAssignFn(reinterpret_cast<StdFn*>(dst + 0x258), reinterpret_cast<StdFn*>(src + 0x258), &sub_1403394e0);
}

// 0x140348f80: std::function move-assignment.
void FunctionMoveAssign(StdFn* dst, StdFn* src) { MoveAssignFn(dst, src, nullptr); }

// 0x140348ff0: per-object draw record: find or create the 24-byte record for
// obj (deque at +0x410, map obj->rec at +0x460, map rec->obj at +0x490) and
// refresh it from obj.
char* ObjectRecord(char* self, char* obj) {
    if (obj == nullptr) return nullptr;
    const std::uint64_t key = reinterpret_cast<std::uint64_t>(obj);
    char* rec = nullptr;
    {
        // map.find(obj)
        char* header = self + 0x468;
        char* x = F(char*, self, 0x470);
        char* y = header;
        while (x != nullptr) {
            if (F(std::uint64_t, x, 0x20) >= key) {
                y = x;
                x = F(char*, x, 0x10);
            } else {
                x = F(char*, x, 0x18);
            }
        }
        if (y != header && key >= F(std::uint64_t, y, 0x20)) rec = F(char*, y, 0x28);
    }
    if (rec == nullptr) {
        // deque.emplace_back()
        char* fnode = F(char*, self, 0x458);
        char* fcur = F(char*, self, 0x440);
        char* ffirst = F(char*, self, 0x448);
        std::int64_t has_node = fnode != nullptr ? 1 : 0;
        std::int64_t idx;
        if (fcur != F(char*, self, 0x450) - 0x18) {
            F(std::uint64_t, fcur, 0x0) = 0;
            F(std::uint64_t, fcur, 0x8) = 0x100000000ull;
            F(std::uint64_t, fcur, 0x10) = 0x100000001ull;
            char* ncur = fcur + 0x18;
            F(char*, self, 0x440) = ncur;
            std::int64_t in_buf = (ncur - ffirst) / 0x18;
            if (ncur == ffirst) ncur = F(char*, fnode - 8, 0) + 0x1f8;
            rec = ncur - 0x18;
            idx = in_buf;
        } else {
            char* snode = F(char*, self, 0x438);
            std::int64_t node_bytes = fnode - snode;
            std::int64_t nodes = node_bytes >> 3;
            std::int64_t size = (F(char*, self, 0x430) - F(char*, self, 0x420)) / 0x18 + 21 * (nodes - has_node) +
                                (fcur - ffirst) / 0x18;
            if (size == 0x555555555555555LL) sub_140b99a30(GB_GP(const char, 0x140c2a690));
            char* map = F(char*, self, 0x410);
            std::uint64_t map_size = F(std::uint64_t, self, 0x418);
            if (map_size - static_cast<std::uint64_t>((fnode - map) >> 3) <= 1) {
                // _M_reallocate_map(1, false)
                std::uint64_t new_num = static_cast<std::uint64_t>(nodes + 2);
                char* new_start;
                std::int64_t n = fnode + 8 - snode;
                if (2 * new_num < map_size) {
                    new_start = map + ((map_size - new_num) >> 1) * 8;
                    if (n > 8)
                        memmove(new_start, snode, static_cast<std::size_t>(n));
                    else if (n == 8)
                        F(std::uint64_t, new_start, 0) = F(std::uint64_t, snode, 0);
                } else {
                    std::uint64_t add = map_size != 0 ? map_size : 1;
                    std::uint64_t new_size = map_size + add + 2;
                    char* new_map = static_cast<char*>(sub_140af2030(new_size * 8));
                    new_start = new_map + ((map_size + add - static_cast<std::uint64_t>(nodes)) >> 1) * 8;
                    if (n > 8)
                        memmove(new_start, snode, static_cast<std::size_t>(n));
                    else if (n == 8)
                        F(std::uint64_t, new_start, 0) = F(std::uint64_t, snode, 0);
                    sub_140af1ff0(map, map_size * 8);
                    F(char*, self, 0x410) = new_map;
                    F(std::uint64_t, self, 0x418) = new_size;
                }
                char* first = F(char*, new_start, 0);
                F(char*, self, 0x438) = new_start;
                fnode = new_start + node_bytes;
                F(char*, self, 0x428) = first;
                F(char*, self, 0x430) = first + 0x1f8;
            }
            char* buf = static_cast<char*>(sub_140af2030(0x1f8));
            F(char*, fnode, 8) = buf;
            char* cur = F(char*, self, 0x440);
            F(std::uint64_t, cur, 0x8) = 0x100000000ull;
            F(std::uint64_t, cur, 0x10) = 0x100000001ull;
            F(std::uint64_t, cur, 0x0) = 0;
            F(char*, self, 0x458) = fnode + 8;
            F(char*, self, 0x448) = buf;
            F(char*, self, 0x450) = buf + 0x1f8;
            F(char*, self, 0x440) = buf;
            fnode = fnode + 8;
            has_node = 1;
            rec = F(char*, fnode - 8, 0) + 0x1f8 - 0x18;
            idx = 0;
        }
        F(std::int32_t, rec, 0x0) = static_cast<std::int32_t>(
            idx + 21 * (((fnode - F(char*, self, 0x438)) >> 3) - has_node) +
            (F(char*, self, 0x430) - F(char*, self, 0x420)) / 0x18);

        char* n1 = MapSubscriptNode(self + 0x460, key, &sub_1403538a0);
        F(char*, n1, 0x28) = rec;
        char* n2 = MapSubscriptNode(self + 0x490, reinterpret_cast<std::uint64_t>(rec), &sub_140353960);
        F(char*, n2, 0x28) = obj;
    }
    std::uint8_t flag = 0;
    std::int32_t e = 0;
    if (F(std::int32_t, obj, 0x18) == 2000000000) {
        if (F(std::uint64_t, obj, 0x50) == 0) {
            flag = 1;
            e = 2000000000;
        }
    }
    F(std::int32_t, rec, 0x4) = e;
    F(std::uint8_t, rec, 0xc) = flag;
    F(std::int32_t, rec, 0x10) = F(std::int32_t, obj, 0x74);
    F(std::int32_t, rec, 0x14) = F(std::int32_t, obj, 0x78);
    F(std::int32_t, rec, 0x8) = F(std::int32_t, obj, 0x34);
    return rec;
}

// 0x140349b80 (vtable slot 13): record for item index idx (vector of
// 0x118-byte entries at *(+0x108)+0x8, resolved through the std::function
// at +0x1a0); the first record created without flag becomes +0x20.
std::uint64_t RecordForItem(char* self, std::uint32_t idx, std::uint8_t flag) {
    char* list = F(char*, self, 0x108);
    void* obj = list;
    if (list != nullptr) {
        std::uint64_t count = static_cast<std::uint64_t>(
            (static_cast<std::int64_t>(F(char*, list, 0x10) - F(char*, list, 0x8)) >> 3) *
            static_cast<std::int64_t>(0xaf8af8af8af8af8bull));
        if (static_cast<std::uint16_t>(idx) >= count) {
            obj = nullptr;
        } else {
            std::uint16_t i16 = static_cast<std::uint16_t>(idx);
            std::uint8_t f = flag;
            if (F(void*, self, 0x1b0) == nullptr) sub_140b99cb0();
            obj = reinterpret_cast<void* (*)(void*, std::uint16_t*, std::uint8_t*)>(F(void*, self, 0x1b8))(
                self + 0x1a0, &i16, &f);
        }
    }
    std::uint64_t r = sub_140348ff0(self, obj);
    if (flag == 0 && F(std::uint64_t, self, 0x20) == 0) F(std::uint64_t, self, 0x20) = r;
    return r;
}

// 0x140349c30: record for the object returned by the std::function at +0x1c0.
std::uint64_t RecordForCurrent(char* self) {
    if (F(void*, self, 0x1d0) == nullptr) sub_140b99cb0();
    void* obj = reinterpret_cast<void* (*)(void*)>(F(void*, self, 0x1d8))(self + 0x1c0);
    return sub_140348ff0(self, obj);
}

// 0x140349c70: destructor of a struct holding four std::function members
// (+0x0, +0x28, +0x50, +0x70) and a std::string at +0x90.
void FnStringStructDtor(char* p) {
    char* s = F(char*, p, 0x90);
    if (s != p + 0xa0) sub_140af1ff0(s, F(std::uint64_t, p, 0xa0) + 1);
    DestroyFn(reinterpret_cast<StdFn*>(p + 0x70));
    DestroyFn(reinterpret_cast<StdFn*>(p + 0x50));
    DestroyFn(reinterpret_cast<StdFn*>(p + 0x28));
    DestroyFn(reinterpret_cast<StdFn*>(p + 0x0));
}

namespace {
struct CtorCleanup {
    char* self;
    int stage;  // 1: members, 2: + record maps and deque
    ~CtorCleanup() {
        if (stage == 0) return;
        if (stage == 2) {
            sub_140343200(F(void*, self, 0x4a0));
            sub_140343050(F(void*, self, 0x470));
            DestroyDeque(self);
        }
        DestroyCommonMembers(self);
        sub_140acf650(self + 0x60);
    }
};
}  // namespace

// 0x140349d10: gt::NativeDrawTileHost::NativeDrawTileHost()
void NativeDrawTileHostCtor(char* self) {
    F(void*, self, 0x0) = GB_GP(void, 0x140c2b078);
    F(char*, self, 0x60) = self + 0x70;
    F(std::uint8_t, self, 0x8) = 0;
    F(std::uint64_t, self, 0xc) = 0;
    F(std::uint64_t, self, 0x14) = 0;
    F(std::uint64_t, self, 0x20) = 0;
    F(std::uint8_t, self, 0x28) = 0;
    F(std::uint64_t, self, 0x2c) = 0;
    F(std::uint64_t, self, 0x34) = 0;
    F(std::uint32_t, self, 0x3c) = 0;
    F(std::uint8_t, self, 0x70) = 0;
    F(std::uint64_t, self, 0x68) = 0;
    F(std::uint64_t, self, 0x80) = 0;
    F(std::uint64_t, self, 0x88) = 0;
    F(std::uint64_t, self, 0x90) = 0;
    F(std::uint32_t, self, 0x98) = 0;
    std::memset(self + 0x40, 0, 0x20);
    F(std::uint16_t, self, 0x9c) = 0;
    F(std::uint32_t, self, 0xa0) = 0;
    F(std::uint32_t, self, 0xe0) = 0;
    F(std::uint64_t, self, 0xe8) = 0;
    F(char*, self, 0xf0) = self + 0xe0;
    F(char*, self, 0xf8) = self + 0xe0;
    F(std::uint64_t, self, 0x100) = 0;
    std::memset(self + 0xa8, 0, 0x30);
    std::memset(self + 0x108, 0, 0x40);
    static constexpr std::uint16_t kZero8[] = {
        0x148, 0x150, 0x168, 0x170, 0x188, 0x190, 0x1b0, 0x1b8, 0x1d0, 0x1d8, 0x1f0, 0x1f8, 0x210,
        0x218, 0x230, 0x238, 0x250, 0x258, 0x270, 0x278, 0x290, 0x298};
    for (std::uint16_t off : kZero8) F(std::uint64_t, self, off) = 0;
    F(std::uint32_t, self, 0x198) = 0x21;
    static constexpr std::uint16_t kZero16a[] = {0x158, 0x178, 0x1a0, 0x1c0, 0x1e0, 0x200,
                                                 0x220, 0x240, 0x260, 0x280, 0x2a0};
    for (std::uint16_t off : kZero16a) std::memset(self + off, 0, 0x10);
    static constexpr std::uint16_t kZero8b[] = {0x2b0, 0x2b8, 0x2d0, 0x2d8, 0x2f0, 0x2f8, 0x310,
                                                0x318, 0x330, 0x338, 0x350, 0x358, 0x370, 0x378};
    for (std::uint16_t off : kZero8b) F(std::uint64_t, self, off) = 0;
    F(std::uint8_t, self, 0x380) = 0;
    F(std::uint64_t, self, 0x3b8) = 0;
    F(char*, self, 0x3c0) = self + 0x3f0;
    F(std::uint64_t, self, 0x3c8) = 1;
    F(std::uint64_t, self, 0x3d0) = 0;
    F(std::uint64_t, self, 0x3d8) = 0;
    F(std::uint32_t, self, 0x3e0) = 0x3f800000u;  // max_load_factor 1.0f
    F(std::uint64_t, self, 0x3e8) = 0;
    static constexpr std::uint16_t kZero16b[] = {0x2c0, 0x2e0, 0x300, 0x320, 0x340, 0x360,
                                                 0x388, 0x398, 0x3a8, 0x3f0, 0x400};
    for (std::uint16_t off : kZero16b) std::memset(self + off, 0, 0x10);
    F(std::uint64_t, self, 0x410) = 0;
    F(std::uint64_t, self, 0x418) = 8;
    std::memset(self + 0x420, 0, 0x40);

    CtorCleanup cleanup{self, 1};
    char* map = static_cast<char*>(sub_140af2030(0x40));
    F(char*, self, 0x410) = map;
    char* node;
    try {
        node = static_cast<char*>(sub_140af2030(0x1f8));
    } catch (...) {
        sub_140af1ff0(F(void*, self, 0x410), F(std::uint64_t, self, 0x418) * 8);
        F(std::uint64_t, self, 0x410) = 0;
        F(std::uint64_t, self, 0x418) = 0;
        throw;
    }
    F(char*, map, 0x18) = node;
    F(char*, self, 0x428) = node;
    F(char*, self, 0x448) = node;
    F(char*, self, 0x420) = node;
    F(char*, self, 0x440) = node;
    F(char*, self, 0x478) = self + 0x468;
    F(char*, self, 0x480) = self + 0x468;
    F(char*, self, 0x438) = map + 0x18;
    F(char*, self, 0x430) = node + 0x1f8;
    F(char*, self, 0x458) = map + 0x18;
    F(char*, self, 0x450) = node + 0x1f8;
    F(std::uint32_t, self, 0x468) = 0;
    F(std::uint64_t, self, 0x470) = 0;
    F(std::uint64_t, self, 0x488) = 0;
    F(std::uint32_t, self, 0x498) = 0;
    F(std::uint64_t, self, 0x4a0) = 0;
    F(char*, self, 0x4a8) = self + 0x498;
    F(char*, self, 0x4b0) = self + 0x498;
    F(std::uint64_t, self, 0x4b8) = 0;
    cleanup.stage = 2;
    std::uint32_t* rng = static_cast<std::uint32_t*>(sub_140af2030(0x9c8));
    cleanup.stage = 0;
    rng[0] = 1;
    rng[0x271] = 0x271;
    F(std::uint32_t*, self, 0x4c0) = rng;
}

// 0x14034a3e0: gt::NativeDrawTileHost::~NativeDrawTileHost()
void NativeDrawTileHostDtor(char* self) {
    F(void*, self, 0x0) = GB_GP(void, 0x140c2b078);
    void* rng = F(void*, self, 0x4c0);
    if (rng != nullptr) sub_140af1ff0(rng, 0x9c8);
    for (char* x = F(char*, self, 0x4a0); x != nullptr;) {
        sub_140343200(F(void*, x, 0x18));
        char* y = F(char*, x, 0x10);
        sub_140af1ff0(x, 0x30);
        x = y;
    }
    for (char* x = F(char*, self, 0x470); x != nullptr;) {
        sub_140343050(F(void*, x, 0x18));
        char* y = F(char*, x, 0x10);
        sub_140af1ff0(x, 0x30);
        x = y;
    }
    DestroyDeque(self);
    DestroyCommonMembers(self);
    char* s = F(char*, self, 0x60);
    if (s != self + 0x70) sub_140af1ff0(s, F(std::uint64_t, self, 0x70) + 1);
}

// 0x14034a630: deleting destructor.
void NativeDrawTileHostDeletingDtor(char* self) {
    sub_14034a3e0(self);
    sub_140af1ff0(self, 0x4c8);
}

}  // namespace gt::world

GB_HOOK(0x140344d10, gt::world::GetSkinColor)
GB_HOOK(0x140344d90, gt::world::SwappedPairCall)
GB_HOOK(0x140344dc0, gt::world::TileFrameAnimScale)
GB_HOOK(0x140344f80, gt::world::ChooseVisualSmartEdge)
GB_HOOK(0x140345590, gt::world::RandomMod)
GB_HOOK(0x1403455b0, gt::world::RandomRange)
GB_HOOK(0x1403455e0, gt::world::RandomRangeRng)
GB_HOOK(0x140345610, gt::world::PhaseSin)
GB_HOOK(0x140345650, gt::world::ConvertColor3)
GB_HOOK(0x1403456c0, gt::world::LogOnce)
GB_HOOK(0x140345980, gt::world::DrawObject)
GB_HOOK(0x140347eb0, gt::world::MapStrGetInsertHintPos)
GB_HOOK(0x140348180, gt::world::MapStrEmplaceHint)
GB_HOOK(0x140348490, gt::world::MapStrSubscript)
GB_HOOK(0x1403485a0, gt::world::CallbacksMoveAssign)
GB_HOOK(0x140348f80, gt::world::FunctionMoveAssign)
GB_HOOK(0x140348ff0, gt::world::ObjectRecord)
GB_HOOK(0x140349b80, gt::world::RecordForItem)
GB_HOOK(0x140349c30, gt::world::RecordForCurrent)
GB_HOOK(0x140349c70, gt::world::FnStringStructDtor)
GB_HOOK(0x140349d10, gt::world::NativeDrawTileHostCtor)
GB_HOOK(0x14034a3e0, gt::world::NativeDrawTileHostDtor)
GB_HOOK(0x14034a630, gt::world::NativeDrawTileHostDeletingDtor)
