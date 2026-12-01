#include "app.h"
#include "app_cleanup.h"
#include "app_loop.h"
#include "grngame/bindings/api/callback.h"
#include "grngame/bindings/api/interpretor.h"
#include "grngame/core/window.h"
#include "grngame/data/save.h"
#include "grngame/dev/logging.h"
#include "grngame/platform/check_type.h"
#include "grngame/utils/attributes.h"
#include "grngame/utils/random.h"
#include "../init/init.h"
#include "../init/init_config.h"

App g_app;

COLD void ShutdownScripts(void)
{
    CallOnDestroy();
#ifndef GRNGAME_WASM
    SaveCloseAll();
#endif
    ScriptFree();
}

void EngineStart(void)
{
    SetSeed();
    CheckAllTypes();
    const InitResult res = InitAll();
    EnsureInitSucceeded(res);
    CallOnStart();
    MainLoop();
}

void EngineSetStop(void)
{
    g_app.request_stop = true;
}

void ReloadConfig(void)
{
    InitAppConfig();
    LogDestroy();
    LogInit(LOG_TO_CONSOLE);
    WindowApplyConfig();
    LOG_INFO("Successfully reloaded config");
}