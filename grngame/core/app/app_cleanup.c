#include "app_cleanup.h"
#include "app.h"
#include "grngame/assets/asset_manager.h"
#include "grngame/audio/sound.h"
#include "grngame/core/thread.h"
#include "grngame/data/save.h"
#include "grngame/data/sqlite.h"
#include "grngame/dev/hotreload.h"
#include "grngame/dev/logging.h"
#include "grngame/dev/tracy.h"
#include "grngame/input/input_manager.h"
#include "grngame/renderer/palette.h"
#include "grngame/utils/attributes.h"
#include "../message.h"

#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <stdlib.h>

COLD void EnsureInitSucceeded(const InitResult res)
{
    if (UNLIKELY(res == INIT_SDL_FAILED))
    {
        MessageBox_("Failed to initialize SDL.");
        exit(1);
    }

    if (UNLIKELY(res == INIT_SOUND_FAILED))
    {
        MessageBox_("Failed to initialize SDL mixer");
        exit(1);
    }

    if (UNLIKELY(res == INIT_LOG_FAILED))
    {
        MessageBoxWindow("Failed to initialize the logging system.");
        exit(2);
    }

    if (UNLIKELY(res == INIT_CONFIG_FAILED))
    {
        MessageBoxWindow("Failed to load or parse the configuration file.");
        exit(3);
    }

    if (UNLIKELY(res == INIT_DATA_FAILED))
    {
        MessageBoxWindow("Failed to open data.");
        exit(4);
    }

    if (UNLIKELY(res == INIT_ASSETS_FAILED))
    {
        MessageBoxWindow("Failed to read assets.");
        exit(5);
    }

    if (UNLIKELY(res == INIT_DATA_CHECK_FAILED))
    {
        MessageBoxWindow("Failed to check data.");
        exit(6);
    }
}

static void DestroyWindow_(void)
{
    if (g_app.window)
    {
        SDL_DestroyWindow(g_app.window);
        g_app.window = NULL;
    }
}

static void DestroyRenderer(void)
{
    if (g_app.renderer.renderer)
    {
        SDL_DestroyRenderer(g_app.renderer.renderer);
        g_app.renderer.renderer = NULL;
    }
}

COLD void CleanupAppResources(void)
{
    ShutdownScripts();
    DestroyWindow_();
    DestroyRenderer();
    PaletteFreeStringVec(&g_app.info.palette);
    PaletteManagerDestroy(&g_app.palette_manager);
    InputManagerDestroy(&g_app.input_manager);
    AssetManagerDestroy(&g_app.asset_manager);
#ifndef GRNGAME_WASM
    SaveManagerDestroy(g_app.save_manager);
#endif
#ifdef GRNGAME_EMBED_ASSETS
    CookerFileManagerDestroy(&g_app.cooker_file_manager);
#endif
    SoundManagerDestroy(&g_app.sound_manager);
    ThreadManagerDestroy(&g_app.thread_manager);
    HotReloadDestroy();
    LogDestroy();
    g_app = (App){0};
}