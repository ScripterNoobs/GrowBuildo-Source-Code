// cjson_hooks.cpp - GB_HOOK records that route EVERY function of the original
// cJSON 1.7.10 code in Growbuildo.exe (0x1404aa7d0..0x1404af0f7, interleaved
// with app code by LTO) to the pristine upstream build in cjson_upstream.c.
// The whole library is swapped at once so that its static state
// (global_hooks, global_error, the cJSON_Version buffer) exists only in the
// new code.  VA map and evidence: third_party/cjson-SWAP.md.
#include <gb/libswap.h>
#if GB_CJSON_SWAP

#include <cstddef>

#define CJSON_HIDE_SYMBOLS  // plain declarations here; the definitions carry dllexport (discarded by gb.ld)
#include "cJSON.h"
#include <gb/hook.hpp>

// Entry points for the original static functions / LTO clones, defined in
// cjson_upstream.c (the struct parameters are opaque here).
extern "C" {
cJSON_bool gb_cjson_parse_string(cJSON* item, void* input_buffer);
void* gb_cjson_buffer_skip_whitespace(void* buffer);
unsigned char* gb_cjson_ensure(void* p, std::size_t needed);
cJSON_bool gb_cjson_print_string_ptr(const unsigned char* input, void* output_buffer);
cJSON_bool gb_cjson_add_item_to_object(cJSON* object, const char* string, cJSON* item);
cJSON* gb_cjson_get_object_item(const cJSON* object, const char* name, cJSON_bool case_sensitive);
cJSON_bool gb_cjson_print_value(const cJSON* item, void* output_buffer);
cJSON_bool gb_cjson_parse_value(cJSON* item, void* input_buffer);
}

// --- table B: static functions and LTO clones (no export name in the image).
// After the swap they are only reachable from the original exports, which are
// all hooked below (no code or data outside the cJSON set references them),
// so these hooks are for completeness of the swap.
GB_HOOK(0x1404aa7d0, gb_cjson_parse_string)            // parse_string
GB_HOOK(0x1404aad30, gb_cjson_buffer_skip_whitespace)  // buffer_skip_whitespace
GB_HOOK(0x1404aadc0, gb_cjson_ensure)                  // ensure
GB_HOOK(0x1404aaf40, gb_cjson_print_string_ptr)        // print_string_ptr.part.0
GB_HOOK(0x1404ab180, gb_cjson_add_item_to_object)      // add_item_to_object.constprop.0 (&global_hooks, false)
GB_HOOK(0x1404ab240, gb_cjson_get_object_item)         // get_object_item
GB_HOOK(0x1404ab320, gb_cjson_print_value)             // print_value.part.0
GB_HOOK(0x1404ac280, gb_cjson_parse_value)             // parse_value
// 0x1404acec0: get_object_item(object, string, false) clone = body of
// cJSON_GetObjectItem; the export 0x1404acf60 is a 5-byte jmp to it and app
// code (0x140497700, 0x1404a1f80) calls it directly.
GB_HOOK(0x1404acec0, cJSON_GetObjectItem)

// --- table A: the 74 PE exports (name from the image's export directory).
GB_HOOK(0x1404ac0b0, cJSON_GetErrorPtr)
GB_HOOK(0x1404ac0c0, cJSON_GetStringValue)
GB_HOOK(0x1404ac0e0, cJSON_Version)
GB_HOOK(0x1404ac120, cJSON_InitHooks)
GB_HOOK(0x1404ac210, cJSON_Delete)
GB_HOOK(0x1404ac780, cJSON_SetNumberHelper)
GB_HOOK(0x1404ac7c0, cJSON_ParseWithOpts)
GB_HOOK(0x1404aca20, cJSON_Parse)
GB_HOOK(0x1404aca30, cJSON_Print)
GB_HOOK(0x1404acba0, cJSON_PrintUnformatted)
GB_HOOK(0x1404acd10, cJSON_PrintBuffered)
GB_HOOK(0x1404acde0, cJSON_PrintPreallocated)
GB_HOOK(0x1404ace50, cJSON_GetArraySize)
GB_HOOK(0x1404ace80, cJSON_GetArrayItem)
GB_HOOK(0x1404acf60, cJSON_GetObjectItem)
GB_HOOK(0x1404acf70, cJSON_GetObjectItemCaseSensitive)
GB_HOOK(0x1404acfe0, cJSON_HasObjectItem)
GB_HOOK(0x1404ad000, cJSON_AddItemToArray)
GB_HOOK(0x1404ad040, cJSON_AddItemToObject)
GB_HOOK(0x1404ad110, cJSON_AddItemToObjectCS)
GB_HOOK(0x1404ad1c0, cJSON_AddItemReferenceToArray)
GB_HOOK(0x1404ad280, cJSON_AddItemReferenceToObject)
GB_HOOK(0x1404ad3c0, cJSON_AddNullToObject)
GB_HOOK(0x1404ad450, cJSON_AddTrueToObject)
GB_HOOK(0x1404ad4e0, cJSON_AddFalseToObject)
GB_HOOK(0x1404ad570, cJSON_AddBoolToObject)
GB_HOOK(0x1404ad600, cJSON_AddNumberToObject)
GB_HOOK(0x1404ad6d0, cJSON_CreateNumber)
GB_HOOK(0x1404ad770, cJSON_AddStringToObject)
GB_HOOK(0x1404ad840, cJSON_CreateString)
GB_HOOK(0x1404ad8e0, cJSON_AddRawToObject)
GB_HOOK(0x1404ad9b0, cJSON_CreateRaw)
GB_HOOK(0x1404ada50, cJSON_AddObjectToObject)
GB_HOOK(0x1404adae0, cJSON_AddArrayToObject)
GB_HOOK(0x1404adb70, cJSON_DetachItemViaPointer)
GB_HOOK(0x1404adbd0, cJSON_DetachItemFromArray)
GB_HOOK(0x1404adc50, cJSON_DeleteItemFromArray)
GB_HOOK(0x1404adcd0, cJSON_DetachItemFromObject)
GB_HOOK(0x1404add30, cJSON_DetachItemFromObjectCaseSensitive)
GB_HOOK(0x1404addd0, cJSON_DeleteItemFromObject)
GB_HOOK(0x1404ade40, cJSON_DeleteItemFromObjectCaseSensitive)
GB_HOOK(0x1404adef0, cJSON_InsertItemInArray)
GB_HOOK(0x1404adf90, cJSON_ReplaceItemViaPointer)
GB_HOOK(0x1404ae020, cJSON_ReplaceItemInArray)
GB_HOOK(0x1404ae0c0, cJSON_ReplaceItemInObject)
GB_HOOK(0x1404ae1e0, cJSON_ReplaceItemInObjectCaseSensitive)
GB_HOOK(0x1404ae320, cJSON_CreateNull)
GB_HOOK(0x1404ae360, cJSON_CreateTrue)
GB_HOOK(0x1404ae3a0, cJSON_CreateFalse)
GB_HOOK(0x1404ae3e0, cJSON_CreateBool)
GB_HOOK(0x1404ae420, cJSON_CreateStringReference)
GB_HOOK(0x1404ae460, cJSON_CreateObjectReference)
GB_HOOK(0x1404ae4a0, cJSON_CreateArrayReference)
GB_HOOK(0x1404ae4e0, cJSON_CreateArray)
GB_HOOK(0x1404ae520, cJSON_CreateObject)
GB_HOOK(0x1404ae560, cJSON_CreateIntArray)
GB_HOOK(0x1404ae680, cJSON_CreateFloatArray)
GB_HOOK(0x1404ae7e0, cJSON_CreateDoubleArray)
GB_HOOK(0x1404ae930, cJSON_CreateStringArray)
GB_HOOK(0x1404aea80, cJSON_Duplicate)
GB_HOOK(0x1404aec10, cJSON_Minify)
GB_HOOK(0x1404aed90, cJSON_IsInvalid)
GB_HOOK(0x1404aedb0, cJSON_IsFalse)
GB_HOOK(0x1404aedd0, cJSON_IsTrue)
GB_HOOK(0x1404aedf0, cJSON_IsBool)
GB_HOOK(0x1404aee10, cJSON_IsNull)
GB_HOOK(0x1404aee30, cJSON_IsNumber)
GB_HOOK(0x1404aee50, cJSON_IsString)
GB_HOOK(0x1404aee70, cJSON_IsArray)
GB_HOOK(0x1404aee90, cJSON_IsObject)
GB_HOOK(0x1404aeeb0, cJSON_IsRaw)
GB_HOOK(0x1404aeed0, cJSON_Compare)
GB_HOOK(0x1404af0e0, cJSON_malloc)
GB_HOOK(0x1404af0f0, cJSON_free)

#endif  // GB_CJSON_SWAP
