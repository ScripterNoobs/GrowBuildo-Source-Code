/* cjson_growbuildo.c - Growbuildo-specific code found in the original cJSON
 * region (counterpart of lua_growbuildo.c).
 *
 * For cJSON 1.7.10 there is none: all 83 functions of the original cJSON code
 * (0x1404aa7d0..0x1404af0f7, interleaved by LTO with app functions such as
 * 0x1404aba50..0x1404abf40) map to upstream functions of the pristine
 * cJSON.c, no function lacks an upstream counterpart, and no body diverges
 * beyond GCC LTO inlining/cloning (same literals, same constants, same CRT
 * callees; see third_party/cjson-SWAP.md section 4).  patches/cjson.patch is
 * therefore empty.  The ABI adapters for the LTO clones (.part/.constprop)
 * are not modifications and live in cjson_upstream.c.
 *
 * Kept as a (deliberately empty) translation unit so that a later finding has
 * an obvious home.
 */
typedef int gb_cjson_growbuildo_no_code;
