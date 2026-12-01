#pragma once

#include "grngame/bindings/api/callback.h"
#include "grngame/math/types.h"

#include <stdbool.h>
#include <wren.h>
#include "grngame/utils/c_cpp.h"

BEGIN_DECLARATIONS

bool WrenEventCallbackCall(uint16 name, CallbackArg *args);

END_DECLARATIONS
