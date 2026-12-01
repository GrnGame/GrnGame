#pragma once
#include "SDL3_mixer/SDL_mixer.h"
#include "asset_manager.h"
#include "grngame/math/math.h"
#include "grngame/utils/c_cpp.h"
#include <SDL3/SDL_surface.h>
#include <stdbool.h>

#define AUDIO_PREDECODE_SIZE_THRESHOLD (0.2f * MB)

BEGIN_DECLARATIONS

bool LoadSoundFilesParallel(void);
void LoadSoundFilesWait(void);
bool LoadSoundFile(const char *file);

bool LoadTextureFile(const char *file);

bool UnloadSoundFile(const char *file);
bool UnloadTextureFile(const char *file);
bool UnloadAllSoundFiles(void);
bool UnloadAllTextureFiles(void);

END_DECLARATIONS
