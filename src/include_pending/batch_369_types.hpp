// Types for batch pr-0370 (index 369). Pending; owner: this batch.
// Proton SDK cb6a6d9ea5: Network/NetSocket.{h,cpp} (incl. HostResolver),
// Network/NetHTTP.{h,cpp}, Renderer/SurfaceAnim, Renderer/SoftSurface.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_inventory.hpp>  // gt::inventory::CxxString, gt::inventory::Vec2f
#include <gt/types_options.hpp>    // gt::RawVector<T>, gt::RbNodeBase, gt::RbTree

namespace proton {

using CxxString = gt::inventory::CxxString;
using Vec2f = gt::inventory::Vec2f;

// HostResolver::Address (0x90 bytes; vector stride 0x90 / 0xe38e38e38e38e3 max).
struct HostAddress {
    std::int32_t family;      // +0x00
    std::int32_t socktype;    // +0x04
    std::int32_t protocol;    // +0x08
    std::uint8_t addr[128];   // +0x0c (a sockaddr_storage)
    std::int32_t addrLen;     // +0x8c
};
static_assert(offsetof(HostAddress, protocol) == 0x08);
static_assert(offsetof(HostAddress, addr) == 0x0c);
static_assert(offsetof(HostAddress, addrLen) == 0x8c);
static_assert(sizeof(HostAddress) == 0x90);  // proven: vector stride

// class NetSocket (vtable 0x140c8e690), size 0x50 (deleting dtor frees 0x50).
struct NetSocket {
    const void* vtable;                     // +0x00
    std::int32_t m_socket;                  // +0x08
    std::uint8_t unknown_0c[4];
    gt::RawVector<char> m_readBuffer;       // +0x10
    gt::RawVector<char> m_writeBuffer;      // +0x28
    std::uint32_t m_idleTimer;              // +0x40
    std::uint32_t m_idleReadTimer;          // +0x44
    std::uint8_t m_bWasDisconnected;        // +0x48
    std::uint8_t m_loggingEnabled;          // +0x49
    std::uint8_t unknown_4a[6];
};
static_assert(offsetof(NetSocket, m_socket) == 0x08);
static_assert(offsetof(NetSocket, m_readBuffer) == 0x10);
static_assert(offsetof(NetSocket, m_writeBuffer) == 0x28);
static_assert(offsetof(NetSocket, m_idleTimer) == 0x40);
static_assert(offsetof(NetSocket, m_bWasDisconnected) == 0x48);
static_assert(sizeof(NetSocket) == 0x50);  // proven: operator delete(p, 0x50)

// class NetHTTP (vtable 0x140c8e6b0), size 0x200 (deleting dtor frees 0x200).
struct NetHTTP {
    const void* vtable;                          // +0x000
    CxxString m_serverName;                      // +0x008
    CxxString m_query;                           // +0x028
    CxxString m_replyHeader;                     // +0x048
    std::int32_t m_port;                         // +0x068
    std::int32_t m_endOfDataSignal;              // +0x06c
    NetSocket m_netSocket;                       // +0x070
    std::int32_t m_state;                        // +0x0c0
    std::int32_t m_error;                        // +0x0c4
    gt::RawVector<std::uint8_t> m_downloadData;  // +0x0c8
    CxxString m_downloadHeader;                  // +0x0e0
    std::uint32_t m_expectedFileBytes;           // +0x100
    std::int32_t m_resultCode;                   // +0x104
    CxxString m_postData;                        // +0x108
    std::uint32_t m_timer;                       // +0x128
    std::int32_t m_idleTimeOutMS;                // +0x12c
    void* m_pFile;                               // +0x130 FILE*
    std::int32_t m_bytesWrittenToFile;           // +0x138
    std::uint8_t unknown_13c[4];
    CxxString m_fileName;                        // +0x140
    CxxString m_contentType;                     // +0x160
    std::uint8_t m_bHasEncodedPostData;          // +0x180
    std::uint8_t m_bForcePost;                   // +0x181
    std::uint8_t unknown_182[6];
    CxxString m_postHeaderOverride;              // +0x188
    std::uint8_t m_bStreamMode;                  // +0x1a8
    std::uint8_t m_bChunked;                     // +0x1a9
    std::uint8_t unknown_1aa[6];
    CxxString m_streamBody;                      // +0x1b0
    std::int32_t m_chunkState;                   // +0x1d0
    std::uint8_t unknown_1d4[4];
    std::uint64_t m_chunkBytesLeft;              // +0x1d8
    CxxString m_chunkLine;                       // +0x1e0
};
static_assert(offsetof(NetHTTP, m_serverName) == 0x008);
static_assert(offsetof(NetHTTP, m_query) == 0x028);
static_assert(offsetof(NetHTTP, m_replyHeader) == 0x048);
static_assert(offsetof(NetHTTP, m_endOfDataSignal) == 0x06c);
static_assert(offsetof(NetHTTP, m_netSocket) == 0x070);
static_assert(offsetof(NetHTTP, m_state) == 0x0c0);
static_assert(offsetof(NetHTTP, m_error) == 0x0c4);
static_assert(offsetof(NetHTTP, m_downloadData) == 0x0c8);
static_assert(offsetof(NetHTTP, m_downloadHeader) == 0x0e0);
static_assert(offsetof(NetHTTP, m_expectedFileBytes) == 0x100);
static_assert(offsetof(NetHTTP, m_postData) == 0x108);
static_assert(offsetof(NetHTTP, m_pFile) == 0x130);
static_assert(offsetof(NetHTTP, m_fileName) == 0x140);
static_assert(offsetof(NetHTTP, m_contentType) == 0x160);
static_assert(offsetof(NetHTTP, m_postHeaderOverride) == 0x188);
static_assert(offsetof(NetHTTP, m_bStreamMode) == 0x1a8);
static_assert(offsetof(NetHTTP, m_streamBody) == 0x1b0);
static_assert(offsetof(NetHTTP, m_chunkLine) == 0x1e0);
static_assert(sizeof(NetHTTP) == 0x200);  // proven: operator delete(p, 0x200)

// std::map<std::string, HostEntry> node (operator new(0x68)).
struct HostEntryNode {
    gt::RbNodeBase base;                      // +0x00
    CxxString key;                            // +0x20
    gt::RawVector<HostAddress> addrs;         // +0x40 HostEntry::addrs
    std::int64_t stamp;                       // +0x58 steady_clock::time_point
    std::uint8_t bPending;                    // +0x60
    std::uint8_t unknown_61[3];
    std::int32_t lastError;                   // +0x64
};
static_assert(offsetof(HostEntryNode, key) == 0x20);
static_assert(offsetof(HostEntryNode, addrs) == 0x40);
static_assert(offsetof(HostEntryNode, stamp) == 0x58);
static_assert(offsetof(HostEntryNode, bPending) == 0x60);
static_assert(offsetof(HostEntryNode, lastError) == 0x64);
static_assert(sizeof(HostEntryNode) == 0x68);  // proven: node allocation size

// HostCache (operator new(0x58)); g_pHostCache at 0x140df0b20.
struct HostCache {
    void* mutex;                              // +0x00 std::mutex (winpthread pthread_mutex_t)
    gt::RbTree entries;                       // +0x08 (header +0x10, count +0x30)
    std::uint32_t refreshAgeMS;               // +0x38
    std::int32_t pending;                     // +0x3c
    gt::RawVector<std::uint8_t> workers;      // +0x40 std::vector<Worker>
};
static_assert(offsetof(HostCache, entries) == 0x08);
static_assert(offsetof(HostCache, refreshAgeMS) == 0x38);
static_assert(offsetof(HostCache, pending) == 0x3c);
static_assert(offsetof(HostCache, workers) == 0x40);
static_assert(sizeof(HostCache) == 0x58);  // proven: allocation size

// std::thread::_State_impl of the HostResolver::Prefetch worker lambda
// [h, key, done].
struct PrefetchThreadState {
    const void* vtable;                       // +0x00
    CxxString h;                              // +0x08
    CxxString key;                            // +0x28
    std::uint8_t* done;                       // +0x48 std::atomic<bool>* (shared_ptr ptr)
    void* done_ctrl;                          // +0x50 shared_ptr control block
};
static_assert(offsetof(PrefetchThreadState, h) == 0x08);
static_assert(offsetof(PrefetchThreadState, key) == 0x28);
static_assert(offsetof(PrefetchThreadState, done) == 0x48);

// _Rb_tree::_M_get_insert_unique_pos result pair<_Base_ptr, _Base_ptr>.
struct RbInsertPos {
    gt::RbNodeBase* first;   // +0x00
    gt::RbNodeBase* second;  // +0x08
};
static_assert(sizeof(RbInsertPos) == 0x10);

// rtRectf (left, top, right, bottom).
struct Rectf {
    float left, top, right, bottom;
};
static_assert(sizeof(Rectf) == 0x10);

// Fields of Surface / SurfaceAnim touched by SurfaceAnim::BlitAnim.
struct SurfaceAnim {
    const void* vtable;                  // +0x00
    std::uint8_t unknown_08[0x1c];
    std::int32_t m_originalWidth;        // +0x24
    std::int32_t m_originalHeight;       // +0x28
    std::uint8_t unknown_2c[0x50];
    float m_frameWidth;                  // +0x7c
    float m_frameHeight;                 // +0x80
};
static_assert(offsetof(SurfaceAnim, m_originalWidth) == 0x24);
static_assert(offsetof(SurfaceAnim, m_originalHeight) == 0x28);
static_assert(offsetof(SurfaceAnim, m_frameWidth) == 0x7c);
static_assert(offsetof(SurfaceAnim, m_frameHeight) == 0x80);

// Fields of SoftSurface (vtable 0x140bbe6d0) touched by Kill / dtor.
struct SoftSurface {
    const void* vtable;                  // +0x000
    std::int32_t m_surfaceType;          // +0x008
    std::uint8_t unknown_00c[0xc];
    std::uint8_t* m_pPixels;             // +0x018
    std::uint8_t unknown_020[0xc];
    std::uint8_t m_bUsesAlpha;           // +0x02c
    std::uint8_t unknown_02d[3];
    std::int32_t m_colorKeyType;         // +0x030
    std::uint8_t unknown_034[0x408];
    std::uint8_t m_bModified;            // +0x43c
    std::uint8_t unknown_43d[3];
    std::int32_t m_memUsed;              // +0x440
};
static_assert(offsetof(SoftSurface, m_surfaceType) == 0x008);
static_assert(offsetof(SoftSurface, m_pPixels) == 0x018);
static_assert(offsetof(SoftSurface, m_bUsesAlpha) == 0x02c);
static_assert(offsetof(SoftSurface, m_colorKeyType) == 0x030);
static_assert(offsetof(SoftSurface, m_bModified) == 0x43c);
static_assert(offsetof(SoftSurface, m_memUsed) == 0x440);

}  // namespace proton
