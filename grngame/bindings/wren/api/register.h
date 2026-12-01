#pragma once

#include "grngame/math/types.h"

#include <stdbool.h>
#include <wren.h>
#include "grngame/utils/c_cpp.h"

BEGIN_DECLARATIONS
void RegisterMethod(const char *module, const char *className, bool isStatic, const char *signature,
                    WrenForeignMethodFn fn);

void RegisterClass_(const char *module, const char *className, WrenForeignMethodFn allocateFn,
                    WrenFinalizerFn finalizeFn);

WrenForeignMethodFn BindMethodFn(WrenVM *vm, const char *module, const char *className, bool isStatic,
                                 const char *signature);
WrenForeignClassMethods BindClassFn(WrenVM *vm, const char *module, const char *className);

void InitBindingSystem();
void ShutdownBindingSystem(void);
END_DECLARATIONS
