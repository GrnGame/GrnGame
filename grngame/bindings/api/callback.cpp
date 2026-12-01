#include "callback.h"
#include "grngame/bindings/dascript/api/callback.h"
#include "grngame/bindings/python/api/callback.h"
#include "grngame/bindings/wren/api/callback.h"
#include "../../core/app/app.h"

bool CallBack(CallbackArg *args, uint16 name)
{
    switch (g_app.info.scripting_langage)
    {
    case DAS_SCRIPT:
        return DaScriptCallBack(args, name);
    case PY_SCRIPT:
        return PyScriptCallBack(args, name);
    case WREN_SCRIPT:
        return WrenScriptCallBack(args, name);
    default:
        LOG_ERROR("Cannot execute callback in unknown scripting language");
        return false;
    }
}

bool CallOnStart(void)
{
    switch (g_app.info.scripting_langage)
    {
    case DAS_SCRIPT:
        return DaScriptCallOnStart();
    case PY_SCRIPT:
        return PyScriptCallOnStart();
    case WREN_SCRIPT:
        return WrenScriptCallOnStart();
    default:
        LOG_ERROR("Cannot call OnStart in unknown scripting language");
        return false;
    }
}

bool CallOnUpdate(float32 delta)
{
    switch (g_app.info.scripting_langage)
    {
    case DAS_SCRIPT:
        return DaScriptCallOnUpdate(delta);
    case PY_SCRIPT:
        return PyScriptCallOnUpdate(delta);
    case WREN_SCRIPT:
        return WrenScriptCallOnUpdate(delta);
    default:
        LOG_ERROR("Cannot call OnUpdate in unknown scripting language");
        return false;
    }
}

bool CallOnFixedUpdate(float32 delta)
{
    switch (g_app.info.scripting_langage)
    {
    case DAS_SCRIPT:
        return DaScriptCallOnFixedUpdate(delta);
    case PY_SCRIPT:
        return PyScriptCallOnFixedUpdate(delta);
    case WREN_SCRIPT:
        return WrenScriptCallOnFixedUpdate(delta);
    default:
        LOG_ERROR("Cannot call OnFixedUpdate in unknown scripting language");
        return false;
    }
}

bool CallOnRender(void)
{
    switch (g_app.info.scripting_langage)
    {
    case DAS_SCRIPT:
        return DaScriptCallOnRender();
    case PY_SCRIPT:
        return PyScriptCallOnRender();
    case WREN_SCRIPT:
        return WrenScriptCallOnRender();
    default:
        LOG_ERROR("Cannot call OnRender in unknown scripting language");
        return false;
    }
}

bool CallOnDestroy(void)
{
    switch (g_app.info.scripting_langage)
    {
    case DAS_SCRIPT:
        return DaScriptCallOnDestroy();
    case PY_SCRIPT:
        return PyScriptCallOnDestroy();
    case WREN_SCRIPT:
        return WrenScriptCallOnDestroy();
    default:
        LOG_ERROR("Cannot call OnDestroy in unknown scripting language");
        return false;
    }
}