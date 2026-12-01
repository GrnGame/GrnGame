#pragma once

#include "grngame/utils/attributes.h"
#include "../init/init.h"

BEGIN_DECLARATIONS

COLD void EnsureInitSucceeded(InitResult res);
COLD void CleanupAppResources(void);

END_DECLARATIONS