// Batch gt-0212 (work/batches.json index 211): 0x1402da530..0x1402e17f0.
// TradeMenu (trade window driven by "action|trade_*" text packets),
// TradeSelectComponent helpers, and the std::function managers / lambda
// bodies of TradeMenu::Verify*Fixtures.  Translated from out/cache/text.dis
// (objdump of the original .text); Hex-Rays (ida-full) was only a hint.
//
// Layouts are accessed by observed offset (GB_FIELD / At<>), std::string and
// std::vector<std::string> through gt::inventory::CxxString; the original
// out-of-line string/vector members are called exactly where the original
// calls them, inline sequences are reproduced inline.
//
// TradeMenu fields used here (self = rcx of 0x1402db5f0):
//   +0x10.. +0x28  4 slot entities (each: +0x9c 8 bytes slot record)  [via +0xd0/+0x108 sub-objects]
//   +0x18 / +0x38 / +0x58 / +0x80  std::function members (managers +0x28/+0x48/+0x68/+0x90)
//   +0x78   Entity* (variant db "touch")
//   +0xa0   Entity* trade menu root (sizeof 0xf8, dtor 0x1405f0550)
//   +0xa8   std::vector<{Entity*, int, int}> of fading-out menus
//   +0xc0..+0x138  two 0x38 "side" records (+0x100 / +0x138 net id)
//   +0x158 / +0x159 / +0x15a  flags, +0x168 std::vector<std::string>
//   +0x188 signal connection, +0x190 weak count, +0x198 int, +0x19c/+0x19d/+0x19e bytes
//
// Also: 0x1402df520 CreateTradeButton (label + "BGRect" button bound to the
// "OnButtonSelected" member 0x1402dc3c0) and 0x1402dff50 TradeMenuOpen.
// 0x1402dc3c0 (the 8,358-byte OnButtonSelected handler) is deferred, see
// work/manifest/batch_211.json.
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

using gt::inventory::CxxString;

extern "C" {
// runtime (original instances)
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void sub_140acf650(CxxString* s);                                // basic_string::_M_dispose
void sub_140ad2440(CxxString* dst, const CxxString* src);         // basic_string::_M_assign
char* sub_140ad2550(CxxString* s, std::uint64_t* cap, std::uint64_t old_cap);  // _M_create
CxxString* sub_140ad2390(CxxString* s, const char* p, std::uint64_t n);        // _M_append
void sub_1400883a0(CxxString* s, const char* p, std::uint64_t n);  // _M_construct<const char*>
void sub_140075c40(CxxString* s, const char* p, void* alloc);    // basic_string(const char*, alloc)
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void* dtor); // __cxa_throw
void sub_140ac6080(void* e, const char* what);                    // std::runtime_error(const char*)
void sub_140ac61e0(void* e);                                      // std::runtime_error::~runtime_error
void sub_140ae6750(void* node);                                   // _List_node_base::_M_unhook

// original code
void sub_1405c6140(void* lines, const char* text);                // split text into lines {vector<string>, int}
void sub_1405c6480(void* lines);                                  // ~lines
void sub_1405c1300(void* out_vec, const CxxString* s, const CxxString* sep);  // split by separator
void sub_1400776c0(void* vec);                                    // ~vector<std::string>
void sub_140622750(void* variant);                                // Variant::~Variant
void sub_140088ca0(void* sig_impl, void* variant);                // Variant on-changed signal
void sub_1405ec2b0(void* ent, CxxString* fn, void* vlist, CxxString* var);
void sub_1405fa930(gt::inventory::Vec2f* out, void* ent);
void sub_1405faf30(gt::inventory::Vec2f* out, void* ent, void* zero8);
void sub_140432950(void* result, void* rec4);
void* sub_1405e9310(void* ent, CxxString* name);
void sub_1405e9bd0(void* ent, CxxString* name);
void* sub_1405cfad0(void* vardb, CxxString* name);                // VariantDB::GetVar
void sub_1405f3260(void* ent, int v);
void sub_1405f30f0(void* ent, CxxString* text);
void sub_14015e450(void* obj);
void* sub_1405e98f0(void* ent, CxxString* name);
void sub_1405d8180(void* mgr, void* comp);
std::uint32_t sub_1405bf190();
void sub_1405f3ae0(void* ent, int a, int ms, int c, std::uint32_t timing);
void sub_1405f5910(void* ent, CxxString* name, int v);
void sub_1405f5ab0(void* ent, CxxString* name, int ms);
void sub_1405ee3e0(void* ent, int a, int b, std::uint32_t timing);
void* sub_140008d50();                                            // GetApp()
void sub_140305160(const char* fmt, ...);                         // LogMsg
void sub_14008a470(void* vec, CxxString* s);                      // vector<string>::_M_realloc_append
void* sub_14030d300();                                            // GetAudioManager()
void sub_1405c0240();                                             // AudioManager default Play (compare only)
void sub_1400111d0(void* app);                                    // App::App
std::uint64_t sub_1405d58c0(void* p, void* a, int c);
void sub_1405f1340(void* ent);
void sub_1405f0550(void* ent);                                    // Entity::~Entity
std::uint8_t sub_140621c50();
void sub_14007d7e0(void* holder);
void sub_140006e40(void* conn);
void sub_1400014a0();                                             // sp_counted_base::destroy (compare only)
void* sub_1405f6de0(void* parent, void* rect16, std::uint32_t color);   // CreateOverlayRectEntity
void sub_140627e00(void* var, CxxString* v);                      // Variant::Set(std::string)
void sub_1405ea620(void* ent, CxxString* name);                   // Entity::Entity(std::string)
void sub_140ae6730(void* node, void* pos);                        // _List_node_base::_M_hook
void sub_1405eb320(void* comp);                                   // EntityComponent::EntityComponent
void sub_1405ed160(void* comp);                                   // EntityComponent::~EntityComponent
void sub_1405e92c0(void* ent, void* comp);                        // Entity::AddComponent
void sub_1405faa00(void* ent, gt::inventory::Vec2f* size);        // SetSize2DEntity
void sub_1405fab70(void* ent, gt::inventory::Vec2f* pos);         // SetPos2DEntity
void* sub_1405f6680(void* parent, const char* name, std::uint64_t name_len, gt::inventory::Vec2f* pos,
                    gt::inventory::Vec2f* size, CxxString* text, float f, std::int32_t i);
void sub_1405f2600(void* ent, std::uint32_t v, float f);
void sub_1405cf700(void* vardb, CxxString* name, void* def_variant);  // VariantDB::GetVarWithDefault
void* sub_1405cff00(void* vardb, CxxString* name);                // VariantDB::GetFunction
void sub_1400ab140(void* src_fn, void* dst_fn);                   // boost::function copy (assign_to)
void sub_140001b10(void* slot, void* shared_ptr);                 // slot::track
void sub_140097750(void* conn_out, void* sig_impl, std::int32_t* group, void* slot);  // signal::connect
void sub_140001ae0(void* counted);                                // sp_counted_base::weak_release
void sub_1400040b0(void* slot);                                   // slot::~slot
void sub_140078310(void* tracked_vec);                            // ~vector<tracked variant>
void sub_140616160(void* comp);                                   // TouchHandlerComponent::TouchHandlerComponent
void sub_1405f4700(void* ent, void* rect16);
void sub_1405e9390(void* ent, CxxString* fn, void* vlist);        // Entity::CallFunctionRecursively
float sub_1402cdf50(void* obj);
void sub_1402d8f50();                                             // TradeSelectComponent::OnRender (bound)
void sub_1402d6f20();                                             // TradeSelectComponent::OnUpdate (bound)
}

namespace gt::inventory {
namespace {

inline char* Bytes(void* p) { return static_cast<char*>(p); }
template <typename T> inline T& At(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(Bytes(base) + off);
}

// Inline std::string helpers (same instruction-level effects as the
// original's inlined libstdc++ code).
inline void StrInitEmpty(CxxString* s) {
    s->ptr = s->buf;
    s->length = 0;
    s->buf[0] = 0;
}
inline void StrSetSso(CxxString* s, const char* lit, std::uint64_t n) {
    s->ptr = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->length = n;
}
inline void StrDisposeInline(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

// RAII owner of one stack std::string: the destructor disposes it on every
// path (normal and unwinding) unless it was already disposed explicitly.
struct StrGuard {
    CxxString s;
    bool live;
    StrGuard() : live(false) {}
    ~StrGuard() {
        if (live) StrDisposeInline(&s);
    }
    void Dispose() {
        live = false;
        StrDisposeInline(&s);
    }
};

// Frees a __cxa exception object if its constructor throws.
struct ExcFreeGuard {
    void* e;
    ~ExcFreeGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* e = sub_140af2120(0x10);
    ExcFreeGuard g{e};
    sub_140ac6080(e, what);
    g.e = nullptr;
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// Proton Variant (0x48 bytes): type, m_pVoid, m_var[16], m_string, m_pSig_onChanged.
constexpr std::uint64_t kVarType = 0x00, kVarVoid = 0x08, kVarData = 0x10, kVarStr = 0x20,
                        kVarSig = 0x40, kVarSize = 0x48;

inline void VariantSetU32(void* var, std::uint32_t v) {
    void* sig = At<void*>(var, kVarSig);
    At<std::uint32_t>(var, kVarType) = 5;
    At<std::uint32_t>(var, kVarData) = v;
    if (sig != nullptr) sub_140088ca0(At<void*>(sig, 8), var);
}

struct StrVec {
    CxxString* begin;
    CxxString* end;
    CxxString* cap;
};

inline std::int32_t ClampInt32(std::int64_t v) {
    if (v > 0x7fffffff) return 0x7fffffff;
    if (v < -0x7fffffffll) return static_cast<std::int32_t>(0x80000000u);
    return static_cast<std::int32_t>(v);
}

// App singleton through the original refptr slot (0x140d04b70 -> 0x140dec030).
struct AppAllocGuard {
    void* p;
    ~AppAllocGuard() {
        if (p != nullptr) sub_140af1ff0(p, 0x115f0);
    }
};
inline void* AppSingletonInline() {
    void** slot = GB_G(void**, 0x140d04b70);
    void* app = *slot;
    if (app == nullptr) {
        app = sub_140af2030(0x115f0);
        AppAllocGuard g{app};
        sub_1400111d0(app);
        g.p = nullptr;
        *GB_G(void**, 0x140d04b70) = app;
    }
    return app;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1402da530: parse one side's trade script ("add_slot|a|b", "locked|n",
// "accepted|n", "reset_locks" lines) into the four slot entities of `side`.
void* ParseTradeScript(void* side, const char** text, std::uint8_t* reset_out,
                       std::uint8_t* accepted_out, std::uint8_t* locked_out) {
    for (std::uint64_t off = 0x10; off <= 0x28; off += 8) {
        void* slot = At<void*>(side, off);
        if (slot != nullptr) At<std::uint64_t>(slot, 0x9c) = 0;
    }
    std::uint8_t flags[5] = {0, 0, 0, 0, 0};  // reset, acc_seen, acc_val, lock_seen, lock_val
    std::int32_t rec[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    {
        struct Lines {
            StrVec v;
            std::int32_t count;
            std::int32_t pad;
            ~Lines() { sub_1405c6480(this); }
        } lines{{nullptr, nullptr, nullptr}, 0, 0};
        sub_1405c6140(&lines, *text);

        std::uint32_t idx = 0;
        for (std::uint64_t i = 0;
             static_cast<std::int32_t>(lines.v.end - lines.v.begin) > static_cast<std::int32_t>(i); ++i) {
            StrVec parts_raw;
            {
                StrGuard sep;
                sep.s.ptr = sep.s.buf;
                sep.s.buf[0] = '|';
                sep.s.buf[1] = 0;
                sep.s.length = 1;
                sep.live = true;
                sub_1405c1300(&parts_raw, &lines.v.begin[i], &sep.s);
            }
            if (parts_raw.end == parts_raw.begin) {
                if (parts_raw.end != nullptr)
                    sub_140af1ff0(parts_raw.begin,
                                  reinterpret_cast<char*>(parts_raw.cap) - reinterpret_cast<char*>(parts_raw.begin));
                continue;
            }
            struct Parts {
                StrVec v;
                ~Parts() { sub_1400776c0(this); }
            } parts{parts_raw};
            CxxString* p = parts.v.begin;
            const std::int64_t bytes = reinterpret_cast<char*>(parts.v.end) - reinterpret_cast<char*>(p);
            const std::uint64_t len = p[0].length;
            const char* tok = p[0].ptr;
            if (len == 8 && std::memcmp(tok, "add_slot", 8) == 0) {
                if (bytes <= 0x40 || idx > 3) ThrowRuntimeError(GB_GP(const char, 0x140c1b050));
                std::int32_t a = ClampInt32(std::strtoll(p[1].ptr, nullptr, 10));
                std::int32_t b = ClampInt32(std::strtoll(p[2].ptr, nullptr, 10));
                rec[idx * 2 + 1] = b;
                rec[idx * 2] = a;
                ++idx;
            } else if (len == 8 && std::memcmp(tok, "accepted", 8) == 0) {
                if (bytes <= 0x20) ThrowRuntimeError(GB_GP(const char, 0x140c1b09d));
                flags[1] = 1;
                std::int64_t v = std::strtoll(p[1].ptr, nullptr, 10);
                flags[2] = ClampInt32(v) != 0;
            } else if (len == 6 && std::memcmp(tok, "locked", 6) == 0) {
                if (bytes <= 0x20) ThrowRuntimeError(GB_GP(const char, 0x140c1b07c));
                flags[3] = 1;
                std::int64_t v = std::strtoll(p[1].ptr, nullptr, 10);
                flags[4] = ClampInt32(v) != 0;
            } else if (len == 11 && std::memcmp(tok, "reset_locks", 11) == 0) {
                flags[0] = 1;
            }
        }
    }
    for (int k = 0; k < 4; ++k) {
        void* slot = At<void*>(side, 0x10 + 8 * k);
        if (slot != nullptr) std::memcpy(Bytes(slot) + 0x9c, &rec[2 * k], 8);
    }
    void* ret = At<void*>(side, 0x28);
    if (flags[3] != 0) {
        ret = locked_out;
        *locked_out = flags[4];
    }
    if (flags[0] != 0) {
        ret = reset_out;
        *reset_out = 1;
    }
    if (flags[1] != 0) {
        ret = reinterpret_cast<void*>(static_cast<std::uintptr_t>(flags[2]));
        *accepted_out = flags[2];
    }
    return ret;
}

// ---------------------------------------------------------------------------
// 0x1402daba0: ent->"OnRender" function call with VariantList(Variant(CL_Vec2f
// zero-low-half)) and parameter name "pos2d".
void CallOnRenderPos2d(void* ent) {
    alignas(16) unsigned char temp[kVarSize];
    alignas(16) unsigned char list[7 * kVarSize];
    // temporary Variant: type 3, low 8 data bytes 0, empty string, no signal
    At<std::uint32_t>(temp, kVarType) = 3;
    At<std::uint64_t>(temp, kVarData) = 0;
    {
        CxxString* s = &At<CxxString>(temp, kVarStr);
        StrInitEmpty(s);
    }
    At<void*>(temp, kVarSig) = nullptr;
    for (int i = 0; i < 7; ++i) {
        void* v = list + i * kVarSize;
        StrInitEmpty(&At<CxxString>(v, kVarStr));
        At<void*>(v, kVarSig) = nullptr;
        if (i != 0) At<std::uint32_t>(v, kVarType) = 0;
    }
    struct TempGuard {
        void* v;
        ~TempGuard() {
            if (v != nullptr) sub_140622750(v);
        }
    } tg{temp};
    struct ListGuard {
        unsigned char* l;
        ~ListGuard() {
            for (int i = 6; i >= 0; --i) sub_140622750(l + i * kVarSize);
        }
    } lg{list};
    // Variant(const Variant&) for slot 0
    At<std::uint32_t>(list, kVarType) = 3;
    std::memcpy(list + kVarVoid, temp + kVarVoid, 8);
    std::memcpy(list + kVarData, temp + kVarData, 16);
    sub_140ad2440(&At<CxxString>(list, kVarStr), &At<CxxString>(temp, kVarStr));
    void* sig = At<void*>(list, kVarSig);
    if (sig != nullptr) sub_140088ca0(At<void*>(sig, 8), list);
    tg.v = nullptr;
    sub_140622750(temp);

    StrGuard var_name;
    StrSetSso(&var_name.s, "pos2d", 5);
    var_name.live = true;
    StrGuard fn_name;
    StrSetSso(&fn_name.s, "OnRender", 8);
    fn_name.live = true;
    sub_1405ec2b0(ent, &fn_name.s, list, &var_name.s);
}

// ---------------------------------------------------------------------------
// 0x1402daf50 / 0x1402db000: centre of an entity (pos + 0.5 * size), or
// (-10000, -10000) when the menu or entity is missing.
Vec2f* EntityCenterOrFar(Vec2f* out, void* self, std::uint8_t second) {
    void* ent = second != 0 ? At<void*>(self, 0xc8) : At<void*>(self, 0xc0);
    if (At<void*>(self, 0xa0) != nullptr && ent != nullptr) {
        Vec2f a;
        sub_1405fa930(&a, ent);
        float mx = a.x * 0.5f;
        float my = a.y * 0.5f;
        std::uint64_t zero = 0;
        Vec2f b;
        sub_1405faf30(&b, ent, &zero);
        out->x = mx + b.x;
        out->y = my + b.y;
        return out;
    }
    At<std::uint64_t>(out, 0) = 0xc61c4000c61c4000ull;
    return out;
}

Vec2f* SelectedCenterOrFar(Vec2f* out, void* self) {
    if (At<void*>(self, 0xa0) != nullptr) {
        void* holder = At<void*>(self, 0xe0);
        if (holder != nullptr) {
            Vec2f a;
            sub_1405fa930(&a, At<void*>(holder, 0x38));
            std::uint64_t zero = 0;
            float mx = a.x * 0.5f;
            float my = a.y * 0.5f;
            Vec2f b;
            sub_1405faf30(&b, At<void*>(holder, 0x38), &zero);
            out->x = mx + b.x;
            out->y = my + b.y;
            return out;
        }
    }
    At<std::uint64_t>(out, 0) = 0xc61c4000c61c4000ull;
    return out;
}

// 0x1402db0b0: collect the four 8-byte slot records of the remote side and
// build the result through 0x140432950.
void* CollectRemoteSlots(void* result, void* self) {
    alignas(16) std::uint64_t rec[4] = {0, 0, 0, 0};
    for (int k = 0; k < 4; ++k) {
        void* slot = At<void*>(self, 0x118 + 8 * k);
        if (slot != nullptr) rec[k] = At<std::uint64_t>(slot, 0x9c);
    }
    sub_140432950(result, rec);
    return result;
}

// ---------------------------------------------------------------------------
// 0x1402db140: update the "Accept" button for `accepted`, animating when the
// state changed and `animate` is set.
void SetAcceptButtonState(void* self, std::uint8_t accepted, std::uint8_t animate) {
    const std::uint8_t prev = At<std::uint8_t>(self, 0x19c);
    void* root = At<void*>(self, 0xa0);
    At<std::uint8_t>(self, 0x19c) = accepted;
    void* label;
    {
        StrGuard s;
        s.s.ptr = s.s.buf;
        std::uint64_t cap = 0x11;
        char* p = sub_140ad2550(&s.s, &cap, 0);
        s.s.ptr = p;
        s.s.capacity = cap;
        s.live = true;
        std::memcpy(p, "LABEL_AcceptTrade", 17);
        s.s.ptr[cap] = 0;
        s.s.length = cap;
        label = sub_1405e9310(root, &s.s);
    }
    {
        StrGuard s;
        StrSetSso(&s.s, "ColorModIC", 10);
        s.live = true;
        sub_1405e9bd0(label, &s.s);
    }
    {
        StrGuard s;
        StrSetSso(&s.s, "colorMod", 8);
        s.live = true;
        void* var = sub_1405cfad0(Bytes(label) + 0x78, &s.s);
        VariantSetU32(var, 0xffffffffu);
    }
    if (accepted != 0) {
        sub_1405f3260(label, 0);
    } else {
        StrGuard s;
        char alloc;
        sub_140075c40(&s.s, GB_GP(const char, 0x140c1b0b8), &alloc);  // "Accept"
        s.live = true;
        sub_1405f30f0(label, &s.s);
    }
    if (prev == accepted || animate == 0) return;
    {
        StrGuard s;
        char alloc;
        sub_140075c40(&s.s, GB_GP(const char, 0x140c1b0bf), &alloc);  // "Interpolate"
        s.live = true;
        sub_1405e9bd0(label, &s.s);
    }
    char* mgr = GB_G(char*, 0x140d04a50);
    void* key = At<void*>(self, 0xc8);
    for (int list = 0; list < 2; ++list) {
        char* head = mgr + (list == 0 ? 0x8 : 0x20);
        std::uint64_t* size = reinterpret_cast<std::uint64_t*>(mgr + (list == 0 ? 0x18 : 0x30));
        void** node = *reinterpret_cast<void***>(head);
        while (reinterpret_cast<char*>(node) != head) {
            void* obj = node[2];
            if (key == At<void*>(obj, 0x2b8)) {
                sub_14015e450(obj);
                sub_140af1ff0(obj, 0x310);
                void** next = static_cast<void**>(node[0]);
                --*size;
                sub_140ae6750(node);
                sub_140af1ff0(node, 0x18);
                node = next;
            } else {
                node = static_cast<void**>(node[0]);
            }
        }
    }
    {
        void* ent = At<void*>(self, 0xc8);
        StrGuard s;
        char alloc;
        sub_140075c40(&s.s, GB_GP(const char, 0x140c1b0cb), &alloc);  // "Button2D"
        s.live = true;
        void* comp = sub_1405e98f0(ent, &s.s);
        sub_1405d8180(mgr, comp);
    }
    std::uint32_t t = sub_1405bf190();
    sub_1405f3ae0(label, 0, 300, 0, t);
    {
        StrGuard s;
        char alloc;
        sub_140075c40(&s.s, GB_GP(const char, 0x140c1b0cb), &alloc);
        s.live = true;
        sub_1405f5910(At<void*>(self, 0xc8), &s.s, 0);
    }
    {
        StrGuard s;
        char alloc;
        sub_140075c40(&s.s, GB_GP(const char, 0x140c1b0cb), &alloc);
        s.live = true;
        sub_1405f5ab0(At<void*>(self, 0xc8), &s.s, 2000);
    }
    std::uint32_t t2 = sub_1405bf190();
    sub_1405ee3e0(label, 300, 1800, t2);
}

// ---------------------------------------------------------------------------
// 0x1402db5f0: apply a trade script for net id `net_id`.
void OnTradeData(void* self, std::int32_t net_id, CxxString* text_local, CxxString* text_remote,
                 const char** script) {
    if (At<std::uint8_t>(self, 0x158) != 0) {
        if (At<std::uint8_t>(self, 0x159) == 0) {
            sub_140305160(GB_GP(const char, 0x140c1b0d8));  // "Ignoring trade data, no local player"
            return;
        }
    } else {
        char* app = static_cast<char*>(sub_140008d50());
        char* node = At<char*>(app, 0xed80);
        if (node == nullptr) {
            sub_140305160(GB_GP(const char, 0x140c1b0d8));
            return;
        }
        char* header = app + 0xed78;
        char* cand = header;
        const std::int32_t key = At<std::int32_t>(app, 0xedb8);
        while (node != nullptr) {
            char* left = At<char*>(node, 0x10);
            char* right = At<char*>(node, 0x18);
            if (key <= At<std::int32_t>(node, 0x20)) {
                cand = node;
                node = left;
            } else {
                node = right;
            }
        }
        if (cand == header || key < At<std::int32_t>(cand, 0x20)) {
            sub_140305160(GB_GP(const char, 0x140c1b0d8));
            return;
        }
    }
    if (At<void*>(self, 0xa0) == nullptr || At<void*>(self, 0xc8) == nullptr) return;
    std::uint8_t reset = 0;
    std::uint8_t accepted = 0;
    std::uint8_t locked_dummy;
    if (At<std::int32_t>(self, 0x100) == net_id) {
        if (text_local->length != 0 && At<void*>(self, 0xd8) != nullptr)
            sub_1405f30f0(At<void*>(self, 0xd8), text_local);
        ParseTradeScript(Bytes(self) + 0xd0, script, &reset, &accepted, &locked_dummy);
        if (reset == 0) {
            At<std::uint8_t>(self, 0x19c) = accepted;
            SetAcceptButtonState(self, accepted, 0);
            return;
        }
        SetAcceptButtonState(self, 0, 1);
        At<std::uint8_t>(self, 0x19e) = 0;
        return;
    }
    if (At<std::int32_t>(self, 0x138) == net_id) {
        if (text_remote->length != 0 && At<void*>(self, 0x110) != nullptr)
            sub_1405f30f0(At<void*>(self, 0x110), text_remote);
        ParseTradeScript(Bytes(self) + 0x108, script, &reset, &accepted, &locked_dummy);
        At<std::uint8_t>(self, 0x19e) = accepted;
        if (reset == 0) return;
        SetAcceptButtonState(self, 0, 1);
        return;
    }
    StrGuard s;
    char alloc;
    sub_140075c40(&s.s, GB_GP(const char, 0x140c1b0fd), &alloc);  // "Error occured.  Just cancel."
    s.live = true;
    if (At<void*>(self, 0x110) != nullptr) sub_1405f30f0(At<void*>(self, 0x110), &s.s);
}

// ---------------------------------------------------------------------------
// 0x1402db850: play a sound, recording "audio|<name>" for the test harness.
void PlayTradeSound(void* self, const char* name) {
    char* harness = At<char*>(self, 0xa8);
    if (At<void*>(harness, 0x160) != nullptr) {
        StrGuard s;
        StrSetSso(&s.s, "audio|", 6);
        s.live = true;
        std::uint64_t n = std::strlen(name);
        if (n > 0x7ffffffffffffff8ull) sub_140b99a30(GB_GP(const char, 0x140c1b11a));
        CxxString* r = sub_140ad2390(&s.s, name, n);
        StrGuard tmp;
        tmp.s.ptr = tmp.s.buf;
        if (r->ptr == r->buf) {
            std::uint32_t cnt = static_cast<std::uint32_t>(r->length + 1) & 0x3f;
            for (std::uint32_t k = 0; k < cnt; ++k) tmp.s.buf[k] = r->buf[k];
        } else {
            tmp.s.ptr = r->ptr;
            tmp.s.capacity = r->capacity;
        }
        tmp.s.length = r->length;
        tmp.live = true;
        r->buf[0] = 0;
        StrVec* vec = At<StrVec*>(harness, 0x160);
        r->ptr = r->buf;
        r->length = 0;
        if (vec != nullptr) {
            CxxString* e = vec->end;
            if (e == vec->cap) {
                sub_14008a470(vec, &tmp.s);
            } else {
                e->ptr = e->buf;
                sub_1400883a0(e, tmp.s.ptr, tmp.s.length);
                vec->end = e + 1;
            }
        }
    }
    void* am = sub_14030d300();
    using PlayFn = void (*)(void*, CxxString*, int, int, int, int);
    PlayFn play = reinterpret_cast<PlayFn>((*reinterpret_cast<void***>(am))[4]);
    StrGuard s;
    s.s.ptr = s.s.buf;
    std::uint64_t n = std::strlen(name);
    std::uint64_t cap = n;
    if (n > 0xf) {
        char* p = sub_140ad2550(&s.s, &cap, 0);
        s.s.ptr = p;
        s.s.capacity = cap;
        std::memcpy(p, name, n);
    } else if (n == 1) {
        s.s.buf[0] = name[0];
    } else if (n != 0) {
        std::memcpy(s.s.buf, name, n);
    }
    s.s.ptr[cap] = 0;
    s.s.length = cap;
    s.live = true;
    if (reinterpret_cast<void*>(play) != reinterpret_cast<void*>(&sub_1405c0240)) play(am, &s.s, 0, 0, 1, 0);
}

// 0x1402dbb00: lambda body: App member at +0x810 -> 0x1405d58c0(.., arg, 0).
std::uint64_t AppCall810(void* /*ctx*/, void* arg) {
    void* app = AppSingletonInline();
    return sub_1405d58c0(Bytes(app) + 0x810, arg, 0);
}

// 0x1402dbb80: lambda body: copy the active fade time into the captured
// object (+0x46c) and set its flag (+0x470).
void* SetFadeTimeFromApp(void** ctx) {
    void* app_a = GB_G(void**, 0x140d04b70)[0];
    char* obj = static_cast<char*>(*ctx);
    if (app_a == nullptr) {
        app_a = sub_140af2030(0x115f0);
        AppAllocGuard g{app_a};
        sub_1400111d0(app_a);
        g.p = nullptr;
        *GB_G(void**, 0x140d04b70) = app_a;
    }
    char* app = static_cast<char*>(sub_140008d50());
    std::int32_t v = At<std::uint8_t>(app, 0x1e4) != 0 ? At<std::int32_t>(app_a, 0x1cc)
                                                       : At<std::int32_t>(app_a, 0x1d4);
    At<std::int32_t>(obj, 0x46c) = v;
    char* o = static_cast<char*>(*ctx);
    At<std::uint8_t>(o, 0x470) = 1;
    return o;
}

// ---------------------------------------------------------------------------
namespace {
inline void ClearTradeSides(void* self) {
    std::memset(Bytes(self) + 0xc0, 0, 0x10);
    std::memset(Bytes(self) + 0xd0, 0, 0x10);
    std::memset(Bytes(self) + 0xe0, 0, 0x10);
    std::memset(Bytes(self) + 0xf0, 0, 0x10);
    std::memset(Bytes(self) + 0x108, 0, 0x10);
    std::memset(Bytes(self) + 0x118, 0, 0x10);
    std::memset(Bytes(self) + 0x128, 0, 0x10);
}

struct FadeEntry {
    void* ent;
    std::int32_t until;
    std::int32_t timing;
};
static_assert(sizeof(FadeEntry) == 0x10);

struct FadeEntGuard {
    void* ent;
    bool live;
    ~FadeEntGuard() {
        if (live) sub_14007d7e0(&ent);
    }
};
}  // namespace

// 0x1402dbc20: close the trade menu (fade it out, or delete it at once).
void CloseTradeMenu(void* self) {
    void* root = At<void*>(self, 0xa0);
    At<std::uint8_t>(self, 0x15a) = 0;
    if (root == nullptr) return;
    if (*GB_G(std::uint8_t*, 0x140d09940) == 0) {
        At<void*>(self, 0xa0) = nullptr;
        sub_1405f0550(root);
        sub_140af1ff0(root, 0xf8);
        std::memset(Bytes(self) + 0xc0, 0, 0x10);
        At<std::int32_t>(self, 0x100) = -1;
        At<std::int32_t>(self, 0x138) = -1;
        std::memset(Bytes(self) + 0xd0, 0, 0x10);
        std::memset(Bytes(self) + 0xe0, 0, 0x10);
        std::memset(Bytes(self) + 0xf0, 0, 0x10);
        std::memset(Bytes(self) + 0x108, 0, 0x10);
        std::memset(Bytes(self) + 0x118, 0, 0x10);
        std::memset(Bytes(self) + 0x128, 0, 0x10);
        return;
    }
    sub_1405f1340(root);
    const std::uint32_t timing = sub_1405bf190();
    sub_1405f3ae0(At<void*>(self, 0xa0), 1, 400, 0, timing);
    char* app = static_cast<char*>(sub_140008d50());
    const std::int32_t now = timing != 0 ? At<std::int32_t>(app, 0x1d4) : At<std::int32_t>(app, 0x1cc);
    At<std::int32_t>(self, 0x198) = 0;
    {
        StrGuard s;
        StrSetSso(&s.s, "TradeMenuOLD", 12);
        s.live = true;
        sub_140ad2440(reinterpret_cast<CxxString*>(Bytes(At<void*>(self, 0xa0)) + 0x28), &s.s);
    }
    if (At<void*>(self, 0x90) != nullptr) {
        bool call = false;
        if (sub_140621c50() == 0) {
            call = true;
        } else if (At<void*>(self, 0x78) != nullptr) {
            void* db = At<void*>(self, 0x78);
            StrGuard s;
            char alloc;
            sub_140075c40(&s.s, GB_GP(const char, 0x140c1b12f), &alloc);  // "touch"
            s.live = true;
            char* var = static_cast<char*>(sub_1405cfad0(db, &s.s));
            if (At<std::int32_t>(var, kVarType) == 0) VariantSetU32(var, 0);
            if (At<std::int32_t>(var, kVarData) != 0) {
                s.Dispose();
                if (At<void*>(self, 0x90) == nullptr) sub_140b99cb0();
                call = true;
            }
        }
        if (call) {
            bool arg = true;
            using Inv = void (*)(void*, bool*);
            reinterpret_cast<Inv>(At<void*>(self, 0x98))(Bytes(self) + 0x80, &arg);
        }
    }
    void* ent = At<void*>(self, 0xa0);
    FadeEntry* end = At<FadeEntry*>(self, 0xb0);
    const std::int32_t until = now + 400;
    FadeEntry* cap = At<FadeEntry*>(self, 0xb8);
    At<void*>(self, 0xa0) = nullptr;
    if (end != cap) {
        end->ent = ent;
        end->until = until;
        end->timing = static_cast<std::int32_t>(timing);
        At<FadeEntry*>(self, 0xb0) = end + 1;
    } else {
        FadeEntry* begin = At<FadeEntry*>(self, 0xa8);
        const std::int64_t bytes = reinterpret_cast<char*>(end) - reinterpret_cast<char*>(begin);
        const std::uint64_t count = static_cast<std::uint64_t>(bytes >> 4);
        if (count == 0x7ffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140c1b135));
        std::uint64_t grow = count != 0 ? count : 1;
        std::uint64_t n = count + grow;
        if (n > 0x7ffffffffffffffull) n = 0x7ffffffffffffffull;
        const std::uint64_t alloc_bytes = n << 4;
        FadeEntry* mem;
        {
            FadeEntGuard g{ent, true};
            mem = static_cast<FadeEntry*>(sub_140af2030(alloc_bytes));
            g.live = false;
        }
        FadeEntry* slot = reinterpret_cast<FadeEntry*>(reinterpret_cast<char*>(mem) + bytes);
        slot->ent = ent;
        slot->timing = static_cast<std::int32_t>(timing);
        slot->until = until;
        FadeEntry* new_end;
        if (end == begin) {
            new_end = mem;
        } else {
            FadeEntry* d = mem;
            for (FadeEntry* s = begin; s != end; ++s, ++d) {
                std::memcpy(d, s, 8);
                std::memcpy(Bytes(d) + 8, Bytes(s) + 8, 8);
            }
            new_end = reinterpret_cast<FadeEntry*>(reinterpret_cast<char*>(mem) + bytes);
        }
        new_end = new_end + 1;
        if (begin != nullptr)
            sub_140af1ff0(begin, reinterpret_cast<char*>(cap) - reinterpret_cast<char*>(begin));
        At<FadeEntry*>(self, 0xa8) = mem;
        At<FadeEntry*>(self, 0xb0) = new_end;
        At<FadeEntry*>(self, 0xb8) = reinterpret_cast<FadeEntry*>(reinterpret_cast<char*>(mem) + alloc_bytes);
    }
    At<std::uint8_t>(self, 0x19e) = 0;
    At<std::int32_t>(self, 0x100) = -1;
    At<std::int32_t>(self, 0x138) = -1;
    At<std::uint16_t>(self, 0x19c) = 0;
    ClearTradeSides(self);
}

// 0x1402dc080: close the menu and delete every fading-out menu entity.
std::uint64_t ResetTradeMenu(void* self) {
    CloseTradeMenu(self);
    FadeEntry* begin = At<FadeEntry*>(self, 0xa8);
    FadeEntry* end = At<FadeEntry*>(self, 0xb0);
    if (begin != end) {
        for (FadeEntry* e = begin; e != end; ++e) {
            void* ent = e->ent;
            if (ent != nullptr) {
                sub_1405f0550(ent);
                sub_140af1ff0(ent, 0xf8);
            }
        }
        At<FadeEntry*>(self, 0xb0) = begin;
    }
    void* root = At<void*>(self, 0xa0);
    At<void*>(self, 0xa0) = nullptr;
    if (root != nullptr) {
        sub_1405f0550(root);
        sub_140af1ff0(root, 0xf8);
    }
    At<std::int32_t>(self, 0x100) = -1;
    At<std::int32_t>(self, 0x138) = -1;
    At<std::uint8_t>(self, 0x19e) = 0;
    At<std::uint16_t>(self, 0x19c) = 0;
    At<std::int32_t>(self, 0x198) = 0;
    At<void*>(self, 0x10) = nullptr;
    ClearTradeSides(self);
    return 0;
}

namespace {
inline void SpDestroy(void* p) {
    void** vt = *static_cast<void***>(p);
    using Fn = void (*)(void*);
    if (vt[3] == reinterpret_cast<void*>(&sub_1400014a0))
        reinterpret_cast<Fn>(vt[1])(p);
    else
        reinterpret_cast<Fn>(vt[3])(p);
}
inline void StdFunctionDestroy(void* self, std::uint64_t off) {
    using Mgr = std::uint64_t (*)(void*, void*, int);
    Mgr m = At<Mgr>(self, off + 0x10);
    if (m != nullptr) m(Bytes(self) + off, Bytes(self) + off, 3);
}
}  // namespace

// 0x1402dc1a0: TradeMenu destructor body.
void TradeMenuDestroy(void* self) {
    ResetTradeMenu(self);
    sub_140006e40(Bytes(self) + 0x188);
    void* weak = At<void*>(self, 0x190);
    if (weak != nullptr && __atomic_sub_fetch(&At<std::int32_t>(weak, 0xc), 1, __ATOMIC_ACQ_REL) == 0)
        SpDestroy(weak);
    {
        CxxString* b = At<CxxString*>(self, 0x168);
        CxxString* e = At<CxxString*>(self, 0x170);
        if (e != b) {
            for (CxxString* s = b; s != e; ++s) StrDisposeInline(s);
            b = At<CxxString*>(self, 0x168);
        }
        if (b != nullptr)
            sub_140af1ff0(b, At<char*>(self, 0x178) - reinterpret_cast<char*>(b));
    }
    {
        FadeEntry* b = At<FadeEntry*>(self, 0xa8);
        FadeEntry* e = At<FadeEntry*>(self, 0xb0);
        if (e != b) {
            for (FadeEntry* f = b; f != e; ++f) {
                void* ent = f->ent;
                if (ent != nullptr) {
                    sub_1405f0550(ent);
                    sub_140af1ff0(ent, 0xf8);
                }
            }
            b = At<FadeEntry*>(self, 0xa8);
        }
        if (b != nullptr)
            sub_140af1ff0(b, At<char*>(self, 0xb8) - reinterpret_cast<char*>(b));
    }
    void* root = At<void*>(self, 0xa0);
    if (root != nullptr) {
        sub_1405f0550(root);
        sub_140af1ff0(root, 0xf8);
    }
    StdFunctionDestroy(self, 0x80);
    StdFunctionDestroy(self, 0x58);
    StdFunctionDestroy(self, 0x38);
    StdFunctionDestroy(self, 0x18);
    void* sp = At<void*>(self, 0x8);
    if (sp != nullptr && __atomic_sub_fetch(&At<std::int32_t>(sp, 0x8), 1, __ATOMIC_ACQ_REL) == 0) {
        using Fn = void (*)(void*);
        reinterpret_cast<Fn>((*static_cast<void***>(sp))[2])(sp);
        if (__atomic_sub_fetch(&At<std::int32_t>(sp, 0xc), 1, __ATOMIC_ACQ_REL) == 0) SpDestroy(sp);
    }
}

// ---------------------------------------------------------------------------
namespace {
struct DeleteGuard {
    void* p;
    std::uint64_t size;
    ~DeleteGuard() {
        if (p != nullptr) sub_140af1ff0(p, size);
    }
};
struct CompDtorGuard {
    void* p;
    ~CompDtorGuard() {
        if (p != nullptr) sub_1405ed160(p);
    }
};
inline void StrCreate(StrGuard* g, const char* lit, std::uint64_t n) {
    g->s.ptr = g->s.buf;
    std::uint64_t cap = n;
    char* p = sub_140ad2550(&g->s, &cap, 0);
    g->s.ptr = p;
    g->s.capacity = cap;
    g->live = true;
    std::memcpy(p, lit, n);
    g->s.ptr[cap] = 0;
    g->s.length = cap;
}
}  // namespace

// 0x1402dee50: build one side panel of the trade window: a bordered rect at
// (x, 0)-(menu_pos + (x, 0)), four "Tool" slot entities each with a
// TradeSelectComponent, and the side's "text" label.  `side` receives the
// rect (+0), the label (+8) and the four components (+0x10..+0x28).
void BuildTradeSide(void* self, void* side, float x) {
    float rect[4];
    rect[0] = x;
    rect[1] = 0.0f;
    rect[2] = At<float>(self, 0x1a0) + x;
    rect[3] = At<float>(self, 0x1a4) + 0.0f;
    void* panel = sub_1405f6de0(At<void*>(self, 0xa0), rect, 0x9f7d27a0u);
    char* vars;
    {
        StrGuard s;
        StrSetSso(&s.s, "RectRender", 10);
        s.live = true;
        vars = static_cast<char*>(sub_1405e98f0(panel, &s.s));
    }
    vars += 0x40;
    {
        StrGuard s1;
        StrCreate(&s1, "bmpBorderFileName", 0x11);
        void* var = sub_1405cfad0(vars, &s1.s);
        StrGuard s2;
        StrCreate(&s2, "game/gui_box_white.rttex", 0x18);
        sub_140627e00(var, &s2.s);
    }
    {
        StrGuard s;
        StrSetSso(&s.s, "borderColor", 11);
        s.live = true;
        void* var = sub_1405cfad0(vars, &s.s);
        VariantSetU32(var, 0xccb887ffu);
    }
    At<void*>(side, 0) = panel;
    char* metrics = At<char*>(self, 0x10);
    const std::uint64_t sel_init = 0x00000000ffffffffull;
    float y = static_cast<float>(static_cast<std::int32_t>(
                  static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)) * 15.0f));
    y = y / 768.0f;
    y = y + 10.0f;
    const float left = 18.0f;
    for (std::uint64_t i = 0; i != 4;) {
        char* tool = static_cast<char*>(sub_140af2030(0xf8));
        {
            StrGuard s;
            StrSetSso(&s.s, "Tool", 4);
            s.live = true;
            {
                DeleteGuard g{tool, 0xf8};
                sub_1405ea620(tool, &s.s);
                g.p = nullptr;
            }
            At<void*>(tool, 0xd0) = panel;
            void** node = static_cast<void**>(sub_140af2030(0x18));
            node[2] = tool;
            sub_140ae6730(node, static_cast<char*>(panel) + 0x48);
            At<std::uint64_t>(panel, 0x58) += 1;
        }
        char* comp = static_cast<char*>(sub_140af2030(0xb0));
        {
            DeleteGuard del{comp, 0xb0};
            sub_1405eb320(comp);
            CompDtorGuard dtor{comp};
            At<void*>(comp, 0) = GB_GP(void, 0x140c1bae0);  // TradeSelectComponent vtable
            StrGuard s;
            StrSetSso(&s.s, "TradeSelect", 11);
            s.live = true;
            At<std::uint32_t>(comp, 0xa0) = 0;
            At<void*>(comp, 0xa8) = self;
            At<std::uint64_t>(comp, 0x98) = sel_init;
            sub_140ad2440(reinterpret_cast<CxxString*>(comp + 0x18), &s.s);
            dtor.p = nullptr;
            del.p = nullptr;
        }
        sub_1405e92c0(tool, comp);
        std::int32_t side_id = At<std::int32_t>(side, 0x30);
        At<void*>(side, 0x10 + 8 * i) = comp;
        At<std::int32_t>(comp, 0x98) = side_id;
        Vec2f sz;
        sz.x = At<float>(metrics, 0x2d8);
        sz.y = sz.x;
        sub_1405faa00(tool, &sz);
        float fi = static_cast<float>(static_cast<std::int32_t>(i));
        ++i;
        float a = At<float>(metrics, 0x2d8) * fi;
        float b = fi * At<float>(metrics, 0x2d4);
        Vec2f pos;
        pos.y = y;
        a = a + left;
        a = a + b;
        pos.x = a;
        sub_1405fab70(tool, &pos);
    }
    StrGuard empty;
    StrInitEmpty(&empty.s);
    empty.live = true;
    y = y + At<float>(metrics, 0x2d8);
    const float font = At<float>(self, 0x144);
    float sh = static_cast<float>(static_cast<std::int32_t>(
                   static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0)) * 10.0f));
    sh = sh * 0.0009765625f;
    sh = sh + 20.0f;
    Vec2f size;
    size.x = At<float>(self, 0x1a0) - sh;
    size.y = At<float>(self, 0x1a4);
    float half = 0.5f * At<float>(metrics, 0x2d4);
    y = y + half;
    StrGuard name;
    StrSetSso(&name.s, "text", 4);
    name.live = true;
    Vec2f pos;
    pos.x = left;
    pos.y = y;
    void* label = sub_1405f6680(panel, name.s.buf, 4, &pos, &size, &empty.s, font, 0);
    At<void*>(side, 8) = label;
    name.Dispose();
    empty.Dispose();
    sub_1405f2600(At<void*>(side, 8), At<std::uint32_t>(self, 0x140), 0.0f);
}

// ---------------------------------------------------------------------------
namespace {
// Temporary boost::function holding boost::bind(memfn, this, _1) (trivial
// manager: vtable pointer | 1) and the signals2 slot built from it.
inline void BoostFnRelease(char* fn) {
    std::uintptr_t vt = At<std::uintptr_t>(fn, 0);
    if (vt != 0 && (vt & 1) == 0) {
        using Mgr = void (*)(void*, void*, int);
        Mgr m = *reinterpret_cast<Mgr*>(vt & ~static_cast<std::uintptr_t>(1));
        if (m != nullptr) m(fn + 8, fn + 8, 2);
    }
}

struct SlotGuard {
    char* slot;
    int state;  // 1: function member being assigned, 2: slot complete
    ~SlotGuard() {
        if (state == 2) {
            sub_1400040b0(slot);
        } else if (state == 1) {
            BoostFnRelease(slot + 0x18);
            sub_140078310(slot);
        }
    }
};

void ConnectMemberSlot(void* self, void* vardb, CxxString* name, void* memfn) {
    char* sig = static_cast<char*>(sub_1405cff00(vardb, name));
    alignas(16) char fn[0x20];
    At<std::uintptr_t>(fn, 0) = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c1bab0)) | 1;
    At<void*>(fn, 0x8) = memfn;
    At<std::uint64_t>(fn, 0x10) = 0;
    At<void*>(fn, 0x18) = self;
    alignas(16) char slot[0x40];
    std::memset(slot, 0, 0x20);
    {
        SlotGuard g{slot, 1};
        sub_1400ab140(fn, slot + 0x18);
        g.state = 0;
    }
    BoostFnRelease(fn);
    SlotGuard sg{slot, 2};
    sub_140001b10(slot, static_cast<char*>(self) + 8);
    std::int32_t group = 1;
    alignas(16) void* conn[2];
    sub_140097750(conn, At<void*>(sig, 0x18), &group, slot);
    if (conn[1] != nullptr) sub_140001ae0(conn[1]);
}

void InitDefaultVar(char* vardb, const char* name, std::uint64_t len, std::uint32_t type, std::uint32_t value) {
    alignas(16) unsigned char var[kVarSize];
    StrInitEmpty(&At<CxxString>(var, kVarStr));
    At<void*>(var, kVarSig) = nullptr;
    At<std::uint32_t>(var, kVarType) = type;
    At<std::uint32_t>(var, kVarData) = value;
    struct VarGuard {
        void* v;
        ~VarGuard() { sub_140622750(v); }
    } vg{var};
    StrGuard s;
    StrSetSso(&s.s, name, len);
    s.live = true;
    sub_1405cf700(vardb, &s.s, var);
}
}  // namespace

// 0x1402e0c90: TradeSelectComponent::OnAdd(Entity*) (vtable 0x140c1bae0 slot 2).
void TradeSelectComponent_OnAdd(void* self, void* ent) {
    At<void*>(self, 0x38) = ent;
    char* db = static_cast<char*>(ent) + 0x78;
    {
        StrGuard s;
        StrSetSso(&s.s, "size2d", 6);
        s.live = true;
        char* v = static_cast<char*>(sub_1405cfad0(db, &s.s));
        if (At<std::int32_t>(v, kVarType) == 0) {
            void* sig = At<void*>(v, kVarSig);
            At<std::uint32_t>(v, kVarType) = 3;
            At<std::uint64_t>(v, kVarData) = 0;
            if (sig != nullptr) sub_140088ca0(At<void*>(sig, 8), v);
        }
    }
    {
        StrGuard s;
        StrSetSso(&s.s, "pos2d", 5);
        s.live = true;
        char* v = static_cast<char*>(sub_1405cfad0(db, &s.s));
        if (At<std::int32_t>(v, kVarType) == 0) {
            void* sig = At<void*>(v, kVarSig);
            At<std::uint32_t>(v, kVarType) = 3;
            At<std::uint64_t>(v, kVarData) = 0;
            if (sig != nullptr) sub_140088ca0(At<void*>(sig, 8), v);
        }
    }
    InitDefaultVar(db, "color", 5, 5, 0xffffffffu);
    InitDefaultVar(db, "colorMod", 8, 5, 0xffffffffu);
    InitDefaultVar(db, "alpha", 5, 1, 0x3f800000u);
    {
        StrGuard s;
        StrSetSso(&s.s, "OnRender", 8);
        s.live = true;
        ConnectMemberSlot(self, db, &s.s, reinterpret_cast<void*>(&sub_1402d8f50));
    }
    {
        StrGuard s;
        StrSetSso(&s.s, "OnUpdate", 8);
        s.live = true;
        ConnectMemberSlot(self, db, &s.s, reinterpret_cast<void*>(&sub_1402d6f20));
    }
    void* touch = sub_140af2030(0x108);
    {
        DeleteGuard g{touch, 0x108};
        sub_140616160(touch);
        g.p = nullptr;
    }
    sub_1405e92c0(ent, touch);
    {
        StrGuard s;
        char alloc;
        sub_140075c40(&s.s, GB_GP(const char, 0x140c1b2c3), &alloc);  // "OnTouchStart"
        s.live = true;
        ConnectMemberSlot(self, db, &s.s, GB_G(void*, 0x140d04d60));
    }
    alignas(16) unsigned char rect[16];
    std::memcpy(rect, GB_GP(const unsigned char, 0x140c1bda0), 16);
    sub_1405f4700(ent, rect);
}

// ---------------------------------------------------------------------------
namespace {
inline bool FadeExpired(FadeEntry* e) {
    const std::uint32_t until = static_cast<std::uint32_t>(e->until);
    char* app = static_cast<char*>(sub_140008d50());
    const std::uint32_t now = e->timing != 0 ? At<std::uint32_t>(app, 0x1d4) : At<std::uint32_t>(app, 0x1cc);
    return now >= until;
}

inline void MoveFadeEntity(FadeEntry* dst, FadeEntry* src) {
    void* moved = src->ent;
    src->ent = nullptr;
    void* old = dst->ent;
    dst->ent = moved;
    if (old != nullptr) {
        sub_1405f0550(old);
        sub_140af1ff0(old, 0xf8);
    }
}

// Empty VariantList (7 Variants of type 0) passed to "OnUpdate".
void CallOnUpdate(void* ent) {
    alignas(16) unsigned char list[7 * kVarSize];
    for (int i = 0; i < 7; ++i) {
        void* v = list + i * kVarSize;
        At<std::uint32_t>(v, kVarType) = 0;
        StrInitEmpty(&At<CxxString>(v, kVarStr));
        At<void*>(v, kVarSig) = nullptr;
    }
    struct ListGuard {
        unsigned char* l;
        ~ListGuard() {
            for (int i = 6; i >= 0; --i) sub_140622750(l + i * kVarSize);
        }
    } lg{list};
    StrGuard s;
    StrSetSso(&s.s, "OnUpdate", 8);
    s.live = true;
    sub_1405e9390(ent, &s.s, list);
}
}  // namespace

// 0x1402de470: TradeMenu per-frame update: drop fade-outs whose time has
// passed (std::remove_if + erase on the unique_ptr vector), forward
// "OnUpdate" to the remaining ones, keep the menu pinned and update it.
void TradeMenuOnUpdate(void* self) {
    FadeEntry* last = At<FadeEntry*>(self, 0xb0);
    FadeEntry* it = At<FadeEntry*>(self, 0xa8);
    if (it != last) {
        while (it != last && !FadeExpired(it)) ++it;
        FadeEntry* first_keep;  // begin of the OnUpdate range
        FadeEntry* range_end;
        if (it == last) {
            range_end = At<FadeEntry*>(self, 0xb0);
            first_keep = At<FadeEntry*>(self, 0xa8);
        } else {
            FadeEntry* dest = it;
            for (FadeEntry* p = it + 1; p != last; ++p) {
                const std::uint32_t until = static_cast<std::uint32_t>(p->until);
                char* app = static_cast<char*>(sub_140008d50());
                std::int32_t timing = p->timing;
                const std::uint32_t now = timing != 0 ? At<std::uint32_t>(app, 0x1d4) : At<std::uint32_t>(app, 0x1cc);
                if (now < until) {
                    void* moved = p->ent;
                    p->ent = nullptr;
                    void* old = dest->ent;
                    dest->ent = moved;
                    if (old != nullptr) {
                        sub_1405f0550(old);
                        sub_140af1ff0(old, 0xf8);
                        timing = p->timing;
                    }
                    dest->timing = timing;
                    dest->until = p->until;
                    ++dest;
                }
            }
            FadeEntry* end = At<FadeEntry*>(self, 0xb0);
            bool destroy = true;
            if (last == dest) {
                first_keep = At<FadeEntry*>(self, 0xa8);
                range_end = At<FadeEntry*>(self, 0xb0);
                destroy = false;
            } else if (last != end) {
                FadeEntry* d = dest;
                for (FadeEntry* src = last;; ++d) {
                    MoveFadeEntity(d, src);
                    std::memcpy(Bytes(d) + 8, Bytes(src) + 8, 8);
                    ++src;
                    if (end == src) break;
                }
                end = At<FadeEntry*>(self, 0xb0);
                dest = reinterpret_cast<FadeEntry*>(reinterpret_cast<char*>(dest) +
                                                    (reinterpret_cast<char*>(end) - reinterpret_cast<char*>(last)));
                if (dest == end) {
                    first_keep = At<FadeEntry*>(self, 0xa8);
                    range_end = dest;
                    destroy = false;
                }
            }
            if (destroy) {
                for (FadeEntry* e = dest; e != end; ++e) {
                    void* ent = e->ent;
                    if (ent != nullptr) {
                        sub_1405f0550(ent);
                        sub_140af1ff0(ent, 0xf8);
                    }
                }
                At<FadeEntry*>(self, 0xb0) = dest;
                first_keep = At<FadeEntry*>(self, 0xa8);
                range_end = dest;
            }
        }
        for (FadeEntry* e = first_keep; range_end != e; ++e) CallOnUpdate(e->ent);
    }
    if (At<void*>(self, 0xa0) == nullptr) return;
    void* obj = At<void*>(self, 0x10);
    if (obj != nullptr) {
        float y = sub_1402cdf50(obj);
        Vec2f pos;
        pos.x = 0.0f;
        pos.y = y - At<float>(self, 0x148);
        sub_1405fab70(At<void*>(self, 0xa0), &pos);
    }
    CallOnUpdate(At<void*>(self, 0xa0));
}

// ---------------------------------------------------------------------------
// std::function managers of empty / pointer-capturing lambdas and the small
// lambda bodies of TradeMenu::Verify*Fixtures.
namespace {
enum : std::int32_t { kGetTypeInfo = 0, kGetFunctorPtr = 1, kCloneFunctor = 2 };
}  // namespace

#define GB_MGR_E(NAME, TI)                                                        \
    std::uint64_t NAME(void* dest, void* src, std::int32_t op) {                  \
        if (op == kGetTypeInfo) {                                                 \
            *reinterpret_cast<void**>(dest) = static_cast<void*>(GB_GP(char, TI)); \
            return 0;                                                             \
        }                                                                         \
        if (op == kGetFunctorPtr) *reinterpret_cast<void**>(dest) = src;         \
        return 0;                                                                 \
    }
#define GB_MGR_P(NAME, TI)                                                        \
    std::uint64_t NAME(void* dest, void* src, std::int32_t op) {                  \
        if (op == kGetTypeInfo) {                                                 \
            *reinterpret_cast<void**>(dest) = static_cast<void*>(GB_GP(char, TI)); \
            return 0;                                                             \
        }                                                                         \
        if (op == kGetFunctorPtr) {                                               \
            *reinterpret_cast<void**>(dest) = src;                                \
            return 0;                                                             \
        }                                                                         \
        if (op == kCloneFunctor)                                                  \
            *reinterpret_cast<void**>(dest) = *reinterpret_cast<void**>(src);    \
        return 0;                                                                 \
    }

GB_MGR_E(Manager_1402e14e0, 0x140c1d448)
GB_MGR_E(Manager_1402e1510, 0x140c1d458)
GB_MGR_E(Manager_1402e1540, 0x140c1d468)
GB_MGR_E(Manager_1402e1570, 0x140c1d418)
GB_MGR_E(Manager_1402e15a0, 0x140c1d428)
GB_MGR_E(Manager_1402e15d0, 0x140c1d438)
GB_MGR_E(Manager_1402e1600, 0x140c1d3e8)
GB_MGR_E(Manager_1402e1630, 0x140c1d3f8)
GB_MGR_E(Manager_1402e1660, 0x140c1d408)
GB_MGR_E(Manager_1402e16d0, 0x140c1d498)
GB_MGR_E(Manager_1402e1710, 0x140c1d4a8)
GB_MGR_P(Manager_1402e1740, 0x140c1d4b8)
GB_MGR_P(Manager_1402e1790, 0x140c1d488)

#undef GB_MGR_E
#undef GB_MGR_P

// 0x1402e1690: [&menu]{ ++menu.counter_180; }  (returns the captured pointer in rax)
std::uint64_t Lambda_1402e1690(void** ctx) {
    char* m = static_cast<char*>(*ctx);
    At<std::int32_t>(m, 0x180) += 1;
    return reinterpret_cast<std::uint64_t>(m);
}
// 0x1402e16a0: return menu.value_150
std::uint64_t Lambda_1402e16a0(void** ctx) {
    return At<std::uint32_t>(*ctx, 0x150);
}
// 0x1402e16b0: (*captured != 0) & (*arg == 8), with the original's upper bits
std::uint64_t Lambda_1402e16b0(std::int32_t** ctx, std::int32_t* arg) {
    std::uint32_t v = static_cast<std::uint32_t>(**ctx);
    std::uint32_t a = (v & 0xffffff00u) | (v != 0 ? 1u : 0u);
    std::uint32_t d = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(arg));
    std::uint32_t b = (d & 0xffffff00u) | (*arg == 8 ? 1u : 0u);
    return a & b;
}
std::uint64_t Return4_1402e1700() { return 4; }
std::uint64_t Return4_1402e17e0() { return 4; }
// 0x1402e1780 / 0x1402e17d0 / 0x1402e17f0: empty lambda bodies (1-byte ret followed by
// padding that build.py treats as the next symbol: --check reports "only 1 bytes before the
// next function", so these stay unhooked; the bodies are kept for completeness).
void EmptyLambda_1402e1780() {}
void EmptyLambda_1402e17d0() {}
void EmptyLambda_1402e17f0() {}


}  // namespace gt::inventory

// ---- callees used by 0x1402df520 / 0x1402dff50 ------------------------------
extern "C" {
void* sub_14062d8d0(std::uint64_t index, void* table);           // font table entry (+0x12: int16 height)
void sub_140ad2260(CxxString* s, std::uint64_t n);                // basic_string::reserve
void* sub_1405f63c0(void* parent, const char* name, std::uint64_t name_len, float x, float y,
                    CxxString* text);                             // create text label entity
void sub_1405f2f00(void* ent);
std::uint32_t sub_1405f3040(void* ent);
void sub_1405c0e40(gt::inventory::Vec2f* out, gt::inventory::Vec2f* size, std::uint32_t align);
void sub_1405faaa0(gt::inventory::Vec2f* out, void* ent);
void* sub_1405f7010(void* parent, gt::inventory::Vec2f* pos, gt::inventory::Vec2f* size, std::uint32_t color);
CxxString* sub_140acf670(CxxString* s, std::uint64_t pos, std::uint64_t n1, const char* p,
                         std::uint64_t n2);                       // basic_string::_M_replace
void sub_1405e9a20(void* parent, void* child);                   // Entity::AddEntity
void sub_1406160c0(void* comp);
void sub_1406026b0(void* comp);
void sub_14008b3b0(void* conn_out, void* sig_impl, void* slot);   // signal::connect (no group)
void sub_1405f47c0(void* ent);
void sub_1402dc3c0();                                             // bound TradeMenu member (address only)
void sub_1402dbc20(void* self);                                   // close trade menu (this batch)
void sub_1402dee50(void* self, void* side, float x);              // build trade side (this batch)
void sub_140088440(CxxString* s, const char* b, const char* e, int tag);  // _M_construct<const char*>
void sub_1405f2ba0(void* idx, void* scale, float max_h);
float sub_1405c4810(float v);
float sub_1405c47e0(float v);
std::int32_t sub_1405c3b10();
void sub_140085a30(CxxString* out, const char* lhs, const CxxString* rhs);  // operator+(const char*, const string&)
void sub_1405f1f50(float* rect_out, void* ent, std::uint32_t flag);
void sub_140001520(CxxString* out, std::uint32_t v);              // std::to_string(unsigned)
void* sub_1402df520(void* self, CxxString* name, CxxString* text, gt::inventory::Vec2f* pos,
                    float width);                                 // CreateTradeButton (this batch)
}

namespace gt::inventory {
namespace {

inline std::int16_t FontHeight(std::uint32_t index) {
    char* app = static_cast<char*>(sub_140008d50());
    return *reinterpret_cast<std::int16_t*>(static_cast<char*>(sub_14062d8d0(index, app + 0x2c0)) + 0x12);
}

// Inline std::string move construction (dst <- std::move(*src)), copying the
// local buffer bytewise like the original ((len + 1) & 0x3f bytes).
inline void StrMoveConstruct(CxxString* dst, CxxString* src) {
    dst->ptr = dst->buf;
    if (src->ptr != src->buf) {
        dst->ptr = src->ptr;
        dst->capacity = src->capacity;
    } else {
        std::uint32_t n = static_cast<std::uint32_t>(src->length + 1) & 0x3f;
        for (std::uint32_t i = 0; i < n; ++i) dst->buf[i] = src->buf[i];
    }
    dst->length = src->length;
    src->ptr = src->buf;
    src->buf[0] = 0;
    src->length = 0;
}

inline void StrFromLiteral(StrGuard* g, const char* lit) {
    char alloc;
    sub_140075c40(&g->s, lit, &alloc);
    g->live = true;
}

struct BoostFnGuard {
    char* fn;
    ~BoostFnGuard() { BoostFnRelease(fn); }
};

// layout: std::function<R(Args...)> (GCC): functor[16], manager +0x10, invoker +0x18.
struct StdFunction {
    unsigned char functor[16];
    void (*manager)(void*, void*, int);
    void* invoker;
};
static_assert(sizeof(StdFunction) == 0x20);

// *dst = std::move(*src) exactly as the inlined libstdc++ sequence does:
// function(std::move(src)).swap(dst), then destroy the temporary.
inline void StdFunctionMoveAssign(StdFunction* dst, StdFunction* src) {
    auto mgr = src->manager;
    void* inv = src->invoker;
    alignas(16) StdFunction tmp;
    std::memset(tmp.functor, 0, 16);
    if (mgr != nullptr) {
        std::memcpy(tmp.functor, src->functor, 16);
        src->manager = nullptr;
        src->invoker = nullptr;
    }
    unsigned char old_functor[16];
    std::memcpy(old_functor, dst->functor, 16);
    std::memcpy(dst->functor, tmp.functor, 16);
    auto old_mgr = dst->manager;
    void* old_inv = dst->invoker;
    std::memcpy(tmp.functor, old_functor, 16);
    dst->manager = mgr;
    dst->invoker = inv;
    tmp.manager = old_mgr;
    tmp.invoker = old_inv;
    if (old_mgr != nullptr) old_mgr(&tmp, &tmp, 3);
}

}  // namespace

// 0x1402df520: create a TradeMenu button: a text label "LABEL_<name>" at
// `pos` (font chosen by `width`), a bordered "BGRect<label>" rect behind it
// with touch/button components whose "OnButtonSelected" is bound to the
// TradeMenu member 0x1402dc3c0, then fade both in.  Returns the rect entity.
void* CreateTradeButton(void* self, CxxString* name, CxxString* text, Vec2f* pos, float width) {
    std::uint32_t font = 0;
    float scale = width / static_cast<float>(FontHeight(0));
    if (!(scale <= 1.0f)) {
        font = 1;
        scale = width / static_cast<float>(FontHeight(1));
    }
    void* label;
    {
        StrGuard copy;
        copy.s.ptr = copy.s.buf;
        sub_1400883a0(&copy.s, text->ptr, text->length);
        copy.live = true;
        const float px = pos->x;
        const float py = pos->y;
        const char* nptr = name->ptr;
        const std::uint64_t nlen = name->length;
        StrGuard full;
        StrInitEmpty(&full.s);
        full.live = true;
        sub_140ad2260(&full.s, nlen + 6);
        if (static_cast<std::uint64_t>(full.s.length + 0x8000000000000007ull) <= 5)
            sub_140b99a30(GB_GP(const char, 0x140c1b11a));
        sub_140ad2390(&full.s, GB_GP(const char, 0x140c1b1f6), 6);  // "LABEL_"
        if (0x7ffffffffffffffeull - full.s.length < nlen) sub_140b99a30(GB_GP(const char, 0x140c1b11a));
        sub_140ad2390(&full.s, nptr, nlen);
        label = sub_1405f63c0(At<void*>(self, 0xa0), full.s.ptr, full.s.length, px, py, &copy.s);
        full.Dispose();
        copy.Dispose();
    }
    sub_1405f2600(label, font, scale);
    sub_1405f2f00(label);
    const float f = static_cast<float>(static_cast<std::int32_t>(
        static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0)) * 10.0f));
    const float k = 0.0009765625f;
    const float off_x = f * k;
    const float off_y = (k * f) * 0.6f;
    const float grow_x = off_x * 2.0f;
    const float grow_y = off_x * 1.8f;
    Vec2f size;
    sub_1405fa930(&size, label);
    const float label_h = size.y;
    float h = static_cast<float>(FontHeight(font));
    const std::uint32_t align = sub_1405f3040(label);
    h = h * scale;
    h = (h > label_h) ? h : label_h;
    size.y = h;
    Vec2f offset;
    sub_1405c0e40(&offset, &size, align);
    Vec2f lpos;
    sub_1405faaa0(&lpos, label);
    void* parent = At<void*>(label, 0xd0);
    Vec2f rpos;
    rpos.x = (lpos.x - offset.x) - off_x;
    rpos.y = (lpos.y - offset.y) - off_y;
    Vec2f rsize;
    rsize.x = size.x + grow_x;
    rsize.y = h + grow_y;
    void* rect = sub_1405f7010(parent, &rpos, &rsize, 0xccb887ffu);
    {
        StrGuard s50;
        StrSetSso(&s50.s, "RectRender", 10);
        s50.live = true;
        char* comp = static_cast<char*>(sub_1405e98f0(rect, &s50.s));
        StrGuard s70;
        StrCreate(&s70, "bmpBorderFileName", 0x11);
        void* var = sub_1405cfad0(comp + 0x40, &s70.s);
        StrGuard s90;
        StrFromLiteral(&s90, GB_GP(const char, 0x140c1b1fd));  // "game/gui_box_upwhite.rttex"
        sub_140627e00(var, &s90.s);
        s90.Dispose();
        s70.Dispose();
        s50.Dispose();
    }
    {
        StrGuard s70;
        StrSetSso(&s70.s, "RectRender", 10);
        s70.live = true;
        char* comp = static_cast<char*>(sub_1405e98f0(rect, &s70.s));
        StrGuard s90;
        StrSetSso(&s90.s, "borderColor", 11);
        s90.live = true;
        void* var = sub_1405cfad0(comp + 0x40, &s90.s);
        VariantSetU32(var, 0xccb887ffu);
        s90.Dispose();
        s70.Dispose();
    }
    CxxString* rect_name = &At<CxxString>(rect, 0x28);
    {
        StrGuard copy;
        copy.s.ptr = copy.s.buf;
        sub_1400883a0(&copy.s, At<CxxString>(label, 0x28).ptr, At<CxxString>(label, 0x28).length);
        copy.live = true;
        CxxString* r = sub_140acf670(&copy.s, 0, 0, GB_GP(const char, 0x140c1b218), 6);  // "BGRect"
        StrGuard moved;
        StrMoveConstruct(&moved.s, r);
        moved.live = true;
        sub_140ad2440(rect_name, &moved.s);
        moved.Dispose();
        copy.Dispose();
    }
    sub_1405e9a20(parent, rect);
    {
        void* c = sub_140af2030(0xd8);
        {
            DeleteGuard g{c, 0xd8};
            sub_1406160c0(c);
            g.p = nullptr;
        }
        sub_1405e92c0(rect, c);
    }
    {
        void* c = sub_140af2030(0x128);
        {
            DeleteGuard g{c, 0x128};
            sub_1406026b0(c);
            g.p = nullptr;
        }
        sub_1405e92c0(rect, c);
    }
    {
        StrGuard s50;
        StrCreate(&s50, "OnButtonSelected", 0x10);
        char* sig = static_cast<char*>(sub_1405cff00(static_cast<char*>(rect) + 0x78, &s50.s));
        alignas(16) char slot[0x40];
        std::memset(slot, 0, 0x20);
        alignas(16) char fn[0x20];
        At<std::uintptr_t>(fn, 0) = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c1bac0)) | 1;
        At<void*>(fn, 0x8) = reinterpret_cast<void*>(&sub_1402dc3c0);
        At<std::uint64_t>(fn, 0x10) = 0;
        At<void*>(fn, 0x18) = self;
        {
            SlotGuard sg{slot, 1};
            {
                BoostFnGuard fg{fn};
                sub_1400ab140(fn, slot + 0x18);
            }
            sg.state = 2;
            sub_140001b10(slot, self);
            alignas(16) void* conn[2];
            sub_14008b3b0(conn, At<void*>(sig, 0x18), slot);
            if (conn[1] != nullptr) sub_140001ae0(conn[1]);
        }
        s50.Dispose();
    }
    {
        alignas(16) std::uint64_t zero[2] = {0, 0};
        sub_1405f4700(rect, zero);
    }
    {
        StrGuard copy;
        copy.s.ptr = copy.s.buf;
        sub_1400883a0(&copy.s, name->ptr, name->length);
        copy.live = true;
        sub_140ad2440(rect_name, &copy.s);
        copy.Dispose();
    }
    sub_1405f30f0(label, text);
    sub_1405f47c0(rect);
    sub_1405ee3e0(rect, 300, 0, sub_1405bf190());
    sub_1405ee3e0(label, 300, 150, sub_1405bf190());
    return rect;
}

// 0x1402dff50: open the trade window with the player `net_id` (name
// `other_name`): close any previous one, take over the three callbacks,
// create the "TradeGUI" root, reset the state, then (if the other player is
// known) build both sides, the Cancel/Accept buttons and send
// "action|trade_started\nnetid|<id>\n" through the send callback (+0x18).
void TradeMenuOpen(void* self, CxxString* other_name, std::uint32_t net_id, void* inventory,
                   std::int32_t side_id, StdFunction* send_fn, StdFunction* fn38, StdFunction* fn58,
                   StdFunction* exists_fn) {
    char* inv = static_cast<char*>(inventory);
    sub_1402dbc20(self);
    At<void*>(self, 0x10) = inventory;
    StdFunctionMoveAssign(&At<StdFunction>(self, 0x18), send_fn);
    StdFunctionMoveAssign(&At<StdFunction>(self, 0x38), fn38);
    StdFunctionMoveAssign(&At<StdFunction>(self, 0x58), fn58);
    {
        void* root = sub_140af2030(0xf8);
        DeleteGuard del{root, 0xf8};
        StrGuard s;
        s.s.ptr = s.s.buf;
        const char* lit = GB_GP(const char, 0x140c1b21f);  // "TradeGUI"
        sub_140088440(&s.s, lit, lit + 8, 0);
        s.live = true;
        sub_1405ea620(root, &s.s);
        del.p = nullptr;
        s.Dispose();
        void* old = At<void*>(self, 0xa0);
        At<void*>(self, 0xa0) = root;
        if (old != nullptr) {
            sub_1405f0550(old);
            sub_140af1ff0(old, 0xf8);
        }
    }
    At<std::uint64_t>(self, 0x144) = 0x3f800000ull;
    At<std::uint32_t>(self, 0x140) = 0;
    At<std::uint64_t>(self, 0x1a0) = 0;
    At<std::uint32_t>(self, 0x198) = 0;
    At<std::uint8_t>(self, 0x19e) = 0;
    At<std::uint16_t>(self, 0x19c) = 0;
    At<std::uint32_t>(self, 0x100) = 0xffffffffu;
    At<std::uint32_t>(self, 0x138) = 0xffffffffu;
    std::memset(Bytes(self) + 0xd0, 0, 0x30);
    std::memset(Bytes(self) + 0x108, 0, 0x30);

    if (At<std::uint8_t>(self, 0x158) == 0) {
        // the other player must be in the App's net-id map (std::map<int, ...>
        // header at App+0xed78, key at App+0xedb8)
        char* app = static_cast<char*>(sub_140008d50());
        char* node = At<char*>(app, 0xed80);
        if (node == nullptr) return;
        char* header = app + 0xed78;
        const std::int32_t key = At<std::int32_t>(app, 0xedb8);
        char* best = header;
        do {
            char* left = At<char*>(node, 0x10);
            char* right = At<char*>(node, 0x18);
            if (key > At<std::int32_t>(node, 0x20)) {
                node = right;
            } else {
                best = node;
                node = left;
            }
        } while (node != nullptr);
        if (header == best) return;
        if (At<std::int32_t>(best, 0x20) > key) return;
    } else if (At<std::uint8_t>(self, 0x159) == 0) {
        return;
    }

    if (At<void*>(inv, 0x260) == nullptr) {
        sub_140305160(GB_GP(const char, 0x140c1b228));  // "Error, no inventory"
        return;
    }
    if (exists_fn->manager != nullptr) {
        std::uint32_t arg = net_id;
        using Inv = bool (*)(void*, std::uint32_t*);
        if (!reinterpret_cast<Inv>(exists_fn->invoker)(exists_fn, &arg)) {
            sub_140305160(GB_GP(const char, 0x140c1b23c));  // "other player doesn't exist!"
            return;
        }
    }
    if (At<void*>(self, 0x90) != nullptr) {
        bool arg = false;
        using Inv = void (*)(void*, bool*);
        At<Inv>(self, 0x98)(Bytes(self) + 0x80, &arg);
    }
    std::int32_t* screen_w = GB_G(std::int32_t*, 0x140d099a0);
    float max_h = 26.0f;
    if (*screen_w > 0x3ff || *GB_G(std::int32_t*, 0x140d099b0) > 0x3ff) {
        if (!(sub_1405c3b10() > 0x111)) max_h = 29.0f;
    }
    sub_1405f2ba0(Bytes(self) + 0x140, Bytes(self) + 0x144, max_h);
    {
        float t = At<float>(inv, 0x2e0) + 20.0f;
        float r = sub_1405c4810(10.0f);
        At<float>(self, 0x1a0) = r + t;
    }
    float y0 = 20.0f + At<float>(inv, 0x2e4);
    float y;
    {
        char* app = static_cast<char*>(sub_140008d50());
        std::int16_t fh = *reinterpret_cast<std::int16_t*>(
            static_cast<char*>(sub_14062d8d0(At<std::uint32_t>(self, 0x140), app + 0x2c0)) + 0x12);
        y = static_cast<float>(fh) * At<float>(self, 0x144);
        y = y + y0;
    }
    if (*screen_w > 0x1e0 || *GB_G(std::int32_t*, 0x140d099b0) > 0x1e0) {
        y = y + sub_1405c47e0(8.0f);
    }
    At<std::uint32_t>(self, 0x138) = net_id;
    At<std::int32_t>(self, 0x100) = side_id;
    At<float>(self, 0x1a4) = y;
    sub_1402dee50(self, Bytes(self) + 0xd0, 9.0f);
    {
        float x2 = static_cast<float>(*screen_w) - 9.0f;
        x2 = x2 - At<float>(self, 0x1a0);
        sub_1402dee50(self, Bytes(self) + 0x108, x2);
    }
    {
        StrGuard s;
        StrFromLiteral(&s, GB_GP(const char, 0x140c1b258));  // "`oSelect item then tap above."
        void* label = At<void*>(self, 0xd8);
        if (label != nullptr) sub_1405f30f0(label, &s.s);
        s.Dispose();
    }
    {
        StrGuard s;
        sub_140085a30(&s.s, GB_GP(const char, 0x140c1b276), other_name);  // "Waiting for " + name
        s.live = true;
        void* label = At<void*>(self, 0x110);
        if (label != nullptr) sub_1405f30f0(label, &s.s);
        s.Dispose();
    }
    float bx = 0.3f * At<float>(inv, 0x2e0);
    bx = bx * 0.5f;
    bx = bx + 23.4f;
    const float half = 0.5f * At<float>(inv, 0x2e4);
    float bscale = half;
    if (*screen_w > 0x3ff || *GB_G(std::int32_t*, 0x140d099b0) > 0x3ff) {
        std::int32_t r = sub_1405c3b10();
        bscale = half;
        std::int32_t w;
        if (r > 0x111) {
            w = *screen_w;
        } else {
            w = *screen_w;
            bscale = bscale * 0.8f;
        }
        if (w == 0x400) {
            if (*GB_G(std::int32_t*, 0x140d099b0) == 0x300) bx = bx + 25.0f;
        } else if (w == 0x300) {
            if (*GB_G(std::int32_t*, 0x140d099b0) == 0x400) bx = bx + 25.0f;
        }
    }
    const float by = half + At<float>(self, 0x1a4);
    Vec2f bpos;
    bpos.x = bx;
    bpos.y = by;
    {
        StrGuard text;
        StrFromLiteral(&text, GB_GP(const char, 0x140c1b283));  // "Cancel"
        StrGuard name;
        StrFromLiteral(&name, GB_GP(const char, 0x140c1b153));  // "CancelTrade"
        At<void*>(self, 0xc0) = sub_1402df520(self, &name.s, &text.s, &bpos, bscale);
        name.Dispose();
        text.Dispose();
    }
    {
        void* btn = At<void*>(self, 0xc0);
        StrGuard s70;
        StrFromLiteral(&s70, GB_GP(const char, 0x140c1b28a));  // "RectRender"
        char* comp = static_cast<char*>(sub_1405e98f0(btn, &s70.s));
        StrGuard s90;
        StrFromLiteral(&s90, GB_GP(const char, 0x140c1b295));  // "borderColor"
        VariantSetU32(sub_1405cfad0(comp + 0x40, &s90.s), 0xc8ffu);
        s90.Dispose();
        s70.Dispose();
    }
    {
        char* btn = At<char*>(self, 0xc0);
        StrGuard s;
        StrFromLiteral(&s, GB_GP(const char, 0x140c1b2a1));  // "color"
        VariantSetU32(sub_1405cfad0(btn + 0x78, &s.s), 0xc8ffu);
        s.Dispose();
    }
    {
        float xa = At<float>(inv, 0x2e8) / 3.0f;
        bpos.y = by;
        bpos.x = static_cast<float>(*screen_w) - xa;
        StrGuard text;
        StrFromLiteral(&text, GB_GP(const char, 0x140c1b0b8));  // "Accept"
        StrGuard name;
        StrFromLiteral(&name, GB_GP(const char, 0x140c1b183));  // "AcceptTrade"
        At<void*>(self, 0xc8) = sub_1402df520(self, &name.s, &text.s, &bpos, bscale);
        name.Dispose();
        text.Dispose();
    }
    {
        alignas(16) float rect[4];
        sub_1405f1f50(rect, At<void*>(self, 0xa0), 0);
        const std::int32_t w = *screen_w;
        const float h = rect[3] - rect[1];
        At<float>(self, 0x148) = h;
        if (w > 0x1e0) {
            float v = 0.5f * At<float>(inv, 0x2e4);
            v = v + h;
            At<float>(self, 0x148) = v;
            bool sub10;
            if (w == 0x400)
                sub10 = *GB_G(std::int32_t*, 0x140d099b0) == 0x300;
            else
                sub10 = w == 0x300 && *GB_G(std::int32_t*, 0x140d099b0) == 0x400;
            if (sub10) At<float>(self, 0x148) = v - 10.0f;
        } else if (*GB_G(std::int32_t*, 0x140d099b0) > 0x1e0) {
            float v = 0.5f * At<float>(inv, 0x2e4);
            At<float>(self, 0x148) = v + h;
        }
    }
    if (At<void*>(self, 0xa0) != nullptr) {
        void* owner = At<void*>(self, 0x10);
        if (owner != nullptr) {
            float v = sub_1402cdf50(owner);
            v = v - At<float>(self, 0x148);
            Vec2f p;
            p.x = 0.0f;
            p.y = v;
            sub_1405fab70(At<void*>(self, 0xa0), &p);
        }
    }
    {
        StrGuard id;
        sub_140001520(&id.s, net_id);
        id.live = true;
        CxxString* r = sub_140acf670(&id.s, 0, 0, GB_GP(const char, 0x140c1b2a7), 0x1b);
        StrGuard s70;
        StrMoveConstruct(&s70.s, r);
        s70.live = true;
        if (s70.s.length == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140c1b11a));
        CxxString* r2 = sub_140ad2390(&s70.s, GB_GP(const char, 0x140c1b1ab), 1);  // "\n"
        StrGuard s50;
        StrMoveConstruct(&s50.s, r2);
        s50.live = true;
        StdFunction* send = &At<StdFunction>(self, 0x18);
        if (send->manager == nullptr) sub_140b99cb0();
        using Inv = void (*)(void*, CxxString*);
        reinterpret_cast<Inv>(send->invoker)(send, &s50.s);
        s50.Dispose();
        s70.Dispose();
        id.Dispose();
    }
}

}  // namespace gt::inventory

GB_HOOK(0x1402da530, gt::inventory::ParseTradeScript)
GB_HOOK(0x1402daba0, gt::inventory::CallOnRenderPos2d)
GB_HOOK(0x1402daf50, gt::inventory::EntityCenterOrFar)
GB_HOOK(0x1402db000, gt::inventory::SelectedCenterOrFar)
GB_HOOK(0x1402db0b0, gt::inventory::CollectRemoteSlots)
GB_HOOK(0x1402db140, gt::inventory::SetAcceptButtonState)
GB_HOOK(0x1402db5f0, gt::inventory::OnTradeData)
GB_HOOK(0x1402db850, gt::inventory::PlayTradeSound)
GB_HOOK(0x1402dbb00, gt::inventory::AppCall810)
GB_HOOK(0x1402dbb80, gt::inventory::SetFadeTimeFromApp)
GB_HOOK(0x1402dbc20, gt::inventory::CloseTradeMenu)
GB_HOOK(0x1402dc080, gt::inventory::ResetTradeMenu)
GB_HOOK(0x1402dc1a0, gt::inventory::TradeMenuDestroy)
GB_HOOK(0x1402dee50, gt::inventory::BuildTradeSide)
GB_HOOK(0x1402e0c90, gt::inventory::TradeSelectComponent_OnAdd)
GB_HOOK(0x1402de470, gt::inventory::TradeMenuOnUpdate)
GB_HOOK(0x1402df520, gt::inventory::CreateTradeButton)
GB_HOOK(0x1402dff50, gt::inventory::TradeMenuOpen)
GB_HOOK(0x1402e14e0, gt::inventory::Manager_1402e14e0)
GB_HOOK(0x1402e1510, gt::inventory::Manager_1402e1510)
GB_HOOK(0x1402e1540, gt::inventory::Manager_1402e1540)
GB_HOOK(0x1402e1570, gt::inventory::Manager_1402e1570)
GB_HOOK(0x1402e15a0, gt::inventory::Manager_1402e15a0)
GB_HOOK(0x1402e15d0, gt::inventory::Manager_1402e15d0)
GB_HOOK(0x1402e1600, gt::inventory::Manager_1402e1600)
GB_HOOK(0x1402e1630, gt::inventory::Manager_1402e1630)
GB_HOOK(0x1402e1660, gt::inventory::Manager_1402e1660)
GB_HOOK(0x1402e1690, gt::inventory::Lambda_1402e1690)
GB_HOOK(0x1402e16a0, gt::inventory::Lambda_1402e16a0)
GB_HOOK(0x1402e16b0, gt::inventory::Lambda_1402e16b0)
GB_HOOK(0x1402e16d0, gt::inventory::Manager_1402e16d0)
GB_HOOK(0x1402e1700, gt::inventory::Return4_1402e1700)
GB_HOOK(0x1402e1710, gt::inventory::Manager_1402e1710)
GB_HOOK(0x1402e1740, gt::inventory::Manager_1402e1740)
GB_HOOK(0x1402e1790, gt::inventory::Manager_1402e1790)
GB_HOOK(0x1402e17e0, gt::inventory::Return4_1402e17e0)
