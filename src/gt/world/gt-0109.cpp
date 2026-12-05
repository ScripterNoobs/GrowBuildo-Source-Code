// Batch gt-0109 (work/batches.json index 108): world / tiles / rendering.
//
// Small helpers of the large gt-app game/client root object ("self" below,
// opaque, fields via GB_FIELD at observed offsets):
//   +0x1b18  std::map<int, Entry*> header (root +0x1b20), node key +0x20,
//            node value +0x28 (Entry: +0x12b8 tile info, +0x12e0 stats,
//            +0x1470 property owner)
//   +0x1b40  pointer to a pointer to the world view object
//   +0x1b50  std::function<...> (callback mirrored into (*view)+0x120)
//   +0x1b70  pointer (+0x188 int key, +0x18c bool)
// 0x1401a7660 builds a table of 18 std::function objects (0x240 bytes) whose
// callable targets capture `self`; 0x1401a7440 is its destructor.
// 0x1401a7c70 builds a Proton VariantList (8 x Variant, 0x48 bytes each:
// m_type +0, m_string +0x20, m_pSig_onChanged +0x40) per iteration; the
// list is not passed to the callee (dead after LTO) but is constructed and
// destroyed exactly as in the binary (Variant dtor inlined, out-of-line
// Variant::~Variant 0x140622750 only on the exception path).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
std::uint32_t sub_14073e870(const void* p);                  // returns *(u32*)p
int sub_1407ca770(void* owner, int prop);
float sub_1401911b0(float a, float b);                       // NaN-propagating add
void* sub_140321fd0(const void* src_root, void* parent);     // _Rb_tree<int>::_M_copy
void sub_14032a580(void* view, std::int32_t key, std::int64_t a, std::int64_t b);
void* sub_140aec260(void* node);                             // _Rb_tree_increment
void sub_14009d720(void* node);                              // _Rb_tree<int>::_M_erase
void sub_140af1ff0(void* p, std::uint64_t size);             // operator delete(void*, size_t)
void sub_1405fe1c0(void* p, void* arg, int flag);
void sub_140622750(void* variant);                           // Variant::~Variant
[[noreturn]] void sub_140b99cb0();                           // std::__throw_bad_function_call
void* sub_1401a7660(void* out, void* self);
void sub_1401a7440(void* table);
}

namespace gt::world {

using gt::enet::RawStdFunction;
using gt::enet::RawString;
using gt::enet::SpCountedBase;

namespace {

// 18 std::function objects, built by 0x1401a7660.
struct FnTable18 {
    RawStdFunction f[18];
};
static_assert(sizeof(FnTable18) == 0x240);

// Proton Variant (shared/util/Variant.h), GCC layout.
struct Variant {
    std::int32_t type;          // +0x00 m_type
    std::uint8_t unknown_4[0x1c];  // +0x04 m_pVoid / m_var
    RawString str;              // +0x20 m_string
    void* sig;                  // +0x40 m_pSig_onChanged
};
static_assert(offsetof(Variant, str) == 0x20);
static_assert(offsetof(Variant, sig) == 0x40);
static_assert(sizeof(Variant) == 0x48);

struct VariantList {
    Variant v[8];
};
static_assert(sizeof(VariantList) == 0x240);

struct RbNodeInt {
    std::int32_t color;         // +0x00
    std::uint8_t unknown_4[4];
    RbNodeInt* parent;          // +0x08
    RbNodeInt* left;            // +0x10
    RbNodeInt* right;           // +0x18
    std::int32_t key;           // +0x20
    std::uint8_t unknown_24[4];
    void* value;                // +0x28 (map nodes only)
};
static_assert(offsetof(RbNodeInt, key) == 0x20);
static_assert(offsetof(RbNodeInt, value) == 0x28);

// std::set<int> header as a local (compare object omitted: empty).
struct RbHeader {
    std::int32_t color;         // +0x00
    std::uint8_t unknown_4[4];
    RbNodeInt* parent;          // +0x08 root
    RbNodeInt* left;            // +0x10 leftmost
    RbNodeInt* right;           // +0x18 rightmost
    std::uint64_t count;        // +0x20
};

// std::map<int, ...>::lower_bound + "!(key < node.key)" check, as inlined.
inline RbNodeInt* MapFind(char* header, RbNodeInt* x, std::int32_t key) {
    RbNodeInt* y = reinterpret_cast<RbNodeInt*>(header);
    while (x != nullptr) {
        if (key <= x->key) {
            y = x;
            x = x->left;
        } else {
            x = x->right;
        }
    }
    if (y == reinterpret_cast<RbNodeInt*>(header) || key < y->key) return nullptr;
    return y;
}

inline void DestroyFn(RawStdFunction* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

// Inlined ~Variant: delete m_pSig_onChanged (boost::signals2::signal,
// devirtualized when the deleting dtor is 0x14010ba20), then ~string.
inline void DestroyVariantInline(Variant* v, char* signal_vptr) {
    char* sig = static_cast<char*>(v->sig);
    if (sig != nullptr) {
        using Dtor = void (*)(void*);
        Dtor d = GB_VCALL(void(void*), sig, 0x8);
        if (reinterpret_cast<char*>(d) == GB_GP(char, 0x14010ba20)) {
            SpCountedBase* pn = GB_FIELD(SpCountedBase*, sig, 0x10);
            GB_FIELD(char*, sig, 0x0) = signal_vptr;
            if (pn != nullptr) {
                if (__atomic_sub_fetch(&pn->use_count, 1, __ATOMIC_ACQ_REL) == 0) {
                    GB_VCALL(void(void*), pn, 0x10)(pn);
                    if (__atomic_sub_fetch(&pn->weak_count, 1, __ATOMIC_ACQ_REL) == 0) {
                        Dtor destroy = GB_VCALL(void(void*), pn, 0x18);
                        if (reinterpret_cast<void*>(destroy) == GB_G(void*, 0x140d05610))
                            GB_VCALL(void(void*), pn, 0x8)(pn);
                        else
                            destroy(pn);
                    }
                }
            }
            sub_140af1ff0(sig, 0x18);
        } else {
            d(sig);
        }
    }
    if (v->str.p != v->str.buf) sub_140af1ff0(v->str.p, v->str.cap + 1);
}

}  // namespace

// 0x1401a7440: destroys the 18-entry std::function table (last to first).
void FnTable18_Destroy(FnTable18* t) {
    for (int i = 17; i >= 0; --i) DestroyFn(&t->f[i]);
}

// 0x1401a7660: builds the 18-entry std::function table; every non-empty
// entry captures `self` (functor word 0) except entries 10 and 11 which hold
// plain function pointers read from .refptr slots.  Manager pointers come
// from the constant table at 0x140bea080.., invokers are code addresses.
FnTable18* FnTable18_Build(FnTable18* out, void* self) {
    auto set = [&](int i, void* data0, std::uint64_t mgr_va, std::uint64_t inv_va) {
        RawStdFunction& f = out->f[i];
        f.storage[0] = reinterpret_cast<std::uint64_t>(data0);
        f.storage[1] = 0;
        f.manager = GB_G(gt::enet::StdFunctionManager, mgr_va);
        f.invoker = GB_GP(char, inv_va);
    };
    auto clear = [&](int i) {
        out->f[i].storage[0] = 0;
        out->f[i].storage[1] = 0;
        out->f[i].manager = nullptr;
        out->f[i].invoker = nullptr;
    };
    set(0, self, 0x140bea088, 0x140259bb0);
    set(1, self, 0x140bea090, 0x140257760);
    set(2, self, 0x140bea0a8, 0x1402574d0);
    // entry 3: empty functor, but manager/invoker are set
    out->f[3].storage[0] = 0;
    out->f[3].storage[1] = 0;
    out->f[3].manager = GB_G(gt::enet::StdFunctionManager, 0x140bea0c0);
    out->f[3].invoker = GB_GP(char, 0x14025f080);
    set(4, self, 0x140bea0b0, 0x140256570);
    set(5, self, 0x140bea098, 0x1402577d0);
    set(6, self, 0x140bea0a0, 0x14025b840);
    out->f[7].storage[0] = 0;
    out->f[7].storage[1] = 0;
    out->f[7].manager = GB_G(gt::enet::StdFunctionManager, 0x140bea0b8);
    out->f[7].invoker = GB_GP(char, 0x140256620);
    out->f[8].storage[0] = 0;
    out->f[8].storage[1] = 0;
    out->f[8].manager = GB_G(gt::enet::StdFunctionManager, 0x140bea0c8);
    out->f[8].invoker = GB_GP(char, 0x140256690);
    out->f[9].storage[0] = 0;
    out->f[9].storage[1] = 0;
    out->f[9].manager = GB_G(gt::enet::StdFunctionManager, 0x140bea0d0);
    out->f[9].invoker = GB_GP(char, 0x14025f0f0);
    set(10, GB_G(void*, 0x140d05020), 0x140bea080, 0x140256710);
    set(11, GB_G(void*, 0x140d05010), 0x140bea080, 0x140256710);
    clear(12);
    clear(13);
    clear(14);
    clear(15);
    clear(16);
    out->f[17].storage[0] = 0;
    out->f[17].storage[1] = 0;
    out->f[17].manager = GB_G(gt::enet::StdFunctionManager, 0x140bea0d8);
    out->f[17].invoker = GB_GP(char, 0x14025afe0);
    return out;
}

// 0x1401a7920: four colour bytes of the current view object (16-byte result).
std::uint32_t* GetViewColor(std::uint32_t* out, void* self) {
    char* view_pp = GB_FIELD(char*, self, 0x1b40);
    if (view_pp != nullptr) {
        char* o = GB_FIELD(char*, GB_FIELD(char*, view_pp, 0x0), 0xf8);
        out[0] = static_cast<std::uint8_t>(o[0xa0]);
        out[1] = static_cast<std::uint8_t>(o[0xac]);
        std::uint32_t c = static_cast<std::uint8_t>(o[0xb8]);
        std::uint32_t d = static_cast<std::uint8_t>(o[0xc4]);
        out[2] = c;
        out[3] = d;
    } else {
        std::memset(out, 0, 16);
    }
    return out;
}

// 0x1401a7970: snapshot of the map entry `id` (0x2c-byte result).
std::uint32_t* GetEntrySnapshot(std::uint32_t* out, void* self, std::int32_t id) {
    RbNodeInt* root = GB_FIELD(RbNodeInt*, self, 0x1b20);
    if (root != nullptr) {
        RbNodeInt* y = MapFind(static_cast<char*>(self) + 0x1b18, root, id);
        if (y != nullptr) {
            char* e = static_cast<char*>(y->value);
            std::uint32_t* stats = GB_FIELD(std::uint32_t*, e, 0x12e0);
            if (stats != nullptr) {
                std::uint8_t* tile = GB_FIELD(std::uint8_t*, e, 0x12b8);
                std::uint32_t r = static_cast<std::uint32_t>(sub_1407ca770(GB_FIELD(void*, e, 0x1470), 0x111c));
                out[0] = r;
                out[1] = stats[4];
                out[2] = stats[5];
                out[3] = stats[6];
                out[4] = sub_14073e870(stats + 7);
                out[5] = sub_14073e870(stats + 8);
                out[6] = sub_14073e870(stats + 9);
                out[7] = tile[0xf8];
                out[8] = tile[0xdd];
                out[9] = tile[0x138];
                out[10] = tile[0x85];
                return out;
            }
        }
    }
    std::memset(reinterpret_cast<char*>(out) + 0x10, 0, 16);
    std::memset(out, 0, 16);
    std::memset(reinterpret_cast<char*>(out) + 0x1c, 0, 16);
    return out;
}

// 0x1401a7aa0: move-assign `src` into self+0x1b50, then copy it into the
// current view's std::function at +0x120.
void SetViewCallback(void* self, RawStdFunction* src) {
    gt::enet::StdFunctionManager m = src->manager;
    void* inv = src->invoker;
    RawStdFunction tmp{};
    if (m != nullptr) {
        tmp.storage[0] = src->storage[0];
        tmp.storage[1] = src->storage[1];
        src->manager = nullptr;
        src->invoker = nullptr;
    }
    RawStdFunction& dst = GB_FIELD(RawStdFunction, self, 0x1b50);
    std::uint64_t old0 = dst.storage[0], old1 = dst.storage[1];
    dst.storage[0] = tmp.storage[0];
    dst.storage[1] = tmp.storage[1];
    gt::enet::StdFunctionManager oldm = dst.manager;
    void* oldi = dst.invoker;
    dst.manager = m;
    dst.invoker = inv;
    tmp.storage[0] = old0;
    tmp.storage[1] = old1;
    tmp.manager = oldm;
    tmp.invoker = oldi;
    if (oldm != nullptr) oldm(&tmp, &tmp, 3);

    void** view_pp = GB_FIELD(void**, self, 0x1b40);
    if (view_pp == nullptr) return;
    RawStdFunction copy{};
    gt::enet::StdFunctionManager m2 = dst.manager;
    void* inv2;
    char* view;
    RawStdFunction moved{};
    if (m2 != nullptr) {
        m2(&copy, &dst, 2);
        inv2 = dst.invoker;
        m2 = dst.manager;
        copy.invoker = inv2;
        copy.manager = m2;
        view = static_cast<char*>(*view_pp);
        if (m2 != nullptr) {
            moved.storage[0] = copy.storage[0];
            moved.storage[1] = copy.storage[1];
            copy.manager = nullptr;
            copy.invoker = nullptr;
        }
    } else {
        view = static_cast<char*>(*view_pp);
        inv2 = nullptr;
    }
    RawStdFunction& vf = GB_FIELD(RawStdFunction, view, 0x120);
    RawStdFunction old{};
    old.storage[0] = vf.storage[0];
    old.storage[1] = vf.storage[1];
    vf.storage[0] = moved.storage[0];
    vf.storage[1] = moved.storage[1];
    old.manager = vf.manager;
    old.invoker = vf.invoker;
    vf.manager = m2;
    vf.invoker = inv2;
    if (old.manager != nullptr) {
        old.manager(&old, &old, 3);
        if (copy.manager != nullptr) copy.manager(&copy, &copy, 3);
    }
}

// 0x1401a7c70: re-applies every id of the view's id set (copy of the set
// at view+0x140), refreshes the four 12-byte slots at view->+0xf8 +0xa0..,
// then runs the table callbacks 0 and 10 for the selected map entry.
void RefreshView(void* self) {
    void** view_pp = GB_FIELD(void**, self, 0x1b40);
    if (view_pp == nullptr) return;

    char* view = static_cast<char*>(*view_pp);
    {
        RbHeader hdr;
        hdr.color = 0;
        hdr.parent = nullptr;
        hdr.left = reinterpret_cast<RbNodeInt*>(&hdr);
        hdr.right = reinterpret_cast<RbNodeInt*>(&hdr);
        hdr.count = 0;
        RbNodeInt* src_root = GB_FIELD(RbNodeInt*, view, 0x150);
        if (src_root != nullptr) {
            struct SetGuard {
                RbHeader* h;
                bool armed;
                ~SetGuard() {
                    if (armed) sub_14009d720(h->parent);
                }
            } guard{&hdr, true};
            RbNodeInt* root = static_cast<RbNodeInt*>(sub_140321fd0(src_root, &hdr));
            RbNodeInt* lm = root;
            RbNodeInt* x = root;
            do {
                lm = x;
                x = x->left;
            } while (x != nullptr);
            hdr.left = lm;
            RbNodeInt* rm;
            x = root;
            do {
                rm = x;
                x = x->right;
            } while (x != nullptr);
            hdr.right = rm;
            hdr.parent = root;
            hdr.count = GB_FIELD(std::uint64_t, view, 0x168);
            RbNodeInt* end = reinterpret_cast<RbNodeInt*>(&hdr);
            RbNodeInt* n = lm;
            if (n != end) {
                do {
                    sub_14032a580(view_pp, n->key, 0, 0);
                    n = static_cast<RbNodeInt*>(sub_140aec260(n));
                } while (n != end);
                root = hdr.parent;
            }
            guard.armed = false;
            while (root != nullptr) {
                sub_14009d720(root->right);
                RbNodeInt* next = root->left;
                sub_140af1ff0(root, 0x28);
                root = next;
            }
            view = static_cast<char*>(*view_pp);
        }
    }

    char* x = GB_FIELD(char*, view, 0xf8);
    char* signal_vptr = GB_G(char*, 0x140d08a90) + 0x10;
    char* slot_end = x + 0xd0;
    for (char* slot = x + 0xa0;; ) {
        VariantList vl;
        for (int i = 0; i < 8; ++i) {
            vl.v[i].type = 0;
            vl.v[i].str.p = vl.v[i].str.buf;
            vl.v[i].str.n = 0;
            vl.v[i].str.buf[0] = 0;
            vl.v[i].sig = nullptr;
        }
        {
            struct ListGuard {
                VariantList* l;
                bool armed;
                ~ListGuard() {
                    if (armed)
                        for (int i = 7; i >= 0; --i) sub_140622750(&l->v[i]);
                }
            } guard{&vl, true};
            sub_1405fe1c0(slot, GB_FIELD(void*, x, 0xf8), 1);
            guard.armed = false;
        }
        for (int i = 7; i >= 0; --i) DestroyVariantInline(&vl.v[i], signal_vptr);
        slot += 0xc;
        if (slot == slot_end) break;
    }

    char* sel = GB_FIELD(char*, self, 0x1b70);
    if (sel == nullptr || GB_FIELD(std::uint8_t, sel, 0x18c) == 0) return;
    RbNodeInt* root = GB_FIELD(RbNodeInt*, self, 0x1b20);
    if (root == nullptr) return;
    RbNodeInt* y = MapFind(static_cast<char*>(self) + 0x1b18, root, GB_FIELD(std::int32_t, sel, 0x188));
    if (y == nullptr) return;
    if (GB_FIELD(void*, y->value, 0x12e0) == nullptr) return;

    FnTable18 table;
    sub_1401a7660(&table, self);
    struct TableGuard {
        FnTable18* t;
        bool armed;
        ~TableGuard() {
            if (armed) sub_1401a7440(t);
        }
    } guard{&table, true};
    char* stats = GB_FIELD(char*, y->value, 0x12e0);
    stats[0xc] = 0;
    std::int32_t v = static_cast<std::int32_t>(sub_14073e870(stats + 4));
    if (table.f[0].manager == nullptr) sub_140b99cb0();
    void* r = reinterpret_cast<void* (*)(void*, std::int32_t*)>(table.f[0].invoker)(&table.f[0], &v);
    v = 0;
    if (table.f[10].manager == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*, void*, std::int32_t*)>(table.f[10].invoker)(&table.f[10], r, &v);
    guard.armed = false;
    sub_1401a7440(&table);
}

namespace {

inline std::uint32_t FBits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}
inline float BitsF(std::uint32_t u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

// One "centre minus half extent" computation as inlined in 0x1401a9770:
// result = g - h * 0.5f with the original's NaN handling (signalling NaNs are
// quieted, NaN inputs go through the NaN-propagating add 0x1401911b0, a NaN
// difference becomes the canonical NaN at 0x140bea0e0).
inline float HalfOffset(const char* base, std::uint32_t h_off, std::uint32_t g_off) {
    std::uint32_t hb = sub_14073e870(base + h_off);
    float hf;
    if ((~hb & 0x7f800000u) == 0 && (hb & 0x7fffffu) != 0) {
        if ((hb & 0x400000u) != 0) {
            // quiet NaN: always ends in the NaN-propagating add
            std::uint32_t gb = sub_14073e870(base + g_off);
            return sub_1401911b0(BitsF(gb), BitsF(hb));
        }
        hb |= 0x400000u;
        hf = BitsF(hb);
    } else {
        hf = BitsF(hb) * GB_G(float, 0x140bea000);
        if (hf != hf) {
            std::uint32_t gb = sub_14073e870(base + g_off);
            return sub_1401911b0(BitsF(gb), GB_G(float, 0x140bea0e0));
        }
        hb = FBits(hf);
    }
    std::uint32_t gb = sub_14073e870(base + g_off);
    float gf = BitsF(gb);
    if ((~gb & 0x7f800000u) == 0 && (gb & 0x7fffffu) != 0) return sub_1401911b0(gf, hf);
    if ((~hb & 0x7f800000u) == 0 && (hb & 0x7fffffu) != 0) return sub_1401911b0(gf, hf);
    float d = gf - hf;
    std::uint32_t db = FBits(d);
    if (d != d) db = GB_G(std::uint32_t, 0x140bea0e0);
    return BitsF(db);
}

}  // namespace

// 0x1401a9770: lambda body; copies tile/item properties into the target
// object.  Captures: [0] target, [1] pointer to the source object pointer,
// [2] tile info.
std::uint32_t CopyTileProperties(void** cap) {
    char* t = static_cast<char*>(cap[0]);
    const char* s = *static_cast<char**>(cap[1]);
    GB_FIELD(std::uint32_t, t, 0x28) = sub_14073e870(s + 0x4);
    GB_FIELD(std::uint32_t, t, 0x2c) = sub_14073e870(s + 0x8);
    GB_FIELD(std::uint32_t, t, 0x34c) = sub_14073e870(s + 0xa0);
    GB_FIELD(std::uint32_t, t, 0x30) = sub_14073e870(s + 0xc);
    GB_FIELD(std::uint32_t, t, 0x34) = sub_14073e870(s + 0x10);
    GB_FIELD(float, t, 0xd0) = HalfOffset(s, 0xc8, 0xbc);
    GB_FIELD(float, t, 0xd4) = HalfOffset(s, 0xd8, 0xcc);
    const std::uint8_t* tile = static_cast<const std::uint8_t*>(cap[2]);
    GB_FIELD(bool, t, 0x2c9) = tile[0xb8] != 0;
    GB_FIELD(bool, t, 0x2d8) = tile[0xb9] != 0;
    GB_FIELD(bool, t, 0x2d0) = tile[0xf9] != 0;
    GB_FIELD(bool, t, 0x2da) = tile[0x108] != 0;
    GB_FIELD(bool, t, 0x2d9) = tile[0xf8] != 0;
    GB_FIELD(bool, t, 0x2c8) = tile[0x85] != 0;
    GB_FIELD(std::uint32_t, t, 0x2e8) = sub_14073e870(tile + 0x100);
    GB_FIELD(std::uint32_t, t, 0x90) = sub_14073e870(tile + 0x12c);
    GB_FIELD(std::uint32_t, t, 0x24) = sub_14073e870(tile + 0x104);
    GB_FIELD(std::uint32_t, t, 0x2cc) = sub_14073e870(tile + 0xfc);
    GB_FIELD(std::uint32_t, t, 0x2f0) = sub_14073e870(tile + 0xe0);
    GB_FIELD(std::uint32_t, t, 0x2ec) = sub_14073e870(tile + 0x1a4);
    std::uint32_t r = sub_14073e870(s + 0xa8);
    GB_FIELD(std::uint32_t, t, 0x2d4) = r;
    return r;
}

}  // namespace gt::world

GB_HOOK(0x1401a7440, gt::world::FnTable18_Destroy)
GB_HOOK(0x1401a7660, gt::world::FnTable18_Build)
GB_HOOK(0x1401a7920, gt::world::GetViewColor)
GB_HOOK(0x1401a7970, gt::world::GetEntrySnapshot)
GB_HOOK(0x1401a7aa0, gt::world::SetViewCallback)
GB_HOOK(0x1401a7c70, gt::world::RefreshView)
GB_HOOK(0x1401a9770, gt::world::CopyTileProperties)
