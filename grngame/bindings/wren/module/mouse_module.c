#include "grngame/input/mouse.h"
#include "grngame/utils/attributes.h"
#include "wren.h"
#include "grngame/bindings/wren/api/register.h"
#include <stdbool.h>
#include "vec2_module.h"

static void mouse_left_pressed(WrenVM *vm)
{
    wrenSetSlotBool(vm, 0, MouseLeftPressed());
}

static void mouse_left_just_pressed(WrenVM *vm)
{
    wrenSetSlotBool(vm, 0, MouseLeftJustPressed());
}

static void mouse_left_just_released(WrenVM *vm)
{
    wrenSetSlotBool(vm, 0, MouseLeftJustReleased());
}

static void mouse_right_pressed(WrenVM *vm)
{
    wrenSetSlotBool(vm, 0, MouseRightPressed());
}

static void mouse_right_just_pressed(WrenVM *vm)
{
    wrenSetSlotBool(vm, 0, MouseRightJustPressed());
}

static void mouse_right_just_released(WrenVM *vm)
{
    wrenSetSlotBool(vm, 0, MouseRightJustReleased());
}

static void get_mouse_position(WrenVM *vm)
{
    SetSlotVec2(vm, GetMousePosition());
}

static void get_mouse_scroll(WrenVM *vm)
{
    SetSlotVec2(vm, GetMouseScroll());
}

static void move_mouse(WrenVM *vm)
{
    MoveMouse(*wrenGetSlotVec2(vm, 1));
}

static void show_cursor(WrenVM *vm)
{
    wrenSetSlotBool(vm, 0, MouseShowCursor());
}

static void hide_cursor(WrenVM *vm)
{
    wrenSetSlotBool(vm, 0, MouseHideCursor());
}

void RegisterMouseModule()
{
    const char *module = "std/wren/input/mouse/mouse";
    const char *cls = "Mouse";
    bool is_static = true;

    RegisterMethod(module, cls, is_static, "left_pressed()", mouse_left_pressed);
    RegisterMethod(module, cls, is_static, "left_just_pressed()", mouse_left_just_pressed);
    RegisterMethod(module, cls, is_static, "left_just_released()", mouse_left_just_released);
    RegisterMethod(module, cls, is_static, "right_pressed()", mouse_right_pressed);
    RegisterMethod(module, cls, is_static, "right_just_pressed()", mouse_right_just_pressed);
    RegisterMethod(module, cls, is_static, "right_just_released()", mouse_right_just_released);
    RegisterMethod(module, cls, is_static, "mouse_position", get_mouse_position);
    RegisterMethod(module, cls, is_static, "scroll()", get_mouse_scroll);
    RegisterMethod(module, cls, is_static, "move_mouse(_)", move_mouse);
    RegisterMethod(module, cls, is_static, "show_cursor()", show_cursor);
    RegisterMethod(module, cls, is_static, "hide_cursor()", hide_cursor);
}