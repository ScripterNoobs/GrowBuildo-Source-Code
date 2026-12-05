// Batch pr-0366 (index 365), Proton SDK: shared/Manager/VariantDB.cpp
// (checked against rebuild-asm/text/chunks/1405d0ce0.asm).
//
// m_data and m_functionData are __gnu_cxx::hash_map<std::string, T*>
// (SGI hashtable: bucket vector + element count, nodes of 0x30 bytes, hash
// h = 5*h + c over the key bytes up to the first NUL).
//
//  * 0x1405d7700  VariantDB::~VariantDB (DeleteAll inlined; Variant 0x48,
//                 FunctionObject 0x28 with two boost shared counts)
//  * 0x1405d7b60  VariantDB deleting destructor (size 0x58)
//  * 0x1405d7b90  VariantDB::DeleteVar (key by const reference; the deleted
//                 counter of upstream is optimised out, nothing is returned)
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_365_types.hpp"

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);         // operator delete(void*, size_t)
std::uint64_t sub_140622750(void* v);                    // Variant::~Variant
void sub_1400014a0(void* ctrl);                          // sp_counted_base::destroy (default)
}

namespace proton {

namespace {

inline std::uint32_t HashKey(const RawString& s)
{
    std::uint32_t h = 0;
    const std::uint8_t* p = reinterpret_cast<const std::uint8_t*>(s.p);
    const std::uint8_t* end = p + s.n;
    for (; p != end; ++p) {
        const std::uint8_t c = *p;
        if (c == 0)
            break;
        h = h * 5 + c;
    }
    return h;
}

inline std::uint64_t BucketCount(const HashTable365* t)
{
    return static_cast<std::uint64_t>(t->end - t->begin);
}

// hashtable iterator ++ : next node in chain, else first node of a later bucket.
inline HashNode365* NextNode(const HashTable365* t, HashNode365* n)
{
    if (n->next != nullptr)
        return n->next;
    const std::uint64_t nb = BucketCount(t);
    std::uint64_t b = static_cast<std::uint64_t>(HashKey(n->key)) % nb;
    while (++b < nb) {
        if (t->begin[b] != nullptr)
            return t->begin[b];
    }
    return nullptr;
}

inline HashNode365* FirstNode(const HashTable365* t)
{
    for (HashNode365** b = t->begin; b != t->end; ++b)
        if (*b != nullptr)
            return *b;
    return nullptr;
}

inline void FreeNode(HashNode365* n)
{
    if (n->key.p != n->key.buf)
        sub_140af1ff0(n->key.p, n->key.cap + 1);
    sub_140af1ff0(n, 0x30);
}

// hashtable::clear() without the count reset
inline void ClearBuckets(HashTable365* t)
{
    for (HashNode365** b = t->begin; b != t->end; ++b) {
        HashNode365* n;
        while ((n = *b) != nullptr) {
            *b = n->next;
            FreeNode(n);
        }
    }
}

// boost::detail::sp_counted_base::release()
inline void ReleaseCount(std::uint8_t* c)
{
    if (c == nullptr)
        return;
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(c + 8), 1, __ATOMIC_ACQ_REL) != 0)
        return;
    GB_VCALL(void(void*), c, 0x10)(c);
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(c + 0xc), 1, __ATOMIC_ACQ_REL) != 0)
        return;
    auto destroy = GB_VCALL(void(void*), c, 0x18);
    if (destroy == &sub_1400014a0)
        GB_VCALL(void(void*), c, 0x8)(c);
    else
        destroy(c);
}

}  // namespace

void VariantDB_Dtor(VariantDB365* self)
{
    self->vtable = GB_GP(void, 0x140c8d640);

    // DeleteAll: m_data
    if (self->data.begin != self->data.end) {
        for (HashNode365* n = FirstNode(&self->data); n != nullptr; n = NextNode(&self->data, n)) {
            void* v = n->value;
            if (v != nullptr) {
                sub_140622750(v);
                sub_140af1ff0(v, 0x48);
                n->value = nullptr;
            }
        }
        ClearBuckets(&self->data);
    }
    self->data.count = 0;

    // DeleteAll: m_functionData
    if (self->functionData.begin != self->functionData.end) {
        for (HashNode365* n = FirstNode(&self->functionData); n != nullptr;
             n = NextNode(&self->functionData, n)) {
            std::uint8_t* f = static_cast<std::uint8_t*>(n->value);
            if (f != nullptr) {
                std::uint8_t* c20 = GB_FIELD(std::uint8_t*, f, 0x20);
                GB_FIELD(char*, f, 0x10) = GB_G(char*, 0x140d08a80) + 0x10;
                ReleaseCount(c20);
                ReleaseCount(GB_FIELD(std::uint8_t*, f, 0x8));
                sub_140af1ff0(f, 0x28);
            }
        }
        ClearBuckets(&self->functionData);
    }
    self->functionData.count = 0;
    // ~hash_map(m_functionData)
    ClearBuckets(&self->functionData);
    if (self->functionData.begin != nullptr)
        sub_140af1ff0(self->functionData.begin,
                      static_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(self->functionData.cap) -
                                                 reinterpret_cast<std::uint8_t*>(self->functionData.begin)));
    // ~hash_map(m_data)
    ClearBuckets(&self->data);
    if (self->data.begin != nullptr)
        sub_140af1ff0(self->data.begin,
                      static_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(self->data.cap) -
                                                 reinterpret_cast<std::uint8_t*>(self->data.begin)));
}
GB_HOOK(0x1405d7700, proton::VariantDB_Dtor)

void VariantDB_DeletingDtor(VariantDB365* self)
{
    VariantDB_Dtor(self);
    sub_140af1ff0(self, 0x58);
}
GB_HOOK(0x1405d7b60, proton::VariantDB_DeletingDtor)

void VariantDB_DeleteVar(VariantDB365* self, const RawString* keyName)
{
    HashTable365* t = &self->data;
    if (t->begin == t->end)
        return;
    HashNode365* n = FirstNode(t);
    while (n != nullptr) {
        const std::uint64_t len = n->key.n;
        const bool match = len == keyName->n &&
                           (len == 0 || std::memcmp(n->key.p, keyName->p, len) == 0);
        if (!match) {
            n = NextNode(t, n);
            continue;
        }
        void* v = n->value;
        if (v != nullptr) {
            sub_140622750(v);
            sub_140af1ff0(v, 0x48);
        }
        HashNode365* nextInChain = n->next;
        HashNode365* next = NextNode(t, n);
        // erase(node)
        const std::uint64_t b = static_cast<std::uint64_t>(HashKey(n->key)) % BucketCount(t);
        HashNode365** slot = &t->begin[b];
        HashNode365* cur = *slot;
        if (cur != nullptr) {
            while (cur != n) {
                slot = &cur->next;
                cur = cur->next;
                if (cur == nullptr)
                    break;
            }
            if (cur == n) {
                *slot = nextInChain;
                FreeNode(n);
                --t->count;
            }
        }
        n = next;
    }
}
GB_HOOK(0x1405d7b90, proton::VariantDB_DeleteVar)

}  // namespace proton
