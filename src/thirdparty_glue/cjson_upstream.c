/* cjson_upstream.c - pristine cJSON 1.7.10 (third_party/cjson/cJSON-1.7.10,
 * LOCK.json sha256 of the tarball cc544fdd...; cJSON.c a2470214..., cJSON.h
 * f1a5e0b2...) built as ONE C translation unit, plus non-static entry points
 * for the static functions / LTO clones that exist as separate functions in
 * the original image.  The GB_HOOK records live in cjson_hooks.cpp (hooks are
 * C++ only).  Rationale, VA map and evidence: third_party/cjson-SWAP.md.
 *
 * Why C: the original cJSON code was compiled as C.  Its print_number calls
 * the UCRT inline sprintf/sscanf wrappers (0x1409e1010 / 0x1409e1710:
 * __local_stdio_printf_options + __stdio_common_vs{printf,scanf}), and
 * parse_number calls the UCRT strtod import (0x1409e1658) - i.e.
 * __USE_MINGW_ANSI_STDIO was 0, which is what a C TU without libstdc++
 * headers gets.  (A C++ TU would bind __mingw_sprintf / __mingw_strtod.)
 *
 * Configuration: stock cJSON.h with CJSON_HIDE_SYMBOLS (no dllexport): the
 * original image keeps its own export directory, whose 74 cJSON_* entries
 * point at the original entries, which are all hooked; new code may not carry
 * an .edata section (build.py).  No ENABLE_LOCALES
 * (get_decimal_point returns '.'; the original has no localeconv call),
 * CJSON_NESTING_LIMIT 1000 (default).
 *
 * Library state (global_hooks, global_error, cJSON_Version's buffer) lives
 * only in this TU once the swap is active: in the original image those
 * objects (0x140b9beb0, 0x140defcf0, 0x140defcd8) are referenced exclusively
 * by the 83 hooked cJSON functions (xref scan, cjson-SWAP.md section 3).
 */
#include <gb/libswap.h>
#if GB_CJSON_SWAP

#define CJSON_HIDE_SYMBOLS
#include <stddef.h>
#include <stdio.h>

/* Bind sprintf/sscanf to the original image's instances of the UCRT inline
 * wrappers instead of emitting new inline copies: the original
 * print_number calls exactly these two functions, and binding them keeps a
 * single __local_stdio_printf_options option storage (0x1409e10c0). */
extern int sub_1409e1010(char* buffer, const char* format, ...); /* sprintf (UCRT inline) */
extern int sub_1409e1710(const char* buffer, const char* format, ...); /* sscanf (UCRT inline) */
#define sprintf sub_1409e1010
#define sscanf sub_1409e1710

/* ------------------------------------------------------------ pristine source */
#include "cJSON.c"

/* ------------------------------------------------------------ layout identity
 * Original app code reads cJSON nodes directly (e.g. 0x140497700 /
 * 0x1404a1f80 walk item->child/next and read type/valuestring/valuedouble).
 * Offsets from the original cJSON code: */
_Static_assert(offsetof(cJSON, next) == 0x00, "item->next (0x1404ac229)");
_Static_assert(offsetof(cJSON, prev) == 0x08, "item->prev");
_Static_assert(offsetof(cJSON, child) == 0x10, "item->child (0x1404ac234)");
_Static_assert(offsetof(cJSON, type) == 0x18, "item->type (0x1404ac0c7)");
_Static_assert(offsetof(cJSON, valuestring) == 0x20, "item->valuestring (0x1404ac0cd)");
_Static_assert(offsetof(cJSON, valueint) == 0x28, "item->valueint");
_Static_assert(offsetof(cJSON, valuedouble) == 0x30, "item->valuedouble");
_Static_assert(offsetof(cJSON, string) == 0x38, "item->string (0x1404ab240: v4[7])");
_Static_assert(sizeof(cJSON) == 0x40, "cJSON_New_Item allocates 0x40");
_Static_assert(sizeof(internal_hooks) == 0x18, "global_hooks 0x140b9beb0..0x140b9bec8");
_Static_assert(offsetof(parse_buffer, offset) == 0x10, "buffer->offset (0x1404aad30)");
_Static_assert(offsetof(printbuffer, noalloc) == 0x20 && offsetof(printbuffer, hooks) == 0x28,
               "p->noalloc +0x20, p->hooks.reallocate +0x38 (0x1404aadc0)");

/* ------------------------------------------------------------ static entry points
 * One per original static function / LTO clone (cjson-SWAP.md table B).  The
 * original clones that dropped a NULL check (.part) or constant-propagated an
 * argument (.constprop) are served by the full upstream function with the
 * constant supplied here; for every input the clone accepts the result is
 * identical. */
cJSON_bool gb_cjson_parse_string(cJSON* const item, parse_buffer* const input_buffer) {
    return parse_string(item, input_buffer); /* 0x1404aa7d0 */
}
parse_buffer* gb_cjson_buffer_skip_whitespace(parse_buffer* const buffer) {
    return buffer_skip_whitespace(buffer); /* 0x1404aad30 */
}
unsigned char* gb_cjson_ensure(printbuffer* const p, size_t needed) {
    return ensure(p, needed); /* 0x1404aadc0 */
}
cJSON_bool gb_cjson_print_string_ptr(const unsigned char* const input, printbuffer* const output_buffer) {
    return print_string_ptr(input, output_buffer); /* 0x1404aaf40 (.part: input != NULL) */
}
cJSON_bool gb_cjson_add_item_to_object(cJSON* const object, const char* const string, cJSON* const item) {
    /* 0x1404ab180: add_item_to_object.constprop (hooks = &global_hooks, constant_key = false) */
    return add_item_to_object(object, string, item, &global_hooks, false);
}
cJSON* gb_cjson_get_object_item(const cJSON* const object, const char* const name, const cJSON_bool case_sensitive) {
    return get_object_item(object, name, case_sensitive); /* 0x1404ab240 */
}
cJSON_bool gb_cjson_print_value(const cJSON* const item, printbuffer* const output_buffer) {
    return print_value(item, output_buffer); /* 0x1404ab320 (.part: item/output_buffer != NULL) */
}
cJSON_bool gb_cjson_parse_value(cJSON* const item, parse_buffer* const input_buffer) {
    return parse_value(item, input_buffer); /* 0x1404ac280 */
}

#endif /* GB_CJSON_SWAP */
