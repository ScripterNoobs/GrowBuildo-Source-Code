// Batch gt-0217 (index 216, 0x1402fa4f0 .. 0x1402fc130): NativeWorldUI
// (continuation of src/gt/ui/NativeWorldUI_gt-0215.cpp): console input
// history deque, console input enter/backspace/escape handling, the touch
// callback, Update(float) with its five std::function lambdas, and the
// GameMenu entity creation.
//
// All functions were translated from the assembly in
// text/chunks/1402f0310.asm (Hex-Rays used as a hint only).
//
// NativeWorldUI layout used here (GB_FIELD access, offsets from the asm):
//   +0x010  std::function<void()>  "CHAT" touch handler (+0x20 manager, +0x28 invoker)
//   +0x058  void*   signal (touched-entity name)
//   +0x070  void*   signal (console "action|input" packet text)
//   +0x088  void*   argument of 0x1401704c0
//   +0x0a0  void*   argument of 0x140089660
//   +0x0b8  void*   argument of 0x140164b00
//   +0x0c8  std::deque<{Entity*, int32 tick}>: _M_map +0xc8, _M_map_size +0xd0,
//           start {cur +0xd8, first +0xe0, last +0xe8, node +0xf0},
//           finish {cur +0xf8, first +0x100, last +0x108, node +0x110}
//           (16-byte elements, 512-byte nodes, element owns an Entity of 0xf8 bytes)
//   +0x118  Entity*  root GUI entity ("GameMenu")
//   +0x120  Entity*  console input background entity
//   +0x128  Entity*  (receives "OnUpdate")
//   +0x130  Entity*  console input entity
//   +0x138  16 bytes, +0x150 qword, +0x198 16 bytes (cleared together)
//   +0x1f0  float, +0x1f4 float (last update time)
//   +0x1f8  bool, +0x1f9 bool, +0x1fa bool, +0x1fc u16 (bytes 0x1fc/0x1fd),
//   +0x1fd  bool, +0x1fe u8
//   +0x200  int32 gems, +0x204 int32, +0x208 float, +0x20c uint32
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                          // operator new
char* sub_140ad2550(void* str, std::uint64_t* capacity, std::uint64_t old_capacity);  // basic_string::_M_create
void sub_140ad2440(void* dst, const void* src);                   // basic_string::_M_assign
void sub_140075c40(void* str, const char* s, void* alloc);        // std::string(const char*)
void sub_1400883a0(void* str, const char* data, std::uint64_t n); // std::string::_M_construct
void sub_140085a30(void* out, const char* lhs, const void* rhs);  // operator+(const char*, const string&)
[[noreturn]] void sub_140b99a30(const char* msg);                 // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
void sub_140622750(void* variant);                                // Variant::~Variant
void sub_140088ca0(void* sig_impl, void* variant);                // Variant onChanged signal emit
void sub_140627e00(void* variant, const void* str);               // Variant::Set(std::string)
void sub_1400072b0(void* vlist, void* v0, void* v1, void* v2);    // VariantList(Variant, Variant, Variant)
void* sub_140008d50();                                            // GetApp()
std::uint32_t sub_1400eeb70();                                    // tick count
std::uint64_t sub_140164b00(void* p, std::uint32_t flag);
void sub_1401704c0(void* p, float h);
void sub_1405f0550(void* entity);                                 // Entity::~Entity
void sub_1405ea620(void* entity, void* name);                     // Entity::Entity(std::string)
std::uint64_t sub_1405e9390(void* entity, void* func_name, void* vlist);  // call entity function
void sub_1405fab70(void* entity, const float* pos);               // SetPos2DEntity
void sub_1405fae20(void* entity);
void sub_140089660(void* p);
void* sub_140116440(void* entity);                                // input text component
void* sub_1405cfad0(void* var_db, const void* name);              // VariantDB::GetVar
void sub_14009ef10(void* sig, void* str);
void sub_1402fa1e0(void* self);                                   // close keyboard if native focus
void sub_1402f9540(void* self);                                   // CreateConsoleInput
void sub_1402f9f30(void* self);
void sub_1402fa830(void* self);
void sub_1402fadb0(void* self);
void sub_1402f6c80(void* self, void* vlist);                      // OnInput(VariantList*)
// Update(float) lambdas: managers and invokers.
bool sub_1402f6a30(void* dest, const void* src, int op);
bool sub_1402f6920(void* dest, const void* src, int op);
bool sub_1402f6a70(void* dest, const void* src, int op);
bool sub_1402f6950(void* dest, const void* src, int op);
bool sub_1402f6980(void* dest, const void* src, int op);
std::int32_t sub_1402f6910(void* any_data);
float sub_140301f50(void* any_data);
void sub_1402f8a40(void* any_data);
std::uint32_t sub_140301fc0(void* any_data);
void sub_1402f6eb0(void* any_data);
}

namespace gt::ui {

namespace {

using gt::enet::RawStdFunction;
using gt::enet::RawString;
using gt::enet::StdFunctionManager;

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// std::string temporary freed like the inlined destructor.
struct OwnStr {
    RawString s;
    OwnStr() {
        s.p = s.buf;
        s.n = 0;
        s.buf[0] = 0;
    }
    ~OwnStr() {
        if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
    }
    OwnStr(const OwnStr&) = delete;
    OwnStr& operator=(const OwnStr&) = delete;
};

// Local std::string built like the inlined libstdc++ constructor.
struct LocalStr : OwnStr {
    LocalStr(const char* src, std::uint64_t n) {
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
};

constexpr std::uintptr_t kVariantSize = 0x48;

inline void VariantInitEmpty(char* v) {
    F<std::int32_t>(v, 0) = 0;
    F<char*>(v, 0x20) = v + 0x30;
    F<std::uint64_t>(v, 0x28) = 0;
    F<char>(v, 0x30) = 0;
    F<std::uint64_t>(v, 0x40) = 0;
}

// Eight default-constructed Variants (VariantList), destroyed in reverse.
struct VariantList8 {
    alignas(16) char raw[8 * kVariantSize];
    VariantList8() {
        for (int i = 0; i < 8; ++i) VariantInitEmpty(raw + i * kVariantSize);
    }
    ~VariantList8() {
        char* v = raw + 8 * kVariantSize;
        do {
            v -= kVariantSize;
            sub_140622750(v);
        } while (v != raw);
    }
};

// VariantList storage constructed by 0x1400072b0; destroyed only once built.
struct VariantListStorage {
    alignas(16) char raw[8 * kVariantSize];
};
struct VariantListGuard {
    char* raw;
    ~VariantListGuard() {
        char* v = raw + 8 * kVariantSize;
        do {
            v -= kVariantSize;
            sub_140622750(v);
        } while (v != raw);
    }
};

// One temporary Variant.  `string_only` mirrors the landing pad of the
// Variant::Set(std::string) call, which destroys only the string member.
struct TempVariant {
    alignas(16) char raw[kVariantSize];
    bool string_only = false;
    ~TempVariant() {
        if (string_only) {
            char* p = F<char*>(raw, 0x20);
            if (p != raw + 0x30) sub_140af1ff0(p, F<std::uint64_t>(raw, 0x30) + 1);
        } else {
            sub_140622750(raw);
        }
    }
};

struct FnGuard {
    RawStdFunction* f;
    ~FnGuard() {
        if (f->manager != nullptr) f->manager(f, f, 3);
    }
};

// Element of the console input history deque.
inline void DestroyHistoryEntry(void** e) {
    void* p = *e;
    if (p != nullptr) {
        sub_1405f0550(p);
        sub_140af1ff0(p, 0xf8);
    }
}

// unique_ptr<Entity>::reset() style destruction of an owned Entity.
inline void DestroyEntity(void* p) {
    sub_1405f0550(p);
    sub_140af1ff0(p, 0xf8);
}

// std::copy of map node pointers as inlined (memmove for > 1 element).
inline void CopyNodes(void* dst, const void* src, std::int64_t bytes) {
    if (bytes > 8)
        std::memmove(dst, src, static_cast<std::size_t>(bytes));
    else if (bytes == 8)
        *static_cast<void**>(dst) = *static_cast<void* const*>(src);
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1402fa4f0 (822 bytes): clear the console history deque and, when the GUI
// exists, tear down the console input entities.
void NativeWorldUI_ResetConsole(char* self) {
    if (F<std::uint8_t>(self, 0x1fa) != 0) {
        char* e = F<char*>(self, 0x138);
        F<std::uint8_t>(self, 0x1fa) = 0;
        if (e != nullptr) F<std::int32_t>(e, 0xdc) -= 1;
    }
    void** fin_cur = F<void**>(self, 0xf8);
    void*** fin_node = F<void***>(self, 0x110);
    void** start_last = F<void**>(self, 0xe8);
    void*** start_node = F<void***>(self, 0xf0);
    void** fin_first = F<void**>(self, 0x100);
    void** start_cur = F<void**>(self, 0xd8);
    void** start_first = F<void**>(self, 0xe0);

    void*** node_it = start_node + 1;
    bool partial;
    if (node_it < fin_node) {
        for (void*** n = node_it; n < fin_node; ++n) {
            void** e = *n;
            void** end = e + 0x40;
            do {
                DestroyHistoryEntry(e);
                e += 2;
            } while (end != e);
        }
        partial = true;
    } else {
        partial = fin_node != start_node;
    }
    if (partial) {
        for (void** e = start_cur; start_last != e; e += 2) DestroyHistoryEntry(e);
        for (void** e = fin_first; fin_cur != e; e += 2) DestroyHistoryEntry(e);
    } else {
        for (void** e = start_cur; fin_cur != e; e += 2) DestroyHistoryEntry(e);
    }
    void*** end_node = F<void***>(self, 0x110) + 1;
    for (void*** n = node_it; n < end_node; ++n) sub_140af1ff0(*n, 0x200);
    F<void**>(self, 0xf8) = start_cur;
    F<void**>(self, 0x100) = start_first;
    F<void**>(self, 0x108) = start_last;
    F<void***>(self, 0x110) = start_node;

    if (F<void*>(self, 0x118) == nullptr && F<void*>(self, 0x120) == nullptr) return;
    sub_1402fa1e0(self);
    void* p = F<void*>(self, 0x120);
    F<void*>(self, 0x120) = nullptr;
    if (p != nullptr) DestroyEntity(p);
    p = F<void*>(self, 0x118);
    F<std::uint64_t>(self, 0x130) = 0;
    F<void*>(self, 0x118) = nullptr;
    if (p != nullptr) DestroyEntity(p);
    void* arg = F<void*>(self, 0x88);
    F<std::uint64_t>(self, 0x150) = 0;
    F<std::uint64_t>(self, 0x138) = 0;
    F<std::uint64_t>(self, 0x140) = 0;
    F<std::uint64_t>(self, 0x198) = 0;
    F<std::uint64_t>(self, 0x1a0) = 0;
    sub_1401704c0(arg, 0.0f);
    F<std::uint8_t>(self, 0x1f9) = 0;
    F<std::uint16_t>(self, 0x1fc) = 0;
}

// ---------------------------------------------------------------------------
// 0x1402fa830 (931 bytes): close the console input; the background entity
// is renamed "ConsoleInputBGDelete" and pushed to the history deque with the
// time it should be deleted (tick + 1).
void NativeWorldUI_CloseConsoleInput(char* self) {
    sub_1402fa1e0(self);
    sub_140164b00(F<void*>(self, 0xb8), 0);
    char* bg = F<char*>(self, 0x120);
    if (bg != nullptr) {
        {
            LocalStr name("ConsoleInputBGDelete");
            sub_140ad2440(bg + 0x28, &name.s);
        }
        std::int32_t tick = static_cast<std::int32_t>(sub_1400eeb70() + 1);
        char* cur = F<char*>(self, 0xf8);
        char* last = F<char*>(self, 0x108);
        if (cur != last - 0x10) {
            void* e = F<void*>(self, 0x120);
            F<std::int32_t>(cur, 8) = tick;
            F<void*>(cur, 0) = e;
            F<void*>(self, 0x120) = nullptr;
            F<char*>(self, 0xf8) = cur + 0x10;
        } else {
            char* fin_node = F<char*>(self, 0x110);
            char* start_node = F<char*>(self, 0xf0);
            std::int64_t node_bytes = fin_node - start_node;
            std::int64_t nodes = node_bytes >> 3;
            std::uint64_t full = static_cast<std::uint64_t>(nodes) - 1 + (fin_node == nullptr ? 1 : 0);
            std::int64_t size = ((cur - F<char*>(self, 0x100)) >> 4) + static_cast<std::int64_t>(full << 5) +
                                ((F<char*>(self, 0xe8) - F<char*>(self, 0xd8)) >> 4);
            if (size == 0x7ffffffffffffffLL)
                sub_140b99a30(GB_GP(const char, 0x140c1e838));  // "cannot create std::deque larger than max_size()"
            char* map = F<char*>(self, 0xc8);
            std::uint64_t map_size = F<std::uint64_t>(self, 0xd0);
            if (map_size - static_cast<std::uint64_t>((fin_node - map) >> 3) <= 1) {
                std::uint64_t new_num = static_cast<std::uint64_t>(nodes) + 2;
                char* new_start;
                if (new_num + new_num < map_size) {
                    std::int64_t bytes = fin_node + 8 - start_node;
                    new_start = map + ((map_size - new_num) >> 1) * 8;
                    if (new_start < start_node) {
                        CopyNodes(new_start, start_node, bytes);
                    } else {
                        char* dst = new_start + (static_cast<std::uint64_t>(bytes) * 0x1fffffffffffffffull +
                                                 static_cast<std::uint64_t>(node_bytes) + 8);
                        CopyNodes(dst, start_node, bytes);
                    }
                } else {
                    std::uint64_t grow = map_size != 0 ? map_size : 1;
                    std::uint64_t sum = map_size + grow;
                    std::uint64_t new_size = sum + 2;
                    char* new_map = static_cast<char*>(sub_140af2030(new_size * 8));
                    std::int64_t bytes = fin_node + 8 - start_node;
                    new_start = new_map + ((sum - static_cast<std::uint64_t>(nodes)) >> 1) * 8;
                    CopyNodes(new_start, start_node, bytes);
                    sub_140af1ff0(map, map_size * 8);
                    F<char*>(self, 0xc8) = new_map;
                    F<std::uint64_t>(self, 0xd0) = new_size;
                }
                char* first = F<char*>(new_start, 0);
                F<char*>(self, 0xf0) = new_start;
                fin_node = new_start + node_bytes;
                F<char*>(self, 0xe0) = first;
                F<char*>(self, 0xe8) = first + 0x200;
            }
            char** slot = reinterpret_cast<char**>(fin_node + 8);
            char* node = static_cast<char*>(sub_140af2030(0x200));
            *slot = node;
            char* c = F<char*>(self, 0xf8);
            void* e = F<void*>(self, 0x120);
            F<std::int32_t>(c, 8) = tick;
            F<void*>(c, 0) = e;
            F<void*>(self, 0x120) = nullptr;
            F<char**>(self, 0x110) = slot;
            F<char*>(self, 0x100) = node;
            F<char*>(self, 0x108) = node + 0x200;
            F<char*>(self, 0xf8) = node;
        }
    }
    void* arg = F<void*>(self, 0x88);
    F<std::uint64_t>(self, 0x130) = 0;
    F<std::uint8_t>(self, 0x1fd) = 0;
    sub_1401704c0(arg, 0.0f);
}

// ---------------------------------------------------------------------------
// 0x1402fabe0 (463 bytes): touch callback; argument 1 of the VariantList is
// the touched Entity.
void NativeWorldUI_OnTouchEntity(char* self, char* vlist) {
    char* var = vlist + 0x48;
    char* entity;
    if (F<std::int32_t>(var, 0) == 0) {
        F<std::int32_t>(var, 0) = 6;
        F<std::uint64_t>(var, 8) = 0;
        char* sig = F<char*>(var, 0x40);
        if (sig == nullptr) {
            entity = nullptr;
            goto have_entity;
        }
        sub_140088ca0(F<void*>(sig, 8), var);
    }
    entity = F<char*>(var, 8);
have_entity:
    {
        std::uint64_t len = F<std::uint64_t>(entity, 0x30);
        const char* src = F<const char*>(entity, 0x28);
        OwnStr name;
        std::uint64_t cap = len;
        char* dst = name.s.buf;
        if (len > 15) {
            dst = sub_140ad2550(&name.s, &cap, 0);
            name.s.p = dst;
            name.s.cap = cap;
        }
        if (cap == 0)
            *dst = *src;
        else
            std::memcpy(dst, src, cap + 1);
        name.s.n = cap;
        if (cap == 8) {
            if (*reinterpret_cast<const std::uint64_t*>(name.s.p) == 0x6863756f546d6547ull /* "GemTouch" */ &&
                F<std::uint8_t>(self, 0x1fa) != 0)
                return;
        } else if (cap == 4 && *reinterpret_cast<const std::uint32_t*>(name.s.p) == 0x54414843u /* "CHAT" */) {
            RawStdFunction* fn = reinterpret_cast<RawStdFunction*>(self + 0x10);
            if (fn->manager != nullptr) {
                reinterpret_cast<void (*)(void*)>(fn->invoker)(fn);
            } else if (F<void*>(self, 0x120) != nullptr) {
                sub_1402fa830(self);
            } else {
                sub_1402f9540(self);
                void* input = F<void*>(self, 0x130);
                if (input != nullptr) {
                    sub_1405fae20(input);
                    sub_140089660(F<void*>(self, 0xa0));
                }
            }
            return;
        }
        sub_14009ef10(F<void*>(self, 0x58), &name.s);
    }
}

// ---------------------------------------------------------------------------
// 0x1402fadb0 (509 bytes): console input submitted: send
// "action|input\n|text|<text>" and close the input.
void NativeWorldUI_SubmitConsoleInput(char* self) {
    if (F<void*>(self, 0x130) == nullptr) return;
    sub_1402f9f30(self);
    char* comp = static_cast<char*>(sub_140116440(F<void*>(self, 0x130)));
    char* var_db = comp + 0x40;
    OwnStr text;
    {
        LocalStr key("text");
        char* v = static_cast<char*>(sub_1405cfad0(var_db, &key.s));
        sub_1400883a0(&text.s, F<const char*>(v, 0x20), F<std::uint64_t>(v, 0x28));
    }
    {
        LocalStr key("text");
        void* v = sub_1405cfad0(var_db, &key.s);
        OwnStr empty;
        sub_140627e00(v, &empty.s);
    }
    OwnStr out;
    if (text.s.n != 0) {
        sub_140085a30(&out.s, GB_GP(const char, 0x140c1e868), &text.s);  // "action|input\n|text|"
        if (out.s.n != 0) sub_14009ef10(F<void*>(self, 0x70), &out.s);
    }
    sub_1402fa1e0(self);
    F<std::uint8_t>(self, 0x1fd) = 1;
}

// ---------------------------------------------------------------------------
// 0x1402fafb0 (29 bytes): forwards message type 7 to SubmitConsoleInput.
void NativeWorldUI_OnConsoleMessage(char* self, const std::int32_t* msg) {
    if (F<std::uint8_t>(self, 0x1fe) != 1 && msg != nullptr && *msg == 7) sub_1402fadb0(self);
}

// ---------------------------------------------------------------------------
// 0x1402fafd0 (2962 bytes): NativeWorldUI::Update(float).
namespace {
struct GemsAnimState {
    std::uint8_t done;    // +0x00
    float value;          // +0x04
    std::int32_t shown;   // +0x08
    std::uint32_t next;   // +0x0c
};
static_assert(offsetof(GemsAnimState, value) == 0x4);
static_assert(offsetof(GemsAnimState, shown) == 0x8);
static_assert(offsetof(GemsAnimState, next) == 0xc);

inline void SetFn(RawStdFunction* f, std::uint64_t s0, std::uint64_t s1, StdFunctionManager mgr, void* inv) {
    f->storage[0] = s0;
    f->storage[1] = s1;
    f->manager = mgr;
    f->invoker = inv;
}
}  // namespace

void NativeWorldUI_Update(char* self, float t) {
    // Delete history entries whose deletion time has come.
    while (F<void**>(self, 0xf8) != F<void**>(self, 0xd8)) {
        char* app1 = static_cast<char*>(sub_140008d50());
        char* app2 = static_cast<char*>(sub_140008d50());
        void** cur;
        if (F<std::uint8_t>(app2, 0x1e4) != 0) {
            cur = F<void**>(self, 0xd8);
            if (static_cast<std::int32_t>(F<std::uint32_t>(app1, 0x1cc) - F<std::uint32_t>(cur, 8)) < 0) break;
        } else {
            cur = F<void**>(self, 0xd8);
            if (static_cast<std::int32_t>(F<std::uint32_t>(app1, 0x1d4) - F<std::uint32_t>(cur, 8)) < 0) break;
        }
        void* e = *cur;
        if (cur == F<void**>(self, 0xe8) - 2) {
            if (e != nullptr) DestroyEntity(e);
            sub_140af1ff0(F<void*>(self, 0xe0), 0x200);
            void** node = F<void**>(self, 0xf0) + 1;
            void** first = static_cast<void**>(*node);
            F<void**>(self, 0xf0) = node;
            F<void**>(self, 0xe0) = first;
            F<void**>(self, 0xe8) = first + 0x40;
            F<void**>(self, 0xd8) = first;
        } else {
            if (e != nullptr) {
                DestroyEntity(e);
                cur = F<void**>(self, 0xd8);
            }
            F<void**>(self, 0xd8) = cur + 2;
        }
    }

    void* ent128 = F<void*>(self, 0x128);
    if (ent128 != nullptr) {
        VariantList8 vl;
        {
            LocalStr fn("OnUpdate");
            sub_1405e9390(ent128, &fn.s, vl.raw);
        }
    }
    if (F<void*>(self, 0x118) == nullptr) return;
    if (F<std::uint8_t>(self, 0x1fd) != 0) sub_1402fa830(self);
    void* bg = F<void*>(self, 0x120);
    F<float>(self, 0x1f4) = t;
    if (bg != nullptr) {
        alignas(16) float pos[2];
        pos[0] = 0.0f;
        pos[1] = t - F<float>(self, 0x1f0);
        sub_1405fab70(bg, pos);
    }

    if (F<std::uint8_t>(self, 0x1f9) == 0) {
        GemsAnimState st;
        RawStdFunction fn0, fn1, fn2, fn3, fn4;
        std::uint8_t sil = static_cast<std::uint8_t>(F<std::uint8_t>(self, 0x1f8) ^ 1);
        float f208 = F<float>(self, 0x208);
        st.shown = F<std::int32_t>(self, 0x204);
        st.done = sil;
        st.next = F<std::uint32_t>(self, 0x20c);
        // lambda#1 [this] -> gems, lambda#2 -> frame delta, lambda#3 [this, &st],
        // lambda#4 -> tick, lambda#5 -> update.
        SetFn(&fn0, reinterpret_cast<std::uint64_t>(self), 0, sub_1402f6a30,
              reinterpret_cast<void*>(sub_1402f6910));
        SetFn(&fn1, 0, 0, sub_1402f6920, reinterpret_cast<void*>(sub_140301f50));
        SetFn(&fn2, reinterpret_cast<std::uint64_t>(self), reinterpret_cast<std::uint64_t>(&st), sub_1402f6a70,
              reinterpret_cast<void*>(sub_1402f8a40));
        SetFn(&fn3, 0, 0, sub_1402f6950, reinterpret_cast<void*>(sub_140301fc0));
        SetFn(&fn4, 0, 0, sub_1402f6980, reinterpret_cast<void*>(sub_1402f6eb0));
        st.value = f208;
        FnGuard g0{&fn0}, g1{&fn1}, g2{&fn2}, g3{&fn3}, g4{&fn4};
        if (sil != 0) {
            F<std::uint8_t>(self, 0x1f8) = 0;
        } else {
            float diff = static_cast<float>(F<std::int32_t>(self, 0x200)) - f208;
            float ad = __builtin_fabsf(diff);
            float step;
            if (ad >= 1000.0f)
                step = 200.0f;
            else if (ad >= 100.0f)
                step = 20.0f;
            else if (!(ad > 10.0f))
                step = 0.2f;
            else
                step = 2.0f;
            float target = static_cast<float>(sub_1402f6910(&fn0));
            float delta = sub_140301f50(&fn1) * step;
            float cur = st.value;
            float v;
            std::int32_t iv;
            if (cur > target) {
                v = cur - delta;
                if (target > v) {
                    st.value = target;
                    v = target;
                    goto convert;
                }
            } else {
                v = cur + delta;
                if (v > target) {
                    st.value = target;
                    v = target;
                    goto convert;
                }
            }
            st.value = v;
            if (__builtin_isnan(v)) {
                iv = 0;
                goto have_int;
            }
        convert:
            if (v >= 2147483648.0f)
                iv = 0x7fffffff;
            else if (-2147483648.0f >= v)
                iv = static_cast<std::int32_t>(0x80000000u);
            else
                iv = _mm_cvtt_ss2si(_mm_set_ss(v));
        have_int:
            if (st.shown != iv) {
                st.shown = iv;
                if (fn2.manager == nullptr) sub_140b99cb0();
                reinterpret_cast<void (*)(void*)>(fn2.invoker)(&fn2);
                std::uint32_t next = st.next;
                if (fn3.manager == nullptr) sub_140b99cb0();
                if (next < reinterpret_cast<std::uint32_t (*)(void*)>(fn3.invoker)(&fn3)) {
                    if (fn3.manager == nullptr) sub_140b99cb0();
                    st.next = reinterpret_cast<std::uint32_t (*)(void*)>(fn3.invoker)(&fn3) + 50;
                    if (fn4.manager == nullptr) sub_140b99cb0();
                    reinterpret_cast<void (*)(void*)>(fn4.invoker)(&fn4);
                }
                v = st.value;
            }
            if (fn0.manager == nullptr) sub_140b99cb0();
            float gems = static_cast<float>(reinterpret_cast<std::int32_t (*)(void*)>(fn0.invoker)(&fn0));
            std::uint8_t done;
            if (gems == v) {
                st.done = 1;
                done = sil;
            } else {
                done = st.done == 0 ? 1 : 0;
            }
            float value = st.value;
            std::int32_t shown = st.shown;
            std::uint32_t next2 = st.next;
            F<std::int32_t>(self, 0x204) = shown;
            F<std::uint32_t>(self, 0x20c) = next2;
            F<std::uint8_t>(self, 0x1f8) = done;
            F<float>(self, 0x208) = value;
        }
    }

    {
        VariantList8 vl;
        {
            LocalStr fn("OnUpdate");
            sub_1405e9390(F<void*>(self, 0x118), &fn.s, vl.raw);
        }
        void* bg2 = F<void*>(self, 0x120);
        if (bg2 != nullptr) {
            OwnStr fn;
            char alloc;
            sub_140075c40(&fn.s, GB_GP(const char, 0x140c1e87c), &alloc);  // "OnUpdate"
            sub_1405e9390(bg2, &fn.s, vl.raw);
        }
    }
}

// ---------------------------------------------------------------------------
// 0x1402fbb70 (771 bytes): key handler.  Enter (13 / SDLK_KP_ENTER
// 0x40000058) submits or opens the console input, Escape closes the
// keyboard, Backspace forwards a VariantList(6.0f, vec2(0), 8u) to OnInput.
bool NativeWorldUI_OnKey(char* self, std::int32_t key) {
    if (F<void*>(self, 0x118) == nullptr) return false;
    bool enter = key == 0x40000058 || key == 13;
    void* input = F<void*>(self, 0x130);
    if (input != nullptr && input == *GB_G(void**, 0x140d09970)) {
        sub_1402f9f30(self);
        if (enter) {
            sub_1402fadb0(self);
            return enter;
        }
        if (key == 27) {
            sub_1402fa1e0(self);
        } else if (key == 8) {
            VariantListStorage vl;
            {
                TempVariant v0, v1, v2;  // destroyed v2, v1, v0
                VariantInitEmpty(v0.raw);
                F<std::int32_t>(v0.raw, 0) = 1;
                F<float>(v0.raw, 0x10) = 6.0f;
                VariantInitEmpty(v1.raw);
                F<std::int32_t>(v1.raw, 0) = 3;
                F<std::uint64_t>(v1.raw, 0x10) = 0;
                VariantInitEmpty(v2.raw);
                F<std::int32_t>(v2.raw, 0) = 5;
                F<std::uint32_t>(v2.raw, 0x10) = 8;
                sub_1400072b0(vl.raw, v0.raw, v1.raw, v2.raw);
            }
            VariantListGuard g{vl.raw};
            sub_1402f6c80(self, vl.raw);
        }
        return true;
    }
    if (enter) {
        sub_1402f9540(self);
        sub_1405fae20(F<void*>(self, 0x130));
        sub_140089660(F<void*>(self, 0xa0));
        return enter;
    }
    return enter;
}

// ---------------------------------------------------------------------------
// 0x1402fbe80 (688 bytes): text typed while the GUI is shown: command
// prefixes open the console input; with the console focused the text is
// forwarded as VariantList(8.0f, vec2(0), text) to OnInput.
void NativeWorldUI_OnText(char* self, const RawString* text) {
    if (F<void*>(self, 0x118) == nullptr || text->n == 0) return;
    void* input = F<void*>(self, 0x130);
    if (input == nullptr || input != *GB_G(void**, 0x140d09970)) {
        std::uint8_t c = static_cast<std::uint8_t>(text->p[0]);
        bool prefix;
        if (c > 0x3b)
            prefix = c == 0x3e || static_cast<std::int32_t>(static_cast<std::int8_t>(c)) == 0x60;
        else
            prefix = ((0xc00800000002000ull >> c) & 1) != 0;
        if (prefix && *GB_G(void**, 0x140d09970) == nullptr) {
            sub_1402f9540(self);
            sub_1405fae20(F<void*>(self, 0x130));
            sub_140089660(F<void*>(self, 0xa0));
            input = F<void*>(self, 0x130);
        }
        if (input == nullptr || input != *GB_G(void**, 0x140d09970)) return;
    }
    sub_1402f9f30(self);
    VariantListStorage vl;
    {
        TempVariant v0, v1, v2;  // destroyed v2, v1, v0
        VariantInitEmpty(v0.raw);
        F<std::int32_t>(v0.raw, 0) = 1;
        F<float>(v0.raw, 0x10) = 8.0f;
        VariantInitEmpty(v1.raw);
        F<std::int32_t>(v1.raw, 0) = 3;
        F<std::uint64_t>(v1.raw, 0x10) = 0;
        VariantInitEmpty(v2.raw);
        v2.string_only = true;
        sub_140627e00(v2.raw, text);
        v2.string_only = false;
        sub_1400072b0(vl.raw, v0.raw, v1.raw, v2.raw);
    }
    VariantListGuard g{vl.raw};
    sub_1402f6c80(self, vl.raw);
}

// ---------------------------------------------------------------------------
// 0x1402fc130 (225 bytes): recreate the root "GameMenu" entity.
void NativeWorldUI_CreateGameMenu(char* self) {
    if (F<void*>(self, 0x118) == nullptr) return;
    struct NewGuard {
        void* p;
        ~NewGuard() {
            if (p != nullptr) sub_140af1ff0(p, 0xf8);
        }
    } guard{sub_140af2030(0xf8)};
    void* e = guard.p;
    {
        LocalStr name("GameMenu");
        sub_1405ea620(e, &name.s);
        guard.p = nullptr;
        void* old = F<void*>(self, 0x118);
        F<void*>(self, 0x118) = e;
        if (old != nullptr) DestroyEntity(old);
    }
    F<std::uint8_t>(self, 0x1f9) = 1;
    F<std::uint64_t>(self, 0x138) = 0;
    F<std::uint64_t>(self, 0x140) = 0;
    F<std::uint64_t>(self, 0x198) = 0;
    F<std::uint64_t>(self, 0x1a0) = 0;
}

}  // namespace gt::ui

GB_HOOK(0x1402fa4f0, gt::ui::NativeWorldUI_ResetConsole)
GB_HOOK(0x1402fa830, gt::ui::NativeWorldUI_CloseConsoleInput)
GB_HOOK(0x1402fabe0, gt::ui::NativeWorldUI_OnTouchEntity)
GB_HOOK(0x1402fadb0, gt::ui::NativeWorldUI_SubmitConsoleInput)
GB_HOOK(0x1402fafb0, gt::ui::NativeWorldUI_OnConsoleMessage)
GB_HOOK(0x1402fafd0, gt::ui::NativeWorldUI_Update)
GB_HOOK(0x1402fbb70, gt::ui::NativeWorldUI_OnKey)
GB_HOOK(0x1402fbe80, gt::ui::NativeWorldUI_OnText)
GB_HOOK(0x1402fc130, gt::ui::NativeWorldUI_CreateGameMenu)
