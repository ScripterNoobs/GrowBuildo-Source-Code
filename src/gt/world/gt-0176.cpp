// Batch gt-0176 (batch index 175): world / tiles / rendering helpers.
//
// Mostly std::function invokers (_M_invoke) of NativeWorldView lambdas that
// unpack their by-reference arguments and forward to original functions, plus
// the out-of-line container helpers those lambdas use:
//   * std::_Rb_tree<uint32,...>::_M_get_insert_hint_unique_pos (4 identical
//     instantiations, key passed by value after IPA-SRA),
//   * std::vector<T>::_M_realloc_append for 16- and 8-byte elements,
//   * std::unordered_map<uint64, 24-byte>::_M_emplace_uniq (identity hash),
//   * GL enable/disable/depth/clear state wrapper with the fixed-function
//     emulation flags (GL_TEXTURE_2D, GL_CLIP_PLANE0, GL_LIGHTING, GL_LIGHT0,
//     GL_COLOR_MATERIAL).
// Translated 1:1 from text/chunks/140266190.asm (Hex-Rays only as a hint);
// landing pads checked against the LSDA call-site tables.
#include <cstddef>
#include <cstdint>
#include <immintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

// ---------------------------------------------------------------------------
// Original functions / runtime entries used here.
extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140abd5c0(void* e, const char* what);                    // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* e);                                      // std::runtime_error::~runtime_error
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // std::logic_error::~logic_error
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
[[noreturn]] void sub_140b99880();                                // std::__throw_bad_array_new_length
[[noreturn]] void sub_140b99840();                                // std::__throw_bad_alloc
void* sub_140aec1b0(void* node);                                  // _Rb_tree_decrement
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void* sub_140aec890(void* node, void* header);                    // _Rb_tree_rebalance_for_erase
void sub_140acf650(void* s);                                      // std::string::~basic_string
gt::enet::RawString* sub_140acf670(gt::enet::RawString* s, std::uint64_t pos, std::uint64_t len1,
                                   const char* p, std::uint64_t len2);  // std::string::_M_replace
gt::enet::RawString* sub_140ad2390(gt::enet::RawString* s, const char* p,
                                   std::uint64_t n);              // std::string::_M_append
void sub_140a71b40(void* out_pair, void* policy, std::uint64_t n_bkt, std::uint64_t n_elt,
                   std::uint64_t n_ins);                          // _Prime_rehash_policy::_M_need_rehash
void* memcpy(void* d, const void* s, std::size_t n);              // import thunk 0x1409e1470
void* memset(void* d, int c, std::size_t n);                      // import thunk 0x1409e1248

// original code
std::uint64_t sub_140198db0(void* a1, void* a2, void* a3, std::uint32_t flag);
std::uint64_t sub_1405c51a0(std::uint32_t a1, float a2, float a3, float a4, float a5);
void sub_1405e3160();
std::uint64_t sub_14079bfb0(std::uint64_t w, std::uint64_t h, void* tiles, std::uint64_t x,
                            std::uint32_t y);
std::uint64_t sub_1405e01a0(void* tex, float x, float y, std::uint32_t a4, std::uint32_t a5,
                            void* a6, std::uint32_t a7, std::uint32_t a8, float a9, void* a10,
                            std::uint32_t a11, std::uint32_t a12, void* a13, void* a14);
void* sub_140239960(void* map, void* key);
void sub_140001520(gt::enet::RawString* out, std::uint32_t v);    // std::to_string
void sub_14015d8b0(void* self, gt::enet::RawString* s);
std::uint64_t sub_1401ef2a0(void* a1, void* a2);
std::uint64_t sub_1401f0fc0(void* a1, void* a2, void* a3, void* a4);
std::uint64_t sub_1401f1a50(void* a1, void* a2, void* a3);
void sub_14077abe0(void* a1, std::uint32_t a2, float a3, float a4, float a5, float a6, float a7,
                   std::uint32_t a8, void* fns, std::uint64_t a10);
void sub_140001e00(void* fns);                                    // destroys the 3 std::function
std::uint64_t sub_1407a9c20(void* a1, std::uint32_t a2, void* a3, float a4, std::uint32_t a5,
                            std::uint64_t a6);
std::uint64_t sub_1401f2450(void* a1, std::uint32_t a2);
std::uint64_t sub_1401f3a80(void* a1, void* a2, void* a3, void* a4);
void sub_1401c5b70(void* a1, void* a2, void* a3);
std::uint64_t sub_1407e1e40(void* a1, float a2, void* a3);
void* sub_140241830(void* tree, void* hint, void* key_tuple);
void sub_1401b7700(void* a1, void* a2, void* a3);
std::uint64_t sub_1401fc510(void* a1);
void sub_14082b240(void* a1, void* rect, void* vec);
void sub_1402706f0(void* vec, const void* elem);
struct HashInsertResult;
HashInsertResult* sub_140271360(HashInsertResult* out, void* ht, const std::uint64_t* key,
                                const void* value);
}

extern "C" {
__declspec(dllimport) void __stdcall glEnable(unsigned int cap);
__declspec(dllimport) void __stdcall glDisable(unsigned int cap);
__declspec(dllimport) void __stdcall glDepthFunc(unsigned int func);
__declspec(dllimport) void __stdcall glDepthMask(unsigned char flag);
__declspec(dllimport) void __stdcall glClear(unsigned int mask);
}

// pair<iterator, bool> of the unordered_map emplace (0x140271360).
struct HashInsertResult {
    void* node;            // +0x00
    std::uint8_t inserted; // +0x08
};

namespace gt::world {

namespace {

using gt::enet::RawString;
using gt::enet::RawStdFunction;

template <typename T>
inline T& F(const void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

// std::_Rb_tree_node_base + key (uint32 at +0x20).
struct RbNode {
    std::int32_t color;  // +0x00
    std::uint8_t unknown_4[4];
    RbNode* parent;      // +0x08
    RbNode* left;        // +0x10
    RbNode* right;       // +0x18
    std::uint32_t key;   // +0x20
};
static_assert(offsetof(RbNode, left) == 0x10);
static_assert(offsetof(RbNode, right) == 0x18);
static_assert(offsetof(RbNode, key) == 0x20);

// std::_Rb_tree (empty comparator at +0, header at +8, node count at +0x28).
struct RbTree {
    std::uint8_t compare[8];  // +0x00
    std::int32_t color;       // +0x08 header
    std::uint8_t unknown_c[4];
    RbNode* root;             // +0x10
    RbNode* leftmost;         // +0x18
    RbNode* rightmost;        // +0x20
    std::uint64_t count;      // +0x28
};
static_assert(offsetof(RbTree, root) == 0x10);
static_assert(offsetof(RbTree, leftmost) == 0x18);
static_assert(offsetof(RbTree, rightmost) == 0x20);
static_assert(offsetof(RbTree, count) == 0x28);

struct RbPosPair {
    RbNode* first;
    RbNode* second;
};

inline RbNode* Header(RbTree* t) { return reinterpret_cast<RbNode*>(&t->color); }

// _M_get_insert_unique_pos(key)
inline RbPosPair GetInsertUniquePos(RbTree* t, std::uint32_t k) {
    RbNode* x = t->root;
    RbNode* y = Header(t);
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < x->key;
        x = comp ? x->left : x->right;
    }
    RbNode* j = y;
    if (comp) {
        if (j == t->leftmost) return {x, y};
        j = static_cast<RbNode*>(sub_140aec1b0(j));
    }
    if (j->key < k) return {x, y};
    return {j, nullptr};
}

// _M_get_insert_hint_unique_pos(hint, key) - libstdc++ bits/stl_tree.h.
inline RbPosPair* GetInsertHintUniquePos(RbPosPair* out, RbTree* t, RbNode* pos, std::uint32_t k) {
    if (pos == Header(t)) {
        if (t->count > 0 && t->rightmost->key < k) {
            *out = {nullptr, t->rightmost};
            return out;
        }
        *out = GetInsertUniquePos(t, k);
        return out;
    }
    if (k < pos->key) {
        if (pos == t->leftmost) {
            *out = {t->leftmost, t->leftmost};
            return out;
        }
        RbNode* before = static_cast<RbNode*>(sub_140aec1b0(pos));
        if (before->key < k) {
            if (before->right == nullptr) *out = {nullptr, before};
            else *out = {pos, pos};
            return out;
        }
        *out = GetInsertUniquePos(t, k);
        return out;
    }
    if (pos->key < k) {
        if (pos == t->rightmost) {
            *out = {nullptr, t->rightmost};
            return out;
        }
        RbNode* after = static_cast<RbNode*>(sub_140aec260(pos));
        if (k < after->key) {
            if (pos->right == nullptr) *out = {nullptr, pos};
            else *out = {after, after};
            return out;
        }
        *out = GetInsertUniquePos(t, k);
        return out;
    }
    *out = {pos, nullptr};
    return out;
}

// std::__detail::_Hash_node<pair<const uint64, 24-byte value>, false>.
struct HashNode {
    HashNode* next;            // +0x00
    std::uint64_t key;         // +0x08
    std::uint64_t value[3];    // +0x10
};
static_assert(offsetof(HashNode, key) == 0x8);
static_assert(offsetof(HashNode, value) == 0x10);
static_assert(sizeof(HashNode) == 0x28);

// std::_Hashtable (identity hash, no cached hash code).
struct Hashtable {
    HashNode** buckets;           // +0x00
    std::uint64_t bucket_count;   // +0x08
    HashNode* before_begin;       // +0x10
    std::uint64_t element_count;  // +0x18
    float max_load_factor;        // +0x20 _Prime_rehash_policy
    std::uint8_t unknown_24[4];
    std::uint64_t next_resize;    // +0x28
    HashNode* single_bucket;      // +0x30
};
static_assert(offsetof(Hashtable, bucket_count) == 0x8);
static_assert(offsetof(Hashtable, before_begin) == 0x10);
static_assert(offsetof(Hashtable, element_count) == 0x18);
static_assert(offsetof(Hashtable, max_load_factor) == 0x20);
static_assert(offsetof(Hashtable, next_resize) == 0x28);
static_assert(offsetof(Hashtable, single_bucket) == 0x30);

// Value built by the lock-area lambdas before inserting (24 bytes; bytes
// 0x12..0x17 are left uninitialised like in the original).
struct LockAreaValue {
    std::uint64_t key;         // +0x00
    std::uint64_t packed;      // +0x08
    std::uint8_t b_1a;         // +0x10
    std::uint8_t b_a0;         // +0x11
    std::uint8_t unknown_12[6];
};
static_assert(sizeof(LockAreaValue) == 24);

// Inline lookup of the lock-area lambdas (find(key) of the hashtable,
// returns the predecessor link, or nullptr when not found).
inline HashNode** HashFindPrev(Hashtable* ht, std::uint64_t key) {
    if (ht->element_count != 0) {
        std::uint64_t n = ht->bucket_count;
        std::uint64_t bkt = key % n;
        HashNode* prev = reinterpret_cast<HashNode*>(ht->buckets[bkt]);
        if (prev == nullptr) return nullptr;
        HashNode* p = prev->next;
        std::uint64_t pk = p->key;
        while (key != pk) {
            HashNode* nx = p->next;
            if (nx == nullptr) return nullptr;
            pk = nx->key;
            prev = p;
            if (pk % n != bkt) return nullptr;
            p = nx;
        }
        return &prev->next;
    }
    HashNode* p = ht->before_begin;
    if (p == nullptr) return nullptr;
    HashNode** link = &ht->before_begin;
    while (key != p->key) {
        HashNode* nx = p->next;
        link = &p->next;
        if (nx == nullptr) return nullptr;
        p = nx;
    }
    return link;
}

// Builds the value from the 248-byte tile and inserts it (shared tail of
// 0x140271690 / 0x140271840).
inline void* LockAreaInsert(Hashtable* ht, std::uint64_t* key_slot, const std::uint8_t* tile,
                            std::uint64_t key) {
    LockAreaValue v;
    v.key = key;
    v.b_1a = static_cast<std::uint8_t>(F<std::uint16_t>(tile, 0x1a));
    std::uint64_t packed = F<std::uint16_t>(tile, 0x18);
    packed = (packed << 16) | F<std::uint16_t>(tile, 0x2);
    packed = (packed << 16) | F<std::uint16_t>(tile, 0x0);
    packed = (packed << 16) | F<std::uint16_t>(tile, 0x14);
    v.packed = packed;
    v.b_a0 = F<std::uint8_t>(tile, 0xa0);
    HashInsertResult r;
    sub_140271360(&r, ht, key_slot, &v);
    return static_cast<char*>(r.node) + 0x10;
}

// std::string move construction as inlined by the original (SSO copies
// ((len + 1) & 0x3f) bytes).
inline void MoveString(RawString* dst, RawString* src) {
    dst->p = dst->buf;
    if (src->p != src->buf) {
        dst->p = src->p;
        dst->cap = src->cap;
    } else {
        std::uint32_t cnt = static_cast<std::uint32_t>(src->n + 1) & 0x3f;
        for (std::uint32_t i = 0; i < cnt; ++i) dst->buf[i] = src->buf[i];
    }
    dst->n = src->n;
    src->p = src->buf;
    src->buf[0] = 0;
    src->n = 0;
}

// Local std::string: empty SSO until written, destroyed at scope exit.
struct LocalString {
    RawString s;
    LocalString() { s.p = s.buf; s.n = 0; s.buf[0] = 0; }
    ~LocalString() {
        if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
    }
};

inline std::int32_t CvtF2I32(float v) { return _mm_cvttss_si32(_mm_set_ss(v)); }

// Saturating float -> int of the original (NaN -> 0, >= 2^31 -> INT_MAX).
inline std::uint32_t SatF2I(float v) {
    std::uint32_t r = 0;
    if (!__builtin_isnan(v)) {
        r = 0x7fffffff;
        if (!(v >= 2147483648.0f)) r = static_cast<std::uint32_t>(CvtF2I32(v));
    }
    return r;
}

// maxsd dst, src: dst > src ? dst : src.
inline double MaxSd(double dst, double src) { return dst > src ? dst : src; }

}  // namespace

// 0x14026f320: forwards (capture[1], a2, capture[0], *flag != 0).
std::uint64_t Invoke_26f320(void** cap, void* a2, const std::int32_t* flag) {
    std::int32_t f = *flag;
    void* c0 = cap[0];
    return sub_140198db0(cap[1], a2, c0, f != 0 ? 1u : 0u);
}

// 0x14026f340: forwards five dereferenced arguments.
std::uint64_t Invoke_26f340(void*, const float* a2, const float* a3, const float* a4,
                            const float* a5, const std::uint32_t* a6) {
    return sub_1405c51a0(*a6, *a2, *a3, *a4, *a5);
}

// 0x14026f370: GL state command (0 flush, 1 depth mask, 2 clear, 3 enable,
// 4 depth func, 5 disable).  With the fixed-function emulation flag set,
// enable/disable of emulated caps only update the emulation state.
void GlStateCommand(void*, const std::uint32_t* op, const std::uint32_t* value) {
    std::uint32_t v = *value;
    if (*op > 5) return;
    switch (*op) {
    case 0:
        sub_1405e3160();
        return;
    case 1:
        glDepthMask(static_cast<std::uint8_t>(v));
        return;
    case 2:
        glClear(v);
        return;
    case 4:
        glDepthFunc(v);
        return;
    case 3:
    case 5: {
        const bool enable = (*op == 3);
        const std::uint8_t on = enable ? 1 : 0;
        if (*GB_G(std::uint8_t*, 0x140d098c0) != 0) {
            std::uint64_t flag_off = 0;
            if (v == 0xde1) flag_off = 0x1080;        // GL_TEXTURE_2D
            else if (v == 0x3000) flag_off = 0x1081;  // GL_CLIP_PLANE0
            else if (v == 0xb50) flag_off = 0x1094;   // GL_LIGHTING
            else if (v == 0x4000) flag_off = 0x1095;  // GL_LIGHT0
            else if (v == 0xb57) flag_off = 0x1096;   // GL_COLOR_MATERIAL
            if (flag_off != 0) {
                GB_G(std::uint8_t*, 0x140d04970)[flag_off] = on;
                return;
            }
            if (v != 0xb20) {
                if (v == 0xba1) return;
                if (v < 0xba1) {
                    if (v > 0xb57) {
                        if (v == 0xb60) return;
                    } else if (v > 0xb1f) {
                        const std::uint64_t mask = 0x81000000000001ull;
                        if ((mask >> ((v - 0xb20) & 63)) & 1) return;
                    }
                } else if (v <= 0x3000) {
                    if (v == 0xbc0) return;
                }
            }
        }
        if (enable) glEnable(v);
        else glDisable(v);
        return;
    }
    default:
        return;
    }
}

// 0x14026f5e0: tile at a pixel position (/32) or nullptr for negative input.
std::uint64_t TileAtPixel(void** cap, void*, const float* pos) {
    std::uint64_t* out = static_cast<std::uint64_t*>(cap[0]);
    float x = pos[0];
    if (x < 0.0f) {
        *out = 0;
        return 0;
    }
    float y = pos[1];
    if (y < 0.0f) {
        *out = 0;
        return 0;
    }
    const float scale = GB_G(const float, 0x140c0a930);  // 0.03125f
    float fx = x * scale;
    void* world = cap[1];
    std::uint32_t w = F<std::uint32_t>(world, 0x1960);
    std::uint32_t h = F<std::uint32_t>(world, 0x1964);
    void* tiles = F<void*>(world, 0x1968);
    std::uint32_t ix = SatF2I(fx);
    float fy = y * scale;
    std::uint32_t iy = SatF2I(fy);
    std::uint64_t r = sub_14079bfb0(w, h, tiles, ix, iy);
    *out = r;
    return r;
}

// 0x14026f680: draws a water/fire sheet entry and updates the per-frame
// counters; matching lock-area cache entries are dropped.
void DrawSheetEntry(void*** closure, void** entry) {
    void** cap = *closure;
    void* tex = entry[0];
    if (tex == nullptr) {
        void* e = sub_140af2120(0x10);
        struct FreeGuard {
            void* e;
            ~FreeGuard() { if (e) sub_140af2410(e); }
        } g{e};
        sub_140abd5c0(e, GB_GP(const char, 0x140c06578));  // "original water/fire sheet unavailable"
        g.e = nullptr;
        sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
    }
    std::uint64_t q80 = F<std::uint64_t>(entry, 0x10);
    std::uint64_t q88 = 0;
    alignas(16) std::uint64_t zero16[2] = {0, 0};
    sub_1405e01a0(tex, F<float>(entry, 0x8), F<float>(entry, 0xc), F<std::uint32_t>(entry, 0x18),
                  F<std::uint32_t>(entry, 0x1c), &q80, F<std::uint32_t>(entry, 0x20),
                  F<std::uint32_t>(entry, 0x24), 0.0f, &q88, 0, 0, GB_G(void*, 0x140d09930), zero16);
    std::int32_t kind = F<std::int32_t>(entry, 0x24);
    char* app = static_cast<char*>(cap[0]);
    if (kind == -86) {
        F<std::int32_t>(app, 0x940) += 1;
        return;
    }
    if (kind == -76) {
        F<std::int32_t>(app, 0x944) += 1;
        return;
    }
    F<std::int32_t>(app, 0x948) += 1;
    if (F<std::uint8_t>(entry, 0x26) & 0x80) F<std::int32_t>(app, 0x94c) += 1;
    char* tile = *static_cast<char**>(cap[1]);
    if (tile == nullptr) return;
    RbNode* n = F<RbNode*>(app, 0x1360);
    if (n == nullptr) return;
    std::uint64_t diff = static_cast<std::uint64_t>(tile - F<char*>(cap[2], 0x68));
    std::uint64_t idx64 = static_cast<std::uint64_t>(static_cast<std::int64_t>(diff) >> 3) *
                          0xef7bdef7bdef7bdfull;
    std::uint32_t idx = static_cast<std::uint32_t>(idx64);
    RbNode* header = reinterpret_cast<RbNode*>(app + 0x1358);
    RbNode* y = header;
    while (n != nullptr) {
        if (n->key < idx) {
            n = n->right;
        } else {
            y = n;
            n = n->left;
        }
    }
    if (y == header) return;
    if (idx < y->key) return;
    std::uint32_t bits = F<std::uint32_t>(tile, 0xd0);
    std::uint32_t alpha = 0xff;
    if (F<std::uint8_t>(tile, 0xd8) == 0) {
        float f;
        __builtin_memcpy(&f, &bits, 4);
        alpha = static_cast<std::uint32_t>(
            _mm_cvttss_si64(_mm_set_ss(f * GB_G(const float, 0x140c0a934))));  // 255.0f
    }
    if (bits != F<std::uint32_t>(y, 0x28)) return;
    if (static_cast<std::uint32_t>(F<std::uint8_t>(entry, 0x24)) != alpha) return;
    void* rec = sub_140239960(app + 0x1320, reinterpret_cast<char*>(y) + 0x24);
    char* app2 = static_cast<char*>(cap[0]);
    F<std::int32_t>(rec, 0x8) += 1;
    void* erased = sub_140aec890(y, app2 + 0x1358);
    sub_140af1ff0(erased, 0x30);
    F<std::uint64_t>(app2, 0x1378) -= 1;
}

// 0x14026f8e0: lock-area draw with optional debug label
// ("lockarea:" + to_string(x) + ":" + to_string(y)).
std::uint64_t DrawLockArea(void** closure, void** a2, const float* a3, const float* a4,
                           const std::uint32_t* a5, const std::uint32_t* a6, const float* a7,
                           const float* a8, const std::uint32_t* a9, const std::uint32_t* a10,
                           const float* a11, const float* a12, const float* a13,
                           const std::uint8_t* a14, const std::uint8_t* a15) {
    void* tex = *a2;
    float fx = *a3;
    float fy = *a4;
    std::uint32_t x = *a5;
    std::uint32_t y = *a6;
    float v7 = *a7;
    float v8 = *a8;
    std::uint32_t v9 = *a9;
    std::uint32_t v10 = *a10;
    float v11 = *a11;
    float v12 = *a12;
    float v13 = *a13;
    std::uint8_t v14 = *a14;
    std::uint8_t v15 = *a15;
    void* label = F<void*>(*closure, 0x8b8);
    if (label != nullptr) {
        LocalString ys;   // 0xb0
        LocalString xs;   // 0x110
        LocalString s1;   // 0xf0
        LocalString s2;   // 0xd0
        LocalString s3;   // 0x90
        sub_140001520(&ys.s, y);
        sub_140001520(&xs.s, x);
        RawString* r = sub_140acf670(&xs.s, 0, 0, GB_GP(const char, 0x140c0659e), 9);  // "lockarea:"
        MoveString(&s1.s, r);
        if (s1.s.n == 0x7ffffffffffffffeull)
            sub_140b99a30(GB_GP(const char, 0x140c065a8));  // "basic_string::append"
        r = sub_140ad2390(&s1.s, GB_GP(const char, 0x140c065bd), 1);  // ":"
        MoveString(&s2.s, r);
        // operator+(string&&, string&&)
        std::uint64_t size = s2.s.n + ys.s.n;
        bool insert = false;
        bool check = true;
        if (s2.s.p == s2.s.buf) {
            if (size <= 0xf || ys.s.p == ys.s.buf) {
                check = false;
            } else if (ys.s.cap >= size) {
                insert = true;
            }
        } else if (!(s2.s.cap >= size) && ys.s.p != ys.s.buf && ys.s.cap >= size) {
            insert = true;
        }
        if (insert) {
            r = sub_140acf670(&ys.s, 0, 0, s2.s.p, s2.s.n);
        } else {
            if (check && 0x7ffffffffffffffeull - s2.s.n < ys.s.n)
                sub_140b99a30(GB_GP(const char, 0x140c065a8));  // "basic_string::append"
            r = sub_140ad2390(&s2.s, ys.s.p, ys.s.n);
        }
        MoveString(&s3.s, r);
        sub_14015d8b0(label, &s3.s);
    }
    alignas(8) float pa[2] = {v7, v8};
    alignas(8) float pb[2] = {v12, v13};
    alignas(16) std::uint64_t zero16[2] = {0, 0};
    return sub_1405e01a0(tex, fx, fy, x, y, pa, v9, v10, v11, pb, v14, v15,
                         GB_G(void*, 0x140d09930), zero16);
}

// 0x14026ff70
std::uint64_t Invoke_26ff70(void** cap) { return sub_1401ef2a0(cap[1], cap[0]); }

// 0x14026ff80
std::uint64_t Invoke_26ff80(void* self, void* a2, void** a3) {
    return sub_1401f0fc0(self, a2, a3[0], a3[1]);
}

// 0x14026ff90
std::uint64_t Invoke_26ff90(void* self, void** a2) { return sub_1401f1a50(self, a2[0], a2[1]); }

// 0x14026ffa0: forwards with three empty std::function callbacks.
void Invoke_26ffa0(void*, void* a2, const std::uint32_t* a3, const float* r, const std::uint32_t* a5) {
    RawStdFunction fns[3];
    for (auto& f : fns) {
        f.storage[0] = 0;
        f.storage[1] = 0;
        f.manager = nullptr;
        f.invoker = nullptr;
    }
    struct Guard {
        RawStdFunction* f;
        bool done;
        ~Guard() { if (!done) sub_140001e00(f); }
    } g{fns, false};
    sub_14077abe0(a2, *a3, r[0], r[1], r[2], r[3], r[4], *a5, fns, 0);
    g.done = true;
    for (int i = 2; i >= 0; --i) {
        if (fns[i].manager != nullptr) fns[i].manager(&fns[i], &fns[i], 3);
    }
}

// 0x1402700d0
std::uint64_t Invoke_2700d0(std::uint64_t* cap, void* a2, const std::uint32_t* a3, void* a4,
                            const float* a5, const std::uint32_t* a6) {
    return sub_1407a9c20(a2, *a3, a4, *a5, *a6, *cap);
}

// 0x140270100
std::uint64_t Invoke_270100(void* self, const std::uint32_t* a2) { return sub_1401f2450(self, *a2); }

// 0x140270110
std::uint64_t Invoke_270110(void* self, void* a2, void** a3) {
    return sub_1401f3a80(self, a2, a3[0], a3[1]);
}

// 0x140270120
std::uint64_t Invoke_270120(void*** closure, void* a2, const float* a3) {
    void** cap = *closure;
    float f = *a3;
    char* obj = static_cast<char*>(cap[0]);
    sub_1401c5b70(obj, cap[1], cap[2]);
    return sub_1407e1e40(a2, f, F<char*>(obj, 0x1940) + 0xad0);
}

// 0x140270170: map<int, ...>[*key] gets the two values of capture[0]
// (zero when absent), then refresh.
void Invoke_270170(void*** closure) {
    void** cap = *closure;
    // The original builds a default value object on the stack (two empty
    // std::string members); only its zero ints at +0xd8/+0xdc are read.
    LocalString str_70;
    LocalString str_48;
    char* src = static_cast<char*>(cap[0]);
    char* world = static_cast<char*>(cap[1]);
    const std::int32_t* key = static_cast<const std::int32_t*>(cap[2]);
    RbNode* header = reinterpret_cast<RbNode*>(world + 0x1be8);
    RbNode* n = F<RbNode*>(world, 0x1bf0);
    RbNode* pos = header;
    bool found = false;
    if (n != nullptr) {
        std::int32_t k = *key;
        while (n != nullptr) {
            if (k > static_cast<std::int32_t>(n->key)) {
                n = n->right;
            } else {
                pos = n;
                n = n->left;
            }
        }
        if (pos != header && !(k < static_cast<std::int32_t>(pos->key))) found = true;
    }
    if (!found) {
        const std::int32_t* key_tuple = key;
        pos = static_cast<RbNode*>(sub_140241830(world + 0x1be0, pos, &key_tuple));
        world = static_cast<char*>(cap[1]);
    }
    std::uint32_t a = 0;
    float b = 0.0f;
    if (src != nullptr) {
        a = F<std::uint32_t>(src, 0xe4);
        b = F<float>(src, 0xe8);
    }
    void* c3 = cap[3];
    void* c4 = cap[4];
    F<std::uint32_t>(pos, 0x24) = a;
    F<float>(pos, 0x28) = b;
    sub_1401b7700(world, c3, c4);
}

// 0x1402703f0
std::uint64_t Invoke_2703f0(void** cap) { return sub_1401fc510(cap[0]); }

// 0x140270400 / 0x1402709e0 / 0x140270cd0 / 0x140270fb0:
// _Rb_tree<uint32,...>::_M_get_insert_hint_unique_pos (key by value).
RbPosPair* RbHintUniquePos_270400(RbPosPair* out, RbTree* t, RbNode* hint, std::uint32_t k) {
    return GetInsertHintUniquePos(out, t, hint, k);
}
RbPosPair* RbHintUniquePos_2709e0(RbPosPair* out, RbTree* t, RbNode* hint, std::uint32_t k) {
    return GetInsertHintUniquePos(out, t, hint, k);
}
RbPosPair* RbHintUniquePos_270cd0(RbPosPair* out, RbTree* t, RbNode* hint, std::uint32_t k) {
    return GetInsertHintUniquePos(out, t, hint, k);
}
RbPosPair* RbHintUniquePos_270fb0(RbPosPair* out, RbTree* t, RbNode* hint, std::uint32_t k) {
    return GetInsertHintUniquePos(out, t, hint, k);
}

// 0x1402706f0: vector<16-byte>::_M_realloc_append.
struct Elem16 {
    std::uint64_t a, b;
};
void VecRealloc16(Elem16** v, const Elem16* x) {
    Elem16* finish = v[1];
    Elem16* start = v[0];
    std::uint64_t bytes = reinterpret_cast<char*>(finish) - reinterpret_cast<char*>(start);
    std::int64_t n = static_cast<std::int64_t>(bytes) >> 4;
    if (n == 0x7ffffffffffffffll) sub_140b99a30(GB_GP(const char, 0x140c065bf));  // "vector::_M_realloc_append"
    std::uint64_t len = static_cast<std::uint64_t>(n) + (n != 0 ? static_cast<std::uint64_t>(n) : 1u);
    if (len > 0x7ffffffffffffffull) len = 0x7ffffffffffffffull;
    std::uint64_t cap_bytes = len << 4;
    char* mem = static_cast<char*>(sub_140af2030(cap_bytes));
    *reinterpret_cast<Elem16*>(mem + bytes) = *x;
    char* d = mem;
    if (start != finish) {
        char* end = mem + bytes;
        const Elem16* s = start;
        do {
            *reinterpret_cast<Elem16*>(d) = *s;
            d += 16;
            ++s;
        } while (d != end);
    }
    char* new_finish = d + 16;
    if (start != nullptr)
        sub_140af1ff0(start, reinterpret_cast<char*>(v[2]) - reinterpret_cast<char*>(start));
    v[0] = reinterpret_cast<Elem16*>(mem);
    v[1] = reinterpret_cast<Elem16*>(new_finish);
    v[2] = reinterpret_cast<Elem16*>(mem + cap_bytes);
}

// 0x1402707e0: query the tiles in a (possibly expanded) rect and collect
// {index, packed tile id} pairs.
std::uint64_t CollectTilesInRect(void*** closure, const __m128* rect, Elem16** out) {
    void** cap = *closure;
    __m128 r = _mm_loadu_ps(reinterpret_cast<const float*>(rect));
    void** vec = static_cast<void**>(cap[0]);
    if (vec[0] != vec[1]) vec[1] = vec[0];
    alignas(16) __m128 q = r;
    if (*static_cast<std::uint8_t*>(cap[1]) != 0) {
        char* obj = static_cast<char*>(cap[2]);
        const double k1000 = GB_G(const double, 0x140c0a8e0);
        const double k32 = GB_G(const double, 0x140c0a900);
        double m = __builtin_fabs(F<double>(obj, 0xd0));
        char* hdr = obj + 0x80;
        char* it = F<char*>(hdr, 0x10);
        m = MaxSd(m, __builtin_fabs(F<double>(hdr, 0x48)));
        m = m * GB_G(const double, 0x140c0a950);  // 3.0
        m = m * F<double>(hdr, 0x58);
        m = m / k1000;
        m = m + k32;
        while (it != hdr) {
            double t0 = MaxSd(__builtin_fabs(F<double>(it, 0x58)), __builtin_fabs(F<double>(it, 0x50)));
            t0 = t0 * F<double>(it, 0x70);
            double t1 = MaxSd(__builtin_fabs(F<double>(it, 0x48)), __builtin_fabs(F<double>(it, 0x40)));
            t0 = t0 / k1000;
            t1 = t1 + k32;
            t0 = t0 + t1;
            m = MaxSd(t0, m);
            it = static_cast<char*>(sub_140aec260(it));
        }
        float f = static_cast<float>(m);
        __m128 fv = _mm_set1_ps(f);
        __m128 lo = _mm_sub_ps(r, fv);
        __m128 hi = _mm_add_ps(fv, r);
        q = _mm_shuffle_ps(lo, hi, 0xe4);
    }
    sub_14082b240(*static_cast<void**>(cap[3]), &q, vec);
    void** v = static_cast<void**>(cap[0]);
    std::uint64_t result = reinterpret_cast<std::uint64_t>(v);
    char** begin = static_cast<char**>(v[0]);
    char** end = static_cast<char**>(v[1]);
    if (end != begin) {
        std::uint64_t i = 0;
        do {
            Elem16 e;
            char* p = begin[i];
            std::uint32_t hi32 = 0;
            std::uint32_t id = (static_cast<std::uint32_t>(F<std::uint8_t>(p, 0xc)) << 16) |
                               (static_cast<std::uint32_t>(F<std::uint8_t>(p, 0xd)) << 24) |
                               F<std::uint16_t>(p, 0);
            Elem16* fin = out[1];
            e.a = i;
            e.b = static_cast<std::uint64_t>(id) | (static_cast<std::uint64_t>(hi32) << 32);
            if (fin == out[2]) {
                sub_1402706f0(out, &e);
                void** v2 = static_cast<void**>(cap[0]);
                begin = static_cast<char**>(v2[0]);
                end = static_cast<char**>(v2[1]);
            } else {
                *fin = e;
                out[1] = fin + 1;
            }
            ++i;
            result = static_cast<std::uint64_t>(static_cast<std::int64_t>(
                         reinterpret_cast<char*>(end) - reinterpret_cast<char*>(begin)) >> 3);
        } while (i < result);
    }
    return result;
}

// 0x140271290: vector<8-byte>::_M_realloc_append.
void VecRealloc8(std::uint64_t** v, const std::uint64_t* x) {
    std::uint64_t* start = v[0];
    std::uint64_t bytes = reinterpret_cast<char*>(v[1]) - reinterpret_cast<char*>(start);
    std::int64_t n = static_cast<std::int64_t>(bytes) >> 3;
    if (n == 0xfffffffffffffffll) sub_140b99a30(GB_GP(const char, 0x140c065bf));  // "vector::_M_realloc_append"
    std::uint64_t len = static_cast<std::uint64_t>(n) + (n != 0 ? static_cast<std::uint64_t>(n) : 1u);
    if (len > 0xfffffffffffffffull) len = 0xfffffffffffffffull;
    std::uint64_t cap_bytes = len * 8;
    char* mem = static_cast<char*>(sub_140af2030(cap_bytes));
    *reinterpret_cast<std::uint64_t*>(mem + bytes) = *x;
    if (bytes != 0) memcpy(mem, start, bytes);
    char* new_finish = mem + bytes + 8;
    if (start != nullptr)
        sub_140af1ff0(start, reinterpret_cast<char*>(v[2]) - reinterpret_cast<char*>(start));
    v[0] = reinterpret_cast<std::uint64_t*>(mem);
    v[1] = reinterpret_cast<std::uint64_t*>(new_finish);
    v[2] = reinterpret_cast<std::uint64_t*>(mem + cap_bytes);
}

// 0x140271360: unordered_map<uint64, 24-byte>::_M_emplace_uniq(key, value).
HashInsertResult* HashEmplaceUniq(HashInsertResult* out, Hashtable* ht, const std::uint64_t* pkey,
                                  const std::uint64_t* value) {
    std::uint64_t n_elt = ht->element_count;
    std::uint64_t key = *pkey;
    std::uint64_t bkt;
    if (n_elt != 0) {
        std::uint64_t n = ht->bucket_count;
        bkt = key % n;
        HashNode* prev = reinterpret_cast<HashNode*>(ht->buckets[bkt]);
        if (prev != nullptr) {
            HashNode* p = prev->next;
            std::uint64_t pk = p->key;
            bool hit = true;
            while (key != pk) {
                HashNode* nx = p->next;
                if (nx == nullptr) { hit = false; break; }
                pk = nx->key;
                prev = p;
                if (pk % n != bkt) { hit = false; break; }
                p = nx;
            }
            if (hit) {
                out->node = prev->next;
                out->inserted = 0;
                return out;
            }
        }
    } else {
        HashNode* p = ht->before_begin;
        if (p != nullptr) {
            HashNode** link = &ht->before_begin;
            for (;;) {
                if (key == p->key) {
                    out->node = *link;
                    out->inserted = 0;
                    return out;
                }
                HashNode* nx = p->next;
                link = &p->next;
                if (nx == nullptr) break;
                p = nx;
            }
        }
        bkt = key % ht->bucket_count;
    }
    HashNode* node = static_cast<HashNode*>(sub_140af2030(0x28));
    node->next = nullptr;
    node->key = key;
    node->value[0] = value[0];
    node->value[1] = value[1];
    node->value[2] = value[2];
    struct NodeGuard {
        Hashtable* ht;
        HashNode* node;
        std::uint64_t saved;
        bool active;
        ~NodeGuard() {
            if (active) {
                ht->next_resize = saved;
                sub_140af1ff0(node, 0x28);
            }
        }
    } guard{ht, node, ht->next_resize, true};
    struct {
        std::uint8_t first;
        std::uint8_t pad[7];
        std::uint64_t second;
    } need;
    sub_140a71b40(&need, &ht->max_load_factor, ht->bucket_count, n_elt, 1);
    HashNode** buckets;
    if (need.first != 0) {
        std::uint64_t n = need.second;
        HashNode** single = &ht->single_bucket;
        if (n == 1) {
            ht->single_bucket = nullptr;
            buckets = single;
        } else {
            if (n >> 60) {
                if (n >> 61) sub_140b99880();
                sub_140b99840();
            }
            buckets = static_cast<HashNode**>(sub_140af2030(n * 8));
            memset(buckets, 0, n * 8);
        }
        HashNode* p = ht->before_begin;
        ht->before_begin = nullptr;
        std::uint64_t bbegin_bkt = 0;
        while (p != nullptr) {
            HashNode* nx = p->next;
            std::uint64_t nb = p->key % n;
            HashNode** slot = &buckets[nb];
            if (*slot != nullptr) {
                p->next = (*slot)->next;
                (*slot)->next = p;
            } else {
                p->next = ht->before_begin;
                ht->before_begin = p;
                *slot = reinterpret_cast<HashNode*>(&ht->before_begin);
                if (p->next != nullptr) buckets[bbegin_bkt] = p;
                bbegin_bkt = nb;
            }
            p = nx;
        }
        if (reinterpret_cast<HashNode**>(ht->buckets) != single)
            sub_140af1ff0(ht->buckets, ht->bucket_count * 8);
        ht->bucket_count = n;
        bkt = key % n;
        ht->buckets = buckets;
    } else {
        buckets = ht->buckets;
    }
    guard.active = false;
    HashNode** slot = &buckets[bkt];
    if (*slot != nullptr) {
        node->next = (*slot)->next;
        (*slot)->next = node;
    } else {
        HashNode* old = ht->before_begin;
        ht->before_begin = node;
        node->next = old;
        if (old != nullptr) buckets[old->key % ht->bucket_count] = node;
        *slot = reinterpret_cast<HashNode*>(&ht->before_begin);
    }
    ht->element_count += 1;
    out->node = node;
    out->inserted = 1;
    return out;
}

// 0x140271690: lock-area cache lookup by tile index (Tile+0x4e), inserting
// the tile's packed description when missing.
void* LockAreaByIndex(void*** closure, const std::uint16_t* pidx) {
    void** cap = *closure;
    std::uint64_t key = *pidx;
    char* world = static_cast<char*>(cap[0]);
    Hashtable* ht = static_cast<Hashtable*>(cap[1]);
    std::uint64_t key_slot = key;
    char* tiles = F<char*>(world, 0x68);
    std::uint64_t count = static_cast<std::uint64_t>(
                              static_cast<std::int64_t>(F<char*>(world, 0x70) - tiles) >> 3) *
                          0xef7bdef7bdef7bdfull;
    if (key >= count) {
        void* e = sub_140af2120(0x10);
        struct FreeGuard {
            void* e;
            ~FreeGuard() { if (e) sub_140af2410(e); }
        } g{e};
        sub_140aa5ba0(e, GB_GP(const char, 0x140c065e0));
        g.e = nullptr;
        sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    HashNode** link = HashFindPrev(ht, key);
    if (link != nullptr) {
        HashNode* p = *link;
        if (p != nullptr) return reinterpret_cast<char*>(p) + 0x10;
    }
    return LockAreaInsert(ht, &key_slot, reinterpret_cast<std::uint8_t*>(tiles + key * 0xf8), key);
}

// 0x140271840: lock-area cache lookup by tile position.
void* LockAreaByPos(void*** closure, const std::uint32_t* px, const std::uint32_t* py) {
    void** cap = *closure;
    std::uint32_t x = *px;
    const char* grid = static_cast<const char*>(cap[0]);
    std::uint32_t w = F<std::uint32_t>(grid, 0x0);
    std::uint32_t h = F<std::uint32_t>(grid, 0x4);
    void* tl = F<void*>(grid, 0x8);
    std::uint64_t tile = sub_14079bfb0(w, h, tl, x, *py);
    if (tile == 0) return nullptr;
    std::uint64_t off = tile - F<std::uint64_t>(cap[2], 0x68);
    void** pair = static_cast<void**>(cap[1]);
    Hashtable* ht = static_cast<Hashtable*>(pair[1]);
    std::uint64_t key = static_cast<std::uint64_t>(static_cast<std::int64_t>(off) >> 3) *
                        0xef7bdef7bdef7bdfull;
    char* tiles = F<char*>(pair[0], 0x68);
    std::uint64_t key_slot = key;
    if (off >= static_cast<std::uint64_t>(F<char*>(pair[0], 0x70) - tiles)) return nullptr;
    HashNode** link = HashFindPrev(ht, key);
    if (link != nullptr) {
        HashNode* p = *link;
        if (p != nullptr) return reinterpret_cast<char*>(p) + 0x10;
    }
    return LockAreaInsert(ht, &key_slot, reinterpret_cast<std::uint8_t*>(tiles + off), key);
}

}  // namespace gt::world

GB_HOOK(0x14026f320, gt::world::Invoke_26f320)
GB_HOOK(0x14026f340, gt::world::Invoke_26f340)
GB_HOOK(0x14026f370, gt::world::GlStateCommand)
GB_HOOK(0x14026f5e0, gt::world::TileAtPixel)
GB_HOOK(0x14026f680, gt::world::DrawSheetEntry)
GB_HOOK(0x14026f8e0, gt::world::DrawLockArea)
GB_HOOK(0x14026ff70, gt::world::Invoke_26ff70)
GB_HOOK(0x14026ff80, gt::world::Invoke_26ff80)
GB_HOOK(0x14026ff90, gt::world::Invoke_26ff90)
GB_HOOK(0x14026ffa0, gt::world::Invoke_26ffa0)
GB_HOOK(0x1402700d0, gt::world::Invoke_2700d0)
GB_HOOK(0x140270100, gt::world::Invoke_270100)
GB_HOOK(0x140270110, gt::world::Invoke_270110)
GB_HOOK(0x140270120, gt::world::Invoke_270120)
GB_HOOK(0x140270170, gt::world::Invoke_270170)
GB_HOOK(0x1402703f0, gt::world::Invoke_2703f0)
GB_HOOK(0x140270400, gt::world::RbHintUniquePos_270400)
GB_HOOK(0x1402706f0, gt::world::VecRealloc16)
GB_HOOK(0x1402707e0, gt::world::CollectTilesInRect)
GB_HOOK(0x1402709e0, gt::world::RbHintUniquePos_2709e0)
GB_HOOK(0x140270cd0, gt::world::RbHintUniquePos_270cd0)
GB_HOOK(0x140270fb0, gt::world::RbHintUniquePos_270fb0)
GB_HOOK(0x140271290, gt::world::VecRealloc8)
GB_HOOK(0x140271360, gt::world::HashEmplaceUniq)
GB_HOOK(0x140271690, gt::world::LockAreaByIndex)
GB_HOOK(0x140271840, gt::world::LockAreaByPos)
