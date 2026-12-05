// Batch gt-0060 (work/batches.json index 59): gt-app functions of the
// options / "Personal Settings" menu controller, 0x1401060d0..0x14010b5aa.
// Translated from rebuild-asm/text/chunks/1401060d0.asm (lines 2205-2816,
// 3884-4338); Hex-Rays used only as a hint.
//
//   0x140108e60  menu controller OnUpdate: forwards "OnUpdate" to the owned
//                menu entities, runs the keyboard-controls / hotkey editor
//                state machine, expires timed popups (500 ms), touch toggle
//   0x14010ae60  menu button click handler (entity name dispatch: Back,
//                keyboard_controls, Parental, check_* option toggles,
//                support/privacy/terms/eula, numeric skin colour buttons)
//   0x14010b460  std::function _M_manager of a locally stored functor
//   0x14010b4a0  std::function _M_manager of a locally stored functor
//   0x14010b5a0  sized operator delete(p, 0x18) thunk (deleting destructor)
//
// Controller fields used (opaque, by offset; object built by original code):
//   +0x90  std::function<void(bool)> (fullscreen toggle callback)
//   +0xb0/+0xb8  std::vector<{Entity* (0xf8 owned), u32 time}> timed popups
//   +0xc8  variant map (options)
//   +0x168 Entity* menu root (owned, 0xf8)   +0x170/+0x178/+0x180 Entity*
//   +0x1c0..+0x328  15 x 0x18 hotkey records, +0x328 optional<...> of
//                   15 x 0x18 vectors at +0x330, optional<vector> +0x4b8,
//                   std::string +0x4d8
//   +0x4f8 i32  +0x500 Entity* keyboard menu  +0x518 u32 time
//   +0x51c u8 open-keyboard request  +0x51d u8 keyboard menu closing
//   +0x548/+0x550 vector<u32> skin colours
//   +0x564/+0x568/+0x570/+0x578 u32 times, +0x57c/+0x57e/+0x583/+0x584/+0x585 u8
//   +0x5e8 object passed to 0x140006e40
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void sub_140acf650(void* str);                                        // string::_M_dispose
void sub_1400883a0(void* str, const char* src, std::uint64_t len);   // string::_M_construct<true>
void sub_140075c40(void* str, const char* s, void* alloc);           // string(const char*, const allocator&)
[[noreturn]] void sub_140b99cb0();                                    // std::__throw_bad_function_call

// original code
std::uint8_t sub_140076850(void* str, const char* s);    // string == const char*
std::uint32_t sub_1400eeb70();                           // current tick (ms)
void* sub_1400eeb20(void* variant);                      // Variant -> Entity*
void* sub_1405cfad0(void* map, void* key);               // map<string, Variant>::operator[]
void sub_140088ca0(void* sig, void* variant);            // variant changed signal
std::uint8_t sub_1405f62e0(void* entity);                // checkbox state
void sub_140105860(void* self);
void sub_140103f10(void* self, void* entity);
void sub_1405f1340(void* entity);
void sub_140101df0(void* out_str, void* self);
void sub_1401098f0(void* self, std::uint32_t verify);
void sub_1401044c0(void* self, void* name);
std::uint32_t sub_14010dfa0(const char* s);
void sub_140101b00(void* self, void* entity);
void sub_1405e9590(void* entity, void* fn_name);         // call entity function by name
void sub_1405faaa0(void* out_pos, void* entity);
void sub_1405fab70(void* entity, void* pos);
void sub_1405f0550(void* entity);                        // ~Entity
void sub_14010ec90(void* self);
void sub_140006e40(void* p);
void sub_1401060d0(void* self, std::uint32_t a, std::uint32_t b);
void sub_14032c4b0(void* self);
std::uint8_t sub_140621c50();
void sub_14032ac20(void* self);
void sub_1405eda80(void* entity, std::uint32_t flag);
void sub_140322d40(void* dst, void* src);
void sub_140322750(void* out_str, void* records);
void sub_140627e00(void* variant, void* str);
void sub_140101db0(void* self);
void sub_14008aa50(void* entity_slot);
void sub_14010ba20(void* obj);                           // holder deleting dtor (compared only)
void sub_1400014a0(void* obj);                           // default _M_destroy (compared only)
}

namespace gt::ui {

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

// _M_dispose via the original out-of-line member (cleanup / explicit calls).
struct StrGuard {
    RawString* s;
    ~StrGuard() { sub_140acf650(s); }
};

// Inline _M_dispose (as emitted by the original in 0x140108e60).
inline void DisposeInline(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}
struct InlineStrGuard {
    RawString* s;
    ~InlineStrGuard() { DisposeInline(s); }
};

inline const char* Lit(std::uintptr_t va) { return GB_GP(const char, va); }

// Variant (0x48+): +0 type, +0x10 value, +0x40 signal holder (sig at +8).
inline void VariantSetU32(void* var, std::uint32_t v) {
    F<std::uint32_t>(var, 0x10) = v;
    void* sig = F<void*>(var, 0x40);
    F<std::int32_t>(var, 0) = 5;
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
}

inline void DeleteEntity(void* e) {
    sub_1405f0550(e);
    sub_140af1ff0(e, 0xf8);
}

// Calls entity->"OnUpdate" with a std::string built by string(const char*).
inline void CallOnUpdate(void* entity) {
    RawString s;
    char alloc;
    sub_140075c40(&s, Lit(0x140bd5f3f), &alloc);
    InlineStrGuard g{&s};
    sub_1405e9590(entity, &s);
}

// Restarts the timer comparisons: (u32)(now - t) > limit.
inline bool Elapsed(std::uint32_t t, std::uint32_t limit) {
    return static_cast<std::uint32_t>(sub_1400eeb70() - t) > limit;
}
}  // namespace

// 0x140108e60
void MenuController_OnUpdate(char* app) {
    std::uint32_t tick_open = 0;
    {
        void* e = F<void*>(app, 0x168);
        if (e != nullptr) CallOnUpdate(e);
    }
    {
        void* e = F<void*>(app, 0x500);
        if (e == nullptr) goto L9420;
        CallOnUpdate(e);
        if (F<std::uint8_t>(app, 0x51c) != 0) goto L942d;
    }
L8f1c:
    if (F<void*>(app, 0x500) == nullptr) goto L8f41;
L8f26:
    if (F<std::uint8_t>(app, 0x51d) != 0) {
        if (Elapsed(F<std::uint32_t>(app, 0x518), 0x1f3)) sub_14032c4b0(app);
        goto L8f41;
    }
    if (F<std::int32_t>(app, 0x4f8) != 0) {
        std::uint32_t now = sub_1400eeb70();
        std::int32_t mode = F<std::int32_t>(app, 0x4f8);
        sub_140103f10(app, F<void*>(app, 0x500));
        if (mode == 1) {
            for (char* r = app + 0x1c0; r != app + 0x328; r += 0x18) sub_140322d40(r, r + 0x170);
            RawString s;
            char alloc;
            sub_140075c40(&s, Lit(0x140bd66f0), &alloc);  // "desktop_hotkeys"
            void* var;
            {
                StrGuard g{&s};
                var = sub_1405cfad0(app + 0xc8, &s);
            }
            if (F<std::int32_t>(var, 0) != 2) {
                void** holder = F<void**>(var, 0x40);
                F<std::int32_t>(var, 0) = 0;
                if (holder != nullptr) {
                    using Fn = void (*)(void*);
                    Fn del = reinterpret_cast<Fn*>(holder[0])[1];
                    if (reinterpret_cast<void*>(del) == reinterpret_cast<void*>(&sub_14010ba20)) {
                        char* cb = static_cast<char*>(holder[2]);
                        holder[0] = GB_GP(void, 0x140bd6720);
                        if (cb != nullptr &&
                            __atomic_sub_fetch(reinterpret_cast<std::int32_t*>(cb + 8), 1, __ATOMIC_ACQ_REL) == 0) {
                            GB_VCALL(void(void*), cb, 0x10)(cb);
                            if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(cb + 0xc), 1,
                                                   __ATOMIC_ACQ_REL) == 0) {
                                Fn destroy = GB_VCALL(void(void*), cb, 0x18);
                                if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0))
                                    GB_VCALL(void(void*), cb, 0x8)(cb);
                                else
                                    destroy(cb);
                            }
                        }
                        sub_140af1ff0(holder, 0x18);
                    } else {
                        del(holder);
                    }
                    F<void*>(var, 0x40) = nullptr;
                }
            }
            sub_140322750(&s, app + 0x1c0);
            {
                StrGuard g{&s};
                sub_140627e00(var, &s);
            }
            sub_140101db0(app);
        }
        F<std::uint8_t>(app, 0x51d) = 1;
        void* km = F<void*>(app, 0x500);
        F<std::uint32_t>(app, 0x518) = now;
        sub_1405f1340(km);
        sub_1405eda80(F<void*>(app, 0x500), 0);
        goto L8f41;
    }
    goto L8f41;

L9420:
    if (F<std::uint8_t>(app, 0x51c) == 0) goto L8f41;
L942d: {
    F<std::uint8_t>(app, 0x51c) = 0;
    tick_open = sub_1400eeb70();
    if (sub_140621c50() == 0) goto L8f1c;
    void* root = F<void*>(app, 0x168);
    if (root == nullptr) goto L8f1c;
    if (F<std::uint8_t>(app, 0x57c) != 0) goto L8f1c;
    void* e178 = F<void*>(app, 0x178);
    void* km = F<void*>(app, 0x500);
    if (e178 != nullptr) {
        if (km != nullptr) goto L8f26;
        goto L8f41;
    }
    if (F<void*>(app, 0x170) != nullptr) {
        if (km != nullptr) goto L8f26;
        goto L8f41;
    }
    if (km != nullptr) goto L8f26;
    sub_140103f10(app, root);
    if (F<std::uint8_t>(app, 0x328) != 0) {
        // destroy the engaged optional at +0x328
        if (F<char*>(app, 0x4d8) != app + 0x4e8)
            sub_140af1ff0(F<char*>(app, 0x4d8), F<std::uint64_t>(app, 0x4e8) + 1);
        if (F<std::uint8_t>(app, 0x4b8) != 0) {
            char* p = F<char*>(app, 0x4c0);
            if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(F<char*>(app, 0x4d0) - p));
        }
        char* v = app + 0x498;
        do {
            char* p = F<char*>(v, -0x18);
            v -= 0x18;
            if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(F<char*>(v, 0x10) - p));
        } while (app + 0x330 != v);
    }
    std::memset(app + 0x330, 0, 0x1d0);
    F<char*>(app, 0x4d8) = app + 0x4e8;
    F<std::uint8_t>(app, 0x328) = 1;
    for (char* r = app + 0x330; r != app + 0x498; r += 0x18) sub_140322d40(r, r - 0x170);
    sub_14032ac20(app);
    F<std::uint32_t>(app, 0x518) = tick_open;
    sub_1405eda80(F<void*>(app, 0x500), 1);
    goto L8f1c;
}

L8f41:
    {
        void* e = F<void*>(app, 0x178);
        if (e != nullptr) CallOnUpdate(e);
    }
    {
        void* e = F<void*>(app, 0x180);
        if (e != nullptr) CallOnUpdate(e);
    }
    if (F<void*>(app, 0x170) != nullptr) {
        void* root = F<void*>(app, 0x168);
        void* e = F<void*>(app, 0x170);
        if (root != nullptr) {
            alignas(8) std::uint8_t pos[32];
            sub_1405faaa0(pos, root);
            sub_1405fab70(F<void*>(app, 0x170), pos);
            e = F<void*>(app, 0x170);
        }
        CallOnUpdate(e);
    }

    {
        char* it = F<char*>(app, 0xb0);
        char* end = F<char*>(app, 0xb8);
        if (it == end) goto L91d0;
        do {
            void* root = F<void*>(app, 0x168);
            if (root != nullptr) {
                alignas(8) std::uint8_t pos[32];
                sub_1405faaa0(pos, root);
                sub_1405fab70(F<void*>(it, 0), pos);
            }
            void* e = F<void*>(it, 0);
            RawString s;
            s.ptr = s.buf;
            std::memcpy(s.buf, "OnUpdate", 8);
            s.buf[8] = 0;
            s.len = 8;
            {
                InlineStrGuard g{&s};
                sub_1405e9590(e, &s);
            }
            it += 0x10;
        } while (end != it);

        // std::remove_if(begin, end, expired) + erase
        char* last = F<char*>(app, 0xb8);
        char* first = F<char*>(app, 0xb0);
        if (first == last) goto L91d0;
        while (!Elapsed(F<std::uint32_t>(first, 8), 0x1f3)) {
            first += 0x10;
            if (last == first) goto L91d0;
        }
        if (last == first) goto L91d0;
        char* next = first + 0x10;
        if (last != next) {
            for (; last != next; next += 0x10) {
                if (Elapsed(F<std::uint32_t>(next, 8), 0x1f3)) continue;
                void* moved = F<void*>(next, 0);
                F<void*>(next, 0) = nullptr;
                void* old = F<void*>(first, 0);
                F<void*>(first, 0) = moved;
                if (old != nullptr) DeleteEntity(old);
                F<std::uint32_t>(first, 8) = F<std::uint32_t>(next, 8);
                first += 0x10;
            }
            if (last == first) goto L91d0;
        }
        // erase(first, last)
        char* vend = F<char*>(app, 0xb8);
        if (last != vend) {
            char* src = last;
            char* dst = first;
            for (;;) {
                void* moved = F<void*>(src, 0);
                F<void*>(src, 0) = nullptr;
                void* old = F<void*>(dst, 0);
                F<void*>(dst, 0) = moved;
                src += 0x10;
                if (old != nullptr) DeleteEntity(old);
                F<std::uint32_t>(dst, 8) = F<std::uint32_t>(src, -8);
                if (vend == src) break;
                dst += 0x10;
            }
            vend = F<char*>(app, 0xb8);
            first += vend - last;
            if (vend == first) goto L91d0;
        }
        for (char* p = first; p != vend; p += 0x10) {
            void* e = F<void*>(p, 0);
            if (e != nullptr) DeleteEntity(e);
        }
        F<char*>(app, 0xb8) = first;
    }

L91d0:
    if (F<std::uint8_t>(app, 0x585) != 0) {
        F<std::uint8_t>(app, 0x585) = 0;
        sub_14010ec90(app);
    }
    if (F<std::uint8_t>(app, 0x584) != 0) {
        void* root = F<void*>(app, 0x168);
        if (root != nullptr) {
            sub_140103f10(app, root);
            void* e = F<void*>(app, 0x168);
            F<void*>(app, 0x168) = nullptr;
            if (e != nullptr) DeleteEntity(e);
            sub_140006e40(app + 0x5e8);
        }
        if (Elapsed(F<std::uint32_t>(app, 0x578), 0xc7)) sub_1401060d0(app, 1, F<std::uint8_t>(app, 0x583));
    }
    if (F<void*>(app, 0x180) != nullptr && Elapsed(F<std::uint32_t>(app, 0x570), 0x1f3)) {
        void* e = F<void*>(app, 0x180);
        F<void*>(app, 0x180) = nullptr;
        if (e != nullptr) DeleteEntity(e);
    }
    if (F<std::uint8_t>(app, 0x57e) != 0 && Elapsed(F<std::uint32_t>(app, 0x568), 0x1f3)) {
        sub_14008aa50(app + 0x170);
        F<std::uint8_t>(app, 0x57e) = 0;
    }
    if (F<std::uint8_t>(app, 0x57c) != 0 && Elapsed(F<std::uint32_t>(app, 0x564), 0x1f3)) {
        sub_14008aa50(app + 0x170);
        char* b = F<char*>(app, 0xb0);
        char* e = F<char*>(app, 0xb8);
        if (b != e) {
            for (char* p = b; e != p; p += 0x10) {
                void* ent = F<void*>(p, 0);
                if (ent != nullptr) DeleteEntity(ent);
            }
            F<char*>(app, 0xb8) = b;
        }
        sub_14008aa50(app + 0x178);
        sub_14008aa50(app + 0x168);
        sub_140006e40(app + 0x5e8);
    }
}

// 0x14010ae60
void MenuController_OnButton(char* app, char* event) {
    if (F<std::uint8_t>(app, 0x51c) != 0) return;
    if (F<void*>(app, 0x500) != nullptr) return;

    char* ent = static_cast<char*>(sub_1400eeb20(event + 0x48));
    RawString name;
    name.ptr = name.buf;
    StrGuard name_g{&name};
    sub_1400883a0(&name, F<const char*>(ent, 0x28), F<std::uint64_t>(ent, 0x30));

    if (sub_140076850(&name, Lit(0x140bd5dd7))) {  // "Back"
        sub_140105860(app);
        return;
    }
    if (sub_140076850(&name, Lit(0x140bd5e8d))) {  // "keyboard_controls"
        F<std::uint8_t>(app, 0x51c) = 1;
        return;
    }
    if (sub_140076850(&name, Lit(0x140bd5e72))) {  // "Parental"
        sub_140103f10(app, F<void*>(app, 0x168));
        sub_1405f1340(F<void*>(app, 0x168));
        RawString pw;
        sub_140101df0(&pw, app);
        StrGuard pw_g{&pw};
        sub_1401098f0(app, pw.len != 0 ? 1u : 0u);
        return;
    }
    if (sub_140076850(&name, Lit(0x140bd5ecc)) && F<void*>(app, 0xa0) != nullptr) {  // "check_fullscreen"
        std::uint8_t on = sub_1405f62e0(ent);
        if (F<void*>(app, 0xa0) == nullptr) sub_140b99cb0();
        using Invoker = void (*)(void*, std::uint8_t*);
        F<Invoker>(app, 0xa8)(app + 0x90, &on);
        return;
    }

    {
        std::uint64_t len = name.len;
        char* s = name.ptr;
        const char* const* entry = nullptr;
        if (len == 11) {
            std::uint64_t q;
            std::uint32_t d;
            std::memcpy(&q, s, 8);
            std::memcpy(&d, s + 7, 4);
            if (q == 0x6f745f6b63656863ull && d == 0x6863756fu) {  // "check_touch"
                entry = GB_GP(const char* const, 0x140bd6820);
            } else if (q == 0x6e655f6b63656863ull && d == 0x7265746eu) {  // "check_enter"
                entry = GB_GP(const char* const, 0x140bd6840);
            }
        } else if (len == 13) {
            std::uint64_t q0, q5;
            std::memcpy(&q0, s, 8);
            std::memcpy(&q5, s + 5, 8);
            if (q0 == 0x64615f6b63656863ull && q5 == 0x706d754a6464615full)  // "check_addJump"
                entry = GB_GP(const char* const, 0x140bd6860);
        } else if (len == 18) {
            std::uint64_t q0, q8;
            std::uint16_t w;
            std::memcpy(&q0, s, 8);
            std::memcpy(&q8, s + 8, 8);
            std::memcpy(&w, s + 16, 2);
            if (((q0 ^ 0x65725f6b63656863ull) | (q8 ^ 0x6f5a7265626d656dull)) == 0 && w == 0x6d6f)
                entry = GB_GP(const char* const, 0x140bd6880);  // "check_rememberZoom"
        }
        if (entry != nullptr) {
            RawString key;
            char alloc;
            sub_140075c40(&key, entry[2], &alloc);
            {
                StrGuard key_g{&key};
                void* var = sub_1405cfad0(app + 0xc8, &key);
                std::uint8_t on = sub_1405f62e0(ent);
                VariantSetU32(var, on);
            }
            if (sub_140076850(&name, Lit(0x140bd60a4))) {  // "check_touch"
                F<std::uint8_t>(app, 0x584) = 1;
                *GB_G(std::uint8_t*, 0x140d094a0) = 1;
                F<std::uint32_t>(app, 0x578) = sub_1400eeb70();
            }
            return;
        }
    }

    std::uint64_t len = name.len;
    char* s = name.ptr;
    if (sub_140076850(&name, Lit(0x140bd5d6d)) ||   // "support"
        sub_140076850(&name, Lit(0x140bd5d75)) ||   // "privacy"
        sub_140076850(&name, Lit(0x140bd5d7d)) ||   // "terms"
        sub_140076850(&name, Lit(0x140bd5d83))) {   // "eula"
        sub_1401044c0(app, &name);
        return;
    }
    if (len - 1 > 1) return;  // only 1- or 2-character names
    for (std::uint64_t i = 0; i < len; ++i)
        if (static_cast<std::uint8_t>(s[i] - 0x30) > 9) return;

    std::uint64_t idx = sub_14010dfa0(s);
    std::int64_t count = (F<char*>(app, 0x550) - F<char*>(app, 0x548)) >> 2;
    if (idx >= static_cast<std::uint64_t>(count)) return;

    sub_140101b00(app, ent);
    {
        RawString k1, k2;
        char a1, a2;
        sub_140075c40(&k1, Lit(0x140bd5d23), &a1);  // "skinColor"
        StrGuard g1{&k1};
        void* dst = sub_1405cfad0(app + 0xc8, &k1);
        sub_140075c40(&k2, Lit(0x140bd5d23), &a2);  // "skinColor"
        StrGuard g2{&k2};
        void* src = sub_1405cfad0(ent + 0x78, &k2);
        if (F<std::int32_t>(src, 0) == 0) {
            F<std::int32_t>(src, 0) = 5;
            F<std::uint32_t>(src, 0x10) = 0;
            void* sig = F<void*>(src, 0x40);
            if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), src);
        }
        std::uint32_t v = F<std::uint32_t>(src, 0x10);
        F<std::int32_t>(dst, 0) = 5;
        F<std::uint32_t>(dst, 0x10) = v;
        void* sig = F<void*>(dst, 0x40);
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), dst);
    }
    {
        char* root = F<char*>(app, 0x168);
        RawString k;
        char a;
        sub_140075c40(&k, Lit(0x140bd5dee), &a);  // "changedSkin"
        StrGuard g{&k};
        void* var = sub_1405cfad0(root + 0x78, &k);
        void* sig = F<void*>(var, 0x40);
        F<std::int32_t>(var, 0) = 5;
        F<std::uint32_t>(var, 0x10) = 1;
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
    }
}

// 0x14010b460 / 0x14010b4a0: std::function managers of locally stored
// (pointer-sized) functors. op 0 = __get_type_info, 1 = __get_functor_ptr,
// 2 = __clone_functor; 3 (__destroy_functor) is a no-op.
std::uint64_t FunctorManager_b460(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140bd86c8);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

std::uint64_t FunctorManager_b4a0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140bd86b8);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// 0x14010b5a0: operator delete(p, 0x18) (tail call).
void DeleteSized18(void* p) { sub_140af1ff0(p, 0x18); }

}  // namespace gt::ui

GB_HOOK(0x140108e60, gt::ui::MenuController_OnUpdate)
GB_HOOK(0x14010ae60, gt::ui::MenuController_OnButton)
GB_HOOK(0x14010b460, gt::ui::FunctorManager_b460)
GB_HOOK(0x14010b4a0, gt::ui::FunctorManager_b4a0)
GB_HOOK(0x14010b5a0, gt::ui::DeleteSized18)
