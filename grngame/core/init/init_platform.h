#pragma once

#include "init.h"

BEGIN_DECLARATIONS

void ConfigureSDLHints(void);
InitResult InitializeSDL(void);
InitResult SetSDLMetadata(void);
InitResult InitializeWindow(void);
void LoadControllerMappings(void);

END_DECLARATIONS