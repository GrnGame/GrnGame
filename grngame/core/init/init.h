#pragma once

#include <stdbool.h>
#include "grngame/utils/c_cpp.h"

BEGIN_DECLARATIONS

typedef enum
{
    INIT_OK = 0,
    INIT_LOG_FAILED,
    INIT_SDL_FAILED,
    INIT_CONFIG_FAILED,
    INIT_SOUND_FAILED,
    INIT_DATA_FAILED,
    INIT_ASSETS_FAILED,
    INIT_DATA_CHECK_FAILED
} InitResult;

InitResult InitAll(void);

END_DECLARATIONS