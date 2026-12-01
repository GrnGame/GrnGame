#pragma once

#include "grngame/math/types.h"

#include <stdbool.h>
#include <wren.h>
#include "grngame/utils/c_cpp.h"

BEGIN_DECLARATIONS

void ErrorFn(WrenVM *vm, WrenErrorType errorType, const char *module, int32 line, const char *msg);
void WriteFn(WrenVM *vm, const char *text);

void WrenSetWriteFn(WrenWriteFn writeFn);
void WrenSetErrorFn(WrenErrorFn errorFn);
void WrenSetBindMethodFn(WrenBindForeignMethodFn bindMethodFn);
void WrenSetBindClassFn(WrenBindForeignClassFn bindClassFn);
void WrenSetLoadModuleFn(WrenLoadModuleFn loadModuleFn);

END_DECLARATIONS
