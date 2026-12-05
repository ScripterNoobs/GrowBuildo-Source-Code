// batch pr-0370 (index 369) - Proton SDK Network/NetSocket.cpp (cb6a6d9ea5),
// including the HostResolver cache that lives in the same upstream file.
//
//   0x1405da940  NetSocket::~NetSocket()            (complete dtor, Kill() inlined)
//   0x1405da9a0  NetSocket::~NetSocket()            (deleting dtor, size 0x50)
//   0x1405dad70  NetSocket::UpdateWrite()
//   0x1405dae10  NetSocket::Write(data, len)        (.isra of Write(const string&):
//                                                    m_writeBuffer.insert(end, ...) + UpdateWrite)
//   0x1405db0c0  ResolveWithGetaddrinfo(host.c_str(), out)   (.isra)
//   0x1405db620  map<string,HostEntry>::_M_get_insert_unique_pos  (.isra: key ptr/len)
//   0x1405dc180  map<string,HostEntry>::_M_emplace_hint_unique     (operator[] helper)
//   0x1405dc520  Store(key, addrs, err)             (GetCache() + lock_guard inlined)
//   0x1405dc740  Prefetch worker lambda (std::thread _State_impl::_M_run)
//
// Hex-Rays dropped memmove/memcpy arguments and rendered length-error throws as
// JUMPOUT; translated from the assembly.  std::string::compare is inlined in the
// original as memcmp(min len) followed by a clamped length difference.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_369_types.hpp"

extern "C" {
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");    // memcpy (CRT thunk)
void* sub_1409e1478(void* d, const void* s, std::uint64_t n) __asm__("memmove");   // memmove (CRT thunk)
int sub_1409e1468(const void* a, const void* b, std::uint64_t n) __asm__("memcmp"); // memcmp (CRT thunk)
int gb_pthread_mutex_init(void* m, const void* attr) __asm__("pthread_mutex_init");
int gb_pthread_mutex_lock(void* m) __asm__("pthread_mutex_lock");
int gb_pthread_mutex_unlock(void* m) __asm__("pthread_mutex_unlock");
void* sub_140af2030(std::uint64_t n);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t n);                 // operator delete(void*, size_t)
[[noreturn]] void sub_140b99a30(const char* what);            // std::__throw_length_error
[[noreturn]] void sub_140b99eb0(int err);                     // std::__throw_system_error
void sub_1400883a0(void* str, const char* s, std::uint64_t n);  // string::_M_construct<true>
gt::RbNodeBase* sub_140aec1b0(gt::RbNodeBase* n);             // _Rb_tree_decrement
gt::RbNodeBase* sub_140aec260(gt::RbNodeBase* n);             // _Rb_tree_increment
void sub_140aecde0(bool insert_left, gt::RbNodeBase* z, gt::RbNodeBase* p,
                   gt::RbNodeBase* header);                   // _Rb_tree_insert_and_rebalance
int sub_14017e280(const char* a, std::uint64_t alen, const char* b,
                  std::uint64_t blen);                        // string compare (ptr,len,ptr,len)
std::int64_t sub_140acb700();                                 // chrono::steady_clock::now()
void sub_1405d9680(gt::RawVector<proton::HostAddress>* self,
                   const gt::RawVector<proton::HostAddress>* other);  // vector<Address>::operator=
void sub_1405dad70(proton::NetSocket* self);                  // NetSocket::UpdateWrite
int sub_1405db0c0(const char* host, gt::RawVector<proton::HostAddress>* out);
proton::RbInsertPos* sub_1405db620(proton::RbInsertPos* res, gt::RbTree* tree, const char* k,
                                   std::uint64_t klen);
proton::HostEntryNode* sub_1405dc180(gt::RbTree* tree, gt::RbNodeBase* hint,
                                     const proton::CxxString* const* key_tuple);
void sub_1405dc520(const proton::CxxString* key, const gt::RawVector<proton::HostAddress>* addrs,
                   int err);

__declspec(dllimport) int __stdcall closesocket(std::uint64_t s);
__declspec(dllimport) int __stdcall send(std::uint64_t s, const char* buf, int len, int flags);
__declspec(dllimport) std::uint32_t __stdcall GetTickCount();
__declspec(dllimport) int __stdcall getaddrinfo(const char* node, const char* service,
                                                const void* hints, void** res);
__declspec(dllimport) void __stdcall freeaddrinfo(void* ai);
}

namespace proton {

namespace {

// struct addrinfo (ADDRINFOA, x64)
struct AddrInfoA {
    std::int32_t ai_flags;       // +0x00
    std::int32_t ai_family;      // +0x04
    std::int32_t ai_socktype;    // +0x08
    std::int32_t ai_protocol;    // +0x0c
    std::uint64_t ai_addrlen;    // +0x10
    char* ai_canonname;          // +0x18
    void* ai_addr;               // +0x20
    AddrInfoA* ai_next;          // +0x28
};
static_assert(offsetof(AddrInfoA, ai_addrlen) == 0x10);
static_assert(offsetof(AddrInfoA, ai_addr) == 0x20);
static_assert(offsetof(AddrInfoA, ai_next) == 0x28);

// std::string::compare as inlined by the original: memcmp over the shorter
// length (skipped when it is 0), then the length difference clamped to int.
inline int StrCompare(const char* a, std::uint64_t alen, const char* b, std::uint64_t blen) {
    std::uint64_t n = blen < alen ? blen : alen;
    if (n != 0) {
        int r = sub_1409e1468(a, b, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(alen - blen);
    if (d > 0x7fffffffll) return 0x7fffffff;
    if (d < -0x80000000ll) return static_cast<int>(0x80000000u);
    return static_cast<int>(d);
}

inline HostEntryNode* AsEntry(gt::RbNodeBase* n) { return reinterpret_cast<HostEntryNode*>(n); }
inline gt::RbNodeBase* Header(gt::RbTree* t) { return reinterpret_cast<gt::RbNodeBase*>(&t->header); }

constexpr std::uint64_t kAddrVecMax = 0xe38e38e38e38e3ull;  // max_size() of vector<Address>

}  // namespace

// 0x1405da940
void NetSocket_Destructor(NetSocket* self) {
    self->vtable = GB_GP(const void, 0x140c8e690);
    self->m_bWasDisconnected = 0;
    if (self->m_socket != -1)
        closesocket(static_cast<std::uint64_t>(static_cast<std::int64_t>(self->m_socket)));
    char* w = self->m_writeBuffer.begin;
    if (w != nullptr)
        sub_140af1ff0(w, static_cast<std::uint64_t>(self->m_writeBuffer.end_of_storage - w));
    char* r = self->m_readBuffer.begin;
    if (r != nullptr)
        sub_140af1ff0(r, static_cast<std::uint64_t>(self->m_readBuffer.end_of_storage - r));
}

// 0x1405da9a0
void NetSocket_DeletingDestructor(NetSocket* self) {
    self->vtable = GB_GP(const void, 0x140c8e690);
    self->m_bWasDisconnected = 0;
    if (self->m_socket != -1)
        closesocket(static_cast<std::uint64_t>(static_cast<std::int64_t>(self->m_socket)));
    char* w = self->m_writeBuffer.begin;
    if (w != nullptr)
        sub_140af1ff0(w, static_cast<std::uint64_t>(self->m_writeBuffer.end_of_storage - w));
    char* r = self->m_readBuffer.begin;
    if (r != nullptr)
        sub_140af1ff0(r, static_cast<std::uint64_t>(self->m_readBuffer.end_of_storage - r));
    sub_140af1ff0(self, 0x50);
}

// 0x1405dad70
void NetSocket_UpdateWrite(NetSocket* self) {
    if (self->m_socket == -1) return;
    char* e = self->m_writeBuffer.end;
    char* b = self->m_writeBuffer.begin;
    if (e == b) return;
    int len = static_cast<int>(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(e)) -
                               static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(b)));
    int written = send(static_cast<std::uint64_t>(static_cast<std::int64_t>(self->m_socket)), b, len, 0);
    if (written <= 0) return;
    // m_writeBuffer.erase(begin, begin + written)
    char* base = self->m_writeBuffer.begin;
    char* first = base + static_cast<std::uint32_t>(written);
    char* last = self->m_writeBuffer.end;
    std::int64_t n = last - first;
    if (first != last) {
        if (n > 1) {
            base = static_cast<char*>(sub_1409e1478(base, first, static_cast<std::uint64_t>(n)));
            last = self->m_writeBuffer.end;
            n = last - first;
        } else if (n == 1) {
            *base = *first;
            last = self->m_writeBuffer.end;
            n = last - first;
        }
    }
    char* ne = base + n;
    if (ne != last) self->m_writeBuffer.end = ne;
    self->m_idleTimer = GetTickCount();
}

// 0x1405dae10
void NetSocket_WriteBytes(NetSocket* self, const char* data, std::uint64_t n) {
    if (n == 0) return;
    char* eos = self->m_writeBuffer.end_of_storage;   // r12
    char* finish = self->m_writeBuffer.end;           // r10
    if (static_cast<std::uint64_t>(eos - finish) >= n) {
        sub_1409e1470(finish, data, n);
        self->m_writeBuffer.end += n;
        sub_1405dad70(self);
        return;
    }
    char* start = self->m_writeBuffer.begin;          // r13
    std::uint64_t size = static_cast<std::uint64_t>(finish - start);
    if (0x7fffffffffffffffull - size < n)
        sub_140b99a30(GB_GP(const char, 0x140c8d6d5));  // "vector::_M_range_insert"
    std::uint64_t len = (n >= size ? n : size) + size;
    if (len > 0x7fffffffffffffffull) len = 0x7fffffffffffffffull;
    char* nb = static_cast<char*>(sub_140af2030(len));
    for (std::uint64_t i = 0; i != size; ++i) nb[i] = start[i];
    char* nf = static_cast<char*>(sub_1409e1470(nb + size, data, n)) + n;
    if (start != nullptr) sub_140af1ff0(start, static_cast<std::uint64_t>(eos - start));
    self->m_writeBuffer.begin = nb;
    self->m_writeBuffer.end = nf;
    self->m_writeBuffer.end_of_storage = nb + len;
    sub_1405dad70(self);
}

// 0x1405db0c0
int HostResolver_ResolveWithGetaddrinfo(const char* host, gt::RawVector<HostAddress>* out) {
    if (out->begin != out->end) out->end = out->begin;
    AddrInfoA hints;
    hints.ai_flags = 0;
    hints.ai_family = 2;    // AF_INET
    hints.ai_socktype = 1;  // SOCK_STREAM
    hints.ai_protocol = 6;  // IPPROTO_TCP
    hints.ai_addrlen = 0;
    hints.ai_canonname = nullptr;
    hints.ai_addr = nullptr;
    hints.ai_next = nullptr;
    AddrInfoA* pInfo = nullptr;
    int rv = getaddrinfo(host, nullptr, &hints, reinterpret_cast<void**>(&pInfo));
    if (rv != 0) return rv;
    HostAddress a;  // one stack slot reused for every entry, as in the original
    for (AddrInfoA* p = pInfo; p != nullptr; p = p->ai_next) {
        if (p->ai_addr == nullptr || p->ai_addrlen > 0x80) continue;
        a.family = p->ai_family;
        a.socktype = p->ai_socktype;
        a.protocol = p->ai_protocol;
        __builtin_memcpy(a.addr, p->ai_addr, static_cast<std::uint32_t>(p->ai_addrlen));
        a.addrLen = static_cast<std::int32_t>(p->ai_addrlen);
        // out.push_back(a)
        HostAddress* fin = out->end;
        HostAddress* eos = out->end_of_storage;
        if (fin != eos) {
            *fin = a;
            out->end = fin + 1;
            continue;
        }
        HostAddress* old = out->begin;
        std::uint64_t bytes = static_cast<std::uint64_t>(reinterpret_cast<char*>(fin) -
                                                         reinterpret_cast<char*>(old));
        std::uint64_t cnt = bytes / sizeof(HostAddress);
        if (cnt == kAddrVecMax)
            sub_140b99a30(GB_GP(const char, 0x140c8dd19));  // "vector::_M_realloc_append"
        std::uint64_t grow = cnt + (cnt != 0 ? cnt : 1);
        if (grow > kAddrVecMax) grow = kAddrVecMax;
        std::uint64_t nbytes = grow * sizeof(HostAddress);
        HostAddress* nb = static_cast<HostAddress*>(sub_140af2030(nbytes));
        *reinterpret_cast<HostAddress*>(reinterpret_cast<char*>(nb) + bytes) = a;
        HostAddress* d = nb;
        for (HostAddress* s = old; s != fin; ++s, ++d) *d = *s;
        HostAddress* nf = d + 1;
        if (old != nullptr)
            sub_140af1ff0(old, static_cast<std::uint64_t>(reinterpret_cast<char*>(eos) -
                                                          reinterpret_cast<char*>(old)));
        out->begin = nb;
        out->end = nf;
        out->end_of_storage = reinterpret_cast<HostAddress*>(reinterpret_cast<char*>(nb) + nbytes);
    }
    freeaddrinfo(pInfo);
    return -static_cast<int>(out->end == out->begin);
}

// 0x1405db620
RbInsertPos* HostMap_GetInsertUniquePos(RbInsertPos* res, gt::RbTree* tree, const char* k,
                                        std::uint64_t klen) {
    gt::RbNodeBase* header = Header(tree);
    gt::RbNodeBase* x = static_cast<gt::RbNodeBase*>(tree->header.parent);
    gt::RbNodeBase* y = header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        HostEntryNode* e = AsEntry(x);
        comp = StrCompare(k, klen, e->key.ptr, e->key.length) < 0;
        x = comp ? x->left : x->right;
    }
    gt::RbNodeBase* j = y;
    if (comp) {
        if (j == static_cast<gt::RbNodeBase*>(tree->header.left)) {
            res->first = nullptr;
            res->second = y;
            return res;
        }
        j = sub_140aec1b0(j);
    }
    HostEntryNode* je = AsEntry(j);
    if (StrCompare(je->key.ptr, je->key.length, k, klen) < 0) {
        res->first = nullptr;
        res->second = y;
    } else {
        res->first = j;
        res->second = nullptr;
    }
    return res;
}

// 0x1405dc180
HostEntryNode* HostMap_EmplaceHintUnique(gt::RbTree* tree, gt::RbNodeBase* pos,
                                         const CxxString* const* key_tuple) {
    HostEntryNode* z = static_cast<HostEntryNode*>(sub_140af2030(0x68));
    const CxxString* key = *key_tuple;
    z->key.ptr = z->key.buf;
    try {
        sub_1400883a0(&z->key, key->ptr, key->length);
    } catch (...) {
        sub_140af1ff0(z, 0x68);
        throw;
    }
    const char* zk = z->key.ptr;
    std::uint64_t zl = z->key.length;
    *reinterpret_cast<std::uint64_t*>(&z->bPending) = 0;  // bPending + lastError
    z->addrs.begin = nullptr;
    z->addrs.end = nullptr;
    z->addrs.end_of_storage = nullptr;
    z->stamp = 0;

    gt::RbNodeBase* header = Header(tree);
    gt::RbNodeBase* leftmost = static_cast<gt::RbNodeBase*>(tree->header.left);
    gt::RbNodeBase* rightmost = static_cast<gt::RbNodeBase*>(tree->header.right);
    gt::RbNodeBase* x;
    gt::RbNodeBase* p;
    bool unique = false;
    if (pos == header) {
        HostEntryNode* rm = AsEntry(rightmost);
        if (tree->header.node_count != 0 &&
            StrCompare(rm->key.ptr, rm->key.length, zk, zl) < 0) {
            x = nullptr;
            p = rightmost;
        } else {
            unique = true;
        }
    } else {
        HostEntryNode* pe = AsEntry(pos);
        if (StrCompare(zk, zl, pe->key.ptr, pe->key.length) < 0) {
            if (pos == leftmost) {
                x = pos;
                p = pos;
            } else {
                gt::RbNodeBase* before = sub_140aec1b0(pos);
                HostEntryNode* be = AsEntry(before);
                if (StrCompare(be->key.ptr, be->key.length, zk, zl) < 0) {
                    if (before->right == nullptr) {
                        x = nullptr;
                        p = before;
                    } else {
                        x = pos;
                        p = pos;
                    }
                } else {
                    unique = true;
                }
            }
        } else if (StrCompare(pe->key.ptr, pe->key.length, zk, zl) < 0) {
            if (pos == rightmost) {
                x = nullptr;
                p = pos;
            } else {
                gt::RbNodeBase* after = sub_140aec260(pos);
                HostEntryNode* ae = AsEntry(after);
                if (sub_14017e280(zk, zl, ae->key.ptr, ae->key.length) < 0) {
                    if (pos->right == nullptr) {
                        x = nullptr;
                        p = pos;
                    } else {
                        x = after;
                        p = after;
                    }
                } else {
                    unique = true;
                }
            }
        } else {
            x = pos;
            p = nullptr;
        }
    }
    if (unique) {
        RbInsertPos r;
        sub_1405db620(&r, tree, zk, zl);
        x = r.first;
        p = r.second;
    }
    if (p != nullptr) {
        bool insert_left = x != nullptr || p == header;
        if (!insert_left) {
            HostEntryNode* pe = AsEntry(p);
            insert_left = sub_14017e280(zk, zl, pe->key.ptr, pe->key.length) < 0;
        }
        sub_140aecde0(insert_left, &z->base, p, header);
        ++tree->header.node_count;
        return z;
    }
    if (z->key.ptr != z->key.buf) sub_140af1ff0(z->key.ptr, z->key.capacity + 1);
    sub_140af1ff0(z, 0x68);
    return AsEntry(x);
}

namespace {
struct CacheUnlock {
    HostCache* c;
    ~CacheUnlock() { gb_pthread_mutex_unlock(c); }
};
struct AddrVecFree {
    gt::RawVector<HostAddress>* v;
    ~AddrVecFree() {
        HostAddress* b = v->begin;
        if (b != nullptr)
            sub_140af1ff0(b, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->end_of_storage) -
                                                        reinterpret_cast<char*>(b)));
    }
};
}  // namespace

// 0x1405dc520
void HostResolver_Store(const CxxString* key, const gt::RawVector<HostAddress>* addrs, int err) {
    HostCache* c = GB_G(HostCache*, 0x140df0b20);  // g_pHostCache
    if (c == nullptr) {
        c = static_cast<HostCache*>(sub_140af2030(0x58));
        gb_pthread_mutex_init(c, nullptr);
        c->entries.header.color = 0;
        c->entries.header.parent = nullptr;
        c->entries.header.left = &c->entries.header;
        c->entries.header.right = &c->entries.header;
        c->entries.header.node_count = 0;
        c->refreshAgeMS = 60000;
        c->pending = 0;
        c->workers.end_of_storage = nullptr;
        GB_G(HostCache*, 0x140df0b20) = c;
        c->workers.begin = nullptr;
        c->workers.end = nullptr;
    }
    int e = gb_pthread_mutex_lock(c);
    if (e != 0) sub_140b99eb0(e);
    CacheUnlock unlock{c};

    // pCache->entries[key]
    gt::RbNodeBase* header = Header(&c->entries);
    gt::RbNodeBase* y = header;
    gt::RbNodeBase* x = static_cast<gt::RbNodeBase*>(c->entries.header.parent);
    const char* k = key->ptr;
    std::uint64_t klen = key->length;
    while (x != nullptr) {
        HostEntryNode* xe = AsEntry(x);
        if (StrCompare(xe->key.ptr, xe->key.length, k, klen) < 0) {
            x = x->right;
        } else {
            y = x;
            x = x->left;
        }
    }
    HostEntryNode* it = AsEntry(y);
    if (y == header || StrCompare(k, klen, it->key.ptr, it->key.length) < 0) {
        const CxxString* kp = key;
        it = sub_1405dc180(&c->entries, y, &kp);
    }
    if (it->bPending != 0) {
        it->bPending = 0;
        c->pending--;
    }
    it->lastError = err;
    if (err == 0 && addrs->end != addrs->begin) sub_1405d9680(&it->addrs, addrs);
    it->stamp = sub_140acb700();
}

// 0x1405dc740
void HostResolver_PrefetchWorker_Run(PrefetchThreadState* self) {
    gt::RawVector<HostAddress> addrs{nullptr, nullptr, nullptr};
    AddrVecFree guard{&addrs};
    int err = sub_1405db0c0(self->h.ptr, &addrs);
    sub_1405dc520(&self->key, &addrs, err);
    __atomic_store_n(self->done, static_cast<std::uint8_t>(1), __ATOMIC_SEQ_CST);
}

}  // namespace proton

GB_HOOK(0x1405da940, proton::NetSocket_Destructor)
GB_HOOK(0x1405da9a0, proton::NetSocket_DeletingDestructor)
GB_HOOK(0x1405dad70, proton::NetSocket_UpdateWrite)
GB_HOOK(0x1405dae10, proton::NetSocket_WriteBytes)
GB_HOOK(0x1405db0c0, proton::HostResolver_ResolveWithGetaddrinfo)
GB_HOOK(0x1405db620, proton::HostMap_GetInsertUniquePos)
GB_HOOK(0x1405dc180, proton::HostMap_EmplaceHintUnique)
GB_HOOK(0x1405dc520, proton::HostResolver_Store)
GB_HOOK(0x1405dc740, proton::HostResolver_PrefetchWorker_Run)
