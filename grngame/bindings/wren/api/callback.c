#include "grngame/bindings/wren/api/callback.h"
#include "../../../core/app/app.h"
#include "grngame/dev/logging.h"
#include <wren.h>
#include "event_callback.h"

static bool CheckWrenCallResult(WrenInterpretResult result, const char *method_name)
{
    if (result != WREN_RESULT_SUCCESS)
        LOG_ERROR("Error in %s", method_name);
    return result == WREN_RESULT_SUCCESS;
}

static bool CallMainNoArgHandle(WrenHandle *handle, const char *method_name)
{
    WrenVM *vm = g_app.wren_manager->vm;
    if (!g_app.wren_manager->main_class || !handle)
        return false;

    wrenEnsureSlots(vm, 1);
    wrenSetSlotHandle(vm, 0, g_app.wren_manager->main_class);
    return CheckWrenCallResult(wrenCall(vm, handle), method_name);
}

static bool CallMainDeltaHandle(WrenHandle *handle, float32 delta, const char *method_name)
{
    WrenVM *vm = g_app.wren_manager->vm;
    if (!g_app.wren_manager->main_class || !handle)
        return false;

    wrenEnsureSlots(vm, 2);
    wrenSetSlotHandle(vm, 0, g_app.wren_manager->main_class);
    wrenSetSlotDouble(vm, 1, (float64)delta);
    return CheckWrenCallResult(wrenCall(vm, handle), method_name);
}

bool WrenScriptCallOnStart(void)
{
    return CallMainNoArgHandle(g_app.wren_manager->on_start, "on_start");
}

bool WrenScriptCallOnUpdate(float32 delta)
{
    return CallMainDeltaHandle(g_app.wren_manager->on_update, delta, "on_update");
}

bool WrenScriptCallOnFixedUpdate(float32 delta)
{
    return CallMainDeltaHandle(g_app.wren_manager->on_fixed_update, delta, "on_fixed_update");
}

bool WrenScriptCallOnRender(void)
{
    return CallMainNoArgHandle(g_app.wren_manager->on_render, "on_render");
}

bool WrenScriptCallOnDestroy(void)
{
    return CallMainNoArgHandle(g_app.wren_manager->on_destroy, "on_destroy");
}

bool WrenScriptCallBack(CallbackArg *args, uint16 name)
{
    return WrenEventCallbackCall(name, args);
}