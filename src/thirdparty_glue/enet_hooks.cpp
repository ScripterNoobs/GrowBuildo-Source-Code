// enet_hooks.cpp - GB_HOOK records of the ENet library swap (GB_ENET_SWAP).
//
// STATUS: none.  GB_ENET_SWAP is 0 and the swap is not implemented (see
// enet_upstream.cpp and third_party/enet-SWAP.md), so this file defines no
// hook and the original ENet code runs unchanged.
//
// The set a complete swap has to hook at once is third_party/enet-map.tsv:
// the 22 rows of kind enet-* / rangecoder (21 of them unhooked today;
// 0x1403f5e90 enet_peer_send is currently served by the hand translation in
// src/gt/world/gt-0276-misc.cpp) plus the 13 rows of kind app+inlined-enet
// whose translations must call the swapped ENet API instead of reproducing
// the inlined ENet code (8 of them read or write ENet's static clock).
#include <gb/libswap.h>

#if GB_ENET_SWAP
#error "GB_ENET_SWAP=1 is not supported yet (third_party/enet-SWAP.md)"
#endif
