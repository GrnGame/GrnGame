#pragma once

#include "grngame/math/types.h"

#include <stdbool.h>
#include <wren.h>
#include "grngame/utils/c_cpp.h"

#define WREN_CALL_HANDLE_COUNT 17 // call() .. call(_ x16)
#define WREN_MAX_ARITY (WREN_CALL_HANDLE_COUNT - 1)

typedef enum
{
    WREN_SRC_DISK,
    WREN_SRC_EMBEDDED
} WrenSource;

BEGIN_DECLARATIONS

bool WrenVmCreate(WrenSource source);
void WrenVmDestroy(void);
bool WrenVmLoadMainHandles(const char *main_module);

END_DECLARATIONS