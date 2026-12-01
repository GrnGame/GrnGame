#pragma once
#include "../../input/input_manager.h"
#include "../../math/types.h"
#include "SDL3/SDL_pixels.h"
#include "grngame/assets/asset_manager.h"
#include "grngame/audio/sound_manager.h"
#include "grngame/bindings/api/interpretor.h"
#include "grngame/core/text.h"
#include "grngame/data/sqlite.h"
#include "grngame/dev/hotreload.h"
#include "grngame/dev/logging.h"
#include "grngame/renderer/cielab.h"
#include "grngame/renderer/palette.h"
#include "grngame/renderer/renderer.h"
#include "grngame/utils/macro.h"
#include "khash.h"
#include "kvec.h"
#include "../thread.h"
#include "grngame/assets/cooker_manager.h"
#include "grngame/bindings/wren/api/interpretor.h"
#include "grngame/data/save.h"

BEGIN_DECLARATIONS

#define FIXED_UPDATE_LOOP 30.0f

#define FIXED_DT (1.0 / FIXED_UPDATE_LOOP)

typedef struct AppInfo
{
    char *name;
    char *company;
    char *version;
    char *old_version;
    SCRIPTING_LANGUAGE scripting_langage;
    uint16 fps;
    float32 dt;
    uint32 frame_count;
    uint16 window_universe_width;
    uint16 window_universe_height;
    float32 window_width;
    float32 window_height;
    bool window_resizable;
    bool window_fullscreen;
    bool window_maximised;
    bool window_change;
    vec2s window_position;
    bool window_centered;
    bool window_occlusion_culled;
    bool bordered;
    float32 offset_x;
    float32 offset_y;
    bool force_universe_scale; // apply black stripes to the window
    bool enable_palette;
    string_vec_t palette;
} AppInfo;

typedef struct
{
    SDL_Window *window;
    Renderer renderer;

    SoundManager sound_manager;
    AssetManager asset_manager;
    InputManager input_manager;
    CookerFileManager cooker_file_manager;
    PaletteManager palette_manager;
    ThreadManager thread_manager;
    kvec_t(HotreloadQueueElement) queue;
    AppInfo info;
#ifndef GRNGAME_WASM
    SaveManager save_manager;
#endif

    WrenManager *wren_manager;
    bool request_stop;

} App;

void EngineStart();
void EngineSetStop();
COLD void ShutdownScripts(void);
void ReloadConfig(void);

// todo: moove
const char *GetMainFile(void);

extern App g_app;
extern bool request_stop;

#define STD "std"

#define CONFIG_FILE "config/config.json"
#define CONFIG_FOLDER "config"
#define CONFIG_FILE_NAME "config.json"

#define ASSETS_PAK "Assets.pak"
#define SAVE_FILE "game.data"

#define MAIN_FILE_PY "scripts/main.py"
#define MAIN_FILE_DAS "scripts/main.das"
#define MAIN_FILE_WREN "scripts/main.wren"

#define ASSET_FOLDER "assets"

#define DATA_FOLDER "data"

#define DATA_GAME_DB "data/gamecontrollerdb.txt"

// game date we save in internal storage for engine
#define GAME_DATA_NAME "GrnGameInfo"

END_DECLARATIONS
