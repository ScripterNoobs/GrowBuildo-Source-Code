// Batch pr-0380 (batch index 379): Proton shared/Entity/Entity.cpp and
// EntityComponent.cpp destructors / child removal.
//
//   0x1405ed160  EntityComponent::~EntityComponent()          (RTTI vtable 0x140c8eba0 slot 0)
//   0x1405ed200  EntityComponent::~EntityComponent() deleting (slot 1, size 0x98)
//   0x1405f0550  Entity::~Entity()
//   0x1405f07a0  Entity::RemoveAllEntities()
//   0x1405f0840  Entity::RemoveEntityByAddress(pEnt)          (bDeleteAlso = true, constprop)
//   0x1405f08c0  Entity::OnDelete()                           (isra: VariantList dropped)
//   0x1405f0950  Entity::RemoveEntityByName(name, bRecursive)
//
// Translated from the disassembly; Hex-Rays and upstream Proton used as hints.
// The boost::signals2 parts inlined into ~Entity (signal::~signal, the
// sp_counted_base releases) are reproduced exactly; the out-of-line signal
// invocation stays the original call (0x1405efbc0).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_379_types.hpp"

extern "C" {
void sub_1405ece20(void* comp);                         // EntityComponent::OnRemove
void sub_1405d7700(void* db);                           // VariantDB::~VariantDB
void sub_1405ed160(void* comp);                         // EntityComponent::~EntityComponent
void sub_1405efbc0(void* sig_impl, void* ent);          // signal<void(Entity*)>::operator() (boost)
void sub_140ae6750(void* node);                         // _List_node_base::_M_unhook
void sub_1405f0550(void* ent);                          // Entity::~Entity
std::uint32_t sub_1405f0950(void* ent, const gt::enet::RawString* name, std::uint32_t recursive);
}

namespace proton {

using namespace b379;

namespace {

inline ListNode379* Head(ListHead379* h) { return reinterpret_cast<ListNode379*>(h); }

// list<T*>::_M_clear as inlined after the explicit loops (node size 0x18).
inline void FreeNodes(ListHead379* h) {
    ListNode379* n = h->next;
    while (n != Head(h)) {
        ListNode379* c = n;
        n = n->next;
        sub_140af1ff0(c, 0x18);
    }
}

// erase(node) + delete child, as inlined in the removal loops.
inline void EraseAndDelete(Entity379* owner, ListNode379* node, Entity379* child) {
    owner->children.size -= 1;
    sub_140ae6750(node);
    sub_140af1ff0(node, 0x18);
    if (child != nullptr) {
        sub_1405f0550(child);
        sub_140af1ff0(child, 0xf8);
    }
}

// for each child: erase + delete; then the inlined clear() of the empty list.
inline void DeleteAllChildren(Entity379* self) {
    ListHead379* ch = &self->children;
    ListNode379* n = ch->next;
    if (n != Head(ch)) {
        do {
            Entity379* child = static_cast<Entity379*>(n->value);
            ListNode379* cur = n;
            n = n->next;
            EraseAndDelete(self, cur, child);
        } while (n != Head(ch));
        FreeNodes(ch);
    }
}

}  // namespace

// 0x1405ed160
void EntityComponent_Destroy(EntityComponent379* self) {
    self->vtbl = GB_GP(char, 0x140c8eba0);
    if (self->parent == nullptr) sub_1405ece20(self);  // OnRemove()
    sub_1405d7700(self->shared_db);
    if (self->name.p != self->name.buf) sub_140af1ff0(self->name.p, self->name.cap + 1);
    SpRelease(self->tracked_pn);
}

// 0x1405ed200
void EntityComponent_DeletingDestroy(EntityComponent379* self) {
    sub_1405ed160(self);
    sub_140af1ff0(self, 0x98);
}

// 0x1405f0550
void Entity_Destroy(Entity379* self) {
    sub_1405efbc0(self->sig_on_removed_impl, self);  // m_sig_onRemoved(this)

    DeleteAllChildren(self);
    ListHead379* ch = &self->children;
    ListHead379* co = &self->components;
    ListNode379* n = co->next;
    ch->prev = Head(ch);
    ch->next = Head(ch);
    ch->size = 0;

    // RemoveAllComponents()
    if (n != Head(co)) {
        do {
            void* comp = n->value;
            GB_VCALL(void(void*), comp, 0x18)(comp);  // OnRemove()
            comp = n->value;
            if (comp != nullptr) GB_VCALL(void(void*), comp, 0x08)(comp);  // delete
            n = n->next;
        } while (n != Head(co));
        FreeNodes(co);
    }
    co->prev = Head(co);
    co->next = Head(co);
    co->size = 0;

    sub_1405d7700(self->shared_db);
    FreeNodes(co);  // ~list m_components
    FreeNodes(ch);  // ~list m_children
    if (self->name.p != self->name.buf) sub_140af1ff0(self->name.p, self->name.cap + 1);

    // ~signal<void(Entity*)>
    self->sig_on_removed_vtbl = GB_GP(char, 0x140c8ec38);
    SpRelease(self->sig_on_removed_pn);
    // ~trackable
    SpRelease(self->tracked_pn);
}

// 0x1405f07a0
void Entity_RemoveAllEntities(Entity379* self) {
    DeleteAllChildren(self);
    ListHead379* ch = &self->children;
    ch->prev = Head(ch);
    ch->next = Head(ch);
    ch->size = 0;
}

// 0x1405f0840
bool Entity_RemoveEntityByAddress(Entity379* self, Entity379* ent) {
    ListHead379* ch = &self->children;
    ListNode379* n = ch->next;
    if (n == Head(ch)) return false;
    while (n->value != ent) {
        n = n->next;
        if (Head(ch) == n) return false;
    }
    EraseAndDelete(self, n, ent);
    return true;
}

// 0x1405f08c0
void Entity_OnDelete(Entity379* self) {
    Entity379* parent = self->parent;
    if (parent != nullptr) {
        ListHead379* ch = &parent->children;
        ListNode379* n = ch->next;
        if (n == Head(ch)) return;
        while (self != n->value) {
            n = n->next;
            if (Head(ch) == n) return;
        }
        parent->children.size -= 1;
        sub_140ae6750(n);
        sub_140af1ff0(n, 0x18);
    }
    sub_1405f0550(self);
    sub_140af1ff0(self, 0xf8);
}

// 0x1405f0950 (bool kept as the full 32-bit register value like the original)
std::uint32_t Entity_RemoveEntityByName(Entity379* self, const RawString* name, std::uint32_t recursive) {
    ListHead379* ch = &self->children;
    ListNode379* it = ch->next;
    if (it == Head(ch)) return 0;

    if (static_cast<std::uint8_t>(recursive) == 0) {
        std::uint32_t removed = recursive;
        do {
            bool match;
            {
                Entity379* e = static_cast<Entity379*>(it->value);
                LStr copy;  // GetName() returns a copy
                CopyFrom(copy, e->name.p, e->name.n);
                match = copy.s.n == name->n &&
                        (copy.s.n == 0 || std::memcmp(copy.s.p, name->p, copy.s.n) == 0);
            }
            if (!match) {
                it = it->next;
            } else {
                Entity379* tmp = static_cast<Entity379*>(it->value);
                ListNode379* next = it->next;
                EraseAndDelete(self, it, tmp);
                it = next;
                removed = 1;
            }
        } while (Head(ch) != it);
        return removed;
    }

    std::uint32_t removed = 0;
    do {
        bool match;
        {
            Entity379* e = static_cast<Entity379*>(it->value);
            LStr copy;
            CopyFrom(copy, e->name.p, e->name.n);
            match = name->n == copy.s.n &&
                    (copy.s.n == 0 || std::memcmp(copy.s.p, name->p, copy.s.n) == 0);
        }
        if (!match) {
            std::uint32_t r = sub_1405f0950(it->value, name, 1);
            it = it->next;
            removed |= r;
        } else {
            Entity379* tmp = static_cast<Entity379*>(it->value);
            ListNode379* next = it->next;
            EraseAndDelete(self, it, tmp);
            it = next;
            removed = recursive;
        }
    } while (Head(ch) != it);
    return removed;
}

}  // namespace proton

GB_HOOK(0x1405ed160, proton::EntityComponent_Destroy)
GB_HOOK(0x1405ed200, proton::EntityComponent_DeletingDestroy)
GB_HOOK(0x1405f0550, proton::Entity_Destroy)
GB_HOOK(0x1405f07a0, proton::Entity_RemoveAllEntities)
GB_HOOK(0x1405f0840, proton::Entity_RemoveEntityByAddress)
GB_HOOK(0x1405f08c0, proton::Entity_OnDelete)
GB_HOOK(0x1405f0950, proton::Entity_RemoveEntityByName)
