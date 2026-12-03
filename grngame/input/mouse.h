#pragma once
#include "../math/types.h"
#include "cglm/types-struct.h"
#include "grngame/utils/c_cpp.h"
#include <stdbool.h>

BEGIN_DECLARATIONS

typedef struct
{
    vec2s pos;
    bool left_pressed;
    bool left_just_pressed;
    bool right_pressed;
    bool right_just_pressed;
    bool left_just_released;
    bool right_just_released;
    vec2s scroll;
} Mouse;

// intern
vec2s GetMouseState();

bool MouseLeftPressed();
bool MouseLeftJustPressed();
bool MouseLeftJustReleased();

bool MouseRightPressed();
bool MouseRightJustPressed();
bool MouseRightJustReleased();

vec2s GetMousePosition();
vec2s GetMouseScroll();
void MoveMouse(vec2s pos);
bool MouseShowCursor();
bool MouseHideCursor();

END_DECLARATIONS