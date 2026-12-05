// Batch gt-0019 (work/batches.json index 18): gt-app functions at
// 0x140060f10..0x140062599 operating on the large application/game-logic
// object (same object as batches gt-0018 / gt-0020).  Translated from
// rebuild-asm/text/chunks/140056990.asm (lines 7990-9350); Hex-Rays was used
// only as a hint (it dropped the xmm1/xmm2 pointer coordinates of
// 0x1400619d0 / 0x140061ac0 and mis-rendered the std::function locals of
// 0x140060f10).
//
//   0x140060f10  world GUI reset ("Forcing GUI reset", WorldSpecificGUI, touch)
//   0x140061540  destroy 17 consecutive std::function objects (+0x200..+0x0)
//   0x140061740  identical copy of 0x140061540 (separate LTO instance)
//   0x140061940  destroy std::function objects at +0x88,+0x68,+0x48,+0x20,+0x0
//   0x1400619d0  pointer release (x, y, index) -> 0x1405d3270, button hit test
//   0x140061ac0  pointer release (x, y)        -> 0x1405d3270, button hit test
//   0x140061ba0  lambda invoker: call app std::function<void(bool)>(false),
//                state = 1, then 0x14006d210
//   0x140061bf0  push event {type 6} onto the app event deque at +0x7b8
//   0x140061dd0  "local player controllable" predicate (shared_ptr at +0xe4a8)
//   0x140062020  key down/up: maintain key set at +0x113b0, map SDL keycodes
//                to the player's input bytes +0x179..+0x17f
//
// App fields used (opaque, by offset):
//   +0x1e4   u8                 +0x7b8   std::deque<Event(0x88)>
//   +0xe08   i32 state          +0xe10   u8 event pending
//   +0xb5a8  std::function<void(bool)>
//   +0xb6e8 +0xb980 +0xba28 +0xba30 +0xbab8 +0xc590 +0xd648  pointers
//   +0xbb38  object (0x1402ad230)    +0xc038 object (0x1402d4f40)
//   +0xc298  ptr (modal)        +0xc698  owned GUI object (0xf8 bytes)
//   +0xc6e8 i32, +0xc724 f32, +0xc730 i32
//   +0xc778  object (0x1402f7930 / 0x1402fa4f0 / 0x1402fc220), fields up to +0xc984
//   +0xca00  u8                 +0xd5a8  variant map ("touch")
//   +0xdc00  object (0x1401536d0)
//   +0xe4a8/+0xe4b0  std::shared_ptr<X> (X* first field -> player object)
//   +0xe6a0 u8, +0xe6a8 u8, +0xedbc u8
//   +0x10eac f32                +0x113b0 std::set<int> pressed keys
//   +0x11448 u8[12] pointer-released flags
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                     // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                             // operator delete(void*, size_t)
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                                               // string::_M_dispose
void sub_1400883a0(void* str, const char* src, std::uint64_t len);          // string::_M_construct<true>
void sub_140075c40(void* str, const char* s, void* alloc);                  // string(const char*, const allocator&)
void* sub_140aec890(void* node, void* header);                              // _Rb_tree_rebalance_for_erase
[[noreturn]] void sub_140b99cb0();                                           // std::__throw_bad_function_call
void sub_140077ce0(void* ctrl);                  // _Sp_counted_base::_M_release_last_use_cold
void sub_1400057b0(void* ctrl);                  // _Sp_counted_base::_M_release

// original code
std::uint64_t sub_1405d3270(int phase, float x, float y, int index);
void sub_14006ca50(void* app);
void sub_14006d210(void* app);
void sub_1405c18f0(void* deque, void* event);    // deque<Event>::_M_push_back_aux
void sub_140b6d480(void* event);                 // ~Event
std::uint8_t sub_140675a20(void* obj);
std::uint8_t sub_1402ad230(void* p);
std::uint8_t sub_1402f7930(void* p);
std::uint8_t sub_140061dd0(void* app);
void sub_14009cee0(void* out_pair, void* set, int* key);   // set<int>::_M_insert_unique
void sub_1402d4f40(void* p, void* a2, void* a3, std::uint32_t a4, void* map);
std::uint8_t sub_140621c50();
void* sub_1405cfad0(void* map, void* key);
void sub_140088ca0(void* sig, void* variant);
void sub_1405f0550(void* obj);
void sub_1405ea620(void* obj, void* name);
void sub_1402ea860(void* slot, void* obj);
float sub_140153710();
float sub_1401536d0(void* p);
void sub_1402fa4f0(void* p);
std::uint64_t sub_1402fc220(void* p, int flag);

// lambda managers / invokers of the std::function locals of 0x140060f10
bool sub_1400a2220(void* dst, const void* src, int op);
float sub_1400a2210(const void* data);
bool sub_1400a2250(void* dst, const void* src, int op);
void sub_1400a7ff0(const void* data, void* str);
bool sub_1400a2290(void* dst, const void* src, int op);
void sub_1400a8000(const void* data, const char** name, float* value);
}

namespace gt::app {

namespace {
template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// libstdc++ std::__cxx11::string layout.
struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(RawString) == 0x20);

inline void DisposeInline(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

// libstdc++ std::function layout: _Any_data[16], manager, invoker.
using Manager = bool (*)(void*, const void*, int);
struct FnHolder {
    void* data[2];
    Manager manager;
    void* invoker;
};
static_assert(sizeof(FnHolder) == 0x20);

// Destroys a std::function at `self` when it holds a target (op 3 =
// __destroy_functor), as in the inlined ~function().
inline void DestroyFunction(void* self) {
    Manager m = F<Manager>(self, 0x10);
    if (m != nullptr) m(self, self, 3);
}

struct FnGuard {
    FnHolder* f;
    ~FnGuard() {
        if (f->manager != nullptr) f->manager(f, f, 3);
    }
};

struct StrGuard {
    RawString* s;
    ~StrGuard() { DisposeInline(s); }
};

// Event pushed by 0x140061bf0 (size 0x88 = deque element stride).
struct Event {
    std::int32_t type;
    std::int32_t value_4;
    std::uint8_t value_8[16];
    std::uint32_t value_18;
    std::uint32_t pad_1c;
    RawString text_20;
    std::int32_t value_40;
    std::uint8_t value_44;
    std::uint8_t pad_45[3];
    RawString text_48;
    RawString text_68;
};
static_assert(sizeof(Event) == 0x88);
static_assert(offsetof(Event, text_20) == 0x20);
static_assert(offsetof(Event, value_40) == 0x40);
static_assert(offsetof(Event, text_48) == 0x48);
static_assert(offsetof(Event, text_68) == 0x68);

// std::set<int> node: color/parent/left/right then the key at +0x20.
inline std::uint8_t* NodeLeft(std::uint8_t* n) { return F<std::uint8_t*>(n, 0x10); }
inline std::uint8_t* NodeRight(std::uint8_t* n) { return F<std::uint8_t*>(n, 0x18); }
inline std::int32_t NodeKey(std::uint8_t* n) { return F<std::int32_t>(n, 0x20); }

// set.count(key) as inlined: lower_bound, then (it != end && key(it) <= key).
inline bool SetContains(std::uint8_t* root, std::uint8_t* header, std::int32_t key) {
    std::uint8_t* best = header;
    for (std::uint8_t* n = root; n != nullptr;) {
        if (NodeKey(n) >= key) {
            best = n;
            n = NodeLeft(n);
        } else {
            n = NodeRight(n);
        }
    }
    return best != header && NodeKey(best) <= key;
}

// The hit test shared by 0x1400619d0 and 0x140061ac0 (after 0x1405d3270).
inline void ReleaseHitTest(void* app, float x, float y) {
    if (F<void*>(app, 0xc298) != nullptr) return;
    std::int32_t st = F<std::int32_t>(app, 0xe08);
    if (st == 0) return;
    if (st > 6) {
        if (st == 9) return;
    } else if (st > 0) {
        return;
    }
    float sx = x * GB_G(float, 0x140bba9e4);                  // 1024.0
    sx = sx / static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
    if (!(sx >= GB_G(float, 0x140bba9e8))) return;             // 340.0
    if (!(GB_G(float, 0x140bba9ec) >= sx)) return;             // 684.0
    float sy = y * GB_G(float, 0x140bba9f0);                  // 768.0
    sy = sy / static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    if (!(sy >= GB_G(float, 0x140bba9f4))) return;             // 580.0
    if (!(GB_G(float, 0x140bba9f8) >= sy)) return;             // 633.0
    sub_14006ca50(app);
}
}  // namespace

// ---------------------------------------------------------------------------
// 0x140060f10
std::uint64_t sub_140060f10(void* app, void* a2, void* a3, std::uint32_t a4, std::int32_t a5) {
    {
        // Three std::function locals (libstdc++ layout), built in this order.
        FnHolder fn_scale;    // rsp+0x70: float(), no captures
        fn_scale.data[0] = nullptr;
        fn_scale.data[1] = nullptr;
        fn_scale.manager = &sub_1400a2220;
        fn_scale.invoker = reinterpret_cast<void*>(&sub_1400a2210);
        FnGuard g_scale{&fn_scale};
        FnHolder fn_log;      // rsp+0x90: void(const std::string&), captures app
        fn_log.data[0] = app;
        fn_log.data[1] = nullptr;
        fn_log.manager = &sub_1400a2250;
        fn_log.invoker = reinterpret_cast<void*>(&sub_1400a7ff0);
        FnGuard g_log{&fn_log};
        FnHolder fn_set;      // rsp+0xb0: void(const char*, float), captures app
        fn_set.data[0] = app;
        fn_set.data[1] = nullptr;
        fn_set.manager = &sub_1400a2290;
        fn_set.invoker = reinterpret_cast<void*>(&sub_1400a8000);
        FnGuard g_set{&fn_set};

        if (GB_G(std::uint8_t, 0x140dec440) != 0) {
            GB_G(std::uint8_t, 0x140dec440) = 0;
            {
                RawString msg;
                msg.ptr = msg.buf;
                std::uint64_t n = 0x11;
                msg.ptr = static_cast<char*>(sub_140ad2550(&msg, &n, 0));
                msg.cap = n;
                std::memcpy(msg.ptr, "Forcing GUI reset", 0x11);
                msg.len = n;
                msg.ptr[n] = 0;
                StrGuard g_msg{&msg};
                if (fn_log.manager == nullptr) sub_140b99cb0();
                reinterpret_cast<void (*)(const void*, void*)>(fn_log.invoker)(&fn_log, &msg);
            }
            using SetFn = void (*)(const void*, const char**, float*);
            using ScaleFn = float (*)(const void*);
            float value = 0.0f;
            const char* name = GB_GP(const char, 0x140bb9fec);  // "defaultScrollProgress"
            if (fn_set.manager == nullptr) sub_140b99cb0();
            reinterpret_cast<SetFn>(fn_set.invoker)(&fn_set, &name, &value);
            if (fn_scale.manager == nullptr) sub_140b99cb0();
            float k = GB_G(float, 0x140bba268);                   // 0.7f
            float r = reinterpret_cast<ScaleFn>(fn_scale.invoker)(&fn_scale);
            name = GB_GP(const char, 0x140bba002);                // "defaultInventoryHeight"
            value = r * k;
            if (fn_set.manager == nullptr) sub_140b99cb0();
            reinterpret_cast<SetFn>(fn_set.invoker)(&fn_set, &name, &value);
            if (fn_scale.manager == nullptr) sub_140b99cb0();
            r = reinterpret_cast<ScaleFn>(fn_scale.invoker)(&fn_scale);
            value = r * k;
            name = GB_GP(const char, 0x140bba019);                // "defaultLogHeight"
            if (fn_set.manager == nullptr) sub_140b99cb0();
            reinterpret_cast<SetFn>(fn_set.invoker)(&fn_set, &name, &value);
        }
        // g_set, g_log, g_scale destroy the functions in this order.
    }

    void* map = &F<std::uint8_t>(app, 0xd5a8);
    sub_1402d4f40(&F<std::uint8_t>(app, 0xc038), a2, a3, a4, map);

    bool reset_gui = true;
    if (sub_140621c50() != 0) {
        RawString key;
        std::uint8_t alloc_dummy[8];
        sub_140075c40(&key, GB_GP(const char, 0x140bb6ff6), alloc_dummy);  // "touch"
        StrGuard g_key{&key};
        std::uint8_t* var = static_cast<std::uint8_t*>(sub_1405cfad0(map, &key));
        if (F<std::int32_t>(var, 0) == 0) {
            F<std::int32_t>(var, 0) = 5;
            F<std::int32_t>(var, 0x10) = 0;
            void* sig = F<void*>(var, 0x40);
            if (sig == nullptr) {
                reset_gui = false;
            } else {
                sub_140088ca0(F<void*>(sig, 8), var);
            }
        }
        if (reset_gui && F<std::int32_t>(var, 0x10) == 0) reset_gui = false;
    }

    if (reset_gui) {
        void* old = F<void*>(app, 0xc698);
        F<void*>(app, 0xc698) = nullptr;
        if (old != nullptr) {
            sub_1405f0550(old);
            sub_140af1ff0(old, 0xf8);
        }
        F<std::int32_t>(app, 0xc6e8) = 0;
        F<std::uint32_t>(app, 0xc724) = 0x3f800000u;  // 1.0f
        F<std::int32_t>(app, 0xc730) = 100;
        void* gui = sub_140af2030(0xf8);
        {
            struct NewGuard {
                void* p;
                bool armed;
                ~NewGuard() {
                    if (armed) sub_140af1ff0(p, 0xf8);
                }
            } g_new{gui, true};
            RawString name;
            std::uint8_t alloc_dummy[8];
            sub_140075c40(&name, GB_GP(const char, 0x140bba02a), alloc_dummy);  // "WorldSpecificGUI"
            {
                StrGuard g_name{&name};
                sub_1405ea620(gui, &name);
                g_new.armed = false;
            }
        }
        void* prev = F<void*>(app, 0xc698);
        F<void*>(app, 0xc698) = gui;
        if (prev != nullptr) {
            sub_1405f0550(prev);
            sub_140af1ff0(prev, 0xf8);
            gui = F<void*>(app, 0xc698);
        }
        sub_1402ea860(&F<std::uint8_t>(app, 0xc698), gui);
    }

    F<std::uint8_t>(app, 0xe6a0) = 0;
    F<std::uint8_t>(app, 0xe6a8) = 0;
    void* obj = &F<std::uint8_t>(app, 0xc778);
    float t = sub_140153710();
    float v = sub_1401536d0(&F<std::uint8_t>(app, 0xdc00));
    float pos0 = F<float>(app, 0x10eac);
    sub_1402fa4f0(obj);
    F<std::int32_t>(app, 0xc978) = a5;
    F<float>(app, 0xc960) = pos0;
    F<float>(app, 0xc964) = t;
    F<float>(app, 0xc96c) = v;
    float fa5 = static_cast<float>(a5);
    F<float>(app, 0xc980) = fa5;
    std::int32_t ia5 = 0x7fffffff;
    if (!(fa5 >= GB_G(float, 0x140bba26c))) {           // 2147483648.0
        if (GB_G(float, 0x140bba270) >= fa5) {          // -2147483648.0
            ia5 = static_cast<std::int32_t>(0x80000000u);
        } else {
            ia5 = static_cast<std::int32_t>(fa5);       // cvttss2si
        }
    }
    F<std::int32_t>(app, 0xc97c) = ia5;
    F<std::int32_t>(app, 0xc984) = 0;
    F<std::uint8_t>(app, 0xc970) = 0;
    return sub_1402fc220(obj, 1);
}

// ---------------------------------------------------------------------------
// 0x140061540 / 0x140061740: destroy std::function objects at +0x200 .. +0x0.
void sub_140061540(void* self) {
    for (int off = 0x200; off >= 0; off -= 0x20) DestroyFunction(&F<std::uint8_t>(self, off));
}

void sub_140061740(void* self) {
    for (int off = 0x200; off >= 0; off -= 0x20) DestroyFunction(&F<std::uint8_t>(self, off));
}

// 0x140061940
void sub_140061940(void* self) {
    DestroyFunction(&F<std::uint8_t>(self, 0x88));
    DestroyFunction(&F<std::uint8_t>(self, 0x68));
    DestroyFunction(&F<std::uint8_t>(self, 0x48));
    DestroyFunction(&F<std::uint8_t>(self, 0x20));
    DestroyFunction(&F<std::uint8_t>(self, 0x00));
}

// ---------------------------------------------------------------------------
// 0x1400619d0: (app, x [xmm1], y [xmm2], index [r9d]); r8 is not used.
void sub_1400619d0(void* app, float x, float y, std::uint32_t index) {
    if (index > 0xb) return;
    F<std::uint8_t>(app, 0x11448 + static_cast<std::uint64_t>(index)) = 1;
    sub_1405d3270(0, x, y, static_cast<std::int32_t>(index));
    ReleaseHitTest(app, x, y);
}

// 0x140061ac0: (app, x [xmm1], y [xmm2]).
void sub_140061ac0(void* app, float x, float y) {
    F<std::uint8_t>(app, 0x11448) = 1;
    sub_1405d3270(0, x, y, 0);
    ReleaseHitTest(app, x, y);
}

// ---------------------------------------------------------------------------
// 0x140061ba0: std::function invoker of a lambda capturing the app pointer.
void sub_140061ba0(void** closure) {
    std::uint8_t* app = static_cast<std::uint8_t*>(*closure);
    bool arg = false;
    if (F<void*>(app, 0xb5b8) == nullptr) sub_140b99cb0();
    F<void (*)(void*, bool*)>(app, 0xb5c0)(app + 0xb5a8, &arg);
    std::uint8_t* a = static_cast<std::uint8_t*>(*closure);
    F<std::int32_t>(a, 0xe08) = 1;
    F<std::uint8_t>(a, 0xca00) = 1;
    sub_14006d210(a);
}

// ---------------------------------------------------------------------------
// 0x140061bf0: deque<Event>::push_back(Event{6}) at +0x7b8, flag +0xe10.
void sub_140061bf0(void* app) {
    Event local;
    // Only type and the three strings are initialised; the remaining fields
    // are copied from uninitialised stack like in the original.  The empty
    // asm marks them as written so that the copy is well-defined.
    asm("" : "=m"(local.value_4), "=m"(local.value_8), "=m"(local.value_18),
             "=m"(local.value_40), "=m"(local.value_44));
    local.text_20.ptr = local.text_20.buf;
    local.text_20.len = 0;
    local.text_20.buf[0] = 0;
    local.text_48.ptr = local.text_48.buf;
    local.text_48.buf[0] = 0;
    local.text_48.len = 0;
    local.text_68.ptr = local.text_68.buf;
    local.text_68.buf[0] = 0;
    local.text_68.len = 0;
    local.type = 6;

    struct LocalGuard {
        Event* e;
        bool armed;
        ~LocalGuard() {
            if (armed) sub_140b6d480(e);
        }
    } g_local{&local, true};

    Event* cur = F<Event*>(app, 0x7e8);
    if (cur == reinterpret_cast<Event*>(F<std::uint8_t*>(app, 0x7f8) - 0x88)) {
        sub_1405c18f0(&F<std::uint8_t>(app, 0x7b8), &local);
    } else {
        struct ElemGuard {
            RawString* s;
            bool armed;
            ~ElemGuard() {
                if (armed) sub_140acf650(s);
            }
        };
        cur->type = 6;
        cur->value_4 = local.value_4;
        cur->text_20.ptr = cur->text_20.buf;
        std::memcpy(cur->value_8, local.value_8, 16);
        cur->value_18 = local.value_18;
        sub_1400883a0(&cur->text_20, local.text_20.ptr, 0);
        ElemGuard g20{&cur->text_20, true};
        cur->value_40 = local.value_40;
        cur->value_44 = local.value_44;
        cur->text_48.ptr = cur->text_48.buf;
        sub_1400883a0(&cur->text_48, local.text_48.ptr, local.text_48.len);
        ElemGuard g48{&cur->text_48, true};
        cur->text_68.ptr = cur->text_68.buf;
        sub_1400883a0(&cur->text_68, local.text_68.ptr, local.text_68.len);
        g48.armed = false;
        g20.armed = false;
        F<std::uint8_t*>(app, 0x7e8) += 0x88;
    }
    F<std::uint8_t>(app, 0xe10) = 1;
    g_local.armed = false;
    DisposeInline(&local.text_68);
    DisposeInline(&local.text_48);
    DisposeInline(&local.text_20);
}

// ---------------------------------------------------------------------------
// 0x140061dd0: copies the shared_ptr at +0xe4a8 for the duration of the test.
std::uint8_t sub_140061dd0_impl(std::uint8_t* app) {
    std::uint8_t* ctrl = F<std::uint8_t*>(app, 0xe4b0);
    void** obj = F<void**>(app, 0xe4a8);
    if (ctrl != nullptr) {
        std::int32_t old = __atomic_fetch_add(&F<std::int32_t>(ctrl, 8), 1, __ATOMIC_ACQ_REL);
        if (old == 0x7fffffff) __builtin_trap();
    }

    std::uint8_t result = 0;
    if (obj != nullptr) {
        bool check_state;
        if (F<void*>(*obj, 0x2c8) == nullptr) {
            std::uint8_t r = sub_140675a20(obj);
            if (r == 0) {
                result = r;
                check_state = false;
            } else {
                check_state = true;
            }
        } else {
            check_state = true;
        }
        if (check_state && F<std::int32_t>(app, 0xe08) == 6) {
            std::uint8_t flag = F<std::uint8_t>(app, 0xedbc);
            result = flag;
            if (flag != 0) {
                std::uint8_t busy = sub_1402ad230(app + 0xbb38);
                result = busy;
                if (busy != 0) {
                    result = 0;
                } else {
                    void** p = F<void**>(app, 0xbab8);
                    if ((p == nullptr || *p == nullptr) && F<void*>(app, 0xd648) == nullptr &&
                        F<void*>(app, 0xb6e8) == nullptr && F<void*>(app, 0xb980) == nullptr) {
                        std::uint8_t* q = F<std::uint8_t*>(app, 0xba28);
                        if ((q == nullptr || F<std::uint8_t>(q, 0x1b9) == 0) &&
                            F<void*>(app, 0xba30) == nullptr && F<void*>(app, 0xc590) == nullptr) {
                            if (sub_1402f7930(app + 0xc778) == 0)
                                result = static_cast<std::uint8_t>(F<std::uint8_t>(app, 0x1e4) ^ 1);
                        }
                    }
                }
            }
        }
    }

    if (ctrl != nullptr) {
        // _Sp_counted_base::_M_release (combined use/weak count fast path).
        if (F<std::uint64_t>(ctrl, 8) == 0x100000001ull) {
            F<std::uint64_t>(ctrl, 8) = 0;
            GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
            GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
        } else if (__atomic_sub_fetch(&F<std::int32_t>(ctrl, 8), 1, __ATOMIC_ACQ_REL) == 0) {
            sub_140077ce0(ctrl);
        }
    }
    return result;
}

std::uint8_t sub_140061dd0(void* app) {
    return sub_140061dd0_impl(static_cast<std::uint8_t*>(app));
}

// ---------------------------------------------------------------------------
// 0x140062020: (app, SDL keycode, down).
void sub_140062020(void* app_v, std::int32_t key, std::uint8_t down) {
    std::uint8_t* app = static_cast<std::uint8_t*>(app_v);
    std::int32_t key_slot = key;   // [rsp+0x68], passed by address to insert
    std::uint8_t inserted = down;
    std::uint8_t* header = app + 0x113b8;
    if (key == 0) {
        inserted = 0;
    } else if (down != 0) {
        struct {
            void* it;
            std::uint8_t ok;
            std::uint8_t pad[7];
        } res;
        sub_14009cee0(&res, app + 0x113b0, &key_slot);
        inserted = res.ok;
    } else {
        std::uint8_t* n = F<std::uint8_t*>(app, 0x113c0);
        if (n != nullptr) {
            std::uint8_t* best = header;
            while (n != nullptr) {
                if (key > NodeKey(n)) {
                    n = NodeRight(n);
                } else {
                    best = n;
                    n = NodeLeft(n);
                }
            }
            if (header != best && key >= NodeKey(best)) {
                void* node = sub_140aec890(best, header);
                sub_140af1ff0(node, 0x28);
                F<std::uint64_t>(app, 0x113d8) -= 1;
            }
        }
    }

    std::uint8_t* ctrl = F<std::uint8_t*>(app, 0xe4b0);
    void** obj = F<void**>(app, 0xe4a8);
    if (ctrl != nullptr) {
        std::int32_t old = __atomic_fetch_add(&F<std::int32_t>(ctrl, 8), 1, __ATOMIC_ACQ_REL);
        if (old == 0x7fffffff) __builtin_trap();
    }
    if (obj != nullptr) {
        std::uint8_t ok = ::sub_140061dd0(app);
        std::uint8_t* pl = static_cast<std::uint8_t*>(*obj);
        std::uint8_t last;
        if (ok == 0) {
            F<std::uint32_t>(pl, 0x179) = 0;
            F<std::uint16_t>(pl, 0x17d) = 0;
            last = ok;
        } else {
            if (key == 0x20 && inserted != 0 && F<void*>(pl, 0x2c8) != nullptr &&
                F<std::uint8_t>(pl, 0x158) != 0) {
                std::uint64_t c = F<std::uint64_t>(pl, 0x2d8);
                if (c <= 0x7ffffffffffffffeull) F<std::uint64_t>(pl, 0x2d8) = c + 1;
            }
            std::uint8_t* root = F<std::uint8_t*>(app, 0x113c0);
            if (root == nullptr) {
                F<std::uint32_t>(pl, 0x179) = 0;
                F<std::uint16_t>(pl, 0x17d) = 0;
                last = 0;
            } else {
                std::uint8_t v13 = ok;
                F<std::uint8_t>(pl, 0x179) = SetContains(root, header, 0x20) ? 1 : 0;
                F<std::uint8_t>(pl, 0x17a) = SetContains(root, header, 0x40000050)
                                                 ? v13 : (SetContains(root, header, 0x61) ? 1 : 0);
                F<std::uint8_t>(pl, 0x17b) = SetContains(root, header, 0x4000004f)
                                                 ? v13 : (SetContains(root, header, 0x64) ? 1 : 0);
                F<std::uint8_t>(pl, 0x17c) = SetContains(root, header, 0x40000052)
                                                 ? v13 : (SetContains(root, header, 0x77) ? 1 : 0);
                F<std::uint8_t>(pl, 0x17d) = SetContains(root, header, 0x40000051)
                                                 ? v13 : (SetContains(root, header, 0x73) ? 1 : 0);
                if (!SetContains(root, header, 0x0d))
                    v13 = SetContains(root, header, 0x40000058) ? 1 : 0;
                F<std::uint8_t>(pl, 0x17e) = v13;
                last = SetContains(root, header, 0x1b) ? 1 : 0;
            }
        }
        F<std::uint8_t>(pl, 0x17f) = last;
    }
    if (ctrl != nullptr) sub_1400057b0(ctrl);
}

}  // namespace gt::app

GB_HOOK(0x140060f10, gt::app::sub_140060f10)
GB_HOOK(0x140061540, gt::app::sub_140061540)
GB_HOOK(0x140061740, gt::app::sub_140061740)
GB_HOOK(0x140061940, gt::app::sub_140061940)
GB_HOOK(0x1400619d0, gt::app::sub_1400619d0)
GB_HOOK(0x140061ac0, gt::app::sub_140061ac0)
GB_HOOK(0x140061ba0, gt::app::sub_140061ba0)
GB_HOOK(0x140061bf0, gt::app::sub_140061bf0)
GB_HOOK(0x140061dd0, gt::app::sub_140061dd0)
GB_HOOK(0x140062020, gt::app::sub_140062020)
