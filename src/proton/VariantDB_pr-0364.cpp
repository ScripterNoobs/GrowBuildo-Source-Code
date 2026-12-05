// Batch pr-0364 (index 363), Proton SDK: shared/Manager/VariantDB.cpp part and
// MessageManager::Deliver (shared/Manager/MessageManager.cpp).
//
// VariantDB layout (x64): +0x00 vptr (0x140c8d640),
//   +0x08 m_data: __gnu_cxx::hash_map<string, Variant*> buckets {begin +0x08,
//         end +0x10, cap +0x18}, element count +0x20 (prime list 0x140c8d540)
//   +0x28 m_functionData: hash_map<string, FunctionObject*> buckets {+0x28,
//         +0x30, +0x38}, count +0x40 (prime list 0x140c8d5c0)
//   +0x48 m_nextItor {node, hashtable*}
// Hash node (0x30): +0x00 next, +0x08 std::string key, +0x28 value.
// Hash function: h = 5*h + (unsigned char)c over the key up to the first NUL.
// Variant (0x48): +0x00 type, +0x08 / +0x10 raw data, +0x20 std::string
//   m_string, +0x40 m_pSig.  FunctionObject (0x28): +0x00 trackable
//   shared_ptr {px, pn}, +0x10 signal<void(VariantList*)> (pimpl px +0x18).
// Message: +0x10 type, +0x18 target type, +0x30 Variant, +0x78 VariantList,
//   +0x2b8 Entity*, +0x2c0 EntityComponent*, +0x2c8 var/function name string,
//   +0x2e8 component name string, +0x308 function pointer.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../include_pending/batch_363_types.hpp"



extern "C" {
int memcmp(const void* a, const void* b, std::size_t n);
void* memset(void* dst, int c, std::size_t n);
void* memcpy(void* dst, const void* src, std::size_t n);
void* fopen(const char* name, const char* mode);
std::size_t fwrite(const void* src, std::size_t size, std::size_t count, void* fp);
int fclose(void* fp);

void sub_1400883a0(void* self, const char* s, std::uint64_t n);  // string::_M_construct<true>
void sub_140ad2440(void* self, const void* other);               // string::_M_assign
void* sub_140ad2390(void* self, const char* s, std::uint64_t n); // string::_M_append
void sub_140acf650(void* self);                                  // string::_M_dispose
[[noreturn]] void sub_140b99a30(const char* what);               // std::__throw_length_error
void* sub_14030a8b0(void* result);                               // GetSavePath() -> string
void sub_140088ca0(void* sig_impl, void* variant);               // signal<void(Variant*)>::operator()
void sub_140082ae0(void* sig);                                   // signal<void(VariantList*)>::signal()
void sub_140001a90(void* ctrl);                                  // sp_counted_base::release
void sub_14008d190(void* sig_impl, void* vlist);                 // signal<void(VariantList*)>::operator()
void sub_1405c0d60(const char* fmt, ...);                        // LogError
void sub_140627f00(void* var, const void* src);                  // Variant::Set(const Variant&)
void sub_1405e92c0(void* entity, void* component);               // Entity::AddComponent
void* sub_1405e98f0(void* entity, const void* name);             // Entity::GetComponentByName
void sub_1405e9bd0(void* entity, const void* name);              // Entity::RemoveComponentByName
void sub_1405e9390(void* entity, void* name, void* vlist);       // Entity::CallFunctionRecursively
void* sub_1405cfad0(void* db, const void* key);                  // VariantDB::GetVar
void* sub_1405cff00(void* db, const void* key);                  // VariantDB::GetFunction
void sub_1405d0300(void* db, const void* key, void* vlist);      // VariantDB::CallFunctionIfExists
}

namespace proton {

using b363::At;
using b363::RawString;

namespace {

struct HNode {
    HNode* next;
    RawString key;
    void* value;
};
static_assert(offsetof(HNode, key) == 8 && offsetof(HNode, value) == 0x28 && sizeof(HNode) == 0x30,
              "hash node layout");

struct HTable {
    HNode** begin;
    HNode** end;
    HNode** cap;
    std::uint64_t count;
};

inline HTable* Data(void* db) { return reinterpret_cast<HTable*>(static_cast<std::uint8_t*>(db) + 8); }
inline HTable* Funcs(void* db) { return reinterpret_cast<HTable*>(static_cast<std::uint8_t*>(db) + 0x28); }

inline std::uint32_t HashStr(const char* p, std::uint64_t n) {
    const unsigned char* s = reinterpret_cast<const unsigned char*>(p);
    const unsigned char* e = s + n;
    std::uint32_t h = 0;
    for (; s != e; ++s) {
        unsigned char c = *s;
        if (c == 0) break;
        h = h * 5 + c;
    }
    return h;
}

inline std::uint64_t BucketCount(const HTable* t) {
    return static_cast<std::uint64_t>(t->end - t->begin);
}

inline bool KeyEq(const HNode* n, const char* p, std::uint64_t len) {
    if (n->key.size != len) return false;
    if (len == 0) return true;
    return memcmp(n->key.ptr, p, len) == 0;
}

inline HNode* Find(HTable* t, const RawString* key) {
    const char* p = key->ptr;
    std::uint64_t len = key->size;
    std::uint64_t h = HashStr(p, len);
    HNode* n = t->begin[h % BucketCount(t)];
    for (; n != nullptr; n = n->next)
        if (KeyEq(n, p, len)) return n;
    return nullptr;
}

// hashtable::resize(num_elements_hint)
inline void Resize(HTable* t, std::uint64_t hint, std::uint64_t primes_va) {
    std::uint64_t old_n = BucketCount(t);
    if (old_n >= hint) return;
    const std::uint32_t* pr = GB_GP(const std::uint32_t, primes_va);
    std::uint64_t n = 0xfffffffbull;
    for (int i = 0; i < 28; ++i) {
        if (static_cast<std::uint64_t>(pr[i]) >= hint) {
            n = pr[i];
            break;
        }
    }
    if (old_n >= n) return;
    HNode** old = t->begin;
    HNode** oend = t->end;
    HNode** tmp = static_cast<HNode**>(sub_140af2030(n * 8));
    memset(tmp, 0, n * 8);
    for (HNode** b = old; b != oend; ++b) {
        HNode* first;
        while ((first = *b) != nullptr) {
            *b = first->next;
            std::uint64_t idx = HashStr(first->key.ptr, first->key.size) % n;
            first->next = tmp[idx];
            tmp[idx] = first;
        }
    }
    HNode** oldcap = t->cap;
    t->begin = tmp;
    t->end = tmp + n;
    t->cap = tmp + n;
    if (old != nullptr)
        sub_140af1ff0(old, static_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(oldcap) -
                                                       reinterpret_cast<std::uint8_t*>(old)));
}

struct NodeGuard {
    HNode* n;
    bool active;
    ~NodeGuard() {
        if (active) sub_140af1ff0(n, 0x30);
    }
};

// hash_map::operator[] -> find_or_insert (after resize)
inline void** FindOrInsert(HTable* t, const RawString* key, std::uint64_t primes_va) {
    Resize(t, t->count + 1, primes_va);
    const char* p = key->ptr;
    std::uint64_t len = key->size;
    std::uint64_t h = HashStr(p, len);
    std::uint64_t idx = h % BucketCount(t);
    HNode* first = t->begin[idx];
    for (HNode* cur = first; cur != nullptr; cur = cur->next)
        if (KeyEq(cur, p, len)) return &cur->value;
    HNode* node = static_cast<HNode*>(sub_140af2030(0x30));
    node->next = first;
    node->key.ptr = node->key.buf;
    {
        NodeGuard g{node, true};
        sub_1400883a0(&node->key, p, len);
        g.active = false;
    }
    HNode** b = t->begin;
    node->value = nullptr;
    b[idx] = node;
    t->count += 1;
    return &node->value;
}

struct VariantGuard {
    void* v;
    bool active;
    ~VariantGuard() {
        if (active) {
            sub_140acf650(static_cast<std::uint8_t*>(v) + 0x20);
            sub_140af1ff0(v, 0x48);
        }
    }
};

struct FunctionObjectGuard {
    void* fo;
    bool active;
    ~FunctionObjectGuard() {
        if (active) {
            void* pn = At<void*>(fo, 8);
            if (pn != nullptr) sub_140001a90(pn);
            sub_140af1ff0(fo, 0x28);
        }
    }
};

constexpr std::uint64_t kDataPrimes = 0x140c8d540;
constexpr std::uint64_t kFuncPrimes = 0x140c8d5c0;

inline void StrDispose(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

struct StrGuard {
    RawString* s;
    bool active;
    ~StrGuard() {
        if (active) sub_140acf650(s);
    }
};

}  // namespace

// 0x1405cf450  VariantDB::VariantDB()
void VariantDB_Ctor(void* self)
{
    At<const void*>(self, 0) = GB_GP(const void, 0x140c8d640);
    const std::uint32_t* pr = GB_GP(const std::uint32_t, kDataPrimes);
    std::uint64_t n = 0;
    bool found = false;
    for (int i = 0; i < 28; ++i) {
        if (static_cast<std::uint64_t>(pr[i]) > 0x63) {
            n = pr[i];
            found = true;
            break;
        }
    }
    std::uint64_t bytes = found ? n * 8 : 0x7ffffffd8ull;
    std::uint64_t nm1 = found ? n - 1 : 0xfffffffaull;
    HTable* d = Data(self);
    HNode** b = static_cast<HNode**>(sub_140af2030(bytes));
    d->begin = b;
    d->cap = reinterpret_cast<HNode**>(reinterpret_cast<std::uint8_t*>(b) + bytes);
    HNode** e = b + nm1 + 1;
    memset(b, 0, nm1 * 8 + 8);
    d->end = e;
    d->count = 0;

    struct DataGuard {
        HTable* d;
        HNode** b;
        HNode** e;
        std::uint64_t bytes;
        bool active;
        ~DataGuard() {
            if (!active) return;
            if (b == e) {
                sub_140af1ff0(e, bytes);
                return;
            }
            for (HNode** it = b; it != e; ++it) {
                HNode* n;
                while ((n = *it) != nullptr) {
                    *it = n->next;
                    StrDispose(&n->key);
                    sub_140af1ff0(n, 0x30);
                }
            }
            HNode** bb = d->begin;
            if (bb != nullptr)
                sub_140af1ff0(bb, static_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(d->cap) -
                                                               reinterpret_cast<std::uint8_t*>(bb)));
        }
    } dg{d, b, e, bytes, true};

    const std::uint32_t* fp = GB_GP(const std::uint32_t, kFuncPrimes);
    std::uint64_t fn = 0;
    bool ffound = false;
    for (int i = 0; i < 28; ++i) {
        if (static_cast<std::uint64_t>(fp[i]) > 0x63) {
            fn = fp[i];
            ffound = true;
            break;
        }
    }
    std::uint64_t fbytes = ffound ? fn * 8 : 0x7ffffffd8ull;
    std::uint64_t fcount = ffound ? fn : 0xfffffffbull;
    HTable* f = Funcs(self);
    f->cap = nullptr;
    f->begin = nullptr;
    f->end = nullptr;
    HNode** fb = static_cast<HNode**>(sub_140af2030(fbytes));
    f->begin = fb;
    f->cap = reinterpret_cast<HNode**>(reinterpret_cast<std::uint8_t*>(fb) + fbytes);
    HNode** fz = static_cast<HNode**>(memset(fb, 0, fcount * 8));
    f->count = 0;
    f->end = fz + fcount;
    dg.active = false;

    HNode* first = nullptr;
    for (HNode** it = b; it != e; ++it) {
        if (*it != nullptr) {
            first = *it;
            break;
        }
    }
    At<HNode*>(self, 0x48) = first;
    At<void*>(self, 0x50) = d;
}

// 0x1405cf650  VariantDB::GetVarIfExists
void* VariantDB_GetVarIfExists(void* self, const RawString* key)
{
    HNode* n = Find(Data(self), key);
    if (n == nullptr) return nullptr;
    return n->value;
}

// 0x1405cf700  VariantDB::GetVarWithDefault
void* VariantDB_GetVarWithDefault(void* self, const RawString* key, const void* vDefault)
{
    HNode* n = Find(Data(self), key);
    if (n != nullptr && n->value != nullptr) return n->value;

    // new Variant(vDefault)
    void* v = sub_140af2030(0x48);
    std::uint64_t d10 = At<std::uint64_t>(vDefault, 0x10);
    std::uint64_t d18 = At<std::uint64_t>(vDefault, 0x18);
    At<void*>(v, 0x20) = static_cast<std::uint8_t*>(v) + 0x30;
    At<std::uint8_t>(v, 0x30) = 0;
    At<std::int32_t>(v, 0) = At<std::int32_t>(vDefault, 0);
    At<std::uint64_t>(v, 0x28) = 0;
    At<std::uint64_t>(v, 0x40) = 0;
    At<std::uint64_t>(v, 8) = At<std::uint64_t>(vDefault, 8);
    At<std::uint64_t>(v, 0x10) = d10;
    At<std::uint64_t>(v, 0x18) = d18;
    {
        VariantGuard g{v, true};
        sub_140ad2440(static_cast<std::uint8_t*>(v) + 0x20,
                      static_cast<const std::uint8_t*>(vDefault) + 0x20);
        g.active = false;
    }
    void* sig = At<void*>(v, 0x40);
    if (sig != nullptr) sub_140088ca0(At<void*>(sig, 8), v);

    *FindOrInsert(Data(self), key, kDataPrimes) = v;
    return v;
}

// 0x1405cfad0  VariantDB::GetVar
void* VariantDB_GetVar(void* self, const RawString* key)
{
    HNode* n = Find(Data(self), key);
    if (n != nullptr && n->value != nullptr) return n->value;

    // new Variant()
    void* v = sub_140af2030(0x48);
    At<void*>(v, 0x20) = static_cast<std::uint8_t*>(v) + 0x30;
    At<std::uint8_t>(v, 0x30) = 0;
    At<std::uint64_t>(v, 0x28) = 0;
    At<std::int32_t>(v, 0) = 0;
    At<std::uint64_t>(v, 0x40) = 0;

    *FindOrInsert(Data(self), key, kDataPrimes) = v;
    return v;
}

// 0x1405cfe50  VariantDB::GetFunctionIfExists
void* VariantDB_GetFunctionIfExists(void* self, const RawString* key)
{
    HNode* n = Find(Funcs(self), key);
    if (n == nullptr) return nullptr;
    return n->value;
}

// 0x1405cff00  VariantDB::GetFunction
void* VariantDB_GetFunction(void* self, const RawString* key)
{
    HNode* n = Find(Funcs(self), key);
    if (n != nullptr && n->value != nullptr) return n->value;

    // new FunctionObject
    void* fo = sub_140af2030(0x28);
    At<std::uint64_t>(fo, 0) = 0;
    At<std::uint64_t>(fo, 8) = 0;
    {
        FunctionObjectGuard g{fo, true};
        void* cnt = sub_140af2030(0x18);
        At<std::uint64_t>(cnt, 0x10) = 0;
        At<std::uint64_t>(cnt, 8) = 0x100000001ull;
        At<void*>(fo, 8) = cnt;
        At<void*>(cnt, 0) = b363::VtblFromRefptr(0x140d08500);
        sub_140082ae0(static_cast<std::uint8_t*>(fo) + 0x10);
        g.active = false;
    }

    *FindOrInsert(Funcs(self), key, kFuncPrimes) = fo;
    return fo;
}

// 0x1405d0300  VariantDB::CallFunctionIfExists
void VariantDB_CallFunctionIfExists(void* self, const RawString* key, void* vlist)
{
    HNode* n = Find(Funcs(self), key);
    if (n == nullptr) return;
    void* fo = n->value;
    if (fo == nullptr) return;
    sub_14008d190(At<void*>(fo, 0x18), vlist);
}

namespace {

// libstdc++ basic_string::operator=(basic_string&&) as inlined (source dies afterwards)
inline void StrMoveAssign(RawString* f, RawString* m) {
    char* fp = f->ptr;
    char* zero_at;
    auto copy_local = [&]() {
        std::uint64_t n = m->size;
        if (n != 0) {
            if (n == 1)
                f->ptr[0] = m->buf[0];
            else
                memcpy(f->ptr, m->buf, n);
        }
        f->ptr[n] = 0;
        f->size = n;
        zero_at = m->ptr;
    };
    if (fp == f->buf) {
        if (m->ptr != m->buf) {
            f->ptr = m->ptr;
            f->size = m->size;
            f->cap = m->cap;
            m->ptr = m->buf;
            zero_at = m->buf;
        } else {
            copy_local();
        }
    } else if (m->ptr == m->buf) {
        copy_local();
    } else {
        std::uint64_t oldcap = f->cap;
        f->ptr = m->ptr;
        f->size = m->size;
        f->cap = m->cap;
        if (fp == nullptr) {
            m->ptr = m->buf;
            zero_at = m->buf;
        } else {
            m->ptr = fp;
            m->cap = oldcap;
            zero_at = fp;
        }
    }
    *zero_at = 0;
}

inline std::size_t Fwrite(const void* p, std::size_t s, std::size_t c, void* fp) {
    return fwrite(p, s, c, fp);
}

}  // namespace

// 0x1405d0660  VariantDB::Save(const string& fileName, bool bAddBasePath)
bool VariantDB_Save(void* self, const RawString* fileName, bool bAddBasePath)
{
    RawString f;
    f.buf[0] = 0;
    f.ptr = f.buf;
    f.size = 0;
    StrGuard gf{&f, true};

    if (bAddBasePath) {
        RawString tmp;
        sub_14030a8b0(&tmp);
        {
            StrGuard gt{&tmp, true};
            std::uint64_t n = fileName->size;
            if (0x7ffffffffffffffeull - tmp.size < n)
                sub_140b99a30(GB_GP(const char, 0x140c8cce9));  // "basic_string::append"
            RawString* r = static_cast<RawString*>(sub_140ad2390(&tmp, fileName->ptr, n));
            RawString moved;
            moved.ptr = moved.buf;
            if (r->ptr == r->buf) {
                std::uint32_t cnt = static_cast<std::uint32_t>(r->size + 1) & 0x3f;
                for (std::uint32_t i = 0; i < cnt; ++i) moved.buf[i] = r->buf[i];
            } else {
                moved.ptr = r->ptr;
                moved.cap = r->cap;
            }
            moved.size = r->size;
            r->ptr = r->buf;
            r->buf[0] = 0;
            r->size = 0;
            StrMoveAssign(&f, &moved);
            StrDispose(&moved);
            gt.active = false;
        }
        StrDispose(&tmp);
    } else {
        sub_140ad2440(&f, fileName);
    }

    bool ok;
    void* fp = fopen(f.ptr, GB_GP(const char, 0x140c8cde0));  // "wb"
    if (fp == nullptr) {
        sub_1405c0d60(GB_GP(const char, 0x140c8cde3));  // "Unable to save data"
        ok = false;
    } else {
        std::uint32_t version = 1;
        Fwrite(&version, 4, 1, fp);
        HTable* d = Data(self);
        HNode* node = nullptr;
        for (HNode** it = d->begin; it != d->end; ++it) {
            if (*it != nullptr) {
                node = *it;
                break;
            }
        }
        ok = true;
        const std::uint32_t* sizes = GB_GP(const std::uint32_t, 0x140c8d500);
        while (node != nullptr) {
            void* v = node->value;
            std::uint32_t type = At<std::uint32_t>(v, 0);
            std::uint32_t dataSize = 0;
            if (type == 2)
                dataSize = At<std::uint32_t>(v, 0x28);
            else if (type <= 9)
                dataSize = sizes[type];
            if (dataSize == 0) {
                sub_140305160(GB_GP(const char, 0x140c8cdf8), node->key.ptr);
            } else {
                if (Fwrite(&type, 1, 4, fp) == 0) {
                    sub_1405c0d60(GB_GP(const char, 0x140c8cde3));
                    fclose(fp);
                    ok = false;
                    break;
                }
                std::int32_t nameLen = static_cast<std::int32_t>(node->key.size);
                Fwrite(&nameLen, 4, 1, fp);
                if (nameLen > 0)
                    Fwrite(node->key.ptr, static_cast<std::uint32_t>(nameLen), 1, fp);
                type = At<std::uint32_t>(v, 0);
                if (type == 2) {
                    std::int32_t sl = static_cast<std::int32_t>(At<std::uint64_t>(v, 0x28));
                    Fwrite(&sl, 4, 1, fp);
                    if (sl > 0) Fwrite(At<void*>(v, 0x20), static_cast<std::uint32_t>(sl), 1, fp);
                } else {
                    Fwrite(static_cast<std::uint8_t*>(v) + 0x10, dataSize, 1, fp);
                }
            }
            // ++iterator
            HNode* next = node->next;
            if (next != nullptr) {
                node = next;
                continue;
            }
            std::uint64_t h = HashStr(node->key.ptr, node->key.size);
            std::uint64_t nb = BucketCount(d);
            std::uint64_t idx = h % nb;
            node = nullptr;
            while (++idx < nb) {
                if (d->begin[idx] != nullptr) {
                    node = d->begin[idx];
                    break;
                }
            }
        }
        if (ok) {
            std::uint32_t done = 0;
            Fwrite(&done, 4, 1, fp);
            fclose(fp);
        }
    }
    gf.active = false;
    StrDispose(&f);
    return ok;
}

// 0x1405d03e0  MessageManager::Deliver(Message*)  (this dropped by IPA)
void MessageManager_Deliver(void* m)
{
    if (At<std::int32_t>(m, 0x18) != 2) {
        std::uint8_t* app = sub_140008d50();
        GB_VCALL(void(void*, void*), app, 0x60)(app, m);  // BaseApp::OnMessage
        return;
    }
    std::uint8_t* mm = static_cast<std::uint8_t*>(m);
    void* comp = At<void*>(m, 0x2c0);
    std::int32_t type = At<std::int32_t>(m, 0x10);
    if (comp != nullptr) {
        if (type == 11) {
            sub_1405d0300(static_cast<std::uint8_t*>(comp) + 0x40, mm + 0x2c8, mm + 0x78);
        } else if (type == 15) {
            sub_1405e92c0(At<void*>(m, 0x2b8), comp);
            At<void*>(m, 0x2c0) = nullptr;
        } else if (type == 10) {
            void* var = sub_1405cfad0(static_cast<std::uint8_t*>(comp) + 0x40, mm + 0x2c8);
            sub_140627f00(var, mm + 0x30);
        } else {
            sub_1405c0d60(GB_GP(const char, 0x140c8cd0c));  // "Message delivery error"
        }
        return;
    }
    void* ent = At<void*>(m, 0x2b8);
    if (ent == nullptr) {
        using Fn = void (*)(void*);
        if (type == 44)
            At<Fn>(m, 0x308)(mm + 0x78);
        else if (type == 54)
            At<Fn>(m, 0x308)(m);
        return;
    }
    switch (type) {
    case 10: {
        void* var = sub_1405cfad0(static_cast<std::uint8_t*>(ent) + 0x78, mm + 0x2c8);
        sub_140627f00(var, mm + 0x30);
        return;
    }
    case 11: {
        void* fo = sub_1405cff00(static_cast<std::uint8_t*>(ent) + 0x78, mm + 0x2c8);
        sub_14008d190(At<void*>(fo, 0x18), mm + 0x78);
        return;
    }
    case 12: {
        void* c = sub_1405e98f0(ent, mm + 0x2e8);
        if (c != nullptr) {
            void* fo = sub_1405cff00(static_cast<std::uint8_t*>(c) + 0x40, mm + 0x2c8);
            sub_14008d190(At<void*>(fo, 0x18), mm + 0x78);
            return;
        }
        void* e = At<void*>(m, 0x2b8);
        const char* fnName = At<const char*>(m, 0x2c8);
        const char* compName = At<const char*>(m, 0x2e8);
        RawString name;
        name.ptr = name.buf;
        sub_1400883a0(&name, At<const char*>(e, 0x28), At<std::uint64_t>(e, 0x30));
        {
            StrGuard g{&name, true};
            // "Warning: Entity %s doesn't have a component named %s to call %s on"
            sub_140305160(GB_GP(const char, 0x140c8cd28), name.ptr, compName, fnName);
            g.active = false;
        }
        sub_140acf650(&name);
        return;
    }
    case 15:
        sub_1405e9bd0(ent, mm + 0x2c8);
        return;
    case 38: {
        RawString name;
        name.ptr = name.buf;
        sub_1400883a0(&name, At<const char*>(m, 0x2c8), At<std::uint64_t>(m, 0x2d0));
        {
            StrGuard g{&name, true};
            sub_1405e9390(ent, &name, mm + 0x78);
            g.active = false;
        }
        sub_140acf650(&name);
        return;
    }
    default:
        sub_1405c0d60(GB_GP(const char, 0x140c8cd0c));  // "Message delivery error"
        return;
    }
}

}  // namespace proton

GB_HOOK(0x1405cf450, proton::VariantDB_Ctor)
GB_HOOK(0x1405cf650, proton::VariantDB_GetVarIfExists)
GB_HOOK(0x1405cf700, proton::VariantDB_GetVarWithDefault)
GB_HOOK(0x1405cfad0, proton::VariantDB_GetVar)
GB_HOOK(0x1405cfe50, proton::VariantDB_GetFunctionIfExists)
GB_HOOK(0x1405cff00, proton::VariantDB_GetFunction)
GB_HOOK(0x1405d0300, proton::VariantDB_CallFunctionIfExists)
GB_HOOK(0x1405d0660, proton::VariantDB_Save)
GB_HOOK(0x1405d03e0, proton::MessageManager_Deliver)
