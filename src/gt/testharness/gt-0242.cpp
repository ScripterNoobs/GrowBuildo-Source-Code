// Batch gt-0242 (work/batches.json index 241): gt-app functions at
// 0x1403564b0..0x14035cae9.
//
// Translated from rebuild-asm/text/chunks/1403564b0.asm / out/cache/text.dis
// (the assembly is authoritative; Hex-Rays from ida-full/chunks/1403564b0.c
// was used as a hint only).
//
// Identified pieces:
//   * the "web link / legal prompt" owner object (fields reached through
//     GB_FIELD: +0x30 vector<{Entity*,u32}>, +0x48 vector<{Entity*,u32}>,
//     +0x60/+0x68/+0x88/+0x90 Entity pointers, +0x98 mode, +0x9c/+0xa0/+0xa4
//     tick stamps, +0xb8..+0xbc flags, +0xc0 std::string URL).
//     Entities are 0xf8-byte Proton Entity objects (dtor 0x1405f0550).
//   * Proton Variant (0x48 bytes) / VariantList (8 Variants) built on the
//     stack and sent as "OnInput" with "pos2d" (0x140356b80).
//   * VariantDB lookup "legal_progress" (0x140357c40).
//   * std::_Rb_tree helpers: _M_erase for 0x30-byte nodes (0x14035b100,
//     0x14035b2b0) and for map<u32, std::function<...>> (0x14035b460),
//     _M_emplace_hint_unique of that map (0x14035b740).
//   * std::function managers of pointer-sized lambdas (0x14035ae80,
//     0x14035af40..0x14035b0c0), small invokers (0x14035ba80..0x14035bac0),
//     an 8 x std::function copy constructor (0x14035c6e0).
//   * _stat64i32 existence probe (0x14035bad0).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
[[noreturn]] void sub_140b99a30(const char* what);        // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                        // std::__throw_bad_function_call
void sub_140acf650(void* str);                            // basic_string::_M_dispose
void sub_140ad2440(void* dst, const void* src);           // basic_string::_M_assign
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // basic_string::_M_create
void* sub_140aec1b0(void* node);                          // _Rb_tree_decrement
void* sub_140aec260(void* node);                          // _Rb_tree_increment
void sub_140aecde0(bool insert_left, void* z, void* p, void* header);  // _Rb_tree_insert_and_rebalance
void* memcpy(void* dst, const void* src, std::uint64_t n);  // CRT import
std::uint64_t strlen(const char* s);                       // CRT import
int memcmp(const void* a, const void* b, std::uint64_t n);  // CRT import
int _stat64i32(const char* path, void* st);               // CRT import

// original code
void* sub_140008d50();                                    // GetApp()
std::uint32_t sub_1400eeb70();                            // tick
void sub_1405f0550(void* entity);                         // Entity::~Entity
void sub_1405f1340(void* entity);
void sub_1405ed760(void* entity, int flag);
void sub_14007d7e0(void** unique_entity);                 // unique_ptr<Entity>::~unique_ptr
bool sub_1402ad130(void* p);
bool sub_140076850(const void* str, const char* lit);     // string == const char*
void sub_140088ca0(void* sig, void* variant);             // Variant onChanged signal
void sub_140622750(void* variant);                        // Variant::~Variant
void sub_1405ec030(void* entity, void* name, void* vlist, void* parm);
void* sub_1405cf700(void* db, void* key, void* def_variant);  // VariantDB::GetVarWithDefault
std::uint32_t sub_1405bf190();                            // GetTiming()
void sub_1405f3ae0(void* entity, bool recursive, std::uint32_t time_ms, std::uint32_t delay_ms,
                   std::int32_t timing);
void sub_1404616a0(void* entity);
void sub_1400883a0(void* str, const char* p, std::uint64_t n);  // string construct(p, p+n)
void sub_140616650(void* url);                            // LaunchURL(std::string)
std::uint64_t sub_1407958a0(void* p, std::uint16_t id, std::uint8_t flag);
void sub_140191420(void* fn);                             // ~pair of std::function (out of line)
void sub_140075c40(void* str, const char* s, void* alloc);  // string(const char*)
bool sub_1400041d0(void* app);
void sub_140089660(void* p);
void sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1, const char* s, std::uint64_t len2);  // _M_replace
void sub_1405ea620(void* entity, void* name);              // Entity::Entity(std::string)
void sub_1404683d0(void* result, void* parent, void* a3, void* a4, void* choices, void* a6, void* callback);
void sub_1400f8850(void* vec);                             // vector<pair<string,string>>::~vector
[[noreturn]] void sub_140b99940(const char* what);         // std::__throw_logic_error
void sub_1400ab140(void* src_fn, void* dst_fn);            // boost::function assign (slot ctor)
void sub_140088600(void* slot, void* tracked);             // slot_base::track
void sub_140088570(void* tracked);                         // tracked variant dtor
void sub_140097750(void* conn, void* signal, int* group, void* slot);  // signal::connect(group, slot)
void sub_140006e40(void* conn);                            // connection::disconnect
void sub_1400040b0(void* slot);                            // slot dtor
void sub_140078310(void* vec);                             // tracked-objects vector dtor
void* sub_1405f63c0(void* parent, const char* label, std::uint64_t label_len, float x, float y, void* name);
void sub_1406160c0(void* comp);
void sub_1406026b0(void* comp);
void sub_1405e92c0(void* entity, void* comp);              // Entity::AddComponent
void sub_1405eb320(void* comp);                            // EntityComponent::EntityComponent
void sub_1405ed160(void* comp);                            // EntityComponent::~EntityComponent
void sub_1405f2600(void* entity, std::uint32_t a2, float a3);
float sub_1405c47e0(float v);
void sub_1400f84f0(void* entity, float a2, float a3, std::uint32_t a4);
void sub_1405f29c0(void* entity, int ms);
void* sub_1405cff00(void* funcs, void* name);              // GetFunction(name)
void sub_140001b10(void* slot, void* tracked);
void sub_14008b3b0(void* conn, void* signal, void* slot);   // signal::connect(slot)

// functions of this batch called through their original entries
void sub_140356a70(void* vec, void* elem);
void sub_140356b80(void* self, void* entity);
void sub_140357130(void* self);
void sub_1403571d0(void* self, const void* entry);
void sub_1403583a0(void* self, std::uint32_t a2, std::uint8_t a3);
void sub_1403596c0(void* self, std::uint32_t a2);
void sub_1403597c0(void* self);
void sub_14035b100(void* node);
void sub_14035b2b0(void* node);
void sub_14035b460(void* node);
}

namespace gt::testharness {
namespace {

template <typename T>
inline T& F(void* base, std::uint64_t off) {
    return GB_FIELD(T, base, off);
}

// std::__cxx11::string layout.
struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20);

// Landing pad of a local std::string: _M_dispose on unwind only.
struct StrGuard {
    RawString* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

// Inline basic_string destructor of the original (free the heap buffer).
inline void StrFree(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

// Proton Variant (0x48 bytes).
struct VariantRaw {
    std::int32_t type;
    std::uint8_t unknown_4[4];
    void* pvoid;
    std::uint8_t data[16];
    RawString str;
    void* sig;
};
static_assert(sizeof(VariantRaw) == 0x48);
static_assert(offsetof(VariantRaw, pvoid) == 0x08);
static_assert(offsetof(VariantRaw, data) == 0x10);
static_assert(offsetof(VariantRaw, str) == 0x20);
static_assert(offsetof(VariantRaw, sig) == 0x40);

// Inline default construction (type 0, empty string, no signal).
inline void VariantInit(VariantRaw* v) {
    v->type = 0;
    v->str.ptr = v->str.buf;
    v->str.len = 0;
    v->str.buf[0] = 0;
    v->sig = nullptr;
}

// Inline Variant::operator=(const Variant&).
inline void VariantAssign(VariantRaw* dst, const VariantRaw* src) {
    dst->type = src->type;
    dst->pvoid = src->pvoid;
    std::memcpy(dst->data, src->data, 16);
    sub_140ad2440(&dst->str, &src->str);
    if (dst->sig != nullptr) sub_140088ca0(F<void*>(dst->sig, 8), dst);
}

struct VariantGuard {
    VariantRaw* v;
    bool armed = true;
    ~VariantGuard() {
        if (armed) sub_140622750(v);
    }
};

// Vector element {unique_ptr<Entity>, u32} (16 bytes).
struct EntitySlot {
    void* entity;
    std::uint32_t value;
    std::uint8_t unknown_c[4];
};
static_assert(sizeof(EntitySlot) == 0x10);

struct EntitySlotVec {
    EntitySlot* begin;
    EntitySlot* end;
    EntitySlot* cap;
};

inline void DeleteEntity(void* e) {
    sub_1405f0550(e);
    sub_140af1ff0(e, 0xf8);
}

// libstdc++ std::function (32 bytes).
using Manager = std::uint64_t (*)(void* dst, void* src, int op);
struct FnRaw {
    void* storage[2];
    Manager mgr;
    void* inv;
};
static_assert(sizeof(FnRaw) == 0x20);

// _Rb_tree node / header.
struct RbNode {
    std::int32_t color;
    std::uint8_t unknown_4[4];
    RbNode* parent;
    RbNode* left;
    RbNode* right;
};
static_assert(offsetof(RbNode, left) == 0x10);
static_assert(offsetof(RbNode, right) == 0x18);

// map<u32, std::function<...>> node (0x48 bytes).
struct FnMapNode {
    RbNode base;
    std::uint32_t key;
    std::uint8_t unknown_24[4];
    FnRaw fn;
};
static_assert(offsetof(FnMapNode, key) == 0x20);
static_assert(offsetof(FnMapNode, fn) == 0x28);
static_assert(sizeof(FnMapNode) == 0x48);

struct RbTree {
    std::uint8_t compare[8];
    RbNode header;  // header.parent = root, left = leftmost, right = rightmost
    std::uint64_t count;
};
static_assert(offsetof(RbTree, header) == 0x08);
static_assert(offsetof(RbTree, count) == 0x28);

inline std::uint32_t Key(RbNode* n) {
    return reinterpret_cast<FnMapNode*>(n)->key;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x140356990: vector<{unique_ptr<Entity>, u32}>::_M_erase(first, last).
void EntitySlotErase(EntitySlotVec* vec, EntitySlot* first, EntitySlot* last) {
    EntitySlot* new_end = first;
    if (first == last) return;
    EntitySlot* end = vec->end;
    if (last != end) {
        EntitySlot* src = last;
        EntitySlot* dst = first;
        for (;;) {
            void* moved = src->entity;
            src->entity = nullptr;
            void* old = dst->entity;
            dst->entity = moved;
            if (old != nullptr) DeleteEntity(old);
            std::uint32_t v = src->value;
            ++src;
            dst->value = v;
            if (src == end) break;
            ++dst;
        }
        end = vec->end;
        new_end = reinterpret_cast<EntitySlot*>(reinterpret_cast<char*>(end) -
                                                reinterpret_cast<char*>(last) +
                                                reinterpret_cast<char*>(first));
        if (new_end == end) return;
    }
    for (EntitySlot* p = new_end; p != end; ++p) {
        void* e = p->entity;
        if (e != nullptr) DeleteEntity(e);
    }
    vec->end = new_end;
}

// 0x140356a70: vector<{unique_ptr<Entity>, u32}>::_M_realloc_append(T&&).
void EntitySlotReallocAppend(EntitySlotVec* vec, EntitySlot* value) {
    EntitySlot* old_end = vec->end;
    EntitySlot* old_begin = vec->begin;
    std::int64_t bytes = reinterpret_cast<char*>(old_end) - reinterpret_cast<char*>(old_begin);
    std::int64_t n = bytes >> 4;
    if (n == 0x7ffffffffffffffLL) sub_140b99a30(GB_GP(const char, 0x140c2b752));
    std::uint64_t grow = n != 0 ? static_cast<std::uint64_t>(n) : 1;
    std::uint64_t len = static_cast<std::uint64_t>(n) + grow;
    if (len > 0x7ffffffffffffffULL) len = 0x7ffffffffffffffULL;
    std::uint64_t alloc = len << 4;
    auto* mem = static_cast<EntitySlot*>(sub_140af2030(alloc));
    EntitySlot* slot = reinterpret_cast<EntitySlot*>(reinterpret_cast<char*>(mem) + bytes);
    void* e = value->entity;
    value->entity = nullptr;
    slot->entity = e;
    slot->value = value->value;
    EntitySlot* dst_end = slot;
    if (old_begin == old_end) {
        dst_end = mem;
    } else {
        EntitySlot* s = old_begin;
        EntitySlot* d = mem;
        do {
            void* p = s->entity;
            ++d;
            ++s;
            d[-1].entity = p;
            d[-1].value = s[-1].value;
        } while (slot != d);
    }
    EntitySlot* new_end = dst_end + 1;
    if (old_begin != nullptr)
        sub_140af1ff0(old_begin, reinterpret_cast<char*>(vec->cap) - reinterpret_cast<char*>(old_begin));
    vec->begin = mem;
    vec->end = new_end;
    vec->cap = reinterpret_cast<EntitySlot*>(reinterpret_cast<char*>(mem) + alloc);
}

// 0x140356b80: clear the "pressed" flag and, for a given entity, send a
// synthetic "OnInput" (pos2d = -10000,-10000) through Proton, then reset two
// input-state fields of the app's object at +0x9b8.
void SendCancelInput(void* self, void* entity) {
    F<std::uint8_t>(self, 0xbc) = 0;
    if (entity == nullptr) return;

    VariantRaw v_float;   // [rsp+0x20]: Variant(1.0f)
    VariantRaw v_vec2;    // [rsp+0x70]: Variant(CL_Vec2f(-10000, -10000))
    VariantRaw v_u32;     // [rsp+0xc0]: Variant(uint32 0)
    VariantRaw vlist[8];  // [rsp+0x110]: VariantList

    std::memset(&v_float, 0, sizeof(v_float));
    std::memset(&v_vec2, 0, sizeof(v_vec2));
    std::memset(&v_u32, 0, sizeof(v_u32));
    VariantInit(&v_float);
    VariantInit(&v_vec2);
    VariantInit(&v_u32);
    v_float.type = 1;
    {
        float one = 1.0f;
        std::memcpy(v_float.data, &one, 4);
    }
    v_vec2.type = 3;
    {
        std::uint64_t xy = 0xc61c4000c61c4000ULL;
        std::memcpy(v_vec2.data, &xy, 8);
    }
    v_u32.type = 5;
    {
        std::uint32_t z = 0;
        std::memcpy(v_u32.data, &z, 4);
    }
    for (auto& v : vlist) VariantInit(&v);

    VariantGuard g_float{&v_float};
    VariantGuard g_vec2{&v_vec2};
    VariantGuard g_u32{&v_u32};
    struct ListGuard {
        VariantRaw* list;
        bool armed = true;
        ~ListGuard() {
            if (!armed) return;
            for (VariantRaw* p = list + 8; p != list;) sub_140622750(--p);
        }
    } g_list{vlist};

    VariantAssign(&vlist[0], &v_float);
    VariantAssign(&vlist[1], &v_vec2);
    VariantAssign(&vlist[2], &v_u32);

    g_u32.armed = false;
    sub_140622750(&v_u32);
    g_vec2.armed = false;
    sub_140622750(&v_vec2);
    g_float.armed = false;
    sub_140622750(&v_float);

    // The two strings reuse the storage of the destroyed temporaries.
    RawString parm;  // "pos2d"   [rsp+0x70]
    RawString name;  // "OnInput" [rsp+0xc0]
    parm.ptr = parm.buf;
    std::memcpy(parm.buf, "pos2d", 6);
    parm.len = 5;
    name.ptr = name.buf;
    std::memcpy(name.buf, "OnInput", 8);
    name.len = 7;
    {
        StrGuard gp{&parm};
        StrGuard gn{&name};
        sub_1405ec030(entity, &name, vlist, &parm);
        gn.armed = false;
        gp.armed = false;
    }
    StrFree(&name);
    StrFree(&parm);

    void* st = F<void*>(sub_140008d50(), 0x9b8);
    F<std::uint64_t>(st, 0x18) = 0;
    F<std::uint8_t>(st, 0) = 0;
    st = F<void*>(sub_140008d50(), 0x9b8);
    F<std::uint8_t>(st, 1) = 0;
    F<std::uint64_t>(st, 0x20) = 0;

    g_list.armed = false;
    for (VariantRaw* p = vlist + 8; p != vlist;) sub_140622750(--p);
}

// 0x140357130: close the prompt (fade/hide its entities).
void ClosePrompt(void* self) {
    void* ent = F<void*>(self, 0x60);
    if (ent == nullptr || F<std::uint8_t>(self, 0xb8) != 0) return;
    sub_140356b80(self, ent);
    F<std::uint8_t>(self, 0xb8) = 1;
    std::uint32_t t = sub_1400eeb70();
    void* e = F<void*>(self, 0x60);
    F<std::uint32_t>(self, 0xa0) = t;
    sub_1405f1340(e);
    void* e2 = F<void*>(self, 0x68);
    if (e2 != nullptr) sub_1405f1340(e2);
    EntitySlot* p = F<EntitySlot*>(self, 0x30);
    EntitySlot* end = F<EntitySlot*>(self, 0x38);
    while (p != end) {
        void* x = p->entity;
        ++p;
        sub_1405f1340(x);
    }
    sub_1405ed760(F<void*>(self, 0x60), 0);
}

namespace {
struct StrPair {
    RawString first;
    RawString second;
};
static_assert(sizeof(StrPair) == 0x40);

inline void SetLocal(RawString* s, const char* lit, std::uint64_t n) {
    s->ptr = s->buf;
    std::memcpy(s->buf, lit, n + 1);
    s->len = n;
}
inline void CopyLocal(RawString* d, const RawString* s) {
    d->ptr = d->buf;
    std::memcpy(d->buf, s->buf, s->len + 1);
    d->len = s->len;
}
}  // namespace

// 0x1403571d0: open the "PopUpMenu" link dialog for a prompt table entry
// (entry+8: URL, entry+0x10: message text).
void OpenLinkPopup(void* self, const char* entry) {
    sub_140356b80(self, F<void*>(self, 0x60));
    void* old = F<void*>(self, 0x68);
    if (old != nullptr) {
        std::uint32_t t = F<std::uint32_t>(self, 0xa4);
        F<void*>(self, 0x68) = nullptr;
        EntitySlot tmp;
        tmp.entity = old;
        tmp.value = t;
        EntitySlotVec* vec = &F<EntitySlotVec>(self, 0x30);
        EntitySlot* end = vec->end;
        if (end != vec->cap) {
            end->entity = old;
            end->value = t;
            vec->end = end + 1;
        } else {
            struct Guard {
                EntitySlot* s;
                bool armed = true;
                ~Guard() {
                    if (armed) sub_14007d7e0(&s->entity);
                }
            } g{&tmp};
            sub_140356a70(vec, &tmp);
            g.armed = false;
            if (tmp.entity != nullptr) DeleteEntity(tmp.entity);
        }
    }
    {
        const char* url = F<const char*>(const_cast<char*>(entry), 8);
        std::uint64_t n = strlen(url);
        sub_140acf670(static_cast<char*>(self) + 0xc0, 0, F<std::uint64_t>(self, 0xc8), url, n);
    }
    F<std::uint8_t>(self, 0xbb) = 0;

    {
        void* ent = sub_140af2030(0xf8);
        RawString name;
        SetLocal(&name, "PopUpMenu", 9);
        {
            struct Guard {
                RawString* s;
                void* e;
                bool armed = true;
                ~Guard() {
                    if (!armed) return;
                    sub_140acf650(s);
                    sub_140af1ff0(e, 0xf8);
                }
            } g{&name, ent};
            sub_1405ea620(ent, &name);
            g.armed = false;
        }
        void* prev = F<void*>(self, 0x68);
        F<void*>(self, 0x68) = ent;
        if (prev != nullptr) DeleteEntity(prev);
        StrFree(&name);
    }

    // std::function<...> callback capturing `self`.
    FnRaw fn;
    fn.storage[0] = self;
    fn.storage[1] = nullptr;
    fn.mgr = GB_G(Manager, 0x140c2dce0);
    fn.inv = GB_GP(void, 0x140353330);
    struct FnGuard {
        FnRaw* f;
        bool armed = true;
        ~FnGuard() {
            if (armed && f->mgr != nullptr) f->mgr(f, f, 3);
        }
    } g_fn{&fn};

    RawString title;  // copy of the prompt entity name
    title.ptr = title.buf;
    {
        void* e60 = F<void*>(self, 0x60);
        sub_1400883a0(&title, F<const char*>(e60, 0x28), F<std::uint64_t>(e60, 0x30));
    }
    StrGuard g_title{&title};

    StrPair init[2];
    SetLocal(&init[0].first, "cancel", 6);
    SetLocal(&init[0].second, "`wCancel", 8);
    SetLocal(&init[1].first, "url", 3);
    SetLocal(&init[1].second, "`wLaunch", 8);
    struct InitGuard {
        StrPair* p;
        bool armed = true;
        ~InitGuard() {
            if (!armed) return;
            for (StrPair* q = p + 2; q != p;) {
                --q;
                sub_140acf650(&q->second);
                sub_140acf650(&q->first);
            }
        }
    } g_init{init};

    struct PairVec {
        StrPair* begin;
        StrPair* end;
        StrPair* cap;
    } choices;
    auto* data = static_cast<StrPair*>(sub_140af2030(0x80));
    CopyLocal(&data[0].first, &init[0].first);
    CopyLocal(&data[0].second, &init[0].second);
    CopyLocal(&data[1].first, &init[1].first);
    CopyLocal(&data[1].second, &init[1].second);
    choices.begin = data;
    choices.end = data + 2;
    choices.cap = data + 2;
    struct VecGuard {
        PairVec* v;
        bool armed = true;
        ~VecGuard() {
            if (armed) sub_1400f8850(v);
        }
    } g_vec{&choices};

    RawString text_c0;
    text_c0.ptr = text_c0.buf;
    text_c0.len = 0;
    text_c0.buf[0] = 0;
    StrGuard g_c0{&text_c0};
    {
        char alloc_tag;
        sub_140075c40(&text_c0, F<const char*>(const_cast<char*>(entry), 8), &alloc_tag);
    }

    RawString text_a0;
    text_a0.ptr = text_a0.buf;
    const char* msg = F<const char*>(const_cast<char*>(entry), 0x10);
    if (msg == nullptr) {
        // the original's landing pad for this throw does not dispose text_c0
        g_c0.armed = false;
        sub_140b99940(GB_GP(const char, 0x140c2b770));
    }
    {
        std::uint64_t n = strlen(msg);
        std::uint64_t cap = n;
        if (n > 0xf) {
            text_a0.ptr = sub_140ad2550(&text_a0, &cap, 0);
            text_a0.cap = cap;
            memcpy(text_a0.ptr, msg, n);
        } else if (n == 1) {
            text_a0.buf[0] = *msg;
        } else if (n != 0) {
            memcpy(text_a0.buf, msg, n);
        }
        text_a0.ptr[cap] = 0;
        text_a0.len = cap;
    }
    StrGuard g_a0{&text_a0};

    std::uint64_t res[3];
    sub_1404683d0(res, F<void*>(self, 0x68), &text_a0, &text_c0, &choices, &title, &fn);

    g_a0.armed = false;
    StrFree(&text_a0);
    g_c0.armed = false;
    StrFree(&text_c0);
    g_vec.armed = false;
    for (StrPair* q = data; q != data + 2; ++q) {
        StrFree(&q->second);
        StrFree(&q->first);
    }
    sub_140af1ff0(data, 0x80);
    g_init.armed = false;
    for (StrPair* q = init + 2; q != init;) {
        --q;
        StrFree(&q->second);
        StrFree(&q->first);
    }
    g_title.armed = false;
    StrFree(&title);
    g_fn.armed = false;
    if (fn.mgr != nullptr) fn.mgr(&fn, &fn, 3);
    F<std::uint64_t>(self, 0x88) = res[2];
    F<std::uint64_t>(self, 0x90) = res[0];
}

// 0x140357900: dispatch a button name to its table entry.
void OnPromptButton(void* self, RawString* name) {
    if (F<void*>(self, 0x60) == nullptr || F<std::uint8_t>(self, 0xb8) != 0) return;
    std::int32_t mode = F<std::int32_t>(self, 0x98);
    const char* entry = nullptr;
    if (mode == 0) {
        char* const table = GB_GP(char, 0x140c2d8e0);
        char* const table_end = GB_GP(char, 0x140c2d928);
        std::uint64_t len = name->len;
        if (len != 0) {
            char* p = table;
            for (;;) {
                const char* s = F<const char*>(p, 0);
                if (len == strlen(s) && memcmp(name->ptr, s, len) == 0) {
                    entry = p;
                    break;
                }
                p += 0x18;
                if (p == table_end) return;
            }
        } else {
            char* p = table;
            for (;;) {
                if (strlen(F<const char*>(p, 0)) == 0) {
                    entry = p;
                    break;
                }
                p += 0x18;
                if (p == table_end) return;
            }
        }
    } else if (mode == 2) {
        if (sub_140076850(name, GB_GP(const char, 0x140c2b67e))) {
            entry = GB_GP(const char, 0x140c2d840);
        } else {
            entry = GB_GP(const char, 0x140c2d858);
            if (!sub_140076850(name, GB_GP(const char, 0x140c2b686))) return;
        }
    } else {
        return;
    }
    sub_1403571d0(self, entry);
}

// 0x140357a20: button callback of the link prompt (VariantList* in a2;
// variant[1] is the clicked Entity).  "url" opens the URL at +0xc0.
void OnLinkPromptClick(void* self, char* vlist) {
    VariantRaw* v1 = reinterpret_cast<VariantRaw*>(vlist + 0x48);
    void* ent;
    if (v1->type == 0) {
        v1->type = 6;
        v1->pvoid = nullptr;
        if (v1->sig != nullptr) {
            sub_140088ca0(F<void*>(v1->sig, 8), v1);
            ent = v1->pvoid;
        } else {
            ent = nullptr;
        }
    } else {
        ent = v1->pvoid;
    }
    // copy of Entity::GetName()
    std::uint64_t n = F<std::uint64_t>(ent, 0x30);
    const char* src = F<const char*>(ent, 0x28);
    RawString s;
    s.ptr = s.buf;
    std::uint64_t cap = n;
    bool is_url;
    {
        StrGuard gs{&s};
        char* dst = s.buf;
        bool copied = false;
        if (n > 0xf) {
            dst = sub_140ad2550(&s, &cap, 0);
            s.ptr = dst;
            s.cap = cap;
            if (cap != 0) {
                if (cap + 1 == 0) {
                    // memcpy skipped, length left unset (unreachable in practice)
                    is_url = !(dst[2] != 'l');
                    goto checked;
                }
                memcpy(dst, src, cap + 1);
                copied = true;
            }
        } else if (n != 0) {
            memcpy(dst, src, n + 1);
            copied = true;
        }
        if (!copied) *dst = *src;
        s.len = cap;
        is_url = false;
        if (cap == 3) {
            const char* p = s.ptr;
            int r;
            if (p[0] == 'u' && p[1] == 'r') {
                r = p[2] == 'l' ? 0 : 1;
            } else {
                r = 1;
            }
            is_url = r == 0;
        }
    checked:
        if (F<void*>(self, 0x68) != nullptr && F<std::uint8_t>(self, 0xbb) == 0) {
            sub_140356b80(self, F<void*>(self, 0x68));
            F<std::uint8_t>(self, 0xbb) = 1;
            F<std::uint32_t>(self, 0xa4) = sub_1400eeb70();
            sub_1405f1340(F<void*>(self, 0x88));
            std::int32_t timing = static_cast<std::int32_t>(sub_1405bf190());
            sub_1405f3ae0(F<void*>(self, 0x88), true, 0x12c, 0, timing);
            sub_1404616a0(F<void*>(self, 0x90));
            F<void*>(self, 0x90) = nullptr;
            if (is_url) {
                RawString url;
                url.ptr = url.buf;
                StrGuard gu{&url};
                sub_1400883a0(&url, F<const char*>(self, 0xc0), F<std::uint64_t>(self, 0xc8));
                sub_140616650(&url);
                gu.armed = false;
                StrFree(&url);
            }
        }
        gs.armed = false;
    }
    StrFree(&s);
}

// 0x140357c40: VariantDB::GetVarWithDefault("legal_progress", Variant(int32 0))
// ->GetINT32()-like read (types 1/5/9 return the raw 32-bit value, else 0).
std::uint32_t GetLegalProgress(void* db) {
    VariantRaw def;
    std::memset(&def, 0, sizeof(def));
    def.str.ptr = def.str.buf;
    def.str.buf[0] = 0;
    def.str.len = 0;
    def.sig = nullptr;
    def.type = 9;
    {
        std::uint32_t z = 0;
        std::memcpy(def.data, &z, 4);
    }
    RawString key;
    key.ptr = key.buf;
    std::memcpy(key.buf, "legal_progress", 15);
    key.len = 14;
    VariantRaw* v;
    {
        VariantGuard gd{&def};
        StrGuard gk{&key};
        v = static_cast<VariantRaw*>(sub_1405cf700(db, &key, &def));
        gk.armed = false;
        StrFree(&key);
        gd.armed = false;
    }
    sub_140622750(&def);
    std::int32_t t = v->type;
    if (t == 0) {
        void* sig = v->sig;
        v->type = 9;
        F<std::uint32_t>(v, 0x10) = 0;
        if (sig == nullptr) return F<std::uint32_t>(v, 0x10);
        sub_140088ca0(F<void*>(sig, 8), v);
        t = v->type;
    }
    if (t != 5 && t != 9 && t != 1) return 0;
    return F<std::uint32_t>(v, 0x10);
}

namespace {
// boost::function (vtable pointer with bit 0 = trivially copyable functor,
// 24-byte functor buffer).
struct BFn {
    std::uintptr_t vt;
    void* f[3];
};
static_assert(sizeof(BFn) == 0x20);
inline void BFnDestroy(BFn* fn) {
    std::uintptr_t vt = fn->vt;
    if (vt != 0 && (vt & 1) == 0) {
        auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~std::uintptr_t(1));
        if (mgr != nullptr) mgr(&fn->f, &fn->f, 2);
    }
}
// boost::signals2::slot: tracked-objects vector + slot function.
struct SlotRaw {
    void* tracked[3];
    BFn fn;
};
static_assert(offsetof(SlotRaw, fn) == 0x18);
}  // namespace

namespace {
// Inline std::string(const char*) of the original (null not checked here).
inline void StrFromCStr(RawString* s, const char* p) {
    s->ptr = s->buf;
    std::uint64_t n = strlen(p);
    std::uint64_t cap = n;
    if (n > 0xf) {
        s->ptr = sub_140ad2550(s, &cap, 0);
        s->cap = cap;
        memcpy(s->ptr, p, n);
    } else if (n == 1) {
        s->buf[0] = *p;
    } else if (n != 0) {
        memcpy(s->buf, p, n);
    }
    s->ptr[cap] = 0;
    s->len = cap;
}

inline void WeakRelease(char* pn) {
    if (pn != nullptr && __atomic_sub_fetch(&F<std::int32_t>(pn, 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
        std::uintptr_t vt = F<std::uintptr_t>(pn, 0);
        void* destroy = F<void*>(reinterpret_cast<void*>(vt), 0x18);
        if (GB_RUNTIME_TO_VA(destroy) == 0x1400014a0) {
            GB_VCALL(void(void*), pn, 8)(pn);
        } else {
            reinterpret_cast<void (*)(void*)>(destroy)(pn);
        }
    }
}
}  // namespace

// 0x140357d60: create a prompt button (label, entity name, position) under
// the parent at +0x78 and connect its click function to 0x140359890.
void* CreatePromptButton(void* self, const char* label, const char* name, float x, float y,
                         bool underline) {
    RawString s_name;   // [rsp+0x30]
    RawString s_label;  // [rsp+0x50]
    StrFromCStr(&s_name, name);
    StrGuard g_name{&s_name};
    StrFromCStr(&s_label, label);
    StrGuard g_label{&s_label};

    void* ent;
    {
        void* parent = F<void*>(self, 0x78);
        RawString c_name;   // [rsp+0x70]
        c_name.ptr = c_name.buf;
        sub_1400883a0(&c_name, s_name.ptr, s_name.len);
        StrGuard g_cn{&c_name};
        RawString c_label;  // [rsp+0x90]
        c_label.ptr = c_label.buf;
        sub_1400883a0(&c_label, s_label.ptr, s_label.len);
        StrGuard g_cl{&c_label};
        ent = sub_1405f63c0(parent, c_label.ptr, c_label.len, x, y, &c_name);
        g_cl.armed = false;
        StrFree(&c_label);
        g_cn.armed = false;
        StrFree(&c_name);
    }
    struct NewGuard {
        void* p;
        std::uint64_t size;
        bool armed = true;
        ~NewGuard() {
            if (armed) sub_140af1ff0(p, size);
        }
    };
    {
        void* c = sub_140af2030(0xd8);
        NewGuard g{c, 0xd8};
        sub_1406160c0(c);
        g.armed = false;
        sub_1405e92c0(ent, c);
    }
    {
        void* c = sub_140af2030(0x128);
        NewGuard g{c, 0x128};
        sub_1406026b0(c);
        g.armed = false;
        sub_1405e92c0(ent, c);
    }
    if (underline) {
        void* c = sub_140af2030(0xd8);
        {
            NewGuard g{c, 0xd8};
            sub_1405eb320(c);
            g.armed = false;
        }
        F<void*>(c, 0) = GB_GP(void, 0x140c2d938);
        {
            struct CompGuard {
                void* c;
                bool armed = true;
                ~CompGuard() {
                    if (!armed) return;
                    sub_1405ed160(c);
                    sub_140af1ff0(c, 0xd8);
                }
            } gc{c};
            RawString tmp;
            tmp.ptr = tmp.buf;
            tmp.len = 0;
            tmp.buf[0] = 0;
            StrGuard gt{&tmp};
            char alloc_tag;
            sub_140075c40(&tmp, GB_GP(const char, 0x140c2b7a6), &alloc_tag);  // "UnderlineRender"
            sub_140ad2440(static_cast<char*>(c) + 0x18, &tmp);
            gt.armed = false;
            StrFree(&tmp);
            gc.armed = false;
        }
        sub_1405e92c0(ent, c);
    }
    g_label.armed = false;
    StrFree(&s_label);
    g_name.armed = false;
    StrFree(&s_name);

    sub_1405f2600(ent, F<std::uint32_t>(self, 0xf0), F<float>(self, 0xf4));
    if (!underline) {
        float v = sub_1405c47e0(GB_G(float, 0x140c2dcac));
        sub_1400f84f0(ent, v, F<float>(self, 0xf4), F<std::uint32_t>(self, 0xf0));
        sub_1405f29c0(ent, 150);
    }

    // 16-character function name from .rdata 0x140c2dbe0
    RawString fname;  // [rsp+0x50]
    fname.ptr = fname.buf;
    StrGuard g_fn{&fname};
    {
        std::uint64_t cap = 0x10;
        fname.ptr = sub_140ad2550(&fname, &cap, 0);
        fname.cap = cap;
        std::memcpy(fname.ptr, GB_GP(const char, 0x140c2dbe0), 16);
        fname.ptr[cap] = 0;
        fname.len = cap;
    }
    void* func = sub_1405cff00(static_cast<char*>(ent) + 0x78, &fname);

    SlotRaw slot;  // [rsp+0x90]
    slot.tracked[0] = nullptr;
    slot.tracked[1] = nullptr;
    slot.tracked[2] = nullptr;
    slot.fn.vt = 0;
    struct SlotGuard {
        SlotRaw* s;
        int stage = 0;
        bool armed = true;
        ~SlotGuard() {
            if (!armed) return;
            if (stage == 1) {
                sub_1400040b0(s);
                return;
            }
            BFnDestroy(&s->fn);
            sub_140078310(s);
        }
    } g_slot{&slot};
    {
        BFn tmp;  // [rsp+0x70]: boost::bind(0x140359890, self)
        tmp.f[0] = GB_GP(void, 0x140359890);
        tmp.vt = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c2d960)) | 1;
        tmp.f[1] = nullptr;
        tmp.f[2] = self;
        struct TmpGuard {
            BFn* f;
            bool armed = true;
            ~TmpGuard() {
                if (armed) BFnDestroy(f);
            }
        } g_tmp{&tmp};
        sub_1400ab140(&tmp, &slot.fn);
        g_tmp.armed = false;
        BFnDestroy(&tmp);
    }
    sub_140001b10(&slot, self);
    g_slot.stage = 1;
    struct {
        void* px;
        char* pn;
    } conn;
    sub_14008b3b0(&conn, F<void*>(func, 0x18), &slot);
    WeakRelease(conn.pn);
    g_slot.armed = false;
    sub_1400040b0(&slot);
    g_fn.armed = false;
    StrFree(&fname);
    return ent;
}

// 0x140359370: reset the prompt (destroy all its entities), rebuild it
// (0x1403583a0) and reconnect the app signal at +0x10 to this object.
void ResetPrompt(void* self, std::uint32_t a2, std::uint8_t a3) {
    void* e68 = F<void*>(self, 0x68);
    if (e68 != nullptr || F<void*>(self, 0x60) != nullptr) {
        sub_140356b80(self, e68 != nullptr ? e68 : F<void*>(self, 0x60));
        void* e = F<void*>(self, 0x68);
        F<void*>(self, 0x68) = nullptr;
        if (e != nullptr) DeleteEntity(e);
    }
    static constexpr std::uint64_t kVecOffs[2] = {0x30, 0x48};
    for (std::uint64_t off : kVecOffs) {
        EntitySlotVec* vec = &F<EntitySlotVec>(self, off);
        EntitySlot* b = vec->begin;
        EntitySlot* end = vec->end;
        if (b != end) {
            for (EntitySlot* p = b; p != end; ++p) {
                void* x = p->entity;
                if (x != nullptr) DeleteEntity(x);
            }
            vec->end = b;
        }
    }
    {
        void* e = F<void*>(self, 0x60);
        F<void*>(self, 0x60) = nullptr;
        if (e != nullptr) DeleteEntity(e);
    }
    F<std::uint8_t>(self, 0xbc) = 0;
    F<std::uint32_t>(self, 0xb8) = 0;
    F<std::uint32_t>(self, 0xa8) = 0;
    sub_1403583a0(self, a2, a3);

    char* app = static_cast<char*>(sub_140008d50());
    SlotRaw slot;
    slot.tracked[0] = nullptr;
    slot.tracked[1] = nullptr;
    slot.tracked[2] = nullptr;
    slot.fn.vt = 0;
    // stage 0: slot function / tracked vector need destruction on unwind
    // stage 1: the whole slot (0x1400040b0)
    struct SlotGuard {
        SlotRaw* s;
        int stage = 0;
        bool armed = true;
        ~SlotGuard() {
            if (!armed) return;
            if (stage == 1) {
                sub_1400040b0(s);
                return;
            }
            BFnDestroy(&s->fn);
            sub_140078310(s);
        }
    } g_slot{&slot};
    {
        BFn tmp;  // boost::bind(&memfn 0x140356280, self)
        tmp.f[0] = GB_GP(void, 0x140356280);
        tmp.vt = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c2d960)) | 1;
        tmp.f[1] = nullptr;
        tmp.f[2] = self;
        struct TmpGuard {
            BFn* f;
            bool armed = true;
            ~TmpGuard() {
                if (armed) BFnDestroy(f);
            }
        } g_tmp{&tmp};
        sub_1400ab140(&tmp, &slot.fn);
        g_tmp.armed = false;
        BFnDestroy(&tmp);
    }
    {
        struct Tracked {
            std::int32_t which;
            std::uint8_t unknown_4[4];
            void* px;
            char* pn;  // _Sp_counted_base*
        } tr;
        void* px = F<void*>(self, 0);
        char* pn = F<char*>(self, 8);
        if (pn != nullptr) __atomic_fetch_add(&F<std::int32_t>(pn, 0xc), 1, __ATOMIC_SEQ_CST);
        tr.px = px;
        tr.pn = pn;
        tr.which = 0;
        struct TrGuard {
            Tracked* t;
            bool armed = true;
            ~TrGuard() {
                if (armed) sub_140088570(t);
            }
        } g_tr{&tr};
        sub_140088600(&slot, &tr);
        g_tr.armed = false;
        sub_140088570(&tr);
    }
    g_slot.stage = 1;
    struct Conn {
        void* px;
        char* pn;
    } conn;
    int group = 1;
    sub_140097750(&conn, F<void*>(app, 0x10), &group, &slot);
    sub_140006e40(static_cast<char*>(self) + 0xe0);
    char* old = F<char*>(self, 0xe8);
    F<void*>(self, 0xe0) = conn.px;
    F<char*>(self, 0xe8) = conn.pn;
    if (old != nullptr && __atomic_sub_fetch(&F<std::int32_t>(old, 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
        // _Sp_counted_base::_M_weak_release, devirtualized default _M_destroy
        std::uintptr_t vt = F<std::uintptr_t>(old, 0);
        void* destroy = F<void*>(reinterpret_cast<void*>(vt), 0x18);
        if (GB_RUNTIME_TO_VA(destroy) == 0x1400014a0) {
            GB_VCALL(void(void*), old, 8)(old);
        } else {
            reinterpret_cast<void (*)(void*)>(destroy)(old);
        }
    }
    g_slot.armed = false;
    sub_1400040b0(&slot);
}

// 0x1403596c0: move the active prompt entity into the "closing" list and
// rebuild (0x1403583a0).
void RetirePrompt(void* self, std::uint32_t a2) {
    if (F<void*>(self, 0x60) == nullptr || F<std::uint8_t>(self, 0xb8) != 0) return;
    sub_140356b80(self, F<void*>(self, 0x60));
    sub_1405f1340(F<void*>(self, 0x60));
    sub_1405ed760(F<void*>(self, 0x60), 0);
    EntitySlot tmp;
    tmp.entity = F<void*>(self, 0x60);
    F<void*>(self, 0x60) = nullptr;
    {
        struct Guard {
            EntitySlot* s;
            bool armed = true;
            ~Guard() {
                if (armed) sub_14007d7e0(&s->entity);
            }
        } g{&tmp};
        std::uint32_t t = sub_1400eeb70();
        tmp.value = t;
        EntitySlotVec* vec = &F<EntitySlotVec>(self, 0x48);
        EntitySlot* end = vec->end;
        if (end != vec->cap) {
            end->entity = tmp.entity;
            end->value = t;
            vec->end = end + 1;
            g.armed = false;
        } else {
            sub_140356a70(vec, &tmp);
            g.armed = false;
            if (tmp.entity != nullptr) DeleteEntity(tmp.entity);
        }
    }
    sub_1403583a0(self, a2, 1);
}

// 0x1403597c0: auto-close the prompt after 500 ms when no other modal UI is up.
void PromptAutoClose(void* self) {
    if (F<std::int32_t>(self, 0x98) == 0 || F<void*>(self, 0x60) == nullptr ||
        F<std::uint8_t>(self, 0xb8) != 0)
        return;
    if (sub_1400eeb70() - F<std::uint32_t>(self, 0x9c) <= 0x1f3) return;
    char* app = static_cast<char*>(sub_140008d50());
    if (F<void*>(app, 0xd348) != nullptr && F<std::uint8_t>(app, 0xd38a) == 0) return;
    if (F<void*>(app, 0xd428) != nullptr && F<std::uint8_t>(app, 0xd47b) == 0) return;
    if (F<void*>(app, 0xd650) != nullptr && F<std::uint8_t>(app, 0xda5e) == 0) return;
    if (sub_1402ad130(app + 0xbb38)) return;
    if (F<std::int32_t>(self, 0x98) == 1) {
        sub_1403596c0(self, 0);
        return;
    }
    F<std::uint8_t>(self, 0xba) = 1;
    sub_140357130(self);
}

// 0x14035ae80: std::function manager of a locally stored empty lambda.
std::uint64_t LambdaManager_ae80(void** dest, void* src, int op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c2e9f0);
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

// 0x14035aeb0: build a pair of std::function objects capturing `ctx`.
FnRaw* MakeFnPair(FnRaw* out, void* ctx) {
    out[1].storage[0] = ctx;
    out[1].storage[1] = nullptr;
    out[1].mgr = GB_G(Manager, 0x140c2ec78);
    out[1].inv = GB_GP(void, 0x140367b30);
    out[0].storage[0] = ctx;
    out[0].storage[1] = nullptr;
    out[0].mgr = GB_G(Manager, 0x140c2ec80);
    out[0].inv = GB_GP(void, 0x140368310);
    return out;
}

// 0x14035af20: invoker returning the captured pointer.
std::uint64_t LambdaInvoke_af20(std::uint64_t* functor) {
    return *functor;
}

// 0x14035af30: invoker: ++*counter; return captured value.
std::uint64_t LambdaInvoke_af30(void** functor) {
    ++*static_cast<std::int32_t*>(functor[0]);
    return reinterpret_cast<std::uint64_t>(functor[1]);
}

// 0x14035af40..0x14035b080: std::function managers of locally stored
// pointer-sized lambdas (op 0 type_info, 1 functor ptr, 2 clone).
namespace {
inline std::uint64_t PtrLambdaManager(void** dest, void** src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}
}  // namespace
std::uint64_t LambdaManager_af40(void** d, void** s, int op) { return PtrLambdaManager(d, s, op, GB_GP(void, 0x140c2ea60)); }
std::uint64_t LambdaManager_af80(void** d, void** s, int op) { return PtrLambdaManager(d, s, op, GB_GP(void, 0x140c2ea50)); }
std::uint64_t LambdaManager_afc0(void** d, void** s, int op) { return PtrLambdaManager(d, s, op, GB_GP(void, 0x140c2ea40)); }
std::uint64_t LambdaManager_b000(void** d, void** s, int op) { return PtrLambdaManager(d, s, op, GB_GP(void, 0x140c2ea30)); }
std::uint64_t LambdaManager_b040(void** d, void** s, int op) { return PtrLambdaManager(d, s, op, GB_GP(void, 0x140c2ea20)); }
std::uint64_t LambdaManager_b080(void** d, void** s, int op) { return PtrLambdaManager(d, s, op, GB_GP(void, 0x140c2ea10)); }

// 0x14035b0c0: same for a 16-byte lambda.
std::uint64_t LambdaManager_b0c0(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c2ea00);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        dest[0] = src[0];
        dest[1] = src[1];
    }
    return 0;
}

// 0x14035b100 / 0x14035b2b0: _Rb_tree::_M_erase for 0x30-byte nodes with
// trivially destructible values.
void RbErase30_b100(RbNode* x) {
    while (x != nullptr) {
        sub_14035b100(x->right);
        RbNode* y = x->left;
        sub_140af1ff0(x, 0x30);
        x = y;
    }
}
void RbErase30_b2b0(RbNode* x) {
    while (x != nullptr) {
        sub_14035b2b0(x->right);
        RbNode* y = x->left;
        sub_140af1ff0(x, 0x30);
        x = y;
    }
}

// 0x14035b460: _Rb_tree<u32, pair<const u32, std::function<...>>>::_M_erase.
void FnMapErase(FnMapNode* x) {
    while (x != nullptr) {
        sub_14035b460(x->base.right);
        Manager m = x->fn.mgr;
        FnMapNode* y = reinterpret_cast<FnMapNode*>(x->base.left);
        if (m != nullptr) m(&x->fn, &x->fn, 3);
        sub_140af1ff0(x, 0x48);
        x = y;
    }
}

// 0x14035b740: map<u32, std::function<...>>::_M_emplace_hint_unique(hint,
// piecewise_construct, forward_as_tuple(key), tuple<>()).
RbNode* FnMapEmplaceHint(RbTree* t, RbNode* pos, const std::uint32_t** key_tuple) {
    auto* z = static_cast<FnMapNode*>(sub_140af2030(0x48));
    std::uint32_t k = **key_tuple;
    RbNode* const hdr = &t->header;
    z->fn.mgr = nullptr;
    z->fn.inv = nullptr;
    z->key = k;
    z->fn.storage[0] = nullptr;
    z->fn.storage[1] = nullptr;

    RbNode* x = nullptr;  // insert position pair (x, p); p == nullptr: key exists at x
    RbNode* p = nullptr;

    auto unique_pos = [&](void) {
        RbNode* xx = hdr->parent;
        RbNode* y = hdr;
        bool comp = true;
        while (xx != nullptr) {
            y = xx;
            comp = k < Key(xx);
            xx = comp ? xx->left : xx->right;
        }
        RbNode* j = y;
        if (comp) {
            if (j == hdr->left) {
                x = nullptr;
                p = y;
                return;
            }
            j = static_cast<RbNode*>(sub_140aec1b0(j));
        }
        if (Key(j) < k) {
            x = nullptr;
            p = y;
            return;
        }
        x = j;
        p = nullptr;
    };

    if (pos == hdr) {
        if (t->count != 0 && Key(hdr->right) < k) {
            x = nullptr;
            p = hdr->right;
        } else {
            unique_pos();
        }
    } else if (k < Key(pos)) {
        if (pos == hdr->left) {
            x = hdr->left;
            p = hdr->left;
        } else {
            RbNode* before = static_cast<RbNode*>(sub_140aec1b0(pos));
            if (Key(before) < k) {
                if (before->right == nullptr) {
                    x = nullptr;
                    p = before;
                } else {
                    x = pos;
                    p = pos;
                }
            } else {
                unique_pos();
            }
        }
    } else if (Key(pos) < k) {
        if (pos == hdr->right) {
            x = nullptr;
            p = hdr->right;
        } else {
            RbNode* after = static_cast<RbNode*>(sub_140aec260(pos));
            if (k < Key(after)) {
                if (pos->right == nullptr) {
                    x = nullptr;
                    p = pos;
                } else {
                    x = after;
                    p = after;
                }
            } else {
                unique_pos();
            }
        }
    } else {
        x = pos;
        p = nullptr;
    }

    if (p != nullptr) {
        bool left = x != nullptr || p == hdr || k < Key(p);
        sub_140aecde0(left, z, p, hdr);
        ++t->count;
        return &z->base;
    }
    sub_140af1ff0(z, 0x48);
    return x;
}

// 0x14035ba80..0x14035bac0: invokers storing an int into the captured object.
void* StoreInt_100(void** functor, const std::int32_t* v) {
    std::int32_t x = *v;
    void* o = *functor;
    F<std::int32_t>(o, 0x100) = x;
    return o;
}
void* StoreInt_f4(void** functor, const std::int32_t* v) {
    std::int32_t x = *v;
    void* o = *functor;
    F<std::int32_t>(o, 0xf4) = x;
    return o;
}
void* StoreInt_e8(void** functor, const std::int32_t* v) {
    std::int32_t x = *v;
    void* o = *functor;
    F<std::int32_t>(o, 0xe8) = x;
    return o;
}
void* StoreInt_78(void** functor, const std::int32_t* v) {
    std::int32_t x = *v;
    void* o = *functor;
    F<std::int32_t>(o, 0x78) = x;
    return o;
}
void* StoreInt_84(void** functor, const std::int32_t* v) {
    std::int32_t x = *v;
    void* o = *functor;
    F<std::int32_t>(o, 0x84) = x;
    return o;
}

// 0x14035bad0: file exists (_stat64i32 succeeds) for a std::string path.
bool FileExists(void* /*functor*/, const RawString* path) {
    std::uint64_t st[6] = {0, 0, 0, 0, 0, 0};
    return _stat64i32(path->ptr, st) == 0;
}

// 0x14035c660: resolve an item/icon id through the optional std::function at
// +0x2a8, else through the provider at +0x288.
std::uint64_t ResolveById(void* self, std::uint16_t id) {
    if (F<Manager>(self, 0x2b8) != nullptr) {
        std::uint16_t key = id;
        std::uint8_t flag = 0;
        auto inv = F<std::uint32_t (*)(void*, std::uint16_t*, std::uint8_t*)>(self, 0x2c0);
        return inv(static_cast<char*>(self) + 0x2a8, &key, &flag);
    }
    if (F<Manager>(self, 0x298) == nullptr) sub_140b99cb0();
    auto inv = F<void* (*)(void*)>(self, 0x2a0);
    void* p = inv(static_cast<char*>(self) + 0x288);
    return sub_1407958a0(p, id, 0);
}

// 0x14035c6e0: copy constructor of a struct of 8 std::function objects.
void FnArray8Copy(FnRaw* dst, FnRaw* src) {
    struct Guard {
        FnRaw* d;
        int done = 0;  // number of fully constructed members before the current one
        bool armed = true;
        ~Guard() {
            if (!armed) return;
            // the member whose clone threw still has a null manager
            // (members 3 and 2 are destroyed together by the out-of-line
            // pair destructor 0x140191420 once a later member threw)
            int i = done;
            while (i >= 0) {
                if (i == 3 && done > 3) {
                    sub_140191420(&d[2]);
                    i -= 2;
                    continue;
                }
                if (d[i].mgr != nullptr) d[i].mgr(&d[i], &d[i], 3);
                --i;
            }
        }
    } g{dst};
    for (int i = 0; i < 8; ++i) {
        g.done = i;
        Manager m = src[i].mgr;
        dst[i].mgr = nullptr;
        dst[i].inv = nullptr;
        dst[i].storage[0] = nullptr;
        dst[i].storage[1] = nullptr;
        if (m != nullptr) {
            m(&dst[i], &src[i], 2);
            dst[i].mgr = src[i].mgr;
            dst[i].inv = src[i].inv;
        }
    }
    g.armed = false;
}


// 0x140359890: button callback of the legal/terms prompt (VariantList* a2;
// variant[1] is the clicked Entity, its name selects the action).
void OnLegalPromptClick(void* self, char* vlist) {
    VariantRaw* v1 = reinterpret_cast<VariantRaw*>(vlist + 0x48);
    void* ent;
    if (v1->type == 0) {
        v1->type = 6;
        v1->pvoid = nullptr;
        if (v1->sig != nullptr) {
            sub_140088ca0(F<void*>(v1->sig, 8), v1);
            ent = v1->pvoid;
        } else {
            ent = nullptr;
        }
    } else {
        ent = v1->pvoid;
    }
    RawString name;
    name.ptr = name.buf;
    {
        StrGuard gn{&name};
        sub_1400883a0(&name, F<const char*>(ent, 0x28), F<std::uint64_t>(ent, 0x30));
        std::int32_t mode = F<std::int32_t>(self, 0x98);
        std::uint64_t len = name.len;
        const char* entry = nullptr;
        auto u32at = [&](std::uint64_t off) {
            std::uint32_t v;
            std::memcpy(&v, name.ptr + off, 4);
            return v;
        };
        if (mode == 0) {
            bool general = true;
            if (len == 6) {
                std::uint16_t w;
                std::memcpy(&w, name.ptr + 4, 2);
                if (u32at(0) == 0x65636341 && w == 0x7470) {  // "Accept"
                    general = false;
                    if (F<void*>(self, 0x60) != nullptr && F<std::uint8_t>(self, 0xb8) == 0) {
                        void* db = F<void*>(self, 0x28);
                        if (db != nullptr) {
                            VariantRaw def;
                            std::memset(&def, 0, sizeof(def));
                            def.str.ptr = def.str.buf;
                            def.str.buf[0] = 0;
                            def.str.len = 0;
                            def.sig = nullptr;
                            def.type = 9;
                            {
                                std::uint32_t z = 0;
                                std::memcpy(def.data, &z, 4);
                            }
                            RawString key;
                            char alloc_tag;
                            VariantRaw* v;
                            {
                                VariantGuard gd{&def};
                                sub_140075c40(&key, GB_GP(const char, 0x140c2c5ca), &alloc_tag);  // "legal_progress"
                                StrGuard gk{&key};
                                v = static_cast<VariantRaw*>(sub_1405cf700(db, &key, &def));
                                gk.armed = false;
                                sub_140acf650(&key);
                                gd.armed = false;
                            }
                            sub_140622750(&def);
                            // Variant::Set(int32 1)
                            std::int32_t t = v->type;
                            void* sig = v->sig;
                            if (t == 0 || t == 9) {
                                v->type = 9;
                                F<std::int32_t>(v, 0x10) = 1;
                                if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
                            } else {
                                v->type = 0;
                                if (sig != nullptr) {
                                    GB_VCALL(void(void*), sig, 8)(sig);
                                    v->sig = nullptr;
                                }
                                v->type = 9;
                                F<std::int32_t>(v, 0x10) = 1;
                            }
                        }
                        F<std::int32_t>(self, 0xb0) += 1;
                        sub_140089660(F<void*>(self, 0x18));
                        F<std::int32_t>(self, 0xb4) += 1;
                        F<std::uint8_t>(self, 0xb9) = 1;
                        sub_140357130(self);
                    }
                }
            } else if (len == 7) {
                std::uint32_t w;
                std::memcpy(&w, name.ptr + 3, 4);
                if (u32at(0) == 0x6d6d7573 && w == 0x7972616d) {  // "summary"
                    general = false;
                    if (!sub_1400041d0(sub_140008d50())) sub_1403596c0(self, 1);
                }
            }
            if (general && F<void*>(self, 0x60) != nullptr && F<std::uint8_t>(self, 0xb8) == 0) {
                if (sub_140076850(&name, GB_GP(const char, 0x140c2b686))) {
                    entry = GB_GP(const char, 0x140c2d8e0);
                } else if (sub_140076850(&name, GB_GP(const char, 0x140c2b67e))) {
                    entry = GB_GP(const char, 0x140c2d8f8);
                } else if (sub_140076850(&name, GB_GP(const char, 0x140c2b68c))) {
                    entry = GB_GP(const char, 0x140c2d910);
                }
            }
        } else if (mode == 1) {
            if (len == 4 && u32at(0) == 0x6b636142) sub_1403597c0(self);  // "Back"
        } else {
            if (len == 4 && u32at(0) == 0x6b636142) {
                sub_1403597c0(self);
            } else if (F<void*>(self, 0x60) != nullptr && F<std::uint8_t>(self, 0xb8) != 1 && mode == 2) {
                if (sub_140076850(&name, GB_GP(const char, 0x140c2b67e))) {
                    entry = GB_GP(const char, 0x140c2d840);
                } else if (sub_140076850(&name, GB_GP(const char, 0x140c2b686))) {
                    entry = GB_GP(const char, 0x140c2d858);
                }
            }
        }
        if (entry != nullptr) sub_1403571d0(self, entry);
        gn.armed = false;
    }
    StrFree(&name);
}

}  // namespace gt::testharness

GB_HOOK(0x140356990, gt::testharness::EntitySlotErase)
GB_HOOK(0x140356a70, gt::testharness::EntitySlotReallocAppend)
GB_HOOK(0x140356b80, gt::testharness::SendCancelInput)
GB_HOOK(0x140357130, gt::testharness::ClosePrompt)
GB_HOOK(0x1403571d0, gt::testharness::OpenLinkPopup)
GB_HOOK(0x140357900, gt::testharness::OnPromptButton)
GB_HOOK(0x140357a20, gt::testharness::OnLinkPromptClick)
GB_HOOK(0x140357c40, gt::testharness::GetLegalProgress)
GB_HOOK(0x140357d60, gt::testharness::CreatePromptButton)
GB_HOOK(0x140359370, gt::testharness::ResetPrompt)
GB_HOOK(0x1403596c0, gt::testharness::RetirePrompt)
GB_HOOK(0x1403597c0, gt::testharness::PromptAutoClose)
GB_HOOK(0x140359890, gt::testharness::OnLegalPromptClick)
GB_HOOK(0x14035ae80, gt::testharness::LambdaManager_ae80)
GB_HOOK(0x14035aeb0, gt::testharness::MakeFnPair)
GB_HOOK(0x14035af20, gt::testharness::LambdaInvoke_af20)
GB_HOOK(0x14035af30, gt::testharness::LambdaInvoke_af30)
GB_HOOK(0x14035af40, gt::testharness::LambdaManager_af40)
GB_HOOK(0x14035af80, gt::testharness::LambdaManager_af80)
GB_HOOK(0x14035afc0, gt::testharness::LambdaManager_afc0)
GB_HOOK(0x14035b000, gt::testharness::LambdaManager_b000)
GB_HOOK(0x14035b040, gt::testharness::LambdaManager_b040)
GB_HOOK(0x14035b080, gt::testharness::LambdaManager_b080)
GB_HOOK(0x14035b0c0, gt::testharness::LambdaManager_b0c0)
GB_HOOK(0x14035b100, gt::testharness::RbErase30_b100)
GB_HOOK(0x14035b2b0, gt::testharness::RbErase30_b2b0)
GB_HOOK(0x14035b460, gt::testharness::FnMapErase)
GB_HOOK(0x14035b740, gt::testharness::FnMapEmplaceHint)
GB_HOOK(0x14035ba80, gt::testharness::StoreInt_100)
GB_HOOK(0x14035ba90, gt::testharness::StoreInt_f4)
GB_HOOK(0x14035baa0, gt::testharness::StoreInt_e8)
GB_HOOK(0x14035bab0, gt::testharness::StoreInt_78)
GB_HOOK(0x14035bac0, gt::testharness::StoreInt_84)
GB_HOOK(0x14035bad0, gt::testharness::FileExists)
GB_HOOK(0x14035c660, gt::testharness::ResolveById)
GB_HOOK(0x14035c6e0, gt::testharness::FnArray8Copy)
