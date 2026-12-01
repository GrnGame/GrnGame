#pragma once
#include "../math/types.h"
#include "SDL3/SDL_video.h"
#include "cglm/types-struct.h"
#include "grngame/core/app.h"
#include <stdbool.h>

BEGIN_DECLARATIONS

SDL_Window *WindowCreate(void);

// Setters
void WindowInfoSetSize(vec2s size);
void WindowInfoSetPosition(vec2s position);
void WindowInfoSetUniverseSize(vec2s size);
void WindowInfoSetFullscreen(bool fullscreen);
void WindowInfoSetMaximised(bool maximised);
void WindowInfoSetResizable(bool resizable);
void WindowInfoSetBordered(bool bordered);
void WindowInfoSetForceUniverseScale(bool force);
void WindowInfoSetName(const char *name);
void WindowInfoSetVersion(const char *version);

// update
void WindowApplyConfig(void);

// Getters
uint8 WindowGetScale(void);
vec2s WindowGetSize(void);
vec2s WindowGetPosition(void);
vec2s WindowGetUniverseSize(void);
vec2s WindowGetOffset(void);
bool WindowGetChange(void);

// private
ivec2s WindowDimensions(SDL_Window *window);
bool WindowConfigureScale(uint8 scalex, uint8 scaley);
void ApplyResizing(float32 width, float32 height);
void ApplyBlackStripes(void);
bool SetAppMetadata(const char *appname, const char *appversion, const char *appidentifier);

END_DECLARATIONS