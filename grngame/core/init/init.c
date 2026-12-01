#include "init.h"
#include "init_config.h"
#include "init_platform.h"
#include "init_runtime.h"
#include "grngame/assets/asset_manager.h"
#include "../app/app.h"
#include "grngame/core/window.h"
#include "grngame/data/save.h"
#include "grngame/data/sqlite.h"
#include "grngame/dev/hotreload.h"
#include "grngame/dev/logging.h"
#include "grngame/math/types.h"
#include "grngame/platform/paths.h"
#include "grngame/utils/time.h"

static InitResult InitializeLogging(void)
{
    if (!LogInit(LOG_TO_CONSOLE))
    {
        LOG_ERROR("Failed to initialize logging");
        return INIT_LOG_FAILED;
    }

    return INIT_OK;
}

static InitResult InitializeManagers(void)
{
    g_app.asset_manager = AssetManagerCreate();
    g_app.input_manager = InputManagerCreate();

    if (UNLIKELY(!SoundManagerTryCreate(&g_app.sound_manager)))
        return INIT_SOUND_FAILED;

    return INIT_OK;
}

InitResult InitAll(void)
{
    float64 start = TimeNow();

    g_app = (App){0};

    InitResult result = InitializeLogging();
    if (result != INIT_OK)
        return result;

#ifndef GRNGAME_WASM
    g_app.save_manager = SaveManagerCreate();
#endif

#ifdef GRNGAME_EMBED_ASSETS
    g_app.cooker_file_manager = CookerFileManagerCreate();
    if (!CookerFileManagerLoadAssetsPak())
    {
        return INIT_DATA_FAILED;
    }
#endif

    result = InitAppConfig();
    if (result != INIT_OK)
        return result;

#ifndef GRNGAME_EMBED_ASSETS
    InitializePalette();
#endif

    result = InitializeSDL();
    if (result != INIT_OK)
        return result;

    ThreadManagerCreate();
    ConfigureSDLHints();

    result = SetSDLMetadata();
    if (result != INIT_OK)
        return result;

    result = InitializeWindow();
    if (result != INIT_OK)
        return result;

    result = InitializeManagers();
    if (result != INIT_OK)
        return result;

    LoadControllerMappings();

    if (!InitializeAssets())
    {
        return INIT_ASSETS_FAILED;
    }

    InitializeScripts();

    if (!CheckUpdateGame())
    {
        return INIT_DATA_CHECK_FAILED;
    }

    HotReloadInit(PathFromExecutableDirectory("."));

    LOG_INFO("All engine subsystems initialized");

    float64 end = TimeNow();
    LOG_DEBUG("Init in :%f", end - start);

    return INIT_OK;
}