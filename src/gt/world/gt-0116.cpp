// Batch gt-0116 (index 115): 0x1401dd540..0x1401e6910, world / tiles / rendering.
//
// Converted (checked against the assembly, Hex-Rays argument orders were
// wrong in several places):
//   0x1401e0c10  lazily creates the 0xbb0-byte renderer object at self+0x9a8
//                (ctor 0x1403f7ba0 gets a table of 8 std::function<..> bound to
//                self), then either tail-calls 0x1401dd540 (matching tile id)
//                or 0x140404e60 with a bool looked up in map<uint,..> key 0x78.
//   0x1401e0f50  deletes the object at self+0x9a8 and zeroes +0x9a8/+0x9b0.
//   0x1401e2770  zoom restore ("rememberZoom"/"zoomSave" VariantDB entries).
//   0x1401e3ec0 / 0x1401e3f70 / 0x1401e6540 / 0x1401e6740 / 0x1401e67d0
//                destructors of arrays of std::function (manager op 3).
//   0x1401e3fb0 / 0x1401e3ff0  atexit cleanup of two global std::map trees.
//   0x1401e4030 / 0x1401e6680  counting lambdas (tile index statistics).
//   0x1401e5cb0  builds vector<value_type*> of a std::map<int,..> in the order
//                of an int vector first, then the rest (inlined
//                std::unordered_set<int> reproduced exactly).
//   0x1401e6320  draws the visible entries of that vector.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
void* memset(void* dst, int c, std::size_t n);            // CRT import thunk 0x1409e1248
[[noreturn]] void sub_140b99a30(const char* what);        // std::__throw_length_error
[[noreturn]] void sub_140b99880();                        // std::__throw_bad_array_new_length
[[noreturn]] void sub_140b99840();                        // std::__throw_bad_alloc
void* sub_140aec260(void* node);                          // std::_Rb_tree_increment
void sub_140acf650(void* str);                            // std::string::_M_dispose
void sub_140271290(void* vec, void* const* value);        // vector<void*>::_M_realloc_append
void sub_14009d720(void* node);                           // _Rb_tree::_M_erase
void sub_14024a170(void* node);                           // _Rb_tree::_M_erase

// 0x1401e0c10
void sub_1403f7ba0(void* obj, void* fn_table);
void sub_1403fc680(void* obj);
void sub_1401d9050(void* fn_table);
std::int64_t sub_1401dd540(void* self, void* a2, void* a3, std::uint32_t a4);
std::int64_t sub_140404e60(void* obj, void* a2, void* a3, std::uint32_t a4, bool flag);
void sub_14024bb00();
void sub_14024bbc0();
void sub_14024bc10();
void sub_14024bc60();
void sub_14024bcb0();
void sub_14024bd00();
void sub_14024e1e0();
void sub_14024e1f0();

// 0x1401e2770
std::int32_t sub_1405c3b10();
float sub_14078c940(std::int32_t a, std::int32_t b, std::int32_t c);
void sub_140075c40(void* str, const char* s, void* alloc);   // std::string(const char*)
void* sub_1405cf700(void* db, void* key, void* def);          // VariantDB::GetVarWithDefault
void sub_140088ca0(void* sig_impl, void* var);
void sub_140622750(void* var);                                // Variant::~Variant
void* sub_1405fac10(float* out, void* ent);
void sub_1405face0(void* ent, const float* v);
void sub_1405f3c80(void* ent, const float* a, const float* b, std::int32_t ms, std::int32_t c,
                   std::int32_t d);

// 0x1401e4030 / 0x1401e6680
std::uint8_t sub_14073eb40(void* obj, std::int32_t id);
std::int32_t sub_14073eba0(void* obj, std::int32_t id);

// 0x1401e6320
std::uint64_t sub_140415020(void* a, void* b, void* c, std::int32_t d, std::int32_t e);
void sub_1402379d0(void* a, void* b, void* c);
void sub_1401e5cb0(void* out_vec, void* obj);
void* sub_140008d50();
void sub_1401e2b50(void* ctx, void* obj8, void* a, void* b);
void sub_1401c0dc0(void* ctx, void* a, void* obj8, void* b, std::int32_t flag);
}

namespace gt::world {
namespace {

using Manager = bool (*)(void* dst, const void* src, int op);

// libstdc++ std::function as the original sees it (32 bytes).
struct FnRaw {
    void* storage[2];
    void* mgr;
    void* inv;
};
static_assert(sizeof(FnRaw) == 0x20);

inline void DestroyFn(void* base, std::size_t off) {
    char* f = static_cast<char*>(base) + off;
    Manager m = GB_FIELD(Manager, f, 0x10);
    if (m != nullptr) m(f, f, 3);
}

struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20);

// Proton Variant (0x48 bytes): type, pVoid, 16-byte value union at +0x10,
// std::string at +0x20, onChanged signal pointer at +0x40.
struct VariantRaw {
    std::int32_t type;
    std::uint8_t unknown_4[4];
    void* pvoid;
    std::uint8_t value[16];
    RawString str;
    void* sig;
};
static_assert(offsetof(VariantRaw, value) == 0x10);
static_assert(offsetof(VariantRaw, str) == 0x20);
static_assert(offsetof(VariantRaw, sig) == 0x40);
static_assert(sizeof(VariantRaw) == 0x48);

struct StrGuard {
    RawString* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct VariantGuard {
    VariantRaw* v;
    bool armed = true;
    ~VariantGuard() {
        if (armed) sub_140622750(v);
    }
};

struct PtrVec {
    void** b;
    void** e;
    void** c;
};

// std::__detail::_Hash_node<int,false>
struct HNode {
    HNode* next;
    std::int32_t key;
    std::uint32_t pad;
};

// std::unordered_set<int> (_Hashtable) on the stack of 0x1401e5cb0.
struct ISet {
    HNode** buckets;
    std::uint64_t bucket_count;
    HNode* before_begin;
    std::uint64_t element_count;
    float max_load;
    std::uint32_t pad;
    std::uint64_t next_resize;
    HNode* single_bucket;
};
static_assert(offsetof(ISet, max_load) == 0x20);
static_assert(sizeof(ISet) == 0x38);

struct RehashResult {
    bool doit;
    std::uint8_t pad[7];
    std::uint64_t n;
};

}  // namespace

extern "C" void sub_140a71b40(RehashResult* out, void* policy, std::uint64_t n_bkt,
                              std::uint64_t n_elt, std::uint64_t n_ins);  // _M_need_rehash

// ---------------------------------------------------------------------------
// 0x1401e0c10
std::int64_t sub_1401e0c10(char* self, char* a2, void* a3, std::uint32_t a4) {
    void* obj = GB_FIELD(void*, self, 0x9a8);
    if (obj == nullptr) {
        void* fresh = sub_140af2030(0xbb0);
        FnRaw tbl[8];
        static constexpr std::uint64_t kMgr = 0x140bede60;  // rdata table of managers
        void* const inv[8] = {
            reinterpret_cast<void*>(&sub_14024bb00), reinterpret_cast<void*>(&sub_14024bbc0),
            reinterpret_cast<void*>(&sub_14024bc10), reinterpret_cast<void*>(&sub_14024bc60),
            reinterpret_cast<void*>(&sub_14024bcb0), reinterpret_cast<void*>(&sub_14024bd00),
            reinterpret_cast<void*>(&sub_14024e1e0), reinterpret_cast<void*>(&sub_14024e1f0),
        };
        for (int i = 0; i < 8; ++i) {
            tbl[i].storage[0] = self;
            tbl[i].storage[1] = nullptr;
            tbl[i].mgr = GB_GP(void*, kMgr)[i];
            tbl[i].inv = inv[i];
        }
        struct ObjGuard {
            void* p;
            bool armed = true;
            ~ObjGuard() {
                if (armed) sub_140af1ff0(p, 0xbb0);
            }
        } og{fresh};
        struct TblGuard {
            FnRaw* t;
            ~TblGuard() { sub_1401d9050(t); }
        } tg{tbl};
        sub_1403f7ba0(fresh, tbl);
        og.armed = false;
        void* old = GB_FIELD(void*, self, 0x9a8);
        GB_FIELD(void*, self, 0x9a8) = fresh;
        if (old != nullptr) {
            sub_1403fc680(old);
            sub_140af1ff0(old, 0xbb0);
        }
    }
    obj = GB_FIELD(void*, self, 0x9a8);

    if (GB_FIELD(std::uint8_t, a2, 0x18c) != 0) {
        std::uint32_t id = GB_FIELD(std::uint16_t, a2, 0x10c);
        if (static_cast<std::uint16_t>(id) == 0) id = GB_FIELD(std::uint16_t, a2, 0x108);
        if (id == a4) return sub_1401dd540(self, a2, a3, a4);
    }

    bool flag = false;
    char* m = GB_FIELD(char*, self, 0x9b0);
    if (m != nullptr) {
        char* header = m + 0x1380;
        char* x = GB_FIELD(char*, m, 0x1388);
        char* y = header;
        if (x != nullptr) {
            do {
                if (GB_FIELD(std::uint32_t, x, 0x20) > 0x77u) {
                    y = x;
                    x = GB_FIELD(char*, x, 0x10);
                } else {
                    x = GB_FIELD(char*, x, 0x18);
                }
            } while (x != nullptr);
            if (header != y && !(GB_FIELD(std::uint32_t, y, 0x20) > 0x78u))
                flag = GB_FIELD(std::uint8_t, y, 0x24) != 0;
        }
    }
    return sub_140404e60(obj, a2, a3, a4, flag);
}

// ---------------------------------------------------------------------------
// 0x1401e0f50
void sub_1401e0f50(char* self) {
    void* obj = GB_FIELD(void*, self, 0x9a8);
    GB_FIELD(void*, self, 0x9a8) = nullptr;
    GB_FIELD(void*, self, 0x9b0) = nullptr;
    if (obj != nullptr) {
        sub_1403fc680(obj);
        sub_140af1ff0(obj, 0xbb0);
    }
}

// ---------------------------------------------------------------------------
// 0x1401e2770: (self, float scale, int ms)
void sub_1401e2770(char* self, float scale, std::int32_t ms) {
    if (!(GB_G(float, 0x140bedd10) >= __builtin_fabsf(scale))) return;  // FLT_MAX

    std::int32_t v6 = sub_1405c3b10();
    std::int32_t pb = *GB_G(std::int32_t*, 0x140d099b0);
    std::int32_t pa = *GB_G(std::int32_t*, 0x140d099a0);
    float v8 = sub_14078c940(pa, pb, v6);

    bool remember = false;
    float saved = 0.0f;
    char alloc_dummy;
    void* db = GB_FIELD(void*, self, 0x1a10);
    if (db != nullptr) {
        VariantRaw var;
        RawString key;
        var.str.buf[0] = 0;
        var.str.ptr = var.str.buf;
        var.str.len = 0;
        var.sig = nullptr;
        var.type = 5;
        GB_FIELD(std::int32_t, &var, 0x10) = 0;
        {
            VariantGuard vg{&var};
            sub_140075c40(&key, GB_GP(const char, 0x140bed5ff), &alloc_dummy);  // "rememberZoom"
            StrGuard sg{&key};
            VariantRaw* v = static_cast<VariantRaw*>(sub_1405cf700(db, &key, &var));
            if (v->type == 0) {
                void* sig = v->sig;
                v->type = 5;
                GB_FIELD(std::int32_t, v, 0x10) = 0;
                if (sig != nullptr) {
                    sub_140088ca0(GB_FIELD(void*, sig, 8), v);
                    remember = GB_FIELD(std::int32_t, v, 0x10) != 0;
                } else {
                    remember = false;
                }
            } else {
                remember = GB_FIELD(std::int32_t, v, 0x10) != 0;
            }
            sg.armed = false;
            vg.armed = false;
        }
        if (key.ptr != key.buf) sub_140af1ff0(key.ptr, key.cap + 1);
        sub_140622750(&var);

        db = GB_FIELD(void*, self, 0x1a10);
        if (db != nullptr) {
            var.str.buf[0] = 0;
            var.str.ptr = var.str.buf;
            var.str.len = 0;
            var.sig = nullptr;
            var.type = 1;
            GB_FIELD(std::int32_t, &var, 0x10) = 0;
            {
                VariantGuard vg{&var};
                sub_140075c40(&key, GB_GP(const char, 0x140bed60c), &alloc_dummy);  // "zoomSave"
                StrGuard sg{&key};
                VariantRaw* v = static_cast<VariantRaw*>(sub_1405cf700(db, &key, &var));
                if (v->type != 0) {
                    saved = GB_FIELD(float, v, 0x10);
                } else {
                    void* sig = v->sig;
                    v->type = 1;
                    GB_FIELD(std::int32_t, v, 0x10) = 0;
                    if (sig != nullptr) {
                        sub_140088ca0(GB_FIELD(void*, sig, 8), v);
                        saved = GB_FIELD(float, v, 0x10);
                    } else {
                        saved = 0.0f;
                    }
                }
                sg.armed = false;
                vg.armed = false;
            }
            if (key.ptr != key.buf) sub_140af1ff0(key.ptr, key.cap + 1);
            sub_140622750(&var);
        } else {
            saved = 0.0f;
        }
    }

    float tmp[2];
    sub_1405fac10(tmp, GB_FIELD(void*, self, 0x1a08));
    float half = GB_G(float, 0x140bedd20) * v8;  // 0.5f * v8
    float cur_x = tmp[0];
    float s;
    if (scale == GB_G(float, 0x140bee000)) {  // 10000.0f
        bool nonzero = !(saved == 0.0f);
        if (nonzero && remember) {
            s = (half > saved) ? half : saved;  // maxss
        } else {
            s = v8;
        }
    } else {
        s = scale;
    }
    if (half > cur_x) {
        float hv[2] = {half, half};
        sub_1405face0(GB_FIELD(void*, self, 0x1a08), hv);
    }
    float from[2] = {-1.0f, -1.0f};
    float to[2] = {s, s};
    sub_1405f3c80(GB_FIELD(void*, self, 0x1a08), from, to, ms, 1, 1);
    sub_1405fac10(from, GB_FIELD(void*, self, 0x1a08));
    GB_FIELD(float, self, 0x1a80) = from[0];
}

// ---------------------------------------------------------------------------
// std::function array destructors (reverse order, manager op 3).
void sub_1401e3ec0(char* self) {
    DestroyFn(self, 0xd8);
    DestroyFn(self, 0xb8);
    DestroyFn(self, 0x78);
    DestroyFn(self, 0x58);
    DestroyFn(self, 0x38);
    DestroyFn(self, 0x18);
}

void sub_1401e3f70(char* self) {
    DestroyFn(self, 0x20);
    DestroyFn(self, 0x00);
}

void sub_1401e6540(char* self) {
    for (int off = 0x140; off >= 0; off -= 0x20) DestroyFn(self, static_cast<std::size_t>(off));
}

void sub_1401e6740(char* self) {
    for (int off = 0x80; off >= 0; off -= 0x20) DestroyFn(self, static_cast<std::size_t>(off));
}

void sub_1401e67d0(char* self) {
    for (int off = 0x140; off >= 0; off -= 0x20) DestroyFn(self, static_cast<std::size_t>(off));
}

// ---------------------------------------------------------------------------
// atexit: destroy the global std::map trees (root pointers in .bss).
void sub_1401e3fb0() {
    char* n = GB_G(char*, 0x140dee0f0);
    while (n != nullptr) {
        sub_14009d720(GB_FIELD(void*, n, 0x18));
        char* next = GB_FIELD(char*, n, 0x10);
        sub_140af1ff0(n, 0x28);
        n = next;
    }
}

void sub_1401e3ff0() {
    char* n = GB_G(char*, 0x140dee0b0);
    while (n != nullptr) {
        sub_14024a170(GB_FIELD(void*, n, 0x18));
        char* next = GB_FIELD(char*, n, 0x10);
        sub_140af1ff0(n, 0x30);
        n = next;
    }
}

// ---------------------------------------------------------------------------
// 0x1401e4030: closure { obj, int** (int at +0x74), int*, info* }, counters[8].
std::uint32_t sub_1401e4030(void** cl, std::int32_t* cnt) {
    cnt[0] += 1;
    void* obj = cl[0];
    std::int32_t base = GB_FIELD(std::uint8_t, obj, 0x24);
    std::uint8_t mul = sub_14073eb40(obj, 0x25);
    char* p = *static_cast<char**>(cl[1]);
    std::int32_t* tgt = static_cast<std::int32_t*>(cl[2]);
    std::int32_t idx = static_cast<std::int32_t>(mul) * GB_FIELD(std::int32_t, p, 0x74) + base;
    std::int32_t want = *tgt;
    if (idx == want) {
        cnt[1] += 1;
    } else {
        std::int32_t t = sub_14073eba0(cl[0], 0x1c);
        if (want == idx + (t == 0x14 ? 1 : 0) + 1) {
            char** pp = static_cast<char**>(cl[1]);
            cnt[2] += 1;
            tgt = static_cast<std::int32_t*>(cl[2]);
            p = *pp;
        } else {
            char** pp = static_cast<char**>(cl[1]);
            cnt[3] += 1;
            tgt = static_cast<std::int32_t*>(cl[2]);
            p = *pp;
        }
    }
    cnt[4] = *tgt;
    cnt[5] = GB_FIELD(std::int32_t, p, 0x74);
    char* info = static_cast<char*>(cl[3]);
    std::int32_t v = GB_FIELD(std::int32_t, info, 0xe8);
    std::uint32_t r = GB_FIELD(std::uint8_t, info, 0xe4);
    cnt[6] = v;
    cnt[7] = static_cast<std::int32_t>(r);
    return r;
}

// 0x1401e6680: closure { obj, int*, int*, info* }, counters[8].
std::uint32_t sub_1401e6680(void** cl, std::int32_t* cnt) {
    cnt[0] += 1;
    void* obj = cl[0];
    std::int32_t base = GB_FIELD(std::uint8_t, obj, 0x24);
    std::uint8_t mul = sub_14073eb40(obj, 0x25);
    std::int32_t* w = static_cast<std::int32_t*>(cl[1]);
    std::int32_t idx = static_cast<std::int32_t>(mul) * *w + base;
    std::int32_t want = *static_cast<std::int32_t*>(cl[2]);
    if (idx == want) {
        cnt[1] += 1;
    } else {
        std::int32_t t = sub_14073eba0(cl[0], 0x1c);
        if ((t == 0x14 ? 1 : 0) + idx + 1 == want)
            cnt[2] += 1;
        else
            cnt[3] += 1;
        w = static_cast<std::int32_t*>(cl[1]);
    }
    cnt[4] = want;
    cnt[5] = *w;
    char* info = static_cast<char*>(cl[3]);
    std::int32_t v = GB_FIELD(std::int32_t, info, 0xe8);
    std::uint32_t r = GB_FIELD(std::uint8_t, info, 0xe4);
    cnt[6] = v;
    cnt[7] = static_cast<std::int32_t>(r);
    return r;
}

// ---------------------------------------------------------------------------
// 0x1401e5cb0: vector<value_type*> of the std::map<int,..> at obj+0x148,
// ordered by the int vector at obj+0x170 first, then the remaining entries.
PtrVec* sub_1401e5cb0(PtrVec* out, char* obj) {
    std::uint64_t n = GB_FIELD(std::uint64_t, obj, 0x168);
    out->c = nullptr;
    out->b = nullptr;
    out->e = nullptr;
    struct VecGuard {
        PtrVec* v;
        bool armed = true;
        ~VecGuard() {
            if (armed && v->b != nullptr)
                sub_140af1ff0(v->b, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->c) -
                                                               reinterpret_cast<char*>(v->b)));
        }
    } vg{out};
    if ((n >> 60) != 0) sub_140b99a30(GB_GP(const char, 0x140bee33f));  // "vector::reserve"
    if (n != 0) {
        void** p = static_cast<void**>(sub_140af2030(n * 8));
        out->b = p;
        out->e = p;
        out->c = p + n;
    }
    std::int32_t* it = GB_FIELD(std::int32_t*, obj, 0x170);
    std::int32_t* end = GB_FIELD(std::int32_t*, obj, 0x178);

    ISet s;
    s.bucket_count = 1;
    s.buckets = &s.single_bucket;
    s.before_begin = nullptr;
    s.element_count = 0;
    s.max_load = 1.0f;
    s.next_resize = 0;
    s.single_bucket = nullptr;
    struct SetGuard {
        ISet* s;
        ~SetGuard() {
            HNode* p = s->before_begin;
            while (p != nullptr) {
                HNode* nx = p->next;
                sub_140af1ff0(p, 0x10);
                p = nx;
            }
            if (s->buckets != &s->single_bucket) sub_140af1ff0(s->buckets, s->bucket_count * 8);
        }
    } sguard{&s};
    HNode* const bb = reinterpret_cast<HNode*>(&s.before_begin);
    char* header = obj + 0x148;

    auto push = [out](void* val) {
        void* tmp = val;
        if (out->e == out->c) {
            sub_140271290(out, &tmp);
        } else {
            *out->e = val;
            out->e = out->e + 1;
        }
    };

    if (it != end) {
        for (;;) {
            char* x = GB_FIELD(char*, obj, 0x150);
            if (x == nullptr) break;
            std::int32_t key = *it;
            char* y = header;
            do {
                if (key > GB_FIELD(std::int32_t, x, 0x20)) {
                    x = GB_FIELD(char*, x, 0x18);
                } else {
                    y = x;
                    x = GB_FIELD(char*, x, 0x10);
                }
            } while (x != nullptr);

            bool skip = false;
            if (header == y || key < GB_FIELD(std::int32_t, y, 0x20)) {
                skip = true;
            }
            std::uint64_t k64 = static_cast<std::uint64_t>(static_cast<std::int64_t>(key));
            std::uint64_t bkt = 0;
            if (!skip) {
                if (s.element_count != 0) {
                    bkt = k64 % s.bucket_count;
                    HNode* prev = s.buckets[bkt];
                    if (prev != nullptr) {
                        HNode* p = prev->next;
                        for (;;) {
                            if (key == p->key) {
                                skip = true;
                                break;
                            }
                            p = p->next;
                            if (p == nullptr) break;
                            if (static_cast<std::uint64_t>(static_cast<std::int64_t>(p->key)) %
                                    s.bucket_count !=
                                bkt)
                                break;
                        }
                    }
                } else {
                    for (HNode* p = s.before_begin; p != nullptr; p = p->next) {
                        if (key == p->key) {
                            skip = true;
                            break;
                        }
                    }
                    if (!skip) bkt = k64 % s.bucket_count;
                }
            }
            if (!skip) {
                HNode* node = static_cast<HNode*>(sub_140af2030(0x10));
                node->key = key;
                node->next = nullptr;
                {
                    struct NodeGuard {
                        HNode* n;
                        bool armed = true;
                        ~NodeGuard() {
                            if (armed) sub_140af1ff0(n, 0x10);
                        }
                    } ng{node};
                    RehashResult rr;
                    sub_140a71b40(&rr, &s.max_load, s.bucket_count, s.element_count, 1);
                    HNode** buckets = s.buckets;
                    if (rr.doit) {
                        std::uint64_t nb = rr.n;
                        HNode** newb;
                        if (nb == 1) {
                            s.single_bucket = nullptr;
                            newb = &s.single_bucket;
                        } else {
                            if ((nb >> 60) != 0) {
                                if ((nb >> 61) != 0) sub_140b99880();
                                sub_140b99840();
                            }
                            std::uint64_t bytes = nb * 8;
                            void* mem = sub_140af2030(bytes);
                            newb = static_cast<HNode**>(memset(mem, 0, bytes));
                        }
                        HNode* p = s.before_begin;
                        s.before_begin = nullptr;
                        std::uint64_t bbb = 0;
                        while (p != nullptr) {
                            HNode* nx = p->next;
                            std::uint64_t b =
                                static_cast<std::uint64_t>(static_cast<std::int64_t>(p->key)) % nb;
                            if (newb[b] != nullptr) {
                                p->next = newb[b]->next;
                                newb[b]->next = p;
                            } else {
                                p->next = s.before_begin;
                                s.before_begin = p;
                                newb[b] = bb;
                                if (p->next != nullptr) newb[bbb] = p;
                                bbb = b;
                            }
                            p = nx;
                        }
                        if (s.buckets != &s.single_bucket)
                            sub_140af1ff0(s.buckets, s.bucket_count * 8);
                        s.bucket_count = nb;
                        s.buckets = newb;
                        bkt = k64 % nb;
                        buckets = newb;
                    }
                    HNode** slot = &buckets[bkt];
                    if (*slot != nullptr) {
                        node->next = (*slot)->next;
                        (*slot)->next = node;
                    } else {
                        HNode* f = s.before_begin;
                        node->next = f;
                        s.before_begin = node;
                        if (f != nullptr)
                            buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(f->key)) %
                                    s.bucket_count] = node;
                        *slot = bb;
                    }
                    ng.armed = false;
                }
                s.element_count += 1;
                push(y + 0x20);
            }
            ++it;
            if (it == end) break;
        }
    }

    for (char* n2 = GB_FIELD(char*, obj, 0x158); n2 != header;
         n2 = static_cast<char*>(sub_140aec260(n2))) {
        std::int32_t key = GB_FIELD(std::int32_t, n2, 0x20);
        bool found = false;
        HNode* prev = nullptr;
        if (s.element_count != 0) {
            std::uint64_t bkt =
                static_cast<std::uint64_t>(static_cast<std::int64_t>(key)) % s.bucket_count;
            prev = s.buckets[bkt];
            if (prev != nullptr) {
                HNode* p = prev->next;
                if (p->key == key) {
                    found = true;
                } else {
                    for (;;) {
                        HNode* nx = p->next;
                        if (nx == nullptr) break;
                        prev = p;
                        if (static_cast<std::uint64_t>(static_cast<std::int64_t>(nx->key)) %
                                s.bucket_count !=
                            bkt)
                            break;
                        p = nx;
                        if (p->key == key) {
                            found = true;
                            break;
                        }
                    }
                }
            }
        } else {
            HNode* p = s.before_begin;
            if (p != nullptr) {
                prev = bb;
                for (;;) {
                    if (key == p->key) {
                        found = true;
                        break;
                    }
                    HNode* nx = p->next;
                    prev = p;
                    if (nx == nullptr) break;
                    p = nx;
                }
            }
        }
        if (found && prev->next != nullptr) continue;
        push(n2 + 0x20);
    }
    vg.armed = false;
    return out;
}

// ---------------------------------------------------------------------------
// 0x1401e6320: closure { a, b, ctx, float* camx, float* zoom, float* camy,
//                        int* width, int* height }.
void sub_1401e6320(void** cl) {
    sub_140415020(cl[2], cl[0], cl[1], 0, 2);
    sub_1402379d0(cl[2], cl[0], cl[1]);
    PtrVec v;
    ::sub_1401e5cb0(&v, cl[0]);
    {
        struct VecGuard {
            PtrVec* v;
            bool armed = true;
            ~VecGuard() {
                if (armed && v->b != nullptr)
                    sub_140af1ff0(v->b, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->c) -
                                                                   reinterpret_cast<char*>(v->b)));
            }
        } vg{&v};
        const float kHalf = GB_G(float, 0x140beeb58);   // 0.5f
        const float kMax = GB_G(float, 0x140beeb70);    // FLT_MAX
        for (void** it = v.b; it != v.e; ++it) {
            char* t = static_cast<char*>(*it);
            char* t8 = t + 8;
            if (GB_FIELD(std::uint8_t, t, 0x80) != 0) {
                char* g = static_cast<char*>(sub_140008d50());
                if (GB_FIELD(std::uint8_t, g, 0xe04) != 0) continue;
                if (GB_FIELD(std::uint8_t, t, 0x80) != 0) sub_1401e2b50(cl[2], t8, cl[0], cl[1]);
            }
            float zoom = *static_cast<float*>(cl[4]);
            float x = ((GB_FIELD(float, t, 0x38) * kHalf + GB_FIELD(float, t, 0x30)) -
                       *static_cast<float*>(cl[3])) *
                      zoom;
            if (!(kMax >= __builtin_fabsf(x))) continue;
            float y = ((GB_FIELD(float, t, 0x34) + GB_FIELD(float, t, 0x3c)) -
                       *static_cast<float*>(cl[5])) *
                      zoom;
            if (!(kMax >= __builtin_fabsf(y))) continue;
            float m = zoom * GB_G(float, 0x140beeb74);  // -64.0f
            if (m > x) continue;
            if (x > static_cast<float>(*static_cast<std::int32_t*>(cl[6])) - m) continue;
            if (m > y) continue;
            if (y > static_cast<float>(*static_cast<std::int32_t*>(cl[7])) - m) continue;
            sub_1401c0dc0(cl[2], cl[0], t8, cl[1], 0);
        }
        vg.armed = false;
    }
    if (v.b != nullptr)
        sub_140af1ff0(v.b, static_cast<std::uint64_t>(reinterpret_cast<char*>(v.c) -
                                                      reinterpret_cast<char*>(v.b)));
    sub_140415020(cl[2], cl[0], cl[1], 0, 1);
}

}  // namespace gt::world

GB_HOOK(0x1401e0c10, gt::world::sub_1401e0c10)
GB_HOOK(0x1401e0f50, gt::world::sub_1401e0f50)
GB_HOOK(0x1401e2770, gt::world::sub_1401e2770)
GB_HOOK(0x1401e3ec0, gt::world::sub_1401e3ec0)
GB_HOOK(0x1401e3f70, gt::world::sub_1401e3f70)
GB_HOOK(0x1401e3fb0, gt::world::sub_1401e3fb0)
GB_HOOK(0x1401e3ff0, gt::world::sub_1401e3ff0)
GB_HOOK(0x1401e4030, gt::world::sub_1401e4030)
GB_HOOK(0x1401e5cb0, gt::world::sub_1401e5cb0)
GB_HOOK(0x1401e6320, gt::world::sub_1401e6320)
GB_HOOK(0x1401e6540, gt::world::sub_1401e6540)
GB_HOOK(0x1401e6680, gt::world::sub_1401e6680)
GB_HOOK(0x1401e6740, gt::world::sub_1401e6740)
GB_HOOK(0x1401e67d0, gt::world::sub_1401e67d0)
