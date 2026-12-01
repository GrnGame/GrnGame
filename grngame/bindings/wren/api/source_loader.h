#pragma once

#include "grngame/math/types.h"
#include "vm.h"
#include <stdbool.h>
#include <wren.h>
#include "grngame/utils/c_cpp.h"

BEGIN_DECLARATIONS
WrenLoadModuleResult LoadModuleFn(WrenVM *vm, const char *name);
WrenLoadModuleResult LoadModuleFnFromMemory(WrenVM *vm, const char *name);
bool WrenInterpretScript(const char *filename, WrenSource source);
END_DECLARATIONS
