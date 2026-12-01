#include "vm.h"
#include "grngame/assets/cooker_manager.h"
#include "../../../core/app/app.h"
#include "grngame/data/file.h"
#include "grngame/platform/paths.h"
#include <grngame/utils/string_compat.h>
#include <stdio.h>
#include <stdlib.h>

#define MODULE_NAME_MAX 256

// cooker file is not \0 finish
static char *NullTerminatedCopy(const void *data, uint32 size)
{
    char *buf = malloc((uint32)size + 1);
    if (!buf)
        return NULL;
    memcpy(buf, data, size);
    buf[size] = '\0';
    return buf;
}

static char *LoadScriptSource(const char *filename, WrenSource source)
{
    if (source == WREN_SRC_EMBEDDED)
    {
        const CookerFile *asset = CookerFileGet(filename);
        if (!asset)
        {
            LOG_ERROR("Failed to find script '%s' in cooker files", filename);
            return NULL;
        }
        return NullTerminatedCopy(asset->data, asset->size);
    }

    char *path = PathFromExecutableDirectory(filename);
    char *content = (char *)FileLoad(path, NULL);
    free(path);
    if (!content)
        LOG_ERROR("Failed to read script '%s'", filename);
    return content;
}

bool WrenInterpretScript(const char *filename, WrenSource source)
{
    char *module_name = FileStem(filename);
    char *code = LoadScriptSource(filename, source);

    if (!module_name || !code)
    {
        free(module_name);
        free(code);
        return false;
    }

    WrenInterpretResult result = wrenInterpret(g_app.wren_manager->vm, module_name, code);
    free(code);
    free(module_name);

    if (result != WREN_RESULT_SUCCESS)
    {
        LOG_ERROR("wrenInterpret failed for '%s'", filename);
        return false;
    }
    return true;
}

static void LoadModuleComplete(WrenVM *vm, const char *module, WrenLoadModuleResult result)
{
    (void)vm;
    (void)module;
    free((void *)result.source);
}

WrenLoadModuleResult LoadModuleFnFromMemory(WrenVM *vm, const char *name)
{
    (void)vm;
    WrenLoadModuleResult result = {0};
    result.onComplete = LoadModuleComplete;

    char filename[MODULE_NAME_MAX];
    snprintf(filename, sizeof(filename), "%s.wren", name);

    const CookerFile *asset = CookerFileGet(filename);
    if (asset)
        result.source = NullTerminatedCopy(asset->data, asset->size);
    else
        LOG_ERROR("Wren Import Error: Failed to find module '%s' in embedded files", name);

    return result;
}

WrenLoadModuleResult LoadModuleFn(WrenVM *vm, const char *name)
{
    (void)vm;
    WrenLoadModuleResult result = {0};
    result.onComplete = LoadModuleComplete;

    char filename[MODULE_NAME_MAX];
    snprintf(filename, sizeof(filename), "%s.wren", name);

    char *path = PathFromExecutableDirectory(filename);
    result.source = (char *)FileLoad(path, NULL);
    free(path);

    if (!result.source)
        LOG_ERROR("Wren Import Error: Failed to find module '%s'", filename);

    return result;
}