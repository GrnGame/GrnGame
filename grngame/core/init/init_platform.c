#include "init_platform.h"
#include "../app/app.h"
#include "grngame/core/window.h"
#include "grngame/data/sqlite.h"
#include "grngame/dev/logging.h"
#include "grngame/math/types.h"
#include "grngame/platform/paths.h"
#include "grngame/utils/attributes.h"

#include <SDL3/SDL.h>
#include <stdlib.h>

void ConfigureSDLHints(void)
{
#ifndef GRNGAME_SOFTWARE
    SDL_SetHint(SDL_HINT_FRAMEBUFFER_ACCELERATION, "1");

#if defined(GRNGAME_WINDOWS)
    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "vulkan,opengl,software");
#elif defined(GRNGAME_WASM)
    SDL_SetHint(SDL_HINT_EMSCRIPTEN_KEYBOARD_ELEMENT, "#window");
    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "opengles2,software");
#elif defined(GRNGAME_MACOS)
    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "metal,opengl,software");
#elif defined(GRNGAME_LINUX)
    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "vulkan,opengl,software");
#endif
#else
    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "software");
#endif
}

InitResult InitializeSDL(void)
{
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_JOYSTICK | SDL_INIT_EVENTS | SDL_INIT_GAMEPAD | SDL_INIT_AUDIO))
    {
        LOG_ERROR("SDL initialization failed: %s", SDL_GetError());
        return INIT_SDL_FAILED;
    }

    SDL_SetEventEnabled(SDL_EVENT_MOUSE_MOTION, false);

    return INIT_OK;
}

InitResult SetSDLMetadata(void)
{
    if (!SetAppMetadata(g_app.info.name, g_app.info.version, g_app.info.name))
        return INIT_SDL_FAILED;

    return INIT_OK;
}

InitResult InitializeWindow(void)
{
    g_app.info.offset_x = 0;
    g_app.info.offset_y = 0;
    g_app.info.window_occlusion_culled = false;

    g_app.window = WindowCreate();
    if (UNLIKELY(!g_app.window))
        return INIT_SDL_FAILED;

    if (UNLIKELY(!RendererTryCreate(g_app.window, &g_app.renderer)))
        return INIT_SDL_FAILED;

    WindowApplyConfig();

    return INIT_OK;
}

static SDL_IOStream *LoadControllerDatabase(void)
{
#ifdef GRNGAME_COOKED_ASSETS
    const CookerFile *asset = CookerFileGet(DATA_GAME_DB);
    if (!asset)
    {
        LOG_ERROR("Failed to get %s in Assets.pak,did you delete it before package your app?", DATA_GAME_DB);
        return NULL;
    }
    return SDL_IOFromConstMem(asset->data, asset->size);
#else
    char *path = PathFromExecutableDirectory(DATA_GAME_DB);
    SDL_IOStream *stream = SDL_IOFromFile(path, "rb");
    free(path);
    return stream;
#endif
}

void LoadControllerMappings(void)
{
#ifdef GRNGAME_WASM
    return;
#else
    SDL_IOStream *stream = LoadControllerDatabase();
    if (!stream)
    {
        LOG_WARNING("Unable to load controller database: %s", SDL_GetError());
        return;
    }

    int32 mapped = SDL_AddGamepadMappingsFromIO(stream, true);
    if (mapped < 0)
    {
        LOG_WARNING("Failed to load gamepad mappings: %s", SDL_GetError());
        return;
    }

    LOG_INFO("Loaded %d controller mappings", mapped);
#endif
}