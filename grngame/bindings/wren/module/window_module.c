#include "grngame/bindings/wren/api/register.h"
#include "grngame/bindings/wren/module/vec2_module.h"
#include "grngame/core/window.h"
#include "wren.h"

// ---- setters ----

static void window_set_size(WrenVM *vm)
{
    WindowInfoSetSize(*wrenGetSlotVec2(vm, 1));
}

static void window_set_position(WrenVM *vm)
{
    WindowInfoSetPosition(*wrenGetSlotVec2(vm, 1));
}

static void window_set_universe_size(WrenVM *vm)
{
    WindowInfoSetUniverseSize(*wrenGetSlotVec2(vm, 1));
}

static void window_set_fullscreen(WrenVM *vm)
{
    WindowInfoSetFullscreen(wrenGetSlotBool(vm, 1));
}

static void window_set_maximised(WrenVM *vm)
{
    WindowInfoSetMaximised(wrenGetSlotBool(vm, 1));
}

static void window_set_resizable(WrenVM *vm)
{
    WindowInfoSetResizable(wrenGetSlotBool(vm, 1));
}

static void window_set_bordered(WrenVM *vm)
{
    WindowInfoSetBordered(wrenGetSlotBool(vm, 1));
}

static void window_set_force_universe_scale(WrenVM *vm)
{
    WindowInfoSetForceUniverseScale(wrenGetSlotBool(vm, 1));
}

static void window_set_name(WrenVM *vm)
{
    WindowInfoSetName(wrenGetSlotString(vm, 1));
}

static void window_set_version(WrenVM *vm)
{
    WindowInfoSetVersion(wrenGetSlotString(vm, 1));
}

// ---- update ----

static void window_apply_config(WrenVM *vm)
{
    (void)vm;
    WindowApplyConfig();
}

// ---- getters ----

static void window_get_scale(WrenVM *vm)
{
    wrenSetSlotDouble(vm, 0, (float64)WindowGetScale());
}

static void window_get_size(WrenVM *vm)
{
    SetSlotVec2(vm, WindowGetSize());
}

static void window_get_position(WrenVM *vm)
{
    SetSlotVec2(vm, WindowGetPosition());
}

static void window_get_universe_size(WrenVM *vm)
{
    SetSlotVec2(vm, WindowGetUniverseSize());
}

static void window_get_offset(WrenVM *vm)
{
    SetSlotVec2(vm, WindowGetOffset());
}

static void window_get_change(WrenVM *vm)
{
    wrenSetSlotBool(vm, 0, WindowGetChange());
}

void RegisterWindowModule(void)
{
    const char *module = "std/wren/core/window";
    const char *cls = "Window";
    bool is_static = true;

    // setters
    RegisterMethod(module, cls, is_static, "size=(_)", window_set_size);
    RegisterMethod(module, cls, is_static, "position=(_)", window_set_position);
    RegisterMethod(module, cls, is_static, "universe_size=(_)", window_set_universe_size);
    RegisterMethod(module, cls, is_static, "fullscreen=(_)", window_set_fullscreen);
    RegisterMethod(module, cls, is_static, "maximised=(_)", window_set_maximised);
    RegisterMethod(module, cls, is_static, "resizable=(_)", window_set_resizable);
    RegisterMethod(module, cls, is_static, "bordered=(_)", window_set_bordered);
    RegisterMethod(module, cls, is_static, "force_universe_scale=(_)", window_set_force_universe_scale);
    RegisterMethod(module, cls, is_static, "name=(_)", window_set_name);
    RegisterMethod(module, cls, is_static, "version=(_)", window_set_version);

    // update
    RegisterMethod(module, cls, is_static, "apply_config()", window_apply_config);

    // getters
    RegisterMethod(module, cls, is_static, "scale", window_get_scale);
    RegisterMethod(module, cls, is_static, "size", window_get_size);
    RegisterMethod(module, cls, is_static, "position", window_get_position);
    RegisterMethod(module, cls, is_static, "universe_size", window_get_universe_size);
    RegisterMethod(module, cls, is_static, "offset", window_get_offset);
    RegisterMethod(module, cls, is_static, "change", window_get_change);
}