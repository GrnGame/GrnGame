#pragma once
#include "grngame/utils/c_cpp.h"
#include "grngame/math/types.h"
#include <stdbool.h>
#include "../../api/callback.h"

BEGIN_DECLARATIONS

bool WrenScriptCallBack(CallbackArg *args, uint16 name);
bool WrenScriptCallOnStart(void);
bool WrenScriptCallOnUpdate(float32 delta);
bool WrenScriptCallOnFixedUpdate(float32 delta);
bool WrenScriptCallOnRender(void);
bool WrenScriptCallOnDestroy(void);

END_DECLARATIONS