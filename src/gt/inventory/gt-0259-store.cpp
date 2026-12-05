// Batch gt-0259 (work/batches.json index 258), second file: the large
// functions of the Lua store screen ("Client Lua store presentation: %s").
// Translated from out/cache/text.dis with the ida-full Hex-Rays output as a
// guide; landing pads reproduced from the LSDA call-site tables
// (gb-analysis-scratch/b258/lsda.py).
//
//   0x1403abf30  per-frame update of the store screen owner (App-sized
//                object): keyboard-focus flag +0xb734, store controller
//                shared_ptr (+0xe490 -> +0xf8/+0x100), pending action
//                (+0xbaa0..), Lua "OnUpdate" call on the entity at +0xb980,
//                catch (const std::exception&) -> log what().
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <exception>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

// catch (const std::exception&): same linkonce replica of
// __cxxabiv1::__class_type_info's vtable as src/gt/testharness/gt-0239.cpp
// (slots point at the ORIGINAL members, original vtable at 0x140d10e70);
// libsupc++ compares type_info by name, so the handler matches the original
// std::exception typeinfo 0x140ba6cc0 used by the original LSDA.
__asm__(".section .rdata$_ZTVN10__cxxabiv117__class_type_infoE,\"dr\"\n"
        ".linkonce discard\n"
        ".globl _ZTVN10__cxxabiv117__class_type_infoE\n"
        ".p2align 4\n"
        "_ZTVN10__cxxabiv117__class_type_infoE:\n"
        ".quad 0\n"
        ".quad gb_image_base + 0xd0c5d0\n"   // typeinfo for __cxxabiv1::__class_type_info
        ".quad gb_image_base + 0xa26bc0\n"   // ~__class_type_info (D1)
        ".quad gb_image_base + 0xa26b90\n"   // ~__class_type_info (D0)
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_pointer_p
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_function_p
        ".quad gb_image_base + 0xa293a0\n"   // __do_catch
        ".quad gb_image_base + 0xa29440\n"   // __do_upcast(const __class_type_info*, void**)
        ".quad gb_image_base + 0xa29410\n"   // __do_upcast(..., __upcast_result&)
        ".quad gb_image_base + 0xa294d0\n"   // __do_dyncast
        ".quad gb_image_base + 0xa29550\n"   // __do_find_public_src
        ".text\n");

namespace gt::inventory::store259 {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;

// proton Variant (0x48 bytes): type, m_pVoid, 16 bytes m_var, std::string,
// onChanged signal pointer.
struct Variant {
    i32 type;          // +0x00
    u8 unknown_4[4];
    void* pvoid;       // +0x08
    u8 var[16];        // +0x10
    CxxString str;     // +0x20
    void* sig;         // +0x40
};
static_assert(offsetof(Variant, pvoid) == 0x08);
static_assert(offsetof(Variant, var) == 0x10);
static_assert(offsetof(Variant, str) == 0x20);
static_assert(offsetof(Variant, sig) == 0x40);
static_assert(sizeof(Variant) == 0x48);

}  // namespace gt::inventory::store259

using gt::inventory::CxxString;
using gt::inventory::store259::Variant;

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
void sub_140acf650(void* str);                            // basic_string::_M_dispose
void sub_140ad2440(void* dst, const void* src);           // basic_string::_M_assign
void sub_1400057b0(void* ctrl);                           // _Sp_counted_base::_M_release
void* SDL_GetKeyboardFocus();                             // import thunk 0x1409c3a30
// proton / app
void sub_140622750(void* variant);                        // Variant::~Variant
void sub_1405e9390(void* entity, CxxString* fn, Variant* list);  // call Lua function on entity
char* sub_140008d50();                                    // app singleton
void sub_1405c0d60(const char* fmt, ...);                 // log
bool sub_1402ad230(void* p);
// store controller (+0xe490 shared object)
void sub_140697ed0(void* ctl, void* a, void* b, std::uint32_t c, std::uint32_t d,
                   std::uint32_t e, std::uint64_t f);
bool sub_1406919c0(void* ctl, void* action);
bool sub_140691ec0(void* ctl, void* state);
void sub_140699230(void* ctl);
// store screen object (+0xb578)
void sub_140398670(void* screen, std::uint64_t arg);
void sub_1403987e0(void* screen);
void sub_140398a50(void* screen);
void sub_1403a6a90(void* screen, void* state);
void sub_1403a68f0(void* state);                          // state destructor
void sub_14039c890(void* screen);
void sub_14039d1b0(void* screen, int arg);
bool sub_140397b80(void* screen, void* out_vec);
void sub_1400826c0(void* vec);                            // vector<0x70 records> destructor
void sub_1403a9e20(void* self, void* vec);
void sub_1403c2700(void* p);
void sub_140006e40(void* p);
void sub_1405f0550(void* entity);                         // entity destructor (object size 0xf8)
// proton entity / VariantDB / boost::signals2 (ScrollBarRenderComponent::OnAdd)
void sub_140075c40(CxxString* s, const char* text, void* alloc);  // basic_string(const char*)
void* sub_1405cfad0(void* db, CxxString* name);           // VariantDB::GetVar
void* sub_1405cf700(void* db, CxxString* name, Variant* def);  // VariantDB::GetVarWithDefault
void* sub_1405cff00(void* db, CxxString* name);           // VariantDB::GetFunction
void* sub_1405e98f0(void* entity, CxxString* name);       // Entity::GetComponentByName
void* sub_140623680(void* variant);                       // Variant::GetSigOnChanged
void sub_140627e00(void* variant, CxxString* s);          // Variant::Set(const string&)
void sub_140088ca0(void* sig, void* variant);             // onChanged(variant)
void sub_1400ab140(void* fn, void* dst);                  // boost::function<void(VariantList*)> assign
void sub_14010e220(void* fn, void* dst);                  // boost::function<void(Variant*)> assign
void sub_140001b10(void* slot, void* trackable);          // slot::track
void sub_140097750(void* conn, void* sig, int* group, void* slot);  // signal<void(VariantList*)>::connect
void sub_14010eac0(void* conn, void* sig, void* slot);    // signal<void(Variant*)>::connect
void sub_140001ae0(void* pn);                             // weak_ptr release
void sub_1400040b0(void* slot);                           // slot<void(VariantList*)> destructor
void sub_1400f9330(void* slot);                           // slot<void(Variant*)> destructor
void sub_140078310(void* slot);                           // tracked-objects vector destructor
// 0x1403a6a90 (Lua store layout)
void* sub_140af2030(std::uint64_t size);                  // operator new
void* sub_140af2120(std::uint64_t size);                  // __cxa_allocate_exception
void sub_140af2410(void* e);                              // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void (*dtor)(void*));  // __cxa_throw
void sub_140ac6080(void* e, const char* what);            // exception ctor (typeinfo *0x140d06aa0)
void sub_140ac61e0(void* e);                              // its destructor
void sub_140abd5c0(void* e, const char* what);            // exception ctor (typeinfo *0x140d06a80)
void sub_140abd840(void* e);                              // its destructor
void sub_1400883a0(CxxString* s, const char* p, std::uint64_t n);  // _M_construct(p, p+n)
void sub_140088440(CxxString* s, const char* b, const char* e, int);  // _M_construct(b, e)
void sub_140ad27c0(void* dst, const void* src);           // basic_string(const basic_string&)
bool sub_140089620(const void* a, const void* b);         // string ==
bool sub_140399500(const double* rect);
void sub_1403a24b0(void* result, void* set, const std::uint64_t* key);  // set<u64>::insert
void sub_1403a2300(void* node);                           // _Rb_tree::_M_erase
void sub_1403a25e0(void* vec, void* elem);                // vector<0x48>::_M_realloc_append
void sub_1403a2dd0(void* vec, void* elem);                // vector<0x80>::_M_realloc_append
void sub_1403a3950(void* vec, void* elem);                // vector<0x70>::_M_realloc_append
void sub_14009e4f0(void* vec);                            // ~vector<0x48>
void sub_14009e580(void* vec);                            // ~vector<0x80>
void sub_14009e620(void* vec);                            // ~vector<0x70>
void sub_1405ea620(void* ent, CxxString* name);           // Entity::Entity(name)
void sub_1405c3f50(gt::inventory::Vec2f* out);            // GetScreenSize
void* sub_1405f7010(void* parent, gt::inventory::Vec2f* pos, gt::inventory::Vec2f* size,
                    std::uint32_t color);                 // overlay rect entity
void sub_140396960(void* ent, const char* file);
void* sub_1405f7e30(void* parent, CxxString* name, float x, float y, gt::inventory::Vec2f* size,
                    CxxString* text);                     // text entity
void sub_1403a5250(void* ent);
void* sub_1405e9280(void* parent, void* child);           // Entity::AddEntity
void* sub_1403995d0(void* screen, void* container, void* item, gt::inventory::Vec2f* a,
                    gt::inventory::Vec2f* b, int c);
void sub_1405fab70(void* ent, gt::inventory::Vec2f* v);   // SetPos2d
void sub_1405f5e80(void* ent, gt::inventory::Vec2f* v);   // SetSize2d
void sub_1405f5c50(void* ent, gt::inventory::Vec2f* v, int a, int b);
gt::inventory::Vec2f* sub_1405fa930(gt::inventory::Vec2f* out, void* ent);  // GetSize2d
void* sub_1405e9310(void* ent, const void* name);         // Entity::GetEntityByName
void sub_14039b1d0(void* ctx, const char* name, const char* label, const void* rect, int dir);
void sub_14008aa10(void* uptr, void* ent);                // unique_ptr<Entity>::reset
void sub_14007d7e0(void* uptr);                           // ~unique_ptr<Entity>
void sub_140396de0(void* screen, void* ent);
void sub_1403a2190(void* p, int v);
void sub_14008b530(void* obj);                            // store layout object dtor (size 0x1c0)
double sub_1408f2a30(void* obj);
void sub_1408f2b20(void* obj, std::uint64_t key, void* vecA, void* vecB);
void sub_1408f3830(void* obj, double w, double h);
void sub_1408f35d0(void* obj, void* vecC);
void sub_1403a4b10(void* dst, const void* src);           // ControllerState copy ctor
// 0x1403a9e20 (store actions)
void sub_14039eef0(void* screen);
void sub_140616650(CxxString* url);
void sub_14079a8e0(void* out_vec);                        // returns vector<0x70 records>
void sub_1403a4720(void* dst, void* vec);
void sub_14073e8b0(void* out_vec, int kind, const void* rec);
void sub_1405bd990(void* a, void* b, void* vec, int c);
bool sub_1403c1610(void* p, const void* rec);
bool sub_1403c4230(void* p, const void* item);
void sub_1403c49e0(void* p, const void* rec, CxxString* a, CxxString* b, CxxString* c, CxxString* d,
                   CxxString* e, CxxString* f, CxxString* g, CxxString* h);
char* sub_14062d950(void* p);
void* sub_1405f6680(void* parent, const char* name, std::uint64_t name_len, gt::inventory::Vec2f* pos,
                    gt::inventory::Vec2f* size, CxxString* text, float scale, int flags);
void* sub_1405f7ba0(void* parent, CxxString* name, float x, float y, const char* text,
                    std::uint64_t text_len);              // button entity
void sub_1405f2600(void* ent, int a, float scale);
void sub_14008b3b0(void* conn, void* sig, void* slot);    // signal::connect (no group)
void sub_1400975d0(void* conn, void* sig, int* group, void* slot);
void sub_140001cf0(void* dst, void* conn);
[[noreturn]] void sub_140b99a30(const char* what);        // std::__throw_length_error
char* getenv(const char* name);                           // import thunk 0x1409e1638
int memcmp(const void* a, const void* b, std::uint64_t n);  // import thunk 0x1409e1468
void sub_140ac0260(void* ofs, const char* path, int mode);  // std::ofstream::ofstream
void sub_140aeb180(void* os, const char* p, std::uint64_t n);  // __ostream_insert
void sub_140ac0ba0(void* ofs);                            // std::ofstream::~ofstream
}

namespace gt::inventory {
namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;

inline void InitEmpty(CxxString& s) {
    s.ptr = s.buf;
    s.length = 0;
    s.buf[0] = 0;
}

inline void DisposeInline(CxxString& s) {
    if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.capacity + 1);
}

// Two shared_ptr copies of the controller (two _M_add_ref_copy, released
// twice at the end and on every unwinding path).
struct CtrlRefs {
    char* ctrl = nullptr;
    ~CtrlRefs() {
        if (ctrl != nullptr) {
            sub_1400057b0(ctrl);
            sub_1400057b0(ctrl);
        }
    }
};

inline void AddRefCopy(char* ctrl) {
    int old = __atomic_fetch_add(reinterpret_cast<int*>(ctrl + 8), 1, __ATOMIC_ACQ_REL);
    if (old == 0x7fffffff) __builtin_trap();
}

// Pending store action copied from controller +0x288 (dword, 16 bytes,
// qword, std::string).
struct StoreAction {
    u32 type;          // +0x00
    u8 unknown_4[4];
    u8 data[16];       // +0x08
    u64 arg;           // +0x18
    CxxString str;     // +0x20
};
static_assert(offsetof(StoreAction, data) == 0x08);
static_assert(offsetof(StoreAction, arg) == 0x18);
static_assert(offsetof(StoreAction, str) == 0x20);

struct StringPad {            // landing pad: _M_dispose; normal path disarms
    CxxString* s;
    bool armed = true;
    ~StringPad() {
        if (armed) sub_140acf650(s);
    }
};

// State filled by sub_140691ec0 and consumed by sub_1403a6a90 (0x158 bytes,
// destroyed by sub_1403a68f0).
struct alignas(16) ControllerState {
    u8 raw[0x158];
};

struct StatePad {
    ControllerState* s;
    bool armed = true;
    ~StatePad() {
        if (armed) sub_1403a68f0(s);
    }
};

struct VariantList8Pad {      // ~VariantList: 8 Variants destroyed backwards
    Variant* l;
    ~VariantList8Pad() {
        Variant* p = l + 8;
        do {
            --p;
            sub_140622750(p);
        } while (p != l);
    }
};

// std::vector of 0x70-byte records with strings at +0x08/+0x28/+0x48.
struct RecordVector {
    char* begin;
    char* end;
    char* cap;
};

struct RecordVectorPad {
    RecordVector* v;
    bool armed = true;
    ~RecordVectorPad() {
        if (armed) sub_1400826c0(v);
    }
};

inline void W8(void* base, u64 off, u8 v) { *(static_cast<u8*>(base) + off) = v; }
inline void W64(void* base, u64 off, u64 v) { std::memcpy(static_cast<u8*>(base) + off, &v, 8); }
inline void WD2(void* base, u64 off, double a) {
    double v[2] = {a, a};
    std::memcpy(static_cast<u8*>(base) + off, v, 16);
}
inline void WZ16(void* base, u64 off) { std::memset(static_cast<u8*>(base) + off, 0, 16); }

// Keyboard-focus flag (byte +0xb734) as computed twice by 0x1403abf30.
// Returns the flag; *busy receives the 5th argument of sub_140697ed0.
inline u8 ComputeFocus(char* self, void* kb, u32* busy) {
    if (GB_FIELD(void*, self, 0xb980) == nullptr) {
        char* a = GB_FIELD(char*, self, 0xba28);
        if (a == nullptr || GB_FIELD(u8, a, 0x1b9) == 0) {
            if (GB_FIELD(void*, self, 0xba30) == nullptr) {
                u8 b = sub_1402ad230(kb);
                if (b == 0) {
                    void** v = GB_FIELD(void**, self, 0xbab8);
                    if ((v == nullptr || *v == nullptr) && GB_FIELD(void*, self, 0xd648) == nullptr &&
                        GB_FIELD(void*, self, 0xc590) == nullptr) {
                        void* f = SDL_GetKeyboardFocus();
                        *busy = 0;
                        if (f == nullptr) return 0;
                        return GB_FIELD(u8, self, 0x1e4) ^ 1;
                    }
                }
            }
        }
    }
    SDL_GetKeyboardFocus();
    *busy = 1;
    return 0;
}

inline void CallControllerUpdate(char* self, void* ctl, u32 busy, u8 focus) {
    u64 a7 = GB_FIELD(u64, self, 0xb708);
    u8 r9 = 0;
    if (GB_FIELD(void*, self, 0xb6e8) != nullptr) r9 = GB_FIELD(u8, self, 0xb938) ^ 1;
    sub_140697ed0(ctl, self + 0xb888, self + 0xb848, r9, busy, focus, a7);
}

inline void ResetScreenUnlessHeld(char* self) {
    if (GB_FIELD(u8, self, 0xb938) == 0 || GB_FIELD(void*, self, 0xb738) == nullptr)
        sub_14039d1b0(self + 0xb578, 0);
}

}  // namespace

// 0x1403abf30
void StoreOwner_Update(char* self) {
    void* kb = self + 0xbb38;
    if (!sub_1402ad230(kb)) GB_FIELD(u8, self, 0xbaa0) = 0;

    char** holder = GB_FIELD(char**, self, 0xe490);
    CtrlRefs refs;
    void** ctl = nullptr;  // r12
    char* screen = self + 0xb578;

    try {
        if (holder == nullptr && GB_FIELD(void*, self, 0xb980) != nullptr) {
            SDL_GetKeyboardFocus();
            GB_FIELD(u8, self, 0xb734) = 0;
            ResetScreenUnlessHeld(self);
        } else {
            if (holder != nullptr) {
                char* inner = *holder;
                char* ctrl = GB_FIELD(char*, inner, 0x100);
                ctl = GB_FIELD(void**, inner, 0xf8);
                if (ctrl != nullptr) {
                    AddRefCopy(ctrl);
                    AddRefCopy(ctrl);
                }
                refs.ctrl = ctrl;
            }
            u32 busy;
            u8 focus = ComputeFocus(self, kb, &busy);
            GB_FIELD(u8, self, 0xb734) = focus;
            if (ctl == nullptr) {
                ResetScreenUnlessHeld(self);
            } else {
                CallControllerUpdate(self, ctl, busy, focus);

                i64 scroll = GB_FIELD(i32, self, 0xb730);
                GB_FIELD(i32, self, 0xb730) = 0;
                if (static_cast<i32>(scroll) != 0) {
                    char* c = static_cast<char*>(*ctl);
                    if (GB_FIELD(u8, c, 0xd8) != 0 && GB_FIELD(void*, c, 0xf0) != nullptr &&
                        GB_FIELD(u8, c, 0xd9) == 0 && GB_FIELD(u8, c, 0xda) != 0) {
                        i64 bytes = GB_FIELD(i64, c, 0x8) - GB_FIELD(i64, c, 0x0);
                        u64 n = static_cast<u64>(bytes >> 6) * 0xaaaaaaaaaaaaaaabull;
                        n = (n + 7) >> 3;
                        i64 maxv = n == 0 ? 0 : static_cast<i64>(n - 1);
                        i64 v = scroll + GB_FIELD(i64, c, 0x108);
                        if (maxv <= v) v = maxv;
                        if (v < 0) v = 0;
                        GB_FIELD(i64, c, 0x108) = v;
                    }
                }

                StoreAction act;
                act.str.buf[0] = 0;
                char* c = static_cast<char*>(*ctl);
                act.type = 0;
                act.arg = 0;
                act.str.ptr = act.str.buf;
                act.str.length = 0;
                std::memset(act.data, 0, 16);
                StringPad strPad{&act.str};
                if (GB_FIELD(u8, c, 0xdb) != 0) {
                    GB_FIELD(u8, c, 0xdb) = 0;
                    if (sub_1406919c0(ctl, c + 0x288)) {
                        act.type = GB_FIELD(u32, c, 0x288);
                        std::memcpy(act.data, c + 0x290, 16);
                        act.arg = GB_FIELD(u64, c, 0x2a0);
                        sub_140ad2440(&act.str, c + 0x2a8);
                        if (sub_1406919c0(ctl, &act)) {
                            if (act.type == 0)
                                sub_140398670(screen, act.arg);
                            else if (act.type == 1)
                                sub_1403987e0(screen);
                            else
                                sub_140398a50(screen);
                        }
                    }
                }
                {
                    ControllerState st;
                    void* s = st.raw;
                    W8(s, 0xb0, 0);
                    W64(s, 0xb8, reinterpret_cast<u64>(st.raw + 0xc8));
                    W64(s, 0x10, 0);
                    W64(s, 0xa8, 0);
                    W8(s, 0xc8, 0);
                    W64(s, 0xc0, 0);
                    W64(s, 0x138, 0);
                    W64(s, 0x140, 0x10400000003ull);
                    WZ16(s, 0x00);
                    WZ16(s, 0x18);
                    WD2(s, 0x28, 1.0);
                    WZ16(s, 0x38);
                    WD2(s, 0x48, 1.0);
                    WZ16(s, 0x58);
                    WD2(s, 0x68, 1.0);
                    WZ16(s, 0x78);
                    WD2(s, 0x88, 1.0);
                    WZ16(s, 0x98);
                    WZ16(s, 0xd8);
                    WZ16(s, 0xe8);
                    WZ16(s, 0xf8);
                    WZ16(s, 0x108);
                    WZ16(s, 0x118);
                    WZ16(s, 0x128);
                    WZ16(s, 0x148);
                    StatePad statePad{&st};
                    bool have = sub_140691ec0(ctl, &st);
                    sub_1403a6a90(screen, have ? &st : nullptr);
                    statePad.armed = false;
                    sub_1403a68f0(&st);
                }
                strPad.armed = false;
                DisposeInline(act.str);
            }
        }
    } catch (const std::exception& e) {
        ResetScreenUnlessHeld(self);
        if (ctl != nullptr) sub_140699230(ctl);
        sub_1405c0d60(GB_GP(const char, 0x140c36c70), e.what());  // "Client Lua store presentation: %s"
    }

    sub_14039c890(screen);

    void* entity = GB_FIELD(void*, self, 0xb980);
    if (entity != nullptr) {
        Variant list[8];
        for (int i = 0; i < 8; ++i) {
            Variant& v = list[i];
            v.type = 0;
            InitEmpty(v.str);
            v.sig = nullptr;
        }
        VariantList8Pad listPad{list};
        {
            CxxString fn;
            fn.ptr = fn.buf;
            std::memcpy(fn.buf, "OnUpdate", 9);
            fn.length = 8;
            StringPad fnPad{&fn};
            sub_1405e9390(entity, &fn, list);
            fnPad.armed = false;
            DisposeInline(fn);
        }
        if (GB_FIELD(u8, self, 0xb988) != 0) {
            u32 wanted = GB_FIELD(u32, self, 0xb98c);
            char* app = sub_140008d50();
            u32 have = GB_FIELD(u32, self, 0xb990) != 0 ? GB_FIELD(u32, app, 0x1d4)
                                                        : GB_FIELD(u32, app, 0x1cc);
            if (have >= wanted) {
                sub_140006e40(self + 0xb998);
                void* old = GB_FIELD(void*, self, 0xb980);
                GB_FIELD(void*, self, 0xb980) = nullptr;
                if (old != nullptr) {
                    sub_1405f0550(old);
                    sub_140af1ff0(old, 0xf8);
                }
                GB_FIELD(u8, self, 0xb988) = 0;
                u64 v = 0x100000000ull;
                std::memcpy(self + 0xb98c, &v, 8);
            }
        }
    }

    sub_1403c2700(self + 0xb9a8);
    RecordVector vec{nullptr, nullptr, nullptr};
    {
        RecordVectorPad vecPad{&vec};
        if (sub_140397b80(screen, &vec)) sub_1403a9e20(self, &vec);
        u32 busy;
        u8 focus = ComputeFocus(self, kb, &busy);
        GB_FIELD(u8, self, 0xb734) = focus;
        if (ctl != nullptr) CallControllerUpdate(self, ctl, busy, focus);
        vecPad.armed = false;
    }
    for (char* r = vec.begin; r != vec.end; r += 0x70) {
        DisposeInline(GB_FIELD(CxxString, r, 0x48));
        DisposeInline(GB_FIELD(CxxString, r, 0x28));
        DisposeInline(GB_FIELD(CxxString, r, 0x08));
    }
    if (vec.begin != nullptr) sub_140af1ff0(vec.begin, static_cast<u64>(vec.cap - vec.begin));
}

// ---------------------------------------------------------------------------
// 0x1403a87b0  ScrollBarRenderComponent::OnAdd(Entity*) (game revision of the
// Proton component: no m_pScale2d/m_pFileName fields, no OnOverMove).
// Component layout: +0x08 trackable, +0x38 m_pParent, +0x40 own VariantDB,
// +0x98 m_pPos2d, +0xa0 m_pSize2d, +0xa8 m_pProgress2d, +0xb0 m_pBoundsRect,
// +0xb8 m_pAlpha, +0xc0 m_pColor, +0xc8 m_pColorMod,
// +0xd8 m_bUsingScrollComponent.  Entity +0x78 = shared VariantDB.
namespace {

// boost::function: vtable pointer (bit 0 = trivially copyable functor) and a
// 24-byte functor buffer (here a bind_t: member pointer, adjustment, this).
struct BoostFn {
    u64 vt;          // +0x00
    u8 functor[24];  // +0x08
};
static_assert(sizeof(BoostFn) == 0x20);

inline void DestroyBoostFn(BoostFn* f) {
    u64 v = f->vt;
    if (v != 0 && (v & 1) == 0) {
        using Mgr = void (*)(void*, void*, int);
        Mgr m = *reinterpret_cast<Mgr*>(v & ~static_cast<u64>(1));
        if (m != nullptr) m(f->functor, f->functor, 2);
    }
}

// boost::signals2 slot: tracked-object vector (3 qwords) + boost::function.
struct Slot {
    void* tracked[3];  // +0x00
    BoostFn fn;        // +0x18
};
static_assert(offsetof(Slot, fn) == 0x18);

struct Connection {    // weak_ptr<connection_body_base>
    void* px;
    void* pn;
};

struct VariantPad {
    Variant* v;
    bool armed = true;
    ~VariantPad() {
        if (armed) sub_140622750(v);
    }
};

struct BoostFnPad {
    BoostFn* f;
    bool armed = true;
    ~BoostFnPad() {
        if (armed) DestroyBoostFn(f);
    }
};

// Before slot::track completes the pads destroy the function and the tracked
// vector separately; afterwards the full slot destructor runs.
struct SlotPad {
    Slot* s;
    void (*full_dtor)(void*);
    int state = 1;  // 1: partial, 2: full, 0: disarmed
    ~SlotPad() {
        if (state == 1) {
            DestroyBoostFn(&s->fn);
            sub_140078310(s);
        } else if (state == 2) {
            full_dtor(s);
        }
    }
};

inline void InitTempVariant(Variant& v, i32 type) {
    v.str.ptr = v.str.buf;
    v.str.buf[0] = 0;
    v.str.length = 0;
    v.sig = nullptr;
    v.type = type;
}

inline void SignalChanged(char* var) {
    void* sig = GB_FIELD(void*, var, 0x40);
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 8), var);
}

// &db->GetVar(name)->GetVector2()  (pos2d / size2d)
inline char* GetVarVec2(void* db, const char* name) {
    CxxString s;
    u8 alloc;
    sub_140075c40(&s, name, &alloc);
    char* v;
    {
        StringPad pad{&s};
        v = static_cast<char*>(sub_1405cfad0(db, &s));
        if (GB_FIELD(i32, v, 0) == 0) {
            GB_FIELD(i32, v, 0) = 3;
            GB_FIELD(u64, v, 0x10) = 0;
            SignalChanged(v);
        }
        pad.armed = false;
    }
    DisposeInline(s);
    return v + 0x10;
}

// &db->GetVarWithDefault(name, def)->GetFloat()/GetUINT32() (dword types 1/5).
inline char* GetVarWithDefaultDword(void* db, const char* name, i32 type, u32 value) {
    Variant def;
    InitTempVariant(def, type);
    std::memcpy(def.var, &value, 4);
    VariantPad defPad{&def};
    CxxString s;
    u8 alloc;
    sub_140075c40(&s, name, &alloc);
    char* v;
    {
        StringPad pad{&s};
        v = static_cast<char*>(sub_1405cf700(db, &s, &def));
        if (GB_FIELD(i32, v, 0) == 0) {
            GB_FIELD(i32, v, 0) = type;
            GB_FIELD(u32, v, 0x10) = 0;
            SignalChanged(v);
        }
        pad.armed = false;
    }
    DisposeInline(s);
    defPad.armed = false;
    sub_140622750(&def);
    return v + 0x10;
}

// db->GetFunction(name)->sig_function.connect(1, boost::bind(mf, comp, _1))
inline void ConnectVariantListHandler(char* comp, void* db, const char* name, void* mf) {
    CxxString s;
    u8 alloc;
    sub_140075c40(&s, name, &alloc);
    StringPad strPad{&s};
    char* fo = static_cast<char*>(sub_1405cff00(db, &s));
    BoostFn f;
    GB_FIELD(u64, f.functor, 8) = 0;
    GB_FIELD(char*, f.functor, 16) = comp;
    GB_FIELD(void*, f.functor, 0) = mf;
    f.vt = reinterpret_cast<u64>(GB_GP(char, 0x140c371a0)) | 1;
    Slot slot;
    std::memset(&slot, 0, 0x20);
    {
        SlotPad slotPad{&slot, &sub_1400040b0};
        {
            BoostFnPad fPad{&f};
            sub_1400ab140(&f, &slot.fn);
            fPad.armed = false;
        }
        DestroyBoostFn(&f);
        sub_140001b10(&slot, comp + 8);
        slotPad.state = 2;
        int group = 1;
        Connection conn;
        sub_140097750(&conn, GB_FIELD(void*, fo, 0x18), &group, &slot);
        if (conn.pn != nullptr) sub_140001ae0(conn.pn);
        slotPad.state = 0;
    }
    sub_1400040b0(&slot);
    strPad.armed = false;
    DisposeInline(s);
}

}  // namespace

// 0x1403a87b0
void ScrollBarRenderComponent_OnAdd(char* comp, char* ent) {
    GB_FIELD(char*, comp, 0x38) = ent;  // EntityComponent::OnAdd
    void* db = ent + 0x78;

    GB_FIELD(char*, comp, 0x98) = GetVarVec2(db, GB_GP(const char, 0x140c36ac0));  // "pos2d"
    GB_FIELD(char*, comp, 0xa0) = GetVarVec2(db, GB_GP(const char, 0x140c36ac6));  // "size2d"

    {  // GetVarWithDefault("scale2d", Variant(1.0f, 1.0f)) - result unused
        Variant def;
        InitTempVariant(def, 3);
        u64 ones = 0x3f8000003f800000ull;
        std::memcpy(def.var, &ones, 8);
        VariantPad defPad{&def};
        CxxString s;
        u8 alloc;
        sub_140075c40(&s, GB_GP(const char, 0x140c36acd), &alloc);
        {
            StringPad pad{&s};
            sub_1405cf700(db, &s, &def);
            pad.armed = false;
        }
        DisposeInline(s);
        defPad.armed = false;
        sub_140622750(&def);
    }
    GB_FIELD(char*, comp, 0xb8) =
        GetVarWithDefaultDword(db, GB_GP(const char, 0x140c36ad5), 1, 0x3e99999au);  // "alpha", 0.3f
    GB_FIELD(char*, comp, 0xc0) =
        GetVarWithDefaultDword(db, GB_GP(const char, 0x140c36adb), 5, 0x82bce0ffu);  // "color"
    GB_FIELD(char*, comp, 0xc8) =
        GetVarWithDefaultDword(db, GB_GP(const char, 0x140c36ae1), 5, 0xffffffffu);  // "colorMod"

    ConnectVariantListHandler(comp, db, GB_GP(const char, 0x140c36aea), GB_GP(void, 0x14039ff00));  // OnUpdate
    ConnectVariantListHandler(comp, db, GB_GP(const char, 0x140c36af3), GB_GP(void, 0x1403a0550));  // OnRender
    ConnectVariantListHandler(comp, db, GB_GP(const char, 0x140c36afc), GB_GP(void, 0x1403a0480));  // OnOverStart
    ConnectVariantListHandler(comp, db, GB_GP(const char, 0x140c36b08), GB_GP(void, 0x1403a04a0));  // OnOverEnd

    void* own = comp + 0x40;
    {  // GetVar("fileName")->GetSigOnChanged()->connect(bind(&OnFileNameChanged, this, _1))
        CxxString s;
        u8 alloc;
        sub_140075c40(&s, GB_GP(const char, 0x140c36b12), &alloc);
        StringPad strPad{&s};
        void* var = sub_1405cfad0(own, &s);
        char* sig = static_cast<char*>(sub_140623680(var));
        BoostFn f;
        GB_FIELD(void*, f.functor, 0) = GB_GP(void, 0x1403a04c0);
        GB_FIELD(char*, f.functor, 16) = comp;
        GB_FIELD(u64, f.functor, 8) = 0;
        f.vt = reinterpret_cast<u64>(GB_GP(char, 0x140c371b0)) | 1;
        Slot slot;
        std::memset(&slot, 0, 0x20);
        {
            SlotPad slotPad{&slot, &sub_1400f9330};
            {
                BoostFnPad fPad{&f};
                sub_14010e220(&f, &slot.fn);
                fPad.armed = false;
            }
            DestroyBoostFn(&f);
            sub_140001b10(&slot, comp + 8);
            slotPad.state = 2;
            Connection conn;
            sub_14010eac0(&conn, GB_FIELD(void*, sig, 8), &slot);
            if (conn.pn != nullptr) sub_140001ae0(conn.pn);
            slotPad.state = 0;
        }
        sub_1400f9330(&slot);
        strPad.armed = false;
        DisposeInline(s);
    }
    {  // GetVar("fileName")->Set("interface/scroll_bar_caps.rttex")
        CxxString name;
        u8 alloc;
        sub_140075c40(&name, GB_GP(const char, 0x140c36b12), &alloc);
        StringPad namePad{&name};
        void* var = sub_1405cfad0(own, &name);
        CxxString val;
        u8 alloc2;
        sub_140075c40(&val, GB_GP(const char, 0x140c36b20), &alloc2);
        {
            StringPad valPad{&val};
            sub_140627e00(var, &val);
            valPad.armed = false;
        }
        DisposeInline(val);
        namePad.armed = false;
        DisposeInline(name);
    }

    char* scroll;
    {
        CxxString s;
        u8 alloc;
        sub_140075c40(&s, GB_GP(const char, 0x140c36b40), &alloc);  // "Scroll"
        {
            StringPad pad{&s};
            scroll = static_cast<char*>(sub_1405e98f0(ent, &s));
            pad.armed = false;
        }
        DisposeInline(s);
    }
    GB_FIELD(u8, comp, 0xd8) = scroll != nullptr;
    void* src = scroll != nullptr ? static_cast<void*>(scroll + 0x40) : db;
    {
        CxxString s;
        u8 alloc;
        sub_140075c40(&s, GB_GP(const char, 0x140c36b47), &alloc);  // "boundsRect"
        char* v;
        {
            StringPad pad{&s};
            v = static_cast<char*>(sub_1405cfad0(src, &s));
            if (GB_FIELD(i32, v, 0) == 0) {
                GB_FIELD(i32, v, 0) = 8;
                std::memset(v + 0x10, 0, 16);
                SignalChanged(v);
            }
            pad.armed = false;
        }
        GB_FIELD(char*, comp, 0xb0) = v + 0x10;
        sub_140acf650(&s);
    }
    {
        CxxString s;
        u8 alloc;
        sub_140075c40(&s, GB_GP(const char, 0x140c36b52), &alloc);  // "progress2d"
        StringPad pad{&s};
        char* v = static_cast<char*>(sub_1405cfad0(src, &s));
        if (GB_FIELD(i32, v, 0) == 0) {
            GB_FIELD(i32, v, 0) = 3;
            GB_FIELD(u64, v, 0x10) = 0;
            SignalChanged(v);
        }
        GB_FIELD(char*, comp, 0xa8) = v + 0x10;
        pad.armed = false;
        sub_140acf650(&s);
    }
}

// ---------------------------------------------------------------------------
// 0x1403a6a90  store screen: apply the controller state (layout) produced by
// sub_140691ec0.  `self` is the screen object (owner + 0xb578), `st` the
// ControllerState (nullptr when nothing new).  st+0xb0 selects the custom
// layout path (object at self+0x1c0); otherwise the native Lua store
// entities ("LuaStoreContainer", "StoreMenu", items, Buy/Back/Prev/Next) are
// rebuilt.  Invalid layouts throw (caught by 0x1403abf30).
namespace {

using gt::inventory::Vec2f;

struct VecRaw {
    char* b;
    char* e;
    char* c;
};

struct Elem48 {          // vector<...> element, 0x48 bytes
    CxxString a;         // +0x00
    CxxString b;         // +0x20
    i32 n;               // +0x40
};
static_assert(offsetof(Elem48, b) == 0x20 && offsetof(Elem48, n) == 0x40);

struct Elem80 {          // 0x80 bytes
    u64 idx;             // +0x00
    CxxString a;         // +0x08
    CxxString b;         // +0x28
    CxxString c;         // +0x48
    i32 v68;             // +0x68
    i64 v70;             // +0x70
    i32 v78;             // +0x78
};
static_assert(offsetof(Elem80, c) == 0x48 && offsetof(Elem80, v68) == 0x68 &&
              offsetof(Elem80, v70) == 0x70 && offsetof(Elem80, v78) == 0x78);

struct Elem70 {          // 0x70 bytes
    CxxString a;         // +0x00
    CxxString b;         // +0x20
    u64 v40;             // +0x40
    CxxString c;         // +0x48
    u8 flag;             // +0x68
};
static_assert(offsetof(Elem70, v40) == 0x40 && offsetof(Elem70, c) == 0x48 &&
              offsetof(Elem70, flag) == 0x68);

struct FnPad {           // generic landing-pad action on one object
    void (*fn)(void*);
    void* p;
    bool armed = true;
    ~FnPad() {
        if (armed) fn(p);
    }
};

struct ExcPad {          // exception object freed if its constructor throws
    void* e;
    bool armed = true;
    ~ExcPad() {
        if (armed) sub_140af2410(e);
    }
};

struct DeletePad {       // operator delete(p, size) if a constructor throws
    void* p;
    u64 size;
    bool armed = true;
    ~DeletePad() {
        if (armed) sub_140af1ff0(p, size);
    }
};

[[noreturn]] void ThrowAc6080(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExcPad pad{e};
        sub_140ac6080(e, what);
        pad.armed = false;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

[[noreturn]] void ThrowAbd5c0(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExcPad pad{e};
        sub_140abd5c0(e, what);
        pad.armed = false;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), &sub_140abd840);
}

inline void ConstructCopy(CxxString* s, const char* p, u64 n) {
    s->ptr = s->buf;
    sub_1400883a0(s, p, n);
}

// std::set<u64> header on the stack (_Rb_tree_impl).
struct RbSet {
    u64 cmp;             // +0x00 (empty comparator)
    i32 color;           // +0x08 header
    u8 unknown_c[4];
    void* parent;        // +0x10
    void* left;          // +0x18
    void* right;         // +0x20
    u64 count;           // +0x28
};
static_assert(offsetof(RbSet, parent) == 0x10 && offsetof(RbSet, count) == 0x28);

struct RbSetPad {
    RbSet* s;
    bool armed = true;
    ~RbSetPad() {
        if (armed) sub_1403a2300(s->parent);
    }
};

// Captures of the button-creation helper sub_14039b1d0.
struct ButtonCtx {
    char* screen;        // +0x00
    void* entity_ptr;    // +0x08  &unique_ptr<Entity>
    void* size_b8;       // +0x10
    void* size_b0;       // +0x18
    u64 generation;      // +0x20
};
static_assert(offsetof(ButtonCtx, generation) == 0x20);

inline Vec2f Scale2(const i32* wh, const double* d) {
    Vec2f r;
    r.x = static_cast<float>(static_cast<double>(wh[0]) * d[0]);
    r.y = static_cast<float>(static_cast<double>(wh[1]) * d[1]);
    return r;
}

inline char* FindByName(char* self) {
    char* b = GB_FIELD(char*, self, 0x310);
    char* e = GB_FIELD(char*, self, 0x318);
    for (; b != e; b += 0xc0)
        if (sub_140089620(b, self + 0x2d0)) return b;
    return nullptr;
}

// ---- path taken when st+0xb0 == 0: native Lua store entities ----
void ApplyNativeLayout(char* self, char* st) {
    if (GB_FIELD(u8, self, 0x389) != 0) {
        sub_14039d1b0(self, 0);
        return;
    }
    const double* rect18 = reinterpret_cast<const double*>(st + 0x18);
    char* items_b = GB_FIELD(char*, st, 0x98);
    char* items_e = GB_FIELD(char*, st, 0xa0);
    if (GB_FIELD(void*, st, 0) == nullptr || GB_FIELD(void*, st, 0x10) == nullptr ||
        items_e - items_b > 0x140 || !sub_140399500(rect18) ||
        !sub_140399500(reinterpret_cast<const double*>(st + 0x38)) ||
        !sub_140399500(reinterpret_cast<const double*>(st + 0x58)) ||
        !sub_140399500(reinterpret_cast<const double*>(st + 0x78)))
        ThrowAc6080(GB_GP(const char, 0x140c369a8));  // "invalid native Lua store layout"

    RbSet seen;
    seen.color = 0;
    seen.right = &seen.color;
    seen.count = 0;
    seen.parent = nullptr;
    seen.left = &seen.color;
    RbSetPad seenPad{&seen};

    const double dmax = GB_G(double, 0x140c373a0);
    const double eps = GB_G(double, 0x140c373a8);
    const double one = GB_G(double, 0x140c373b0);
    for (char* it = items_b; it != items_e; it += 0x28) {
        const double* r = reinterpret_cast<const double*>(it);
        double x0 = r[0];
        bool ok = __builtin_fabs(x0) <= dmax;
        if (ok) {
            double x1 = r[1], x2 = r[2], x3 = r[3];
            ok = __builtin_fabs(x1) <= dmax && __builtin_fabs(x2) <= dmax && __builtin_fabs(x3) <= dmax &&
                 !(x0 < 0.0) && !(x1 < 0.0) && !(x2 < eps) && !(x3 < eps) && !(one < x2) &&
                 !(one < x3) && !(one - x2 < x0) && !(one - x3 < x1);
            if (ok) {
                u64 idx = GB_FIELD(u64, it, 0x20);
                u64 count = static_cast<u64>((GB_FIELD(i64, self, 0x318) - GB_FIELD(i64, self, 0x310)) >> 6) *
                            0xaaaaaaaaaaaaaaabull;
                ok = idx != 0 && !(count < idx);
                if (ok) {
                    u8 res[16];
                    sub_1403a24b0(res, &seen, reinterpret_cast<const u64*>(it + 0x20));
                    ok = res[8] != 0;
                }
            }
        }
        if (!ok) ThrowAc6080(GB_GP(const char, 0x140c369c8));  // "invalid native Lua store catalogue index"
    }

    i32 w = *GB_G(i32*, 0x140d099a0);
    i32 h = *GB_G(i32*, 0x140d099b0);
    if (w <= 0 || h <= 0) {
        sub_14039d1b0(self, 0);
        return;  // seenPad erases the set
    }
    int sameKey;
    if (GB_FIELD(void*, self, 0x178) == nullptr) {
        sameKey = 0;
    } else {
        void* prevKey = GB_FIELD(void*, self, 0x1a0);
        void* key = GB_FIELD(void*, st, 0);
        if (GB_FIELD(void*, self, 0x198) == GB_FIELD(void*, st, 0x10) && key == prevKey &&
            GB_FIELD(i32, self, 0x1b0) == w && GB_FIELD(i32, self, 0x1b4) == h)
            return;  // unchanged
        sameKey = key == prevKey;
    }
    sub_14039d1b0(self, sameKey);

    u64 gen = GB_FIELD(u64, self, 0x1a8) + 1;
    GB_FIELD(u64, self, 0x1a8) = gen;
    i32 whB8[2] = {w, h};
    i32 whB0[2] = {w, h};

    void* root = nullptr;  // unique_ptr<Entity> (stack 0xa8)
    {
        char* ent = static_cast<char*>(sub_140af2030(0xf8));
        CxxString s;
        u8 alloc;
        {
            DeletePad del{ent, 0xf8};
            sub_140075c40(&s, GB_GP(const char, 0x140c369f1), &alloc);  // "LuaStoreContainer"
            {
                StringPad sp{&s};
                sub_1405ea620(ent, &s);
                sp.armed = false;
            }
            del.armed = false;
        }
        root = ent;
        sub_140acf650(&s);
    }
    FnPad rootPad{&sub_14007d7e0, &root};

    Vec2f v100;
    Vec2f v120;
    {
        sub_1405c3f50(&v120);
        GB_FIELD(u64, &v100, 0) = 0;
        char* darken = static_cast<char*>(sub_1405f7010(root, &v100, &v120, 0x28));
        CxxString s;
        u8 alloc;
        sub_140075c40(&s, GB_GP(const char, 0x140c36a03), &alloc);  // "Darken"
        {
            StringPad sp{&s};
            sub_140ad2440(darken + 0x28, &s);
            sp.armed = false;
        }
        sub_140acf650(&s);
    }
    {
        v100 = Scale2(whB0, reinterpret_cast<const double*>(st + 0x28));
        v120 = Scale2(whB8, reinterpret_cast<const double*>(st + 0x18));
        char* menu = static_cast<char*>(sub_1405f7010(root, &v120, &v100, 0x9f7d27d2u));
        CxxString s;
        u8 alloc;
        sub_140075c40(&s, GB_GP(const char, 0x140c36a0a), &alloc);  // "StoreMenu"
        {
            StringPad sp{&s};
            sub_140ad2440(menu + 0x28, &s);
            sp.armed = false;
        }
        sub_140acf650(&s);
        sub_140396960(menu, GB_GP(const char, 0x140c36a14));  // "game/gui_box_white.rttex"
    }
    {
        v100 = Scale2(whB0, reinterpret_cast<const double*>(st + 0x48));
        v120 = Scale2(whB8, reinterpret_cast<const double*>(st + 0x38));
        void* box = sub_1405f7010(root, &v120, &v100, 0x9f7d27d2u);
        sub_140396960(box, GB_GP(const char, 0x140c36a14));
    }

    CxxString desc;  // stack 0xc0
    ConstructCopy(&desc, GB_FIELD(const char*, self, 0x328), GB_FIELD(u64, self, 0x330));
    StringPad descPad{&desc};
    {
        char* found = FindByName(self);
        if (found != nullptr) sub_140ad2440(&desc, found + 0x60);
    }
    void* textEnt;
    Vec2f vE0;
    {
        CxxString text;  // stack 0x100
        ConstructCopy(&text, desc.ptr, desc.length);
        StringPad textPad{&text};
        vE0 = Scale2(whB0, reinterpret_cast<const double*>(st + 0x48));
        float y = static_cast<float>(static_cast<double>(whB8[1]) * GB_FIELD(double, st, 0x40));
        float x = static_cast<float>(static_cast<double>(whB8[0]) * GB_FIELD(double, st, 0x38));
        CxxString name;
        u8 alloc;
        sub_140075c40(&name, GB_GP(const char, 0x140c36a2d), &alloc);  // "DescriptionText"
        {
            StringPad namePad{&name};
            textEnt = sub_1405f7e30(root, &name, x, y, &vE0, &text);
            namePad.armed = false;
        }
        sub_140acf650(&name);
        textPad.armed = false;
        sub_140acf650(&text);
    }
    sub_1403a5250(root);

    void* items;
    {
        void* parent = root;
        char* ent = static_cast<char*>(sub_140af2030(0xf8));
        CxxString s;
        u8 alloc;
        {
            DeletePad del{ent, 0xf8};
            sub_140075c40(&s, GB_GP(const char, 0x140c36a3d), &alloc);  // "LuaStoreItems"
            {
                StringPad sp{&s};
                sub_1405ea620(ent, &s);
                del.armed = false;
                items = sub_1405e9280(parent, ent);
                sp.armed = false;
            }
        }
        sub_140acf650(&s);
    }

    const float k08 = GB_G(float, 0x140c373b8);
    const float k20 = GB_G(float, 0x140c373bc);
    const float k04 = GB_G(float, 0x140c373c0);
    const float k25 = GB_G(float, 0x140c373c4);
    for (char* it = GB_FIELD(char*, st, 0x98), *itEnd = GB_FIELD(char*, st, 0xa0); it != itEnd; it += 0x28) {
        Vec2f card;
        GB_FIELD(u64, &card, 0) = 0x4300000044014000ull;
        GB_FIELD(u64, &vE0, 0) = 0;
        u64 idx = GB_FIELD(u64, it, 0x20);
        char* item = static_cast<char*>(sub_1403995d0(
            self, items, GB_FIELD(char*, self, 0x310) + ((idx * 3 - 3) << 6), &vE0, &card, 1));
        if (item == nullptr)
            ThrowAbd5c0(GB_GP(const char, 0x140c36a50));  // "existing store texture could not be loaded"
        const double* r = reinterpret_cast<const double*>(it);
        Vec2f p = Scale2(whB8, r);
        sub_1405fab70(item, &p);
        Vec2f sz = Scale2(whB0, r + 2);
        sub_1405f5e80(item, &sz);
        void* gem;
        {
            CxxString s;
            sub_140075c40(&s, GB_GP(const char, 0x140c36a7b), &v100);  // "gemoverlay"
            StringPad sp{&s};
            gem = sub_1405e9310(item, &s);
            sp.armed = false;
            sub_140acf650(&s);
        }
        if (gem == nullptr) continue;
        Vec2f s2 = Scale2(whB0, r + 2);
        float sy = s2.y;
        float k = k08 * sy;
        Vec2f gp;
        gp.x = s2.x - k;
        gp.y = s2.y - k;
        Vec2f tmp = gp;
        sub_1405fab70(gem, &tmp);
        Vec2f off;
        off.x = 0.0f;
        off.y = k20 * sy;
        sub_1405f5c50(gem, &off, 1, 0);
        void* text;
        {
            CxxString s;
            sub_140075c40(&s, GB_GP(const char, 0x140c36a86), &v100);  // "text"
            StringPad sp{&s};
            text = sub_1405e9310(item, &s);
            sp.armed = false;
            sub_140acf650(&s);
        }
        if (text == nullptr) continue;
        float a = gp.x;
        float ty = gp.y - k04 * sy;
        float m = k25 * k;
        Vec2f gsz;
        sub_1405fa930(&gsz, gem);
        Vec2f tp;
        tp.y = ty;
        tp.x = a - (m + gsz.x);
        sub_1405fab70(text, &tp);
    }

    ButtonCtx ctx;
    ctx.screen = self;
    ctx.entity_ptr = &root;
    ctx.size_b8 = whB8;
    ctx.size_b0 = whB0;
    ctx.generation = gen;
    sub_14039b1d0(&ctx, GB_GP(const char, 0x140c36a8b), GB_GP(const char, 0x140c36a8b),  // "Buy"
                  st + 0x58, 0);
    sub_14039b1d0(&ctx, GB_GP(const char, 0x140c36a8f), GB_GP(const char, 0x140c36a8f),  // "Back"
                  st + 0x78, 0);
    if (GB_FIELD(i64, self, 0x318) - GB_FIELD(i64, self, 0x310) > 0x600) {
        double x = GB_FIELD(double, st, 0x28);
        double t = GB_G(double, 0x140c373c8) * x;
        double right = x + GB_FIELD(double, st, 0x18);
        double c13 = GB_G(double, 0x140c373d0);
        double a = t < c13 ? t : c13;
        double u = GB_G(double, 0x140c373d8) * GB_FIELD(double, st, 0x30);
        double c055 = GB_G(double, 0x140c373e0);
        double b = u < c055 ? u : c055;
        double nextRect[4] = {right - a, GB_FIELD(double, st, 0x20), a, b};
        double prevRect[4] = {right - (a + a), GB_FIELD(double, st, 0x20), a, b};
        sub_14039b1d0(&ctx, GB_GP(const char, 0x140c36a9d), GB_GP(const char, 0x140c36a94),  // Previous
                      prevRect, -1);
        sub_14039b1d0(&ctx, GB_GP(const char, 0x140c36ab3), GB_GP(const char, 0x140c36aae),  // Next
                      nextRect, 1);
    }

    void* owned = root;
    root = nullptr;
    sub_14008aa10(self + 0x178, owned);
    GB_FIELD(void*, self, 0x180) = items;
    GB_FIELD(void*, self, 0x188) = textEnt;
    GB_FIELD(void*, self, 0x198) = GB_FIELD(void*, st, 0x10);
    GB_FIELD(i32, self, 0x1b0) = w;
    GB_FIELD(i32, self, 0x1b4) = h;
    GB_FIELD(void*, self, 0x1a0) = GB_FIELD(void*, st, 0);
    {
        char* found = FindByName(self);
        if (found != nullptr && GB_FIELD(i32, found, 0x88) != 0) {
            void* e = sub_1405e9310(items, found);
            if (e != nullptr) sub_140396de0(self, e);
        }
    }
    descPad.armed = false;
    sub_140acf650(&desc);
    rootPad.armed = false;
    sub_14007d7e0(&root);
    seenPad.armed = false;
    sub_1403a2300(seen.parent);
}

inline void VecPush48(VecRaw* v, Elem48* t) {
    if (v->e == v->c) {
        sub_1403a25e0(v, t);
    } else {
        char* d = v->e;
        sub_140ad27c0(d, &t->a);
        sub_140ad27c0(d + 0x20, &t->b);
        GB_FIELD(i32, d, 0x40) = t->n;
        v->e = d + 0x48;
    }
}

// ---- path taken when st+0xb0 != 0: custom layout object at self+0x1c0 ----
void ApplyCustomLayout(char* self, char* st) {
    if (GB_FIELD(u8, self, 0x389) == 0 || GB_FIELD(void*, self, 0x120) == nullptr) return;
    if (GB_FIELD(void*, self, 0x1c0) != nullptr) {
        char* cur = GB_FIELD(char*, self, 0x1c8);
        if (cur != nullptr && GB_FIELD(void*, cur, 0x10) == GB_FIELD(void*, st, 0x10) &&
            GB_FIELD(void*, cur, 0) == GB_FIELD(void*, st, 0) &&
            GB_FIELD(void*, cur, 8) == GB_FIELD(void*, st, 8) && sub_140089620(cur + 0xb8, st + 0xb8))
            return;
    }

    VecRaw va{nullptr, nullptr, nullptr};  // stack 0x120
    VecRaw vb{nullptr, nullptr, nullptr};  // stack 0x100
    FnPad vaPad{&sub_14009e4f0, &va};
    FnPad vbPad{&sub_14009e580, &vb};

    for (char* p = GB_FIELD(char*, self, 0x390), *pe = GB_FIELD(char*, self, 0x398); p != pe; p += 0x48) {
        Elem48 t;
        ConstructCopy(&t.a, GB_FIELD(const char*, p, 0), GB_FIELD(u64, p, 8));
        StringPad aPad{&t.a};
        ConstructCopy(&t.b, GB_FIELD(const char*, p, 0x20), GB_FIELD(u64, p, 0x28));
        StringPad bPad{&t.b};
        t.n = GB_FIELD(i32, p, 0x40) - 1;
        VecPush48(&va, &t);
        bPad.armed = false;
        sub_140acf650(&t.b);
        aPad.armed = false;
        sub_140acf650(&t.a);
    }

    char* begin = GB_FIELD(char*, self, 0x310);
    if (begin != GB_FIELD(char*, self, 0x318)) {
        u64 i = 0;
        do {
            char* e = begin + i * 0xc0;
            ++i;
            Elem80 t;
            t.idx = i;
            ConstructCopy(&t.a, GB_FIELD(const char*, e, 0x98), GB_FIELD(u64, e, 0xa0));
            StringPad aPad{&t.a};
            ConstructCopy(&t.b, GB_FIELD(const char*, e, 0x20), GB_FIELD(u64, e, 0x28));
            StringPad bPad{&t.b};
            ConstructCopy(&t.c, GB_FIELD(const char*, e, 0x60), GB_FIELD(u64, e, 0x68));
            StringPad cPad{&t.c};
            t.v68 = GB_FIELD(i32, e, 0x8c);
            t.v70 = GB_FIELD(i32, e, 0x88);
            t.v78 = GB_FIELD(i32, e, 0x90);
            if (vb.e == vb.c) {
                sub_1403a2dd0(&vb, &t);
            } else {
                char* d = vb.e;
                GB_FIELD(u64, d, 0) = t.idx;
                sub_140ad27c0(d + 0x08, &t.a);
                sub_140ad27c0(d + 0x28, &t.b);
                sub_140ad27c0(d + 0x48, &t.c);
                GB_FIELD(i32, d, 0x68) = t.v68;
                GB_FIELD(i64, d, 0x70) = t.v70;
                GB_FIELD(i32, d, 0x78) = t.v78;
                vb.e = d + 0x80;
            }
            cPad.armed = false;
            bPad.armed = false;
            aPad.armed = false;
            DisposeInline(t.c);
            DisposeInline(t.b);
            DisposeInline(t.a);
            begin = GB_FIELD(char*, self, 0x310);
        } while (i < static_cast<u64>((GB_FIELD(char*, self, 0x318) - begin) >> 6) * 0xaaaaaaaaaaaaaaabull);
    }

    VecRaw vc{nullptr, nullptr, nullptr};  // stack 0xe0
    FnPad vcPad{&sub_14009e620, &vc};
    {
        char* src = GB_FIELD(char*, st, 0x128);
        char* srcEnd = GB_FIELD(char*, st, 0x130);
        i64 bytes = srcEnd - src;
        if (bytes != 0) {
            u64 n = static_cast<u64>(bytes >> 3) * 0xf286bca1af286bd0ull;
            char* p = static_cast<char*>(sub_140af2030(n));
            vc.b = p;
            vc.e = p;
            vc.c = p + n;
        }
        for (; src != srcEnd; src += 0x98) {
            Elem70 t;
            ConstructCopy(&t.a, GB_FIELD(const char*, src, 0), GB_FIELD(u64, src, 8));
            StringPad aPad{&t.a};
            ConstructCopy(&t.b, GB_FIELD(const char*, src, 0x20), GB_FIELD(u64, src, 0x28));
            StringPad bPad{&t.b};
            t.v40 = GB_FIELD(u64, src, 0x50);
            ConstructCopy(&t.c, GB_FIELD(const char*, src, 0x58), GB_FIELD(u64, src, 0x60));
            StringPad cPad{&t.c};
            t.flag = GB_FIELD(u64, src, 0x80) != 0;
            if (vc.e == vc.c) {
                sub_1403a3950(&vc, &t);
            } else {
                char* d = vc.e;
                sub_140ad27c0(d, &t.a);
                sub_140ad27c0(d + 0x20, &t.b);
                GB_FIELD(u64, d, 0x40) = t.v40;
                sub_140ad27c0(d + 0x48, &t.c);
                GB_FIELD(u8, d, 0x68) = t.flag;
                vc.e = d + 0x70;
            }
            cPad.armed = false;
            sub_140acf650(&t.c);
            bPad.armed = false;
            sub_140acf650(&t.b);
            aPad.armed = false;
            sub_140acf650(&t.a);
        }
    }

    char* obj = GB_FIELD(char*, self, 0x1c0);
    bool reuse = false;
    if (obj != nullptr) {
        char* cur = GB_FIELD(char*, self, 0x1c8);
        reuse = cur != nullptr && GB_FIELD(void*, cur, 0) == GB_FIELD(void*, st, 0) &&
                sub_140089620(cur + 0xb8, st + 0xb8);
    }
    if (!reuse) {
        obj = static_cast<char*>(sub_140af2030(0x1c0));
        GB_FIELD(u64, obj, 0xa0) = 0;
        std::memset(obj, 0, 0xa0);
        std::memset(obj + 0xa8, 0, 0x40);
        {
            struct ObjPad {
                char* o;
                bool armed = true;
                ~ObjPad() {
                    if (!armed) return;
                    char* v = GB_FIELD(char*, o, 0x80);
                    if (v != nullptr) sub_140af1ff0(v, static_cast<u64>(GB_FIELD(char*, o, 0x90) - v));
                    v = GB_FIELD(char*, o, 0x68);
                    if (v != nullptr) sub_140af1ff0(v, static_cast<u64>(GB_FIELD(char*, o, 0x78) - v));
                    sub_14009e620(o + 0x50);
                    sub_14009e580(o + 0x38);
                    sub_14009e4f0(o + 0x20);
                    sub_140af1ff0(o, 0x1c0);
                }
            } pad{obj};
            sub_1403a2190(obj + 0x98, 0);
            pad.armed = false;
        }
        std::memcpy(obj + 0x128, GB_GP(const u8, 0x140c37370), 16);  // {1024.0, 600.0}
        double m1 = GB_G(double, 0x140c37380);                       // -1.0
        GB_FIELD(u8, obj, 0xf8) = 0;
        GB_FIELD(char*, obj, 0xe8) = obj + 0xf8;
        char* old = GB_FIELD(char*, self, 0x1c0);
        GB_FIELD(char*, obj, 0x108) = obj + 0x118;
        GB_FIELD(u64, obj, 0xf0) = 0;
        std::memcpy(obj + 0x118, "SHOP", 5);
        GB_FIELD(u64, obj, 0x110) = 4;
        GB_FIELD(u64, obj, 0x198) = 0;
        GB_FIELD(u64, obj, 0x1a0) = 0x10400000003ull;
        GB_FIELD(u32, obj, 0x1a8) = 0x100;
        GB_FIELD(u8, obj, 0x1ac) = 0;
        GB_FIELD(u32, obj, 0x1b0) = 0;
        GB_FIELD(u64, obj, 0x1b8) = 0;
        GB_FIELD(char*, self, 0x1c0) = obj;
        std::memset(obj + 0x138, 0, 0x20);
        GB_FIELD(double, obj, 0x158) = m1;
        GB_FIELD(double, obj, 0x160) = m1;
        std::memset(obj + 0x168, 0, 0x30);
        if (old != nullptr) {
            sub_14008b530(old);
            sub_140af1ff0(old, 0x1c0);
            obj = GB_FIELD(char*, self, 0x1c0);
        }
    }

    i32 style = GB_FIELD(i32, st, 0x140);
    i32 size = GB_FIELD(i32, st, 0x144);
    if (static_cast<u32>(style - 1) > 3 || static_cast<u32>(size - 0x50) > 0x2d0)
        ThrowAc6080(GB_GP(const char, 0x140c36985));  // "custom store style invalid"
    char* tgt = obj;
    if (style != GB_FIELD(i32, obj, 0x1a0)) {
        GB_FIELD(i32, obj, 0x1a0) = style;
        GB_FIELD(std::uint16_t, obj, 0x1aa) = 0;
        GB_FIELD(u64, obj, 0x188) = 0;
        std::memset(obj + 0x1b0, 0, 16);
        double d = sub_1408f2a30(obj);
        double* pp = reinterpret_cast<double*>(obj + 0x140);
        double p0 = pp[0], p1 = pp[1];
        tgt = GB_FIELD(char*, self, 0x1c0);
        double m0 = p0 < d ? p0 : d;
        double m1 = p1 < d ? p1 : d;
        pp[0] = m0 > 0.0 ? m0 : 0.0;
        pp[1] = m1 > 0.0 ? m1 : 0.0;
    }
    GB_FIELD(i32, obj, 0x1a4) = size;
    {
        CxxString title;
        title.ptr = title.buf;
        u64 n = GB_FIELD(u64, self, 0x370);
        if (n == 0) {
            const char* shop = GB_GP(const char, 0x140c369a0);  // "SHOP"
            sub_140088440(&title, shop, shop + 4, 0);
        } else {
            sub_1400883a0(&title, GB_FIELD(const char*, self, 0x368), n);
        }
        sub_140ad2440(tgt + 0x108, &title);
        DisposeInline(title);
    }
    sub_1408f2b20(GB_FIELD(void*, self, 0x1c0), GB_FIELD(u64, self, 0x190), &va, &vb);
    {
        float fh = static_cast<float>(*GB_G(i32*, 0x140d099b0));
        float fw = static_cast<float>(*GB_G(i32*, 0x140d099a0));
        sub_1408f3830(GB_FIELD(void*, self, 0x1c0), static_cast<double>(fw), static_cast<double>(fh));
    }
    {
        VecRaw moved = vc;
        sub_1408f35d0(GB_FIELD(void*, self, 0x1c0), &moved);
        sub_14009e620(&moved);
    }
    vc = VecRaw{nullptr, nullptr, nullptr};
    {
        char* blk = static_cast<char*>(sub_140af2030(0x168));
        GB_FIELD(u64, blk, 8) = 0x100000001ull;
        GB_FIELD(void*, blk, 0) = GB_GP(void, 0x140c37240);  // _Sp_counted_ptr_inplace vtable
        {
            DeletePad del{blk, 0x168};
            sub_1403a4b10(blk + 0x10, st);
            del.armed = false;
        }
        void* oldCtrl = GB_FIELD(void*, self, 0x1d0);
        GB_FIELD(char*, self, 0x1c8) = blk + 0x10;
        GB_FIELD(char*, self, 0x1d0) = blk;
        if (oldCtrl != nullptr) sub_1400057b0(oldCtrl);
    }
    GB_FIELD(u64, self, 0x1e0) = 0;
    vcPad.armed = false;
    sub_14009e620(&vc);
    vbPad.armed = false;
    sub_14009e580(&vb);
    vaPad.armed = false;
    sub_14009e4f0(&va);
}

}  // namespace

// 0x1403a6a90
void StoreScreen_ApplyLayout(char* self, char* st) {
    if (GB_FIELD(u8, self, 0x3c0) != 0) {
        if (GB_FIELD(void*, self, 0x1c0) != nullptr) return;
    } else if (st != nullptr && GB_FIELD(void*, self, 0x170) != nullptr &&
               GB_FIELD(void*, st, 8) == GB_FIELD(void*, self, 0x190)) {
        if (GB_FIELD(u8, st, 0xb0) != 0)
            ApplyCustomLayout(self, st);
        else
            ApplyNativeLayout(self, st);
        return;
    }
    sub_14039d1b0(self, 0);
}

// ---------------------------------------------------------------------------
// 0x1403a9e20  process the store actions queued by the screen (+0xb578):
// a vector of 0x70-byte records {u32 type; string arg @+8; ...; i32 @+0x68}.
namespace {

struct Rec70 {           // {string, string, string, 4 dwords}
    CxxString s0;        // +0x00
    CxxString s1;        // +0x20
    CxxString s2;        // +0x40
    i32 v[4];            // +0x60
};
static_assert(sizeof(Rec70) == 0x70 && offsetof(Rec70, v) == 0x60);

inline void DestroyRec70Inline(char* p) {
    DisposeInline(GB_FIELD(CxxString, p, 0x40));
    DisposeInline(GB_FIELD(CxxString, p, 0x20));
    DisposeInline(GB_FIELD(CxxString, p, 0x00));
}

inline void CopyRec70(char* d, const char* s) {
    ConstructCopy(&GB_FIELD(CxxString, d, 0x00), GB_FIELD(const char*, s, 0x00), GB_FIELD(u64, s, 0x08));
    ConstructCopy(&GB_FIELD(CxxString, d, 0x20), GB_FIELD(const char*, s, 0x20), GB_FIELD(u64, s, 0x28));
    ConstructCopy(&GB_FIELD(CxxString, d, 0x40), GB_FIELD(const char*, s, 0x40), GB_FIELD(u64, s, 0x48));
    std::memcpy(d + 0x60, s + 0x60, 16);
}

// Range of Rec70 being built; on unwinding destroys what was completed and
// frees the storage (when given).
struct Rec70RangePad {
    char* b;
    char* e;
    u64 storage;  // 0: not owned
    bool armed = true;
    ~Rec70RangePad() {
        if (!armed) return;
        for (char* p = b; p != e; p += 0x70) sub_140acf650(p + 0x40), sub_140acf650(p + 0x20), sub_140acf650(p);
        if (storage != 0 && b != nullptr) sub_140af1ff0(b, storage);
    }
};

// Copies [src, srcEnd) into new storage and hands it to sub_1403a4720.
inline void PublishRecords(void* dst, const char* src, const char* srcEnd, u64 bytes) {
    char* b = bytes != 0 ? static_cast<char*>(sub_140af2030(bytes)) : nullptr;
    char* e = b;
    {
        Rec70RangePad pad{b, b, bytes};
        for (const char* s = src; s != srcEnd; s += 0x70) {
            CopyRec70(e, s);
            e += 0x70;
            pad.e = e;
        }
        VecRaw v{b, e, b + bytes};
        sub_1403a4720(dst, &v);
        pad.armed = false;
    }
    for (char* p = b; p != e; p += 0x70) DestroyRec70Inline(p);
    if (b != nullptr) sub_140af1ff0(b, bytes);
}

struct StdFnTemp {       // std::function (empty here) next to a name string
    u8 store[16];
    std::uint64_t (*manager)(void*, void*, int);
    void (*invoker)(void*, void*);
};

struct NameFnPad {
    CxxString* name;
    StdFnTemp* fn;
    bool armed = true;
    ~NameFnPad() {
        if (!armed) return;
        sub_140acf650(name);
        if (fn->manager != nullptr) fn->manager(fn->store, fn->store, 3);
    }
};

// boost::bind(mf, target, _1) connected to a signal<void(VariantList*)>.
template <typename ConnectFn>
inline void ConnectBound(void* mf, char* target, ConnectFn connect) {
    BoostFn f;
    GB_FIELD(void*, f.functor, 0) = mf;
    GB_FIELD(u64, f.functor, 8) = 0;
    GB_FIELD(char*, f.functor, 16) = target;
    f.vt = reinterpret_cast<u64>(GB_GP(char, 0x140c37120)) | 1;
    Slot slot;
    std::memset(&slot, 0, 0x20);
    {
        SlotPad slotPad{&slot, &sub_1400040b0};
        {
            BoostFnPad fPad{&f};
            sub_1400ab140(&f, &slot.fn);
            fPad.armed = false;
        }
        DestroyBoostFn(&f);
        sub_140001b10(&slot, target);
        slotPad.state = 2;
        connect(&slot);
        slotPad.state = 0;
    }
    sub_1400040b0(&slot);
}

void OpenPurchaseMenu(char* self, char* r) {
    i32 val = GB_FIELD(i32, r, 0x60);
    CxxString menuName;  // stack 0x130, followed by an (empty) std::function
    StdFnTemp fn;
    menuName.ptr = menuName.buf;
    std::memcpy(menuName.buf, "PurchaseMenu", 13);
    menuName.length = 12;
    fn.manager = nullptr;
    fn.invoker = nullptr;
    std::memset(fn.store, 0, 16);
    NameFnPad namePad{&menuName, &fn};

    sub_140006e40(self + 0xb998);
    {
        void* old = GB_FIELD(void*, self, 0xb980);
        GB_FIELD(void*, self, 0xb980) = nullptr;
        if (old != nullptr) {
            sub_1405f0550(old);
            sub_140af1ff0(old, 0xf8);
        }
    }
    GB_FIELD(u8, self, 0xb988) = 0;
    {
        u64 v = 0x100000000ull;
        std::memcpy(self + 0xb98c, &v, 8);
    }
    sub_140ad2440(self + 0xb960, &menuName);
    {
        char* ent = static_cast<char*>(sub_140af2030(0xf8));
        CxxString s;
        u8 alloc;
        {
            DeletePad del{ent, 0xf8};
            sub_140075c40(&s, GB_GP(const char, 0x140c36b5d), &alloc);  // "PurchaseOwner"
            {
                StringPad sp{&s};
                sub_1405ea620(ent, &s);
                sp.armed = false;
            }
            del.armed = false;
        }
        void* old = GB_FIELD(void*, self, 0xb980);
        GB_FIELD(void*, self, 0xb980) = ent;
        if (old != nullptr) {
            sub_1405f0550(old);
            sub_140af1ff0(old, 0xf8);
        }
        DisposeInline(s);
    }
    GB_FIELD(u8, self, 0xb988) = 0;

    char* app = sub_140008d50();
    char* info = sub_14062d950(app + 0x2c0);
    float fs = static_cast<float>(static_cast<i32>(GB_FIELD(std::int16_t, info, 0x12)));
    i32 h = *GB_G(i32*, 0x140d099b0);
    i32 w = *GB_G(i32*, 0x140d099a0);
    float wf = static_cast<float>(w);
    float hf = static_cast<float>(h);
    float q = hf / fs;
    float k66 = GB_G(float, 0x140c373f0);
    float scale;
    if (k66 > q)
        scale = q / k66;
    else
        scale = GB_G(float, 0x140c37278);  // 1.0f

    Vec2f origin;
    GB_FIELD(u64, &origin, 0) = 0;
    Vec2f full{wf, hf};
    char* overlay = static_cast<char*>(sub_1405f7010(GB_FIELD(void*, self, 0xb980), &origin, &full, 0xb4));
    {
        CxxString s;
        ConstructCopy(&s, GB_FIELD(const char*, self, 0xb960), GB_FIELD(u64, self, 0xb968));
        {
            StringPad sp{&s};
            sub_140ad2440(overlay + 0x28, &s);
            sp.armed = false;
        }
        DisposeInline(s);
    }
    if (fn.manager != nullptr) {
        void* arg = overlay;
        fn.invoker(fn.store, &arg);
    }

    const float k1024 = GB_G(float, 0x140c37280);
    const float k768 = GB_G(float, 0x140c37288);
    Vec2f pos;
    pos.x = static_cast<float>(static_cast<i32>(GB_G(float, 0x140c373f4) * wf)) * k1024;
    pos.y = static_cast<float>(static_cast<i32>(GB_G(float, 0x140c373f8) * hf)) / k768;
    Vec2f size;
    size.x = static_cast<float>(static_cast<i32>(GB_G(float, 0x140c373fc) * wf)) * k1024;
    size.y = static_cast<float>(static_cast<i32>(GB_G(float, 0x140c37400) * hf)) / k768;
    {
        CxxString text;
        CxxString name;
        u8 a1, a2;
        sub_140075c40(&text, GB_GP(const char, 0x140c36b6b), &a1);  // "Please wait"
        StringPad textPad{&text};
        sub_140075c40(&name, GB_GP(const char, 0x140c36b77), &a2);  // "statusMsg"
        StringPad namePad2{&name};
        sub_1405f6680(overlay, name.ptr, name.length, &pos, &size, &text, 1.0f, 0);
        namePad2.armed = false;
        DisposeInline(name);
        textPad.armed = false;
        DisposeInline(text);
    }

    // initializer_list of 6 records (stack 0x1b0..0x450)
    Rec70 init[6];
    struct InitPad {
        Rec70* r;
        int n = 0;  // constructed strings
        bool armed = true;
        ~InitPad() {
            if (!armed) return;
            for (int k = n - 1; k >= 0; --k) sub_140acf650(reinterpret_cast<char*>(&r[k / 3]) + 0x20 * (k % 3));
        }
    } initPad{init};
    auto lit = [&](int idx, int slot, u64 va) {
        u8 alloc;
        sub_140075c40(reinterpret_cast<CxxString*>(reinterpret_cast<char*>(&init[idx]) + 0x20 * slot),
                      GB_GP(const char, va), &alloc);
        ++initPad.n;
    };
    std::memset(&init[0], 0, 0x70);
    init[0].v[1] = 0x96;
    init[0].v[2] = 1;
    lit(0, 0, 0x140c36b81);  // "type"
    lit(0, 1, 0x140c36b77);  // "statusMsg"
    lit(0, 2, 0x140c36b86);  // "..."
    std::memset(&init[1], 0, 0x70);
    init[1].v[0] = 1;
    init[1].v[1] = 0x1f4;
    lit(1, 0, 0x140c36b8a);  // "fade"
    lit(1, 1, 0x140c36931);  // "PurchaseMenu"
    lit(1, 2, 0x140c36984);  // ""
    std::memset(&init[2], 0, 0x70);
    init[2].v[0] = 0x7a120;
    lit(2, 0, 0x140c3693e);  // "hotkey"
    lit(2, 1, 0x140c36b8f);  // "back"
    lit(2, 2, 0x140c36984);
    std::memset(&init[3], 0, 0x70);
    lit(3, 0, 0x140c36945);  // "disable_component"
    lit(3, 1, 0x140c36b8f);  // "back"
    lit(3, 2, 0x140c36b94);  // "Button2D"
    std::memset(&init[4], 0, 0x70);
    init[4].v[1] = 0x1f4;
    lit(4, 0, 0x140c36b8a);  // "fade"
    lit(4, 1, 0x140c36b8f);  // "back"
    lit(4, 2, 0x140c36984);
    init[4].v[2] = val;
    std::memset(&init[5], 0, 0x70);
    lit(5, 0, 0x140c36957);  // "enable_component"
    lit(5, 1, 0x140c36b8f);  // "back"
    lit(5, 2, 0x140c36b94);  // "Button2D"
    init[5].v[0] = val + 0x1f4;

    // vector copy of the 6 records
    char* all = static_cast<char*>(sub_140af2030(0x2a0));
    char* allEnd = all;
    {
        Rec70RangePad pad{all, all, 0x2a0};
        const char* s = reinterpret_cast<const char*>(init);
        for (; allEnd != all + 0x2a0; allEnd += 0x70, s += 0x70) {
            CopyRec70(allEnd, s);
            pad.e = allEnd + 0x70;
        }
        pad.armed = false;
    }
    initPad.armed = false;
    for (int k = 5; k >= 0; --k) DestroyRec70Inline(reinterpret_cast<char*>(&init[k]));
    Rec70RangePad allPad{all, allEnd, 0x2a0};

    char* sink = self + 0xb950;
    PublishRecords(sink, all, all + 0xe0, 0xe0);  // first two records

    float bx = static_cast<float>(static_cast<i32>(wf * GB_G(float, 0x140c37404))) / GB_G(float, 0x140c37408);
    float by = hf - static_cast<float>(static_cast<i32>(GB_G(float, 0x140c3740c) * hf)) / GB_G(float, 0x140c37410);
    void* btn;
    {
        CxxString label;
        CxxString name;
        u8 a1, a2;
        sub_140075c40(&label, GB_GP(const char, 0x140c36b9d), &a1);  // "Cancel"
        StringPad labelPad{&label};
        sub_140075c40(&name, GB_GP(const char, 0x140c36b8f), &a2);  // "back"
        StringPad namePad2{&name};
        btn = sub_1405f7ba0(overlay, &name, bx, by, label.ptr, label.length);
        namePad2.armed = false;
        DisposeInline(name);
        labelPad.armed = false;
        DisposeInline(label);
    }
    sub_1405f2600(btn, 1, scale);
    {
        CxxString s;
        u8 alloc;
        sub_140075c40(&s, GB_GP(const char, 0x140c36ba4), &alloc);  // "OnButtonSelected"
        StringPad sp{&s};
        char* fo = static_cast<char*>(sub_1405cff00(static_cast<char*>(btn) + 0x78, &s));
        ConnectBound(GB_GP(void, 0x1403a5390), sink, [&](Slot* slot) {
            Connection conn;
            sub_14008b3b0(&conn, GB_FIELD(void*, fo, 0x18), slot);
            if (conn.pn != nullptr) sub_140001ae0(conn.pn);
        });
        sp.armed = false;
        DisposeInline(s);
    }

    {
        u64 bytes = static_cast<u64>((all + 0x2a0) - (all + 0xe0));
        if (0x7fffffffffffffc0ull < bytes) sub_140b99a30(GB_GP(const char, 0x140c36bb8));
        PublishRecords(sink, all + 0xe0, all + 0x2a0, bytes);  // remaining four records
    }

    {
        char* app2 = sub_140008d50();
        ConnectBound(GB_GP(void, 0x1403a9790), sink, [&](Slot* slot) {
            Connection conn;
            int group = 0;
            sub_1400975d0(&conn, GB_FIELD(void*, app2, 0x10), &group, slot);
            sub_140006e40(self + 0xb998);
            sub_140001cf0(self + 0xb998, &conn);
            if (conn.pn != nullptr) sub_140001ae0(conn.pn);
        });
    }

    allPad.armed = false;
    for (char* p = all; p != allEnd; p += 0x70) DestroyRec70Inline(p);
    sub_140af1ff0(all, 0x2a0);
    namePad.armed = false;
    DisposeInline(menuName);
    if (fn.manager != nullptr) fn.manager(fn.store, fn.store, 3);
}

// Confirmation dialog of the store controller (+0xb9a8).
void ShowStoreDialog(char* self, char* r, bool buy) {
    void* dlg = self + 0xb9a8;
    CxxString gui, sF0, s110, s130, s150, s170, s190, s1b0;
    u8 alloc;
    sub_140075c40(&gui, GB_GP(const char, 0x140c36980), &alloc);  // "GUI"
    StringPad p0{&gui};
    InitEmpty(sF0);
    InitEmpty(s110);
    StringPad p1{&sF0}, p2{&s110};
    sub_140075c40(&s130, GB_GP(const char, buy ? 0x140c36c02 : 0x140c36984), &alloc);  // "`wBuy" / ""
    StringPad p3{&s130};
    sub_140075c40(&s150, GB_GP(const char, buy ? 0x140c36c08 : 0x140c36984), &alloc);  // "OnStoreBuyConfirm" / ""
    StringPad p4{&s150};
    sub_140075c40(&s170, GB_GP(const char, buy ? 0x140c36c1a : 0x140c36c2a), &alloc);  // "`wCancel" / "Continue"
    StringPad p5{&s170};
    sub_140075c40(&s190, GB_GP(const char, 0x140c36c23), &alloc);  // "cancel"
    StringPad p6{&s190};
    sub_140075c40(&s1b0, GB_GP(const char, 0x140c36984), &alloc);  // ""
    StringPad p7{&s1b0};
    sub_1403c49e0(dlg, r, &s1b0, &s190, &s170, &s150, &s130, &s110, &sF0, &gui);
    p7.armed = p6.armed = p5.armed = p4.armed = p3.armed = p2.armed = p1.armed = p0.armed = false;
    DisposeInline(s1b0);
    DisposeInline(s190);
    DisposeInline(s170);
    DisposeInline(s150);
    DisposeInline(s130);
    DisposeInline(s110);
    DisposeInline(sF0);
    DisposeInline(gui);
}

void HandleConfirm(char* self, char* r) {
    void* dlg = self + 0xb9a8;
    if (GB_FIELD(i32, r, 0x60) == 0) {
        if (sub_1403c1610(dlg, r)) return;
        if (GB_FIELD(i32, r, 0x60) == 0) {
            ShowStoreDialog(self, r, false);
            return;
        }
    }
    if (GB_FIELD(u8, self, 0xb901) != 0 && GB_FIELD(void*, self, 0xb738) != nullptr) {
        char* b = GB_FIELD(char*, self, 0xb888);
        char* e = GB_FIELD(char*, self, 0xb890);
        const char* want = GB_FIELD(const char*, self, 0xb848);
        u64 len = GB_FIELD(u64, self, 0xb850);
        for (; b != e; b += 0xc0) {
            if (GB_FIELD(u64, b, 8) == len && (len == 0 || memcmp(GB_FIELD(const char*, b, 0), want, len) == 0))
                break;
        }
        if (b != e) {
            if (sub_1403c4230(dlg, b)) return;
            if (GB_FIELD(i32, r, 0x60) == 0) {
                ShowStoreDialog(self, r, false);
                return;
            }
        }
    }
    ShowStoreDialog(self, r, true);
}

}  // namespace

// 0x1403a9e20
void StoreOwner_ProcessActions(char* self, void* actionsVec) {
    VecRaw* actions = static_cast<VecRaw*>(actionsVec);
    char* end = actions->e;
    for (char* rec = actions->b; rec != end; rec += 0x70) {
        u32 type = GB_FIELD(u32, rec, 0);
        char* r = rec + 8;
        switch (type) {
        case 0:
            if (GB_FIELD(u8, self, 0x10ea6) != 0 && GB_FIELD(i32, self, 0xe628) == 6) {
                VecRaw v;
                sub_14073e8b0(&v, 2, r);
                char* b = v.b;
                char* c = v.c;
                {
                    DeletePad del{b, static_cast<u64>(c - b), b != nullptr};
                    sub_1405bd990(self + 0xeb40, GB_FIELD(void*, self, 0xeb48), &v, 1);
                    del.armed = false;
                }
                if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(c - b));
            }
            break;
        case 2:
            HandleConfirm(self, r);
            break;
        case 3:
            OpenPurchaseMenu(self, r);
            break;
        case 4:
            if (GB_FIELD(void*, self, 0xb980) != nullptr && GB_FIELD(u8, self, 0xb988) == 0) {
                VecRaw v;
                sub_14079a8e0(&v);
                {
                    struct Pad {
                        VecRaw* v;
                        bool armed = true;
                        ~Pad() {
                            if (!armed) return;
                            for (char* p = v->b; p != v->e; p += 0x70) DestroyRec70Inline(p);
                            if (v->b != nullptr) sub_140af1ff0(v->b, static_cast<u64>(v->c - v->b));
                        }
                    } pad{&v};
                    sub_1403a4720(self + 0xb950, &v);
                    pad.armed = false;
                }
                for (char* p = v.b; p != v.e; p += 0x70) DestroyRec70Inline(p);
                if (v.b != nullptr) sub_140af1ff0(v.b, static_cast<u64>(v.c - v.b));
            }
            break;
        case 5:
            sub_14039eef0(self + 0xb578);
            break;
        case 6: {
            if (GB_FIELD(i32, self, 0xb540) == 0x1e) {
                const char* path = getenv(GB_GP(const char, 0x140c36be9));  // "GT_TEST_PAYPAL_LINK_FILE"
                if (path != nullptr) {
                    alignas(16) u8 ofs[0x2a0];
                    sub_140ac0260(ofs, path, 0x10);
                    {
                        FnPad pad{&sub_140ac0ba0, ofs};
                        sub_140aeb180(ofs, GB_FIELD(const char*, r, 0), GB_FIELD(u64, r, 8));
                        pad.armed = false;
                    }
                    sub_140ac0ba0(ofs);
                    break;
                }
            }
            CxxString url;
            ConstructCopy(&url, GB_FIELD(const char*, r, 0), GB_FIELD(u64, r, 8));
            {
                StringPad sp{&url};
                sub_140616650(&url);
                sp.armed = false;
            }
            DisposeInline(url);
            break;
        }
        default:  // 1 and > 6
            sub_1405c0d60(GB_GP(const char, 0x140c36c33), type);  // "Unattached Store operation %d"
            break;
        }
    }
}

}  // namespace gt::inventory

GB_HOOK(0x1403abf30, gt::inventory::StoreOwner_Update)
GB_HOOK(0x1403a87b0, gt::inventory::ScrollBarRenderComponent_OnAdd)
GB_HOOK(0x1403a6a90, gt::inventory::StoreScreen_ApplyLayout)
GB_HOOK(0x1403a9e20, gt::inventory::StoreOwner_ProcessActions)
