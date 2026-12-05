// Batch gt-0068 (index 67): gt-app functions 0x14011caf0..0x140123d00
// ("menus / HUD / GUI components", "world / tiles / rendering", "chat /
// console", "login / server_data / HTTP"), translated from the original
// disassembly (rebuild-asm/text/chunks/14011caf0.asm) with the ida-full
// Hex-Rays output as a guide.
//
// Identified pieces:
//   0x14011caf0..0x14011ec20  a menu object (entity at +0x38, flags at
//                +0xa4..+0xa8, counter +0xa0, timestamp +0x8c) - button
//                handlers ("Back", "check_tankid", "Start"), OnInput/OnRender
//                hookup through Proton VariantLists.
//   0x14011fc80..0x14011fe00  std::function<...>::_M_manager of empty
//                (locally stored) lambdas: op 0 __get_type_info,
//                1 __get_functor_ptr, 2 __clone_functor, else nothing.
//   0x14011fe40  boost::function invoker of a bind_t (member pointer + object).
//   0x14011fff0  boost functor_manager<bind_t<void, mf1<void, NativeOnlineMenu,
//                VariantList*>, list2<value<NativeOnlineMenu*>, arg<1>>>>::manage.
//   0x140120080  std::vector<T*>::_M_realloc_append(const T*&).
//   0x140120150..0x140120180  __gnu_cxx::__concurrence_*_error::what().
//   0x140120240  read a whole file (ifstream in|ate|binary) into a buffer.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <new>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140ad2440(void* dst, const void* src);                               // string::_M_assign
void sub_140acf650(void* str);                                                // string::_M_dispose
std::uint64_t sub_140088ca0(void* sig, void* variant);   // onChanged signal call
void sub_140622750(void* variant);                       // Variant::~Variant
void sub_14011c0f0(void* self);
void sub_140089660(void* p);
void sub_14011bda0(void* self);
void sub_14011b8d0(void* self);
std::uint8_t sub_140119590(void* self);
void* sub_140116440(void* p);
void* sub_1405cff00(void* map, void* name);
void sub_14008d190(void* p, std::uint32_t v);
void sub_14011cde0(void* self);
std::uint32_t sub_1400eeb70();
void sub_1405f1340(void* entity);
void sub_1405ed760(void* entity, std::uint32_t v);
void sub_1405ec030(void* entity, void* name, void* vlist, void* var);
void sub_1405ec2b0(void* entity, void* name, void* vlist, void* var);
void* sub_140008d50();
void* sub_1405cf650(void* db, void* key);
void* sub_1405cfad0(void* db, void* key);
void sub_1405d7b90(void* db, void* name);
std::uint8_t sub_140a847f0(const void* ti, const void* other);   // type_info::operator==
[[noreturn]] void sub_140b99a30(const char* what);              // std::__throw_length_error
void* sub_1405cf700(void* db, void* key, void* def);   // GetVarWithDefault
void sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s, std::uint64_t n2);  // _M_replace
void sub_14014d450(void* self, void* vlist, std::int32_t netid);
void sub_140627e00(void* variant, void* value);
void sub_140116290(void* self, void* vlist);
void sub_140087ab0(void* out_vec, void* in_vec);       // vector<char> copy-construct
void sub_140abdbf0(void* f, const char* path, std::int32_t mode);  // basic_ifstream(const char*, openmode)
void sub_140abe600(void* f);                            // ~basic_ifstream
}

namespace {

// std::__cxx11::string
struct RawString {
    char* p;                      // +0x00
    std::uint64_t len;            // +0x08
    union {
        char buf[16];             // +0x10
        std::uint64_t cap;
    };
};
static_assert(offsetof(RawString, len) == 0x08);
static_assert(offsetof(RawString, buf) == 0x10);
static_assert(sizeof(RawString) == 0x20);

// Proton Variant (0x48 bytes).
struct VariantRaw {
    std::int32_t type;            // +0x00
    std::uint8_t unknown_4[4];
    void* pvoid;                  // +0x08
    std::uint8_t var[16];         // +0x10
    RawString str;                // +0x20
    void* sig;                    // +0x40 boost::signal* (object at +8)
};
static_assert(offsetof(VariantRaw, pvoid) == 0x08);
static_assert(offsetof(VariantRaw, var) == 0x10);
static_assert(offsetof(VariantRaw, str) == 0x20);
static_assert(offsetof(VariantRaw, sig) == 0x40);
static_assert(sizeof(VariantRaw) == 0x48);

constexpr int kVariantListSize = 8;   // VariantList as laid out in this build (0x240 bytes)

inline void StrInitEmpty(RawString* s) {
    s->p = s->buf;
    s->len = 0;
    s->buf[0] = 0;
}

// Inlined ~basic_string (normal path); the unwind path of the original calls
// _M_dispose, which does the same.
inline void StrDispose(RawString* s) {
    if (s->p != s->buf) ::operator delete(s->p, s->cap + 1);
}

// Inlined basic_string(const char* p, size_t n) as the original emits it
// (copies len + 1 bytes, i.e. including the source terminator).
inline void StrConstruct(RawString* s, const char* src, std::uint64_t n) {
    std::uint64_t len = n;
    s->p = s->buf;
    char* dst = s->buf;
    if (n > 0xf) {
        dst = static_cast<char*>(sub_140ad2550(s, &len, 0));
        s->p = dst;
        s->cap = len;
    }
    if (len == 0)
        dst[0] = src[0];
    else
        std::memcpy(dst, src, len + 1);
    s->len = len;
}

struct LocalStr {
    RawString s;
    ~LocalStr() { StrDispose(&s); }
};

// Default Variant as the original initialises VariantList elements
// (type 0, empty string, no signal; pvoid/var left untouched).
inline void VariantInit(VariantRaw* v) {
    v->type = 0;
    StrInitEmpty(&v->str);
    v->sig = nullptr;
}

// Inlined Variant::operator=(const Variant&).
inline void VariantAssign(VariantRaw* dst, const VariantRaw* src) {
    dst->type = src->type;
    dst->pvoid = src->pvoid;
    std::memcpy(dst->var, src->var, 16);
    sub_140ad2440(&dst->str, &src->str);
    if (dst->sig) sub_140088ca0(GB_FIELD(void*, dst->sig, 8), dst);
}

struct VariantList {
    VariantRaw v[kVariantListSize];
    VariantList() {
        for (int i = 0; i < kVariantListSize; ++i) VariantInit(&v[i]);
    }
    ~VariantList() {
        for (int i = kVariantListSize - 1; i >= 0; --i) sub_140622750(&v[i]);
    }
};
static_assert(sizeof(VariantList) == 0x240);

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

#define F(T, off) GB_FIELD(T, self, off)

}  // namespace

namespace gt::ui {

// ---------------------------------------------------------------------------
// 0x14011caf0: button handler of the menu, VariantList arg; m_variant[1] is
// the clicked entity (Variant::GetEntity inlined), its name (+0x28) decides.
void MenuOnButton_14011caf0(void* self, void* vlist) {
    VariantRaw* var1 = reinterpret_cast<VariantRaw*>(static_cast<char*>(vlist) + 0x48);
    void* entity;
    if (var1->type == 0) {
        var1->type = 6;
        var1->pvoid = nullptr;
        if (var1->sig == nullptr) {
            entity = nullptr;
            goto have;
        }
        sub_140088ca0(GB_FIELD(void*, var1->sig, 8), var1);
    }
    entity = var1->pvoid;
have:
    const RawString* name = &GB_FIELD(RawString, entity, 0x28);
    LocalStr s;
    StrConstruct(&s.s, name->p, name->len);
    std::uint64_t len = s.s.len;
    if (len == 4) {
        if (GB_FIELD(std::uint32_t, s.s.p, 0) == 0x6b636142u /* "Back" */ && F(void*, 0x38) != nullptr &&
            F(std::uint8_t, 0xa4) == 0) {
            sub_14011c0f0(self);
            sub_140089660(F(void*, 0x18));
            F(std::uint8_t, 0xa5) = 1;
        }
        return;
    }
    if (len == 12) {
        if (GB_FIELD(std::uint64_t, s.s.p, 0) == 0x61745f6b63656863ull /* "check_ta" */ &&
            GB_FIELD(std::uint32_t, s.s.p, 8) == 0x64696b6eu /* "nkid" */) {
            sub_14011bda0(self);
        }
        return;
    }
    if (len == 5 && GB_FIELD(std::uint32_t, s.s.p, 0) == 0x72617453u /* "Star" */ && s.s.p[4] == 't') {
        F(std::int32_t, 0xa0) += 1;
        sub_14011b8d0(self);
        if (sub_140119590(self) != 0 && F(std::uint8_t, 0xa8) == 0) {
            sub_14011c0f0(self);
            sub_140089660(F(void*, 0x18));
            F(std::uint8_t, 0xa7) = 1;
        }
    }
}

// ---------------------------------------------------------------------------
// 0x14011cd20: sub_14011b8d0(self); then the "ActivateKeyboard" entry of the
// component's function map (+0x40) is called with nullptr.
void MenuActivateKeyboard_14011cd20(void* self, void* comp) {
    sub_14011b8d0(self);
    void* obj = sub_140116440(comp);
    LocalStr s;
    std::uint64_t n = 16;
    s.s.p = s.s.buf;
    s.s.p = static_cast<char*>(sub_140ad2550(&s.s, &n, 0));
    s.s.cap = n;
    std::memcpy(s.s.p, GB_GP(const char, 0x140bd92d0), 16);  // "ActivateKeyboard"
    s.s.p[n] = 0;
    s.s.len = n;
    void* fn = sub_1405cff00(static_cast<char*>(obj) + 0x40, &s.s);
    sub_14008d190(GB_FIELD(void*, fn, 0x18), 0);
}

// ---------------------------------------------------------------------------
// 0x14011cde0: clear +0xa6; if an entity is attached, call its "OnInput"
// function with (1.0f, Vector2(-10000,-10000), uint32 0) and parameter
// name "pos2d", then reset two fields of the app object at +0x9b8.
void MenuSendResetInput_14011cde0(void* self) {
    F(std::uint8_t, 0xa6) = 0;
    if (F(void*, 0x38) == nullptr) return;

    VariantRaw t0, t1, t2;  // temporaries Variant(1.0f), Variant(Vector2), Variant(uint32)
    t0.type = 1;
    StrInitEmpty(&t0.str);
    t0.sig = nullptr;
    GB_FIELD(std::uint32_t, t0.var, 0) = 0x3f800000u;
    t1.type = 3;
    StrInitEmpty(&t1.str);
    t1.sig = nullptr;
    GB_FIELD(std::uint64_t, t1.var, 0) = 0xc61c4000c61c4000ull;
    t2.type = 5;
    StrInitEmpty(&t2.str);
    t2.sig = nullptr;
    GB_FIELD(std::uint32_t, t2.var, 0) = 0;

    VariantGuard g0{&t0}, g1{&t1}, g2{&t2};
    {
        VariantList list;
        VariantAssign(&list.v[0], &t0);
        VariantAssign(&list.v[1], &t1);
        VariantAssign(&list.v[2], &t2);
        g2.armed = false;
        sub_140622750(&t2);
        g1.armed = false;
        sub_140622750(&t1);
        g0.armed = false;
        sub_140622750(&t0);

        {
            LocalStr name, var;
            name.s.p = name.s.buf;
            std::memcpy(name.s.buf, "OnInput", 8);
            name.s.len = 7;
            var.s.p = var.s.buf;
            std::memcpy(var.s.buf, "pos2d", 6);
            var.s.len = 5;
            sub_1405ec030(F(void*, 0x38), &name.s, &list, &var.s);
        }
        char* o = GB_FIELD(char*, sub_140008d50(), 0x9b8);
        GB_FIELD(std::uint64_t, o, 0x18) = 0;
        o[0] = 0;
        o = GB_FIELD(char*, sub_140008d50(), 0x9b8);
        o[1] = 0;
        GB_FIELD(std::uint64_t, o, 0x20) = 0;
    }
}

// ---------------------------------------------------------------------------
// 0x14011ebc0: open the menu once.
void MenuOpen_14011ebc0(void* self) {
    if (F(void*, 0x38) == nullptr || F(std::uint8_t, 0xa4) != 0) return;
    sub_14011c0f0(self);
    sub_14011cde0(self);
    F(std::uint8_t, 0xa4) = 1;
    F(std::uint32_t, 0x8c) = sub_1400eeb70();
    sub_1405f1340(F(void*, 0x38));
    sub_1405ed760(F(void*, 0x38), 0);
}

// ---------------------------------------------------------------------------
// 0x14011ec20: call the entity's "OnRender" with Vector2(0,0) / "pos2d".
void MenuSendRender_14011ec20(void* self) {
    if (F(void*, 0x38) == nullptr) return;
    VariantRaw t0;
    t0.type = 3;
    StrInitEmpty(&t0.str);
    t0.sig = nullptr;
    GB_FIELD(std::uint64_t, t0.var, 0) = 0;
    VariantGuard g0{&t0};
    VariantList list;
    VariantAssign(&list.v[0], &t0);
    g0.armed = false;
    sub_140622750(&t0);
    LocalStr name, var;
    var.s.p = var.s.buf;
    std::memcpy(var.s.buf, "pos2d", 6);
    var.s.len = 5;
    name.s.p = name.s.buf;
    std::memcpy(name.s.buf, "OnRender", 9);
    name.s.len = 8;
    sub_1405ec2b0(F(void*, 0x38), &name.s, &list, &var.s);
}

// ---------------------------------------------------------------------------
// 0x14011fc40: counter modulo 50 when *key == 50, else -1.
std::uint32_t Counter50_14011fc40(void** self, const std::int32_t* key) {
    if (*key != 50) return 0xffffffffu;
    char* o = static_cast<char*>(*self);
    std::uint32_t v = GB_FIELD(std::uint32_t, o, 0x98);
    GB_FIELD(std::uint32_t, o, 0x98) = v + 1;
    return v % 50u;
}

// ---------------------------------------------------------------------------
// std::function managers of locally stored empty lambdas.
template <std::uint64_t TypeInfoVa>
std::uint64_t LambdaManager(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, TypeInfoVa);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}
std::uint64_t LambdaManager_14011fc80(void** d, void** s, std::int32_t op) { return LambdaManager<0x140bda8f8>(d, s, op); }
std::uint64_t LambdaManager_14011fcc0(void** d, void** s, std::int32_t op) { return LambdaManager<0x140bda8e8>(d, s, op); }
std::uint64_t LambdaManager_14011fd00(void** d, void** s, std::int32_t op) { return LambdaManager<0x140bda8d8>(d, s, op); }
std::uint64_t LambdaManager_14011fd40(void** d, void** s, std::int32_t op) { return LambdaManager<0x140bda8c8>(d, s, op); }
// typeinfo reached through a pointer slot (0x140d06ae0) in the original.
std::uint64_t LambdaManager_14011fd80(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d06ae0);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}
std::uint64_t LambdaManager_14011fdc0(void** d, void** s, std::int32_t op) { return LambdaManager<0x140bda8b8>(d, s, op); }
std::uint64_t LambdaManager_14011fe00(void** d, void** s, std::int32_t op) { return LambdaManager<0x140bda8a8>(d, s, op); }

// ---------------------------------------------------------------------------
// 0x14011fe40: boost::function invoker of bind_t(member pointer, object):
// (obj->*pmf)(args...); the argument registers are passed through.
void BindInvoke_14011fe40(std::uintptr_t* buf, void* a1, void* a2, void* a3) {
    std::uintptr_t fn = buf[0];
    char* obj = reinterpret_cast<char*>(buf[2] + buf[1]);
    if (fn & 1) fn = *reinterpret_cast<std::uintptr_t*>(*reinterpret_cast<char**>(obj) + fn - 1);
    reinterpret_cast<void (*)(void*, void*, void*, void*)>(fn)(obj, a1, a2, a3);
}


// ---------------------------------------------------------------------------
// 0x14011fe70: db lookup != nullptr.
bool DbHas_14011fe70(void** self, void* key) { return sub_1405cf650(*self, key) != nullptr; }

// 0x14011fe90: db[key] = int32 (Variant::Set(int32)).
std::uint64_t DbSetInt_14011fe90(void** self, void* key, const std::int32_t* value) {
    std::int32_t v = *value;
    VariantRaw* var = static_cast<VariantRaw*>(sub_1405cfad0(*self, key));
    void* sig = var->sig;
    var->type = 9;
    GB_FIELD(std::int32_t, var->var, 0) = v;
    if (sig != nullptr) return sub_140088ca0(GB_FIELD(void*, sig, 8), var);
    return reinterpret_cast<std::uint64_t>(var);
}

// 0x14011fed0: db[key] = string (Variant::Set(string)).
std::uint64_t DbSetString_14011fed0(void** self, void* key, const void* value) {
    VariantRaw* var = static_cast<VariantRaw*>(sub_1405cfad0(*self, key));
    var->type = 2;
    sub_140ad2440(&var->str, value);
    void* sig = var->sig;
    if (sig != nullptr) return sub_140088ca0(GB_FIELD(void*, sig, 8), var);
    return reinterpret_cast<std::uint64_t>(sig);
}

// 0x14011ff20: sub_1405d7b90(*self, string(copy of name)).
void DbCallWithCopy_14011ff20(void** self, const RawString* name) {
    void* db = *self;
    LocalStr s;
    StrConstruct(&s.s, name->p, name->len);
    sub_1405d7b90(db, &s.s);
}

// ---------------------------------------------------------------------------
// 0x14011fff0: boost functor_manager<bind_t<void, mf1<void, NativeOnlineMenu,
// VariantList*>, list2<value<NativeOnlineMenu*>, arg<1>>>>::manage
// (functor stored in place, 24 bytes).
struct FunctionBuffer {
    void* ptr;                    // +0x00 obj_ptr / type
    std::uint16_t qualifiers;     // +0x08
    std::uint8_t unknown_0a[14];
};
static_assert(sizeof(FunctionBuffer) == 0x18);

void BindManage_14011fff0(const FunctionBuffer* in, FunctionBuffer* out, std::uint32_t op) {
    const void* ti = GB_GP(void, 0x140bda898);
    if (op == 4) {
    get_type:
        out->ptr = const_cast<void*>(ti);
        out->qualifiers = 0;
        return;
    }
    if (op <= 1) {
        std::memcpy(out, in, 0x18);
        return;
    }
    if (op == 2) return;
    if (op != 3) goto get_type;
    out->ptr = sub_140a847f0(out->ptr, ti) ? const_cast<FunctionBuffer*>(in) : nullptr;
}

// ---------------------------------------------------------------------------
// 0x140120080: std::vector<T*>::_M_realloc_append(T* const&).
struct PtrVector {
    void** begin;
    void** end;
    void** cap;
};

void PtrVectorReallocAppend_140120080(PtrVector* v, void* const* value) {
    void** old = v->begin;
    std::int64_t bytes = reinterpret_cast<char*>(v->end) - reinterpret_cast<char*>(old);
    std::uint64_t n = static_cast<std::uint64_t>(bytes >> 3);
    if (n == 0xfffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140bd9320));  // "vector::_M_realloc_append"
    std::uint64_t grow = n != 0 ? n : 1;
    std::uint64_t len = n + grow;
    if (len > 0xfffffffffffffffull) len = 0xfffffffffffffffull;
    std::uint64_t newBytes = len * 8;
    char* mem = static_cast<char*>(::operator new(newBytes));
    *reinterpret_cast<void**>(mem + bytes) = *value;
    if (bytes != 0) std::memcpy(mem, old, static_cast<std::size_t>(bytes));
    char* newEnd = mem + bytes + 8;
    if (old != nullptr)
        ::operator delete(old, static_cast<std::size_t>(reinterpret_cast<char*>(v->cap) - reinterpret_cast<char*>(old)));
    v->begin = reinterpret_cast<void**>(mem);
    v->end = reinterpret_cast<void**>(newEnd);
    v->cap = reinterpret_cast<void**>(mem + newBytes);
}

// ---------------------------------------------------------------------------
// 0x140120150..0x140120180: __gnu_cxx::__concurrence_*_error::what().
const char* ConcurrenceLockErrorWhat(const void*) { return GB_GP(const char, 0x140bd9340); }
const char* ConcurrenceUnlockErrorWhat(const void*) { return GB_GP(const char, 0x140bd9368); }
const char* ConcurrenceBroadcastErrorWhat(const void*) { return GB_GP(const char, 0x140bd9390); }
const char* ConcurrenceWaitErrorWhat(const void*) { return GB_GP(const char, 0x140bd93c0); }

// ---------------------------------------------------------------------------
// 0x140120190: construct an object of five std::function members; the last
// one stores `arg` in place (lambda capture), three others are empty-lambda
// functions with fixed managers/invokers.
struct StdFunctionRaw {
    void* data0;
    void* data1;
    void* manager;
    void* invoker;
};
static_assert(sizeof(StdFunctionRaw) == 0x20);

struct FunctionSet {
    StdFunctionRaw f[5];
};
static_assert(sizeof(FunctionSet) == 0xa0);

FunctionSet* FunctionSetInit_140120190(FunctionSet* self, void* arg) {
    self->f[0] = {nullptr, nullptr, nullptr, nullptr};
    self->f[4].data0 = arg;
    self->f[4].data1 = nullptr;
    self->f[1].data0 = nullptr;
    self->f[1].data1 = nullptr;
    self->f[3].data0 = nullptr;
    self->f[3].data1 = nullptr;
    // manager pointers come from the constant table at 0x140bda968
    self->f[4].manager = GB_G(void*, 0x140bda968);
    self->f[4].invoker = GB_GP(void, 0x14016a790);
    self->f[2].data0 = nullptr;
    self->f[2].data1 = nullptr;
    self->f[1].manager = nullptr;
    self->f[1].invoker = nullptr;
    self->f[3].manager = GB_G(void*, 0x140bda970);
    self->f[3].invoker = GB_GP(void, 0x14016a890);
    self->f[2].manager = GB_G(void*, 0x140bda978);
    self->f[2].invoker = GB_GP(void, 0x1401680e0);
    return self;
}

// ---------------------------------------------------------------------------
// 0x14011f000: entity attached and global (*0x140d09970) set: build
// VariantList(8.0f, Vector2(0,0), Variant(value)) and pass it to sub_140116290.
void MenuSendValue_14011f000(void* self, void* value) {
    if (F(void*, 0x38) == nullptr) return;
    if (*GB_G(void**, 0x140d09970) == nullptr) return;
    VariantRaw t0, t1, t2;
    t0.type = 1;
    StrInitEmpty(&t0.str);
    t0.sig = nullptr;
    GB_FIELD(std::uint32_t, t0.var, 0) = 0x41000000u;
    t1.type = 3;
    StrInitEmpty(&t1.str);
    t1.sig = nullptr;
    GB_FIELD(std::uint64_t, t1.var, 0) = 0;
    t2.type = 0;
    StrInitEmpty(&t2.str);
    t2.sig = nullptr;
    VariantGuard g0{&t0}, g1{&t1};
    {
        StrGuard sg{&t2.str};
        sub_140627e00(&t2, value);
        sg.armed = false;
    }
    VariantGuard g2{&t2};
    VariantList list;
    VariantAssign(&list.v[0], &t0);
    VariantAssign(&list.v[1], &t1);
    VariantAssign(&list.v[2], &t2);
    g2.armed = false;
    sub_140622750(&t2);
    g1.armed = false;
    sub_140622750(&t1);
    g0.armed = false;
    sub_140622750(&t0);
    sub_140116290(self, &list);
}

// ---------------------------------------------------------------------------
// 0x140120240: read a whole file into a std::vector<char> (result by hidden
// pointer): ifstream(path, in|ate|binary), tellg, sizes 1..0x4000000 only.
// The ifstream constructor/destructor are the libstdc++ ones (the original
// inlines them; out-of-line instances bind to the original image).
struct CharVector {
    char* begin;
    char* end;
    char* cap;
};
static_assert(sizeof(CharVector) == 0x18);

CharVector* ReadWholeFile_140120240(CharVector* result, const char* const* path) {
    // basic_ifstream(const char*, in | ate | binary) and ~basic_ifstream are
    // called out of line (original instances 0x140abdbf0 / 0x140abe600).
    alignas(16) unsigned char storage[sizeof(std::ifstream)];
    sub_140abdbf0(storage, *path, 14);
    struct StreamGuard {
        unsigned char* p;
        ~StreamGuard() { sub_140abe600(p); }
    } sgd{storage};
    std::ifstream& f = *reinterpret_cast<std::ifstream*>(storage);
    if ((f.rdstate() & 5) == 0) {
        std::streampos pos = f.tellg();
        std::int64_t size = static_cast<std::streamoff>(pos);
        if (static_cast<std::uint64_t>(size - 1) <= 0x3ffffffull) {
            char* buf = static_cast<char*>(::operator new(static_cast<std::size_t>(size)));
            buf[0] = 0;
            CharVector vec;
            vec.begin = buf;
            vec.cap = buf + size;
            char* end = buf + 1;
            if (size - 1 != 0) {
                std::memset(buf + 1, 0, static_cast<std::size_t>(size - 1));
                end = buf + size;
            }
            vec.end = end;
            struct BufGuard {
                char* p;
                std::int64_t n;
                ~BufGuard() { ::operator delete(p, static_cast<std::size_t>(n)); }
            } bg{buf, size};
            f.seekg(std::streampos(0));
            f.read(buf, size);
            if ((f.rdstate() & 5) != 0) {
                result->cap = nullptr;
                result->begin = nullptr;
                result->end = nullptr;
            } else {
                sub_140087ab0(result, &vec);
            }
            return result;
        }
    }
    result->cap = nullptr;
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}

// ---------------------------------------------------------------------------
// 0x140120db0: send "OnConsoleMessage" with the string of `msg` through
// sub_14014d450(*self, list, -1).  The list is 6 entries of 0x38 bytes
// (int64 type, std::string, 16 bytes).
struct NetVar {
    std::int64_t type;            // +0x00
    RawString str;                // +0x08
    std::uint8_t extra[16];       // +0x28
};
static_assert(offsetof(NetVar, str) == 0x08);
static_assert(sizeof(NetVar) == 0x38);

struct NetVarList {
    NetVar v[6];
    NetVarList() {
        for (int i = 0; i < 6; ++i) {
            v[i].type = 0;
            StrInitEmpty(&v[i].str);
            std::memset(v[i].extra, 0, 16);
        }
    }
    ~NetVarList() {
        for (int i = 5; i >= 0; --i) StrDispose(&v[i].str);
    }
};

void SendConsoleMessage_140120db0(void** self, const VariantRaw* msg) {
    NetVarList list;
    list.v[0].type = 2;
    sub_140acf670(&list.v[0].str, 0, 0, GB_GP(const char, 0x140bd94bc), 16);  // "OnConsoleMessage"
    GB_FIELD(std::int32_t, &list.v[1].type, 0) = 2;
    sub_140ad2440(&list.v[1].str, &msg->str);
    sub_14014d450(*self, &list, -1);
}

// ---------------------------------------------------------------------------
// 0x140123890: string result = GetVarWithDefault(*db, key, Variant(""))->str.
RawString* DbGetString_140123890(RawString* result, void** db, void* key) {
    void* d = *db;
    LocalStr empty;
    StrInitEmpty(&empty.s);
    VariantRaw def;
    StrInitEmpty(&def.str);
    def.sig = nullptr;
    def.type = 2;
    {
        StrGuard sg{&def.str};
        sub_140ad2440(&def.str, &empty.s);
        if (def.sig) sub_140088ca0(GB_FIELD(void*, def.sig, 8), &def);
        sg.armed = false;
    }
    VariantGuard gd{&def};
    VariantRaw* v = static_cast<VariantRaw*>(sub_1405cf700(d, key, &def));
    StrConstruct(result, v->str.p, v->str.len);
    return result;
}

// ---------------------------------------------------------------------------
// 0x140123a10: int32 = GetVarWithDefault(*db, key, Variant(int32 0)).
std::uint32_t DbGetInt_140123a10(void** db, void* key) {
    void* d = *db;
    VariantRaw def;
    StrInitEmpty(&def.str);
    def.sig = nullptr;
    def.type = 9;
    GB_FIELD(std::uint32_t, def.var, 0) = 0;
    VariantGuard gd{&def};
    VariantRaw* v = static_cast<VariantRaw*>(sub_1405cf700(d, key, &def));
    std::uint32_t r;
    if (v->type == 0) {
        void* sig = v->sig;
        v->type = 9;
        GB_FIELD(std::uint32_t, v->var, 0) = 0;
        if (sig == nullptr) {
            r = 0;
        } else {
            sub_140088ca0(GB_FIELD(void*, sig, 8), v);
            r = GB_FIELD(std::uint32_t, v->var, 0);
        }
    } else {
        r = GB_FIELD(std::uint32_t, v->var, 0);
    }
    return r;
}

// ---------------------------------------------------------------------------
// 0x140123ac0: VariantList(const Variant& a, const Variant& b) constructor.
void VariantListCtor2_140123ac0(VariantList* self, const VariantRaw* a, const VariantRaw* b) {
    for (int i = 0; i < kVariantListSize; ++i) VariantInit(&self->v[i]);
    struct Guard {
        VariantList* l;
        bool armed = true;
        ~Guard() {
            if (armed)
                for (int i = kVariantListSize - 1; i >= 0; --i) sub_140622750(&l->v[i]);
        }
    } g{self};
    VariantAssign(&self->v[0], a);
    VariantAssign(&self->v[1], b);
    g.armed = false;
}

// ---------------------------------------------------------------------------
// 0x140123d00: entity->"OnRender"(Vector2(0,0)) with "pos2d" (same body as
// 0x14011ec20 with the entity as argument).
void EntitySendRender_140123d00(void* entity) {
    if (entity == nullptr) return;
    VariantRaw t0;
    t0.type = 3;
    StrInitEmpty(&t0.str);
    t0.sig = nullptr;
    GB_FIELD(std::uint64_t, t0.var, 0) = 0;
    VariantGuard g0{&t0};
    VariantList list;
    VariantAssign(&list.v[0], &t0);
    g0.armed = false;
    sub_140622750(&t0);
    LocalStr name, var;
    var.s.p = var.s.buf;
    std::memcpy(var.s.buf, "pos2d", 6);
    var.s.len = 5;
    name.s.p = name.s.buf;
    std::memcpy(name.s.buf, "OnRender", 9);
    name.s.len = 8;
    sub_1405ec2b0(entity, &name.s, &list, &var.s);
}

}  // namespace gt::ui

GB_HOOK(0x14011caf0, gt::ui::MenuOnButton_14011caf0)
GB_HOOK(0x14011cd20, gt::ui::MenuActivateKeyboard_14011cd20)
GB_HOOK(0x14011cde0, gt::ui::MenuSendResetInput_14011cde0)
GB_HOOK(0x14011ebc0, gt::ui::MenuOpen_14011ebc0)
GB_HOOK(0x14011ec20, gt::ui::MenuSendRender_14011ec20)
GB_HOOK(0x14011fc40, gt::ui::Counter50_14011fc40)
GB_HOOK(0x14011fc80, gt::ui::LambdaManager_14011fc80)
GB_HOOK(0x14011fcc0, gt::ui::LambdaManager_14011fcc0)
GB_HOOK(0x14011fd00, gt::ui::LambdaManager_14011fd00)
GB_HOOK(0x14011fd40, gt::ui::LambdaManager_14011fd40)
GB_HOOK(0x14011fd80, gt::ui::LambdaManager_14011fd80)
GB_HOOK(0x14011fdc0, gt::ui::LambdaManager_14011fdc0)
GB_HOOK(0x14011fe00, gt::ui::LambdaManager_14011fe00)
GB_HOOK(0x14011fe40, gt::ui::BindInvoke_14011fe40)
GB_HOOK(0x14011fe70, gt::ui::DbHas_14011fe70)
GB_HOOK(0x14011fe90, gt::ui::DbSetInt_14011fe90)
GB_HOOK(0x14011fed0, gt::ui::DbSetString_14011fed0)
GB_HOOK(0x14011ff20, gt::ui::DbCallWithCopy_14011ff20)
GB_HOOK(0x14011fff0, gt::ui::BindManage_14011fff0)
GB_HOOK(0x140120080, gt::ui::PtrVectorReallocAppend_140120080)
GB_HOOK(0x140120150, gt::ui::ConcurrenceLockErrorWhat)
GB_HOOK(0x140120160, gt::ui::ConcurrenceUnlockErrorWhat)
GB_HOOK(0x140120170, gt::ui::ConcurrenceBroadcastErrorWhat)
GB_HOOK(0x140120180, gt::ui::ConcurrenceWaitErrorWhat)
GB_HOOK(0x140120190, gt::ui::FunctionSetInit_140120190)
GB_HOOK(0x14011f000, gt::ui::MenuSendValue_14011f000)
GB_HOOK(0x140120240, gt::ui::ReadWholeFile_140120240)
GB_HOOK(0x140120db0, gt::ui::SendConsoleMessage_140120db0)
GB_HOOK(0x140123890, gt::ui::DbGetString_140123890)
GB_HOOK(0x140123a10, gt::ui::DbGetInt_140123a10)
GB_HOOK(0x140123ac0, gt::ui::VariantListCtor2_140123ac0)
GB_HOOK(0x140123d00, gt::ui::EntitySendRender_140123d00)
