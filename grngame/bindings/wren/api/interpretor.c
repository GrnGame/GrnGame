#include "grngame/bindings/wren/api/interpretor.h"

#include "source_loader.h"
#include "vm.h"
#include "grngame/data/file.h"
#include "grngame/dev/logging.h"
#include "grngame/platform/paths.h"
#include <stdlib.h>

static bool StartScript(const char *filename, WrenSource source)
{
    if (!WrenVmCreate(source))
        return false;

    char *module_name = FileStem(filename);
    bool ok = module_name && WrenInterpretScript(filename, source) && WrenVmLoadMainHandles(module_name);
    free(module_name);

    if (!ok)
    {
        LOG_ERROR("Failed to start Wren script '%s'", filename);
        WrenVmDestroy();
        return false;
    }

    return true;
}

bool WrenScriptRun(const char *filename)
{
    return StartScript(filename, WREN_SRC_DISK);
}

bool WrenScriptRunFromMemory(const char *filename)
{
    return StartScript(filename, WREN_SRC_EMBEDDED);
}

bool WrenScriptReload(const char *filename)
{
    WrenVmDestroy();
    if (!StartScript(filename, WREN_SRC_DISK))
    {
        LOG_INFO("Impossible to reload Wren script");
        return false;
    }
    LOG_INFO("Wren hot-reload completed successfully");
    return true;
}

void WrenScriptFree(void)
{
    WrenVmDestroy();
}