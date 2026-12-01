#include "grngame/assets/cooker_manager.h"
#include "grngame/data/file.h"
#include "grngame/dev/logging.h"
#include "grngame/platform/paths.h"
#include "grngame/utils/attributes.h"
#include "grngame/utils/string_compat.h"
#include "khash.h"
#include <stdio.h>
#include <stdlib.h>
#include <wren.h>

#define KEY_SIZE (512)
#define MODULE_SIZE_MAX_NAME (256)

KHASH_MAP_INIT_STR(wren_method_map, WrenForeignMethodFn)
KHASH_MAP_INIT_STR(wren_class_map, WrenForeignClassMethods)

static khash_t(wren_method_map) *g_methods = NULL;
static khash_t(wren_class_map) *g_classes = NULL;

static void MakeMethodKey(char *buffer, uint32 max, const char *module, const char *className, bool isStatic,
                          const char *signature)
{
    snprintf(buffer, max, "%s:%s:%s:%s", module, className, isStatic ? "s" : "i", signature);
}

static void MakeClassKey(char *buffer, uint32 max, const char *module, const char *className)
{
    snprintf(buffer, max, "%s:%s", module, className);
}

void InitBindingSystem()
{
    if (!g_methods)
        g_methods = kh_init(wren_method_map);
    if (!g_classes)
        g_classes = kh_init(wren_class_map);
}

void ShutdownBindingSystem(void)
{
    if (g_methods)
    {
        for (khint_t k = kh_begin(g_methods); k != kh_end(g_methods); ++k)
            if (kh_exist(g_methods, k))
                free((char *)kh_key(g_methods, k)); // keys come from strdup
        kh_destroy(wren_method_map, g_methods);
        g_methods = NULL;
    }
    if (g_classes)
    {
        for (khint_t k = kh_begin(g_classes); k != kh_end(g_classes); ++k)
            if (kh_exist(g_classes, k))
                free((char *)kh_key(g_classes, k));
        kh_destroy(wren_class_map, g_classes);
        g_classes = NULL;
    }
}

void RegisterMethod(const char *module, const char *className, bool isStatic, const char *signature,
                    WrenForeignMethodFn fn)
{
    char key[KEY_SIZE];
    MakeMethodKey(key, sizeof(key), module, className, isStatic, signature);

    int32 ret;
    char *dup_key = strdup(key);

    khint_t k = kh_put(wren_method_map, g_methods, dup_key, &ret);

    if (ret == 0)
    {
        free(dup_key);
    }

    kh_value(g_methods, k) = fn;
}

void RegisterClass_(const char *module, const char *className, WrenForeignMethodFn allocateFn,
                    WrenFinalizerFn finalizeFn)
{
    char key[KEY_SIZE];
    MakeClassKey(key, sizeof(key), module, className);

    int32 ret;
    char *dup_key = strdup(key);

    khint_t k = kh_put(wren_class_map, g_classes, dup_key, &ret);

    if (ret == 0)
    {
        free(dup_key);
    }

    WrenForeignClassMethods methods;
    methods.allocate = allocateFn;
    methods.finalize = finalizeFn;

    kh_value(g_classes, k) = methods;
}

WrenForeignMethodFn BindMethodFn(WrenVM *vm, const char *module, const char *className, bool isStatic,
                                 const char *signature)
{
    (void)vm;
    if (!g_methods)
        return NULL;

    char key[KEY_SIZE];
    MakeMethodKey(key, sizeof(key), module, className, isStatic, signature);

    khint_t k = kh_get(wren_method_map, g_methods, key);
    return k != kh_end(g_methods) ? kh_value(g_methods, k) : NULL;
}

WrenForeignClassMethods BindClassFn(WrenVM *vm, const char *module, const char *className)
{
    (void)vm;
    WrenForeignClassMethods fallback = {NULL, NULL};
    if (!g_classes)
        return fallback;

    char key[KEY_SIZE];
    MakeClassKey(key, sizeof(key), module, className);

    khint_t k = kh_get(wren_class_map, g_classes, key);
    return k != kh_end(g_classes) ? kh_value(g_classes, k) : fallback;
}