
#include "interpretor.h"
#include "vm.h"
#include "grngame/bindings/api/callback.h"
#include "../../../core/app/app.h"
#include "grngame/utils/array.h"
#include "grngame/utils/attributes.h"

bool WrenEventCallbackCall(uint16 name, CallbackArg *args)
{
    WrenManager *mgr = g_app.wren_manager;
    WrenVM *vm = mgr->vm;

    if (name >= ARRAY_LEN(mgr->registry.callbacks))
    {
        LOG_WARNING("Event Callback index %u doesn't exist, can't call the callback", (unsigned)name);
        return false;
    }

    WrenCallback *cb = &mgr->registry.callbacks[name];
    if (!cb->is_registered)
    {
        LOG_WARNING("Event Callback index %u is not registered, can't call the callback", (unsigned)name);
        return false;
    }

    // registered arity is the source of truth (the caller no longer passes arg_count)
    uint32 arg_count = (uint32)cb->arity;
    if (arg_count > WREN_MAX_ARITY || (arg_count > 0 && !args))
    {
        LOG_WARNING("Event Callback index %u: invalid arity %u", (unsigned)name, (unsigned)arg_count);
        return false;
    }

    wrenEnsureSlots(vm, (int)arg_count + 1);
    wrenSetSlotHandle(vm, 0, cb->handle);

    for (uint32 i = 0; i < arg_count; i++)
    {
        switch (args[i].type)
        {
        case CB_ARG_NUM:
            wrenSetSlotDouble(vm, (int)i + 1, args[i].as.num);
            break;
        case CB_ARG_BOOL:
            wrenSetSlotBool(vm, (int)i + 1, args[i].as.boolean);
            break;
        case CB_ARG_STRING:
            wrenSetSlotString(vm, (int)i + 1, args[i].as.string);
            break;
        default:
            LOG_WARNING("Event Callback index %u: unknown arg type at position %u", (unsigned)name, (unsigned)i);
            return false;
        }
    }

    if (wrenCall(vm, mgr->call[arg_count]) != WREN_RESULT_SUCCESS)
    {
        LOG_WARNING("Event Callback index %u: runtime error during call", (unsigned)name);
        return false;
    }
    return true;
}