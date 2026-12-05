// Batch gt-0215 (index 214, 0x1402f0310 .. 0x1402f9f30): NativeWorldUI
// (gems counter, networking-problem warning, input forwarding) and the
// std::function managers / invokers of its lambdas.
//
// Names come from the RTTI typeinfo symbols the managers return:
//   NativeWorldUI::SetNetworkingProblem(bool)  (0x1402f6f80 builds its lambdas)
//   NativeWorldUI::SetGems(int, bool)          (0x1402f88d0)
//   NativeWorldUI::Update(float)               (lambdas #1..#5)
//
// Converted here (checked against the assembly in text/chunks/1402f0310.asm):
//   std::function managers 0x1402f68c0, 0x1402f6920, 0x1402f6950, 0x1402f6980,
//   0x1402f69b0, 0x1402f69f0, 0x1402f6a30, 0x1402f6a70, 0x1402f6ab0;
//   invokers 0x1402f68f0, 0x1402f6900, 0x1402f6910, 0x1402f6b30, 0x1402f8a10,
//   0x1402f8a40; members 0x1402f6af0, 0x1402f6c80, 0x1402f6eb0, 0x1402f7730,
//   0x1402f7790, 0x1402f7930, 0x1402f7950, 0x1402f79b0, 0x1402f82d0,
//   0x1402f88d0, 0x1402f8a60, 0x1402f8b00, 0x1402f8c40, 0x1402f9f30.
//
// Second pass: 0x1402f63c0 (ShowOverlayText), 0x1402f6f80
// (SetNetworkingProblem), 0x1402f7af0 (DrawGems), 0x1402f8e80
// (VerifyGemVisual, inlined std::ifstream), 0x1402f9540 (CreateConsoleInput,
// boost::signals2 slots).
//
// Deferred (see work/manifest/batch_214.json): 0x1402f0310, 0x1402f2480,
// 0x1402f39b0 (fixture-file verification harness functions, 5-11 KB each).
//
// NativeWorldUI layout (offsets observed in this batch, GB_FIELD access):
//   +0x0a0  void*        (argument of 0x140089660)
//   +0x0b8  void*        (argument of 0x140164b00)
//   +0x118  Entity*      root GUI entity ("NetworkWarning" child)
//   +0x120  Entity*      input entity / gems icon
//   +0x130  Entity*      console entity (compared with global 0x140ded888)
//   +0x138  Entity*
//   +0x140  Entity*      gems text entity (non-null => gems text active)
//   +0x150  Font-ish*    (+0x18 int, +0x24/+0x28 int, +0x50 ptr)
//   +0x158  uint32       font id, +0x15c float scale
//   +0x160  float, +0x164/+0x168 vec2 text size
//   +0x170  std::string  gems text
//   +0x1a8  std::ostream* debug trace stream
//   +0x1e8  float, +0x1f4 float
//   +0x1f8  bool, +0x1fb bool, +0x1fc bool
//   +0x200  int32 gems, +0x208 float gems
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* capacity, std::uint64_t old_capacity);  // basic_string::_M_create
void sub_140622750(void* variant);                                // Variant::~Variant
void sub_140088ca0(void* sig_impl, void* variant);                // Variant onChanged signal emit
void* sub_140008d50();                                            // GetApp()
std::uint64_t sub_140164b00(void* p, std::uint32_t flag);
void* sub_1405e9310(void* entity, const void* name);              // Entity::GetEntityByName
void* sub_1405e98f0(void* entity, const void* name);              // Entity::GetComponentByName
void* sub_1405cfad0(void* var_db, const void* name);              // VariantDB::GetVar
void* sub_1405cff00(void* var_db, const void* name);              // VariantDB::GetFunction
void sub_14008d190(void* sig, void* vlist);                       // FunctionObject signal call
void sub_1405ec030(void* entity, const void* func_name, void* var, const void* var_name);
void sub_140089660(void* p);
void* sub_14030d300();                                            // GetAudioManager()
void sub_1405c0240();                                             // AudioManager::Play (no-op base)
void sub_1405faaa0(void* out, void* entity);                      // GetPos2DEntity (result by pointer)
void sub_1405fa930(void* out, void* entity);                      // GetSize2DEntity (result by pointer)
void sub_1405faf30(void* out, void* entity, void* arg);
void sub_14078c5f0(void* out);
std::uint64_t sub_140302bf0(void* self, void* rects, std::uint64_t flag);
void* sub_14062d8d0(std::uint32_t font_id, void* font_manager);
void* sub_1405c8140(void* out, void* font, void* text, float scale);  // measure text
void sub_1402f79b0(void* self, const char* prefix, void* values);
void* sub_1402f82d0(void* self, float value);
std::uint64_t sub_1402f8a10(void* any_data);
int sub_1409d5840(char* buf, std::uint64_t n, const char* fmt, ...);  // snprintf
void* sub_140aeb180(void* os, const void* s, std::int64_t n);     // std::__ostream_insert
void* sub_140a8b4b0(void* os, char c);                            // std::ostream::put
void* sub_140a8cca0(void* os, std::uint32_t v);                   // std::ostream::operator<<(unsigned)
}

// --- additions for 0x1402f63c0 / 0x1402f6f80 / 0x1402f7af0 ---
extern "C" {
void* sub_140af2030(std::uint64_t size);                          // operator new
void sub_140075c40(void* str, const char* s, void* alloc);        // std::string(const char*)
void sub_140acf650(void* str);                                    // std::string::~string
void sub_1405ea620(void* entity, void* name);                     // Entity::Entity(std::string)
void sub_1405f0550(void* entity);                                 // Entity::~Entity
void sub_1405f2ba0(std::uint32_t* font_id, float* scale, float size);
void sub_1400883a0(void* str, const char* data, std::uint64_t n); // std::string::_M_construct
void* sub_1405f63c0(void* parent, const char* name, std::uint64_t name_len, float x, float y, void* text);
void sub_1405f2600(void* entity, std::uint32_t font_id, float scale);
void sub_1405f29c0(void* entity, std::int32_t v);
std::uint32_t sub_1405bf190();                                    // GetTick
void sub_1405ee5e0(void* entity, std::uint32_t a, std::uint32_t b, float c, std::uint32_t tick);
void sub_1405f3ae0(void* entity, char a, std::uint32_t b, std::uint32_t c, std::uint32_t tick);
void sub_1405f3f70(void* entity, std::uint32_t a, std::uint32_t tick);
void* sub_1405f6de0(void* parent, const float* rect, std::int32_t v);
void sub_140ad2440(void* dst, const void* src);                   // std::string::_M_assign
void sub_140ae6750(void* node);                                   // _List_node_base::_M_unhook
void sub_140ae6730(void* node, void* pos);                        // _List_node_base::_M_hook
void sub_1405c0d60(const char* fmt, ...);                         // LogMsg
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
std::uint64_t sub_1402f68f0(void* any_data);                      // SetNetworkingProblem lambda #1 invoker
std::uint32_t sub_1405c4590(std::uint32_t a, std::uint32_t b, float alpha);
void sub_1405d4650(void* font, float x, float y, const float* scale, std::int32_t a, std::uint32_t color,
                   std::int32_t b, const float* pos, void* c);
void sub_1405fab70(void* entity, const float* pos);               // SetPos2DEntity
void sub_1405faa00(void* entity, const float* size);              // SetSize2DEntity
void sub_1405f2e60(void* entity, std::int32_t v);
void sub_1405cbd50(void* font, float x, float y, void* text, float scale, std::uint32_t color, void* a, void* b);
void sub_1405cae20(void* font, float x, float y, void* text, float scale, std::uint32_t color, void* a, void* b);
}


// --- additions for 0x1402f9540 ---
extern "C" {
void* sub_14062d9c0(void* font_manager);                          // default font
void* sub_1405f7010(void* parent, const float* pos, const float* size, std::uint32_t color);  // CreateOverlayRectEntity
void sub_140627e00(void* variant, const void* str);               // Variant::Set(std::string)
float sub_1405c4810(float v);                                     // iPhoneMapX-style scale
void* sub_1405f69d0(void* parent, const char* name, std::uint64_t name_len, float a, float b, void* text, float w,
                    std::int32_t flags);                          // CreateInputTextEntity
void sub_1405f4700(void* entity, const void* rect);
void* sub_140116440(void* entity);                                // input text component
void sub_1400ab140(void* fn, void* dst_fn);                       // boost::function assign (CloseKeyboard slot)
void sub_140088600(void* slot, void* tracked);                    // slot::track
void sub_140088570(void* tracked);                                // tracked variant destructor
void sub_140078310(void* tracked_vector);                         // tracked vector destructor
void sub_140001ae0(void* counted_base);                           // sp_counted_base::weak_release
void sub_140097450(void* conn, void* signal, std::int32_t* pos, void* slot);   // signal::connect
void sub_1400040b0(void* slot);                                   // slot destructor
void sub_14010e220(void* fn, void* dst_fn);                       // boost::function assign (text slot)
void sub_140001b10(void* slot, void* self);                       // slot::track(weak_from_this)
void sub_14010eac0(void* conn, void* signal, void* slot);         // signal::connect
void sub_1400f9330(void* slot);                                   // slot destructor
void* sub_140623680(void* variant);                               // Variant::GetSigOnChanged
void sub_1401704c0(void* p, float h);
}

// --- additions for 0x1402f8e80 ---
extern "C" {
void* sub_1405d58c0(void* resource_manager, void* path, std::uint32_t flag);  // load surface
void sub_140ae79c0(void* ios_base);                               // ios_base::ios_base
void sub_140ae7a60(void* ios_base);                               // ios_base::~ios_base
void sub_140ae89c0(void* ios, void* sb);                          // basic_ios::init
void sub_140ab24b0(void* filebuf);                                // basic_filebuf::basic_filebuf
void sub_140ab2890(void* filebuf);                                // basic_filebuf::~basic_filebuf
void* sub_140ab0a60(void* filebuf, const char* path, std::uint32_t mode);  // basic_filebuf::open
void sub_140ab0eb0(void* filebuf);                                // basic_filebuf::close
void sub_140ae8be0(void* ios, std::uint32_t state);               // basic_ios::clear
void sub_140aa7310(void* basic_file);                             // __basic_file<char>::~__basic_file
void sub_140ace280(void* locale);                                 // locale::~locale
void sub_140abe600(void* ifs);                                    // basic_ifstream::~basic_ifstream
void* sub_140a88260(void* is, std::uint32_t* v);                  // istream::operator>>(unsigned&)
void* sub_140aeffc0(void* is, void* str);                         // operator>>(istream&, string&)
void sub_140ad25d0(void* str, std::uint64_t pos, std::uint64_t len1, const char* s, std::uint64_t len2);  // _M_mutate
void sub_140305160(const char* msg);
}

namespace gt::ui {

namespace {

using gt::enet::RawStdFunction;
using gt::enet::RawString;
using gt::enet::StdFunctionManager;

// Local std::string built like the inlined libstdc++ constructor: _M_create
// only when the length exceeds the SSO capacity; freed on scope exit.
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

// std::string::operator=(std::string&&) as inlined in the original; leaves
// `src` empty (its buffer may now be dst's old heap buffer).
inline void StringMoveAssign(RawString* dst, RawString* src) {
    std::uint64_t n = src->n;
    char* d = dst->p;
    if (src->p != src->buf) {
        if (d == dst->buf) {
            dst->p = src->p;
            dst->n = n;
            dst->cap = src->cap;
            src->p = src->buf;
        } else {
            std::uint64_t old_cap = dst->cap;
            dst->p = src->p;
            dst->n = n;
            dst->cap = src->cap;
            if (d != nullptr) {
                src->p = d;
                src->cap = old_cap;
            } else {
                src->p = src->buf;
            }
        }
    } else {
        if (n != 0) {
            if (n == 1)
                *d = src->buf[0];
            else
                std::memcpy(d, src->buf, n);
            n = src->n;
            d = dst->p;
        }
        d[n] = 0;
        dst->n = n;
    }
    src->p[0] = 0;
}

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// Proton Variant (0x48 bytes in this build): type +0x00, value +0x10,
// std::string +0x20, onChanged signal pointer +0x40.
constexpr std::uintptr_t kVariantSize = 0x48;

// Variant::GetFloat / GetUINT32 lazy initialisation: an unused variant is
// set to `type` with a zero value and the change signal is emitted.  Returns
// false when the variant had no signal (caller may short-cut).
inline void VariantInitIfUnused(char* v, std::int32_t type) {
    if (F<std::int32_t>(v, 0) == 0) {
        char* sig = F<char*>(v, 0x40);
        F<std::int32_t>(v, 0) = type;
        F<std::uint32_t>(v, 0x10) = 0;
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
    }
}

struct FnGuard {
    RawStdFunction* f;
    ~FnGuard() {
        if (f->manager != nullptr) f->manager(f, f, 3);
    }
};

// Eight default-constructed Variants (only type, string and signal fields
// are initialised, exactly like the inlined constructor), destroyed in
// reverse order.
struct VariantList8 {
    alignas(16) char raw[8 * kVariantSize];
    void Init() {
        for (int i = 0; i < 8; ++i) {
            char* v = raw + i * kVariantSize;
            F<std::int32_t>(v, 0) = 0;
            F<char*>(v, 0x20) = v + 0x30;
            F<std::uint64_t>(v, 0x28) = 0;
            F<char>(v, 0x30) = 0;
            F<std::uint64_t>(v, 0x40) = 0;
        }
    }
    ~VariantList8() {
        char* v = raw + 8 * kVariantSize;
        do {
            v -= kVariantSize;
            sub_140622750(v);
        } while (v != raw);
    }
};

inline void ReverseInPlace(char* s) {
    char* e = s + std::strlen(s) - 1;
    if (s < e) {
        char* p = s;
        do {
            char a = *p;
            char b = *e;
            ++p;
            --e;
            p[-1] = b;
            e[1] = a;
        } while (p < e);
    }
}

}  // namespace

// ---------------------------------------------------------------------------
// std::function managers (locally stored, trivially copyable lambdas).
// op 0 = __get_type_info, 1 = __get_functor_ptr, 2 = __clone_functor.

// SetNetworkingProblem(bool)::{lambda(unsigned long long, std::string const&)#1}
bool Mgr_SetNetworkingProblem_L1str(void** dest, void* src, int op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c1f1c0);
        return false;
    }
    if (op == 1) *dest = src;
    return false;
}
// Update(float)::{lambda()#2}
bool Mgr_Update_L2(void** dest, void* src, int op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c1f210);
        return false;
    }
    if (op == 1) *dest = src;
    return false;
}
// Update(float)::{lambda()#4}
bool Mgr_Update_L4(void** dest, void* src, int op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c1f1f0);
        return false;
    }
    if (op == 1) *dest = src;
    return false;
}
// Update(float)::{lambda()#5}
bool Mgr_Update_L5(void** dest, void* src, int op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c1f1e0);
        return false;
    }
    if (op == 1) *dest = src;
    return false;
}

namespace {
inline bool Mgr8(void** dest, void** src, int op, std::uint64_t ti_va_off) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140c1f1c0) + ti_va_off;
        return false;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return false;
}
}  // namespace

// SetGems(int, bool)::{lambda()#1}
bool Mgr_SetGems_L1(void** dest, void** src, int op) { return Mgr8(dest, src, op, 0x80); }
// SetGems(int, bool)::{lambda()#2}
bool Mgr_SetGems_L2(void** dest, void** src, int op) { return Mgr8(dest, src, op, 0x70); }
// Update(float)::{lambda()#1}
bool Mgr_Update_L1(void** dest, void** src, int op) { return Mgr8(dest, src, op, 0x60); }
// SetNetworkingProblem(bool)::{lambda()#1}
bool Mgr_SetNetworkingProblem_L1(void** dest, void** src, int op) { return Mgr8(dest, src, op, 0x10); }

// Update(float)::{lambda()#3} (16-byte capture)
bool Mgr_Update_L3(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c1f200);
        return false;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        dest[0] = src[0];
        dest[1] = src[1];
    }
    return false;
}

// ---------------------------------------------------------------------------
// Invokers.

// SetNetworkingProblem lambda()#1: [this] { return m_pRootEntity; }  (+0x118)
std::uint64_t Inv_SetNetworkingProblem_L1(void** any_data) {
    return F<std::uint64_t>(any_data[0], 0x118);
}
// SetGems lambda()#1: [this] { return m_gems; }  (+0x200)
std::uint32_t Inv_SetGems_L1(void** any_data) { return F<std::uint32_t>(any_data[0], 0x200); }
// identical body, separate lambda (+0x200)
std::uint32_t Inv_Gems_0x1402f6910(void** any_data) { return F<std::uint32_t>(any_data[0], 0x200); }

// SetNetworkingProblem lambda(unsigned long long entity, std::string const& name)#1:
// returns the entity itself when its name matches, else its child of that name.
std::uint64_t Inv_SetNetworkingProblem_L1str(void* /*any_data*/, std::uint64_t* entity_p,
                                             const RawString* name) {
    char* e = reinterpret_cast<char*>(*entity_p);
    if (e == nullptr) return 0;
    LocalStr copy(F<const char*>(e, 0x28), F<std::uint64_t>(e, 0x30));  // Entity::GetName()
    std::uint64_t n = copy.s.n;
    if (name->n != n || (n != 0 && std::memcmp(copy.s.p, name->p, n) != 0)) {
        e = static_cast<char*>(sub_1405e9310(e, name));
    }
    return reinterpret_cast<std::uint64_t>(e);
}

// SetGems lambda()#2: [this] { if (m_pGemsText) UpdateGemsText(m_gemsF); }
std::uint64_t Inv_SetGems_L2(void** any_data) {
    char* self = static_cast<char*>(any_data[0]);
    if (F<void*>(self, 0x140) != nullptr)
        return reinterpret_cast<std::uint64_t>(sub_1402f82d0(self, F<float>(self, 0x208)));
    return 0;
}

// Update lambda()#3: [this, &v] { UpdateGemsText(v.y); }
void* Inv_Update_L3(void** any_data) {
    char* p = static_cast<char*>(any_data[1]);
    return sub_1402f82d0(any_data[0], F<float>(p, 4));
}

// ---------------------------------------------------------------------------
// Members.

// Chat/console input filter: true unless the first character is one of
// '\r', '/', ':', ';', '>' (empty text -> false).
std::uint64_t NativeWorldUI_sub_1402f6af0(char* self, char* text_owner) {
    std::uint32_t flag = 0;
    if (F<std::uint64_t>(text_owner, 0x28) != 0) {
        flag = 1;
        std::uint8_t c = *F<std::uint8_t*>(text_owner, 0x20);
        std::uint32_t not_special =
            ((0x4C00800000002000ull >> (c & 63)) & 1) == 0 ? 1u : 0u;
        if (c <= 0x3e) flag = not_special;
    }
    return sub_140164b00(F<void*>(self, 0xb8), flag);
}

// Forward an input variant ("pos2d") to the GUI entities via "OnInput".
void NativeWorldUI_OnInput(char* self, char* var) {
    if (F<void*>(self, 0x118) == nullptr) return;
    std::int32_t state;
    bool zero_state = false;
    if (F<std::int32_t>(var, 0) == 0) {
        char* sig = F<char*>(var, 0x40);
        F<std::int32_t>(var, 0) = 1;
        F<std::uint32_t>(var, 0x10) = 0;
        if (sig == nullptr) {
            zero_state = true;
        } else {
            sub_140088ca0(F<void*>(sig, 8), var);
        }
    }
    if (!zero_state) {
        state = static_cast<std::int32_t>(F<float>(var, 0x10));
        if (state == 0) {
            zero_state = true;
        } else if (state == 2 && F<std::uint8_t>(self, 0x1fc) == 0) {
            return;
        }
    }
    if (zero_state) {
        F<std::uint8_t>(self, 0x1fc) = 1;
        state = 0;
    }
    if (void* e = F<void*>(self, 0x120); e != nullptr) {
        LocalStr var_name("pos2d");
        LocalStr func_name("OnInput");
        sub_1405ec030(e, &func_name, var, &var_name);
    }
    {
        void* e = F<void*>(self, 0x118);
        LocalStr var_name("pos2d");
        LocalStr func_name("OnInput");
        sub_1405ec030(e, &func_name, var, &var_name);
    }
    if (state == 1) F<std::uint8_t>(self, 0x1fc) = 0;
    void* console = F<void*>(self, 0x130);
    if (console != nullptr && console == GB_G(void*, 0x140ded888))
        sub_140089660(F<void*>(self, 0xa0));
}

// GetAudioManager()->Play("audio/gem_pickup.wav")
void NativeWorldUI_PlayGemPickup() {
    void* audio = sub_14030d300();
    using PlayFn = void (*)(void*, void*, bool, bool, bool, bool);
    PlayFn play = GB_VCALL(void(void*, void*, bool, bool, bool, bool), audio, 0x20);
    LocalStr name("audio/gem_pickup.wav");
    if (reinterpret_cast<void*>(play) != reinterpret_cast<void*>(&sub_1405c0240))
        play(audio, &name, false, false, true, false);
}

// Is the "NetworkWarning" overlay present?
bool NativeWorldUI_HasNetworkWarning(char* self) {
    void* root = F<void*>(self, 0x118);
    if (root == nullptr) return false;
    LocalStr name("NetworkWarning");
    return sub_1405e9310(root, &name) != nullptr;
}

// {found, visible, has "Blink" component} of the "NetworkWarning" overlay.
struct NetworkWarningState {
    std::uint32_t found;    // +0x0
    std::uint32_t visible;  // +0x4
    std::uint32_t blink;    // +0x8
};
static_assert(offsetof(NetworkWarningState, blink) == 8);

NetworkWarningState* NativeWorldUI_GetNetworkWarningState(NetworkWarningState* out, char* self) {
    void* root = F<void*>(self, 0x118);
    char* warn = nullptr;
    if (root != nullptr) {
        LocalStr name("NetworkWarning");
        warn = static_cast<char*>(sub_1405e9310(root, &name));
        if (warn != nullptr) {
            LocalStr var_name("visible");
            out->found = 1;
            char* v = static_cast<char*>(sub_1405cfad0(warn + 0x78, &var_name));
            VariantInitIfUnused(v, 5);  // GetUINT32()
            out->visible = F<std::uint32_t>(v, 0x10);
            {
                LocalStr comp_name("Blink");
                out->blink = sub_1405e98f0(warn, &comp_name) != nullptr;
            }
            return out;
        }
    }
    F<std::uint64_t>(out, 0) = 0;
    out->blink = 0;
    return out;
}

// Is the console entity the active global one?
bool NativeWorldUI_IsConsoleActive(char* self) {
    void* e = F<void*>(self, 0x130);
    if (e == nullptr) return false;
    return GB_G(void*, 0x140ded888) == e;
}

// pos.y + size.y of the entity at +0x120.
float NativeWorldUI_GetInputBottom(char* self) {
    if (F<void*>(self, 0x120) == nullptr) return 0.0f;
    float pos[2];
    float size[2];
    sub_1405faaa0(pos, F<void*>(self, 0x120));
    float y = pos[1];
    sub_1405fa930(size, F<void*>(self, 0x120));
    return y + size[1];
}

// Debug trace: "<prefix> v0 v1 ...;" with every value in hex.
struct U32Span {
    const std::uint32_t* data;
    std::uint64_t count;
};

void NativeWorldUI_Trace(char* self, const char* prefix, U32Span* values) {
    char* os = F<char*>(self, 0x1a8);
    const std::uint32_t* it = values->data;
    if (os == nullptr) return;
    const std::uint32_t* end = it + values->count;
    sub_140aeb180(os, prefix, static_cast<std::int64_t>(std::strlen(prefix)));
    while (it != end) {
        char* s = F<char*>(self, 0x1a8);
        std::uint32_t v = *it;
        char sp = ' ';
        char* t;
        if (F<std::int64_t>(s + F<std::int64_t>(F<char*>(s, 0), -0x18), 0x10) == 0) {
            ++it;
            sub_140a8b4b0(s, ' ');
            t = s;
        } else {
            ++it;
            t = static_cast<char*>(sub_140aeb180(s, &sp, 1));
        }
        char* ios = t + F<std::int64_t>(F<char*>(t, 0), -0x18);
        F<std::uint32_t>(ios, 0x18) = (F<std::uint32_t>(ios, 0x18) & 0xFFFFFFB5u) | 8u;  // std::hex
        sub_140a8cca0(t, v);
    }
    char* s = F<char*>(self, 0x1a8);
    char semi = ';';
    if (F<std::int64_t>(s + F<std::int64_t>(F<char*>(s, 0), -0x18), 0x10) != 0)
        sub_140aeb180(s, &semi, 1);
    else
        sub_140a8b4b0(s, ';');
}

// Rebuild the gems text: truncated value, thousands separators, sign; then
// re-measure it.
void* NativeWorldUI_UpdateGemsText(char* self, float value) {
    alignas(16) char buf[256];
    alignas(16) char out[256];
    if (F<void*>(self, 0x1a8) != nullptr) {
        std::memcpy(buf, &value, 4);
        U32Span span{reinterpret_cast<const std::uint32_t*>(buf), 1};
        sub_1402f79b0(self, GB_GP(const char, 0x140c1e6de), &span);
    }
    float t;
    double printed;
    if (value != value) {
        t = 0.0f;
        printed = 0.0;
    } else if (value >= 2147483648.0f) {
        t = 2147483648.0f;
        printed = GB_G(double, 0x140c1f3a8);
    } else if (-2147483648.0f >= value) {
        t = -2147483648.0f;
        printed = GB_G(double, 0x140c1f3a8);
    } else {
        t = static_cast<float>(static_cast<std::int32_t>(value));
        printed = __builtin_fabs(static_cast<double>(t));
    }
    sub_1409d5840(buf, 0x100, GB_GP(const char, 0x140c1e6e0), printed);  // "%.9f"
    ReverseInPlace(buf);

    out[0] = buf[10];
    char* slot;
    std::int32_t next;
    if (buf[10] == 0) {
        next = 1;
        slot = out;
    } else {
        const char* rd = buf;
        std::int32_t w = 1;  // r10
        std::int32_t last = 0;  // r8
        std::uint32_t n = 0;
        for (;;) {
            ++n;
            if (static_cast<std::uint32_t>(n * 0xaaaaaaabu) > 0x55555555u) {
                last = w;
            } else {
                slot = out + w;
                if (rd[0xb] == 0) {
                    *slot = 0;
                    next = w + 1;
                    break;
                }
                *slot = ',';
                last = last + 2;
            }
            char c = rd[0xb];
            slot = out + last;
            w = last + 1;
            ++rd;
            *slot = c;
            if (c == 0) {
                next = w;
                break;
            }
        }
    }
    if (0.0f > t) {
        *slot = '-';
        out[next] = 0;
    }
    ReverseInPlace(out);
    {
        LocalStr text(out, std::strlen(out));
        StringMoveAssign(reinterpret_cast<RawString*>(self + 0x170), &text.s);
    }
    char* app = static_cast<char*>(sub_140008d50());
    void* font = sub_14062d8d0(F<std::uint32_t>(self, 0x158), app + 0x2c0);
    float size[2];
    sub_1405c8140(size, font, self + 0x170, F<float>(self, 0x15c));
    char* f = F<char*>(self, 0x150);
    F<float>(self, 0x164) = size[0];
    F<float>(self, 0x168) = size[1];
    float r;
    if (f != nullptr && (F<std::int32_t>(f, 0x18) != 2000000000 || F<void*>(f, 0x50) != nullptr))
        r = size[1] / static_cast<float>(F<std::int32_t>(f, 0x28));
    else
        r = 0.0f;
    F<float>(self, 0x160) = r;
    return f;
}

// NativeWorldUI::SetGems(int gems, bool updateText)
void NativeWorldUI_SetGems(char* self, std::int32_t gems, bool update) {
    F<std::int32_t>(self, 0x200) = gems;
    if (!update) {
        F<std::uint8_t>(self, 0x1f8) = 1;
        return;
    }
    if (F<void*>(self, 0x140) != nullptr) {
        sub_1402f82d0(self, F<float>(self, 0x208));
        gems = F<std::int32_t>(self, 0x200);
    }
    RawStdFunction l2;
    l2.storage[0] = reinterpret_cast<std::uint64_t>(self);
    l2.storage[1] = 0;
    l2.manager = GB_G(StdFunctionManager, 0x140c1f3d0);  // lambda()#2 manager
    l2.invoker = reinterpret_cast<void*>(&sub_1402f8a10);
    RawStdFunction l1;
    l1.storage[0] = reinterpret_cast<std::uint64_t>(self);
    l1.storage[1] = 0;
    l1.manager = GB_G(StdFunctionManager, 0x140c1f3d8);  // lambda()#1 manager
    l1.invoker = GB_GP(void, 0x1402f6900);
    FnGuard g2{&l2};
    FnGuard g1{&l1};
    F<float>(self, 0x208) = static_cast<float>(gems);
    sub_1402f8a10(&l2);
}

// Gems icon position: pos(+0x138) * 0.5 + offset.
float* NativeWorldUI_GetGemsAnchor(float* out, char* self) {
    if (F<void*>(self, 0x138) == nullptr) {
        out[0] = -1.0f;
        out[1] = -1.0f;
        return out;
    }
    float a[2];
    sub_1405fa930(a, F<void*>(self, 0x138));
    float ax = a[0] * 0.5f;
    float ay = a[1] * 0.5f;
    float b[2];
    std::uint64_t zero = 0;
    sub_1405faf30(b, F<void*>(self, 0x138), &zero);
    out[0] = ax + b[0];
    out[1] = ay + b[1];
    return out;
}

// Text layout parameters of the gems counter (32-byte result).
struct GemsLayout {
    float screen_w;    // +0x00
    float screen_h;    // +0x04
    float value_1e8;   // +0x08
    float x;           // +0x0c
    float height;      // +0x10
    float ten;         // +0x14
    float value_1f4;   // +0x18
    float value_28;    // +0x1c
};
static_assert(sizeof(GemsLayout) == 0x20);

GemsLayout* NativeWorldUI_GetGemsLayout(GemsLayout* out, char* self) {
    char* f = F<char*>(self, 0x150);
    float x;
    float h;
    if (f != nullptr && (F<std::int32_t>(f, 0x18) != 2000000000 || F<void*>(f, 0x50) != nullptr)) {
        float s = F<float>(self, 0x160);
        h = static_cast<float>(F<std::int32_t>(f, 0x28)) * s;
        x = static_cast<float>(F<std::int32_t>(f, 0x24)) * s + 6.0f;
    } else {
        x = 6.0f;
        h = 0.0f;
    }
    float v1e8 = F<float>(self, 0x1e8);
    float sh = static_cast<float>(GB_G(std::int32_t, 0x140dec2bc));
    float sw = static_cast<float>(GB_G(std::int32_t, 0x140dec2b8));
    alignas(16) char tmp[40];
    sub_14078c5f0(tmp);
    float hh = 2.0f + F<float>(self, 0x168);
    x = x + F<float>(self, 0x164);
    out->ten = 10.0f;
    out->screen_w = sw;
    out->screen_h = sh;
    out->value_1e8 = v1e8;
    out->x = x;
    out->height = hh > h ? hh : h;  // maxss
    out->value_1f4 = F<float>(self, 0x1f4);
    out->value_28 = F<float>(tmp, 0x28);
    return out;
}

// Lay out the HUD rectangles relative to the screen size.
void NativeWorldUI_LayoutHud(char* self) {
    if (F<void*>(self, 0x118) == nullptr || F<void*>(self, 0x140) == nullptr) return;
    const float A = static_cast<float>(GB_G(std::int32_t, 0x140dec2bc));
    const float B = static_cast<float>(GB_G(std::int32_t, 0x140dec2b8));
    const float s = F<float>(self, 0x1e8);
    const float m = (B * 10.0f) * 0.0009765625f;
    const float p = (10.0f * A) / 768.0f;
    const float q = (A * 20.0f) / 768.0f;
    const float u = (B - s) - m;
    const float v = (B - s) - (m + m);
    const float v47 = (v / 47.0f) * 47.0f;
    const float w = ((0.9787234f * v) / 46.0f) * 46.0f;
    const float x53 = ((0.7794118f * u) / 53.0f) * 53.0f;
    const float wqp = (w + q) + p;
    const float x53q = x53 + q;
    const float tot = x53q + wqp;
    const float y = ((0.9787234f * u) / 46.0f) * 46.0f;
    const float half = 0.5f * m + s;
    const float last_y = (q + y) + tot;
    const float u68 = (u / 68.0f) * 68.0f;
    const float u47 = (u / 47.0f) * 47.0f;
    float r[14];
    r[0] = s + m;
    r[1] = p;
    r[2] = v47;
    r[3] = w;
    r[4] = half;
    r[5] = wqp;
    r[6] = u68;
    r[7] = x53;
    r[8] = half;
    r[9] = tot;
    r[10] = u47;
    r[11] = y;
    r[12] = B - m;
    r[13] = last_y;
    sub_140302bf0(self, r, 0);
}

// Call the console entity's "OnUpdate" function with an empty VariantList.
void NativeWorldUI_ConsoleOnUpdate(char* self) {
    char* console = F<char*>(self, 0x130);
    if (console == nullptr || console != GB_G(char*, 0x140ded888)) return;
    VariantList8 list;
    list.Init();
    LocalStr name("OnUpdate");
    char* fn = static_cast<char*>(sub_1405cff00(console + 0x78, &name));
    sub_14008d190(F<void*>(fn, 0x18), list.raw);
}

// ---------------------------------------------------------------------------
// Second pass (previously deferred functions).

namespace {

// std::string built by the original out-of-line constructor (0x140075c40)
// and destroyed by the original destructor (0x140acf650), exactly like the
// call sites that use the out-of-line pair on the normal path.
struct OrigStr {
    RawString s;
    explicit OrigStr(const char* lit) {
        char alloc;
        sub_140075c40(&s, lit, &alloc);
    }
    ~OrigStr() { sub_140acf650(&s); }
    OrigStr(const OrigStr&) = delete;
    OrigStr& operator=(const OrigStr&) = delete;
};

// std::string built by 0x140075c40 but freed inline on the normal path (the
// unwind path calls 0x140acf650, which does the same).
struct OrigStrInlineFree {
    RawString s;
    explicit OrigStrInlineFree(const char* lit) {
        char alloc;
        sub_140075c40(&s, lit, &alloc);
    }
    ~OrigStrInlineFree() {
        if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
    }
    OrigStrInlineFree(const OrigStrInlineFree&) = delete;
    OrigStrInlineFree& operator=(const OrigStrInlineFree&) = delete;
};

// Frees an already constructed RawString on scope exit (inline free).
struct RawStrGuard {
    RawString* s;
    ~RawStrGuard() {
        if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
    }
};

// Frees raw Entity storage (0xf8 bytes) when the constructor throws.
struct EntityStorageGuard {
    void* p;
    ~EntityStorageGuard() {
        if (p != nullptr) sub_140af1ff0(p, 0xf8);
    }
};

inline std::uint32_t Bits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}

inline std::int32_t CvttSs2Si(float f) {
    // cvttss2si: out-of-range and NaN give INT32_MIN; a C++ cast would be UB.
    std::int32_t r;
    __asm__("cvttss2si %1, %0" : "=r"(r) : "x"(f));
    return r;
}

// Nine std::function locals of SetNetworkingProblem(bool), destroyed in
// reverse order (op 3) on every exit path.
struct StdFunctions9 {
    RawStdFunction f[9];
    ~StdFunctions9() {
        for (int i = 8; i >= 0; --i) {
            if (f[i].manager != nullptr) f[i].manager(&f[i], &f[i], 3);
        }
    }
};

// std::function::operator(): bad_function_call when empty.
template <class Sig>
inline Sig* Invoker(RawStdFunction& fn) {
    if (fn.manager == nullptr) sub_140b99cb0();
    return reinterpret_cast<Sig*>(fn.invoker);
}

}  // namespace

// 0x1402f63c0: show a centred text label (with a TextOverlayBG rect behind
// it) on the "GUIOverlays" entity, creating that entity on first use.
void NativeWorldUI_ShowOverlayText(char* self, RawString* text) {
    if (F<void*>(self, 0x128) == nullptr) {
        void* e = sub_140af2030(0xf8);
        EntityStorageGuard eg{e};
        OrigStrInlineFree name(GB_GP(const char, 0x140c1e0f1));  // "GUIOverlays"
        sub_1405ea620(e, &name.s);
        eg.p = nullptr;
        void* old = F<void*>(self, 0x128);
        F<void*>(self, 0x128) = e;
        if (old != nullptr) {
            sub_1405f0550(old);
            sub_140af1ff0(old, 0xf8);
        }
    }
    std::uint32_t font_id;
    float scale;
    sub_1405f2ba0(&font_id, &scale, GB_G(float, 0x140c1e658));
    char* app = static_cast<char*>(sub_140008d50());
    void* font = sub_14062d8d0(font_id, app + 0x2c0);
    alignas(8) float m[2];
    sub_1405c8140(m, font, text, scale);
    float mx = m[0];
    float my = m[1];
    float h = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    float w = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
    float half = GB_G(float, 0x140c1e5e0);
    float a = w * half + GB_G(float, 0x140c1e65c) * mx;
    float x0 = w - mx;
    float y0 = half * h;
    std::int32_t hi = CvttSs2Si(h * GB_G(float, 0x140c1e660));
    float clamped = !(a < 0.0f) ? a : 0.0f;    // cmpnltss + andps
    x0 = (x0 < clamped) ? x0 : clamped;         // minss
    y0 = y0 - (static_cast<float>(hi) / GB_G(float, 0x140c1e5f8) + my);
    void* label;
    {
        RawString copy;
        copy.p = copy.buf;
        sub_1400883a0(&copy, text->p, text->n);
        RawStrGuard cg{&copy};
        LocalStr lbl("label");
        label = sub_1405f63c0(F<void*>(self, 0x128), lbl.s.p, 5, x0, y0, &copy);
    }
    float d = static_cast<float>(CvttSs2Si(w * GB_G(float, 0x140c1e664))) * GB_G(float, 0x140c1e668);
    x0 = x0 - d;
    y0 = y0 - d;
    d = d + d;
    mx = mx + d;
    my = my + d;
    sub_1405f2600(label, font_id, scale);
    sub_1405f29c0(label, 180);
    std::uint32_t t = sub_1405bf190();
    sub_1405ee5e0(label, 300, 0, GB_G(float, 0x140c1e620), t);
    t = sub_1405bf190();
    sub_1405f3ae0(label, 0, 500, 2000, t);
    sub_1405f3f70(label, 2500, t);
    mx = mx + x0;
    my = my + y0;
    alignas(16) float rect[4] = {x0, y0, mx, my};
    char* bg = static_cast<char*>(sub_1405f6de0(F<void*>(self, 0x128), rect, 180));
    {
        LocalStr nm("TextOverlayBG");
        sub_140ad2440(bg + 0x28, &nm.s);
    }
    // Move the label to the end of the overlay entity's child list.
    char* ov = F<char*>(self, 0x128);
    char* sentinel = ov + 0x48;
    char* node = F<char*>(ov, 0x48);
    for (;;) {
        if (sentinel == node) {
            sub_1405c0d60(GB_GP(const char, 0x140c1e100));  // "Unable to find entity to remove"
            break;
        }
        if (label == F<void*>(node, 0x10)) {
            F<std::uint64_t>(ov, 0x58) -= 1;
            sub_140ae6750(node);
            sub_140af1ff0(node, 0x18);
            char* n = static_cast<char*>(sub_140af2030(0x18));
            F<void*>(n, 0x10) = label;
            sub_140ae6730(n, sentinel);
            F<std::uint64_t>(ov, 0x58) += 1;
            break;
        }
        node = F<char*>(node, 0);
    }
    t = sub_1405bf190();
    sub_1405ee5e0(bg, 300, 0, GB_G(float, 0x140c1e620), t);
    t = sub_1405bf190();
    sub_1405f3ae0(bg, 0, 500, 2000, t);
    sub_1405f3f70(bg, 2500, t);
}

// 0x1402f6f80: NativeWorldUI::SetNetworkingProblem(bool).  The nine lambdas
// are held in std::function locals (managers read from the original .rdata
// table at 0x140c1f358, invokers are the original lambda bodies).
void NativeWorldUI_SetNetworkingProblem(char* self, bool problem) {
    StdFunctions9 fns;
    for (int i = 0; i < 9; ++i) {
        fns.f[i].storage[0] = 0;
        fns.f[i].storage[1] = 0;
        fns.f[i].manager = GB_G(StdFunctionManager, 0x140c1f358 + 8 * i);
    }
    fns.f[0].storage[0] = reinterpret_cast<std::uint64_t>(self);
    fns.f[0].invoker = GB_GP(void, 0x1402f68f0);
    fns.f[1].invoker = GB_GP(void, 0x1402f6b30);
    fns.f[2].invoker = GB_GP(void, 0x140302240);
    fns.f[3].invoker = GB_GP(void, 0x140302070);
    fns.f[4].invoker = GB_GP(void, 0x1403022b0);
    fns.f[5].invoker = GB_GP(void, 0x140302520);
    fns.f[6].invoker = GB_GP(void, 0x140302550);
    fns.f[7].invoker = GB_GP(void, 0x1403069d0);
    fns.f[8].invoker = GB_GP(void, 0x140302640);

    if (static_cast<char>(problem) == F<char>(self, 0x1fb)) return;
    F<char>(self, 0x1fb) = static_cast<char>(problem);
    std::uint64_t root = sub_1402f68f0(&fns.f[0]);  // devirtualised call in the original
    if (problem) {
        std::uint64_t menu;
        {
            OrigStrInlineFree name(GB_GP(const char, 0x140c1e680));  // "GameMenu"
            std::uint64_t arg = root;
            menu = Invoker<std::uint64_t(void*, std::uint64_t*, RawString*)>(fns.f[1])(&fns.f[1], &arg, &name.s);
        }
        std::uint64_t ent;
        {
            OrigStrInlineFree name(GB_GP(const char, 0x140c1e689));  // "BuxEnt"
            std::uint64_t arg = Invoker<std::uint64_t(void*)>(fns.f[0])(&fns.f[0]);
            ent = Invoker<std::uint64_t(void*, std::uint64_t*, RawString*)>(fns.f[1])(&fns.f[1], &arg, &name.s);
        }
        alignas(8) float pos[2];
        {
            std::uint64_t r = Invoker<std::uint64_t(void*, std::uint64_t*)>(fns.f[2])(&fns.f[2], &ent);
            std::memcpy(pos, &r, 8);
        }
        float f = Invoker<float(void*)>(fns.f[3])(&fns.f[3]);
        pos[1] = f / GB_G(float, 0x140c1f350) + pos[1];
        std::uint64_t warn;
        {
            OrigStrInlineFree tex(GB_GP(const char, 0x140c1e690));   // "interface/large/network.rttex"
            OrigStrInlineFree name(GB_GP(const char, 0x140c1e6ae));  // "NetworkWarning"
            std::uint64_t parent = menu;
            warn = Invoker<std::uint64_t(void*, std::uint64_t*, RawString*, RawString*, float*)>(fns.f[4])(
                &fns.f[4], &parent, &name.s, &tex.s, pos);
        }
        ent = warn;
        std::int32_t three = 3;
        Invoker<void(void*, std::uint64_t*, std::int32_t*)>(fns.f[5])(&fns.f[5], &ent, &three);
        ent = warn;
        Invoker<void(void*, std::uint64_t*)>(fns.f[6])(&fns.f[6], &ent);
    } else {
        std::uint64_t warn;
        {
            OrigStrInlineFree name(GB_GP(const char, 0x140c1e6ae));  // "NetworkWarning"
            std::uint64_t arg = root;
            warn = Invoker<std::uint64_t(void*, std::uint64_t*, RawString*)>(fns.f[1])(&fns.f[1], &arg, &name.s);
        }
        std::uint32_t v = Invoker<std::uint32_t(void*)>(fns.f[7])(&fns.f[7]);
        std::uint64_t ent = warn;
        std::int32_t zero = 0;
        std::uint32_t val = v;
        Invoker<void(void*, std::uint64_t*, std::int32_t*, std::uint32_t*)>(fns.f[8])(&fns.f[8], &ent, &zero, &val);
    }
}

// 0x1402f7af0: draw the gems counter (shadowed text) and place the
// "GemTouch" entity; every step is traced through NativeWorldUI_Trace.
void NativeWorldUI_DrawGems(char* self, char* offset_var) {
    char* app = static_cast<char*>(sub_140008d50());
    if (F<char>(app, 0xe04) != 0) return;
    char* font = F<char*>(self, 0x150);
    if (font == nullptr) return;
    if (F<std::int32_t>(font, 0x18) == 2000000000 && F<void*>(font, 0x50) == nullptr) return;
    alignas(8) float pos[2];
    sub_1405faaa0(pos, F<void*>(self, 0x140));
    alignas(8) float off[2];
    if (F<std::int32_t>(offset_var, 0) == 0) {
        char* sig = F<char*>(offset_var, 0x40);
        F<std::int32_t>(offset_var, 0) = 3;
        F<std::uint64_t>(offset_var, 0x10) = 0;
        if (sig != nullptr) {
            sub_140088ca0(F<void*>(sig, 8), offset_var);
            std::memcpy(off, offset_var + 0x10, 8);
        } else {
            off[0] = 0.0f;
            off[1] = 0.0f;
        }
    } else {
        std::memcpy(off, offset_var + 0x10, 8);
    }
    alignas(8) float pt[2] = {off[0] + pos[0], off[1] + pos[1]};
    float px = pt[0];
    float py = pt[1];
    std::uint32_t color = 0;
    if (F<char>(self, 0x1fa) == 0) {
        char* v1 = F<char*>(self, 0x198);
        float scale = F<float>(self, 0x160);
        VariantInitIfUnused(v1, 5);
        std::uint32_t c1 = F<std::uint32_t>(v1, 0x10);
        char* v2 = F<char*>(self, 0x1a0);
        VariantInitIfUnused(v2, 5);
        std::uint32_t c2 = F<std::uint32_t>(v2, 0x10);
        char* ent = F<char*>(self, 0x140);
        float alpha;
        {
            OrigStr nm(GB_GP(const char, 0x140c1e6bd));  // "alpha"
            char* var = static_cast<char*>(sub_1405cfad0(ent + 0x78, &nm.s));
            VariantInitIfUnused(var, 1);
            alpha = F<float>(var, 0x10);
        }
        alignas(8) float scale2[2] = {scale, scale};
        {
            std::uint32_t vals[3] = {c1, c2, Bits(alpha)};
            U32Span sp{vals, 3};
            sub_1402f79b0(self, GB_GP(const char, 0x140c1e6c3), &sp);  // "C"
        }
        color = sub_1405c4590(c1, c2, alpha);
        {
            std::uint32_t vals[8] = {Bits(px), Bits(py), Bits(scale), Bits(scale), 3, color, 0, 0};
            U32Span sp{vals, 8};
            sub_1402f79b0(self, GB_GP(const char, 0x140c1e6c5), &sp);  // "I"
        }
        alignas(8) float ptv[2] = {px, py};
        sub_1405d4650(font, px, py, scale2, 3, color, 0, ptv, nullptr);
    }
    if (F<char>(self, 0x190) != 0) {
        {
            U32Span sp{nullptr, 0};
            sub_1402f79b0(self, GB_GP(const char, 0x140c1e6c7), &sp);  // "L"
        }
        char* root = F<char*>(self, 0x118);
        if (root != nullptr) {
            void* e;
            {
                OrigStr nm(GB_GP(const char, 0x140c1e6c9));  // "GemTouch"
                e = sub_1405e9310(root, &nm.s);
            }
            if (e != nullptr) {
                {
                    std::uint32_t vals[2] = {Bits(px), Bits(py)};
                    U32Span sp{vals, 2};
                    sub_1402f79b0(self, GB_GP(const char, 0x140c1e6d2), &sp);  // "P"
                }
                sub_1405fab70(e, pt);
                float sx = static_cast<float>(F<std::int32_t>(font, 0x24));
                float s = F<float>(self, 0x160);
                float sy = static_cast<float>(F<std::int32_t>(font, 0x28));
                alignas(8) float sz[2] = {sx * s, sy * s};
                {
                    std::uint32_t vals[2] = {Bits(sz[0]), Bits(sz[1])};
                    U32Span sp{vals, 2};
                    sub_1402f79b0(self, GB_GP(const char, 0x140c1e6d4), &sp);  // "S"
                }
                sub_1405faa00(e, sz);
                {
                    std::uint32_t vals[1] = {3};
                    U32Span sp{vals, 1};
                    sub_1402f79b0(self, GB_GP(const char, 0x140c1e6d6), &sp);  // "A"
                }
                sub_1405f2e60(e, 3);
            }
        }
        F<char>(self, 0x190) = 0;
    }
    float hh = static_cast<float>(F<std::int32_t>(font, 0x24)) * F<float>(self, 0x160) * GB_G(float, 0x140c1f3e0);
    float ax = px - hh;
    float ay = py - hh;
    F<float>(self, 0x148) = ax;
    F<float>(self, 0x14c) = ay;
    {
        std::uint32_t vals[2] = {Bits(ax), Bits(ay)};
        U32Span sp{vals, 2};
        sub_1402f79b0(self, GB_GP(const char, 0x140c1e6d8), &sp);  // "G"
    }
    if (F<char>(self, 0x1fa) != 0) return;
    std::int32_t fw = F<std::int32_t>(font, 0x24);
    float s = F<float>(self, 0x160);
    float s2 = F<float>(self, 0x164);
    char* app2 = static_cast<char*>(sub_140008d50());
    void* font2 = sub_14062d8d0(F<std::uint32_t>(self, 0x158), app2 + 0x2c0);
    char* ent = F<char*>(self, 0x140);
    float alpha;
    float x;
    {
        OrigStr nm(GB_GP(const char, 0x140c1e6bd));  // "alpha"
        char* var = static_cast<char*>(sub_1405cfad0(ent + 0x78, &nm.s));
        VariantInitIfUnused(var, 1);
        alpha = F<float>(var, 0x10);
        x = px - (static_cast<float>(fw) * s + GB_G(float, 0x140c1f3a0));
    }
    x = x - s2;
    {
        std::uint32_t vals[3] = {150, 150, Bits(alpha)};
        U32Span sp{vals, 3};
        sub_1402f79b0(self, GB_GP(const char, 0x140c1e6c3), &sp);  // "C"
    }
    std::uint32_t shadow = sub_1405c4590(150, 150, alpha);
    float two = GB_G(float, 0x140c1f3a4);
    float x1 = x + two;
    float y1 = two + py;
    {
        std::uint32_t vals[7] = {F<std::uint32_t>(self, 0x158), Bits(x1), Bits(y1), F<std::uint32_t>(self, 0x15c),
                                 shadow, 0, 0};
        U32Span sp{vals, 7};
        sub_1402f79b0(self, GB_GP(const char, 0x140c1e6da), &sp);  // "T"
    }
    sub_1405cbd50(font2, x1, y1, self + 0x170, F<float>(self, 0x15c), shadow, nullptr, nullptr);
    char* app3 = static_cast<char*>(sub_140008d50());
    void* font3 = sub_14062d8d0(F<std::uint32_t>(self, 0x158), app3 + 0x2c0);
    {
        std::uint32_t vals[7] = {F<std::uint32_t>(self, 0x158), Bits(x), Bits(py), F<std::uint32_t>(self, 0x15c),
                                 color, 0, 0};
        U32Span sp{vals, 7};
        sub_1402f79b0(self, GB_GP(const char, 0x140c1e6dc), &sp);  // "U"
    }
    sub_1405cae20(font3, x, py, self + 0x170, F<float>(self, 0x15c), color, nullptr, nullptr);
}

namespace {

// boost::function<...> object: vtable pointer (bit 0 = trivial manager) and
// a 24-byte function_buffer.
struct RawBoostFunction {
    std::uintptr_t vtable;    // +0x00
    std::uint64_t buf[3];     // +0x08
};
static_assert(sizeof(RawBoostFunction) == 0x20);

// boost::function destructor as inlined: call the manager with op 2
// (destroy_functor_tag) unless empty or trivially copyable.
inline void BoostFunctionDestroy(RawBoostFunction* f) {
    std::uintptr_t vt = f->vtable;
    if (vt == 0 || (vt & 1) != 0) return;
    using Manager = void (*)(void* in, void* out, int op);
    Manager m = *reinterpret_cast<Manager*>(vt & ~static_cast<std::uintptr_t>(1));
    if (m != nullptr) m(f->buf, f->buf, 2);
}

// boost::signals2 slot: tracked-object vector (3 pointers) + boost::function.
struct RawSlot {
    std::uint64_t tracked[3];   // +0x00 std::vector<variant<...>>
    RawBoostFunction fn;        // +0x18
};
static_assert(offsetof(RawSlot, fn) == 0x18);

// Temporary boost::function holding boost::bind(&NativeWorldUI::X, this, _1).
struct BoundMemberFn {
    RawBoostFunction f;
    ~BoundMemberFn() { BoostFunctionDestroy(&f); }
};

// Slot under construction: the unwind path destroys the function inline and
// the tracked vector via 0x140078310; once complete the slot's own
// destructor (`full_dtor`) is used.
struct SlotGuard {
    RawSlot* slot;
    void (*full_dtor)(void*);
    bool full = false;
    bool armed = true;
    ~SlotGuard() {
        if (!armed) return;
        if (full) {
            full_dtor(slot);
        } else {
            BoostFunctionDestroy(&slot->fn);
            sub_140078310(slot);
        }
    }
};

// boost::variant<weak_ptr<trackable_pointee>, weak_ptr<void>, foreign_void_weak_ptr>
// as it lives on the stack: which (+0), storage (+8).
struct TrackedVariant {
    std::int32_t which;
    std::int32_t pad;
    void* px;
    void* pn;
};

struct TrackedVariantGuard {
    TrackedVariant* v;
    bool armed = true;
    ~TrackedVariantGuard() {
        if (armed) sub_140088570(v);
    }
};

// Variant::Set(uint32) as inlined: type 5, value, emit the change signal.
inline void VariantSetU32(char* v, std::uint32_t value) {
    char* sig = F<char*>(v, 0x40);
    F<std::int32_t>(v, 0) = 5;
    F<std::uint32_t>(v, 0x10) = value;
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
}

inline void SetU32Var(char* db, const char* name, std::uint32_t value) {
    OrigStr s(name);
    char* v = static_cast<char*>(sub_1405cfad0(db, &s.s));
    VariantSetU32(v, value);
}

inline void SetStringVar(char* db, const char* name, const char* value) {
    OrigStr n(name);
    void* v = sub_1405cfad0(db, &n.s);
    OrigStr s(value);
    sub_140627e00(v, &s.s);
}

}  // namespace

// 0x1402f9540: build the chat console input ("ConsoleInputBG" rect with a
// "ConsoleInputBox" text input), wire CloseKeyboard and text-changed
// callbacks (boost::signals2 slots tracking this object), then lay it out.
void NativeWorldUI_CreateConsoleInput(char* self) {
    if (F<void*>(self, 0x120) != nullptr) return;
    char* app = static_cast<char*>(sub_140008d50());
    char* fnt = static_cast<char*>(sub_14062d9c0(app + 0x2c0));
    std::int32_t line = F<std::int16_t>(fnt, 0x12);
    float h = static_cast<float>(line) * F<float>(self, 0x1ec) + GB_G(float, 0x140c1f440);
    F<float>(self, 0x1f0) = h;
    alignas(8) float size[2] = {F<float>(self, 0x1e8), h};
    alignas(8) float pos[2];
    pos[0] = 0.0f;
    pos[1] = F<float>(self, 0x1f4) - h;
    char* e = static_cast<char*>(sub_1405f7010(nullptr, pos, size, 0x9f7d27a0u));
    void* old = F<void*>(self, 0x120);
    F<void*>(self, 0x120) = e;
    if (old != nullptr) {
        sub_1405f0550(old);
        sub_140af1ff0(old, 0xf8);
        e = F<char*>(self, 0x120);
    }
    {
        OrigStr s(GB_GP(const char, 0x140c1e756));  // "ConsoleInputBG"
        sub_140ad2440(e + 0x28, &s.s);
    }
    char* rect_db;
    {
        char* bg = F<char*>(self, 0x120);
        OrigStr s(GB_GP(const char, 0x140c1e765));  // "RectRender"
        rect_db = static_cast<char*>(sub_1405e98f0(bg, &s.s)) + 0x40;
    }
    SetStringVar(rect_db, GB_GP(const char, 0x140c1e770), GB_GP(const char, 0x140c1e782));  // bmpBorderFileName
    SetU32Var(rect_db, GB_GP(const char, 0x140c1e79b), 0xccb887ffu);                      // borderColor
    float r = sub_1405c4810(GB_G(float, 0x140c1f444));
    float w = F<float>(self, 0x1e8) - r;
    {
        OrigStr empty(GB_GP(const char, 0x140c1e7a7));  // ""
        OrigStr name(GB_GP(const char, 0x140c1e7a8));   // "ConsoleInputBox"
        F<void*>(self, 0x130) = sub_1405f69d0(F<void*>(self, 0x120), name.s.p, name.s.n,
                                              GB_G(float, 0x140c1f448), 3.0f, &empty.s, w, 0);
    }
    sub_1405f2600(F<void*>(self, 0x130), 0, F<float>(self, 0x1ec));
    {
        alignas(16) std::uint64_t zero[2] = {0, 0};
        sub_1405f4700(F<void*>(self, 0x130), zero);
    }
    char* db = static_cast<char*>(sub_140116440(F<void*>(self, 0x130))) + 0x40;
    SetU32Var(db, GB_GP(const char, 0x140c1e79b), 0);    // borderColor
    SetU32Var(db, GB_GP(const char, 0x140c1e7b8), 3);    // inputType
    SetU32Var(db, GB_GP(const char, 0x140c1e7c2), 1);    // filtering
    SetU32Var(db, GB_GP(const char, 0x140c1e7cc), 128);  // inputLengthMax
    SetU32Var(db, GB_GP(const char, 0x140c1e7db), 1);    // truncateTextIfNeeded
    SetU32Var(db, GB_GP(const char, 0x140c1e7f0), 1);    // getFocusOnEnter
    SetStringVar(db, GB_GP(const char, 0x140c1e800), GB_GP(const char, 0x140c1e810));  // placeHolderText

    // "CloseKeyboard" function -> boost::bind(0x1402fafb0, this, _1), tracked.
    {
        OrigStr fname(GB_GP(const char, 0x140c1e81f));
        char* fobj = static_cast<char*>(sub_1405cff00(db, &fname.s));
        alignas(16) RawSlot slot;
        slot.tracked[0] = slot.tracked[1] = slot.tracked[2] = 0;
        slot.fn.vtable = 0;
        SlotGuard sg{&slot, &sub_1400040b0};
        {
            BoundMemberFn tmp;
            tmp.f.vtable = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c1f2c0)) | 1;
            tmp.f.buf[0] = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x1402fafb0));
            tmp.f.buf[1] = 0;
            tmp.f.buf[2] = reinterpret_cast<std::uint64_t>(self);
            sub_1400ab140(&tmp.f, &slot.fn);
        }
        {
            TrackedVariant tv;
            void* px = F<void*>(self, 0);
            char* pn = F<char*>(self, 8);
            if (pn != nullptr) __atomic_fetch_add(reinterpret_cast<std::int32_t*>(pn + 0xc), 1, __ATOMIC_SEQ_CST);
            tv.which = 0;
            tv.px = px;
            tv.pn = pn;
            TrackedVariantGuard tg{&tv};
            sub_140088600(&slot, &tv);
            tg.armed = false;
            std::int32_t which = tv.which;
            std::int32_t k = which ^ (which >> 31);
            if (k == 1) {
                if (tv.pn != nullptr) sub_140001ae0(tv.pn);
            } else if (k == 2) {
                if (tv.px != nullptr) GB_VCALL(void(void*), tv.px, 8)(tv.px);
            } else {
                if (tv.pn != nullptr) sub_140001ae0(tv.pn);
            }
        }
        sg.full = true;
        {
            alignas(16) std::uint64_t conn[2];
            std::int32_t at = 2;
            sub_140097450(conn, F<void*>(fobj, 0x18), &at, &slot);
            if (conn[1] != 0) sub_140001ae0(reinterpret_cast<void*>(conn[1]));
        }
        sg.armed = false;
        sub_1400040b0(&slot);
    }

    // "text" variant change signal -> boost::bind(0x1402f6af0, this, _1), tracked.
    {
        OrigStr vname(GB_GP(const char, 0x140c1e82d));
        void* var = sub_1405cfad0(db, &vname.s);
        char* sig = static_cast<char*>(sub_140623680(var));
        alignas(16) RawSlot slot;
        slot.tracked[0] = slot.tracked[1] = slot.tracked[2] = 0;
        slot.fn.vtable = 0;
        SlotGuard sg{&slot, &sub_1400f9330};
        {
            BoundMemberFn tmp;
            tmp.f.vtable = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c1f2a0)) | 1;
            tmp.f.buf[0] = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x1402f6af0));
            tmp.f.buf[1] = 0;
            tmp.f.buf[2] = reinterpret_cast<std::uint64_t>(self);
            sub_14010e220(&tmp.f, &slot.fn);
        }
        sub_140001b10(&slot, self);
        sg.full = true;
        {
            alignas(16) std::uint64_t conn[2];
            sub_14010eac0(conn, F<void*>(sig, 8), &slot);
            if (conn[1] != 0) sub_140001ae0(reinterpret_cast<void*>(conn[1]));
        }
        sg.armed = false;
        sub_1400f9330(&slot);
    }
    sub_1401704c0(F<void*>(self, 0x88), F<float>(self, 0x1f0));
}

namespace {

// std::ifstream on the stack, constructed and destroyed exactly like the
// inlined libstdc++ code of 0x1402f8e80.  Layout of the complete object:
//   +0x000 istream vptr, +0x008 gcount, +0x010 basic_filebuf (0xd0 bytes),
//   +0x0e0 basic_ios virtual base (ios_base + tie/fill/streambuf/facets).
// `stage` selects the matching unwind path of the original landing pads.
struct InlineIfstream {
    alignas(16) char raw[0x1e8];
    std::uintptr_t istream_vptr = 0;   // VTT[1]
    std::uintptr_t ios_vptr = 0;       // VTT[2]
    int stage = 0;  // 1 ios_base built, 2 istream init done, 3 filebuf built, 4 complete

    char* ios() { return raw + F<std::int64_t>(reinterpret_cast<char*>(F<std::uintptr_t>(raw, 0)), -0x18); }

    void RestoreIstream() {
        F<std::uintptr_t>(raw, 0) = istream_vptr;
        F<std::uintptr_t>(raw, F<std::int64_t>(reinterpret_cast<char*>(istream_vptr), -0x18)) = ios_vptr;
        F<std::uint64_t>(raw, 8) = 0;
    }
    void DestroyIosBase() {
        F<std::uintptr_t>(raw, 0xe0) = GB_G(std::uintptr_t, 0x140d092a0) + 0x10;  // basic_ios vtable
        sub_140ae7a60(raw + 0xe0);                                                // ios_base::~ios_base
    }

    void Construct(const char* path) {
        sub_140ae79c0(raw + 0xe0);  // ios_base::ios_base
        stage = 1;
        F<std::uint16_t>(raw, 0x1c0) = 0;
        F<std::uint64_t>(raw, 0x1c8) = 0;
        F<std::uint64_t>(raw, 0x1d0) = 0;
        F<std::uintptr_t>(raw, 0xe0) = GB_G(std::uintptr_t, 0x140d092a0) + 0x10;
        char* vtt = GB_G(char*, 0x140d07de0);
        std::uintptr_t ivp = F<std::uintptr_t>(vtt, 8);
        std::uintptr_t bvp = F<std::uintptr_t>(vtt, 0x10);
        F<std::uint64_t>(raw, 0x1d8) = 0;
        F<std::uint64_t>(raw, 0x1e0) = 0;
        F<std::uint64_t>(raw, 0x1b8) = 0;
        F<std::uintptr_t>(raw, 0) = ivp;
        istream_vptr = ivp;
        ios_vptr = bvp;
        F<std::uintptr_t>(raw, F<std::int64_t>(reinterpret_cast<char*>(ivp), -0x18)) = bvp;
        F<std::uint64_t>(raw, 8) = 0;
        sub_140ae89c0(raw + F<std::int64_t>(reinterpret_cast<char*>(ivp), -0x18), nullptr);  // basic_ios::init(0)
        stage = 2;
        F<std::uintptr_t>(raw, 0) = GB_G(std::uintptr_t, 0x140d08ee0) + 0x18;     // ifstream vtable
        F<std::uintptr_t>(raw, 0xe0) = GB_G(std::uintptr_t, 0x140d08ee0) + 0x40;
        sub_140ab24b0(raw + 0x10);  // basic_filebuf::basic_filebuf
        stage = 3;
        sub_140ae89c0(raw + 0xe0, raw + 0x10);
        void* r = sub_140ab0a60(raw + 0x10, path, 8);  // filebuf::open(path, ios::in)
        char* ios_p = ios();
        if (r != nullptr)
            sub_140ae8be0(ios_p, 0);  // clear()
        else
            sub_140ae8be0(ios_p, F<std::uint32_t>(ios_p, 0x20) | 4u);  // setstate(failbit)
        stage = 4;
    }

    // Inlined ~basic_ifstream (normal path).
    void Destroy() {
        stage = 0;
        F<std::uintptr_t>(raw, 0) = GB_G(std::uintptr_t, 0x140d08ee0) + 0x18;
        F<std::uintptr_t>(raw, 0xe0) = GB_G(std::uintptr_t, 0x140d08ee0) + 0x40;
        F<std::uintptr_t>(raw, 0x10) = GB_G(std::uintptr_t, 0x140d08e90) + 0x10;  // basic_filebuf vtable
        try {
            sub_140ab0eb0(raw + 0x10);  // basic_filebuf::close
        } catch (...) {
        }
        sub_140aa7310(raw + 0x58);  // __basic_file<char>::~__basic_file
        F<std::uintptr_t>(raw, 0x10) = GB_G(std::uintptr_t, 0x140d08f30) + 0x10;  // basic_streambuf vtable
        sub_140ace280(raw + 0x48);  // locale::~locale
        RestoreIstream();
        DestroyIosBase();
    }

    ~InlineIfstream() {
        switch (stage) {
        case 4:
            sub_140abe600(raw);  // basic_ifstream::~basic_ifstream
            break;
        case 3:
            sub_140ab2890(raw + 0x10);  // basic_filebuf::~basic_filebuf
            [[fallthrough]];
        case 2:
            RestoreIstream();
            [[fallthrough]];
        case 1:
            DestroyIosBase();
            break;
        default:
            break;
        }
    }
};

inline std::int32_t HexNibble(char c) {
    std::int32_t v = static_cast<signed char>(c);
    std::int32_t r = static_cast<signed char>(static_cast<std::int8_t>(v - 0x57));
    if (static_cast<signed char>(c) <= 0x39) r = v - 0x30;
    return r;
}

}  // namespace

// 0x1402f8e80: gem visual self-test.  Loads the cash icon, then replays the
// fixture file (path in *paths): every line holds hex value, font id,
// scale, hex-encoded text and the expected size/scale; the result of
// UpdateGemsText must match.  Returns true after exactly 112 passing cases.
bool NativeWorldUI_VerifyGemVisual(char* self, const char* const* paths) {
    char* app = static_cast<char*>(sub_140008d50());
    {
        LocalStr icon("interface/cash_icon_overlay.rttex");
        F<void*>(self, 0x150) = sub_1405d58c0(app + 0x810, &icon.s, 1);
    }
    InlineIfstream ifs;
    ifs.Construct(*paths);
    LocalStr line("");
    std::uint32_t count = 0;
    bool ok = false;
    for (;;) {
        char* ios_p = ifs.ios();
        F<std::uint32_t>(ios_p, 0x18) = (F<std::uint32_t>(ios_p, 0x18) & 0xFFFFFFB5u) | 8u;  // std::hex
        std::uint32_t value, font_id, scale, width, height, scale2;
        void* is = sub_140a88260(ifs.raw, &value);
        is = sub_140a88260(is, &font_id);
        is = sub_140a88260(is, &scale);
        is = sub_140aeffc0(is, &line.s);
        is = sub_140a88260(is, &width);
        is = sub_140a88260(is, &height);
        is = sub_140a88260(is, &scale2);
        char* isp = static_cast<char*>(is);
        if ((F<std::uint8_t>(isp + F<std::int64_t>(F<char*>(isp, 0), -0x18), 0x20) & 5) != 0) {
            if (count == 0x70) {
                sub_140305160(GB_GP(const char, 0x140c1e718));  // "Gem visual cache:112 ... PASS"
                ok = true;
            }
            break;
        }
        if (font_id > 1) break;
        F<std::uint32_t>(self, 0x158) = font_id;
        F<std::uint32_t>(self, 0x15c) = scale;
        float fv;
        std::memcpy(&fv, &value, 4);
        sub_1402f82d0(self, fv);
        RawString bytes;
        bytes.p = bytes.buf;
        bytes.buf[0] = 0;
        bytes.n = 0;
        RawStrGuard bg{&bytes};
        bool match = false;
        std::uint64_t out_len;
        if (line.s.n == 0) {
            out_len = 0;
            match = F<std::uint64_t>(self, 0x178) == 0;
        } else {
            std::uint32_t in2 = 2;
            std::uint64_t out = 0;
            std::uint64_t in = 0;
            for (;;) {
                const char* src = line.s.p;
                std::int32_t hi = HexNibble(src[in]);
                std::int32_t lo = HexNibble(src[in2 - 1]);
                std::uint64_t cap = (bytes.p == bytes.buf) ? 15 : bytes.cap;
                std::int32_t b = (hi << 4) + lo;
                if (cap >= out + 1) {
                    bytes.p[out] = static_cast<char>(b);
                    bytes.p[out + 1] = 0;
                } else {
                    sub_140ad25d0(&bytes, out, 0, nullptr, 1);  // _M_mutate
                    bytes.p[out] = static_cast<char>(b);
                    bytes.p[out + 1] = 0;
                }
                in = in2;
                in2 += 2;
                bytes.n = out + 1;
                if (in >= line.s.n) break;
                out = out + 1;
            }
            out_len = out + 1;
            match = out_len == F<std::uint64_t>(self, 0x178) &&
                    memcmp(F<void*>(self, 0x170), bytes.p, out_len) == 0;
        }
        if (match && F<std::uint32_t>(self, 0x164) == width && F<std::uint32_t>(self, 0x168) == height &&
            F<std::uint32_t>(self, 0x160) == scale2) {
            ++count;
            continue;  // frees `bytes`
        }
        sub_1405c0d60(GB_GP(const char, 0x140c1e6e8), count);  // "Gem visual original comparison failed at%u"
        break;
    }
    // `line` is freed inline before the stream is destroyed.
    if (line.s.p != line.s.buf) sub_140af1ff0(line.s.p, line.s.cap + 1);
    line.s.p = line.s.buf;
    ifs.Destroy();
    return ok;
}

}  // namespace gt::ui

GB_HOOK(0x1402f68c0, gt::ui::Mgr_SetNetworkingProblem_L1str)
GB_HOOK(0x1402f68f0, gt::ui::Inv_SetNetworkingProblem_L1)
GB_HOOK(0x1402f6900, gt::ui::Inv_SetGems_L1)
GB_HOOK(0x1402f6910, gt::ui::Inv_Gems_0x1402f6910)
GB_HOOK(0x1402f6920, gt::ui::Mgr_Update_L2)
GB_HOOK(0x1402f6950, gt::ui::Mgr_Update_L4)
GB_HOOK(0x1402f6980, gt::ui::Mgr_Update_L5)
GB_HOOK(0x1402f69b0, gt::ui::Mgr_SetGems_L1)
GB_HOOK(0x1402f69f0, gt::ui::Mgr_SetGems_L2)
GB_HOOK(0x1402f6a30, gt::ui::Mgr_Update_L1)
GB_HOOK(0x1402f6a70, gt::ui::Mgr_Update_L3)
GB_HOOK(0x1402f6ab0, gt::ui::Mgr_SetNetworkingProblem_L1)
GB_HOOK(0x1402f6af0, gt::ui::NativeWorldUI_sub_1402f6af0)
GB_HOOK(0x1402f6b30, gt::ui::Inv_SetNetworkingProblem_L1str)
GB_HOOK(0x1402f6c80, gt::ui::NativeWorldUI_OnInput)
GB_HOOK(0x1402f6eb0, gt::ui::NativeWorldUI_PlayGemPickup)
GB_HOOK(0x1402f7730, gt::ui::NativeWorldUI_HasNetworkWarning)
GB_HOOK(0x1402f7790, gt::ui::NativeWorldUI_GetNetworkWarningState)
GB_HOOK(0x1402f7930, gt::ui::NativeWorldUI_IsConsoleActive)
GB_HOOK(0x1402f7950, gt::ui::NativeWorldUI_GetInputBottom)
GB_HOOK(0x1402f79b0, gt::ui::NativeWorldUI_Trace)
GB_HOOK(0x1402f82d0, gt::ui::NativeWorldUI_UpdateGemsText)
GB_HOOK(0x1402f88d0, gt::ui::NativeWorldUI_SetGems)
GB_HOOK(0x1402f8a10, gt::ui::Inv_SetGems_L2)
GB_HOOK(0x1402f8a40, gt::ui::Inv_Update_L3)
GB_HOOK(0x1402f8a60, gt::ui::NativeWorldUI_GetGemsAnchor)
GB_HOOK(0x1402f8b00, gt::ui::NativeWorldUI_GetGemsLayout)
GB_HOOK(0x1402f8c40, gt::ui::NativeWorldUI_LayoutHud)
GB_HOOK(0x1402f9f30, gt::ui::NativeWorldUI_ConsoleOnUpdate)
GB_HOOK(0x1402f63c0, gt::ui::NativeWorldUI_ShowOverlayText)
GB_HOOK(0x1402f6f80, gt::ui::NativeWorldUI_SetNetworkingProblem)
GB_HOOK(0x1402f7af0, gt::ui::NativeWorldUI_DrawGems)
GB_HOOK(0x1402f9540, gt::ui::NativeWorldUI_CreateConsoleInput)
GB_HOOK(0x1402f8e80, gt::ui::NativeWorldUI_VerifyGemVisual)
