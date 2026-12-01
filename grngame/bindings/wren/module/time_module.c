
#include "grngame/utils/time.h"
#include "wren.h"
#include "grngame/bindings/wren/api/register.h"

static void time_now_w(WrenVM *vm)
{
    wrenSetSlotDouble(vm, 0, TimeNow());
}

void RegisterTimeModule()
{
    RegisterMethod("std/wren/core/time", "Time", true, "now()", time_now_w);
}