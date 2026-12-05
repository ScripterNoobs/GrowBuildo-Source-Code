/* zlib_upstream_inftrees.c - pristine zlib 1.4 inftrees.c as its own C translation
 * unit (inftrees.h / inflate.h / inffast.h have no include guards, so it
 * cannot join the unity TU zlib_upstream.c, which already includes
 * inflate.c).  Part of the zlib swap: third_party/zlib-SWAP.md. */
#include <gb/libswap.h>
#if GB_ZLIB_SWAP
#include "inftrees.c"
#endif /* GB_ZLIB_SWAP */
