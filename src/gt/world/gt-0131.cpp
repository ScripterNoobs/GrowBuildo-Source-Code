// Batch gt-0131 (index 130): world view std::function support code and
// std::map helpers at 0x140240820..0x140241d3e (text/chunks/1402369c0.asm).
//
// Most small functions are libstdc++ std::function _Function_handler
// _M_manager / _M_invoke instances for locally stored lambdas:
//   op 0 (__get_type_info)   -> *dest = &typeid(lambda) (original typeinfo VA)
//   op 1 (__get_functor_ptr) -> *dest = src
//   op 2 (__clone_functor)   -> copy the stored functor bytes (8 or 16), or
//                               nothing for some lambdas
//   op 3 (__destroy_functor) -> nothing
// Always returns false (eax = 0).
// The tail of the batch holds std::_Rb_tree instances (_M_emplace_hint_unique
// for three map value types, _M_find for a std::string key) and a
// unique_ptr::reset of a vector-owning object.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                   // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                     // ~logic_error
void sub_140aa9330(void* e, const char* what);                   // std::out_of_range(const char*)
void sub_140aa9490(void* e);                                     // ~out_of_range
[[noreturn]] void sub_140b99a80(const char* what);               // std::__throw_out_of_range
void* sub_140aec1b0(void* node);                                 // _Rb_tree_decrement
void* sub_140aec260(void* node);                                 // _Rb_tree_increment
void sub_140aecde0(bool left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
// CRT imports (thunks 0x1409e1468 / 0x1409e1248), bound by asm label so that
// GCC does not expand them as builtins.
int gb_memcmp(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");
void* gb_memset(void* d, int c, std::uint64_t n) __asm__("memset");

// original code
void sub_1405c51a0(std::uint64_t a, float b, float c, float d, float e);
void* sub_1407e3b80(void* out_rect, void* src);
float sub_140822240(void* arg);
void* sub_1405cfad0(void* db, void* name);                       // VariantDB::GetVar
void sub_140088ca0(void* sig, void* variant);                    // onChanged signal
void sub_1400b61f0(void* node);                                  // _Rb_tree::_M_erase (string-valued map)
void sub_14025d800(void* out_pair, void* tree, void* hint, std::int32_t key);  // _M_get_insert_hint_unique_pos
void sub_14025dad0(void* out_pair, void* tree, void* hint, std::int32_t key);  // _M_get_insert_hint_unique_pos
}

namespace gt::world {

namespace {

#define F(T, p, off) GB_FIELD(T, p, off)

inline void* TypeInfo(std::uint64_t va) { return GB_GP(char, va); }

// Manager without clone (op 2 does nothing).
inline std::uint64_t ManagerNoClone(void** dest, void* src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}
// Functor = one 8-byte capture.
inline std::uint64_t ManagerPtr(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
        return 0;
    }
    if (op == 2) *dest = *src;
    return 0;
}
// Functor = 16 bytes of captures.
inline std::uint64_t ManagerPair(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
        return 0;
    }
    if (op == 2) std::memcpy(dest, src, 16);
    return 0;
}

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowLogicError(std::uint64_t what_va) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, GB_GP(const char, what_va));
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// Camera-like block update shared by several invokers: obj+0x9b8 gets
// {f1aa0, f1aa4, zoom, zoom}, obj+0x9c8 is cleared, obj+0x9d0 gets
// {screen_w / zoom, screen_h / zoom}.
inline void UpdateView(char* obj) {
    float zoom = F(float, obj, 0x1a80);
    float y = F(float, obj, 0x1aa4);
    F(std::uint64_t, obj, 0x9c8) = 0;
    float x = F(float, obj, 0x1aa0);
    const std::int32_t* ph = GB_G(std::int32_t*, 0x140d099b0);  // .refptr -> screen height
    const std::int32_t* pw = GB_G(std::int32_t*, 0x140d099a0);  // .refptr -> screen width
    F(float, obj, 0x9b8) = x;
    F(float, obj, 0x9bc) = y;
    F(float, obj, 0x9c0) = zoom;
    F(float, obj, 0x9c4) = zoom;
    std::int32_t h = *ph;
    std::int32_t w = *pw;
    float fw = static_cast<float>(w);
    float fh = static_cast<float>(h);
    F(float, obj, 0x9d0) = fw / zoom;
    F(float, obj, 0x9d4) = fh / zoom;
}

// ---- std::_Rb_tree helpers (libstdc++ algorithm as inlined in the binary) ----
// tree: +0x8 header, +0x10 root, +0x18 leftmost, +0x20 rightmost, +0x28 count.
// node: +0x10 left, +0x18 right, +0x20 key.
struct InsPos {
    char* first;
    char* second;
};

template <class K>
InsPos GetInsertUniquePos(char* tree, K k) {
    char* header = tree + 8;
    char* x = F(char*, tree, 0x10);
    char* y = header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < F(K, x, 0x20);
        x = comp ? F(char*, x, 0x10) : F(char*, x, 0x18);
    }
    char* j = y;
    if (comp) {
        if (j == F(char*, tree, 0x18)) return {nullptr, y};
        j = static_cast<char*>(sub_140aec1b0(j));
    }
    if (F(K, j, 0x20) < k) return {nullptr, y};
    return {j, nullptr};
}

template <class K>
InsPos GetInsertHintUniquePos(char* tree, char* pos, K k) {
    char* header = tree + 8;
    if (pos == header) {
        if (F(std::uint64_t, tree, 0x28) != 0 && F(K, F(char*, tree, 0x20), 0x20) < k)
            return {nullptr, F(char*, tree, 0x20)};
        return GetInsertUniquePos<K>(tree, k);
    }
    if (k < F(K, pos, 0x20)) {
        char* leftmost = F(char*, tree, 0x18);
        if (pos == leftmost) return {leftmost, leftmost};
        char* before = static_cast<char*>(sub_140aec1b0(pos));
        if (F(K, before, 0x20) < k) {
            if (F(char*, before, 0x18) == nullptr) return {nullptr, before};
            return {pos, pos};
        }
        return GetInsertUniquePos<K>(tree, k);
    }
    if (F(K, pos, 0x20) < k) {
        if (pos == F(char*, tree, 0x20)) return {nullptr, pos};
        char* after = static_cast<char*>(sub_140aec260(pos));
        if (k < F(K, after, 0x20)) {
            if (F(char*, pos, 0x18) == nullptr) return {nullptr, pos};
            return {after, after};
        }
        return GetInsertUniquePos<K>(tree, k);
    }
    return {pos, nullptr};
}

template <class K>
char* InsertOrDrop(char* tree, InsPos r, char* node, K k, std::uint64_t node_size) {
    if (r.second != nullptr) {
        char* header = tree + 8;
        bool left = r.first != nullptr || r.second == header || k < F(K, r.second, 0x20);
        sub_140aecde0(left, node, r.second, header);
        F(std::uint64_t, tree, 0x28) += 1;
        return node;
    }
    sub_140af1ff0(node, node_size);
    return r.first;
}

// basic_string::compare result clamp (_S_compare).
inline int ClampDiff(std::int64_t d) {
    if (d > 0x7fffffffLL) return 1;
    if (d < -0x80000000LL) return -1;
    return static_cast<int>(d);
}

}  // namespace

// 0x140240820: empty lambda invoker
void Invoke_240820(void*) {}

// managers without clone
std::uint64_t Manager_240830(void** d, void* s, std::int32_t op) { return ManagerNoClone(d, s, op, TypeInfo(0x140bf8448)); }
std::uint64_t Manager_240860(void** d, void* s, std::int32_t op) { return ManagerNoClone(d, s, op, TypeInfo(0x140bf8438)); }
std::uint64_t Manager_2408e0(void** d, void* s, std::int32_t op) { return ManagerNoClone(d, s, op, TypeInfo(0x140bf8418)); }
std::uint64_t Manager_240910(void** d, void* s, std::int32_t op) { return ManagerNoClone(d, s, op, TypeInfo(0x140bf8408)); }
std::uint64_t Manager_2409b0(void** d, void* s, std::int32_t op) { return ManagerNoClone(d, s, op, TypeInfo(0x140bf83e8)); }
std::uint64_t Manager_240a70(void** d, void* s, std::int32_t op) { return ManagerNoClone(d, s, op, TypeInfo(0x140bf83b8)); }
// managers of 8-byte functors
std::uint64_t Manager_2408a0(void** d, void** s, std::int32_t op) { return ManagerPtr(d, s, op, TypeInfo(0x140bf8428)); }
std::uint64_t Manager_240940(void** d, void** s, std::int32_t op) { return ManagerPtr(d, s, op, TypeInfo(0x140bf83f8)); }
std::uint64_t Manager_2409e0(void** d, void** s, std::int32_t op) { return ManagerPtr(d, s, op, TypeInfo(0x140bf83d8)); }
std::uint64_t Manager_240a30(void** d, void** s, std::int32_t op) { return ManagerPtr(d, s, op, TypeInfo(0x140bf83c8)); }
std::uint64_t Manager_240b20(void** d, void** s, std::int32_t op) { return ManagerPtr(d, s, op, TypeInfo(0x140bf83a8)); }
std::uint64_t Manager_240c20(void** d, void** s, std::int32_t op) { return ManagerPtr(d, s, op, TypeInfo(0x140bf8388)); }
std::uint64_t Manager_240c60(void** d, void** s, std::int32_t op) { return ManagerPtr(d, s, op, TypeInfo(0x140bf8378)); }
std::uint64_t Manager_240cb0(void** d, void** s, std::int32_t op) { return ManagerPtr(d, s, op, TypeInfo(0x140bf8368)); }
std::uint64_t Manager_240d10(void** d, void** s, std::int32_t op) { return ManagerPtr(d, s, op, TypeInfo(0x140bf8358)); }
std::uint64_t Manager_240d50(void** d, void** s, std::int32_t op) { return ManagerPtr(d, s, op, TypeInfo(0x140bf8348)); }
std::uint64_t Manager_240e10(void** d, void** s, std::int32_t op) { return ManagerPtr(d, s, op, TypeInfo(0x140bf8338)); }
// manager of a 16-byte functor
std::uint64_t Manager_240b60(void** d, void** s, std::int32_t op) { return ManagerPair(d, s, op, TypeInfo(0x140bf8398)); }

// 0x140240890: returns the captured pointer.
void* Invoke_240890(void** fn) { return *fn; }

// 0x140240980: drand48-style LCG step on the global state behind .refptr
// 0x140d04bc0; returns state >> 17.
std::uint64_t Invoke_240980(void*) {
    std::uint64_t* st = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t v = (*st * 0x5deece66dULL + 0xb) & 0xffffffffffffULL;
    *st = v;
    return v >> 17;
}

// 0x140240a20 / 0x140240ca0 / 0x140240cf0: member addresses of the captured object.
char* Invoke_240a20(char** fn) { return *fn + 0x1960; }
char* Invoke_240ca0(char** fn) { return *fn + 0x1e38; }
char* Invoke_240cf0(char** fn) { return F(char*, *fn, 0x1900) + 0x1b0; }

// 0x140240aa0 / 0x140240ba0 / 0x140240d90: view update invokers.
void Invoke_240aa0(char** fn) { UpdateView(*fn); }
void Invoke_240ba0(char** fn) { UpdateView(*fn); }
void Invoke_240d90(char** fn) { UpdateView(*fn); }

// 0x140240e50: index validity in the captured object's vector of 0x118-byte entries.
bool Invoke_240e50(char** fn, const std::int32_t* idx) {
    std::int32_t i = *idx;
    if (i < 0) return false;
    char* obj = *fn;
    char* begin = F(char*, obj, 0x8);
    char* end = F(char*, obj, 0x10);
    std::uint64_t cnt = static_cast<std::uint64_t>((end - begin) >> 3) * 0xaf8af8af8af8af8bULL;
    std::uint64_t u = static_cast<std::uint32_t>(i);
    if (u >= cnt) return false;
    return reinterpret_cast<std::uintptr_t>(begin) + u * 0x118 != 0;
}

// 0x140240ea0: full-screen call with the current screen size.
void Invoke_240ea0(void*) {
    std::int32_t* pw = GB_G(std::int32_t*, 0x140d099a0);
    float w = static_cast<float>(*pw);
    std::int32_t* ph = GB_G(std::int32_t*, 0x140d099b0);
    float h = static_cast<float>(*ph);
    sub_1405c51a0(0xffffffffULL, 0.0f, 0.0f, w, h);
}

// 0x140240ee0: view update guarded by an argument value; otherwise throws
// std::logic_error("local parent camera renderer unavailable").
void Invoke_240ee0(char** fn, const std::int32_t* arg) {
    char* obj = *fn;
    if (*arg != 0x6000000) ThrowLogicError(0x140bf76a0);
    UpdateView(obj);
}

// 0x140240fb0: rectangle of the actor found by id in the captured object's
// std::map<unsigned, T*> (+0x40); map::at semantics, logic_error when the
// actor has no +0xe0 object.
void* Invoke_240fb0(void* result, char** fn, const std::uint32_t* key) {
    char* obj = *fn;
    char* x = F(char*, obj, 0x50);
    if (x == nullptr) sub_140b99a80(GB_GP(const char, 0x140bf76c9));  // "map::at"
    char* header = obj + 0x48;
    std::uint32_t k = *key;
    char* y = header;
    while (x != nullptr) {
        if (F(std::uint32_t, x, 0x20) >= k) {
            y = x;
            x = F(char*, x, 0x10);
        } else {
            x = F(char*, x, 0x18);
        }
    }
    if (y == header || k < F(std::uint32_t, y, 0x20)) sub_140b99a80(GB_GP(const char, 0x140bf76c9));
    void* p = F(void*, F(char*, y, 0x28), 0xe0);
    if (p == nullptr) ThrowLogicError(0x140bf76d1);  // "punch list actor unavailable"
    sub_1407e3b80(result, p);
    return result;
}

// 0x140241090: writes {f(arg), +0x1f8, (float)+0x1fc} into the captured float[3].
void Invoke_241090(char** fn, void* arg) {
    char* o = F(char*, fn[0], 0x1900);
    float v = sub_140822240(arg);
    float* out = reinterpret_cast<float*>(fn[1]);
    out[0] = v;
    out[1] = F(float, o, 0x1f8);
    out[2] = static_cast<float>(F(std::uint8_t, o, 0x1fc));
}

// 0x1402410e0: float value of a variant in the captured object's VariantDB
// (+0x1a10); unset variants become float 0 and fire their changed signal.
float Invoke_2410e0(char** fn, void* name) {
    void* db = F(void*, *fn, 0x1a10);
    if (db == nullptr) return 0.0f;
    char* var = static_cast<char*>(sub_1405cfad0(db, name));
    if (F(std::int32_t, var, 0) == 0) {
        char* sig = F(char*, var, 0x40);
        F(std::int32_t, var, 0) = 1;
        F(std::int32_t, var, 0x10) = 0;
        if (sig == nullptr) return 0.0f;
        sub_140088ca0(F(void*, sig, 0x8), var);
    }
    return F(float, var, 0x10);
}

// 0x140241150: +0x12b8 of the actor whose id matches, walking the captured
// object's map at +0x1b10; std::out_of_range("native clothing actor unavailable")
// when none matches.
void* Invoke_241150(char** fn, const std::uint32_t* id) {
    char* obj = *fn;
    std::uint32_t want = *id;
    char* node = F(char*, obj, 0x1b28);
    char* header = obj + 0x1b18;
    while (node != header) {
        char* v = F(char*, node, 0x28);
        char* a = F(char*, v, 0x1470);
        char* b = F(char*, a, 0x1200);
        if (b == nullptr) b = a;
        std::uint32_t got = static_cast<std::uint32_t>(F(std::uint16_t, b, 0x111c)) |
                            (static_cast<std::uint32_t>(F(std::uint8_t, b, 0x111e)) << 16) |
                            (static_cast<std::uint32_t>(F(std::uint8_t, b, 0x111f)) << 24);
        if (want == got) return F(void*, v, 0x12b8);
        node = static_cast<char*>(sub_140aec260(node));
    }
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa9330(e, GB_GP(const char, 0x140bf76f0));
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// 0x140241220: std::map<unsigned, V(0x34 bytes, zeroed)>::_M_emplace_hint_unique
// (piecewise, key from tuple<const unsigned&>).
char* MapU32_EmplaceHint_241220(char* tree, char* hint, const std::uint32_t* const* keyref) {
    char* node = static_cast<char*>(sub_140af2030(0x58));
    std::uint32_t k = **keyref;
    std::memset(node + 0x24, 0, 0x30);
    F(std::uint32_t, node, 0x20) = k;
    InsPos r = GetInsertHintUniquePos<std::uint32_t>(tree, hint, k);
    return InsertOrDrop<std::uint32_t>(tree, r, node, k, 0x58);
}

// 0x140241560: std::map<std::string, V>::find (key passed as data/length).
char* MapString_Find_241560(char* tree, const char* kdata, std::uint64_t klen) {
    char* header = tree + 8;
    char* x = F(char*, tree, 0x10);
    char* y = header;
    while (x != nullptr) {
        const char* nd = F(const char*, x, 0x20);
        std::uint64_t nl = F(std::uint64_t, x, 0x28);
        std::uint64_t n = klen <= nl ? klen : nl;
        int c = 0;
        if (n != 0) c = gb_memcmp(nd, kdata, n);
        if (c == 0) c = ClampDiff(static_cast<std::int64_t>(nl - klen));
        if (c >= 0) {
            y = x;
            x = F(char*, x, 0x10);
        } else {
            x = F(char*, x, 0x18);
        }
    }
    if (y == header) return header;
    std::uint64_t yl = F(std::uint64_t, y, 0x28);
    std::uint64_t n = klen <= yl ? klen : yl;
    int c = 0;
    if (n != 0) c = gb_memcmp(kdata, F(const char*, y, 0x20), n);
    if (c == 0) c = ClampDiff(static_cast<std::int64_t>(klen - yl));
    return c >= 0 ? y : header;
}

// 0x140241660: unique_ptr<Owner>::reset(p). Owner (0x28 bytes) holds a
// std::vector of 0x118-byte entries at +0x8, each with a std::map at +0xf0
// whose 0x48-byte nodes carry a std::string at +0x28.
void UniquePtr_Reset_241660(char** self, char* p) {
    char* old = *self;
    *self = p;
    if (old == nullptr) return;
    char* end = F(char*, old, 0x10);
    for (char* e = F(char*, old, 0x8); e != end; e += 0x118) {
        char* x = F(char*, e, 0xf8);
        while (x != nullptr) {
            char* n = x;
            sub_1400b61f0(F(void*, x, 0x18));
            char* data = F(char*, n, 0x28);
            x = F(char*, x, 0x10);
            if (data != n + 0x38) sub_140af1ff0(data, F(std::uint64_t, n, 0x38) + 1);
            sub_140af1ff0(n, 0x48);
        }
    }
    char* vb = F(char*, old, 0x8);
    if (vb != nullptr) sub_140af1ff0(vb, static_cast<std::uint64_t>(F(char*, old, 0x18) - vb));
    sub_140af1ff0(old, 0x28);
}

// 0x140241720: std::map<int, V(0xc8 bytes)>::_M_emplace_hint_unique.
char* MapI32_EmplaceHint_241720(char* tree, char* hint, const std::int32_t* const* keyref) {
    char* node = static_cast<char*>(sub_140af2030(0xe8));
    std::int32_t k = **keyref;
    std::memset(node + 0xa8, 0, 0x40);
    F(std::int32_t, node, 0x20) = k;
    std::memset(node + 0x28, 0, 0x80);
    F(std::int32_t, node, 0x54) = -1;
    F(std::uint32_t, node, 0xb4) = 0x40400000u;  // 3.0f
    F(float, node, 0xd4) = 1.0f;
    F(float, node, 0xd8) = 1.0f;
    F(float, node, 0xdc) = 1.0f;
    F(float, node, 0xe0) = 1.0f;
    InsPos r;
    sub_14025d800(&r, tree, hint, k);
    if (r.second != nullptr) {
        char* header = tree + 8;
        bool left = r.first != nullptr || r.second == header || k < F(std::int32_t, r.second, 0x20);
        sub_140aecde0(left, node, r.second, header);
        F(std::uint64_t, tree, 0x28) += 1;
        return node;
    }
    sub_140af1ff0(node, 0xe8);
    return r.first;
}

// 0x140241830: std::map<int, std::uint64_t-sized V (zeroed)>::_M_emplace_hint_unique.
char* MapI32_EmplaceHint_241830(char* tree, char* hint, const std::int32_t* const* keyref) {
    char* node = static_cast<char*>(sub_140af2030(0x30));
    std::int32_t k = **keyref;
    F(std::uint64_t, node, 0x24) = 0;
    F(std::int32_t, node, 0x20) = k;
    InsPos r = GetInsertHintUniquePos<std::int32_t>(tree, hint, k);
    return InsertOrDrop<std::int32_t>(tree, r, node, k, 0x30);
}

// 0x140241b60: std::map<int, V(0x350 bytes)>::_M_emplace_hint_unique; V's
// default constructor is inlined (vtable from .refptr 0x140d08290 + 0x10,
// two local std::string buffers, "us" string of length 2, ...).
char* MapI32_EmplaceHint_241b60(char* tree, char* hint, const std::int32_t* const* keyref) {
    char* node = static_cast<char*>(sub_140af2030(0x378));
    std::int32_t k = **keyref;
    F(std::int32_t, node, 0x20) = k;
    gb_memset(node + 0x28, 0, 0x350);
    char* vt = GB_G(char*, 0x140d08290);
    F(std::int32_t, node, 0x30) = -1;
    F(std::int64_t, node, 0x48) = -1;
    F(std::int64_t, node, 0xa4) = -1;
    F(char*, node, 0x28) = vt + 0x10;
    F(char*, node, 0x60) = node + 0x70;
    F(char*, node, 0x80) = node + 0x90;
    F(std::uint16_t, node, 0x90) = 0x7375;  // "us"
    F(char*, node, 0x208) = node + 0x1d0;
    F(std::uint64_t, node, 0x88) = 2;
    F(char*, node, 0x260) = node + 0x228;
    F(char*, node, 0x2b8) = node + 0x280;
    std::memset(node + 0x108, 0, 0x80);
    F(std::uint32_t, node, 0x108) = 0x51bb64u;
    std::memset(node + 0x17d, 0, 0x40);
    std::memset(node + 0x10c, 0, 0x80);
    F(std::int64_t, node, 0x330) = -1;
    F(std::int64_t, node, 0x364) = -1;
    F(std::uint8_t, node, 0x2f1) = 1;
    std::memset(node + 0x320, 0xff, 0x10);
    InsPos r;
    sub_14025dad0(&r, tree, hint, k);
    if (r.second != nullptr) {
        char* header = tree + 8;
        bool left = r.first != nullptr || r.second == header || k < F(std::int32_t, r.second, 0x20);
        sub_140aecde0(left, node, r.second, header);
        F(std::uint64_t, tree, 0x28) += 1;
        return node;
    }
    sub_140af1ff0(node, 0x378);
    return r.first;
}

}  // namespace gt::world

// 0x140240820 not hooked: 1-byte entry, the next function follows directly
GB_HOOK(0x140240830, gt::world::Manager_240830)
GB_HOOK(0x140240860, gt::world::Manager_240860)
GB_HOOK(0x140240890, gt::world::Invoke_240890)
GB_HOOK(0x1402408a0, gt::world::Manager_2408a0)
GB_HOOK(0x1402408e0, gt::world::Manager_2408e0)
GB_HOOK(0x140240910, gt::world::Manager_240910)
GB_HOOK(0x140240940, gt::world::Manager_240940)
GB_HOOK(0x140240980, gt::world::Invoke_240980)
GB_HOOK(0x1402409b0, gt::world::Manager_2409b0)
GB_HOOK(0x1402409e0, gt::world::Manager_2409e0)
GB_HOOK(0x140240a20, gt::world::Invoke_240a20)
GB_HOOK(0x140240a30, gt::world::Manager_240a30)
GB_HOOK(0x140240a70, gt::world::Manager_240a70)
GB_HOOK(0x140240aa0, gt::world::Invoke_240aa0)
GB_HOOK(0x140240b20, gt::world::Manager_240b20)
GB_HOOK(0x140240b60, gt::world::Manager_240b60)
GB_HOOK(0x140240ba0, gt::world::Invoke_240ba0)
GB_HOOK(0x140240c20, gt::world::Manager_240c20)
GB_HOOK(0x140240c60, gt::world::Manager_240c60)
GB_HOOK(0x140240ca0, gt::world::Invoke_240ca0)
GB_HOOK(0x140240cb0, gt::world::Manager_240cb0)
GB_HOOK(0x140240cf0, gt::world::Invoke_240cf0)
GB_HOOK(0x140240d10, gt::world::Manager_240d10)
GB_HOOK(0x140240d50, gt::world::Manager_240d50)
GB_HOOK(0x140240d90, gt::world::Invoke_240d90)
GB_HOOK(0x140240e10, gt::world::Manager_240e10)
GB_HOOK(0x140240e50, gt::world::Invoke_240e50)
GB_HOOK(0x140240ea0, gt::world::Invoke_240ea0)
GB_HOOK(0x140240ee0, gt::world::Invoke_240ee0)
GB_HOOK(0x140240fb0, gt::world::Invoke_240fb0)
GB_HOOK(0x140241090, gt::world::Invoke_241090)
GB_HOOK(0x1402410e0, gt::world::Invoke_2410e0)
GB_HOOK(0x140241150, gt::world::Invoke_241150)
GB_HOOK(0x140241220, gt::world::MapU32_EmplaceHint_241220)
GB_HOOK(0x140241560, gt::world::MapString_Find_241560)
GB_HOOK(0x140241660, gt::world::UniquePtr_Reset_241660)
GB_HOOK(0x140241720, gt::world::MapI32_EmplaceHint_241720)
GB_HOOK(0x140241830, gt::world::MapI32_EmplaceHint_241830)
GB_HOOK(0x140241b60, gt::world::MapI32_EmplaceHint_241b60)
