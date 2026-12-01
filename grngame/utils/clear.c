#include "clear.h"
#include "../core/app/app.h"

void ClearAll()
{
    CLEAR(g_app.info.window_change, 0);
}