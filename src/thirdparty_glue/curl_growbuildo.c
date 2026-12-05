/* curl_growbuildo.c - Growbuildo-specific libcurl code (GB_CURL_SWAP).
 *
 * None found.  All 1621 original curl functions are instruction-for-
 * instruction identical (normalized disassembly) to pristine curl 8.23.0
 * compiled with this toolchain and the CMake configuration in
 * include/curl_config.h, with identical call targets and identical referenced
 * constants (strings, tables, scheme/filter/handler descriptors); the 9 upstream
 * objects missing from the image are simply not pulled from the static library.
 * No function exists in the curl part of the image that upstream does not
 * define.  patches/curl.patch is therefore empty.  third_party/curl-SWAP.md
 * section 4.
 */
#include <gb/libswap.h>
#if GB_CURL_SWAP
typedef int gb_curl_growbuildo_empty_tu; /* ISO C: a TU must not be empty */
#endif
