// Batch gt-0257 (batches.json index 256): helpers around NativeStoreMenu
// (boost::function managers for its bound callbacks, deque/set/vector
// template instantiations, small wrappers).  Translated 1:1 from
// text/chunks/14039b1d0.asm; the large UI builders / vector instantiations of
// this batch are in NativeStoreMenu_gt-0257_ui.cpp.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_platform.hpp>

extern "C" {
bool sub_140a847f0(const void* a, const void* b);                // std::type_info::operator==
void sub_140aecde0(bool insert_left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
void* sub_140aec1b0(void* node);                                  // _Rb_tree_decrement
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // basic_string::_M_create
void sub_140acf650(void* str);                                    // basic_string::_M_dispose
void sub_1405ed160(void* self);                                   // base destructor
std::int64_t sub_1405f3840(void* entity, int recursive, float alpha, std::uint32_t ms);  // fade
char* sub_140008d50();                                            // App singleton
void* sub_1405d58c0(void* rm, void* name, int flag);              // resource manager: surface by name
void* sub_140305160(const char* fmt, ...);                        // error log
void* sub_14079a370(void* out_str, float value);                  // money format -> std::string
void* sub_140396bd0(void* dst, const void* src);                  // copy-construct (0xc0-byte tail)
void sub_140003fa0(void* obj);                                    // destructor of that tail
void sub_1400ab140(void* fn_tmp, void* fn_dst);                   // boost::function swap/assign
void sub_140088600(void* tracked_vec, void* variant);             // tracked-object push_back
void sub_140088570(void* variant);                                // tracked-object variant destructor
void sub_140078310(void* tracked_vec);                            // tracked-object vector destructor
void sub_140001ae0(void* counted);                                // sp_counted_base::weak_release
void sub_1400ab650(void* elem);                                   // destructor of a 0x70-byte element
}

namespace gt::inventory {

namespace {

inline void StoreTypeInfo(std::uint64_t* out, const void* ti) {
    auto* t = reinterpret_cast<::gt::platform::BoostFunctionTypeInfo*>(out);
    t->type = ti;
    t->const_q = 0;
    t->volatile_q = 0;
}

// boost::function manager for a 24-byte functor stored in place (bind_t of a
// member function pointer + object pointer); destroy is a no-op.
inline void InPlace24Manager(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op,
                             const void* ti) {
    if (op != 4) {
        if (op <= 1) {
            out[0] = in[0];
            out[1] = in[1];
            out[2] = in[2];
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            bool eq = sub_140a847f0(reinterpret_cast<const void*>(out[0]), ti);
            out[0] = eq ? reinterpret_cast<std::uint64_t>(in) : 0;
            return;
        }
    }
    StoreTypeInfo(out, ti);
}

}  // namespace

// 0x14039fea0: trivial manager-like function (op 0 -> store type pointer,
// op 1 -> store argument), always returns 0.
std::int64_t Manager_14039fea0(void** out, void* value, std::int32_t op) {
    if (op == 0) {
        *out = GB_GP(char, 0x140c37220);
        return 0;
    }
    if (op == 1) *out = value;
    return 0;
}

// 0x14039ff70 / 0x14039ff80: sized operator delete(p, 0x168).
void Delete168_14039ff70(void* p) { ::operator delete(p, std::size_t{0x168}); }
void Delete168_14039ff80(void* p) { ::operator delete(p, std::size_t{0x168}); }

// 0x14039ff90: std::function<std::string(float)> invoker for the money
// formatter: result = sub_14079a370(*value).
void* MoneyInvoker_14039ff90(void* result, const void* /*functor*/, const float* value) {
    sub_14079a370(result, *value);
    return result;
}

// 0x14039ffb0: manager of bind_t<void, mf1<void, NativeStoreMenu, VariantList*>, ...>.
void Manager_14039ffb0(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    InPlace24Manager(in, out, op, GB_GP(char, 0x140c37210));
}

// 0x1403a0040: manager of the heap-stored 32-byte lambda in
// NativeStoreMenu::SetLuaLayout(...)::{lambda #1}::operator()::{lambda(VariantList*) #1}.
void Manager_1403a0040(std::uint64_t* in, std::uint64_t* out, std::int32_t op) {
    const void* ti = GB_GP(char, 0x140c371f0);
    if (op == 4) {
        StoreTypeInfo(out, ti);
        return;
    }
    if (op == 0) {
        const std::uint64_t* src = reinterpret_cast<const std::uint64_t*>(in[0]);
        auto* p = static_cast<std::uint64_t*>(::operator new(std::size_t{0x20}));
        p[0] = src[0];
        p[1] = src[1];
        p[2] = src[2];
        p[3] = src[3];
        out[0] = reinterpret_cast<std::uint64_t>(p);
        return;
    }
    if (op == 1) {
        out[0] = in[0];
        in[0] = 0;
        return;
    }
    if (op == 2) {
        if (out[0] != 0) ::operator delete(reinterpret_cast<void*>(out[0]), std::size_t{0x20});
        out[0] = 0;
        return;
    }
    if (op == 3) {
        if (sub_140a847f0(reinterpret_cast<const void*>(out[0]), ti)) {
            out[0] = in[0];
            return;
        }
        out[0] = 0;
        return;
    }
    StoreTypeInfo(out, ti);
}

// 0x1403a0140 / 0x1403a01d0 / 0x1403a0260: in-place 24-byte functor managers.
void Manager_1403a0140(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    InPlace24Manager(in, out, op, GB_GP(char, 0x140c37190));
}
void Manager_1403a01d0(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    InPlace24Manager(in, out, op, GB_GP(char, 0x140c37180));
}
void Manager_1403a0260(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    InPlace24Manager(in, out, op, GB_GP(char, 0x140c37170));
}

// 0x1403a02f0: manager of a heap-stored 0xd8-byte functor (3 qwords + a
// 0xc0-byte member with its own copy constructor / destructor).
void Manager_1403a02f0(std::uint64_t* in, std::uint64_t* out, std::int32_t op) {
    const void* ti = GB_GP(char, 0x140c37200);
    if (op == 4) {
        StoreTypeInfo(out, ti);
        return;
    }
    if (op == 0) {
        auto* src = reinterpret_cast<std::uint64_t*>(in[0]);
        auto* p = static_cast<std::uint64_t*>(::operator new(std::size_t{0xd8}));
        struct Guard {
            void* p;
            ~Guard() { if (p) ::operator delete(p, std::size_t{0xd8}); }
        } g{p};
        p[0] = src[0];
        p[1] = src[1];
        p[2] = src[2];
        sub_140396bd0(p + 3, src + 3);
        g.p = nullptr;
        out[0] = reinterpret_cast<std::uint64_t>(p);
        return;
    }
    if (op == 1) {
        out[0] = in[0];
        in[0] = 0;
        return;
    }
    if (op == 2) {
        auto* p = reinterpret_cast<char*>(out[0]);
        if (p != nullptr) {
            sub_140003fa0(p + 0x18);
            ::operator delete(p, std::size_t{0xd8});
        }
        out[0] = 0;
        return;
    }
    if (op == 3) {
        if (sub_140a847f0(reinterpret_cast<const void*>(out[0]), ti)) {
            out[0] = in[0];
            return;
        }
        out[0] = 0;
        return;
    }
    StoreTypeInfo(out, ti);
}

// 0x1403a0440: destructor (vtable 0x140c371d0, then base destructor).
void Dtor_1403a0440(void* self) {
    *static_cast<void**>(self) = GB_GP(char, 0x140c371d0);
    sub_1405ed160(self);
}

// 0x1403a0450: deleting destructor (object size 0xe0).
void DeletingDtor_1403a0450(void* self) {
    *static_cast<void**>(self) = GB_GP(char, 0x140c371d0);
    sub_1405ed160(self);
    ::operator delete(self, std::size_t{0xe0});
}

// 0x1403a0480 / 0x1403a04a0: fade the entity at +0x38 (100 ms / 1000 ms).
std::int64_t Fade_1403a0480(void* self) {
    return sub_1405f3840(GB_FIELD(void*, self, 0x38), 0, GB_G(float, 0x140c37268), 100);
}
std::int64_t Fade_1403a04a0(void* self) {
    return sub_1405f3840(GB_FIELD(void*, self, 0x38), 0, GB_G(float, 0x140c3726c), 1000);
}

// 0x1403a04c0: look up the surface named by the string at arg+0x20 and set
// up its frame/scale fields; log an error when it is missing.
void* LoadSurface_1403a04c0(void* self, char* arg) {
    char* app = sub_140008d50();
    char* surf = static_cast<char*>(sub_1405d58c0(app + 0x810, arg + 0x20, 1));
    GB_FIELD(char*, self, 0xd0) = surf;
    if (surf == nullptr) return sub_140305160(GB_GP(const char, 0x140c368e0));
    std::int32_t w = GB_FIELD(std::int32_t, surf, 0x24);
    std::int32_t h = GB_FIELD(std::int32_t, surf, 0x28);
    GB_FIELD(std::uint64_t, surf, 0x74) = 0x200000001ull;
    GB_FIELD(float, surf, 0x7c) = static_cast<float>(w);
    GB_FIELD(float, surf, 0x80) = static_cast<float>(h / 2);
    return surf;
}

// 0x1403a0e60: boost::signals2 slot construction from a 24-byte bind_t:
// stores the functor into the boost::function at +0x18 and tracks the
// object behind functor[2] (weak reference) in the vector at +0x00.
void SlotCtor_1403a0e60(std::uint64_t* slot, const std::uint64_t* f) {
    slot[0] = 0;
    slot[1] = 0;
    slot[2] = 0;
    slot[3] = 0;

    struct SlotGuard {
        std::uint64_t* slot;
        ~SlotGuard() {
            if (!slot) return;
            std::uint64_t vt = slot[3];
            if (vt != 0 && (vt & 1) == 0) {
                auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~std::uint64_t{1});
                if (mgr) mgr(slot + 4, slot + 4, 2);
            }
            sub_140078310(slot);
        }
    } sg{slot};

    struct TmpFunction {
        std::uint64_t vt;
        std::uint64_t storage[3];
        ~TmpFunction() {
            if (vt != 0 && (vt & 1) == 0) {
                auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~std::uint64_t{1});
                if (mgr) mgr(storage, storage, 2);
            }
        }
    };
    {
        TmpFunction tmp;
        tmp.storage[0] = f[0];
        tmp.storage[1] = f[1];
        tmp.storage[2] = f[2];
        tmp.vt = GB_G(std::uint64_t, 0x140d09530) | 1;
        sub_1400ab140(&tmp, slot + 3);
    }

    auto* sp = reinterpret_cast<const std::uint64_t*>(f[2]);
    if (sp != nullptr) {
        struct Variant {
            std::int32_t which;
            std::uint64_t px;
            std::uint64_t pi;
        };
        struct VariantGuard {
            Variant* v;
            ~VariantGuard() { if (v) sub_140088570(v); }
        };
        Variant v;
        v.px = sp[0];
        v.pi = sp[1];
        if (v.pi != 0)
            __atomic_fetch_add(reinterpret_cast<std::int32_t*>(v.pi + 0xc), 1, __ATOMIC_SEQ_CST);
        v.which = 0;
        {
            VariantGuard vg{&v};
            sub_140088600(slot, &v);
            vg.v = nullptr;
        }
        std::int32_t k = v.which ^ (v.which >> 31);
        if (k == 1) {
            if (v.pi != 0) sub_140001ae0(reinterpret_cast<void*>(v.pi));
        } else if (k == 2) {
            if (v.px != 0) {
                void* obj = reinterpret_cast<void*>(v.px);
                GB_VCALL(void(void*), obj, 0x8)(obj);
            }
        } else {
            if (v.pi != 0) sub_140001ae0(reinterpret_cast<void*>(v.pi));
        }
    }
    sg.slot = nullptr;
}

// 0x1403a0ff0: std::vector<T> destructor, sizeof(T) = 0xe0, T holds two
// std::string members at +0xa0 and +0xc0.
void VectorDtor_1403a0ff0(char** vec) {
    char* end = vec[1];
    char* it = vec[0];
    if (end != it) {
        do {
            if (GB_FIELD(char*, it, 0xc0) != it + 0xd0)
                ::operator delete(GB_FIELD(char*, it, 0xc0), GB_FIELD(std::uint64_t, it, 0xd0) + 1);
            if (GB_FIELD(char*, it, 0xa0) != it + 0xb0)
                ::operator delete(GB_FIELD(char*, it, 0xa0), GB_FIELD(std::uint64_t, it, 0xb0) + 1);
            it += 0xe0;
        } while (end != it);
        it = vec[0];
    }
    if (it != nullptr) ::operator delete(it, static_cast<std::size_t>(vec[2] - it));
}

// 0x1403a2190: std::deque<T>::_M_initialize_map, sizeof(T) = 24 (21 per
// 504-byte node).  Returns finish._M_cur (left in rax by the original).
void* DequeInitializeMap_1403a2190(std::uint64_t* d, std::uint64_t n) {
    std::uint64_t num_nodes = n / 21 + 1;
    std::uint64_t map_size = n / 21 + 3;
    if (map_size < 8) map_size = 8;
    d[1] = map_size;
    char** map = static_cast<char**>(::operator new(map_size * 8));
    char** nstart = map + (map_size - num_nodes) / 2;
    d[0] = reinterpret_cast<std::uint64_t>(map);
    char** nfinish = nstart + num_nodes;
    try {
        char** cur = nstart;
        try {
            for (; cur < nfinish; ++cur) *cur = static_cast<char*>(::operator new(std::size_t{0x1f8}));
        } catch (...) {
            for (char** p = nstart; p < cur; ++p) ::operator delete(*p, std::size_t{0x1f8});
            throw;
        }
    } catch (...) {
        ::operator delete(reinterpret_cast<void*>(d[0]), static_cast<std::size_t>(d[1] * 8));
        d[0] = 0;
        d[1] = 0;
        throw;
    }
    char* first = *nstart;
    char* last = *(nfinish - 1);
    d[5] = reinterpret_cast<std::uint64_t>(nstart);
    d[7] = reinterpret_cast<std::uint64_t>(last);
    d[4] = reinterpret_cast<std::uint64_t>(first + 0x1f8);
    d[9] = reinterpret_cast<std::uint64_t>(nfinish - 1);
    d[8] = reinterpret_cast<std::uint64_t>(last + 0x1f8);
    d[2] = reinterpret_cast<std::uint64_t>(first);
    d[3] = reinterpret_cast<std::uint64_t>(first);
    char* fcur = last + 24 * (n % 21);
    d[6] = reinterpret_cast<std::uint64_t>(fcur);
    return fcur;
}

// 0x1403a2300: _Rb_tree::_M_erase for 0x28-byte nodes (left +0x10, right +0x18).
void RbTreeErase_1403a2300(char* x) {
    while (x != nullptr) {
        RbTreeErase_1403a2300(GB_FIELD(char*, x, 0x18));
        char* y = GB_FIELD(char*, x, 0x10);
        ::operator delete(x, std::size_t{0x28});
        x = y;
    }
}

// 0x1403a24b0: std::set<unsigned long long>::_M_insert_unique; returns
// pair<iterator,bool> through the hidden result pointer.
struct InsertResult {
    char* node;
    bool inserted;
};

InsertResult* SetInsertUnique_1403a24b0(InsertResult* result, char* tree, const std::uint64_t* key) {
    char* x = GB_FIELD(char*, tree, 0x10);
    std::uint64_t k = *key;
    char* header = tree + 8;
    char* y;
    bool left;
    if (x == nullptr) {
        if (GB_FIELD(char*, tree, 0x18) != header) {
            char* j = static_cast<char*>(sub_140aec1b0(header));
            if (!(GB_FIELD(std::uint64_t, j, 0x20) < k)) {
                result->node = j;
                result->inserted = false;
                return result;
            }
        }
        y = header;
        left = true;
    } else {
        std::uint64_t ykey;
        bool comp;
        for (;;) {
            ykey = GB_FIELD(std::uint64_t, x, 0x20);
            comp = k < ykey;
            char* next = comp ? GB_FIELD(char*, x, 0x10) : GB_FIELD(char*, x, 0x18);
            if (next == nullptr) break;
            x = next;
        }
        y = x;
        char* j = x;
        bool do_insert = false;
        if (comp) {
            if (GB_FIELD(char*, tree, 0x18) == y) {
                do_insert = true;
            } else {
                j = static_cast<char*>(sub_140aec1b0(y));
                ykey = GB_FIELD(std::uint64_t, j, 0x20);
            }
        }
        if (!do_insert && ykey >= k) {
            result->node = j;
            result->inserted = false;
            return result;
        }
        left = (y == header) ? true : (k < GB_FIELD(std::uint64_t, y, 0x20));
    }
    char* node = static_cast<char*>(::operator new(std::size_t{0x28}));
    GB_FIELD(std::uint64_t, node, 0x20) = k;
    sub_140aecde0(left, node, y, header);
    GB_FIELD(std::uint64_t, tree, 0x28) += 1;
    result->node = node;
    result->inserted = true;
    return result;
}

// 0x1403a44c0: std::__uninitialized_copy for 0x70-byte elements
// {int32 +0, string +8, string +0x28, string +0x48, int32 +0x68}.
namespace {
// basic_string copy as inlined in the original: copies length+1 bytes
// (including the terminator) from the source.
inline void CopyString(char* dst_str, const char* src_str) {
    char* buf = dst_str + 0x10;
    GB_FIELD(char*, dst_str, 0) = buf;
    const char* sp = GB_FIELD(const char*, src_str, 0);
    std::uint64_t len = GB_FIELD(std::uint64_t, src_str, 8);
    std::uint64_t cap = len;
    std::uint64_t out_len;
    if (len > 0xf) {
        buf = static_cast<char*>(sub_140ad2550(dst_str, &cap, 0));
        GB_FIELD(char*, dst_str, 0) = buf;
        GB_FIELD(std::uint64_t, dst_str, 0x10) = cap;
        if (cap == 0) {
            *buf = *sp;
            out_len = cap;
        } else {
            out_len = static_cast<std::uint64_t>(-1);
            if (cap + 1 != 0) {
                std::memcpy(buf, sp, cap + 1);
                out_len = cap;
            }
        }
    } else if (len != 0) {
        std::memcpy(buf, sp, len + 1);
        out_len = cap;
    } else {
        *buf = *sp;
        out_len = cap;
    }
    GB_FIELD(std::uint64_t, dst_str, 8) = out_len;
}
}  // namespace

char* UninitializedCopy_1403a44c0(const char* first, const char* last, char* dest) {
    char* start = dest;
    struct RangeGuard {
        char* start;
        char** cur;
        bool armed;
        ~RangeGuard() {
            if (!armed) return;
            for (char* p = start; p != *cur; p += 0x70) sub_1400ab650(p);
        }
    } rg{start, &dest, true};
    for (; first != last; first += 0x70, dest += 0x70) {
        GB_FIELD(std::int32_t, dest, 0) = GB_FIELD(std::int32_t, first, 0);
        CopyString(dest + 0x8, first + 0x8);
        struct StrGuard {
            char* s;
            ~StrGuard() { if (s) sub_140acf650(s); }
        } g1{dest + 0x8};
        CopyString(dest + 0x28, first + 0x28);
        StrGuard g2{dest + 0x28};
        CopyString(dest + 0x48, first + 0x48);
        g2.s = nullptr;
        g1.s = nullptr;
        GB_FIELD(std::int32_t, dest, 0x68) = GB_FIELD(std::int32_t, first, 0x68);
    }
    rg.armed = false;
    return dest;
}

}  // namespace gt::inventory

GB_HOOK(0x14039fea0, gt::inventory::Manager_14039fea0)
GB_HOOK(0x14039ff70, gt::inventory::Delete168_14039ff70)
GB_HOOK(0x14039ff80, gt::inventory::Delete168_14039ff80)
GB_HOOK(0x14039ff90, gt::inventory::MoneyInvoker_14039ff90)
GB_HOOK(0x14039ffb0, gt::inventory::Manager_14039ffb0)
GB_HOOK(0x1403a0040, gt::inventory::Manager_1403a0040)
GB_HOOK(0x1403a0140, gt::inventory::Manager_1403a0140)
GB_HOOK(0x1403a01d0, gt::inventory::Manager_1403a01d0)
GB_HOOK(0x1403a0260, gt::inventory::Manager_1403a0260)
GB_HOOK(0x1403a02f0, gt::inventory::Manager_1403a02f0)
GB_HOOK(0x1403a0440, gt::inventory::Dtor_1403a0440)
GB_HOOK(0x1403a0450, gt::inventory::DeletingDtor_1403a0450)
GB_HOOK(0x1403a0480, gt::inventory::Fade_1403a0480)
GB_HOOK(0x1403a04a0, gt::inventory::Fade_1403a04a0)
GB_HOOK(0x1403a04c0, gt::inventory::LoadSurface_1403a04c0)
GB_HOOK(0x1403a0e60, gt::inventory::SlotCtor_1403a0e60)
GB_HOOK(0x1403a0ff0, gt::inventory::VectorDtor_1403a0ff0)
GB_HOOK(0x1403a2190, gt::inventory::DequeInitializeMap_1403a2190)
GB_HOOK(0x1403a2300, gt::inventory::RbTreeErase_1403a2300)
GB_HOOK(0x1403a24b0, gt::inventory::SetInsertUnique_1403a24b0)
GB_HOOK(0x1403a44c0, gt::inventory::UninitializedCopy_1403a44c0)
