#include "grngame/data/save.h"
#include "grngame/dev/logging.h"
#include "grngame/math/types.h"
#include "wren.h"
#include "grngame/bindings/wren/api/register.h"

#include <math.h>
#include <stdint.h>
#include <yyjson.h>

#ifndef GRNGAME_WASM

// Wren -> C: fixed slots + WrenHandle to avoid slot overwriting during recursion
#define SLOT_CONTAINER 1
#define SLOT_KEY 2
#define SLOT_VALUE 3

// C -> Wren: slot stacking to keep parent containers rooted for Wren's GC
#define SAVE_MAP_REQ_SLOTS(base) ((base) + 3)
#define SAVE_MAP_KEY_SLOT(base) ((base) + 1)
#define SAVE_MAP_VAL_SLOT(base) ((base) + 2)

#define SAVE_LIST_REQ_SLOTS(base) ((base) + 2)
#define SAVE_LIST_VAL_SLOT(base) ((base) + 1)

static yyjson_mut_val *SaveParseValueFromSlot(WrenVM *vm, yyjson_mut_doc *doc, int32 value_slot);
static void SavePushValueToSlot(WrenVM *vm, yyjson_mut_val *item, int32 slot);

static yyjson_mut_val *SaveParseMap(WrenVM *vm, yyjson_mut_doc *doc, WrenHandle *map_handle)
{
    yyjson_mut_val *obj = yyjson_mut_obj(doc);
    if (UNLIKELY(obj == NULL))
        return NULL;

    wrenEnsureSlots(vm, 4);
    wrenSetSlotHandle(vm, SLOT_CONTAINER, map_handle);
    const int32 capacity = wrenGetMapCapacity(vm, SLOT_CONTAINER);

    for (int32 i = 0; i < capacity; i++)
    {
        wrenSetSlotHandle(vm, SLOT_CONTAINER, map_handle);

        if (!wrenGetMapKey(vm, SLOT_CONTAINER, i, SLOT_KEY))
            continue;

        if (wrenGetSlotType(vm, SLOT_KEY) != WREN_TYPE_STRING)
            continue;

        // Copy key string into doc before recursion overwrites SLOT_KEY
        yyjson_mut_val *key = yyjson_mut_strcpy(doc, wrenGetSlotString(vm, SLOT_KEY));
        if (UNLIKELY(key == NULL))
            continue;

        wrenGetMapValue(vm, SLOT_CONTAINER, SLOT_KEY, SLOT_VALUE);
        yyjson_mut_val *val = SaveParseValueFromSlot(vm, doc, SLOT_VALUE);
        if (UNLIKELY(val == NULL))
            continue;

        yyjson_mut_obj_add(obj, key, val);
    }

    return obj;
}

static yyjson_mut_val *SaveParseList(WrenVM *vm, yyjson_mut_doc *doc, WrenHandle *list_handle)
{
    yyjson_mut_val *arr = yyjson_mut_arr(doc);
    if (UNLIKELY(arr == NULL))
        return NULL;

    wrenEnsureSlots(vm, 4);
    wrenSetSlotHandle(vm, SLOT_CONTAINER, list_handle);
    const int32 count = wrenGetListCount(vm, SLOT_CONTAINER);

    for (int32 i = 0; i < count; i++)
    {
        wrenSetSlotHandle(vm, SLOT_CONTAINER, list_handle);

        wrenGetListElement(vm, SLOT_CONTAINER, i, SLOT_VALUE);
        yyjson_mut_val *val = SaveParseValueFromSlot(vm, doc, SLOT_VALUE);
        if (UNLIKELY(val == NULL))
            continue;

        yyjson_mut_arr_append(arr, val);
    }

    return arr;
}

static yyjson_mut_val *SaveParseValueFromSlot(WrenVM *vm, yyjson_mut_doc *doc, int32 value_slot)
{
    switch (wrenGetSlotType(vm, value_slot))
    {
    case WREN_TYPE_NULL:
        return yyjson_mut_null(doc);

    case WREN_TYPE_BOOL:
        return yyjson_mut_bool(doc, wrenGetSlotBool(vm, value_slot));

    case WREN_TYPE_NUM: {
        const double num = wrenGetSlotDouble(vm, value_slot);
        if (isfinite(num) && trunc(num) == num && num >= (double)INT64_MIN && num < (double)INT64_MAX)
            return yyjson_mut_sint(doc, (int64_t)num);
        return yyjson_mut_real(doc, num);
    }

    case WREN_TYPE_STRING:
        return yyjson_mut_strcpy(doc, wrenGetSlotString(vm, value_slot));

    case WREN_TYPE_MAP: {
        WrenHandle *handle = wrenGetSlotHandle(vm, value_slot);
        yyjson_mut_val *result = SaveParseMap(vm, doc, handle);
        wrenReleaseHandle(vm, handle);
        return result;
    }

    case WREN_TYPE_LIST: {
        WrenHandle *handle = wrenGetSlotHandle(vm, value_slot);
        yyjson_mut_val *result = SaveParseList(vm, doc, handle);
        wrenReleaseHandle(vm, handle);
        return result;
    }

    case WREN_TYPE_FOREIGN:
    case WREN_TYPE_UNKNOWN:
    default:
        return yyjson_mut_null(doc);
    }
}

static yyjson_mut_doc *SaveParseDocFromSlot(WrenVM *vm, int32 slot)
{
    yyjson_mut_doc *doc = yyjson_mut_doc_new(NULL);
    if (UNLIKELY(doc == NULL))
        return NULL;

    yyjson_mut_val *root = SaveParseValueFromSlot(vm, doc, slot);
    if (UNLIKELY(root == NULL))
    {
        yyjson_mut_doc_free(doc);
        return NULL;
    }

    yyjson_mut_doc_set_root(doc, root);
    return doc;
}

static void SavePushObjectToSlot(WrenVM *vm, yyjson_mut_val *obj, int32 base_slot)
{
    wrenEnsureSlots(vm, SAVE_MAP_REQ_SLOTS(base_slot));
    wrenSetSlotNewMap(vm, base_slot);

    const int32 key_slot = SAVE_MAP_KEY_SLOT(base_slot);
    const int32 val_slot = SAVE_MAP_VAL_SLOT(base_slot);

    yyjson_mut_obj_iter iter = yyjson_mut_obj_iter_with(obj);
    yyjson_mut_val *key = NULL;
    while ((key = yyjson_mut_obj_iter_next(&iter)))
    {
        yyjson_mut_val *val = yyjson_mut_obj_iter_get_val(key);
        const char *key_str = yyjson_mut_get_str(key);

        wrenSetSlotString(vm, key_slot, key_str ? key_str : "");
        SavePushValueToSlot(vm, val, val_slot);
        wrenSetMapValue(vm, base_slot, key_slot, val_slot);
    }
}

static void SavePushArrayToSlot(WrenVM *vm, yyjson_mut_val *arr, int32 base_slot)
{
    wrenEnsureSlots(vm, SAVE_LIST_REQ_SLOTS(base_slot));
    wrenSetSlotNewList(vm, base_slot);

    const int32 val_slot = SAVE_LIST_VAL_SLOT(base_slot);

    int32 index = 0;
    yyjson_mut_arr_iter iter = yyjson_mut_arr_iter_with(arr);
    yyjson_mut_val *item = NULL;
    while ((item = yyjson_mut_arr_iter_next(&iter)))
    {
        SavePushValueToSlot(vm, item, val_slot);
        wrenInsertInList(vm, base_slot, index, val_slot);
        index++;
    }
}

static void SavePushValueToSlot(WrenVM *vm, yyjson_mut_val *item, int32 slot)
{
    if (item == NULL)
    {
        wrenSetSlotNull(vm, slot);
        return;
    }

    switch (yyjson_mut_get_type(item))
    {
    case YYJSON_TYPE_NULL:
        wrenSetSlotNull(vm, slot);
        break;

    case YYJSON_TYPE_BOOL:
        wrenSetSlotBool(vm, slot, yyjson_mut_get_bool(item));
        break;

    case YYJSON_TYPE_NUM:
        wrenSetSlotDouble(vm, slot, yyjson_mut_get_num(item));
        break;

    case YYJSON_TYPE_STR: {
        const char *str = yyjson_mut_get_str(item);
        wrenSetSlotString(vm, slot, str ? str : "");
        break;
    }

    case YYJSON_TYPE_OBJ:
        SavePushObjectToSlot(vm, item, slot);
        break;

    case YYJSON_TYPE_ARR:
        SavePushArrayToSlot(vm, item, slot);
        break;

    default:
        wrenSetSlotNull(vm, slot);
        break;
    }
}

static void save_create(WrenVM *vm)
{
    const char *name = wrenGetSlotString(vm, 1);

    yyjson_mut_doc *doc = NULL;

    doc = SaveParseDocFromSlot(vm, 2);
    if (UNLIKELY(doc == NULL))
    {
        LOG_ERROR("Failed to parse wren object into savefile object");
        wrenSetSlotBool(vm, 0, false);
        return;
    }

    // SaveCreate takes ownership of doc even on failure
    wrenSetSlotBool(vm, 0, SaveCreate(name, doc));
}

static void save_open(WrenVM *vm)
{
    const char *name = wrenGetSlotString(vm, 1);
    uint32 min = (uint32)wrenGetSlotDouble(vm, 2);
    uint32 max = (uint32)wrenGetSlotDouble(vm, 3);

    wrenSetSlotBool(vm, 0, SaveOpen(name, min, max));
}

static void save_contains(WrenVM *vm)
{
    const char *name = wrenGetSlotString(vm, 1);
    wrenSetSlotBool(vm, 0, SaveGet(name) != NULL);
}

static void save_exists(WrenVM *vm)
{
    const char *name = wrenGetSlotString(vm, 1);
    wrenSetSlotBool(vm, 0, SaveExists(name));
}

static void save_get(WrenVM *vm)
{
    const char *name = wrenGetSlotString(vm, 1);
    SaveFile *save = SaveGet(name);

    if (UNLIKELY(save == NULL || save->doc == NULL))
    {
        LOG_ERROR("Failed to get save content from %s. Did you open it first?", name);
        wrenSetSlotNull(vm, 0);
        return;
    }

    yyjson_mut_val *root = yyjson_mut_doc_get_root(save->doc);
    SavePushValueToSlot(vm, root, 0);
}

static void save_set(WrenVM *vm)
{
    const char *name = wrenGetSlotString(vm, 1);
    SaveFile *save = SaveGet(name);

    if (UNLIKELY(save == NULL))
    {
        LOG_ERROR("Cannot update save %s because it is not open", name);
        wrenSetSlotBool(vm, 0, false);
        return;
    }

    yyjson_mut_doc *doc = SaveParseDocFromSlot(vm, 2);
    if (UNLIKELY(doc == NULL))
    {
        wrenSetSlotBool(vm, 0, false);
        return;
    }

    wrenSetSlotBool(vm, 0, SaveSetDoc(save, doc));
}

static void save_write(WrenVM *vm)
{
    const char *name = wrenGetSlotString(vm, 1);
    SaveFile *save = SaveGet(name);

    if (UNLIKELY(save == NULL))
    {
        LOG_ERROR("Cannot write save %s because it is not open", name);
        wrenSetSlotBool(vm, 0, false);
        return;
    }

    wrenSetSlotBool(vm, 0, SaveWrite(save));
}

static void save_close(WrenVM *vm)
{
    const char *name = wrenGetSlotString(vm, 1);
    wrenSetSlotBool(vm, 0, SaveClose(name));
}

static void save_delete(WrenVM *vm)
{
    const char *name = wrenGetSlotString(vm, 1);
    wrenSetSlotBool(vm, 0, SaveDelete(name));
}

void RegisterSaveModule(void)
{
    const char *module = "std/wren/data/save";
    const char *cls = "Save";
    const bool is_static = true;

    RegisterMethod(module, cls, is_static, "create(_,_)", save_create);
    RegisterMethod(module, cls, is_static, "open(_,_,_)", save_open);
    RegisterMethod(module, cls, is_static, "contains(_)", save_contains);
    RegisterMethod(module, cls, is_static, "exist(_)", save_exists);
    RegisterMethod(module, cls, is_static, "get(_)", save_get);
    RegisterMethod(module, cls, is_static, "set(_,_)", save_set);
    RegisterMethod(module, cls, is_static, "save(_)", save_write);
    RegisterMethod(module, cls, is_static, "close(_)", save_close);
    RegisterMethod(module, cls, is_static, "delete(_)", save_delete);
}

#else

void save_system_istn_supported_on_web(WrenVM *vm)

{
    LOG_WARNING("Save system isnt supported on the web");
}

void RegisterSaveModule(void)
{

    const char *module = "std/wren/data/save";
    const char *cls = "Save";
    const bool is_static = true;

    RegisterMethod(module, cls, is_static, "create(_,_)", save_system_istn_supported_on_web);
    RegisterMethod(module, cls, is_static, "open(_,_,_)", save_system_istn_supported_on_web);
    RegisterMethod(module, cls, is_static, "contains(_)", save_system_istn_supported_on_web);
    RegisterMethod(module, cls, is_static, "exist(_)", save_system_istn_supported_on_web);
    RegisterMethod(module, cls, is_static, "get(_)", save_system_istn_supported_on_web);
    RegisterMethod(module, cls, is_static, "set(_,_)", save_system_istn_supported_on_web);
    RegisterMethod(module, cls, is_static, "save(_)", save_system_istn_supported_on_web);
    RegisterMethod(module, cls, is_static, "close(_)", save_system_istn_supported_on_web);
    RegisterMethod(module, cls, is_static, "delete(_)", save_system_istn_supported_on_web);
}

#endif // GRNGAME_WASM