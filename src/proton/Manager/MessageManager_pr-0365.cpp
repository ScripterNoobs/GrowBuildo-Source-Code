// Batch pr-0365 (index 364), Proton SDK shared/Manager/MessageManager.cpp.
//
//  * 0x1405d1f90  Message::SetDeliveryTime(int)
//  * 0x1405d1fe0  Message::SetTargetEntity(Entity*) - pEnt->sig_onRemoved.connect(
//                 bind(&Message::OnEntityDestroyed, this, _1)) with track(this);
//                 boost::signals2 connect inlined (garbage_collecting_lock,
//                 nolock_cleanup_connections[_from], create_new_connection,
//                 grouped_list::push_back with group key {1, 1}), translated from
//                 the disassembly; out-of-line boost helpers are the originals.
//  * 0x1405d25f0  Message::SetTargetComponent(EntityComponent*) - connects
//                 Message::OnComponentDestroyed to the component's "OnDelete"
//                 function, tracking this message.
//  * 0x1405d2820  MessageManager::AddMessageToList (list chosen by timing:
//                 TIMER_GAME (1) -> +0x08, else +0x20), sorted by delivery time.
//  * 0x1405d28f0  MessageManager::SendGame(type, const string&, deliverMS, timing)
//  * 0x1405d2c10  SendGUI clone, type 0 (const-propagated), deliver 0
//  * 0x1405d2f40  SendGUI clone, type 1 (const-propagated), deliver 0
//  * 0x1405d3270  SendGUIEx clone on the global MessageManager (refptr 0x140d04a50),
//                 TIMER_SYSTEM, deliver 0
//  * 0x1405d3580  MessageManager::SetComponentVariable
//  * 0x1405d3900  MessageManager::CallEntityFunction
// Message layout: see include_pending/batch_364_types.hpp. Every Message is
// operator new(0x310); its boost::signals2::trackable shared_ptr counter is
// operator new(0x18) with vtable refptr 0x140d08500 (sp_counted_impl_p).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_364_types.hpp"

extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
void sub_140001ae0(void* pn);                                   // sp_counted_base::weak_release
void sub_140001b10(void* slot, void* trackable);                // slot::track(const trackable&)
void sub_1400aaf90(void* fn_src, void* fn_dst);                 // boost::function assign (OnEntityDestroyed binder)
void sub_1400ab140(void* fn_src, void* fn_dst);                 // boost::function assign (OnComponentDestroyed binder)
void sub_1400b5e80(void* out, void* state, void* list);         // make_shared<invocation_state>(state, list)
void sub_1400888e0(void* body, void* lock);                     // connection_body::dec_slot_refcount / disconnect
char* sub_1400bd460(void* list, void* key, void* it);           // grouped_list::erase(key, it)
void sub_1400b2b10(void* out, void* slot, void* mutex);         // create_new_connection
void sub_140ae6730(void* node, void* pos);                      // _List_node_base::_M_hook
char* sub_140aec890(void* node, void* header);                  // _Rb_tree_rebalance_for_erase
void sub_1400bdb10(void* map, void* value);                     // map<group_key, list_it>::insert
void sub_140088b80(void* lock);                                 // ~garbage_collecting_lock
void sub_140003e80(void* slot);                                 // ~slot<void(Entity*)>
void sub_140078310(void* tracked);                              // ~slot_base tracked vector
void sub_140b6df20(void* lock);                                 // garbage_collecting_lock partial cleanup
char* sub_1405cff00(void* db, gt::enet::RawString* name);                 // VariantDB::GetFunction
void sub_140088600(void* slot, void* tracked);                  // slot tracked.push_back
void sub_140088570(void* tracked);                              // ~variant<weak_ptr...>
void sub_140097750(void* out, void* sig, void* group, void* slot);  // signal::connect(group, slot)
void sub_1400040b0(void* slot);                                 // ~slot<void(VariantList*)>
void sub_140088ca0(void* sig_impl, void* var);                  // signal<void(Variant*)>::operator()
void sub_1405d2820(void* mgr, void* msg);
void sub_1405d25f0(void* msg, void* comp);
void sub_1405d1fe0(void* msg, void* ent);
}

namespace proton {

using namespace proton::b364;

namespace {

using MgrFn = void (*)(void*, void*, int);

// boost::function destroy: vtable tagged pointer (bit 0 = trivial).
inline void FunctionDestroy(void* fn) {
    std::uintptr_t vt = F<std::uintptr_t>(fn, 0);
    if (vt != 0 && (vt & 1) == 0) {
        MgrFn mgr = *reinterpret_cast<MgrFn*>(vt & ~static_cast<std::uintptr_t>(1));
        if (mgr) mgr(At(fn, 8), At(fn, 8), 2);
    }
}

inline std::int32_t TickFor(std::int32_t timing) {
    char* app = sub_140008d50();
    return timing == 1 ? F<std::int32_t>(app, 0x1d4) : F<std::int32_t>(app, 0x1cc);
}

// operator new(0x310) + trackable shared_ptr (boost::shared_ptr ctor with
// its catch(...) { checked_delete(null); throw; }).
char* NewMessage() {
    char* m = static_cast<char*>(sub_140af2030(0x310));
    F<std::uint64_t>(m, 0) = 0;
    F<std::uint64_t>(m, 8) = 0;
    char* cnt;
    {
        OnUnwind g{[&] {
            if (void* pn = F<void*>(m, 8)) sub_140001a90(pn);
            sub_140af1ff0(m, 0x310);
        }};
        try {
            cnt = static_cast<char*>(sub_140af2030(0x18));
        } catch (...) {
            throw;
        }
        g.disarm();
    }
    F<char*>(m, 8) = cnt;
    F<std::uint64_t>(cnt, 8) = 0x100000001ull;
    F<std::uint64_t>(cnt, 0x10) = 0;
    F<std::uintptr_t>(cnt, 0) = GB_G(std::uintptr_t, 0x140d08500) + 0x10;
    return m;
}


// Stores common to every inlined Message constructor.
void InitMessage(char* m, std::int32_t type, std::int32_t timing, std::int32_t cls) {
    F<std::int32_t>(m, 0x10) = type;
    F<std::int32_t>(m, 0x14) = timing;
    F<std::int32_t>(m, 0x18) = cls;
    // m_variant (+0x30): type zeroed by the qword store at +0x2c below
    F<char*>(m, 0x50) = m + 0x60;
    F<std::uint64_t>(m, 0x58) = 0;
    F<std::uint8_t>(m, 0x60) = 0;
    F<std::uint64_t>(m, 0x70) = 0;
    // m_variantList: 8 Variants of 0x48 at +0x78
    for (std::uintptr_t v = 0x78; v < 0x2b8; v += 0x48) {
        F<std::int32_t>(m, v) = 0;
        F<char*>(m, v + 0x20) = m + v + 0x30;
        F<std::uint64_t>(m, v + 0x28) = 0;
        F<std::uint8_t>(m, v + 0x30) = 0;
        F<std::uint64_t>(m, v + 0x40) = 0;
    }
    F<char*>(m, 0x2c8) = m + 0x2d8;
    F<std::uint64_t>(m, 0x2d0) = 0;
    F<std::uint8_t>(m, 0x2d8) = 0;
    F<char*>(m, 0x2e8) = m + 0x2f8;
    F<std::uint64_t>(m, 0x2f0) = 0;
    F<std::uint8_t>(m, 0x2f8) = 0;
    F<std::uint64_t>(m, 0x2c) = 0;
    F<std::uint64_t>(m, 0x308) = 0;
    F<std::uint64_t>(m, 0x2b8) = 0;
    F<std::uint64_t>(m, 0x2c0) = 0;
}

// Variant::operator= as inlined (type, two data words, string, change signal).
inline void VariantAssign(char* dst, const char* src) {
    F<std::int32_t>(dst, 0) = F<std::int32_t>(src, 0);
    F<std::uint64_t>(dst, 8) = F<std::uint64_t>(src, 8);
    std::memcpy(dst + 0x10, src + 0x10, 16);
    sub_140ad2440(dst + 0x20, src + 0x20);
    if (void* sig = F<void*>(dst, 0x40)) sub_140088ca0(F<void*>(sig, 8), dst);
}

// connection_body tracked-object scan (slot_base::expired()).
inline bool BodyExpired(char* body) {
    char* tracked = F<char*>(body, 0x20);
    if (!tracked) return false;
    for (char* e = F<char*>(tracked, 0); e != F<char*>(tracked, 8); e += 0x18) {
        std::int32_t w = F<std::int32_t>(e, 0);
        bool expired;
        if ((w ^ (w >> 31)) != 1 && (w ^ (w >> 31)) == 2) {
            void* fo = F<void*>(e, 8);
            expired = GB_VCALL(bool(void*), fo, 0x18)(fo);
        } else {
            void* pn = F<void*>(e, 0x10);
            expired = pn == nullptr || F<std::int32_t>(pn, 8) == 0;
        }
        if (expired) return true;
    }
    return false;
}

}  // namespace

void Message_SetDeliveryTime(void* msg, std::int32_t deliveryTimeMS)
{
    if (F<std::int32_t>(msg, 0x14) == 1)
        F<std::int32_t>(msg, 0x2c) = deliveryTimeMS + F<std::int32_t>(sub_140008d50(), 0x1d4);
    else
        F<std::int32_t>(msg, 0x2c) = deliveryTimeMS + F<std::int32_t>(sub_140008d50(), 0x1cc);
}

void Message_SetTargetEntity(void* msg, void* ent)
{
    F<void*>(msg, 0x2b8) = ent;

    alignas(16) unsigned char slot[0x40];   // [rsp+0x70]
    alignas(16) unsigned char lock[0xc0];   // [rsp+0xb0]: function temp, then the lock
    std::memset(slot, 0, 0x20);
    F<std::uintptr_t>(lock, 0) = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c8d4e0)) | 1;
    F<void*>(lock, 8) = GB_GP(void, 0x1405cd100);  // &Message::OnEntityDestroyed
    F<std::uint64_t>(lock, 0x10) = 0;
    F<void*>(lock, 0x18) = msg;
    {
        OnUnwind sg{[&] {
            FunctionDestroy(slot + 0x18);
            sub_140078310(slot);
        }};
        {
            OnUnwind fg{[&] { FunctionDestroy(lock); }};
            sub_1400aaf90(lock, slot + 0x18);
            fg.disarm();
        }
        FunctionDestroy(lock);
        sub_140001b10(slot, msg);
        sg.disarm();
    }
    OnUnwind slotGuard{[&] { sub_140003e80(slot); }};

    char* impl = F<char*>(ent, 0x18);
    void* mutex = F<void*>(impl, 0x18);
    F<void*>(lock, 0xa8) = lock;
    F<std::uint64_t>(lock, 0xa0) = 10;
    F<std::uint64_t>(lock, 0xb0) = 0;
    F<void*>(lock, 0xb8) = mutex;
    {
        OnUnwind pg{[&] {
            if (F<void*>(lock, 0xa8) != nullptr) sub_140b6df20(lock);
        }};
        EnterCriticalSection(mutex);
        pg.disarm();
    }
    OnUnwind lockGuard{[&] { sub_140088b80(lock); }};

    char* it;
    void* pn = F<void*>(impl, 8);
    if (pn != nullptr && F<std::int32_t>(pn, 8) == 1) {
        // nolock_cleanup_connections(lock, false, 2)
        char* list = *F<char**>(impl, 0);
        it = F<char*>(impl, 0x10);
        if (list == it) {
            it = F<char*>(list, 0);
            if (list == it) goto cleaned;
        }
        for (int count = 2;; count = 1) {
            char* body = F<char*>(it, 0x10);
            if (F<char*>(body, 0x20) != nullptr) {
                if (BodyExpired(body) && F<std::uint8_t>(body, 0x18) != 0) {
                    F<std::uint8_t>(body, 0x18) = 0;
                    sub_1400888e0(body, lock);
                }
                body = F<char*>(it, 0x10);
                list = *F<char**>(impl, 0);
            }
            if (F<std::uint8_t>(body, 0x18) == 0) {
                char* tmp = it;
                it = sub_1400bd460(list, body + 0x40, &tmp);
                list = *F<char**>(impl, 0);
            } else {
                it = F<char*>(it, 0);
            }
            if (it == list || count == 1) break;
        }
    } else {
        alignas(16) unsigned char sp[16];
        char* state = F<char*>(impl, 0);
        sub_1400b5e80(sp, state, F<void*>(state, 0));
        void* oldPn = F<void*>(impl, 8);
        std::memcpy(impl, sp, 16);
        if (oldPn) sub_140001a90(oldPn);
        char* list = *F<char**>(impl, 0);
        // nolock_cleanup_connections_from(lock, true, begin)
        it = F<char*>(list, 0);
        while (it != list) {
            char* body = F<char*>(it, 0x10);
            if (F<char*>(body, 0x20) != nullptr) {
                if (BodyExpired(body) && F<std::uint8_t>(body, 0x18) != 0) {
                    F<std::uint8_t>(body, 0x18) = 0;
                    sub_1400888e0(body, lock);
                }
                list = *F<char**>(impl, 0);
                body = F<char*>(it, 0x10);
            }
            if (F<std::uint8_t>(body, 0x18) == 0) {
                char* tmp = it;
                it = sub_1400bd460(list, body + 0x40, &tmp);
                list = *F<char**>(impl, 0);
            } else {
                it = F<char*>(it, 0);
            }
        }
    }
cleaned:
    F<char*>(impl, 0x10) = it;

    {
        alignas(16) unsigned char conn[16];
        sub_1400b2b10(conn, slot, impl + 0x18);
        char* body = F<char*>(conn, 0);
        void* cpn = F<void*>(conn, 8);
        OnUnwind cg{[&] {
            if (cpn) sub_140001a90(cpn);
        }};
        char* glist = *F<char**>(impl, 0);
        F<std::int32_t>(body, 0x40) = 1;
        F<std::uint8_t>(body, 0x44) = 1;
        F<std::int32_t>(body, 0x48) = 1;

        // grouped_list::push_back(key {1, 1}, body)
        char* header = glist + 0x20;
        char* ub = header;
        for (char* n = F<char*>(glist, 0x28); n != nullptr;) {
            bool gt = F<std::int32_t>(n, 0x20) != 1 ? F<std::int32_t>(n, 0x20) > 1 : F<std::int32_t>(n, 0x28) > 1;
            if (gt) {
                ub = n;
                n = F<char*>(n, 0x10);
            } else {
                n = F<char*>(n, 0x18);
            }
        }
        char* pos = ub == header ? glist : F<char*>(ub, 0x30);
        char* node = static_cast<char*>(sub_140af2030(0x20));
        F<char*>(node, 0x10) = body;
        F<void*>(node, 0x18) = cpn;
        if (cpn) __atomic_add_fetch(&F<std::int32_t>(cpn, 8), 1, __ATOMIC_ACQ_REL);
        sub_140ae6730(node, pos);
        F<std::uint64_t>(glist, 0x10) += 1;
        if (header != ub && F<std::int32_t>(ub, 0x20) == 1 && F<std::int32_t>(ub, 0x28) == 1) {
            char* dead = sub_140aec890(ub, header);
            sub_140af1ff0(dead, 0x38);
            F<std::uint64_t>(glist, 0x40) -= 1;
        }
        char* lb = header;
        for (char* n = F<char*>(glist, 0x28); n != nullptr;) {
            bool lt = F<std::int32_t>(n, 0x20) == 1 ? F<std::int32_t>(n, 0x28) <= 0 : F<std::int32_t>(n, 0x20) <= 0;
            if (lt) {
                n = F<char*>(n, 0x18);
            } else {
                lb = n;
                n = F<char*>(n, 0x10);
            }
        }
        if (header == lb || F<std::int32_t>(lb, 0x20) != 1 || F<std::int32_t>(lb, 0x28) != 1) {
            alignas(16) unsigned char val[0x18];
            F<std::int32_t>(val, 0) = 1;
            F<std::uint8_t>(val, 4) = 1;
            F<std::int32_t>(val, 8) = 1;
            F<char*>(val, 0x10) = node;
            sub_1400bdb10(glist + 0x18, val);
        }
        cg.disarm();
        if (cpn == nullptr) {
            lockGuard.disarm();
            sub_140088b80(lock);
        } else {
            __atomic_add_fetch(&F<std::int32_t>(cpn, 0xc), 1, __ATOMIC_ACQ_REL);
            __atomic_add_fetch(&F<std::int32_t>(cpn, 0xc), 1, __ATOMIC_ACQ_REL);
            sub_140001ae0(cpn);
            sub_140001a90(cpn);
            lockGuard.disarm();
            sub_140088b80(lock);
            sub_140001ae0(cpn);
        }
    }
    slotGuard.disarm();
    sub_140003e80(slot);
}

void Message_SetTargetComponent(void* msg, void* comp)
{
    F<void*>(msg, 0x2c0) = comp;
    if (comp == nullptr) return;

    RawString name;
    name.p = name.buf;
    name.buf[8] = 0;
    std::memcpy(name.buf, "OnDelete", 8);
    name.n = 8;
    OnUnwind ng{[&] { sub_140acf650(&name); }};
    char* fnObj = sub_1405cff00(At(comp, 0x40), &name);

    alignas(16) unsigned char fn[0x20];    // [rsp+0x50]
    alignas(16) unsigned char slot[0x40];  // [rsp+0x70]
    F<void*>(fn, 0x10) = nullptr;
    F<void*>(fn, 8) = GB_GP(void, 0x1405cd150);  // &Message::OnComponentDestroyed
    F<void*>(fn, 0x18) = msg;
    F<std::uintptr_t>(fn, 0) = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c8d4d0)) | 1;
    std::memset(slot, 0, 0x20);
    {
        OnUnwind sg{[&] {
            FunctionDestroy(slot + 0x18);
            sub_140078310(slot);
        }};
        {
            OnUnwind fg{[&] { FunctionDestroy(fn); }};
            sub_1400ab140(fn, slot + 0x18);
            fg.disarm();
        }
        FunctionDestroy(fn);

        void* px = F<void*>(msg, 0);
        void* pn = F<void*>(msg, 8);
        if (pn) __atomic_add_fetch(&F<std::int32_t>(pn, 0xc), 1, __ATOMIC_ACQ_REL);
        alignas(16) unsigned char elem[0x18];
        F<void*>(elem, 8) = px;
        F<void*>(elem, 0x10) = pn;
        F<std::int32_t>(elem, 0) = 0;
        {
            OnUnwind eg{[&] { sub_140088570(elem); }};
            sub_140088600(slot, elem);
            eg.disarm();
        }
        sub_140088570(elem);
        sg.disarm();
    }
    {
        OnUnwind sd{[&] { sub_1400040b0(slot); }};
        std::int32_t group = 1;
        alignas(16) unsigned char conn[16];
        sub_140097750(conn, F<void*>(fnObj, 0x18), &group, slot);
        WeakRelease(F<void*>(conn, 8));
        sd.disarm();
    }
    sub_1400040b0(slot);
    ng.disarm();
    StrFree(&name);
}

void MessageManager_AddMessageToList(void* self, void* m)
{
    char* head;
    std::uintptr_t sizeOff;
    if (F<std::int32_t>(m, 0x14) == 1) {
        head = At(self, 0x8);
        sizeOff = 0x18;
    } else {
        head = At(self, 0x20);
        sizeOff = 0x30;
    }
    char* first = F<char*>(head, 0);
    char* pos = head;
    while (pos != first) {
        char* prev = F<char*>(pos, 8);
        if (F<std::uint32_t>(m, 0x2c) >= F<std::uint32_t>(F<char*>(prev, 0x10), 0x2c)) break;
        pos = prev;
    }
    char* node = static_cast<char*>(sub_140af2030(0x18));
    F<void*>(node, 0x10) = m;
    sub_140ae6730(node, pos);
    F<std::uint64_t>(self, sizeOff) += 1;
}

void MessageManager_SendGame(void* self, std::int32_t type, const RawString* msg, std::int32_t deliverTimeMS,
                             std::int32_t timing)
{
    char* m = NewMessage();
    InitMessage(m, type, timing, 0);
    sub_140ad2440(m + 0x2c8, msg);
    std::int32_t t = F<std::int32_t>(m, 0x14) == 1 ? F<std::int32_t>(sub_140008d50(), 0x1d4)
                                                    : F<std::int32_t>(sub_140008d50(), 0x1cc);
    F<std::int32_t>(m, 0x2c) = deliverTimeMS + t;
    sub_1405d2820(self, m);
}

namespace {
void SendGuiConst(void* self, std::int32_t type, float parm1, float parm2, std::int32_t timing) {
    char* m = NewMessage();
    InitMessage(m, type, timing, 1);
    F<std::int32_t>(m, 0x24) = 0;
    F<float>(m, 0x1c) = parm1;
    F<float>(m, 0x20) = parm2;
    F<std::int32_t>(m, 0x2c) = TickFor(timing);
    sub_1405d2820(self, m);
}
}  // namespace

void MessageManager_SendGUI_type0(void* self, float parm1, float parm2, std::int32_t timing)
{
    SendGuiConst(self, 0, parm1, parm2, timing);
}

void MessageManager_SendGUI_type1(void* self, float parm1, float parm2, std::int32_t timing)
{
    SendGuiConst(self, 1, parm1, parm2, timing);
}

void MessageManager_SendGUIEx_global(std::int32_t type, float parm1, float parm2, std::int32_t finger)
{
    char* m = NewMessage();
    InitMessage(m, type, 0, 1);
    F<std::int32_t>(m, 0x24) = finger;
    F<float>(m, 0x1c) = parm1;
    F<float>(m, 0x20) = parm2;
    std::int32_t t = F<std::int32_t>(sub_140008d50(), 0x1cc);
    void* mgr = GB_G(void*, 0x140d04a50);
    F<std::int32_t>(m, 0x2c) = t;
    sub_1405d2820(mgr, m);
}

void MessageManager_SetComponentVariable(void* self, void* comp, std::int32_t deliverTimeMS, const RawString* varName,
                                         const char* v, std::int32_t timing)
{
    char* m = NewMessage();
    InitMessage(m, 10, timing, 2);
    VariantAssign(m + 0x30, v);
    sub_140ad2440(m + 0x2c8, varName);
    sub_1405d25f0(m, comp);
    std::int32_t t = F<std::int32_t>(m, 0x14) == 1 ? F<std::int32_t>(sub_140008d50(), 0x1d4)
                                                    : F<std::int32_t>(sub_140008d50(), 0x1cc);
    F<std::int32_t>(m, 0x2c) = deliverTimeMS + t;
    sub_1405d2820(self, m);
}

void MessageManager_CallEntityFunction(void* self, void* ent, std::int32_t deliverTimeMS, const RawString* funcName,
                                       const char* vlist, std::int32_t timing)
{
    char* m = NewMessage();
    InitMessage(m, 11, timing, 2);
    if (vlist) {
        for (std::uintptr_t o = 0; o < 0x240; o += 0x48) VariantAssign(m + 0x78 + o, vlist + o);
    }
    sub_140ad2440(m + 0x2c8, funcName);
    sub_1405d1fe0(m, ent);
    std::int32_t t = F<std::int32_t>(m, 0x14) == 1 ? F<std::int32_t>(sub_140008d50(), 0x1d4)
                                                    : F<std::int32_t>(sub_140008d50(), 0x1cc);
    F<std::int32_t>(m, 0x2c) = deliverTimeMS + t;
    sub_1405d2820(self, m);
}

}  // namespace proton

GB_HOOK(0x1405d1f90, proton::Message_SetDeliveryTime)
GB_HOOK(0x1405d1fe0, proton::Message_SetTargetEntity)
GB_HOOK(0x1405d25f0, proton::Message_SetTargetComponent)
GB_HOOK(0x1405d2820, proton::MessageManager_AddMessageToList)
GB_HOOK(0x1405d28f0, proton::MessageManager_SendGame)
GB_HOOK(0x1405d2c10, proton::MessageManager_SendGUI_type0)
GB_HOOK(0x1405d2f40, proton::MessageManager_SendGUI_type1)
GB_HOOK(0x1405d3270, proton::MessageManager_SendGUIEx_global)
GB_HOOK(0x1405d3580, proton::MessageManager_SetComponentVariable)
GB_HOOK(0x1405d3900, proton::MessageManager_CallEntityFunction)
