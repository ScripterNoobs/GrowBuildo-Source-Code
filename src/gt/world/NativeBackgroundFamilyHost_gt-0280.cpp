// Batch gt-0280 (work/batches.json index 279): gt-app functions at
// 0x1404005f0..0x140403af2 ("world / tiles / rendering").
//
// gt::NativeBackgroundFamilyHost (vtable 0x140c44698, report_appmap.md) -
// the host object that the SDK background code (Background_* bodies) talks
// to.  Most functions are its virtual methods (vtable slot in brackets):
//
//   0x140400ed0 [0]  complete destructor
//   0x1404005f0 [2]  create object: id = (+0x1c0 += 0x1000), map[id], name, kind
//   0x140401100 [3]  delete object
//   0x140400b80 [5]  release the object's Background base (node +0xd0)
//   0x1404035f0 [6]  construct surface member (plain or derived surface)
//   0x140401540 [8]  surface setter (vslot +0x10)
//   0x1404015f0 [10] surface owner -> 0x1405d4b90(flag)
//   0x140401690 [11] surface divisor (vslot +0x20) with inlined 0x1403fdd20
//   0x1404018a0 [12] / 0x140401a40 [13]  blit via 0x1405d4650 (RenderBatcher check)
//   0x140401bf0 [14] BlitScaledAnim, 0x140401e50 [15] BlitRotatedAnim
//   0x140403880 [16] / 0x1404038d0 [17]  "fillRect" std::function seam
//   0x140403940 [18] "screenRect", 0x140403990 [19] "BaseApp delta",
//   0x140403a00 [20] "BaseApp frame delta" (float), 0x140403a80 [21]
//   "tile map size", 0x140403ac0 [22] "lrand48", 0x1404039c0 [35]
//   "GameLogic time of day", 0x140403a40 [38] "graphic detail" (float)
//   0x140402070/100 [40/41], 0x140402190/220 [45/46]: owner surface ints
//   0x1404012c0 [48] OnAudioDisabled
// plus non-virtual helpers (0x140400c90, 0x140400d10 lambda invoker,
// 0x140401060 object lookup, 0x140401430 member lookup, 0x1404022b0 /
// 0x140402360 / 0x140402420 / 0x1404025c0 setters, 0x140402710 anchored blit,
// 0x140402c60 / 0x140402ea0 blit variants, 0x140403080 / 0x1404033d0 member
// construction, 0x140403270 surface factory).
//
// Translated from out/cache/text.dis (Hex-Rays only as a hint: it dropped the
// float arguments of 0x1405e01a0 / 0x1405d4650 and mangled the packed rect
// math of 0x140402710).
//
// Layout (by offset, opaque):
//   host +0x10..+0x170  13 std::function seams (manager +0x10, invoker +0x18)
//        +0x198 std::map<uint32_t, Object> header (root +0x1a0, leftmost
//        +0x1a8, rightmost +0x1b0, count +0x1b8), +0x1c0 u32 id counter,
//        +0x1c8 owned foreign particle sheet (Poly*).
//   Object node (0x108 bytes): key +0x20; value +0x28: std::string name
//        (+0x28 ptr, +0x30 len, +0x38 buf), +0x48 i32 kind, +0xd0 Background*
//        (unique_ptr), +0xd8 std::map<uint32_t, Surface*> members (header
//        +0xe0, root +0xe8, count +0x100).
//   Member node (0x30 bytes): key +0x20, Surface* +0x28.
//   Surface handle (u64): low 32 = object id, high 32 = member id; object id
//        0x0b1f0000 with member 0 selects the foreign particle sheet.
//   std::_Rb_tree nodes: color +0, parent +8, left +0x10, right +0x18.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* e);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void* dtor);    // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                        // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                          // ~logic_error
void* sub_140af27e0(void* obj, void* src_ti, void* dst_ti, std::int64_t hint);  // __dynamic_cast
[[noreturn]] void sub_140b995b0();                                    // std::__throw_bad_cast
[[noreturn]] void sub_140b99cb0();                                    // std::__throw_bad_function_call
void* sub_140aec1b0(void* node);                                      // _Rb_tree_decrement
void* sub_140aec260(void* node);                                      // _Rb_tree_increment
void sub_140aecde0(bool left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
void* sub_140aec890(void* node, void* header);                        // _Rb_tree_rebalance_for_erase
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                                // basic_string::_M_replace

// imports
std::uint64_t strlen(const char* s);

// original code
void* sub_140408070(void* fn, const char* name);    // std::function seam: throws if unbound
void sub_140408510(void* root);                     // outer map _M_erase(root)
void sub_140408280(void* root);                     // member map _M_erase(root)
void* sub_140408600(void* tree, void* hint, std::uint32_t** key);  // member map emplace_hint
void sub_140809320(void* p);                        // ~Background (complete)
void* sub_14030d300();                              // audio manager singleton
void* sub_1405c0e40(float* out, const float* size, std::int32_t anchor);  // anchor offset
void sub_1405d4300(void* surf);                     // Surface::Surface()
std::uint64_t sub_1405d4b90(void* surf, std::uint32_t flag);
std::uint64_t sub_1405d4650(void* surf, float x, float y, const void* a4, std::int32_t a5,
                            std::int32_t a6, float a7, const void* xy, std::uint64_t zero);
std::uint64_t sub_1405e01a0(void* tile_map, float x, float y, std::int32_t a4, std::int32_t a5,
                            const void* a6, std::int32_t a7, std::int32_t a8, float a9,
                            const void* a10, std::int32_t a11, std::int32_t a12,
                            std::uint64_t zero, const void* a14);
// this batch (called through the original entries, as the binary does)
void* sub_140400c90(void* obj);
char* sub_140401060(void* host, std::uint32_t id);
void* sub_140401430(void* host, std::uint64_t handle);
}

namespace gt::world::bg0280 {
namespace {

#define F(T, p, off) GB_FIELD(T, p, off)

constexpr std::uint32_t kForeignSheetId = 0xb1f0000;

using FnManager = void (*)(void*, void*, int);
using BoolInvoker = void (*)(void*, std::uint8_t*);
using RectInvoker = std::uint64_t (*)(void*, void*, std::int32_t*);
using U64Invoker = std::uint64_t (*)(void*);
using FloatInvoker = float (*)(void*);

inline bool IsFn(const void* fn, std::uint64_t va) { return fn == GB_GP(const void, va); }

struct ExcGuard {
    void* obj;
    ~ExcGuard() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

[[noreturn]] void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// "NativeBackgroundFamilyHost: ..." messages (original literals).
inline const char* MsgUnknownObjectId() { return GB_GP(const char, 0x140c45188); }
inline const char* MsgLiveMembers() { return GB_GP(const char, 0x140c452e0); }
inline const char* MsgLiveBackground() { return GB_GP(const char, 0x140c45328); }
inline const char* MsgAudioNoBackground() { return GB_GP(const char, 0x140c45370); }
inline const char* MsgSheetNotAcquired() { return GB_GP(const char, 0x140c453b8); }
inline const char* MsgMemberNotConstructed() { return GB_GP(const char, 0x140c45420); }
inline const char* MsgBatcherNotBound() { return GB_GP(const char, 0x140c45460); }
inline const char* MsgScaledOnPlain() { return GB_GP(const char, 0x140c454a0); }
inline const char* MsgRotatedOnPlain() { return GB_GP(const char, 0x140c454e0); }
inline const char* MsgMemberTwice() { return GB_GP(const char, 0x140c45548); }

// std::_Rb_tree<uint32_t,...>::_M_lower_bound(root, header, key)
inline char* LowerBound(char* header, char* x, std::uint32_t key) {
    char* y = header;
    while (x != nullptr) {
        if (F(std::uint32_t, x, 0x20) < key) {
            x = F(char*, x, 0x18);
        } else {
            y = x;
            x = F(char*, x, 0x10);
        }
    }
    return y;
}

// Background* deleter with the original's speculative devirtualisation of
// the deleting destructor (0x140809420 == ~Background + delete 0x48).
inline void DeleteBackground(void* bg) {
    void* fn = reinterpret_cast<void*>(GB_VCALL(void(void*), bg, 0x8));
    if (IsFn(fn, 0x140809420)) {
        sub_140809320(bg);
        sub_140af1ff0(bg, 0x48);
    } else {
        GB_VCALL(void(void*), bg, 0x8)(bg);
    }
}

// dynamic_cast to the surface-owner interface (typeinfo 0x140c47030 ->
// 0x140c47020); the original calls __dynamic_cast without a null test.
inline char* OwnerCast(void* obj) {
    void* p = sub_140af27e0(obj, GB_GP(void, 0x140c47030), GB_GP(void, 0x140c47020), -2);
    if (p == nullptr) sub_140b995b0();
    return static_cast<char*>(p);
}

// Owner vslot 0 (surface getter), inlined targets 0x1403fdc80 / 0x1403fdc90
// (this+8) and 0x1403fdc70 (*(this+8)).
inline char* OwnerSurface(char* p) {
    void* fn = reinterpret_cast<void*>(GB_VCALL(char*(void*), p, 0x0));
    if (IsFn(fn, 0x1403fdc80) || IsFn(fn, 0x1403fdc90)) return p + 8;
    if (IsFn(fn, 0x1403fdc70)) return F(char*, p, 0x8);
    return GB_VCALL(char*(void*), p, 0x0)(p);
}

// Owner vslot 1 (tile map getter), inlined targets 0x1403fd310 (*(this+8)),
// 0x1403fd320 (this+8) and 0x1403fd330 (nullptr).
inline char* OwnerTileMap(char* p) {
    void* fn = reinterpret_cast<void*>(GB_VCALL(char*(void*), p, 0x8));
    if (IsFn(fn, 0x1403fd330)) return nullptr;
    if (IsFn(fn, 0x1403fd320)) return p + 8;
    if (IsFn(fn, 0x1403fd310)) return F(char*, p, 0x8);
    return GB_VCALL(char*(void*), p, 0x8)(p);
}

// Surface vslot 2 (+0x10) setter: 0x1403fdd10 stores +0x44, 0x1403f19d0
// forwards to *(this+8).  The original unrolls the forwarding chain
// `max_depth` levels and then calls the slot.
inline void SurfaceSet44(char* c, std::int32_t v, int max_depth) {
    for (int depth = 0;; ++depth) {
        auto fn = GB_VCALL(void(void*, std::int32_t), c, 0x10);
        if (IsFn(reinterpret_cast<void*>(fn), 0x1403fdd10)) {
            F(std::int32_t, c, 0x44) = v;
            return;
        }
        if (!IsFn(reinterpret_cast<void*>(fn), 0x1403f19d0) || depth == max_depth) {
            fn(c, v);
            return;
        }
        c = F(char*, c, 0x8);
    }
}

// Inlined 0x1403fdd20: store the divisors and the divided size as floats.
inline void SurfaceStoreDivisor(char* c, std::int32_t a, std::int32_t b) {
    std::int32_t w = F(std::int32_t, c, 0x34);
    F(std::int32_t, c, 0x84) = a;
    F(std::int32_t, c, 0x88) = b;
    std::int32_t qa = w / a;
    std::int32_t qb = F(std::int32_t, c, 0x38) / b;
    F(float, c, 0x8c) = static_cast<float>(qa);
    F(float, c, 0x90) = static_cast<float>(qb);
}

// Surface vslot 4 (+0x20): 0x1403fdd20 (inlined above), 0x1403f1a20 forwards
// to *(this+8); chain unrolled 6 levels.
inline void SurfaceSetDivisor(char* c, std::int32_t a, std::int32_t b) {
    for (int depth = 0;; ++depth) {
        auto fn = GB_VCALL(void(void*, std::int32_t, std::int32_t), c, 0x20);
        if (IsFn(reinterpret_cast<void*>(fn), 0x1403fdd20)) {
            SurfaceStoreDivisor(c, a, b);
            return;
        }
        if (!IsFn(reinterpret_cast<void*>(fn), 0x1403f1a20) || depth == 6) {
            fn(c, a, b);
            return;
        }
        c = F(char*, c, 0x8);
    }
}

inline float BitsLo(std::uint64_t v) {
    float f;
    std::uint32_t lo = static_cast<std::uint32_t>(v);
    std::memcpy(&f, &lo, 4);
    return f;
}
inline float BitsHi(std::uint64_t v) {
    float f;
    std::uint32_t hi = static_cast<std::uint32_t>(v >> 32);
    std::memcpy(&f, &hi, 4);
    return f;
}

// Plain Surface (0x88 bytes) or derived surface (0x98 bytes) as built by
// 0x140403270 / 0x1404033d0 / 0x1404035f0.  If the Surface constructor
// throws, the storage is released with sized delete.
struct NewGuard {
    void* p;
    std::uint64_t size;
    ~NewGuard() {
        if (p != nullptr) sub_140af1ff0(p, size);
    }
};

char* NewPlainSurface() {
    char* obj = static_cast<char*>(sub_140af2030(0x88));
    {
        NewGuard g{obj, 0x88};
        F(void*, obj, 0x0) = GB_G(void*, 0x140c47500);
        F(void*, obj, 0x8) = GB_GP(char, 0x140c471b0);
        sub_1405d4300(obj + 0x10);
        g.p = nullptr;
    }
    return obj;
}

char* NewDerivedSurface() {
    char* obj = static_cast<char*>(sub_140af2030(0x98));
    {
        NewGuard g{obj, 0x98};
        F(void*, obj, 0x0) = GB_G(void*, 0x140c474f8);
        F(void*, obj, 0x8) = GB_GP(char, 0x140c47138);
        sub_1405d4300(obj + 0x10);
        g.p = nullptr;
    }
    F(std::uint64_t, obj, 0x8c) = 0;
    F(char*, obj, 0x10) = GB_G(char*, 0x140d07e20) + 0x10;
    F(std::uint64_t, obj, 0x84) = 0x100000001ull;
    return obj;
}

// Virtual-delete guard for a surface that is not yet owned by the map.
struct VDelGuard {
    char* p;
    ~VDelGuard() {
        if (p != nullptr) GB_VCALL(void(void*), p, 0x8)(p);
    }
};

// Local std::function<> that the original keeps empty across the member
// construction and destroys at the end (manager stays null).
struct EmptyFn {
    std::uint64_t storage[2] = {0, 0};
    void (*manager)(void*, void*, int) = nullptr;
    void* invoker = nullptr;
    ~EmptyFn() {
        if (manager != nullptr) manager(this, this, 3);
    }
};

// Shared tail of 0x140403080 / 0x1404033d0 / 0x1404035f0: members[member] = obj.
void InstallMember(char* value, std::uint32_t* member, char* obj) {
    char* header = value + 0xb8;
    char* it;
    {
        VDelGuard g{obj};
        it = LowerBound(header, F(char*, value, 0xc0), *member);
        if (header == it || *member < F(std::uint32_t, it, 0x20)) {
            std::uint32_t* key = member;
            it = static_cast<char*>(sub_140408600(value + 0xb0, it, &key));
        }
        g.p = nullptr;
    }
    char* old = F(char*, it, 0x28);
    F(char*, it, 0x28) = obj;
    if (old != nullptr) GB_VCALL(void(void*), old, 0x8)(old);
}

// Throw "constructed twice" if members already holds `member`.
void CheckMemberAbsent(char* value, std::uint32_t member) {
    char* header = value + 0xb8;
    char* root = F(char*, value, 0xc0);
    if (root != nullptr) {
        char* it = LowerBound(header, root, member);
        if (header != it && member >= F(std::uint32_t, it, 0x20)) ThrowLogicError(MsgMemberTwice());
    }
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1404005f0 [vslot 2]: create object.  id = (counter += 0x1000);
// objects[id] (std::map::operator[] -> _M_emplace_hint_unique) ; name = s;
// kind = a3; returns id.
std::uint32_t CreateObject(char* host, const char* name, std::int32_t kind) {
    std::uint32_t id = F(std::uint32_t, host, 0x1c0) + 0x1000;
    F(std::uint32_t, host, 0x1c0) = id;
    char* header = host + 0x198;
    char* it = LowerBound(header, F(char*, host, 0x1a0), id);
    if (it == header || id < F(std::uint32_t, it, 0x20)) {
        char* z = static_cast<char*>(sub_140af2030(0x108));
        F(std::uint32_t, z, 0x20) = id;
        std::memset(z + 0x28, 0, 0xe0);
        F(char*, z, 0x28) = z + 0x38;
        F(char*, z, 0xf0) = z + 0xe0;
        F(char*, z, 0xf8) = z + 0xe0;

        char*& leftmost = F(char*, host, 0x1a8);
        char*& rightmost = F(char*, host, 0x1b0);
        // _M_get_insert_unique_pos(id)
        auto unique_pos = [&](char** pos, char** parent) {
            char* x = F(char*, host, 0x1a0);
            char* y = header;
            bool comp = true;
            while (x != nullptr) {
                y = x;
                comp = id < F(std::uint32_t, x, 0x20);
                x = comp ? F(char*, x, 0x10) : F(char*, x, 0x18);
            }
            char* j = y;
            if (comp) {
                if (j == leftmost) {
                    *pos = nullptr;
                    *parent = y;
                    return;
                }
                j = static_cast<char*>(sub_140aec1b0(j));
            }
            if (F(std::uint32_t, j, 0x20) < id) {
                *pos = nullptr;
                *parent = y;
                return;
            }
            *pos = j;
            *parent = nullptr;
        };
        // _M_get_insert_hint_unique_pos(it, id)
        char* pos;
        char* parent;
        if (it == header) {
            if (F(std::uint64_t, host, 0x1b8) != 0 && F(std::uint32_t, rightmost, 0x20) < id) {
                pos = nullptr;
                parent = rightmost;
            } else {
                unique_pos(&pos, &parent);
            }
        } else if (id < F(std::uint32_t, it, 0x20)) {
            if (it == leftmost) {
                pos = leftmost;
                parent = leftmost;
            } else {
                char* before = static_cast<char*>(sub_140aec1b0(it));
                if (F(std::uint32_t, before, 0x20) < id) {
                    if (F(char*, before, 0x18) == nullptr) {
                        pos = nullptr;
                        parent = before;
                    } else {
                        pos = it;
                        parent = it;
                    }
                } else {
                    unique_pos(&pos, &parent);
                }
            }
        } else if (F(std::uint32_t, it, 0x20) < id) {
            if (it == rightmost) {
                pos = nullptr;
                parent = rightmost;
            } else {
                char* after = static_cast<char*>(sub_140aec260(it));
                if (id < F(std::uint32_t, after, 0x20)) {
                    if (F(char*, it, 0x18) == nullptr) {
                        pos = nullptr;
                        parent = it;
                    } else {
                        pos = after;
                        parent = after;
                    }
                } else {
                    unique_pos(&pos, &parent);
                }
            }
        } else {
            pos = it;
            parent = nullptr;
        }
        if (parent != nullptr) {
            bool left = pos != nullptr || parent == header || id < F(std::uint32_t, parent, 0x20);
            sub_140aecde0(left, z, parent, header);
            F(std::uint64_t, host, 0x1b8) += 1;
            it = z;
        } else {
            if (F(char*, z, 0x28) != z + 0x38) sub_140af1ff0(F(char*, z, 0x28), F(std::uint64_t, z, 0x38) + 1);
            sub_140af1ff0(z, 0x108);
            it = pos;
        }
    }
    std::uint64_t n = strlen(name);
    sub_140acf670(it + 0x28, 0, F(std::uint64_t, it, 0x30), name, n);
    F(std::int32_t, it, 0x48) = kind;
    return id;
}

// 0x140400b80 [vslot 5]: objects.at(id).background.reset()
void ReleaseBackground(char* host, std::uint32_t id) {
    char* header = host + 0x198;
    char* root = F(char*, host, 0x1a0);
    if (root == nullptr) ThrowLogicError(MsgUnknownObjectId());
    char* it = LowerBound(header, root, id);
    if (header == it || id < F(std::uint32_t, it, 0x20)) ThrowLogicError(MsgUnknownObjectId());
    void* bg = F(void*, it, 0xd0);
    F(void*, it, 0xd0) = nullptr;
    if (bg != nullptr) DeleteBackground(bg);
}

// 0x140400c90: owner cast + surface getter.
void* OwnerSurfaceOf(void* obj) { return OwnerSurface(OwnerCast(obj)); }

// 0x140400d10: lambda invoker - tile draw request: through the owner's tile
// map (0x1405e01a0) when there is one, else through its surface (0x1405d4650).
std::uint64_t InvokeTileDraw(void* /*functor*/, char* arg, const char* req) {
    void* obj = F(void*, arg, 0x8);
    char* tm = OwnerTileMap(OwnerCast(obj));
    if (tm != nullptr) {
        std::int32_t f38 = F(std::int32_t, req, 0x38);
        std::int32_t f34 = F(std::int32_t, req, 0x34);
        alignas(16) std::uint64_t zero16[2] = {0, 0};
        std::uint64_t v18;
        std::memcpy(&v18, req + 0x18, 8);
        std::uint64_t v2c;
        std::memcpy(&v2c, req + 0x2c, 8);
        return sub_1405e01a0(tm, F(float, req, 0x10), F(float, req, 0x14), F(std::int32_t, req, 0x8),
                             F(std::int32_t, req, 0xc), &v18, F(std::int32_t, req, 0x20),
                             F(std::int32_t, req, 0x24), F(float, req, 0x28), &v2c,
                             f34 != 0 ? 1 : 0, f38 != 0 ? 1 : 0, 0, zero16);
    }
    void* surf = sub_140400c90(obj);
    std::uint64_t v18;
    std::memcpy(&v18, req + 0x18, 8);
    float x = F(float, req, 0x10);
    float y = F(float, req, 0x14);
    float xy[2] = {x, y};
    return sub_1405d4650(surf, x, y, &v18, F(std::int32_t, req, 0x20), F(std::int32_t, req, 0x24),
                         F(float, req, 0x28), xy, 0);
}

// 0x140400ed0 [vslot 0]: complete destructor.
void Destroy(char* host) {
    F(char*, host, 0x0) = GB_G(char*, 0x140d08210) + 0x10;
    char* sheet = F(char*, host, 0x1c8);
    if (sheet != nullptr) GB_VCALL(void(void*), sheet, 0x8)(sheet);
    sub_140408510(F(void*, host, 0x1a0));
    for (std::uint32_t off = 0x170;; off -= 0x20) {
        auto mgr = F(FnManager, host, off + 0x10);
        if (mgr != nullptr) mgr(host + off, host + off, 3);
        if (off == 0x10) break;
    }
}

// 0x140401060: &objects.at(id) (node value, +0x28).
char* ObjectAt(char* host, std::uint32_t id) {
    char* header = host + 0x198;
    char* root = F(char*, host, 0x1a0);
    if (root == nullptr) ThrowLogicError(MsgUnknownObjectId());
    char* it = LowerBound(header, root, id);
    if (header == it || id < F(std::uint32_t, it, 0x20)) ThrowLogicError(MsgUnknownObjectId());
    return it + 0x28;
}

// 0x140401100 [vslot 3]: delete object (must have no members / Background).
void DeleteObject(char* host, std::uint32_t id) {
    char* value = sub_140401060(host, id);
    if (F(std::uint64_t, value, 0xd8) != 0) ThrowLogicError(MsgLiveMembers());
    if (F(void*, value, 0xa8) != nullptr) ThrowLogicError(MsgLiveBackground());
    char* root = F(char*, host, 0x1a0);
    if (root == nullptr) return;
    char* header = host + 0x198;
    char* it = LowerBound(header, root, id);
    if (header == it || id < F(std::uint32_t, it, 0x20)) return;
    char* node = static_cast<char*>(sub_140aec890(it, header));
    for (char* x = F(char*, node, 0xe8); x != nullptr;) {
        sub_140408280(F(void*, x, 0x18));
        char* surf = F(char*, x, 0x28);
        char* left = F(char*, x, 0x10);
        if (surf != nullptr) GB_VCALL(void(void*), surf, 0x8)(surf);
        sub_140af1ff0(x, 0x30);
        x = left;
    }
    void* bg = F(void*, node, 0xd0);
    if (bg != nullptr) DeleteBackground(bg);
    char* s = F(char*, node, 0x28);
    if (s != node + 0x38) sub_140af1ff0(s, F(std::uint64_t, node, 0x38) + 1);
    sub_140af1ff0(node, 0x108);
    F(std::uint64_t, host, 0x1b8) -= 1;
}

// 0x1404012c0 [vslot 48]: OnAudioDisabled.  Inlines 0x14080f520(bg+0x40, true).
void OnAudioDisabled(char* host, std::uint32_t id) {
    char* bg = F(char*, sub_140401060(host, id), 0xa8);
    if (bg == nullptr) ThrowLogicError(MsgAudioNoBackground());
    char* a = F(char*, bg, 0x28);
    if (F(void*, a, 0x150) != nullptr) {
        std::uint8_t on = 1;
        F(BoolInvoker, a, 0x158)(a + 0x140, &on);
    }
    char* s = F(char*, bg, 0x40);
    auto fn = GB_VCALL(void(void*, std::uint32_t), s, 0x10);
    if (!IsFn(reinterpret_cast<void*>(fn), 0x14080f520)) {
        fn(s, 1);
        return;
    }
    if (F(std::uint8_t, s, 0xb4) != 0) return;
    if (F(void*, s, 0x98) != nullptr) {
        char* m = static_cast<char*>(sub_14030d300());
        auto release = GB_VCALL(void(void*, void*), m, 0x30);
        if (!IsFn(reinterpret_cast<void*>(release), 0x1404b42f0)) release(m, F(void*, s, 0x98));
        F(void*, s, 0x98) = nullptr;
    }
    if (F(void*, s, 0xa0) != nullptr) {
        char* m = static_cast<char*>(sub_14030d300());
        auto release = GB_VCALL(void(void*, void*), m, 0x30);
        if (!IsFn(reinterpret_cast<void*>(release), 0x1404b42f0)) release(m, F(void*, s, 0xa0));
        F(void*, s, 0xa0) = nullptr;
    }
    F(std::uint8_t, s, 0xa8) = 0;
    F(std::uint8_t, s, 0xb4) = 1;
}

// 0x140401430: surface for a handle (object id low, member id high).
char* MemberAt(char* host, std::uint64_t handle) {
    std::uint32_t member = static_cast<std::uint32_t>(handle >> 32);
    if (static_cast<std::uint32_t>(handle) == kForeignSheetId) {
        if (member == 0) {
            char* sheet = F(char*, host, 0x1c8);
            if (sheet != nullptr) return sheet;
        }
        ThrowLogicError(MsgSheetNotAcquired());
    }
    char* value = sub_140401060(host, static_cast<std::uint32_t>(handle));
    char* root = F(char*, value, 0xc0);
    if (root != nullptr) {
        char* header = value + 0xb8;
        char* it = LowerBound(header, root, member);
        if (header != it && member >= F(std::uint32_t, it, 0x20)) return F(char*, it, 0x28);
    }
    ThrowLogicError(MsgMemberNotConstructed());
}

// 0x140401540 [vslot 8]
void SurfaceSetMode(char* host, std::uint64_t handle, std::int32_t v) {
    char* c = static_cast<char*>(sub_140401430(host, handle));
    SurfaceSet44(c, v, 4);
}

// 0x1404015f0 [vslot 10]
std::uint64_t SurfaceOwnerFlag(char* host, std::uint64_t handle, std::uint8_t flag) {
    void* obj = sub_140401430(host, handle);
    char* surf = OwnerSurface(OwnerCast(obj));
    return sub_1405d4b90(surf, flag);
}

// 0x140401690 [vslot 11]
void SurfaceSetDivisor(char* host, std::uint64_t handle, std::int32_t a, std::int32_t b) {
    char* c = static_cast<char*>(sub_140401430(host, handle));
    SurfaceSetDivisor(c, a, b);
}

// 0x1404018a0 [vslot 12]: blit (batcher must be unbound).
std::uint64_t Blit(char* host, std::uint64_t handle, float x, float y, std::uint64_t a5,
                   std::int32_t a6, std::int32_t a7, float a8, std::int32_t batcher) {
    if (batcher != 0) ThrowLogicError(MsgBatcherNotBound());
    void* obj = sub_140401430(host, handle);
    char* surf = OwnerSurface(OwnerCast(obj));
    std::uint64_t v5 = a5;
    float xy[2] = {x, y};
    return sub_1405d4650(surf, x, y, &v5, a6, a7, a8, xy, 0);
}

// 0x140401a40 [vslot 13]: blit with offset (batcher must be unbound).
std::uint64_t BlitOffset(char* host, std::uint64_t handle, float x, float y, std::uint64_t a5,
                         std::int32_t a6, std::int32_t a7, float a8, std::uint64_t offset,
                         std::int32_t batcher) {
    if (batcher != 0) ThrowLogicError(MsgBatcherNotBound());
    void* obj = sub_140401430(host, handle);
    char* surf = OwnerSurface(OwnerCast(obj));
    std::uint64_t v5 = a5;
    float xy[2] = {x + BitsLo(offset), y + BitsHi(offset)};
    return sub_1405d4650(surf, x, y, &v5, a6, a7, a8, xy, 0);
}

namespace {
// Fill value of the four-float block passed to 0x1405e01a0 by the scaled
// blits: 0 when the tile map is unscaled and both flags are clear.
inline float ScaledFill(const char* tm, std::uint8_t f12, std::uint8_t f13, std::int32_t v) {
    if (static_cast<float>(F(std::int32_t, tm, 0x24)) == F(float, tm, 0x7c) &&
        static_cast<float>(F(std::int32_t, tm, 0x28)) == F(float, tm, 0x80) && f12 == 0 && f13 == 0)
        return 0.0f;
    return static_cast<float>(v);
}
}  // namespace

// 0x140401bf0 [vslot 14]: BlitScaledAnim (batcher must be unbound).
std::uint64_t BlitScaledAnim(char* host, std::uint64_t handle, float x, float y, std::int32_t a5,
                             std::int32_t a6, std::uint64_t a7, std::int32_t a8, std::int32_t a9,
                             float a10, std::uint64_t a11, std::uint8_t a12, std::uint8_t a13,
                             std::int32_t batcher, std::int32_t a15) {
    if (batcher != 0) ThrowLogicError(MsgBatcherNotBound());
    void* obj = sub_140401430(host, handle);
    char* tm = OwnerTileMap(OwnerCast(obj));
    if (tm == nullptr) ThrowLogicError(MsgScaledOnPlain());
    float fill = ScaledFill(tm, a12, a13, a15);
    alignas(16) float fill4[4] = {fill, fill, fill, fill};
    std::uint64_t v7 = a7;
    std::uint64_t v11 = a11;
    return sub_1405e01a0(tm, x, y, a5, a6, &v7, a8, a9, a10, &v11, a12, a13, 0, fill4);
}

// 0x140401e50 [vslot 15]: BlitRotatedAnim (batcher must be unbound).
std::uint64_t BlitRotatedAnim(char* host, std::uint64_t handle, float x, float y, std::int32_t a5,
                              std::int32_t a6, std::uint64_t a7, std::int32_t a8, std::int32_t a9,
                              float a10, std::uint64_t offset, std::uint8_t a12, std::uint8_t a13,
                              std::int32_t batcher) {
    if (batcher != 0) ThrowLogicError(MsgBatcherNotBound());
    void* obj = sub_140401430(host, handle);
    char* tm = OwnerTileMap(OwnerCast(obj));
    if (tm == nullptr) ThrowLogicError(MsgRotatedOnPlain());
    std::uint64_t v7 = a7;
    float xy[2] = {x + BitsLo(offset), y + BitsHi(offset)};
    alignas(16) std::uint64_t zero16[2] = {0, 0};
    return sub_1405e01a0(tm, x, y, a5, a6, &v7, a8, a9, a10, xy, a12, a13, 0, zero16);
}

// 0x140402070 / 0x140402100 / 0x140402190 / 0x140402220 [vslots 40/41/45/46]
std::int32_t SurfaceInt1c(char* host, std::uint64_t handle) {
    return F(std::int32_t, OwnerSurface(OwnerCast(sub_140401430(host, handle))), 0x1c);
}
std::int32_t SurfaceInt20(char* host, std::uint64_t handle) {
    return F(std::int32_t, OwnerSurface(OwnerCast(sub_140401430(host, handle))), 0x20);
}
std::int32_t SurfaceInt24(char* host, std::uint64_t handle) {
    return F(std::int32_t, OwnerSurface(OwnerCast(sub_140401430(host, handle))), 0x24);
}
std::int32_t SurfaceInt28(char* host, std::uint64_t handle) {
    return F(std::int32_t, OwnerSurface(OwnerCast(sub_140401430(host, handle))), 0x28);
}

// 0x1404022b0 / 0x140402360: SurfaceSet44 with 0 / 2.
void SurfaceSetMode0(char* host, std::uint64_t handle) {
    SurfaceSet44(static_cast<char*>(sub_140401430(host, handle)), 0, 4);
}
void SurfaceSetMode2(char* host, std::uint64_t handle) {
    SurfaceSet44(static_cast<char*>(sub_140401430(host, handle)), 2, 4);
}

// 0x140402420 / 0x1404025c0: divisor (4,4) / (1,1).
void SurfaceSetDivisor4(char* host, std::uint64_t handle) {
    SurfaceSetDivisor(static_cast<char*>(sub_140401430(host, handle)), 4, 4);
}
void SurfaceSetDivisor1(char* host, std::uint64_t handle) {
    SurfaceSetDivisor(static_cast<char*>(sub_140401430(host, handle)), 1, 1);
}

// 0x140402710: anchored blit of the whole owner surface.  `size` holds two
// float scale factors {w, h}; `anchor` selects one of 9 anchor rules
// (0x1405c0e40 and the jump table at 0x140c45520).
std::uint64_t BlitAnchored(char* host, std::uint64_t handle, float x, float y, std::uint64_t size,
                           std::int32_t anchor, std::int32_t a7, float a8) {
    void* obj = sub_140401430(host, handle);
    char* surf = OwnerSurface(OwnerCast(obj));
    float fh = static_cast<float>(F(std::int32_t, surf, 0x28));
    float fw = static_cast<float>(F(std::int32_t, surf, 0x24));
    float dims[2] = {fw, fh};
    float off[2];
    sub_1405c0e40(off, dims, anchor);
    float xx = x - off[0];
    float yy = y - off[1];
    float R = xx + fw;
    float L = xx + 0.0f;
    float T = 0.0f + yy;
    float B = yy + fh;
    float dx = (BitsLo(size) - 1.0f) * (R - L);
    float dy = (BitsHi(size) - 1.0f) * (B - T);
    float r[4];
    switch (static_cast<std::uint32_t>(anchor)) {
        case 0:
            r[0] = L; r[1] = T; r[2] = dx + R; r[3] = dy + B;
            break;
        case 1: {
            float hdx = dx * 0.5f;
            float hdy = dy * 0.5f;
            r[0] = L - hdx; r[1] = T - hdy; r[2] = hdx + R; r[3] = hdy + B;
            break;
        }
        case 2: {
            float hdx = dx * 0.5f;
            r[0] = L - hdx; r[1] = T - dy; r[2] = hdx + R; r[3] = B;
            break;
        }
        case 3:
            r[0] = L - dx; r[1] = T; r[2] = R; r[3] = dy + B;
            break;
        case 4:
            r[0] = L; r[1] = T - dy; r[2] = dx + R; r[3] = B;
            break;
        case 5: {
            float hdx = dx * 0.5f;
            r[0] = L - hdx; r[1] = T; r[2] = hdx + R; r[3] = dy + B;
            break;
        }
        case 6: {
            float hdy = dy * 0.5f;
            r[0] = L; r[1] = T - hdy; r[2] = dx + R; r[3] = hdy + B;
            break;
        }
        case 7:
            r[0] = L - dx; r[1] = T - dy; r[2] = R; r[3] = B;
            break;
        case 8: {
            float hdy = 0.5f * dy;
            r[0] = L - dx; r[1] = T - hdy; r[2] = R; r[3] = hdy + B;
            break;
        }
        default:
            __builtin_unreachable();  // original: unchecked jump table
    }
    float src[4] = {0.0f, 0.0f, fw, fh};
    float xy[2] = {x, y};
    return GB_VCALL(std::uint64_t(void*, float*, float*, std::int32_t, float, float*), surf, 0x20)(
        surf, r, src, a7, a8, xy);
}

// 0x140402c60: BlitScaledAnim without RenderBatcher argument.
std::uint64_t BlitScaledAnimNoBatcher(char* host, std::uint64_t handle, float x, float y, std::int32_t a5,
                                      std::int32_t a6, std::uint64_t a7, std::int32_t a8, std::int32_t a9,
                                      float a10, std::uint64_t a11, std::uint8_t a12, std::uint8_t a13,
                                      std::int32_t a14) {
    void* obj = sub_140401430(host, handle);
    char* tm = OwnerTileMap(OwnerCast(obj));
    if (tm == nullptr) ThrowLogicError(MsgScaledOnPlain());
    float fill = ScaledFill(tm, a12, a13, a14);
    alignas(16) float fill4[4] = {fill, fill, fill, fill};
    std::uint64_t v7 = a7;
    std::uint64_t v11 = a11;
    return sub_1405e01a0(tm, x, y, a5, a6, &v7, a8, a9, a10, &v11, a12, a13, 0, fill4);
}

// 0x140402ea0: BlitRotatedAnim without offset / batcher (a11 unused).
std::uint64_t BlitRotatedAnimPlain(char* host, std::uint64_t handle, float x, float y, std::int32_t a5,
                                   std::int32_t a6, std::uint64_t a7, std::int32_t a8, std::int32_t a9,
                                   float a10, std::uint64_t /*a11*/, std::uint8_t a12) {
    void* obj = sub_140401430(host, handle);
    char* tm = OwnerTileMap(OwnerCast(obj));
    if (tm == nullptr) ThrowLogicError(MsgRotatedOnPlain());
    std::uint64_t v7 = a7;
    float xy[2] = {x + 0.0f, y + 0.0f};
    alignas(16) std::uint64_t zero16[2] = {0, 0};
    return sub_1405e01a0(tm, x, y, a5, a6, &v7, a8, a9, a10, xy, a12, 0, 0, zero16);
}

// 0x140403080: construct a plain surface member.
void ConstructPlainMember(char* host, std::uint64_t handle) {
    std::uint32_t member = static_cast<std::uint32_t>(handle >> 32);
    char* value = sub_140401060(host, static_cast<std::uint32_t>(handle));
    CheckMemberAbsent(value, member);
    EmptyFn fn;
    char* obj = NewPlainSurface();
    InstallMember(value, &member, obj);
}

// 0x140403270: surface factory -> unique_ptr<holder{vtable 0x140c47290, obj}>.
void** MakeSurfaceHolder(void** out, void* /*self*/, const std::uint8_t* derived) {
    EmptyFn fn;
    char* obj = *derived != 0 ? NewDerivedSurface() : NewPlainSurface();
    char* h;
    {
        VDelGuard g{obj};
        h = static_cast<char*>(sub_140af2030(0x10));
        g.p = nullptr;
    }
    F(char*, h, 0x8) = obj;
    F(void*, h, 0x0) = GB_GP(char, 0x140c47290);
    *out = h;
    return out;
}

// 0x1404033d0: construct a derived surface member.
void ConstructDerivedMember(char* host, std::uint64_t handle) {
    std::uint32_t member = static_cast<std::uint32_t>(handle >> 32);
    char* value = sub_140401060(host, static_cast<std::uint32_t>(handle));
    CheckMemberAbsent(value, member);
    EmptyFn fn;
    char* obj = NewDerivedSurface();
    InstallMember(value, &member, obj);
}

// 0x1404035f0 [vslot 6]: construct a surface member (derived if flag).
void ConstructMember(char* host, std::uint64_t handle, std::uint8_t derived) {
    std::uint32_t member = static_cast<std::uint32_t>(handle >> 32);
    char* value = sub_140401060(host, static_cast<std::uint32_t>(handle));
    CheckMemberAbsent(value, member);
    EmptyFn fn;
    char* obj = derived != 0 ? NewDerivedSurface() : NewPlainSurface();
    InstallMember(value, &member, obj);
}

// ---- std::function seams (sub_140408070 throws if the slot is unbound) ----
namespace {
inline char* Seam(char* host, std::uint32_t off, const char* name) {
    char* fn = static_cast<char*>(sub_140408070(host + off, name));
    if (F(void*, fn, 0x10) == nullptr) sub_140b99cb0();
    return fn;
}
}  // namespace

// 0x140403880 [vslot 16]: fillRect(rect, color)
std::uint64_t FillRect(char* host, const std::uint64_t* rect, std::int32_t color) {
    char* fn = static_cast<char*>(sub_140408070(host + 0x50, GB_GP(const char, 0x140c45585)));
    alignas(16) std::uint64_t r[2] = {rect[0], rect[1]};
    std::int32_t c = color;
    if (F(void*, fn, 0x10) == nullptr) sub_140b99cb0();
    return F(RectInvoker, fn, 0x18)(fn, r, &c);
}

// 0x1404038d0 [vslot 17]: fillRect(x, y, w, h, color)
std::uint64_t FillRectXYWH(char* host, float x, float y, float w, float h, std::int32_t color) {
    alignas(16) float r[4] = {x, y, w, h};
    char* fn = static_cast<char*>(sub_140408070(host + 0x50, GB_GP(const char, 0x140c45585)));
    alignas(16) float rc[4] = {r[0], r[1], r[2], r[3]};
    std::int32_t c = color;
    if (F(void*, fn, 0x10) == nullptr) sub_140b99cb0();
    return F(RectInvoker, fn, 0x18)(fn, rc, &c);
}

struct Rect16 {
    std::uint64_t q[2];
};
using Rect16Invoker = void (*)(Rect16*, void*);

// 0x140403940 [vslot 18]: screenRect()
Rect16* ScreenRect(Rect16* out, char* host) {
    char* fn = Seam(host, 0x30, GB_GP(const char, 0x140c4558e));
    Rect16 tmp;
    F(Rect16Invoker, fn, 0x18)(&tmp, fn);
    *out = tmp;
    return out;
}

// 0x140403990 [19] "BaseApp delta" (int), 0x1404039c0 [35] "GameLogic time
// of day" (int), 0x140403a80 [21] "tile map size" (u64), 0x140403ac0 [22]
// "lrand48" (int): the integer result is forwarded in rax unchanged.
std::uint64_t BaseAppDelta(char* host) {
    char* fn = Seam(host, 0x70, GB_GP(const char, 0x140c45599));
    return F(U64Invoker, fn, 0x18)(fn);
}
std::uint64_t GameLogicTimeOfDay(char* host) {
    char* fn = Seam(host, 0x150, GB_GP(const char, 0x140c455a7));
    return F(U64Invoker, fn, 0x18)(fn);
}
std::uint64_t TileMapSize(char* host) {
    char* fn = Seam(host, 0xb0, GB_GP(const char, 0x140c455ec));
    return F(U64Invoker, fn, 0x18)(fn);
}
std::uint64_t Lrand48(char* host) {
    char* fn = Seam(host, 0xd0, GB_GP(const char, 0x140c455fa));
    return F(U64Invoker, fn, 0x18)(fn);
}
// 0x140403a00 [20] "BaseApp frame delta" and 0x140403a40 [38] "graphic
// detail (App+0xa20)" return float (invoker 0x140406750 returns BaseApp
// +0x1ec in xmm0; the graphic detail result is compared with comiss).
float BaseAppFrameDelta(char* host) {
    char* fn = Seam(host, 0x90, GB_GP(const char, 0x140c455bd));
    return F(FloatInvoker, fn, 0x18)(fn);
}
float GraphicDetail(char* host) {
    char* fn = Seam(host, 0x130, GB_GP(const char, 0x140c455d1));
    return F(FloatInvoker, fn, 0x18)(fn);
}

}  // namespace gt::world::bg0280

GB_HOOK(0x1404005f0, gt::world::bg0280::CreateObject)
GB_HOOK(0x140400b80, gt::world::bg0280::ReleaseBackground)
GB_HOOK(0x140400c90, gt::world::bg0280::OwnerSurfaceOf)
GB_HOOK(0x140400d10, gt::world::bg0280::InvokeTileDraw)
GB_HOOK(0x140400ed0, gt::world::bg0280::Destroy)
GB_HOOK(0x140401060, gt::world::bg0280::ObjectAt)
GB_HOOK(0x140401100, gt::world::bg0280::DeleteObject)
GB_HOOK(0x1404012c0, gt::world::bg0280::OnAudioDisabled)
GB_HOOK(0x140401430, gt::world::bg0280::MemberAt)
GB_HOOK(0x140401540, gt::world::bg0280::SurfaceSetMode)
GB_HOOK(0x1404015f0, gt::world::bg0280::SurfaceOwnerFlag)
GB_HOOK(0x140401690, gt::world::bg0280::SurfaceSetDivisor)
GB_HOOK(0x1404018a0, gt::world::bg0280::Blit)
GB_HOOK(0x140401a40, gt::world::bg0280::BlitOffset)
GB_HOOK(0x140401bf0, gt::world::bg0280::BlitScaledAnim)
GB_HOOK(0x140401e50, gt::world::bg0280::BlitRotatedAnim)
GB_HOOK(0x140402070, gt::world::bg0280::SurfaceInt1c)
GB_HOOK(0x140402100, gt::world::bg0280::SurfaceInt20)
GB_HOOK(0x140402190, gt::world::bg0280::SurfaceInt24)
GB_HOOK(0x140402220, gt::world::bg0280::SurfaceInt28)
GB_HOOK(0x1404022b0, gt::world::bg0280::SurfaceSetMode0)
GB_HOOK(0x140402360, gt::world::bg0280::SurfaceSetMode2)
GB_HOOK(0x140402420, gt::world::bg0280::SurfaceSetDivisor4)
GB_HOOK(0x1404025c0, gt::world::bg0280::SurfaceSetDivisor1)
GB_HOOK(0x140402710, gt::world::bg0280::BlitAnchored)
GB_HOOK(0x140402c60, gt::world::bg0280::BlitScaledAnimNoBatcher)
GB_HOOK(0x140402ea0, gt::world::bg0280::BlitRotatedAnimPlain)
GB_HOOK(0x140403080, gt::world::bg0280::ConstructPlainMember)
GB_HOOK(0x140403270, gt::world::bg0280::MakeSurfaceHolder)
GB_HOOK(0x1404033d0, gt::world::bg0280::ConstructDerivedMember)
GB_HOOK(0x1404035f0, gt::world::bg0280::ConstructMember)
GB_HOOK(0x140403880, gt::world::bg0280::FillRect)
GB_HOOK(0x1404038d0, gt::world::bg0280::FillRectXYWH)
GB_HOOK(0x140403940, gt::world::bg0280::ScreenRect)
GB_HOOK(0x140403990, gt::world::bg0280::BaseAppDelta)
GB_HOOK(0x1404039c0, gt::world::bg0280::GameLogicTimeOfDay)
GB_HOOK(0x140403a00, gt::world::bg0280::BaseAppFrameDelta)
GB_HOOK(0x140403a40, gt::world::bg0280::GraphicDetail)
GB_HOOK(0x140403a80, gt::world::bg0280::TileMapSize)
GB_HOOK(0x140403ac0, gt::world::bg0280::Lrand48)
