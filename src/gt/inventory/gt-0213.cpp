// Batch gt-0213 (0x1402e1800..0x1402e637c): TradeMenu helpers (std::function /
// boost::function managers of TradeMenu::VerifyInput lambdas, hex decoder,
// trade layout log, trade slot click handler, TradeSelectComponent dtors) and
// the touch-control layout helpers (TouchLeft/TouchRight/JumpButton...,
// TouchControlsBG, EmitVirtualKey component).  Translated from
// text/chunks/1402da530.asm (lines 6182..10170) with Hex-Rays as a hint.
#include <cstdarg>
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

using gt::inventory::CxxString;
using gt::inventory::Vec2f;

extern "C" {
// runtime / CRT
void* sub_140af2030(std::uint64_t size);                                    // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                            // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // basic_string::_M_create
void sub_140ad25d0(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                   std::uint64_t len2);                                     // basic_string::_M_mutate
void sub_140acf650(void* str);                                              // basic_string::_M_dispose
void sub_140ad2440(void* dst, const void* src);                             // basic_string::_M_assign
CxxString* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                         std::uint64_t len2);                               // basic_string::_M_replace
CxxString* sub_140ad1580(void* str, std::uint64_t pos, const char* s);      // basic_string::insert(pos, const char*)
CxxString* sub_140ad0ee0(void* str, const char* s);                         // basic_string::append(const char*)
void sub_140ad27c0(void* dst, void* src);                                   // basic_string(basic_string&&)
void sub_140077ea0(void* out, void* a, void* b);                            // operator+(string&&, const string&)
void sub_140075c40(void* out, const char* s, void* alloc);                  // basic_string(const char*, const allocator&)
void sub_1400883a0(void* str, const char* p, std::uint64_t n);              // basic_string::_M_construct(p, p + n)
void sub_140001770(void* out, std::uint32_t v);                             // std::to_string(unsigned)
void sub_140001520(void* out, std::int32_t v);                              // std::to_string(int)
int sub_1409d58e0(char* buf, std::uint64_t n, const char* fmt, va_list ap); // vsnprintf
bool sub_140a847f0(const void* a, const void* b);                           // std::type_info::operator==
[[noreturn]] void sub_140b999e0(const char* what);                          // std::__throw_invalid_argument
[[noreturn]] void sub_140b99a80(const char* what);                          // std::__throw_out_of_range
[[noreturn]] void sub_140b99940(const char* what);                          // std::__throw_logic_error
[[noreturn]] void sub_140b99cb0();                                          // std::__throw_bad_function_call
void sub_140b70b50(std::int32_t* saved_errno);                              // __stoa _Save_errno::~_Save_errno
void* gb213_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");
std::uint64_t gb213_strlen(const char* s) __asm__("strlen");
unsigned long gb213_strtoul(const char* s, char** end, int base) __asm__("strtoul");
int* gb213_errno() __asm__("_errno");

// original code
void* sub_14008a470(void* vec, const void* str);                // vector<string>::_M_realloc_append
void sub_1405ed160(void* comp);                                 // EntityComponent::~EntityComponent
void sub_1405eb320(void* comp);                                 // EntityComponent::EntityComponent
void* sub_1405e92c0(void* entity, void* comp);                  // Entity::AddComponent
void* sub_1405e9310(void* entity, void* name);                  // Entity::GetEntityByName
void* sub_1405e98f0(void* entity, void* name);                  // Entity::GetComponentByName
std::uint8_t* sub_1405cfad0(void* var_db, void* name);          // VariantDB::GetVar
std::int32_t* sub_1405cf650(void* var_db, void* name);          // VariantDB::GetVarIfExists
void sub_140088ca0(void* signal_impl, void* variant);           // Variant onChanged signal call
void sub_1405ec030(void* entity, void* fn_name, void* arg, void* param);
Vec2f* sub_1405faaa0(Vec2f* out, void* entity);                 // GetPos2DEntity
Vec2f* sub_1405fa930(Vec2f* out, void* entity);                 // GetSize2DEntity
Vec2f* sub_1405faf30(Vec2f* out, void* entity, const Vec2f* off);
void sub_1405fab70(void* entity, const Vec2f* v);               // SetPos2DEntity
void sub_1405face0(void* entity, const Vec2f* v);
void sub_1405f4700(void* entity, const float* rect4);
std::uint64_t sub_1405fad80(void* entity, int flag);
void sub_1405ee060(void* entity, float v, int a, int b);
void sub_1405ee5e0(void* entity, int ms, int a, float f, int b);
void sub_1405f3410(void* entity, int a, int b, int c);
void sub_1405f3ae0(void* entity, int a, int ms, int b, int c);
void sub_1405f3f70(void* entity, int ms, int c);
void sub_1405f1340(void* entity);
std::uint8_t* sub_140008d50();                                  // app singleton
void sub_140305160(const char* fmt, ...);                       // log
void sub_140078500(void* logger, void* str);
void sub_1402db850(void* self, const char* file);               // play sound
void sub_1402d2540(void* obj, std::uint32_t slot, Vec2f* pos);
void sub_1402ec640(void* self);
void* sub_1402e5470(void* owner, const char* name);
std::uint32_t sub_1402e5240(void* var_db);
std::uint64_t sub_1402e5640(void* self);
CxxString* sub_1402e47e0(CxxString* out, void* fn, std::uint64_t n, const char* fmt, ...);
}

namespace gt::inventory {
namespace {

using u8 = std::uint8_t;
using u8p = std::uint8_t*;
using u64 = std::uint64_t;

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

inline void DisposeInline(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

// Short literal written into the local buffer (the original stores immediates).
inline void SsoLit(CxxString* s, const char* lit, u64 n) {
    s->ptr = s->buf;
    for (u64 i = 0; i < n; ++i) s->buf[i] = lit[i];
    s->buf[n] = 0;
    s->length = n;
}

// Literal longer than 15 bytes: _M_create + copy, as the original inlines it.
inline void HeapLit(CxxString* s, const char* lit, u64 n) {
    u64 cap = n;
    s->ptr = s->buf;
    char* p = sub_140ad2550(s, &cap, 0);
    s->ptr = p;
    s->capacity = cap;
    for (u64 i = 0; i < n; ++i) p[i] = lit[i];
    s->ptr[cap] = 0;
    s->length = cap;
}

// Local string whose cleanup (normal and unwind) is the inline dispose.
struct LStr {
    CxxString s;
    LStr() { s.ptr = s.buf; s.length = 0; s.buf[0] = 0; }
    ~LStr() { DisposeInline(&s); }
};

// Local string whose cleanup is the out-of-line _M_dispose; `live` tracks
// whether it has been constructed and not yet destroyed.
struct OStr {
    CxxString s;
    bool live = false;
    void Kill() {
        live = false;
        sub_140acf650(&s);
    }
    ~OStr() {
        if (live) sub_140acf650(&s);
    }
};

// Same with inline dispose.
struct IStr {
    CxxString s;
    bool live = false;
    void Kill() {
        live = false;
        DisposeInline(&s);
    }
    ~IStr() {
        if (live) DisposeInline(&s);
    }
};

// Unwind-only cleanup of a string the function does not own on success.
struct UnwindDispose {
    CxxString* s;
    bool armed;
    ~UnwindDispose() {
        if (armed) sub_140acf650(s);
    }
};

struct ErrnoUnwind {
    std::int32_t* saved;
    ~ErrnoUnwind() { sub_140b70b50(saved); }
};

// Variant::Set(uint32) as inlined: read the signal, store type 5 + value, fire.
inline void VarSetU32(u8p var, std::uint32_t v) {
    u8p sig = F<u8p>(var, 0x40);
    F<std::int32_t>(var, 0) = 5;
    F<std::uint32_t>(var, 0x10) = v;
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
}

struct StrVec {
    CxxString* begin;
    CxxString* finish;
    CxxString* eos;
};

// vector<string>::push_back(const string&) fast path (copy-construct at end).
inline void VecPushBack(StrVec* v, const CxxString* src) {
    CxxString* fin = v->finish;
    if (fin == v->eos) {
        sub_14008a470(v, src);
        return;
    }
    u64 n = src->length;
    char* d = fin->buf;
    fin->ptr = d;
    const char* sp = src->ptr;
    u64 k = n;
    if (n > 15) {
        d = sub_140ad2550(fin, &k, 0);
        fin->ptr = d;
        fin->capacity = k;
    }
    if (k == 0) {
        d[0] = sp[0];
    } else if (k + 1 != 0) {
        gb213_memcpy(d, sp, k + 1);
    }
    fin->length = k;
    v->finish = fin + 1;
}

// boost::function functor_manager for a 24-byte trivially copyable functor
// stored in the small buffer.
inline void BoostSmallManager(const u8* in, u8* out, std::uint32_t op, const void* ti) {
    if (op != 4) {
        if (op <= 1) {
            F<u64>(out, 0) = F<u64>(in, 0);
            F<u64>(out, 8) = F<u64>(in, 8);
            F<u64>(out, 0x10) = F<u64>(in, 0x10);
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            bool eq = sub_140a847f0(F<const void*>(out, 0), ti);
            F<const void*>(out, 0) = eq ? in : nullptr;
            return;
        }
    }
    F<const void*>(out, 0) = ti;
    F<std::uint16_t>(out, 8) = 0;
}

// std::function manager of an empty / locally stored lambda.
inline bool LocalLambdaManager(void** dest, void** src, int op, const void* ti) {
    if (op == 0) {
        *dest = const_cast<void*>(ti);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return false;
}

// Bound pointer-to-member call: {pmf, adj, object}.
// The original tail-jumps (jmp *%rax), so the callee's rax is the result.
inline u64 InvokeBoundPmf(u8p b) {
    std::uintptr_t fn = F<std::uintptr_t>(b, 0);
    u8p self = F<u8p>(b, 0x10) + F<std::intptr_t>(b, 8);
    if (fn & 1) fn = *reinterpret_cast<std::uintptr_t*>(F<std::uintptr_t>(self, 0) + fn - 1);
    return reinterpret_cast<u64 (*)(void*)>(fn)(self);
}

inline float MinSS(float a, float b) { return a < b ? a : b; }
inline float MaxSS(float a, float b) { return a > b ? a : b; }

template <class Sig>
inline Sig* FnAt(u8p obj, std::uintptr_t off) {
    return F<Sig*>(obj, off);
}

// Entity::GetComponentByName with a temporary std::string(const char*).
inline void* GetCompOut(void* ent, const char* name) {
    OStr t;
    char alloc;
    sub_140075c40(&t.s, name, &alloc);
    t.live = true;
    void* r = sub_1405e98f0(ent, &t.s);
    t.Kill();
    return r;
}

inline void SetDisabled(u8p comp, std::uint32_t v) {
    OStr t;
    char alloc;
    sub_140075c40(&t.s, GB_GP(const char, 0x140c1c1d8), &alloc);  // "disabled"
    t.live = true;
    u8p var = sub_1405cfad0(comp + 0x40, &t.s);
    VarSetU32(var, v);
    t.Kill();
}

}  // namespace

// ---- trivial std::function invokers -------------------------------------
void sub_1402e1800() {}
std::int32_t sub_1402e1810() { return 4; }
void sub_1402e1820() {}
void sub_1402e1830() {}
std::int32_t sub_1402e1840() { return 4; }
void sub_1402e1850() {}

// _M_manager of TradeMenu::VerifyInput(NativeInventoryMenu&)::{lambda(std::string const&)#1}
bool VerifyInputLambda1_Manager(void** dest, void** src, int op) {
    return LocalLambdaManager(dest, src, op, GB_GP(void, 0x140c1d3d8));
}
// ... {lambda()#1}
bool VerifyInputLambda0_Manager(void** dest, void** src, int op) {
    return LocalLambdaManager(dest, src, op, GB_GP(void, 0x140c1d3c8));
}
// ... {lambda(std::string const&)#2}
bool VerifyInputLambda2_Manager(void** dest, void** src, int op) {
    return LocalLambdaManager(dest, src, op, GB_GP(void, 0x140c1d3b8));
}

u64 BoundPmfInvoke_1920(u8p b) { return InvokeBoundPmf(b); }
u64 BoundPmfInvoke_1940(u8p b) { return InvokeBoundPmf(b); }

// std::function manager of a 24-byte heap-stored functor.
bool HeapFunctor24_Manager(u8p* dest, u8p* src, int op) {
    if (op == 0) {
        *dest = GB_GP(u8, 0x140c1d478);
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        u8p s = *src;
        u8p p = static_cast<u8p>(sub_140af2030(0x18));
        F<u64>(p, 0) = F<u64>(s, 0);
        F<u64>(p, 8) = F<u64>(s, 8);
        F<u64>(p, 0x10) = F<u64>(s, 0x10);
        *dest = p;
    } else if (op == 3) {
        if (*dest != nullptr) sub_140af1ff0(*dest, 0x18);
    }
    return false;
}

// 0x1402e19f0: decode a string of hex digit pairs (std::stoul(pair, 0, 16)).
CxxString* HexDecode(CxxString* out, const CxxString* hex) {
    out->buf[0] = 0;
    out->ptr = out->buf;
    out->length = 0;
    UnwindDispose og{out, true};
    u64 len = hex->length;
    if (len == 1) {
        if (hex->ptr[0] == '-') {
            og.armed = false;
            return out;
        }
    } else if (len == 0) {
        og.armed = false;
        return out;
    }
    for (u64 i = 0; i < len; i += 2) {
        CxxString chunk;
        const char* src = hex->ptr + i;
        u64 rem = len - i;
        u64 n = 2;
        chunk.ptr = chunk.buf;
        if (rem <= n) n = rem;
        if (rem == 1) {
            chunk.buf[0] = src[0];
        } else {
            chunk.buf[0] = src[0];
            chunk.buf[1] = src[1];
        }
        chunk.buf[n] = 0;
        char* s = chunk.ptr;
        chunk.length = n;
        UnwindDispose cg{&chunk, true};
        std::int32_t saved = *gb213_errno();
        *gb213_errno() = 0;
        char* end;
        unsigned long v = gb213_strtoul(s, &end, 16);
        if (s == end) sub_140b999e0(GB_GP(const char, 0x140c1bdc0));  // "stoul"
        if (*gb213_errno() == 34) {
            ErrnoUnwind eg{&saved};
            sub_140b99a80(GB_GP(const char, 0x140c1bdc0));
        }
        if (*gb213_errno() == 0) *gb213_errno() = saved;
        u64 l = out->length;
        char* p = out->ptr;
        u64 cap = (p == out->buf) ? 15 : out->capacity;
        if (cap < l + 1) {
            sub_140ad25d0(out, l, 0, nullptr, 1);
            p = out->ptr;
        }
        p[l] = static_cast<char>(v);
        out->ptr[l + 1] = 0;
        out->length = l + 1;
        cg.armed = false;
        DisposeInline(&chunk);
        len = hex->length;
    }
    og.armed = false;
    return out;
}

// 0x1402e1c00: "Trade layout entity %s %.9g %.9g %.9g %.9g"
void LogTradeLayoutEntity(const char* name, void* entity) {
    Vec2f pos, size;
    sub_1405faaa0(&pos, entity);
    sub_1405fa930(&size, entity);
    sub_140305160(GB_GP(const char, 0x140c1bdc8), name, static_cast<double>(pos.x),
                  static_cast<double>(pos.y), static_cast<double>(size.x),
                  static_cast<double>(size.y));
}

// 0x1402e1c80: lambda [&vec](const std::string& s) { vec.push_back(s); }
void PushBackLambda_Invoke(StrVec** closure, const CxxString* s) { VecPushBack(*closure, s); }

// 0x1402e1d80: lambda [obj](const std::string& s) { obj->strings_168.push_back(s); }
void PushBack168Lambda_Invoke(u8p* closure, const CxxString* s) {
    VecPushBack(reinterpret_cast<StrVec*>(*closure + 0x168), s);
}

void BoostManager_1e80(const u8* in, u8* out, std::uint32_t op) {
    BoostSmallManager(in, out, op, GB_GP(void, 0x140c1d3a8));
}
void BoostManager_1f10(const u8* in, u8* out, std::uint32_t op) {
    BoostSmallManager(in, out, op, GB_GP(void, 0x140c1d398));
}

// TradeSelectComponent::~TradeSelectComponent (D1 / D0)
void TradeSelectComponent_Dtor(void** self) {
    *self = GB_G(char*, 0x140d07f20) + 0x10;
    sub_1405ed160(self);
}
void TradeSelectComponent_DeletingDtor(void** self) {
    *self = GB_G(char*, 0x140d07f20) + 0x10;
    sub_1405ed160(self);
    sub_140af1ff0(self, 0xb0);
}

// 0x1402e2d50: text of the entity's TextBoxRender (or TextRender) component.
CxxString* GetEntityText(CxxString* out, void* entity) {
    LStr t;
    SsoLit(&t.s, "TextBoxRender", 13);
    u8p comp = static_cast<u8p>(sub_1405e98f0(entity, &t.s));
    DisposeInline(&t.s);
    t.s.ptr = t.s.buf;
    if (comp == nullptr) {
        SsoLit(&t.s, "TextRender", 10);
        comp = static_cast<u8p>(sub_1405e98f0(entity, &t.s));
        DisposeInline(&t.s);
        t.s.ptr = t.s.buf;
    }
    SsoLit(&t.s, "text", 4);
    u8p var = sub_1405cfad0(comp + 0x40, &t.s);
    out->ptr = out->buf;
    sub_1400883a0(out, F<const char*>(var, 0x20), F<u64>(var, 0x28));
    return out;
}

// 0x1402e4720: lambda(bool) counting calls; clears *flag unless the menu's
// entity is "TradeMenuOLD" and the menu's +0x198 is 0.
struct CountLambdaCaps {
    std::int32_t* counter;
    u8* flag;
    u8p menu;
};
void CountLambda_Invoke(CountLambdaCaps** closure, const u8* arg) {
    CountLambdaCaps* c = *closure;
    u8 a = *arg;
    ++*c->counter;
    if (a == 0) {
        *c->flag = 0;
        return;
    }
    u8p ent = F<u8p>(c->menu, 0xa0);
    if (ent == nullptr) {
        *c->flag = 0;
        return;
    }
    CxxString name;
    name.ptr = name.buf;
    sub_1400883a0(&name, F<const char*>(ent, 0x28), F<u64>(ent, 0x30));
    if (name.length != 12 || F<u64>(name.ptr, 0) != 0x6e654d6564617254ull ||
        F<std::uint32_t>(name.ptr, 8) != 0x444c4f75u || F<std::int32_t>(c->menu, 0x198) != 0) {
        *c->flag = 0;
    }
    DisposeInline(&name);
}

// 0x1402e47e0: __gnu_cxx::__to_xstring<std::string>(vsnprintf, 58, "%f", ...)
// (constprop: the format and size are fixed).
CxxString* FloatToString(CxxString* out, void* fn, u64 n, const char* fmt, ...) {
    (void)fn;
    (void)n;
    char buf[64];
    va_list ap;
    va_start(ap, fmt);
    int r = sub_1409d58e0(buf, 0x3a, GB_GP(const char, 0x140c1c0a8), ap);
    va_end(ap);
    char* d = out->buf;
    out->length = 0;
    u64 len = static_cast<u64>(static_cast<std::int64_t>(r));
    out->ptr = d;
    u64 cap = len;
    if (len > 15) {
        d = sub_140ad2550(out, &cap, 0);
        out->ptr = d;
        out->capacity = cap;
        gb213_memcpy(d, buf, len);
        len = cap;
        d = out->ptr;
    } else if (len == 1) {
        out->buf[0] = buf[0];
    } else if (len != 0) {
        gb213_memcpy(d, buf, len);
        len = cap;
        d = out->ptr;
    }
    d[len] = 0;
    out->length = len;
    return out;
}

// 0x1402e48a0: trade slot touch handler.
void TradeSlot_OnTouch(u8p self, u8p arg) {
    u8p T = F<u8p>(self, 0xa8);
    if (F<void*>(T, 0xa0) == nullptr) return;
    std::uint32_t val;
    bool log_touch;
    if (F<std::int32_t>(arg, 0x90) == 0) {
        u8p sig = F<u8p>(arg, 0xd0);
        F<std::int32_t>(arg, 0x90) = 5;
        F<std::uint32_t>(arg, 0xa0) = 0;
        if (sig != nullptr) {
            sub_140088ca0(F<void*>(sig, 8), arg + 0x90);
            T = F<u8p>(self, 0xa8);
        }
        val = F<std::uint32_t>(arg, 0xa0);
        log_touch = F<void*>(T, 0x160) != nullptr;
    } else {
        log_touch = F<void*>(T, 0x160) != nullptr;
        val = log_touch ? F<std::uint32_t>(arg, 0xa0) : 0;
    }
    if (log_touch) {
        // std::string("touch|") + std::to_string(val)
        IStr s130;
        sub_140001770(&s130.s, val);
        s130.live = true;
        CxxString* r = sub_140acf670(&s130.s, 0, 0, GB_GP(const char, 0x140c1c0ab), 6);
        IStr s110;
        s110.s.ptr = s110.s.buf;
        if (r->ptr == r->buf) {
            u64 L = r->length;
            std::uint32_t k = static_cast<std::uint32_t>(L + 1) & 0x3f;
            for (std::uint32_t i = 0; i < k; ++i) s110.s.buf[i] = r->buf[i];
            s110.s.length = L;
        } else {
            s110.s.ptr = r->ptr;
            s110.s.capacity = r->capacity;
            s110.s.length = r->length;
        }
        r->buf[0] = 0;
        void* lg = F<void*>(T, 0x160);
        r->ptr = r->buf;
        r->length = 0;
        s110.live = true;
        if (lg != nullptr) sub_140078500(lg, &s110.s);
        s110.Kill();
        s130.Kill();
    }
    sub_140008d50();
    T = F<u8p>(self, 0xa8);
    if (F<void*>(T, 0x160) != nullptr) {
        IStr s;
        char alloc;
        sub_140075c40(&s.s, GB_GP(const char, 0x140c1c0b2), &alloc);  // "bob|-10|0|100"
        s.live = true;
        void* lg = F<void*>(T, 0x160);
        if (lg != nullptr) sub_140078500(lg, &s.s);
        s.Kill();
    }
    sub_1405ee060(F<void*>(self, 0x38), GB_G(float, 0x140c1d510), 0, 100);
    u8p R = F<u8p>(self, 0xa8);
    bool same_owner;
    if (R[0x158] != 0) {
        if (R[0x159] == 0) return;
        same_owner = F<std::int32_t>(self, 0x98) == F<std::int32_t>(R, 0x100);
    } else {
        u8p app = sub_140008d50();
        u8p node = F<u8p>(app, 0xed80);
        if (node == nullptr) return;
        u8p hdr = app + 0xed78;
        std::int32_t key = F<std::int32_t>(app, 0xedb8);
        u8p best = hdr;
        while (node != nullptr) {
            if (key > F<std::int32_t>(node, 0x20)) {
                node = F<u8p>(node, 0x18);
            } else {
                best = node;
                node = F<u8p>(node, 0x10);
            }
        }
        if (hdr == best) return;
        if (F<std::int32_t>(best, 0x20) > key) return;
        same_owner = F<std::int32_t>(self, 0x98) == F<std::int32_t>(F<u8p>(self, 0xa8), 0x100);
    }

    const char* click = GB_GP(const char, 0x140c1c0c0);  // "audio/click.wav"
    if (same_owner) {
        sub_1402db850(self, click);
        T = F<u8p>(self, 0xa8);
        if (F<void*>(T, 0x160) != nullptr) {
            OStr s130;
            sub_140001520(&s130.s, F<std::int32_t>(self, 0x9c));
            s130.live = true;
            CxxString* r = sub_140ad1580(&s130.s, 0, GB_GP(const char, 0x140c1c0d0));  // "own_slot|"
            OStr s110;
            sub_140ad27c0(&s110.s, r);
            s110.live = true;
            void* lg = F<void*>(T, 0x160);
            if (lg != nullptr) sub_140078500(lg, &s110.s);
            s110.Kill();
            s130.Kill();
        }
        T = F<u8p>(self, 0xa8);
        std::int32_t idx = F<std::int32_t>(self, 0x9c);
        if (idx != 0) {
            OStr sf0;
            sub_140001520(&sf0.s, idx);
            sf0.live = true;
            CxxString* r = sub_140ad1580(&sf0.s, 0, GB_GP(const char, 0x140c1c0da));  // "action|rem_trade\nitemID|"
            OStr s110;
            sub_140ad27c0(&s110.s, r);
            s110.live = true;
            CxxString* r2 = sub_140ad0ee0(&s110.s, GB_GP(const char, 0x140c1c0f3));  // "\n"
            OStr s130;
            sub_140ad27c0(&s130.s, r2);
            s130.live = true;
            if (F<void*>(T, 0x28) == nullptr) sub_140b99cb0();
            FnAt<void(void*, void*)>(T, 0x30)(T + 0x18, &s130.s);
            s130.Kill();
            s110.Kill();
            sf0.Kill();
            return;
        }
        if (F<void*>(T, 0x48) == nullptr) sub_140b99cb0();
        if (FnAt<std::int32_t(void*)>(T, 0x50)(T + 0x38) == 0) {
            OStr s;
            char alloc;
            sub_140075c40(&s.s, GB_GP(const char, 0x140c1c110), &alloc);  // "Select one of your items first!"
            s.live = true;
            if (F<void*>(T, 0x68) == nullptr) sub_140b99cb0();
            FnAt<void(void*, void*)>(T, 0x70)(T + 0x58, &s.s);
            s.Kill();
            return;
        }
        if (F<void*>(T, 0x48) == nullptr) sub_140b99cb0();
        std::uint32_t item = static_cast<std::uint32_t>(FnAt<std::int32_t(void*)>(T, 0x50)(T + 0x38));
        OStr sf0;
        sub_140001770(&sf0.s, item);
        sf0.live = true;
        CxxString* r = sub_140ad1580(&sf0.s, 0, GB_GP(const char, 0x140c1c0f5));  // "action|mod_trade\nitemID|"
        OStr s110;
        sub_140ad27c0(&s110.s, r);
        s110.live = true;
        CxxString* r2 = sub_140ad0ee0(&s110.s, GB_GP(const char, 0x140c1c0f3));  // "\n"
        OStr s130;
        sub_140ad27c0(&s130.s, r2);
        s130.live = true;
        if (F<void*>(T, 0x28) == nullptr) sub_140b99cb0();
        FnAt<void(void*, void*)>(T, 0x30)(T + 0x18, &s130.s);
        s130.Kill();
        s110.Kill();
        sf0.Kill();
        return;
    }

    if (F<std::int32_t>(self, 0x9c) == 0) {
        sub_1402db850(self, GB_GP(const char, 0x140c1c130));  // "audio/cant_place_tile.wav"
        return;
    }
    sub_1402db850(self, click);
    Vec2f zero;
    F<u64>(&zero, 0) = 0;
    Vec2f p40;
    sub_1405faf30(&p40, F<void*>(self, 0x38), &zero);
    Vec2f sz;
    sub_1405fa930(&sz, F<void*>(self, 0x38));
    float y = p40.y;
    float yy = 0.0f + y;
    float xx = p40.x + 0.5f * sz.x;
    T = F<u8p>(self, 0xa8);
    if (F<void*>(T, 0x160) != nullptr) {
        void* fnp = GB_GP(void, 0x1402d8f40);
        const char* ffmt = GB_GP(const char, 0x140c1c0a8);
        OStr s70;
        sub_1402e47e0(&s70.s, fnp, 0x3a, ffmt, static_cast<double>(yy - y));
        s70.live = true;
        float dx = xx - p40.x;
        Vec2f sz2;
        sub_1405fa930(&sz2, F<void*>(self, 0x38));
        float q = dx / sz2.x;
        OStr sd0;
        sub_1402e47e0(&sd0.s, fnp, 0x3a, ffmt, static_cast<double>(q));
        sd0.live = true;
        OStr s130;
        sub_140001520(&s130.s, F<std::int32_t>(self, 0x9c));
        s130.live = true;
        CxxString* r = sub_140acf670(&s130.s, 0, 0, GB_GP(const char, 0x140c1c14a), 6);  // "label|"
        OStr s110;
        sub_140ad27c0(&s110.s, r);
        s110.live = true;
        r = sub_140ad0ee0(&s110.s, GB_GP(const char, 0x140c1c151));  // "|"
        OStr sf0;
        sub_140ad27c0(&sf0.s, r);
        sf0.live = true;
        OStr sb0;
        sub_140077ea0(&sb0.s, &sf0.s, &sd0.s);
        sb0.live = true;
        r = sub_140ad0ee0(&sb0.s, GB_GP(const char, 0x140c1c151));
        OStr s90;
        sub_140ad27c0(&s90.s, r);
        s90.live = true;
        OStr s50;
        sub_140077ea0(&s50.s, &s90.s, &s70.s);
        s50.live = true;
        void* lg = F<void*>(T, 0x160);
        if (lg != nullptr) sub_140078500(lg, &s50.s);
        s50.Kill();
        s90.Kill();
        sb0.Kill();
        sf0.Kill();
        s110.Kill();
        s130.Kill();
        sd0.Kill();
        s70.Kill();
    }
    T = F<u8p>(self, 0xa8);
    Vec2f pos{xx, yy};
    sub_1402d2540(F<void*>(T, 0x10), F<std::uint32_t>(self, 0x9c), &pos);
}

// 0x1402e5180: basic_string::_M_construct(const char* beg, const char* end).
void StringConstructRange(CxxString* s, const char* beg, const char* end) {
    u64 n = static_cast<u64>(end - beg);
    u64 c = n;
    if (n > 15) {
        char* p = sub_140ad2550(s, &c, 0);
        s->ptr = p;
        s->capacity = c;
        gb213_memcpy(p, beg, n);
    } else {
        char* p = s->ptr;
        if (n == 1) {
            p[0] = beg[0];
        } else if (n == 0) {
            p[0] = 0;
            s->length = 0;
            return;
        } else {
            gb213_memcpy(p, beg, n);
        }
    }
    s->ptr[c] = 0;
    s->length = c;
}

// 0x1402e5240: "touch_movement_scale" clamped to [75, 125], default 100.
std::uint32_t GetTouchMovementScale(void* var_db) {
    CxxString name;
    HeapLit(&name, "touch_movement_scale", 20);
    std::int32_t* v = sub_1405cf650(var_db, &name);
    DisposeInline(&name);
    if (v == nullptr || v[0] != 5) return 100;
    std::uint32_t r = static_cast<std::uint32_t>(v[4]);
    if (r > 0x7d) r = 0x7d;
    if (r < 0x4b) r = 0x4b;
    return r;
}

// 0x1402e5300: add an "EmitVirtualKey" component with a keycode.
void* AddEmitVirtualKey(void* entity, std::int32_t keycode) {
    if (entity == nullptr) return nullptr;
    u8p comp = static_cast<u8p>(sub_140af2030(0xa8));
    {
        // landing pad 0x1402e5450: operator delete(comp, 0xa8) if the ctor throws
        struct CtorGuard {
            u8p comp;
            bool armed;
            ~CtorGuard() {
                if (armed) sub_140af1ff0(comp, 0xa8);
            }
        } cg{comp, true};
        sub_1405eb320(comp);
        cg.armed = false;
    }
    CxxString name;
    F<void*>(comp, 0) = GB_GP(void, 0x140c1d360);
    SsoLit(&name, "EmitVirtualKey", 14);
    {
        struct Guard {
            CxxString* name;
            u8p comp;
            bool armed;
            ~Guard() {
                if (!armed) return;
                sub_140acf650(name);
                sub_1405ed160(comp);
                sub_140af1ff0(comp, 0xa8);
            }
        } g{&name, comp, true};
        sub_140ad2440(comp + 0x18, &name);
        g.armed = false;
    }
    DisposeInline(&name);
    u8p r = static_cast<u8p>(sub_1405e92c0(entity, comp));
    LStr kc;
    SsoLit(&kc.s, "keycode", 7);
    u8p var = sub_1405cfad0(r + 0x40, &kc.s);
    VarSetU32(var, static_cast<std::uint32_t>(keycode));
    return r;
}

// 0x1402e5470: (*owner)->GetEntityByName(std::string(name)).
void* GetChildByName(void** owner, const char* name) {
    void* root = *owner;
    if (root == nullptr) return root;
    CxxString s;
    s.ptr = s.buf;
    if (name == nullptr) sub_140b99940(GB_GP(const char, 0x140c1c158));
    u64 n = gb213_strlen(name);
    u64 c = n;
    if (n > 15) {
        char* p = sub_140ad2550(&s, &c, 0);
        s.ptr = p;
        s.capacity = c;
        gb213_memcpy(p, name, n);
        s.ptr[c] = 0;
        s.length = c;
    } else if (n == 1) {
        s.buf[1] = 0;
        s.length = 1;
        s.buf[0] = name[0];
        return sub_1405e9310(root, &s);
    } else if (n == 0) {
        s.buf[0] = 0;
        s.length = 0;
        return sub_1405e9310(root, &s);
    } else {
        gb213_memcpy(s.buf, name, n);
        s.ptr[c] = 0;
        s.length = c;
    }
    void* r = sub_1405e9310(root, &s);
    DisposeInline(&s);
    return r;
}

// 0x1402e55c0
void TouchControls_Refresh55c0(u8p self) {
    if (F<void*>(self, 0x28) != nullptr) FnAt<void(void*)>(self, 0x30)(self + 0x18);
    void* root = F<void*>(self, 0);
    if (root == nullptr) return;
    CxxString s;
    SsoLit(&s, "TouchControlsBG", 15);
    if (sub_1405e9310(root, &s) != nullptr) sub_1402ec640(self);
}

// 0x1402e5640: lay out the touch controls (TouchLeft/TouchRight pads, jump and
// punch buttons) and enable/disable the wide jump button.
std::uint64_t TouchControls_Layout(u8p self) {
    std::uint32_t add;
    {
        LStr nm;
        SsoLit(&nm.s, "addJump", 7);
        u8p var = sub_1405cfad0(F<void*>(self, 0x10), &nm.s);
        add = F<std::uint32_t>(var, 0);
        if (add == 0) {
            F<std::int32_t>(var, 0) = 5;
            F<std::uint32_t>(var, 0x10) = 0;
            u8p sig = F<u8p>(var, 0x40);
            if (sig != nullptr) {
                sub_140088ca0(F<void*>(sig, 8), var);
                add = F<std::uint32_t>(var, 0x10);
            }
        } else {
            add = F<std::uint32_t>(var, 0x10);
        }
    }
    void* L = sub_1402e5470(self, "TouchLeft");
    void* R = sub_1402e5470(self, "TouchRight");
    if (L == nullptr || R == nullptr) return reinterpret_cast<std::uint64_t>(R);

    if (self[0x48] == 0) {
        std::uint32_t ts = sub_1402e5240(F<void*>(self, 0x10));
        if (ts != F<std::uint32_t>(self, 0x98)) {
            F<std::uint32_t>(self, 0x98) = ts;
            float sc = 0.01f * static_cast<float>(static_cast<std::int32_t>(ts));
            float f90 = F<float>(self, 0x90);
            float f94 = F<float>(self, 0x94);
            F<float>(self, 0x8c) = sc;
            float x7 = f90;
            if (ts > 100) {
                float f40 = F<float>(self, 0x40);
                if (f40 > 0.0f) {
                    float h = f90 * 0.5f;
                    float two = f40 + f40;
                    float m = (f94 - h) / two;
                    m = MinSS(m, sc);
                    F<float>(self, 0x8c) = m;
                    float t = (f94 - two * m) - h;
                    t = t * 0.5f;
                    t = MaxSS(t, 0.0f);
                    t = MinSS(t, f90);
                    x7 = t;
                }
            }
            void* pads[2] = {L, R};
            for (int i = 0; i < 2; ++i) {
                void* e = pads[i];
                Vec2f p;
                sub_1405faaa0(&p, e);
                if (L == e) {
                    p.x = x7;
                } else {
                    p.x = f94 - x7;
                }
                sub_1405fab70(e, &p);
            }
            void* JW = sub_1402e5470(self, "JumpWideButton");
            void* JB = sub_1402e5470(self, "JumpButton");
            void* PB = sub_1402e5470(self, "PunchButton");
            Vec2f v;
            float k = F<float>(self, 0x8c);
            v.x = k * F<float>(self, 0x54);
            v.y = k * F<float>(self, 0x58);
            sub_1405face0(L, &v);
            k = F<float>(self, 0x8c);
            v.x = k * F<float>(self, 0x5c);
            v.y = k * F<float>(self, 0x60);
            sub_1405face0(R, &v);
            k = F<float>(self, 0x8c);
            v.x = k * F<float>(self, 0x64);
            v.y = k * F<float>(self, 0x68);
            sub_1405face0(JW, &v);
            v.x = F<float>(self, 0x6c) * sc;
            v.y = F<float>(self, 0x70) * sc;
            sub_1405face0(JB, &v);
            v.x = sc * F<float>(self, 0x74);
            v.y = sc * F<float>(self, 0x78);
            sub_1405face0(PB, &v);
            float a = F<float>(self, 0x40) * F<float>(self, 0x8c);
            float b = F<float>(self, 0x88) * sc;
            float rect[4];
            rect[3] = 0.0f;
            rect[0] = a / 3.5f;
            rect[1] = a / 5.0f;
            rect[2] = rect[0];
            sub_1405f4700(JW, rect);
            float r7 = b * 0.5f;
            float r8 = b * 0.25f;
            void* btns[2] = {JB, PB};
            for (int i = 0; i < 2; ++i) {
                float q[4];
                q[0] = 0.0f;
                q[2] = 0.0f;
                q[1] = r8;
                q[3] = r7;
                sub_1405f4700(btns[i], q);
            }
        }
    }

    float u = F<float>(self, 0x40) * F<float>(self, 0x8c);
    float c = 0.5f;
    if (add == 0) c = 0.1f;
    float cu = c * u;
    Vec2f p50, s58, p60, s80;
    sub_1405faaa0(&p50, R);
    float a = p50.x;
    sub_1405fa930(&s58, R);
    float v55 = a - s58.x;
    sub_1405faaa0(&p60, L);
    float b = p60.x;
    sub_1405fa930(&s80, L);
    b = b + s80.x;
    float d = (v55 - b) * 0.5f;
    float h = u * 0.5f;
    float rl[4] = {h, cu, d, h};
    sub_1405f4700(L, rl);
    float rr[4] = {d, cu, h, h};
    sub_1405f4700(R, rr);

    void* root = F<void*>(self, 0);
    {
        LStr s60;
        char alloc;
        sub_140075c40(&s60.s, "JumpWideButton", &alloc);
        u8p jw = static_cast<u8p>(sub_1405e9310(root, &s60.s));
        if (jw != nullptr) {
            std::uint32_t dis = add != 0 ? 0u : 1u;
            u8p comp = static_cast<u8p>(GetCompOut(jw, "Button2D"));
            if (comp == nullptr) comp = static_cast<u8p>(GetCompOut(jw, "TouchDrag"));
            if (comp != nullptr) SetDisabled(comp, dis);
            comp = static_cast<u8p>(GetCompOut(jw, "TouchHandlerArcade"));
            if (add != 0) {
                if (comp != nullptr) SetDisabled(comp, 0);
            } else {
                if (comp != nullptr) SetDisabled(comp, 1);
                comp = static_cast<u8p>(GetCompOut(jw, "EmitVirtualKey"));
                if (comp != nullptr) SetDisabled(comp, 1);
            }
        }
    }
    void* jw2 = sub_1402e5470(self, "JumpWideButton");
    return sub_1405fad80(jw2, add != 0);
}

// 0x1402e60c0: show/hide TouchControlsBG, then re-layout.
std::uint64_t TouchControls_ShowBG(u8p self, std::uint8_t show) {
    void* bg = sub_1402e5470(self, "TouchControlsBG");
    if (bg == nullptr) return 0;
    if (show == 0) {
        u8p app = sub_140008d50();
        int f = (app[0x1e4] ^ 1) & 0xff;
        sub_1405f3ae0(bg, 1, 0x1f4, 1, f);
        sub_1405f1340(bg);
    } else {
        u8p app = sub_140008d50();
        int f = (app[0x1e4] ^ 1) & 0xff;
        sub_1405ee5e0(bg, 0x1f4, 1, 0.5f, f);
        app = sub_140008d50();
        int f2 = (app[0x1e4] ^ 1) & 0xff;
        sub_1405f3410(bg, 1, 0, f2);
    }
    return sub_1402e5640(self);
}

// 0x1402e61a0: fade out TouchControlsBG and rename it "OLDTOUCHCONTROLSBG".
void TouchControls_RetireBG(u8p self) {
    u8p bg = static_cast<u8p>(sub_1402e5470(self, "TouchControlsBG"));
    if (bg == nullptr) return;
    u8p app = sub_140008d50();
    int f = (app[0x1e4] ^ 1) & 0xff;
    sub_1405f3ae0(bg, 1, 0x1f4, 1, f);
    sub_1405f3f70(bg, 0x1f5, f);
    sub_1405f1340(bg);
    LStr nm;
    HeapLit(&nm.s, "OLDTOUCHCONTROLSBG", 18);
    sub_140ad2440(bg + 0x28, &nm.s);
}

// 0x1402e62b0: (*owner) -> function "OnInput" with parameter "pos2d".
void SendOnInputPos2d(void** owner, void* arg) {
    void* root = *owner;
    if (root == nullptr) return;
    LStr pos;
    SsoLit(&pos.s, "pos2d", 5);
    LStr on;
    SsoLit(&on.s, "OnInput", 7);
    sub_1405ec030(root, &on.s, arg, &pos.s);
}

}  // namespace gt::inventory

GB_HOOK(0x1402e1810, gt::inventory::sub_1402e1810)
GB_HOOK(0x1402e1840, gt::inventory::sub_1402e1840)
GB_HOOK(0x1402e1860, gt::inventory::VerifyInputLambda1_Manager)
GB_HOOK(0x1402e18a0, gt::inventory::VerifyInputLambda0_Manager)
GB_HOOK(0x1402e18e0, gt::inventory::VerifyInputLambda2_Manager)
GB_HOOK(0x1402e1920, gt::inventory::BoundPmfInvoke_1920)
GB_HOOK(0x1402e1940, gt::inventory::BoundPmfInvoke_1940)
GB_HOOK(0x1402e1960, gt::inventory::HeapFunctor24_Manager)
GB_HOOK(0x1402e19f0, gt::inventory::HexDecode)
GB_HOOK(0x1402e1c00, gt::inventory::LogTradeLayoutEntity)
GB_HOOK(0x1402e1c80, gt::inventory::PushBackLambda_Invoke)
GB_HOOK(0x1402e1d80, gt::inventory::PushBack168Lambda_Invoke)
GB_HOOK(0x1402e1e80, gt::inventory::BoostManager_1e80)
GB_HOOK(0x1402e1f10, gt::inventory::BoostManager_1f10)
GB_HOOK(0x1402e1fa0, gt::inventory::TradeSelectComponent_Dtor)
GB_HOOK(0x1402e1fc0, gt::inventory::TradeSelectComponent_DeletingDtor)
GB_HOOK(0x1402e2d50, gt::inventory::GetEntityText)
GB_HOOK(0x1402e4720, gt::inventory::CountLambda_Invoke)
GB_HOOK(0x1402e47e0, gt::inventory::FloatToString)
GB_HOOK(0x1402e48a0, gt::inventory::TradeSlot_OnTouch)
GB_HOOK(0x1402e5180, gt::inventory::StringConstructRange)
GB_HOOK(0x1402e5240, gt::inventory::GetTouchMovementScale)
GB_HOOK(0x1402e5300, gt::inventory::AddEmitVirtualKey)
GB_HOOK(0x1402e5470, gt::inventory::GetChildByName)
GB_HOOK(0x1402e55c0, gt::inventory::TouchControls_Refresh55c0)
GB_HOOK(0x1402e5640, gt::inventory::TouchControls_Layout)
GB_HOOK(0x1402e60c0, gt::inventory::TouchControls_ShowBG)
GB_HOOK(0x1402e61a0, gt::inventory::TouchControls_RetireBG)
GB_HOOK(0x1402e62b0, gt::inventory::SendOnInputPos2d)
