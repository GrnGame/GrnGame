#pragma once

#include "init.h"
#include <stdbool.h>

BEGIN_DECLARATIONS

void InitializePalette(void);
bool InitializeAssets(void);
void InitializeScripts(void);
bool CheckUpdateGame(void);
const char *GetMainFile(void);
END_DECLARATIONS