// Batch gt-0218 (index 217, 0x1402fc220 .. 0x140302bb0): NativeWorldUI
// relayout, singleton accessors, and the std::function / boost::function
// managers and invokers of NativeWorldUI lambdas and bind_t objects.
//
// Names come from the RTTI typeinfo objects the managers return:
//   NativeWorldUI::SetNetworkingProblem(bool)::{lambda ...}
//   NativeWorldUI::Build(bool)::{lambda(VariantList*)#1}
//   NativeWorldUI::VerifyInput()::{lambda(std::string const&)#1,#2}
//   NativeWorldUI::VerifyGemAttachment(std::string const&)::{lambda(VariantList*)#1..#3}
//   (anonymous)::SmartFileName(std::string const&)::{lambda(std::string const&)#1}
//   boost::_bi::bind_t<void, mf1<void,NativeWorldUI,VariantList*|Variant*>, list2<value<NativeWorldUI*>, arg<1>>>
//
// Every function was checked against text/chunks/1402fc220.asm (Hex-Rays
// mis-typed several returns, e.g. 0x140301f50 returns a float).
//
// NativeWorldUI layout used here (GB_FIELD access, see also gt-0215):
//   +0x088 void*   (argument of 0x1401704c0)
//   +0x0a0 void*   (argument of 0x140089660)
//   +0x118 Entity* root GUI entity
//   +0x120 Entity* (0xf8-byte Entity, owned)
//   +0x130 Entity* console/input entity
//   +0x1e8 vec2, +0x1f4 float, +0x1f9 bool
//   +0x218 / +0x21c int32 counters, +0x228 std::string
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                          // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* capacity, std::uint64_t old_capacity);  // basic_string::_M_create
void sub_140ad2440(void* dst, const void* src);                   // basic_string::_M_assign
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* exc);                                    // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* exc, const char* msg);                   // std::logic_error::logic_error(const char*)
bool sub_140a847f0(const void* a, const void* b);                 // type_info equality
void sub_1400111d0(void* obj);                                    // singleton constructor (0x115f0 bytes)
void* sub_140008d50();                                            // GetApp()
void sub_1405faaa0(void* out, void* entity);                      // GetPos2DEntity (result by pointer)
void* sub_1405f0c40(void* parent, const char* name, std::uint64_t name_len, void* text, float x, float y,
                    std::int32_t flag);
void sub_1405f2e60(void* entity, std::int32_t v);
void sub_1405f3f70(void* entity, std::uint32_t a, std::uint32_t b);
void sub_1405eb320(void* comp);                                   // EntityComponent::EntityComponent
void sub_1405ed160(void* comp);                                   // EntityComponent::~EntityComponent
void sub_140ae6730(void* node, void* pos);                        // _List_node_base::_M_hook
void sub_140088ca0(void* sig_impl, void* variant);                // Variant onChanged signal emit
void sub_1402f79b0(void* self, const char* prefix, void* values); // NativeWorldUI trace
int _stat64i32(const char* path, void* st);                       // CRT import thunk 0x1409e15f0
// 0x1402fd4f0
void sub_1402f9f30(void* self);
void sub_1402fa1e0(void* self);
void sub_1402fc130(void* self);
void sub_1402fc220(void* self, std::uint32_t flag);               // NativeWorldUI::Build(bool)
void sub_1402f9540(void* self);                                   // CreateConsoleInput
void* sub_140116440(void* entity);                                // input text component
void* sub_1405cfad0(void* var_db, const void* name);              // VariantDB::GetVar
void sub_1400883a0(void* str, const char* data, std::uint64_t n); // std::string construct (data, len)
void sub_140075c40(void* str, const char* s, void* alloc);        // std::string(const char*)
void sub_1405f0550(void* entity);                                 // Entity::~Entity
void sub_1401704c0(void* p, float h);
void sub_140627e00(void* variant, const void* str);               // Variant::Set(std::string)
void sub_1405fae20(void* entity);
void sub_140089660(void* p);
}

namespace gt::ui {

namespace {

using gt::enet::RawString;

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// Local std::string copy as inlined in the original (SSO / _M_create).
struct LocalStr {
    RawString s;
    LocalStr(const char* src, std::uint64_t n) {
        s.p = s.buf;
        if (n > 15) {
            std::uint64_t cap = n;
            s.p = sub_140ad2550(&s, &cap, 0);
            s.cap = cap;
        }
        if (n == 1)
            s.p[0] = src[0];
        else if (n != 0)
            std::memcpy(s.p, src, n);
        s.n = n;
        s.p[n] = 0;
    }
    template <std::size_t N>
    explicit LocalStr(const char (&lit)[N]) : LocalStr(lit, N - 1) {}
    ~LocalStr() {
        if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
    }
    LocalStr(const LocalStr&) = delete;
    LocalStr& operator=(const LocalStr&) = delete;
};

// Frees an already constructed std::string on scope exit (normal or unwind).
struct StrGuard {
    RawString* s;
    ~StrGuard() {
        if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
    }
};

// operator delete of a raw allocation whose constructor threw.
struct NewGuard {
    void* p;
    std::uint64_t n;
    ~NewGuard() {
        if (p != nullptr) sub_140af1ff0(p, n);
    }
};

// __cxa_free_exception if the exception object's constructor threw.
struct ExcGuard {
    void* p;
    ~ExcGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* exc = sub_140af2120(16);
    {
        ExcGuard g{exc};
        sub_140aa5ba0(exc, msg);
        g.p = nullptr;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), GB_GP(void, 0x140aa5e20));
}

// Singleton at 0x140dec030 (reached through the .refptr slot 0x140d04b70).
inline char* Singleton_140dec030() {
    char* obj = *GB_G(char**, 0x140d04b70);
    if (obj == nullptr) {
        obj = static_cast<char*>(sub_140af2030(0x115f0));
        {
            NewGuard g{obj, 0x115f0};
            sub_1400111d0(obj);
            g.p = nullptr;
        }
        *GB_G(char**, 0x140d04b70) = obj;
    }
    return obj;
}

// libstdc++ _Function_handler::_M_manager for a locally stored empty lambda.
inline bool StdMgrEmpty(void** dest, void* src, int op, const void* tinfo) {
    if (op == 0) {
        *dest = const_cast<void*>(tinfo);
        return false;
    }
    if (op == 1) *dest = src;
    return false;
}

// boost::detail::function::functor_manager<F>::manage for a small-buffer
// functor of `copy_bytes` bytes (0 = empty, trivially copyable).
inline void BoostMgr(const void* in, void* out, std::uint32_t op, const void* tinfo, int copy_bytes) {
    if (op != 4) {
        if (op <= 1) {
            if (copy_bytes != 0) std::memcpy(out, in, static_cast<std::size_t>(copy_bytes));
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            bool same = sub_140a847f0(*static_cast<void* const*>(out), tinfo);
            *static_cast<const void**>(out) = same ? in : nullptr;
            return;
        }
    }
    *static_cast<const void**>(out) = tinfo;
    F<std::uint16_t>(out, 8) = 0;
}

// boost::_bi::bind_t<void, mf1<void,NativeWorldUI,A1>, list2<value<NativeWorldUI*>, arg<1>>>
struct BoundMemFn1 {
    std::uintptr_t fn;  // +0x00 Itanium member-function pointer
    std::intptr_t adj;  // +0x08
    char* obj;          // +0x10
};
static_assert(offsetof(BoundMemFn1, obj) == 0x10);

inline void InvokeBoundMemFn1(BoundMemFn1* b, void* a1) {
    std::uintptr_t fn = b->fn;
    char* self = reinterpret_cast<char*>(b->adj + reinterpret_cast<std::intptr_t>(b->obj));
    if (fn & 1) fn = *reinterpret_cast<std::uintptr_t*>(*reinterpret_cast<char**>(self) + fn - 1);
    reinterpret_cast<void (*)(void*, void*)>(fn)(self, a1);
}

inline void TraceValue(void* self, std::uint32_t value) {
    struct {
        std::uint32_t* p;
        std::uint64_t n;
    } values;
    std::uint32_t v = value;
    values.n = 1;
    values.p = &v;
    sub_1402f79b0(self, GB_GP(const char, 0x140c1f56c), &values);
}

}  // namespace

// 0x1402fd4f0: rebuilds the HUD (keeps the console input text and focus).
void NativeWorldUI_sub_1402fd4f0(char* self, float a, float b, float c) {
    if (F<void*>(self, 0x118) == nullptr) return;
    sub_1402f9f30(self);
    void* console = F<void*>(self, 0x130);
    void* had_120 = F<void*>(self, 0x120);
    std::uint8_t flag_1f9 = F<std::uint8_t>(self, 0x1f9);
    bool focused;
    RawString text;
    if (console != nullptr) {
        focused = **GB_GP(void**, 0x140d09970) == console;
        char* comp = static_cast<char*>(sub_140116440(console));
        LocalStr name("text");
        char* var = static_cast<char*>(sub_1405cfad0(comp + 0x40, &name.s));
        std::uint64_t len = F<std::uint64_t>(var, 0x28);
        text.p = text.buf;
        sub_1400883a0(&text, F<const char*>(var, 0x20), len);
    } else {
        char alloc;
        sub_140075c40(&text, GB_GP(const char, 0x140c1e7a7), &alloc);
        focused = false;
    }
    StrGuard text_guard{&text};

    sub_1402fa1e0(self);
    char* old = F<char*>(self, 0x120);
    F<void*>(self, 0x120) = nullptr;
    if (old != nullptr) {
        sub_1405f0550(old);
        sub_140af1ff0(old, 0xf8);
    }
    F<void*>(self, 0x130) = nullptr;
    sub_1401704c0(F<void*>(self, 0x88), 0.0f);
    F<float>(self, 0x1e8) = a;
    F<float>(self, 0x1ec) = c;
    F<float>(self, 0x1f4) = b;
    sub_1402fc220(self, 0);
    if (flag_1f9 != 0) sub_1402fc130(self);
    if (had_120 != nullptr) {
        sub_1402f9540(self);
        char* comp = static_cast<char*>(sub_140116440(F<void*>(self, 0x130)));
        {
            LocalStr name("text");
            void* var = sub_1405cfad0(comp + 0x40, &name.s);
            sub_140627e00(var, &text);
        }
        if (focused) {
            sub_1405fae20(F<void*>(self, 0x130));
            sub_140089660(F<void*>(self, 0xa0));
        }
    }
}

// 0x140301f50: float at +0x1ec of the 0x140dec030 singleton (created lazily).
float Singleton_140dec030_Get1ec() {
    return F<float>(Singleton_140dec030(), 0x1ec);
}

// 0x140301fc0: +0x1cc or +0x1d4 of the singleton depending on App +0x1e4.
std::uint32_t Singleton_140dec030_Get1cc1d4() {
    char* obj = Singleton_140dec030();
    if (F<std::uint8_t>(sub_140008d50(), 0x1e4) != 0) return F<std::uint32_t>(obj, 0x1cc);
    return F<std::uint32_t>(obj, 0x1d4);
}

// std::function managers of empty lambdas.
// SetNetworkingProblem(bool)::{lambda(unsigned long long)#1}
bool Mgr_SetNetworkingProblem_LU1(void** d, void* s, int op) { return StdMgrEmpty(d, s, op, GB_GP(void, 0x140c20388)); }
// SetNetworkingProblem(bool)::{lambda()#2}
bool Mgr_SetNetworkingProblem_LV2(void** d, void* s, int op) { return StdMgrEmpty(d, s, op, GB_GP(void, 0x140c20378)); }
bool Mgr_sub_1403020b0(void** d, void* s, int op) { return StdMgrEmpty(d, s, op, GB_G(void*, 0x140d06af0)); }
bool Mgr_sub_1403020e0(void** d, void* s, int op) { return StdMgrEmpty(d, s, op, GB_G(void*, 0x140d06b00)); }
// SetNetworkingProblem(bool)::{lambda(unsigned long long)#2}
bool Mgr_SetNetworkingProblem_LU2(void** d, void* s, int op) { return StdMgrEmpty(d, s, op, GB_GP(void, 0x140c20338)); }
// SetNetworkingProblem(bool)::{lambda()#3}
bool Mgr_SetNetworkingProblem_LV3(void** d, void* s, int op) { return StdMgrEmpty(d, s, op, GB_GP(void, 0x140c20328)); }
bool Mgr_sub_140302170(void** d, void* s, int op) { return StdMgrEmpty(d, s, op, GB_G(void*, 0x140d06b10)); }
// SmartFileName(std::string const&)::{lambda(std::string const&)#1}
bool Mgr_SmartFileName_L1(void** d, void* s, int op) { return StdMgrEmpty(d, s, op, GB_GP(void, 0x140c20298)); }

// 0x140302070: global int (0x140dec2bc via .refptr 0x140d099b0) as float.
float GlobalInt_140dec2bc_AsFloat() {
    return static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
}

// 0x1403021a0 / 0x1403021c0: boost invokers of bind_t<mf1<void,NativeWorldUI,A1>>.
void Inv_BoundMemFn1_VariantList(BoundMemFn1* b, void* a1) { InvokeBoundMemFn1(b, a1); }
void Inv_BoundMemFn1_Variant(BoundMemFn1* b, void* a1) { InvokeBoundMemFn1(b, a1); }

// 0x1403021e0: lambda invoker: ++counter at +0x21c of the captured object.
void* Inv_IncrementCounter21c(void** functor) {
    char* self = static_cast<char*>(*functor);
    ++F<std::int32_t>(self, 0x21c);
    return self;
}

// 0x140302220: empty function.
void Nullsub_140302220() {}

// 0x140302230: byte setter at +0x29.
void SetByte29(char* self, std::uint8_t v) { F<std::uint8_t>(self, 0x29) = v; }

// 0x140302240: lambda invoker returning GetPos2DEntity(BuxEnt).
std::uint64_t Inv_BuxEntPos(void* functor, void** entity) {
    (void)functor;
    void* ent = *entity;
    if (ent == nullptr) ThrowLogicError(GB_GP(const char, 0x140c1f500));
    std::uint64_t pos;
    sub_1405faaa0(&pos, ent);
    return pos;
}

// 0x1403022b0: lambda invoker creating a GameMenu text button entity.
void* Inv_GameMenuCreateButton(void* functor, void** entity, const RawString* name, const RawString* text,
                               const float* pos) {
    (void)functor;
    const char* text_p = text->p;
    void* ent = *entity;
    std::uint64_t text_n = text->n;
    if (ent == nullptr) ThrowLogicError(GB_GP(const char, 0x140c1f538));
    float y = pos[1];
    float x = pos[0];
    LocalStr text_copy(text_p, text_n);
    LocalStr name_copy(name->p, name->n);
    return sub_1405f0c40(ent, name_copy.s.p, name_copy.s.n, &text_copy.s, x, y, 1);
}

// 0x140302520: invoker forwarding to 0x1405f2e60(entity, int).
void Inv_Fwd_1405f2e60(void* functor, void** entity, const std::int32_t* v) {
    (void)functor;
    sub_1405f2e60(*entity, *v);
}

// 0x140302530: invoker: ++counter at +0x218, assign string at +0x228.
void Inv_AssignString228(void** functor, const void* str) {
    char* self = static_cast<char*>(*functor);
    ++F<std::int32_t>(self, 0x218);
    sub_140ad2440(self + 0x228, str);
}

// 0x140302550: invoker adding a BlinkComponent to the entity
// (Entity::AddComponent inlined, ends with the component's OnAdd).
void Inv_AddBlinkComponent(void* functor, void** entity) {
    (void)functor;
    char* ent = static_cast<char*>(*entity);
    char* comp = static_cast<char*>(sub_140af2030(0xb0));
    {
        NewGuard g{comp, 0xb0};
        sub_1405eb320(comp);
        g.p = nullptr;
    }
    F<void*>(comp, 0) = GB_GP(void, 0x140c20358);  // BlinkComponent vtable
    {
        struct CompGuard {
            char* p;
            ~CompGuard() {
                if (p != nullptr) {
                    sub_1405ed160(p);
                    sub_140af1ff0(p, 0xb0);
                }
            }
        } cg{comp};
        LocalStr name("Blink");
        sub_140ad2440(comp + 0x18, &name.s);
        cg.p = nullptr;
    }
    F<std::int32_t>(comp, 0xa8) = 0;
    char* node = static_cast<char*>(sub_140af2030(0x18));
    F<void*>(node, 0x10) = comp;
    sub_140ae6730(node, ent + 0x60);
    ++F<std::uint64_t>(ent, 0x70);
    GB_VCALL(void(void*, void*), comp, 0x10)(comp, ent);
}

// 0x140302640: invoker forwarding to 0x1405f3f70(entity, a, b).
void Inv_Fwd_1405f3f70(void* functor, void** entity, const std::uint32_t* a, const std::uint32_t* b) {
    (void)functor;
    sub_1405f3f70(*entity, *a, *b);
}

// boost functor managers.
// bind_t<void, mf1<void,NativeWorldUI,VariantList*>, ...> (24 bytes)
void BMgr_BindVariantList(const void* in, void* out, std::uint32_t op) { BoostMgr(in, out, op, GB_GP(void, 0x140c20318), 24); }
// Build(bool)::{lambda(VariantList*)#1} (empty)
void BMgr_Build_L1(const void* in, void* out, std::uint32_t op) { BoostMgr(in, out, op, GB_GP(void, 0x140c20308), 0); }
// bind_t<void, mf1<void,NativeWorldUI,Variant*>, ...> (24 bytes)
void BMgr_BindVariant(const void* in, void* out, std::uint32_t op) { BoostMgr(in, out, op, GB_GP(void, 0x140c202f8), 24); }
// VerifyInput()::{lambda(std::string const&)#1}
void BMgr_VerifyInput_L1(const void* in, void* out, std::uint32_t op) { BoostMgr(in, out, op, GB_GP(void, 0x140c202e8), 8); }
// VerifyInput()::{lambda(std::string const&)#2}
void BMgr_VerifyInput_L2(const void* in, void* out, std::uint32_t op) { BoostMgr(in, out, op, GB_GP(void, 0x140c202d8), 8); }
// VerifyGemAttachment(std::string const&)::{lambda(VariantList*)#1..#3}
void BMgr_VerifyGemAttachment_L1(const void* in, void* out, std::uint32_t op) { BoostMgr(in, out, op, GB_GP(void, 0x140c202c8), 8); }
void BMgr_VerifyGemAttachment_L2(const void* in, void* out, std::uint32_t op) { BoostMgr(in, out, op, GB_GP(void, 0x140c202b8), 8); }
void BMgr_VerifyGemAttachment_L3(const void* in, void* out, std::uint32_t op) { BoostMgr(in, out, op, GB_GP(void, 0x140c202a8), 8); }

// 0x140302a70: Build(bool)::{lambda(VariantList*)#1} invoker: unless
// v[0].GetFloat() == 1, set v[3] to uint32 1 (VariantList variants are 0x48 bytes).
void Inv_Build_L1(void* functor, char* vlist) {
    (void)functor;
    if (F<std::int32_t>(vlist, 0) == 0) {
        char* sig = F<char*>(vlist, 0x40);
        F<std::int32_t>(vlist, 0) = 1;
        F<std::uint32_t>(vlist, 0x10) = 0;
        if (sig != nullptr) {
            sub_140088ca0(F<void*>(sig, 8), vlist);
            if (static_cast<std::int32_t>(F<float>(vlist, 0x10)) == 1) return;
        }
    } else if (static_cast<std::int32_t>(F<float>(vlist, 0x10)) == 1) {
        return;
    }
    char* sig3 = F<char*>(vlist, 0x118);
    F<std::int32_t>(vlist, 0xd8) = 5;
    F<std::uint32_t>(vlist, 0xe8) = 1;
    if (sig3 != nullptr) sub_140088ca0(F<void*>(sig3, 8), vlist + 0xd8);
}

// 0x140302af0 / 0x140302b30 / 0x140302b70: lambdas tracing a single value.
void Inv_Trace0(void** functor) { TraceValue(*functor, 0); }
void Inv_Trace2(void** functor) { TraceValue(*functor, 2); }
void Inv_Trace3(void** functor) { TraceValue(*functor, 3); }

// 0x140302bb0: SmartFileName lambda: file exists (stat(path) == 0).
bool Inv_SmartFileName_Exists(void* functor, const RawString* path) {
    (void)functor;
    std::uint64_t st[6] = {0, 0, 0, 0, 0, 0};
    return _stat64i32(path->p, st) == 0;
}

}  // namespace gt::ui

GB_HOOK(0x1402fd4f0, gt::ui::NativeWorldUI_sub_1402fd4f0)
GB_HOOK(0x140301f50, gt::ui::Singleton_140dec030_Get1ec)
GB_HOOK(0x140301fc0, gt::ui::Singleton_140dec030_Get1cc1d4)
GB_HOOK(0x140302040, gt::ui::Mgr_SetNetworkingProblem_LU1)
GB_HOOK(0x140302070, gt::ui::GlobalInt_140dec2bc_AsFloat)
GB_HOOK(0x140302080, gt::ui::Mgr_SetNetworkingProblem_LV2)
GB_HOOK(0x1403020b0, gt::ui::Mgr_sub_1403020b0)
GB_HOOK(0x1403020e0, gt::ui::Mgr_sub_1403020e0)
GB_HOOK(0x140302110, gt::ui::Mgr_SetNetworkingProblem_LU2)
GB_HOOK(0x140302140, gt::ui::Mgr_SetNetworkingProblem_LV3)
GB_HOOK(0x140302170, gt::ui::Mgr_sub_140302170)
GB_HOOK(0x1403021a0, gt::ui::Inv_BoundMemFn1_VariantList)
GB_HOOK(0x1403021c0, gt::ui::Inv_BoundMemFn1_Variant)
GB_HOOK(0x1403021e0, gt::ui::Inv_IncrementCounter21c)
GB_HOOK(0x1403021f0, gt::ui::Mgr_SmartFileName_L1)
// 0x140302220 not hooked: 1-byte ret with only 2 bytes before the next function.
GB_HOOK(0x140302230, gt::ui::SetByte29)
GB_HOOK(0x140302240, gt::ui::Inv_BuxEntPos)
GB_HOOK(0x1403022b0, gt::ui::Inv_GameMenuCreateButton)
GB_HOOK(0x140302520, gt::ui::Inv_Fwd_1405f2e60)
GB_HOOK(0x140302530, gt::ui::Inv_AssignString228)
GB_HOOK(0x140302550, gt::ui::Inv_AddBlinkComponent)
GB_HOOK(0x140302640, gt::ui::Inv_Fwd_1405f3f70)
GB_HOOK(0x140302660, gt::ui::BMgr_BindVariantList)
GB_HOOK(0x1403026f0, gt::ui::BMgr_Build_L1)
GB_HOOK(0x140302760, gt::ui::BMgr_BindVariant)
GB_HOOK(0x1403027f0, gt::ui::BMgr_VerifyInput_L1)
GB_HOOK(0x140302870, gt::ui::BMgr_VerifyInput_L2)
GB_HOOK(0x1403028f0, gt::ui::BMgr_VerifyGemAttachment_L1)
GB_HOOK(0x140302970, gt::ui::BMgr_VerifyGemAttachment_L2)
GB_HOOK(0x1403029f0, gt::ui::BMgr_VerifyGemAttachment_L3)
GB_HOOK(0x140302a70, gt::ui::Inv_Build_L1)
GB_HOOK(0x140302af0, gt::ui::Inv_Trace0)
GB_HOOK(0x140302b30, gt::ui::Inv_Trace2)
GB_HOOK(0x140302b70, gt::ui::Inv_Trace3)
GB_HOOK(0x140302bb0, gt::ui::Inv_SmartFileName_Exists)
