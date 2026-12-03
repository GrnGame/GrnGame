#pragma once
#include "grngame/math/types.h"
#include "grngame/utils/c_cpp.h"

typedef struct AppInfo AppInfo;

BEGIN_DECLARATIONS

AppInfo *GetJsonConfig();
AppInfo *GetJsonConfigFromMemory(const unsigned char *memory, uint32 size);

END_DECLARATIONS