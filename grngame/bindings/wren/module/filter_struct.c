#include "grngame/audio/filter.h"
#include "grngame/audio/sound.h"
#include "grngame/audio/sound_info.h"
#include "grngame/dev/logging.h"
#include "grngame/utils/attributes.h"
#include "grngame/utils/clear.h"
#include "wren.h"
#include "grngame/bindings/wren/api/register.h"

#include <grngame/utils/string_compat.h>
#include <math.h>
#include <stdbool.h>

FilterDef *wrenGetSlotFilter(WrenVM *vm, int32 slot)
{
    return (FilterDef *)wrenGetSlotForeign(vm, slot);
}

void SetSlotFilter(WrenVM *vm, FilterDef value)
{
    wrenEnsureSlots(vm, 2);
    wrenGetVariable(vm, "std/wren/audio", "Filter", 1);
    FilterDef *out = (FilterDef *)wrenSetSlotNewForeign(vm, 0, 1, sizeof(FilterDef));
    *out = value;
}



static void filter_allocate(WrenVM *vm)
{
    FilterDef *f = (FilterDef *)wrenSetSlotNewForeign(vm, 0, 0, sizeof(FilterDef));
    int32 count = wrenGetSlotCount(vm);
    if (count == 2)
    {
        f->bassboost.boost = (float32)wrenGetSlotDouble(vm, 1);
        f->type = FILTER_BASSBOOST;
    }
    else if (count == 4)
    {
        f->type = FILTER_ECHO;
        f->echo.delay = (float32)wrenGetSlotDouble(vm, 1);
        f->echo.decay = (float32)wrenGetSlotDouble(vm, 2);
        f->echo.wet = (float32)wrenGetSlotDouble(vm, 3);
    }
    else
    {
        f->bassboost.boost = 0.0f;
        f->type = FILTER_BASSBOOST;

    }

}

static void Filter_GetType(WrenVM *vm)
{
    FilterDef *f = wrenGetSlotFilter(vm, 0);
    wrenSetSlotDouble(vm, 0, (double)f->type);
}

static void Filter_GetBoost(WrenVM *vm)
{
    FilterDef *f = wrenGetSlotFilter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)f->bassboost.boost);
}

static void Filter_SetBoost(WrenVM *vm)
{
    FilterDef *f = wrenGetSlotFilter(vm, 0);
    f->bassboost.boost = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)f->bassboost.boost);
}

static void Filter_GetDelay(WrenVM *vm)
{
    FilterDef *f = wrenGetSlotFilter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)f->echo.delay);
}

static void Filter_SetDelay(WrenVM *vm)
{
    FilterDef *f = wrenGetSlotFilter(vm, 0);
    f->echo.delay = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)f->echo.delay);
}

static void Filter_GetDecay(WrenVM *vm)
{
    FilterDef *f = wrenGetSlotFilter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)f->echo.decay);
}

static void Filter_SetDecay(WrenVM *vm)
{
    FilterDef *f = wrenGetSlotFilter(vm, 0);
    f->echo.decay = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)f->echo.decay);
}

static void Filter_GetWet(WrenVM *vm)
{
    FilterDef *f = wrenGetSlotFilter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)f->echo.wet);
}

static void Filter_SetWet(WrenVM *vm)
{
    FilterDef *f = wrenGetSlotFilter(vm, 0);
    f->echo.wet = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)f->echo.wet);
}

void RegisterSoundModule()
{
    const char *filter_mod = "std/wren/audio/filter";
    const char *filter_cls = "Filter";
    RegisterClass_(filter_mod, filter_cls, filter_allocate, NULL);

    RegisterMethod(filter_mod, filter_cls, false, "type", Filter_GetType);

    RegisterMethod(filter_mod, filter_cls, false, "boost", Filter_GetBoost);
    RegisterMethod(filter_mod, filter_cls, false, "boost=(_)", Filter_SetBoost);

    RegisterMethod(filter_mod, filter_cls, false, "delay", Filter_GetDelay);
    RegisterMethod(filter_mod, filter_cls, false, "delay=(_)", Filter_SetDelay);

    RegisterMethod(filter_mod, filter_cls, false, "decay", Filter_GetDecay);
    RegisterMethod(filter_mod, filter_cls, false, "decay=(_)", Filter_SetDecay);

    RegisterMethod(filter_mod, filter_cls, false, "wet", Filter_GetWet);
    RegisterMethod(filter_mod, filter_cls, false, "wet=(_)", Filter_SetWet);

}