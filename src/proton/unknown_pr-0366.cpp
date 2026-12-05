// Batch pr-0366 (index 365), Proton SDK functions whose upstream file could
// not be identified (checked against rebuild-asm/text/chunks/1405d0ce0.asm).
//
//  * 0x1405d7ec0 / 0x1405d8150  destructor / deleting destructor (size 0x38)
//                 of an object (vtable 0x140c8d4b8) owning two std::list<Entry*>
//                 at +0x08 and +0x20. Entry is 0x310 bytes: boost shared count
//                 at +0x08, nine 0x48-byte Variants at +0x30, key at +0x2c0,
//                 std::strings at +0x2c8 and +0x2e8.
//  * 0x1405d8180  remove every entry whose +0x2c0 key equals `key`
//  * 0x1405d8400  pop entries from the list fronts while the lazily created
//                 global (0x140d04b70 -> object of 0x115f0 bytes) allows it
//                 (limits at +0x1cc / +0x1d4 against the entry's +0x2c)
//  * 0x1405d8dd0, 0x1405d8de0, 0x1405d8df0, 0x1405d8e00  empty functions
//  * 0x1405d8ff0 / 0x1405d9090  destructor / deleting destructor (size 0x78)
//                 of an object (vtable *0x140d07e40 + 0x10) with a std::deque
//                 (map +0x28, map size +0x30, start node +0x50, finish node
//                 +0x70, 0x200-byte nodes) and a std::vector at +0x10
//  * 0x1405d9130, 0x1405d9160  atexit destructors of global std::strings
//  * 0x1405d9190  atexit destructor of a global std::vector (via 0x140d093b0)
//  * 0x1405d91c0, 0x1405d9590, 0x1405d95a0  deleting destructors of trivial
//                 objects (sizes 8, 0x18, 0x18)
//  * 0x1405d91d0  std::_Rb_tree<std::string, pair<const string, vector<..>>>::_M_erase
//                 (node 0x68; GCC unrolled the recursion, written as the loop)
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../include_pending/batch_365_types.hpp"

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);         // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                 // operator new(size_t)
void sub_140ae6750(void* node);                          // std::__detail::_List_node_base::_M_unhook
std::uint64_t sub_140622750(void* v);                    // Variant::~Variant
void sub_1400014a0(void* ctrl);                          // sp_counted_base::destroy (default)
void sub_140001a90(void* ctrl);                          // sp_counted_base::release
void sub_140001ae0(void* ctrl);                          // sp_counted_base::weak_release
void sub_1400111d0(void* obj);                           // constructor of the 0x115f0-byte global
void sub_1405d03e0(void* entry);                         // entry unload
void sub_1405d91d0(void* node);                          // _M_erase (this function, recursion)
}

namespace proton {

namespace {

inline std::uint64_t& ListSize8(EntryLists365* s) { return GB_FIELD(std::uint64_t, s, 0x18); }
inline std::uint64_t& ListSize20(EntryLists365* s) { return GB_FIELD(std::uint64_t, s, 0x30); }

// strings at +0x2e8 / +0x2c8, then Variants +0x270 .. +0x30 (reverse)
inline void DestroyEntryMembers(std::uint8_t* e)
{
    RawString* s2e8 = &GB_FIELD(RawString, e, 0x2e8);
    if (s2e8->p != s2e8->buf)
        sub_140af1ff0(s2e8->p, s2e8->cap + 1);
    RawString* s2c8 = &GB_FIELD(RawString, e, 0x2c8);
    if (s2c8->p != s2c8->buf)
        sub_140af1ff0(s2c8->p, s2c8->cap + 1);
    for (std::uint8_t* v = e + 0x270; v != e + 0x30; v -= 0x48)
        sub_140622750(v);
    sub_140622750(e + 0x30);
}

// boost::detail::sp_counted_base::release(), inlined form
inline void ReleaseCountInline(std::uint8_t* c)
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

inline void DeleteEntryInline(std::uint8_t* e)
{
    DestroyEntryMembers(e);
    ReleaseCountInline(GB_FIELD(std::uint8_t*, e, 0x8));
    sub_140af1ff0(e, 0x310);
}

// lazily create the global object held behind refptr 0x140d04b70
inline std::uint8_t* CreateLimitObject(std::uint8_t** slot)
{
    std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(0x115f0));
    struct Guard {
        std::uint8_t* p;
        bool armed;
        ~Guard() { if (armed) sub_140af1ff0(p, 0x115f0); }
    } guard{p, true};
    sub_1400111d0(p);
    guard.armed = false;
    *slot = p;
    return p;
}

}  // namespace

void EntryLists_Dtor(EntryLists365* self)
{
    self->vtable = GB_GP(void, 0x140c8d4b8);
    ListNode365* h20 = &self->head20;
    ListNode365* n;
    while ((n = h20->next) != h20) {
        std::uint8_t* e = n->data;
        --ListSize20(self);
        sub_140ae6750(n);
        sub_140af1ff0(n, 0x18);
        if (e != nullptr)
            DeleteEntryInline(e);
    }
    ListNode365* h8 = &self->head8;
    while ((n = h8->next) != h8) {
        std::uint8_t* e = n->data;
        --ListSize8(self);
        sub_140ae6750(n);
        sub_140af1ff0(n, 0x18);
        if (e != nullptr)
            DeleteEntryInline(e);
    }
    n = h20->next;
    if (n != h20) {
        do {
            ListNode365* c = n;
            n = n->next;
            sub_140af1ff0(c, 0x18);
        } while (n != h20);
        for (n = h8->next; n != h8;) {
            ListNode365* c = n;
            n = n->next;
            sub_140af1ff0(c, 0x18);
        }
    }
}
GB_HOOK(0x1405d7ec0, proton::EntryLists_Dtor)

void EntryLists_DeletingDtor(EntryLists365* self)
{
    EntryLists_Dtor(self);
    sub_140af1ff0(self, 0x38);
}
GB_HOOK(0x1405d8150, proton::EntryLists_DeletingDtor)

void EntryLists_RemoveByKey(EntryLists365* self, std::int64_t key)
{
    ListNode365* h8 = &self->head8;
    for (ListNode365* n = h8->next; n != h8;) {
        std::uint8_t* e = n->data;
        if (key == GB_FIELD(std::int64_t, e, 0x2c0)) {
            DeleteEntryInline(e);
            ListNode365* next = n->next;
            --ListSize8(self);
            sub_140ae6750(n);
            sub_140af1ff0(n, 0x18);
            n = next;
        } else {
            n = n->next;
        }
    }
    ListNode365* h20 = &self->head20;
    for (ListNode365* n = h20->next; n != h20;) {
        std::uint8_t* e = n->data;
        if (key == GB_FIELD(std::int64_t, e, 0x2c0)) {
            DeleteEntryInline(e);
            ListNode365* next = n->next;
            --ListSize20(self);
            sub_140ae6750(n);
            sub_140af1ff0(n, 0x18);
            n = next;
        } else {
            n = n->next;
        }
    }
}
GB_HOOK(0x1405d8180, proton::EntryLists_RemoveByKey)

void EntryLists_Purge(EntryLists365* self)
{
    std::uint8_t** slot = GB_G(std::uint8_t**, 0x140d04b70);

    ListNode365* h20 = &self->head20;
    for (;;) {
        ListNode365* n = h20->next;
        if (n == h20)
            break;
        std::uint8_t* e = n->data;
        const std::uint32_t need = GB_FIELD(std::uint32_t, e, 0x2c);
        std::uint8_t* lim = *slot;
        if (lim != nullptr) {
            if (GB_FIELD(std::uint32_t, lim, 0x1cc) < need)
                break;
        } else {
            lim = CreateLimitObject(slot);
            if (GB_FIELD(std::uint32_t, lim, 0x1cc) < need)
                break;
            n = h20->next;
            e = n->data;
        }
        --ListSize20(self);
        sub_140ae6750(n);
        sub_140af1ff0(n, 0x18);
        sub_1405d03e0(e);
        if (e == nullptr)   // only tested on the path that created the object
            continue;
        DestroyEntryMembers(e);
        std::uint8_t* c = GB_FIELD(std::uint8_t*, e, 0x8);
        if (c != nullptr)
            sub_140001a90(c);
        sub_140af1ff0(e, 0x310);
    }

    ListNode365* h8 = &self->head8;
    for (;;) {
        ListNode365* n = h8->next;
        if (n == h8)
            return;
        std::uint8_t* e = n->data;
        const std::uint32_t need = GB_FIELD(std::uint32_t, e, 0x2c);
        std::uint8_t* lim = *slot;
        if (lim != nullptr) {
            if (GB_FIELD(std::uint32_t, lim, 0x1d4) < need)
                return;
        } else {
            lim = CreateLimitObject(slot);
            if (GB_FIELD(std::uint32_t, lim, 0x1d4) < need)
                return;
            n = h8->next;
            e = n->data;
        }
        --ListSize8(self);
        sub_140ae6750(n);
        sub_140af1ff0(n, 0x18);
        sub_1405d03e0(e);
        if (e == nullptr)
            continue;
        DestroyEntryMembers(e);
        std::uint8_t* c = GB_FIELD(std::uint8_t*, e, 0x8);
        if (c != nullptr &&
            __atomic_sub_fetch(reinterpret_cast<std::int32_t*>(c + 8), 1, __ATOMIC_ACQ_REL) == 0) {
            GB_VCALL(void(void*), c, 0x10)(c);
            sub_140001ae0(c);
        }
        sub_140af1ff0(e, 0x310);
    }
}
GB_HOOK(0x1405d8400, proton::EntryLists_Purge)

// 0x1405d8dd0..0x1405d8e00: 1-byte `ret` entries; too small to patch, kept unhooked.
// 0x1405d8dd0..0x1405d8e00: 1-byte `ret` entries, too small to patch: kept unhooked.
void sub_1405d8dd0() {}
void sub_1405d8de0() {}
void sub_1405d8df0() {}
void sub_1405d8e00() {}

namespace {
inline void DequeOwnerDestroyMembers(std::uint8_t* self)
{
    GB_FIELD(char*, self, 0) = GB_G(char*, 0x140d07e40) + 0x10;
    void** map = GB_FIELD(void**, self, 0x28);
    if (map != nullptr) {
        void** cur = GB_FIELD(void**, self, 0x50);
        void** last = GB_FIELD(void**, self, 0x70) + 1;
        while (cur < last) {
            void* node = *cur;
            ++cur;
            sub_140af1ff0(node, 0x200);
        }
        sub_140af1ff0(GB_FIELD(void*, self, 0x28), GB_FIELD(std::uint64_t, self, 0x30) * 8);
    }
    std::uint8_t* vb = GB_FIELD(std::uint8_t*, self, 0x10);
    if (vb != nullptr)
        sub_140af1ff0(vb, static_cast<std::uint64_t>(GB_FIELD(std::uint8_t*, self, 0x20) - vb));
}
}  // namespace

void sub_1405d8ff0(std::uint8_t* self)
{
    DequeOwnerDestroyMembers(self);
}
GB_HOOK(0x1405d8ff0, proton::sub_1405d8ff0)

void sub_1405d9090(std::uint8_t* self)
{
    DequeOwnerDestroyMembers(self);
    sub_140af1ff0(self, 0x78);
}
GB_HOOK(0x1405d9090, proton::sub_1405d9090)

void sub_1405d9130()
{
    char* p = GB_G(char*, 0x140df0c20);
    if (p != GB_GP(char, 0x140df0c30))
        sub_140af1ff0(p, GB_G(std::uint64_t, 0x140df0c30) + 1);
}
GB_HOOK(0x1405d9130, proton::sub_1405d9130)

void sub_1405d9160()
{
    char* p = GB_G(char*, 0x140df0c00);
    if (p != GB_GP(char, 0x140df0c10))
        sub_140af1ff0(p, GB_G(std::uint64_t, 0x140df0c10) + 1);
}
GB_HOOK(0x1405d9160, proton::sub_1405d9160)

void sub_1405d9190()
{
    std::uint8_t** vec = GB_G(std::uint8_t**, 0x140d093b0);
    std::uint8_t* b = vec[0];
    if (b != nullptr)
        sub_140af1ff0(b, static_cast<std::uint64_t>(vec[2] - b));
}
GB_HOOK(0x1405d9190, proton::sub_1405d9190)

void sub_1405d91c0(void* self)
{
    sub_140af1ff0(self, 8);
}
GB_HOOK(0x1405d91c0, proton::sub_1405d91c0)

void RbTree_Erase(std::uint8_t* x)
{
    while (x != nullptr) {
        sub_1405d91d0(GB_FIELD(void*, x, 0x18));       // _M_erase(_S_right(x))
        std::uint8_t* left = GB_FIELD(std::uint8_t*, x, 0x10);
        std::uint8_t* vb = GB_FIELD(std::uint8_t*, x, 0x40);
        if (vb != nullptr)
            sub_140af1ff0(vb, static_cast<std::uint64_t>(GB_FIELD(std::uint8_t*, x, 0x50) - vb));
        RawString* key = &GB_FIELD(RawString, x, 0x20);
        if (key->p != key->buf)
            sub_140af1ff0(key->p, key->cap + 1);
        sub_140af1ff0(x, 0x68);
        x = left;
    }
}
GB_HOOK(0x1405d91d0, proton::RbTree_Erase)

void sub_1405d9590(void* self)
{
    sub_140af1ff0(self, 0x18);
}
GB_HOOK(0x1405d9590, proton::sub_1405d9590)

void sub_1405d95a0(void* self)
{
    sub_140af1ff0(self, 0x18);
}
GB_HOOK(0x1405d95a0, proton::sub_1405d95a0)

}  // namespace proton
