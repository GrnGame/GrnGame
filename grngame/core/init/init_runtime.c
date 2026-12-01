#include "init_runtime.h"
#include "grngame/assets/asset_manager.h"
#include "grngame/bindings/api/callback.h"
#include "grngame/bindings/api/interpretor.h"
#include "../app/app.h"
#include "grngame/core/window.h"
#include "grngame/data/save.h"
#include "grngame/dev/logging.h"
#include "grngame/math/types.h"
#include "grngame/platform/paths.h"
#include "grngame/renderer/cielab.h"
#include "grngame/renderer/palette.h"
#include "grngame/utils/attributes.h"
#include "grngame/utils/taskbar_icon.h"
#include "grngame/utils/version.h"

#include <SDL3/SDL.h>
#include <stdlib.h>
#include <yyjson.h>

static void HandleBindingsFailure(void)
{
    const SDL_Color red = {255, 0, 0, 255};
    RendererSetColor(red.r, red.g, red.b, red.a);
    SetTaskBarIconErrorProgress(100.0f);
}

// Only used in dev mode
void InitializePalette(void)
{
    if (g_app.info.enable_palette)
    {
        InitLinearLut();
        g_app.palette_manager = PaletteManagerCreate();
        PaletteParse(&g_app.palette_manager, &g_app.info.palette);
    }
}

bool InitializeAssets(void)
{
    char *asset_path = PathFromExecutableDirectory(ASSET_FOLDER);
#ifndef GRNGAME_EMBED_ASSETS
    bool ok = AssetManagerLoadFolder(asset_path);
#else
    bool ok = AssetManagerLoadFolderFromMemory(asset_path);
#endif
    free(asset_path);
    return ok;
}

const char *GetMainFile(void)
{
    switch (g_app.info.scripting_langage)
    {
    case DAS_SCRIPT:
        return MAIN_FILE_DAS;

    case PY_SCRIPT:
        return MAIN_FILE_PY;

    case WREN_SCRIPT:
        return MAIN_FILE_WREN;

    default:
        LOG_ERROR("Unknown scripting language used. Set main file to: %s", MAIN_FILE_PY);
        return MAIN_FILE_PY;
    }
}

void InitializeScripts(void)
{
    const char *main_file = GetMainFile();

#ifdef GRNGAME_EMBED_ASSETS
    bool success = ScriptRunFromMemory(main_file);
#else
    bool success = ScriptRun(main_file);
#endif

    if (!success)
    {
        HandleBindingsFailure();
        return;
    }

    LOG_INFO("Runtime initialized successfully with script: %s", main_file);
}

bool CheckUpdateGame(void)
{
#ifndef GRNGAME_WASM
    const char *version = g_app.info.version;
    const char *save_name = GAME_DATA_NAME;

    if (SaveExists(save_name))
    {
        if (!SaveOpen(save_name, 0, 0))
        {
            LOG_ERROR("Failed to open %s", save_name);
            return false;
        }

        SaveFile *f = SaveGet(save_name);
        if (UNLIKELY(f == NULL || f->doc == NULL))
        {
            SaveClose(save_name);
            return false;
        }

        yyjson_mut_val *root = yyjson_mut_doc_get_root(f->doc);
        yyjson_mut_val *ver_val = yyjson_mut_obj_get(root, "version");
        const char *version_old = yyjson_mut_get_str(ver_val);

        if (UNLIKELY(version_old == NULL))
        {
            LOG_ERROR("Missing or invalid 'version' field in %s", save_name);
            SaveClose(save_name);
            return false;
        }

        int32 version_old_int = 0;
        int32 version_int = 0;
        if (!ParseVersionToInt(version_old, &version_old_int) || !ParseVersionToInt(version, &version_int))
        {
            LOG_ERROR("Failed to parse game version (old: %s, current: %s)", version_old, version);
            SaveClose(save_name);
            return false;
        }

        if (version_old_int < version_int)
        {
            CallbackArg args[2] = {{.type = CB_ARG_STRING, .as.string = (void *)version_old},
                                   {.type = CB_ARG_STRING, .as.string = (void *)version}};
            CallBack(args, GAME_DATA_NEW_VERSION);

            // Update version in document and flush to disk
            yyjson_mut_obj_put(root, yyjson_mut_str(f->doc, "version"), yyjson_mut_strcpy(f->doc, version));
            if (!SaveWrite(f))
            {
                LOG_ERROR("Failed to update %s", save_name);
                SaveClose(save_name);
                return false;
            }
        }

        SaveClose(save_name);
        return true;
    }
    else
    {
        yyjson_mut_doc *doc = yyjson_mut_doc_new(NULL);
        if (UNLIKELY(doc == NULL))
            return false;

        yyjson_mut_val *root = yyjson_mut_obj(doc);
        yyjson_mut_doc_set_root(doc, root);
        yyjson_mut_obj_add(root, yyjson_mut_str(doc, "version"), yyjson_mut_strcpy(doc, version));

        if (!SaveCreate(save_name, doc))
        {
            LOG_ERROR("Failed to create game info save");
            return false;
        }

        SaveClose(save_name);
        return true;
    }
#else
    return true;
#endif
}