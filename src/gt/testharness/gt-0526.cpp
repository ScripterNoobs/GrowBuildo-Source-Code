// Batch gt-0526 (index 525), part 1: scope registry — create a child scope.
// Translated from out/base.exe disassembly cross-checked with Hex-Rays and
// the LSDA call-site table (catch(...) around both "alive" probes; the local
// std::function is destroyed when operator new throws).
// layout (registry, opaque, GB_FIELD):
//   +0x058 u64 budget limit           +0x0c8 std::function<bool()> alive probe
//   +0x3c8/+0x530/+0x548/+0x550/+0x590/+0x668/+0x698/+0x6f8 u64 usage counters
//   +0x438 u64 (counts 1 when non-zero) +0x5cc int32[4] (count lanes != -2)
//   +0x5f8 int32 state (1 = alive)
//   +0x758 std::map<u64, Scope> header (root +0x760, leftmost +0x768,
//          rightmost +0x770, size +0x778)  +0x780 u64 subtracted from usage
//   +0x790 int64 next scope id
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_525_types.hpp"

extern "C" {
void* sub_140af2030(std::uint64_t size);                               // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size) noexcept;              // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                               // __cxa_allocate_exception
void sub_140af2410(void* e) noexcept;                                  // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);        // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                       // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                        // ~invalid_argument
void sub_140aa9170(void* self, const char* msg);                       // std exception ctor(const char*)
void sub_140aa92d0(void* self);                                        // its destructor
[[noreturn]] void sub_140b99a80(const char* what);                     // std::__throw_out_of_range
gt::RbNodeBase* sub_140aec1b0(gt::RbNodeBase* x) noexcept;             // _Rb_tree_decrement
gt::RbNodeBase* sub_140aec260(gt::RbNodeBase* x) noexcept;             // _Rb_tree_increment
void sub_140aecde0(bool left, gt::RbNodeBase* z, gt::RbNodeBase* p,
                   gt::RbNodeBase* header) noexcept;                   // _Rb_tree_insert_and_rebalance
}

namespace gt::testharness {

namespace {

using gt::b525::ScopeNode;
using gt::b525::StdFunction;
using gt::b525::FnInvokeBool;

struct ExcGuard {
    void* e;
    ~ExcGuard()
    {
        if (e != nullptr) sub_140af2410(e);
    }
};

// Local std::function: destroyed through its manager (op 3) on scope exit.
struct FnGuard {
    StdFunction* f;
    ~FnGuard()
    {
        if (f->manager != nullptr) f->manager(f, f, 3);
    }
};

[[noreturn]] void ThrowParentDead()
{
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140ac6080(e, GB_GP(const char, 0x140ccf3e0));  // "parent scope is no longer alive"
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowBudget()
{
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa9170(e, GB_GP(const char, 0x140ccedba));  // "resource budget exceeded"
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a50), reinterpret_cast<void*>(&sub_140aa92d0));
}

inline ScopeNode* AsNode(gt::RbNodeBase* n) { return reinterpret_cast<ScopeNode*>(n); }

// bool(fn) && fn(), with any exception from the probe treated as false.
inline bool ProbeAlive(const StdFunction* f)
{
    bool ok;
    try {
        ok = reinterpret_cast<FnInvokeBool>(f->invoker)(f);
    } catch (...) {
        ok = false;
    }
    return ok;
}

// std::map<u64,...>::at lookup (lower_bound); nullptr when absent.
inline ScopeNode* MapFind(gt::RbNodeBase* header, std::uint64_t k)
{
    gt::RbNodeBase* y = header;
    gt::RbNodeBase* x = header->parent;
    while (x != nullptr) {
        if (AsNode(x)->key < k) {
            x = x->right;
        } else {
            y = x;
            x = x->left;
        }
    }
    if (y == header || k < AsNode(y)->key) return nullptr;
    return AsNode(y);
}

}  // namespace

// 0x1408fde90: register a new scope under `parent` (0 = top level) with the
// given liveness probe (moved in). Returns the new scope id.
std::uint64_t ScopeRegistryCreate(std::uint8_t* self, std::uint64_t parent, StdFunction* alive)
{
    // The registry itself must be alive, and so must every ancestor.
    bool ok = GB_FIELD(std::int32_t, self, 0x5f8) == 1;
    if (ok && GB_FIELD(gt::b525::FnManager, self, 0xd8) != nullptr)
        ok = ProbeAlive(reinterpret_cast<const StdFunction*>(self + 0xc8));
    if (!ok) ThrowParentDead();

    gt::RbNodeBase* const header = reinterpret_cast<gt::RbNodeBase*>(self + 0x758);
    for (std::uint64_t cur = parent; cur != 0;) {
        if (header->parent == nullptr) ThrowParentDead();
        ScopeNode* n = MapFind(header, cur);
        if (n == nullptr) ThrowParentDead();
        if (n->alive.manager != nullptr && !ProbeAlive(&n->alive)) ThrowParentDead();
        cur = n->parent;
    }

    const std::uint64_t id = GB_FIELD(std::uint64_t, self, 0x790);
    if (static_cast<std::int64_t>(id) < 0) ThrowBudget();
    const std::uint64_t map_size = GB_FIELD(std::uint64_t, self, 0x778);
    {
        const std::int32_t* lanes = reinterpret_cast<const std::int32_t*>(self + 0x5cc);
        std::uint64_t live = 0;
        for (int i = 0; i < 4; ++i) live += lanes[i] != -2 ? 1u : 0u;
        std::uint64_t used = GB_FIELD(std::uint64_t, self, 0x698) + GB_FIELD(std::uint64_t, self, 0x668)
                             + GB_FIELD(std::uint64_t, self, 0x6f8) + GB_FIELD(std::uint64_t, self, 0x590)
                             + GB_FIELD(std::uint64_t, self, 0x3c8) + GB_FIELD(std::uint64_t, self, 0x530)
                             + GB_FIELD(std::uint64_t, self, 0x548) + GB_FIELD(std::uint64_t, self, 0x550)
                             + map_size - GB_FIELD(std::uint64_t, self, 0x780)
                             + (GB_FIELD(std::uint64_t, self, 0x438) != 0 ? 1u : 0u) + live;
        if (used >= GB_FIELD(std::uint64_t, self, 0x58)) ThrowBudget();
    }

    ScopeNode* it;
    {
        // std::function move construction into a local.
        StdFunction fn;
        fn.storage[0] = nullptr;
        fn.storage[1] = nullptr;
        fn.manager = nullptr;
        fn.invoker = alive->invoker;
        if (alive->manager != nullptr) {
            fn.storage[0] = alive->storage[0];
            fn.storage[1] = alive->storage[1];
            fn.manager = alive->manager;
            alive->manager = nullptr;
            alive->invoker = nullptr;
        }
        FnGuard fg{&fn};

        // try_emplace(id, parent, std::move(fn)): lower_bound, then insert
        // with hint when the key is absent.
        gt::RbNodeBase* const root = header->parent;
        gt::RbNodeBase* pos = header;
        for (gt::RbNodeBase* x = root; x != nullptr;) {
            if (AsNode(x)->key < id) {
                x = x->right;
            } else {
                pos = x;
                x = x->left;
            }
        }
        if (pos != header && !(id < AsNode(pos)->key)) {
            it = AsNode(pos);
        } else {
            ScopeNode* z = static_cast<ScopeNode*>(sub_140af2030(0x70));
            z->key = id;
            z->parent = parent;
            z->alive.manager = nullptr;
            z->alive.invoker = fn.invoker;
            z->alive.storage[0] = nullptr;
            z->alive.storage[1] = nullptr;
            if (fn.manager != nullptr) {
                z->alive.storage[0] = fn.storage[0];
                z->alive.storage[1] = fn.storage[1];
                z->alive.manager = fn.manager;
                fn.manager = nullptr;
                fn.invoker = nullptr;
            }
            z->flag_50 = 0;
            z->next_sibling_68 = 0;
            z->first_child_58 = 0;
            z->prev_sibling_60 = 0;

            // _M_get_insert_hint_unique_pos(pos, id)
            gt::RbNodeBase* ins_x = nullptr;   // first
            gt::RbNodeBase* ins_p = nullptr;   // second (nullptr: key exists at ins_x)
            bool generic = false;
            if (pos == header) {
                if (map_size != 0 && AsNode(header->right)->key < id)
                    ins_p = header->right;
                else
                    generic = true;
            } else if (id < AsNode(pos)->key) {
                if (pos == header->left) {
                    ins_x = pos;
                    ins_p = pos;
                } else {
                    gt::RbNodeBase* before = sub_140aec1b0(pos);
                    if (AsNode(before)->key < id) {
                        if (before->right == nullptr) {
                            ins_p = before;
                        } else {
                            ins_x = pos;
                            ins_p = pos;
                        }
                    } else {
                        generic = true;
                    }
                }
            } else if (AsNode(pos)->key < id) {
                if (pos == header->right) {
                    ins_p = pos;
                } else {
                    gt::RbNodeBase* after = sub_140aec260(pos);
                    if (id < AsNode(after)->key) {
                        if (pos->right == nullptr) {
                            ins_p = pos;
                        } else {
                            ins_x = after;
                            ins_p = after;
                        }
                    } else {
                        generic = true;
                    }
                }
            } else {
                ins_x = pos;
            }
            if (generic) {
                // _M_get_insert_unique_pos(id)
                gt::RbNodeBase* y = header;
                bool comp = true;
                for (gt::RbNodeBase* x = root; x != nullptr;) {
                    y = x;
                    comp = id < AsNode(x)->key;
                    x = comp ? x->left : x->right;
                }
                gt::RbNodeBase* j = y;
                bool done = false;
                if (comp) {
                    if (j == header->left) {
                        ins_p = y;
                        done = true;
                    } else {
                        j = sub_140aec1b0(j);
                    }
                }
                if (!done) {
                    if (AsNode(j)->key < id)
                        ins_p = y;
                    else
                        ins_x = j;
                }
            }

            if (ins_p != nullptr) {
                const bool left = ins_x != nullptr || ins_p == header || id < AsNode(ins_p)->key;
                sub_140aecde0(left, &z->base, ins_p, header);
                ++GB_FIELD(std::uint64_t, self, 0x778);
                it = z;
            } else {
                // _M_drop_node
                if (z->alive.manager != nullptr) z->alive.manager(&z->alive, &z->alive, 3);
                sub_140af1ff0(z, 0x70);
                it = AsNode(ins_x);
            }
        }
    }

    if (parent != 0) {
        ScopeNode* p = MapFind(header, parent);
        if (p == nullptr) sub_140b99a80(GB_GP(const char, 0x140ccf400));  // "map::at"
        const std::uint64_t head = p->first_child_58;
        it->next_sibling_68 = head;
        if (head != 0) {
            ScopeNode* h = MapFind(header, head);
            if (h == nullptr) sub_140b99a80(GB_GP(const char, 0x140ccf400));  // "map::at"
            h->prev_sibling_60 = id;
        }
        p->first_child_58 = id;
    }
    ++GB_FIELD(std::uint64_t, self, 0x790);
    return id;
}

}  // namespace gt::testharness

GB_HOOK(0x1408fde90, gt::testharness::ScopeRegistryCreate)
