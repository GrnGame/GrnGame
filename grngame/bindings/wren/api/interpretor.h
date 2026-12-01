#pragma once
#include "grngame/utils/c_cpp.h"
#include "grngame/math/types.h"
#include <stdbool.h>
#include <wren.h>

typedef struct
{
    bool is_registered;
    WrenHandle *handle;
    uint8 arity;
} WrenCallback;

typedef struct
{
    WrenCallback callbacks[4];
} WrenCallbackRegistry;

typedef struct
{
    WrenConfiguration config;
    WrenVM *vm;
    WrenHandle *main_class;

    WrenHandle *on_start;
    WrenHandle *on_update;
    WrenHandle *on_fixed_update;
    WrenHandle *on_render;
    WrenHandle *on_destroy;

    WrenHandle *call[17];

    WrenCallbackRegistry registry;

} WrenManager;

BEGIN_DECLARATIONS

bool WrenScriptRun(const char *filename);
bool WrenScriptRunFromMemory(const char *filename);
bool WrenScriptReload(const char *filename);
void WrenScriptFree(void);

END_DECLARATIONS