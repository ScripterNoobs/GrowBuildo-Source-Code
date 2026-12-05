// Batch pr-0393 (batch index 392): Proton shared/Entity/TyperComponent.cpp
//
//   0x140616280  TyperComponent::~TyperComponent()            (complete)
//   0x140615cf0  TyperComponent::~TyperComponent()            (deleting, size 0xc8)
//   0x140616c60  TyperComponent::OnUpdate(VariantList*)       (RemoveActiveChanges inlined)
//
// Translated from the disassembly (rebuild-asm chunk 14060bdd0.asm, lines 8714, 9036,
// 9577); Hex-Rays (19 warnings) and upstream Proton used as hints.  Inlined
// libstdc++ pieces (SSO key strings, push_back, string(const string&)) are
// reproduced with the same original out-of-line helpers; std::string temporaries
// are disposed with the original _M_dispose, also while unwinding (the original
// landing pads dispose the key string and the text copy).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_392_types.hpp"

extern "C" {
void sub_1405ed160(void* self);                                               // EntityComponent::~EntityComponent
void sub_140af1ff0(void* p, std::uint64_t n);                                 // operator delete(void*, size_t)
void sub_140acf650(gt::enet::RawString* s);                                   // string::_M_dispose
void* sub_140008d50();                                                        // GetBaseApp()
void* sub_1405e98f0(void* ent, gt::enet::RawString* name);                    // Entity::GetComponentByName
void sub_140075c40(gt::enet::RawString* s, const char* p, const void* alloc); // string(const char*, alloc)
proton::VariantRaw392* sub_1405cfad0(void* db, gt::enet::RawString* name);    // VariantDB::GetVar
void* sub_1400883a0(gt::enet::RawString* s, const char* p, std::uint64_t n);  // string::_M_construct(p, n)
void sub_140ad25d0(gt::enet::RawString* s, std::uint64_t pos, std::uint64_t len1, const char* p,
                   std::uint64_t len2);                                       // string::_M_mutate
void sub_140627e00(proton::VariantRaw392* v, gt::enet::RawString* s);         // Variant::Set(const string&)
void sub_140ad0e60(gt::enet::RawString* s, std::uint64_t pos, std::uint64_t n); // string::_M_erase
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                        // __throw_out_of_range_fmt
void sub_1405e9b50(void* ent, void* comp);                                    // Entity::RemoveComponentByAddress
void sub_140305160(const char* fmt, ...);                                     // LogMsg
}

namespace proton {

using gt::enet::RawString;

namespace {

struct LocalStr392T {
    RawString s;
    LocalStr392T() { s.p = s.buf; }
    ~LocalStr392T() { sub_140acf650(&s); }
    LocalStr392T(const LocalStr392T&) = delete;
    LocalStr392T& operator=(const LocalStr392T&) = delete;
};

inline void SetShort(RawString* s, const char* lit, std::uint64_t n) {
    s->p = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->n = n;
}

template <typename T>
inline T& At(void* p, std::uintptr_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p) + off);
}

inline void SetTyperVtable(void* self) {
    At<char*>(self, 0) = GB_G(char*, 0x140d07e70) + 0x10;
}

inline std::uint32_t Tick() {
    return At<std::uint32_t>(sub_140008d50(), 0x1cc);
}

}  // namespace

// 0x140616280
void TyperComponent_Dtor(void* self) {
    SetTyperVtable(self);
    sub_1405ed160(self);
}

// 0x140615cf0
void TyperComponent_DeletingDtor(void* self) {
    SetTyperVtable(self);
    sub_1405ed160(self);
    sub_140af1ff0(self, 0xc8);
}

// 0x140616c60
void TyperComponent_OnUpdate(void* self, void* /*pVList*/) {
    if (*At<std::uint32_t*>(self, 0xb0) != 0) return;   // *m_pPaused

    std::uint32_t timer = At<std::uint32_t>(self, 0xa8);
    if (!(timer < Tick())) return;

    {
        std::uint32_t speed = *At<std::uint32_t*>(self, 0xa0);
        std::uint32_t tick = Tick();
        std::uint32_t add = speed - At<std::uint32_t>(self, 0xa8) + tick;
        At<std::uint32_t>(self, 0xc0) += add;   // m_timerToAddMS
    }
    std::int32_t toAdd;
    std::int32_t speed;
    {
        std::uint32_t tick = Tick();
        std::uint32_t* pSpeed = At<std::uint32_t*>(self, 0xa0);
        At<std::uint32_t>(self, 0xa8) = tick + *pSpeed;   // m_timer
        toAdd = At<std::int32_t>(self, 0xc0);
        speed = static_cast<std::int32_t>(*pSpeed);
    }
    if (toAdd < speed) return;

    for (;;) {
        toAdd -= speed;
        At<std::int32_t>(self, 0xc0) = toAdd;
        std::int64_t curPos = At<std::int32_t>(self, 0xac);
        std::uint64_t textLen = At<RawString*>(self, 0xb8)->n;
        if (static_cast<std::uint64_t>(curPos) == textLen && textLen != 0) {
            std::uint32_t mode = *At<std::uint32_t*>(self, 0x98);
            if (mode == 0) {
                sub_1405e9b50(At<void*>(self, 0x38), self);
                return;
            }
            if (mode == 1) {
                // RemoveActiveChanges()
                void* comp;
                {
                    void* parent = At<void*>(self, 0x38);
                    char alloc;
                    LocalStr392T key;
                    sub_140075c40(&key.s, GB_GP(const char, 0x140c90e87), &alloc);   // "TextRender"
                    comp = sub_1405e98f0(parent, &key.s);
                }
                if (comp == nullptr) {
                    void* parent = At<void*>(self, 0x38);
                    char alloc;
                    LocalStr392T key;
                    sub_140075c40(&key.s, GB_GP(const char, 0x140c90e92), &alloc);   // "TextBoxRender"
                    comp = sub_1405e98f0(parent, &key.s);
                }
                if (comp == nullptr) {
                    At<std::int32_t>(self, 0xac) = 0;
                    return;
                }
                void* db = static_cast<char*>(comp) + 0x40;
                LocalStr392T text;
                {
                    char alloc;
                    LocalStr392T key;
                    sub_140075c40(&key.s, GB_GP(const char, 0x140c90ea0), &alloc);   // "text"
                    VariantRaw392* v = sub_1405cfad0(db, &key.s);
                    std::uint64_t n = v->str.n;
                    text.s.p = text.s.buf;
                    sub_1400883a0(&text.s, v->str.p, n);
                }
                std::int64_t cur = At<std::int32_t>(self, 0xac);
                sub_140ad0e60(&text.s, text.s.n - static_cast<std::uint64_t>(cur),
                              static_cast<std::uint64_t>(cur));
                {
                    char alloc;
                    LocalStr392T key;
                    sub_140075c40(&key.s, GB_GP(const char, 0x140c90ea0), &alloc);   // "text"
                    VariantRaw392* v = sub_1405cfad0(db, &key.s);
                    sub_140627e00(v, &text.s);
                }
                At<std::int32_t>(self, 0xac) = 0;
                At<std::int32_t>(self, 0xc0) = 0;
                return;
            }
        }

        void* comp;
        {
            void* parent = At<void*>(self, 0x38);
            LocalStr392T key;
            SetShort(&key.s, "TextRender", 10);
            comp = sub_1405e98f0(parent, &key.s);
        }
        if (comp == nullptr) {
            void* parent = At<void*>(self, 0x38);
            char alloc;
            LocalStr392T key;
            sub_140075c40(&key.s, GB_GP(const char, 0x140c90e92), &alloc);   // "TextBoxRender"
            comp = sub_1405e98f0(parent, &key.s);
        }
        if (comp == nullptr) {
            sub_140305160(GB_GP(const char, 0x140c90ea8));   // "Typer requires a TextRender or TextBoxRender to work..."
            return;
        }

        void* db = static_cast<char*>(comp) + 0x40;
        {
            LocalStr392T text;
            {
                LocalStr392T key;
                SetShort(&key.s, "text", 4);
                VariantRaw392* v = sub_1405cfad0(db, &key.s);
                std::uint64_t n = v->str.n;
                text.s.p = text.s.buf;
                sub_1400883a0(&text.s, v->str.p, n);
            }
            RawString* pText = At<RawString*>(self, 0xb8);
            std::uint64_t n = pText->n;
            if (n != 0) {
                std::int64_t pos = At<std::int32_t>(self, 0xac);
                if (static_cast<std::uint64_t>(pos) >= n) {
                    sub_140b99ad0(GB_GP(const char, 0x140c90ee0), pos, n);
                }
                // text += m_pText->at(m_curPos);
                std::uint64_t len = text.s.n;
                std::uint64_t cap = 15;
                if (text.s.p != text.s.buf) cap = text.s.cap;
                std::uint64_t newLen = len + 1;
                char ch = pText->p[pos];
                if (cap < newLen) {
                    sub_140ad25d0(&text.s, len, 0, nullptr, 1);
                }
                text.s.p[len] = ch;
                text.s.p[len + 1] = 0;
                text.s.n = newLen;
            }
            {
                LocalStr392T key;
                SetShort(&key.s, "text", 4);
                VariantRaw392* v = sub_1405cfad0(db, &key.s);
                sub_140627e00(v, &text.s);
            }
            At<std::int32_t>(self, 0xac) += 1;   // m_curPos++
        }

        toAdd = At<std::int32_t>(self, 0xc0);
        speed = static_cast<std::int32_t>(*At<std::uint32_t*>(self, 0xa0));
        if (toAdd < speed) return;
    }
}

}  // namespace proton

GB_HOOK(0x140616280, proton::TyperComponent_Dtor)
GB_HOOK(0x140615cf0, proton::TyperComponent_DeletingDtor)
GB_HOOK(0x140616c60, proton::TyperComponent_OnUpdate)
