#include <daScript/daScript.h>
#include "interpretor.h"
#include "grngame/assets/cooker_manager.h"
#include "grngame/bindings/dascript/api/callback.h"
#include "../../../core/app/app.h"
#include "grngame/platform/paths.h"
#include <cstdlib>

bool DaScriptRun(const char *filename)
{
    char *name = PathFromExecutableDirectory(filename);
    char *module = FileStem(filename);

    // create interpretor

    // register bindings

    // register main callback

    // run script from disk

free:
    free(name);
    free(module);

    return true;
}

bool DaScriptRunFromMemory(const char *filename)
{

    const CookerFile *file = CookerFileGet(filename);
    if (file == NULL)
    {
        LOG_ERROR("Failed to find %s in %s", filename, ASSETS_PAK);
        return false;
    }
    const char *name = file->name;
    uint32 size = file->size;
    char *module = FileStem(filename);

    // create intepretor

    // register bindings

    // register main callback

    // run script from memory

free:
    free(module);

    return true;
}

void DaScriptFree()
{
    // free the static callback
}

bool DaScriptReload(const char *filename)
{
    DaScriptFree();
    return DaScriptRun(filename);
}