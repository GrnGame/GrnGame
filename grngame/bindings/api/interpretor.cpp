#include "interpretor.h"
#include "grngame/bindings/dascript/api/interpretor.h"
#include "grngame/bindings/python/api/interpretor.h"
#include "grngame/bindings/wren/api/interpretor.h"
#include "../../core/app/app.h"

bool ScriptRun(const char *filename)
{
    switch (g_app.info.scripting_langage)
    {
    case DAS_SCRIPT:
        return DaScriptRun(filename);
    case PY_SCRIPT:
        return PyScriptRun(filename);
    case WREN_SCRIPT:
        return WrenScriptRun(filename);
    default:
        LOG_ERROR("Cannot run script in unknown scripting language");
        return false;
    }
}

bool ScriptRunFromMemory(const char *source)
{
    switch (g_app.info.scripting_langage)
    {
    case DAS_SCRIPT:
        return DaScriptRunFromMemory(source);
    case PY_SCRIPT:
        return PyScriptRunFromMemory(source);
    case WREN_SCRIPT:
        return WrenScriptRunFromMemory(source);
    default:
        LOG_ERROR("Cannot run script from memory in unknown scripting language");
        return false;
    }
}

bool ScriptReload(const char *filename)
{
    switch (g_app.info.scripting_langage)
    {
    case DAS_SCRIPT:
        return DaScriptReload(filename);
    case PY_SCRIPT:
        return PyScriptReload(filename);
    case WREN_SCRIPT:
        return WrenScriptReload(filename);
    default:
        LOG_ERROR("Cannot reload script in unknown scripting language");
        return false;
    }
}

void ScriptFree(void)
{
    switch (g_app.info.scripting_langage)
    {
    case DAS_SCRIPT:
        DaScriptFree();
        break;
    case PY_SCRIPT:
        PyScriptFree();
        break;
    case WREN_SCRIPT:
        WrenScriptFree();
        break;
    default:
        LOG_ERROR("Cannot free script in unknown scripting language");
        break;
    }
}