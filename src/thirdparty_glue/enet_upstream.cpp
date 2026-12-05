// enet_upstream.cpp - placeholder for the ENet library swap (GB_ENET_SWAP).
//
// STATUS: the swap is NOT implemented and GB_ENET_SWAP is 0 (include/gb/
// libswap.h); this translation unit compiles to nothing and the original ENet
// code in the image runs unchanged.  Why, with the evidence and the exact list
// of prerequisites: third_party/enet-SWAP.md (VA map: third_party/enet-map.tsv).
//
// Short version:
//  * Base version: the original ENet is zpl-c/enet single-header code of the
//    2.3.7 .. 2.5.0 family (pre-1.3.16 peer with six command lists and
//    needsDispatch, ENetOutgoingCommand.roundTripTimeoutLimit,
//    ENET_HOST_DEFAULT_MTU 1392, "Copyright (c) 2017-2021"), compiled in a C++
//    translation unit under LTO, plus the range coder of lsalzman compress.c.
//    No ENet version recorded in third_party/LOCK.json (lsalzman 1.3.18,
//    zpl 2.6.0 .. 2.7.3) is that base: all of them have the merged
//    outgoingCommands/outgoingSendReliableCommands queues, a 5-list peer and
//    sendAttempts-based timeouts, i.e. different protocol behaviour.
//  * Fork: ENetHost carries 360 extra bytes (SOCKS5 proxy socket/address/
//    credentials/state, alternative packet header switches, connect counter
//    and a "/home/ubuntu/load/%s_%u" statistics file path); enet_host_create,
//    enet_host_destroy, enet_host_service, enet_protocol_send_outgoing_commands,
//    enet_protocol_handle_connect and enet_peer_send carry fork code.
//  * State: ENet's static clock (0x140dedcb0..0x140dedcd0) is also read and
//    written by eight application functions that inline enet_time_get, three
//    of which are not translated yet (0x1405bc580, 0x1405b7070, 0x1405b88d0).
//
// When those prerequisites are met this file is meant to become ONE C++
// translation unit (the original ENet code was compiled as C++: the fork's
// snprintf binds __mingw_snprintf 0x1409d5840) that #defines
// ENET_IMPLEMENTATION, includes the pristine base header with
// patches/enet.patch applied and the pristine lsalzman compress.c, and
// provides entry points for the LTO clones listed in enet-map.tsv
// (enet_host_service constprop timeout=0, enet_peer_send constprop channel 0,
// enet_socket_receive constprop bufferCount=1, enet_protocol_dispatch_state
// constprop ZOMBIE, enet_protocol_handle_connect without the header argument,
// enet_peer_remove_incoming_commands isra).
#include <gb/libswap.h>

#if GB_ENET_SWAP
#error "GB_ENET_SWAP=1 is not supported yet: the ENet swap prerequisites are not met (third_party/enet-SWAP.md)"
#endif
