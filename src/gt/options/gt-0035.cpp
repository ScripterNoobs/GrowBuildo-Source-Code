// Batch gt-0035 (batch index 34): container instantiations and small helpers
// of the options/settings area (std::map/set, std::vector, std::deque,
// boost::shared_ptr, std::function managers, the 0x115f0-byte singleton).
//
// Every std::_Rb_tree routine follows the libstdc++ algorithm exactly as the
// binary does (the _M_erase bodies are the compiler's 8-fold unrolled
// recursion; the call order of operator delete is identical to the plain
// recursive form used here).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>
#include <gt/types_options.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);      // operator delete(void*, size_t)
[[noreturn]] void sub_140b99a30(const char* what);    // std::__throw_length_error
void* sub_140aec1b0(void* node);                      // std::_Rb_tree_decrement
void* sub_140aec260(void* node);                      // std::_Rb_tree_increment
void sub_140aecde0(bool insert_left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
void sub_1400111d0(void* self);                       // singleton constructor (object 0x115f0)
void* sub_140008d50();                                // singleton getter (same object)
void sub_14009ef10(void* signal, void* arg);          // signal invocation (this batch)
void sub_14073e8b0(void* out, int kind, void* arg);
void sub_1405bd990(void* vec, void* pos, void* first, std::uint64_t n);
void sub_140001a90(void* counted);                    // boost sp_counted_base::release
void sub_1400014a0(void* counted);                    // sp_counted_base::destroy (default: delete this)
void sub_140ae6730(void* node, void* position);       // std::__detail::_List_node_base::_M_hook
void sub_1400888e0(void* body, void* lock);           // connection_body: nolock disconnect
void* sub_1400b2f90(void* list, void* group_key, void** it);  // grouped_list::erase (signal A)
void* sub_1400b2210(void* list, void* group_key, void** it);  // grouped_list::erase (signal B)
void sub_1400b3510(void* out, void* state, void* list);       // copy invocation_state (signal A)
void sub_1400b2790(void* out, void* state, void* list);       // copy invocation_state (signal B)
void sub_1400b2d50(void* out, void* slot, void* mutex_sp);    // create connection_body (signal A)
void sub_1400b5340(void* out, void* slot, void* mutex_sp);    // create connection_body (signal B)
void sub_1400bdbc0(void* map, void* entry);                   // group map insert (signal A)
void sub_1400bdc70(void* map, void* entry);                   // group map insert (signal B)
}

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* cs);

namespace gt::options {
namespace {

using gt::inventory::CxxString;

inline RbNodeBase* Hdr(RbTree* t) { return reinterpret_cast<RbNodeBase*>(&t->header); }
inline RbNodeBase* Root(RbTree* t) { return static_cast<RbNodeBase*>(t->header.parent); }
inline RbNodeBase* Leftmost(RbTree* t) { return static_cast<RbNodeBase*>(t->header.left); }
inline RbNodeBase* Rightmost(RbTree* t) { return static_cast<RbNodeBase*>(t->header.right); }
inline RbNodeBase* Dec(RbNodeBase* n) { return static_cast<RbNodeBase*>(sub_140aec1b0(n)); }
inline RbNodeBase* Inc(RbNodeBase* n) { return static_cast<RbNodeBase*>(sub_140aec260(n)); }

template <class K>
inline K KeyOf(const RbNodeBase* n) {
    return GB_FIELD(K, n, 0x20);
}

struct InsertPos {
    RbNodeBase* x;
    RbNodeBase* p;
};

// _Rb_tree::_M_get_insert_unique_pos
template <class K>
InsertPos GetInsertUniquePos(RbTree* t, K k) {
    RbNodeBase* x = Root(t);
    RbNodeBase* y = Hdr(t);
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < KeyOf<K>(x);
        x = comp ? x->left : x->right;
    }
    RbNodeBase* j = y;
    if (comp) {
        if (j == Leftmost(t))
            return {x, y};
        j = Dec(j);
    }
    if (KeyOf<K>(j) < k)
        return {x, y};
    return {j, nullptr};
}

// _Rb_tree::_M_get_insert_hint_unique_pos
template <class K>
InsertPos GetInsertHintUniquePos(RbTree* t, RbNodeBase* pos, K k) {
    if (pos == Hdr(t)) {
        if (t->header.node_count != 0 && KeyOf<K>(Rightmost(t)) < k)
            return {nullptr, Rightmost(t)};
        return GetInsertUniquePos<K>(t, k);
    }
    if (k < KeyOf<K>(pos)) {
        RbNodeBase* before = pos;
        if (pos == Leftmost(t))
            return {Leftmost(t), Leftmost(t)};
        before = Dec(pos);
        if (KeyOf<K>(before) < k) {
            if (before->right == nullptr)
                return {nullptr, before};
            return {pos, pos};
        }
        return GetInsertUniquePos<K>(t, k);
    }
    if (KeyOf<K>(pos) < k) {
        if (pos == Rightmost(t))
            return {nullptr, Rightmost(t)};
        RbNodeBase* after = Inc(pos);
        if (k < KeyOf<K>(after)) {
            if (pos->right == nullptr)
                return {nullptr, pos};
            return {after, after};
        }
        return GetInsertUniquePos<K>(t, k);
    }
    return {pos, nullptr};
}

// _Rb_tree::_M_insert_node
template <class K>
RbNodeBase* InsertNode(RbTree* t, InsertPos pos, RbNodeBase* z) {
    bool insert_left = pos.x != nullptr || pos.p == Hdr(t) || KeyOf<K>(z) < KeyOf<K>(pos.p);
    sub_140aecde0(insert_left, z, pos.p, Hdr(t));
    t->header.node_count += 1;
    return z;
}

// std::string destructor (_M_dispose with sized delete).
inline void DestroyString(CxxString* s) {
    if (s->ptr != s->buf)
        sub_140af1ff0(s->ptr, s->capacity + 1);
}

inline CxxString* StrAt(void* base, std::uint64_t off) {
    return reinterpret_cast<CxxString*>(static_cast<char*>(base) + off);
}

// _Rb_tree::_M_erase for nodes with a trivially destructible value.
template <std::uint64_t NodeSize>
void EraseTrivial(RbNodeBase* x) {
    while (x != nullptr) {
        EraseTrivial<NodeSize>(x->right);
        RbNodeBase* y = x->left;
        sub_140af1ff0(x, NodeSize);
        x = y;
    }
}

// The 0x115f0-byte singleton reached through the pointer slot whose address
// is stored at 0x140d04b70 (the slot is 0x140dec030).
inline char* SingletonInstance() {
    char* p = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (p == nullptr) {
        p = static_cast<char*>(sub_140af2030(0x115f0));
        try {
            sub_1400111d0(p);
        } catch (...) {
            sub_140af1ff0(p, 0x115f0);
            throw;
        }
        *GB_G(void**, 0x140d04b70) = p;
    }
    return p;
}

}  // namespace

// 0x14009c4a0: std::map<unsigned, std::string>::_M_emplace_hint_unique(hint,
// piecewise_construct, tuple<const unsigned&>, tuple<>) (node 0x48).
RbNodeBase* sub_14009c4a0(RbTree* t, RbNodeBase* hint, const std::uint32_t* const* key_tuple) {
    auto* z = static_cast<RbNodeBase*>(sub_140af2030(0x48));
    std::uint32_t k = **key_tuple;
    CxxString* s = StrAt(z, 0x28);
    s->buf[0] = 0;
    s->ptr = s->buf;
    GB_FIELD(std::uint32_t, z, 0x20) = k;
    s->length = 0;
    InsertPos pos = GetInsertHintUniquePos<std::uint32_t>(t, hint, k);
    if (pos.p != nullptr)
        return InsertNode<std::uint32_t>(t, pos, z);
    sub_140af1ff0(z, 0x48);
    return pos.x;
}

// 0x14009c7e0: std::vector<int32>::_M_assign_aux(first, last) (forward).
void sub_14009c7e0(RawVector<std::int32_t>* v, const std::int32_t* first, const std::int32_t* last) {
    char* start = reinterpret_cast<char*>(v->begin);
    std::uint64_t cap = static_cast<std::uint64_t>(reinterpret_cast<char*>(v->end_of_storage) - start);
    std::int64_t n = reinterpret_cast<const char*>(last) - reinterpret_cast<const char*>(first);
    if (cap < static_cast<std::uint64_t>(n)) {
        if (static_cast<std::uint64_t>(n) > 0x7ffffffffffffffcull)
            sub_140b99a30(GB_GP(const char, 0x140bc8090));  // "cannot create std::vector larger than max_size()"
        char* p = static_cast<char*>(sub_140af2030(static_cast<std::uint64_t>(n)));
        std::memcpy(p, first, static_cast<std::size_t>(n));
        if (start != nullptr)
            sub_140af1ff0(start, cap);
        v->begin = reinterpret_cast<std::int32_t*>(p);
        v->end = reinterpret_cast<std::int32_t*>(p + n);
        v->end_of_storage = reinterpret_cast<std::int32_t*>(p + n);
        return;
    }
    char* fin = reinterpret_cast<char*>(v->end);
    std::int64_t size = fin - start;
    if (static_cast<std::uint64_t>(size) >= static_cast<std::uint64_t>(n)) {
        char* new_end = start;
        if (n <= 4) {
            if (n == 4) {
                *reinterpret_cast<std::int32_t*>(start) = *first;
                new_end = start + 4;
            }
        } else {
            new_end = start + n;
            std::memmove(start, first, static_cast<std::size_t>(n));
            fin = reinterpret_cast<char*>(v->end);
        }
        if (new_end != fin)
            v->end = reinterpret_cast<std::int32_t*>(new_end);
        return;
    }
    const char* mid = reinterpret_cast<const char*>(first) + size;
    if (size <= 4) {
        if (size == 4)
            *reinterpret_cast<std::int32_t*>(start) = *first;
    } else {
        std::memmove(start, first, static_cast<std::size_t>(size));
        fin = reinterpret_cast<char*>(v->end);
    }
    std::int64_t rem = reinterpret_cast<const char*>(last) - mid;
    if (rem > 0)
        fin = static_cast<char*>(std::memcpy(fin, mid, static_cast<std::size_t>(rem))) + rem;
    v->end = reinterpret_cast<std::int32_t*>(fin);
}

// 0x14009c910 .. : std::_Rb_tree::_M_erase instantiations (trivial values).
void sub_14009c910(RbNodeBase* x) { EraseTrivial<0x30>(x); }
void sub_14009cac0(RbNodeBase* x) { EraseTrivial<0x30>(x); }

namespace {
constexpr std::uint64_t kMax4 = 0x1fffffffffffffffull;

inline std::uint64_t GrowLen4(std::int64_t bytes) {
    std::int64_t n = bytes >> 2;
    if (n == static_cast<std::int64_t>(kMax4))
        sub_140b99a30(GB_GP(const char, 0x140bc80db));  // "vector::_M_realloc_append"
    std::uint64_t len = static_cast<std::uint64_t>(n) + static_cast<std::uint64_t>(n != 0 ? n : 1);
    if (len > kMax4)
        len = kMax4;
    return len;
}
}  // namespace

// 0x14009cc70: std::vector<int32>::_M_realloc_append(const T&) (memcpy relocation).
void sub_14009cc70(RawVector<std::int32_t>* v, const std::int32_t* value) {
    char* old = reinterpret_cast<char*>(v->begin);
    std::int64_t bytes = reinterpret_cast<char*>(v->end) - old;
    std::uint64_t alloc = GrowLen4(bytes) * 4;
    char* p = static_cast<char*>(sub_140af2030(alloc));
    *reinterpret_cast<std::int32_t*>(p + bytes) = *value;
    if (bytes != 0)
        std::memcpy(p, old, static_cast<std::size_t>(bytes));
    char* fin = p + bytes + 4;
    if (old != nullptr)
        sub_140af1ff0(old, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->end_of_storage) - old));
    v->begin = reinterpret_cast<std::int32_t*>(p);
    v->end = reinterpret_cast<std::int32_t*>(fin);
    v->end_of_storage = reinterpret_cast<std::int32_t*>(p + alloc);
}

// 0x14009cd40: std::vector<int32>::_M_realloc_append(const T&) (element loop).
void sub_14009cd40(RawVector<std::int32_t>* v, const std::int32_t* value) {
    std::int32_t* finish = v->end;
    std::int32_t* old = v->begin;
    std::int64_t bytes = reinterpret_cast<char*>(finish) - reinterpret_cast<char*>(old);
    std::uint64_t alloc = GrowLen4(bytes) * 4;
    char* p = static_cast<char*>(sub_140af2030(alloc));
    *reinterpret_cast<std::int32_t*>(p + bytes) = *value;
    std::int32_t* d = reinterpret_cast<std::int32_t*>(p);
    if (old != finish) {
        std::int32_t* stop = reinterpret_cast<std::int32_t*>(p + bytes);
        const std::int32_t* s = old;
        do {
            *d++ = *s++;
        } while (d != stop);
    }
    std::int32_t* fin = d + 1;
    if (old != nullptr)
        sub_140af1ff0(old, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->end_of_storage) - reinterpret_cast<char*>(old)));
    v->begin = reinterpret_cast<std::int32_t*>(p);
    v->end = fin;
    v->end_of_storage = reinterpret_cast<std::int32_t*>(p + alloc);
}

// 0x14009ce50: std::vector<T>::operator=(vector&&) (move, frees the old buffer).
void sub_14009ce50(RawVector<char>* dst, RawVector<char>* src) {
    char* old = dst->begin;
    char* old_eos = dst->end_of_storage;
    dst->begin = src->begin;
    dst->end = src->end;
    dst->end_of_storage = src->end_of_storage;
    src->end_of_storage = nullptr;
    src->begin = nullptr;
    src->end = nullptr;
    if (old != nullptr)
        sub_140af1ff0(old, static_cast<std::uint64_t>(old_eos - old));
}

// 0x14009cea0: equal size and memcmp == 0 for two byte ranges.
bool sub_14009cea0(const char* first1, const char* last1, const char* first2, const char* last2) {
    std::int64_t n = last1 - first1;
    if (n != last2 - first2)
        return false;
    if (n == 0)
        return true;
    return std::memcmp(first1, first2, static_cast<std::size_t>(n)) == 0;
}

struct InsertResult {
    RbNodeBase* it;    // +0x00
    bool inserted;     // +0x08
};

// 0x14009cee0: std::set<int>::_M_insert_unique(const int&) (node 0x28).
InsertResult* sub_14009cee0(InsertResult* result, RbTree* t, const std::int32_t* value) {
    InsertPos pos = GetInsertUniquePos<std::int32_t>(t, *value);
    if (pos.p == nullptr) {
        result->it = pos.x;
        result->inserted = false;
        return result;
    }
    bool insert_left = pos.x != nullptr || pos.p == Hdr(t) || *value < KeyOf<std::int32_t>(pos.p);
    auto* z = static_cast<RbNodeBase*>(sub_140af2030(0x28));
    GB_FIELD(std::int32_t, z, 0x20) = *value;
    sub_140aecde0(insert_left, z, pos.p, Hdr(t));
    t->header.node_count += 1;
    result->it = z;
    result->inserted = true;
    return result;
}

void sub_14009d070(RbNodeBase* x) { EraseTrivial<0x78>(x); }

// 0x14009d220: deleting destructor of a 0xc0-byte object holding a
// std::deque<Elem30> at +0x18 (elements 0x30 bytes, std::string first;
// 10 per 0x1e0-byte node) and a std::string at +0x68.
void sub_14009d220(char* self) {
    DestroyString(StrAt(self, 0x68));
    char* last_s = GB_FIELD(char*, self, 0x38);
    char** node_f = GB_FIELD(char**, self, 0x60);
    char* cur_f = GB_FIELD(char*, self, 0x48);
    char* first_f = GB_FIELD(char*, self, 0x50);
    char** node_s = GB_FIELD(char**, self, 0x40);
    char* cur_s = GB_FIELD(char*, self, 0x28);
    for (char** n = node_s + 1; n < node_f; ++n) {
        char* e = *n;
        char* stop = e + 0x1e0;
        do {
            DestroyString(reinterpret_cast<CxxString*>(e));
            e += 0x30;
        } while (stop != e);
    }
    if (node_s != node_f) {
        for (char* e = cur_s; e != last_s; e += 0x30)
            DestroyString(reinterpret_cast<CxxString*>(e));
        for (char* e = first_f; e != cur_f; e += 0x30)
            DestroyString(reinterpret_cast<CxxString*>(e));
    } else {
        for (char* e = cur_s; e != cur_f; e += 0x30)
            DestroyString(reinterpret_cast<CxxString*>(e));
    }
    char** map = GB_FIELD(char**, self, 0x18);
    if (map != nullptr) {
        char** stop = GB_FIELD(char**, self, 0x60) + 1;
        for (char** n = GB_FIELD(char**, self, 0x40); n < stop; ++n)
            sub_140af1ff0(*n, 0x1e0);
        sub_140af1ff0(GB_FIELD(char**, self, 0x18), GB_FIELD(std::uint64_t, self, 0x20) * 8);
    }
    sub_140af1ff0(self, 0xc0);
}

void sub_14009d3c0(RbNodeBase* x) { EraseTrivial<0x30>(x); }
void sub_14009d570(RbNodeBase* x) { EraseTrivial<0x40>(x); }
void sub_14009d720(RbNodeBase* x) { EraseTrivial<0x28>(x); }
void sub_14009d8d0(RbNodeBase* x) { EraseTrivial<0x28>(x); }

// 0x14009da80: _M_erase for a map whose node (0x48) holds a std::string at +0x20.
void sub_14009da80(RbNodeBase* x) {
    while (x != nullptr) {
        sub_14009da80(x->right);
        RbNodeBase* y = x->left;
        DestroyString(StrAt(x, 0x20));
        sub_140af1ff0(x, 0x48);
        x = y;
    }
}

void sub_14009dd60(RbNodeBase* x) { EraseTrivial<0xe8>(x); }
void sub_14009df10(RbNodeBase* x) { EraseTrivial<0x30>(x); }
void sub_14009e0c0(RbNodeBase* x) { EraseTrivial<0x30>(x); }
void sub_14009e270(RbNodeBase* x) { EraseTrivial<0x28>(x); }
void sub_14009e2b0(RbNodeBase* x) { EraseTrivial<0x30>(x); }

// boost::shared_ptr<T> as {px, pn}.
struct BoostSharedPtr {
    void* px;    // +0x00
    void* pn;    // +0x08 (sp_counted_base*)
};

// 0x14009e460: boost::shared_ptr<M>::shared_ptr(M* p) for a 0x28-byte
// critical-section owner (sp_counted_impl_p<M>, vtable 0x140bc9f00).
void* sub_14009e460(BoostSharedPtr* self, void* p) {
    self->px = p;
    self->pn = nullptr;
    void** c;
    try {
        try {
            c = static_cast<void**>(sub_140af2030(0x18));
        } catch (...) {
            DeleteCriticalSection(p);
            sub_140af1ff0(p, 0x28);
            throw;
        }
    } catch (...) {
        if (self->pn != nullptr)
            sub_140001a90(self->pn);
        throw;
    }
    c[2] = p;
    GB_FIELD(std::uint64_t, c, 0x8) = 0x100000001ull;  // use_count = weak_count = 1
    c[0] = GB_GP(void, 0x140bc9f00);
    self->pn = c;
    return c;
}

namespace {
template <std::uint64_t Stride>
inline void FreeVectorStorage(RawVector<char>* v) {
    char* b = v->begin;
    if (b != nullptr)
        sub_140af1ff0(b, static_cast<std::uint64_t>(v->end_of_storage - b));
}
}  // namespace

// 0x14009e4f0: std::vector<E48>::~vector (E48: strings at +0x00 and +0x20).
void sub_14009e4f0(RawVector<char>* v) {
    char* fin = v->end;
    for (char* e = v->begin; fin != e; e += 0x48) {
        DestroyString(StrAt(e, 0x20));
        DestroyString(StrAt(e, 0x00));
    }
    FreeVectorStorage<0x48>(v);
}

// 0x14009e580: std::vector<E80>::~vector (strings at +0x08, +0x28, +0x48).
void sub_14009e580(RawVector<char>* v) {
    char* fin = v->end;
    for (char* e = v->begin; fin != e; e += 0x80) {
        DestroyString(StrAt(e, 0x48));
        DestroyString(StrAt(e, 0x28));
        DestroyString(StrAt(e, 0x08));
    }
    FreeVectorStorage<0x80>(v);
}

// 0x14009e620: std::vector<E70>::~vector (strings at +0x00, +0x20, +0x48).
void sub_14009e620(RawVector<char>* v) {
    char* fin = v->end;
    for (char* e = v->begin; fin != e; e += 0x70) {
        DestroyString(StrAt(e, 0x48));
        DestroyString(StrAt(e, 0x20));
        DestroyString(StrAt(e, 0x00));
    }
    FreeVectorStorage<0x70>(v);
}

// 0x14009f890: invokes the signal at (*owner)+0xdf0 with `arg`; then, when
// byte +0x10ea6 is set and +0xe628 == 6, builds a vector via 0x14073e8b0(2,
// arg) and inserts it into the vector at +0xeb40 at its end (+0xeb48).
void sub_14009f890(char** owner, void* arg) {
    sub_14009ef10(GB_FIELD(void*, *owner, 0xdf0), arg);
    char* obj = *owner;
    if (GB_FIELD(std::uint8_t, obj, 0x10ea6) == 0)
        return;
    if (GB_FIELD(std::int32_t, obj, 0xe628) != 6)
        return;
    RawVector<char> tmp;
    sub_14073e8b0(&tmp, 2, arg);
    char* b = tmp.begin;
    char* eos = tmp.end_of_storage;
    try {
        sub_1405bd990(obj + 0xeb40, GB_FIELD(void*, obj, 0xeb48), &tmp, 1);
    } catch (...) {
        if (b != nullptr)
            sub_140af1ff0(b, static_cast<std::uint64_t>(eos - b));
        throw;
    }
    if (b != nullptr)
        sub_140af1ff0(b, static_cast<std::uint64_t>(eos - b));
}

// ---------------------------------------------------------------------------
// 0x14009f950 / 0x14009fd40: boost::signals2 signal_impl::nolock_connect(lock,
// slot, at_back) for two signal types (identical code, different callees):
// copy-on-write / cleanup of the connection list, creation of the
// connection_body, push_back into the grouped list (back_ungrouped_slots
// group key {2, none}) and construction of the returned connection
// (weak_ptr to the body).
//
// state layout (signal_impl): +0x00 shared_ptr<invocation_state> {px, pn},
// +0x10 _garbage_collector_it, +0x18 shared_ptr<mutex>.  invocation_state px
// points at the grouped_list pointer; grouped_list: std::list sentinel at +0,
// size +0x10, std::map group map at +0x18 (header +0x20, root +0x28).
// connection_body: +0x18 bool connected, +0x20 slot*, +0x40 group key.
namespace {

enum class Tracked { kNone, kAlive, kExpired };

// connection_body::nolock_slot_expired() style scan of the tracked objects
// (vector of 0x18-byte variants: index 2 = foreign weak ptr, else weak_ptr).
inline Tracked ScanTracked(char* body) {
    char** vec = GB_FIELD(char**, body, 0x20);
    if (vec == nullptr)
        return Tracked::kNone;
    char* v = vec[0];
    if (v == vec[1])
        return Tracked::kNone;
    for (;;) {
        std::int32_t w = *reinterpret_cast<std::int32_t*>(v);
        std::int32_t idx = w ^ (w >> 31);
        bool expired;
        if (idx == 2) {
            void* f = GB_FIELD(void*, v, 0x8);
            expired = GB_VCALL(bool(void*), f, 0x18)(f);
        } else {
            char* pn = GB_FIELD(char*, v, 0x10);
            expired = pn == nullptr || GB_FIELD(std::int32_t, pn, 0x8) == 0;
        }
        if (expired)
            return Tracked::kExpired;
        v += 0x18;
        if (vec[1] == v)
            return Tracked::kAlive;
    }
}

inline char* ListOf(BoostSharedPtr* state) { return *static_cast<char**>(state->px); }

template <void* (*Erase)(void*, void*, void**), void (*CopyState)(void*, void*, void*),
          void (*CreateBody)(void*, void*, void*), void (*MapInsert)(void*, void*)>
BoostSharedPtr* NolockConnect(BoostSharedPtr* result, BoostSharedPtr* state, void* lock, void* slot) {
    char* gc;
    void* spn = state->pn;
    if (spn != nullptr && GB_FIELD(std::int32_t, spn, 0x8) == 1) {
        // nolock_cleanup_connections(lock, false, 2)
        char* end = ListOf(state);
        char* it = GB_FIELD(char*, state, 0x10);
        if (it == end) {
            it = *reinterpret_cast<char**>(end);
            if (it == end) {
                gc = it;
                goto store;
            }
        }
        {
            int count = 2;
            for (;;) {
                char* body = GB_FIELD(char*, it, 0x10);
                Tracked t = ScanTracked(body);
                if (t != Tracked::kNone) {
                    if (t == Tracked::kExpired && GB_FIELD(std::uint8_t, body, 0x18) != 0) {
                        GB_FIELD(std::uint8_t, body, 0x18) = 0;
                        sub_1400888e0(body, lock);
                    }
                    end = ListOf(state);
                    body = GB_FIELD(char*, it, 0x10);
                }
                if (GB_FIELD(std::uint8_t, body, 0x18) != 0) {
                    it = *reinterpret_cast<char**>(it);
                } else {
                    void* tmp = it;
                    it = static_cast<char*>(Erase(end, body + 0x40, &tmp));
                    end = ListOf(state);
                }
                if (it == end || count == 1)
                    break;
                count = 1;
            }
        }
        gc = it;
    } else {
        // create_new_connection_bodies + nolock_cleanup_connections_from(begin)
        BoostSharedPtr fresh;
        CopyState(&fresh, state->px, ListOf(state));
        void* old_pn = state->pn;
        *state = fresh;
        if (old_pn != nullptr)
            sub_140001a90(old_pn);
        char* end = ListOf(state);
        char* it = *reinterpret_cast<char**>(end);
        gc = end;
        while (it != end) {
            char* body = GB_FIELD(char*, it, 0x10);
            Tracked t = ScanTracked(body);
            if (t != Tracked::kNone) {
                if (t == Tracked::kExpired && GB_FIELD(std::uint8_t, body, 0x18) != 0) {
                    GB_FIELD(std::uint8_t, body, 0x18) = 0;
                    sub_1400888e0(body, lock);
                }
                end = ListOf(state);
                body = GB_FIELD(char*, it, 0x10);
            }
            if (GB_FIELD(std::uint8_t, body, 0x18) != 0) {
                it = *reinterpret_cast<char**>(it);
                gc = end;
            } else {
                void* tmp = it;
                it = static_cast<char*>(Erase(end, body + 0x40, &tmp));
                end = ListOf(state);
                gc = end;
            }
        }
    }
store:
    GB_FIELD(char*, state, 0x10) = gc;

    BoostSharedPtr nb;
    CreateBody(&nb, slot, reinterpret_cast<char*>(state) + 0x18);
    char* list = ListOf(state);
    char* bpx = static_cast<char*>(nb.px);
    void* bpn = nb.pn;
    try {
        void** node = static_cast<void**>(sub_140af2030(0x20));
        node[2] = bpx;
        node[3] = bpn;
        if (bpn != nullptr)
            __atomic_fetch_add(&GB_FIELD(std::int32_t, bpn, 0x8), 1, __ATOMIC_SEQ_CST);
        sub_140ae6730(node, list);
        GB_FIELD(std::uint64_t, list, 0x10) += 1;
        // group map lower_bound(back_ungrouped_slots == 2)
        auto* hdr = reinterpret_cast<RbNodeBase*>(list + 0x20);
        RbNodeBase* x = GB_FIELD(RbNodeBase*, list, 0x28);
        RbNodeBase* y = hdr;
        bool found = false;
        if (x != nullptr) {
            do {
                if (KeyOf<std::int32_t>(x) > 1) {
                    y = x;
                    x = x->left;
                } else {
                    x = x->right;
                }
            } while (x != nullptr);
            found = y != hdr && KeyOf<std::int32_t>(y) == 2;
        }
        if (!found) {
            struct {
                std::int32_t group;     // +0x00 slot_meta_group
                std::uint8_t has_name;  // +0x04 optional<int> initialized
                std::uint8_t pad_05[3];
                std::int32_t name;      // +0x08
                std::uint8_t pad_0c[4];
                void* it;               // +0x10 list iterator
            } entry;
            entry.group = 2;
            entry.has_name = 0;
            entry.name = 0;
            entry.it = node;
            MapInsert(list + 0x18, &entry);
        }
    } catch (...) {
        if (bpn != nullptr)
            sub_140001a90(bpn);
        throw;
    }
    GB_FIELD(std::int32_t, bpx, 0x40) = 2;
    GB_FIELD(std::uint8_t, bpx, 0x44) = 0;
    GB_FIELD(std::int32_t, bpx, 0x48) = 0;
    if (bpn == nullptr) {
        result->px = bpx;
        result->pn = nullptr;
        return result;
    }
    std::int32_t* weak = &GB_FIELD(std::int32_t, bpn, 0xc);
    __atomic_fetch_add(weak, 1, __ATOMIC_SEQ_CST);
    result->px = bpx;
    result->pn = bpn;
    __atomic_fetch_add(weak, 1, __ATOMIC_SEQ_CST);
    if (__atomic_sub_fetch(weak, 1, __ATOMIC_SEQ_CST) == 0) {
        auto destroy = GB_VCALL(void(void*), bpn, 0x18);
        if (destroy == &sub_1400014a0)
            GB_VCALL(void(void*), bpn, 0x8)(bpn);
        else
            destroy(bpn);
    }
    sub_140001a90(bpn);
    return result;
}

}  // namespace

BoostSharedPtr* sub_14009f950(BoostSharedPtr* result, BoostSharedPtr* state, void* lock, void* slot) {
    return NolockConnect<sub_1400b2f90, sub_1400b3510, sub_1400b2d50, sub_1400bdbc0>(result, state, lock, slot);
}

BoostSharedPtr* sub_14009fd40(BoostSharedPtr* result, BoostSharedPtr* state, void* lock, void* slot) {
    return NolockConnect<sub_1400b2210, sub_1400b2790, sub_1400b5340, sub_1400bdc70>(result, state, lock, slot);
}

// 0x1400a0720 / 0x1400a07b0: value +0x1cc when flag +0x1e4 is set, else
// +0x1d4, read from the object returned by 0x140008d50.
std::uint32_t sub_1400a0720() {
    char* s = SingletonInstance();
    if (GB_FIELD(std::uint8_t, s, 0x1e4) != 0)
        return GB_FIELD(std::uint32_t, static_cast<char*>(sub_140008d50()), 0x1cc);
    return GB_FIELD(std::uint32_t, static_cast<char*>(sub_140008d50()), 0x1d4);
}

std::uint32_t sub_1400a07b0() {
    char* s = SingletonInstance();
    if (GB_FIELD(std::uint8_t, s, 0x1e4) != 0)
        return GB_FIELD(std::uint32_t, static_cast<char*>(sub_140008d50()), 0x1cc);
    return GB_FIELD(std::uint32_t, static_cast<char*>(sub_140008d50()), 0x1d4);
}

// 0x1400a0840: same selection, read from the singleton itself.
std::uint32_t sub_1400a0840() {
    char* s = SingletonInstance();
    if (GB_FIELD(std::uint8_t, s, 0x1e4) != 0)
        return GB_FIELD(std::uint32_t, s, 0x1cc);
    return GB_FIELD(std::uint32_t, s, 0x1d4);
}

std::uint32_t sub_1400a08c0() { return GB_FIELD(std::uint32_t, SingletonInstance(), 0x1d4); }
std::uint32_t sub_1400a0930() { return GB_FIELD(std::uint32_t, SingletonInstance(), 0x1d4); }
void* sub_1400a09a0() { return SingletonInstance(); }

// 0x1400a0a20 / 0x1400a0a60 / 0x1400a0aa0: std::function _M_manager for
// locally stored empty functors (op 0 typeinfo, 1 functor ptr, 2 clone).
bool sub_1400a0a20(void** dest, void** src, int op) {
    if (op == 0)
        *dest = *GB_GP(void*, 0x140d07d70);
    else if (op == 1)
        *dest = src;
    else if (op == 2)
        *dest = *src;
    return false;
}

bool sub_1400a0a60(void** dest, void** src, int op) {
    if (op == 0)
        *dest = *GB_GP(void*, 0x140d07ba0);
    else if (op == 1)
        *dest = src;
    else if (op == 2)
        *dest = *src;
    return false;
}

bool sub_1400a0aa0(void** dest, void** src, int op) {
    if (op == 0)
        *dest = GB_GP(void, 0x140bccdb8);
    else if (op == 1)
        *dest = src;
    else if (op == 2)
        *dest = *src;
    return false;
}

}  // namespace gt::options

GB_HOOK(0x14009c4a0, gt::options::sub_14009c4a0)
GB_HOOK(0x14009c7e0, gt::options::sub_14009c7e0)
GB_HOOK(0x14009c910, gt::options::sub_14009c910)
GB_HOOK(0x14009cac0, gt::options::sub_14009cac0)
GB_HOOK(0x14009cc70, gt::options::sub_14009cc70)
GB_HOOK(0x14009cd40, gt::options::sub_14009cd40)
GB_HOOK(0x14009ce50, gt::options::sub_14009ce50)
GB_HOOK(0x14009cea0, gt::options::sub_14009cea0)
GB_HOOK(0x14009cee0, gt::options::sub_14009cee0)
GB_HOOK(0x14009d070, gt::options::sub_14009d070)
GB_HOOK(0x14009d220, gt::options::sub_14009d220)
GB_HOOK(0x14009d3c0, gt::options::sub_14009d3c0)
GB_HOOK(0x14009d570, gt::options::sub_14009d570)
GB_HOOK(0x14009d720, gt::options::sub_14009d720)
GB_HOOK(0x14009d8d0, gt::options::sub_14009d8d0)
GB_HOOK(0x14009da80, gt::options::sub_14009da80)
GB_HOOK(0x14009dd60, gt::options::sub_14009dd60)
GB_HOOK(0x14009df10, gt::options::sub_14009df10)
GB_HOOK(0x14009e0c0, gt::options::sub_14009e0c0)
GB_HOOK(0x14009e270, gt::options::sub_14009e270)
GB_HOOK(0x14009e2b0, gt::options::sub_14009e2b0)
GB_HOOK(0x14009e460, gt::options::sub_14009e460)
GB_HOOK(0x14009e4f0, gt::options::sub_14009e4f0)
GB_HOOK(0x14009e580, gt::options::sub_14009e580)
GB_HOOK(0x14009e620, gt::options::sub_14009e620)
GB_HOOK(0x14009f890, gt::options::sub_14009f890)
GB_HOOK(0x14009f950, gt::options::sub_14009f950)
GB_HOOK(0x14009fd40, gt::options::sub_14009fd40)
GB_HOOK(0x1400a0720, gt::options::sub_1400a0720)
GB_HOOK(0x1400a07b0, gt::options::sub_1400a07b0)
GB_HOOK(0x1400a0840, gt::options::sub_1400a0840)
GB_HOOK(0x1400a08c0, gt::options::sub_1400a08c0)
GB_HOOK(0x1400a0930, gt::options::sub_1400a0930)
GB_HOOK(0x1400a09a0, gt::options::sub_1400a09a0)
GB_HOOK(0x1400a0a20, gt::options::sub_1400a0a20)
GB_HOOK(0x1400a0a60, gt::options::sub_1400a0a60)
GB_HOOK(0x1400a0aa0, gt::options::sub_1400a0aa0)
