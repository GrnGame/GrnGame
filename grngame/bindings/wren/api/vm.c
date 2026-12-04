#include "vm.h"
#include "grngame/utils/clear.h"
#include <wren.h>
#include <stdio.h>
#include "fn.h"
#include "register.h"
#include "source_loader.h"
#include "../../../core/app/app.h"
#include "grngame/dev/logging.h"
#include "grngame/utils/array.h"

void RegisterVec2Module(void);
void RegisterWindowModule(void);
void RegisterEventModule(void);
void RegisterLogModule(void);
void RegisterExitModule(void);
void RegisterKeyboardModule(void);
void RegisterControllerModule(void);
void RegisterTimeModule(void);

void RegisterSaveModule(void);
void RegisterMouseModule(void);
void RegisterEmitterModule(void);
void RegisterSoundModule(void);
static void RegisterWrenModules(void)
{
    RegisterWindowModule();
    RegisterVec2Module();
    RegisterEventModule();
    RegisterLogModule();
    RegisterExitModule();
    RegisterKeyboardModule();
    RegisterControllerModule();
    RegisterTimeModule();
    RegisterSaveModule();
    RegisterMouseModule();
    RegisterEmitterModule();
    RegisterSoundModule();
}

// "call()", "call(_)", "call(_,_)" ...
static void MakeCallSignature(char *buf, uint32 size, int arity)
{
    uint32 n = (uint32)snprintf(buf, size, "call(");
    for (int i = 0; i < arity; i++)
        n += (uint32)snprintf(buf + n, size - n, i ? ",_" : "_");
    snprintf(buf + n, size - n, ")");
}

static void SafeReleaseHandle(WrenVM *vm, WrenHandle **handle)
{
    if (vm && handle && *handle)
    {
        wrenReleaseHandle(vm, *handle);
        *handle = NULL;
    }
}

bool WrenVmCreate(WrenSource source)
{
    if (g_app.wren_manager)
        WrenVmDestroy();

    g_app.wren_manager = malloc(sizeof(WrenManager));
    CLEAR_PTR(g_app.wren_manager, 0);
    InitBindingSystem();
    RegisterWrenModules();

    wrenInitConfiguration(&g_app.wren_manager->config);
    WrenSetWriteFn(WriteFn);
    WrenSetErrorFn(ErrorFn);
    WrenSetBindMethodFn(BindMethodFn);
    WrenSetBindClassFn(BindClassFn);
    if (source == WREN_SRC_EMBEDDED)
        WrenSetLoadModuleFn(LoadModuleFnFromMemory);
    else
        WrenSetLoadModuleFn(LoadModuleFn);

    g_app.wren_manager->vm = wrenNewVM(&g_app.wren_manager->config);
    if (!g_app.wren_manager->vm)
    {
        LOG_ERROR("wrenNewVM failed");
        return false;
    }

    for (int i = 0; i < WREN_CALL_HANDLE_COUNT; i++)
    {
        char signature[64];
        MakeCallSignature(signature, sizeof(signature), i);
        g_app.wren_manager->call[i] = wrenMakeCallHandle(g_app.wren_manager->vm, signature);
    }
    return true;
}

bool WrenVmLoadMainHandles(const char *main_module)
{
    WrenVM *vm = g_app.wren_manager->vm;

    if (!wrenHasVariable(vm, main_module, "Main"))
    {
        LOG_ERROR("Class 'Main' not found in script module '%s'", main_module);
        return false;
    }

    wrenEnsureSlots(vm, 1);
    wrenGetVariable(vm, main_module, "Main", 0);

    g_app.wren_manager->main_class = wrenGetSlotHandle(vm, 0);
    g_app.wren_manager->on_start = wrenMakeCallHandle(vm, "on_start()");
    g_app.wren_manager->on_update = wrenMakeCallHandle(vm, "on_update(_)");
    g_app.wren_manager->on_fixed_update = wrenMakeCallHandle(vm, "on_fixed_update(_)");
    g_app.wren_manager->on_render = wrenMakeCallHandle(vm, "on_render()");
    g_app.wren_manager->on_destroy = wrenMakeCallHandle(vm, "on_destroy()");
    return true;
}

void WrenVmDestroy(void)
{
    WrenVM *vm = g_app.wren_manager->vm;
    if (!vm)
        return;

    SafeReleaseHandle(vm, &g_app.wren_manager->main_class);
    SafeReleaseHandle(vm, &g_app.wren_manager->on_start);
    SafeReleaseHandle(vm, &g_app.wren_manager->on_update);
    SafeReleaseHandle(vm, &g_app.wren_manager->on_fixed_update);
    SafeReleaseHandle(vm, &g_app.wren_manager->on_render);
    SafeReleaseHandle(vm, &g_app.wren_manager->on_destroy);

    for (int i = 0; i < ARRAY_LEN(g_app.wren_manager->registry.callbacks); i++)
    {
        if (g_app.wren_manager->registry.callbacks[i].is_registered)
        {
            SafeReleaseHandle(vm, &g_app.wren_manager->registry.callbacks[i].handle);
            g_app.wren_manager->registry.callbacks[i].is_registered = false;
        }
    }

    for (int i = 0; i < WREN_CALL_HANDLE_COUNT; i++)
        SafeReleaseHandle(vm, &g_app.wren_manager->call[i]);

    wrenFreeVM(vm);
    ShutdownBindingSystem();
    g_app.wren_manager->vm = NULL;
}