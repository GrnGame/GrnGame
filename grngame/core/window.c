#include "window.h"
#include "../math/types.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_video.h"
#include "app/app.h"
#include "cglm/types-struct.h"
#include "grngame/audio/sound.h"
#include "grngame/renderer/renderer.h"
#include "grngame/utils/attributes.h"
#include <math.h>

static void SetPosition(SDL_Window *window, int32 x, int32 y)
{
#ifdef GRNGAME_DESKTOP
    if (UNLIKELY(!SDL_SetWindowPosition(window, x, y)))
        LOG_ERROR("Failed to set window position: %s", SDL_GetError());
#endif
}

SDL_Window *WindowCreate(void)
{
    const AppInfo *info = &g_app.info;
    SDL_WindowFlags flags = SDL_WINDOW_HIDDEN;
    if (info->window_fullscreen)
        flags |= SDL_WINDOW_FULLSCREEN;
    if (info->window_resizable)
        flags |= SDL_WINDOW_RESIZABLE;
    SDL_Window *window = SDL_CreateWindow(info->name, (int32)info->window_width, (int32)info->window_height, flags);
    if (!window)
        LOG_ERROR("Failed to create window: %s", SDL_GetError());
    return window;
}
static void SetFullscreen(SDL_Window *window, bool fullscreen)
{
    if (UNLIKELY(!SDL_SetWindowFullscreen(window, fullscreen)))
        LOG_ERROR("Failed to set fullscreen: %s", SDL_GetError());
}

static void SetBordered(SDL_Window *window, bool bordered)
{
    if (UNLIKELY(!SDL_SetWindowBordered(window, bordered)))
        LOG_ERROR("Failed to set bordered: %s", SDL_GetError());
}

static void SetResizable(SDL_Window *window, bool resizable)
{
    if (UNLIKELY(!SDL_SetWindowResizable(window, resizable)))
        LOG_ERROR("Failed to set resizable: %s", SDL_GetError());
}

static void Maximize(SDL_Window *window)
{
    if (UNLIKELY(!SDL_MaximizeWindow(window)))
        LOG_ERROR("Failed to maximize window: %s", SDL_GetError());
}

static void SetSize(SDL_Window *window, float32 width, float32 height)
{
    if (UNLIKELY(!SDL_SetWindowSize(window, (int32)width, (int32)height)))
        LOG_ERROR("Failed to set window size: %s", SDL_GetError());
}

bool SetAppMetadata(const char *appname, const char *appversion, const char *appidentifier)
{
    if (g_app.window)
        SDL_SetWindowTitle(g_app.window, appname);
    if (UNLIKELY(!SDL_SetAppMetadata(appname, appversion, appidentifier)))
    {
        LOG_ERROR("Impossible to set AppMetaData : %s", SDL_GetError());
        return false;
    }
    g_app.info.name = (char *)appname;
    g_app.info.version = (char *)appversion;
    return true;
}

// setter

void WindowInfoSetName(const char *name)
{
    g_app.info.name = (char *)name;
}
void WindowInfoSetVersion(const char *version)
{
    g_app.info.version = (char *)version;
}

void WindowInfoSetSize(vec2s size)
{
    g_app.info.window_width = size.x;
    g_app.info.window_height = size.y;
}

void WindowInfoSetPosition(vec2s position)
{
    g_app.info.window_position = position;
    g_app.info.window_centered = false;
}

void WindowInfoSetUniverseSize(vec2s size)
{
    g_app.info.window_universe_width = (uint16)size.x;
    g_app.info.window_universe_height = (uint16)size.y;
}

void WindowInfoSetFullscreen(bool fullscreen)
{
    g_app.info.window_fullscreen = fullscreen;
}
void WindowInfoSetMaximised(bool maximised)
{
    g_app.info.window_maximised = maximised;
}
void WindowInfoSetResizable(bool resizable)
{
    g_app.info.window_resizable = resizable;
}
void WindowInfoSetBordered(bool bordered)
{
    g_app.info.bordered = bordered;
}
void WindowInfoSetForceUniverseScale(bool force)
{
    g_app.info.force_universe_scale = force;
}

// ---------- Getters ----------

bool WindowConfigureScale(uint8 scalex, uint8 scaley)
{
    return SDL_SetRenderScale(g_app.renderer.renderer, (float32)scalex, (float32)scaley);
}

uint8 WindowGetScale(void)
{
    float32 c;
    SDL_GetRenderScale(g_app.renderer.renderer, &c, &c);
    return (uint8)c;
}

vec2s WindowGetSize(void)
{
    return (vec2s){{g_app.info.window_width, g_app.info.window_height}};
}

vec2s WindowGetPosition(void)
{
    return g_app.info.window_position;
}

vec2s WindowGetUniverseSize(void)
{
    return (vec2s){{(float32)g_app.info.window_universe_width, (float32)g_app.info.window_universe_height}};
}

vec2s WindowGetOffset(void)
{
    return (vec2s){{g_app.info.offset_x, g_app.info.offset_y}};
}

bool WindowGetChange(void)
{
    return g_app.info.window_change;
}

ivec2s WindowDimensions(SDL_Window *window)
{
    ivec2s result;
    if (!SDL_GetWindowSize(window, &result.x, &result.y))
        LOG_ERROR("Failed to get window dimensions: %s", SDL_GetError());
    return result;
}

// ---------- Resize / stripes ----------

void ApplyResizing(float32 width, float32 height)
{
    AppInfo *info = &g_app.info;

    int8 coeff_w = (int8)(width / (float32)info->window_universe_width);
    int8 coeff_h = (int8)(height / (float32)info->window_universe_height);
    int8 coeff = (coeff_w < coeff_h) ? coeff_w : coeff_h;
    if (coeff < 1)
        coeff = 1;

    float32 real_w = (float32)info->window_universe_width * (float32)coeff;
    float32 real_h = (float32)info->window_universe_height * (float32)coeff;

    float32 offset_x = PIXEL_ALIGN((width - real_w) / 2.0f / (float32)coeff);
    float32 offset_y = PIXEL_ALIGN((height - real_h) / 2.0f / (float32)coeff);
    if (offset_x < 0.0f)
        offset_x = 0.0f;
    if (offset_y < 0.0f)
        offset_y = 0.0f;

    info->window_width = real_w;
    info->window_height = real_h;
    info->offset_x = offset_x;
    info->offset_y = offset_y;
    info->window_change = true;

    WindowConfigureScale(coeff, coeff);
}

void ApplyBlackStripes(void)
{
    if (!g_app.info.force_universe_scale)
        return;

    const float32 off_x = PIXEL_ALIGN(g_app.info.offset_x);
    const float32 off_y = PIXEL_ALIGN(g_app.info.offset_y);
    const float32 uw = (float32)g_app.info.window_universe_width;
    const float32 uh = (float32)g_app.info.window_universe_height;
    const float32 big = 4096.0f;

    SDL_FRect rects[4] = {
        {-big, -big, big + off_x, 2.0f * big},
        {off_x + uw, -big, big, 2.0f * big},
        {-big, -big, 2.0f * big, big + off_y},
        {-big, off_y + uh, 2.0f * big, big},
    };

    RendererSetColor(10, 10, 10, 255);
    RendererFillRects(rects, 4);
}

void WindowApplyConfig(void)
{
    AppInfo *info = &g_app.info;
    SDL_Window *window = g_app.window;

    SetAppMetadata(info->name, info->version, info->name);
    SetBordered(window, info->bordered);
    SetResizable(window, info->window_resizable);

    if (info->window_fullscreen)
    {
        SetFullscreen(window, true);
        ivec2s vec = WindowDimensions(window);
        ApplyResizing((float32)vec.x, (float32)vec.y);
        info->window_maximised = false;
    }
    else if (info->window_maximised)
    {
        SetFullscreen(window, false);
        Maximize(window);
        ivec2s vec = WindowDimensions(window);
        ApplyResizing((float32)vec.x, (float32)vec.y);
    }
    else
    {
        SetFullscreen(window, false);
        SetSize(window, info->window_width, info->window_height);

        if (info->window_centered)
        {
            SDL_DisplayID display_id = SDL_GetDisplayForWindow(window);
            SDL_Rect bounds;
            if (display_id == 0 || !SDL_GetDisplayUsableBounds(display_id, &bounds))
            {
                LOG_ERROR("Impossible to get display bounds: %s", SDL_GetError());
                return;
            }
            info->window_position.x = (float32)(bounds.x + (bounds.w - (int32)info->window_width) / 2);
            info->window_position.y = (float32)(bounds.y + (bounds.h - (int32)info->window_height) / 2);
        }

        SetPosition(window, (int32)info->window_position.x, (int32)info->window_position.y);
        ApplyResizing(info->window_width, info->window_height);
    }

    SetSoundViewSize(info->window_universe_width, info->window_universe_height);
}