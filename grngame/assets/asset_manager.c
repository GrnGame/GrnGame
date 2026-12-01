#include "asset_manager.h"
#include "SDL3_image/SDL_image.h"
#include "grngame/assets/load.h"
#include "cooker_manager.h"
#include "grngame/cooker/read.h"
#include "grngame/core/app.h"
#include "grngame/dev/logging.h"
#include "grngame/dev/tracy.h"
#include "grngame/platform/directories.h"
#include "grngame/platform/paths.h"
#include "grngame/utils/attributes.h"
#include "grngame/utils/clear.h"
#include "khash.h"
#include "cglm/io.h"
#include "grngame/utils/time.h"

#include <stdlib.h>

static Texture CreateDefaultTexture(void)
{
    Texture texture = {0};
    texture.w = 16;
    texture.h = 16;

    texture.texture =
        SDL_CreateTexture(g_app.renderer.renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC, 16, 16);
    SetPixelArtFilter(texture.texture);
    uint32 pixels[16 * 16];

    for (int y = 0; y < 16; y++)
    {
        for (int x = 0; x < 16; x++)
        {
            bool white = ((x / 4) + (y / 4)) % 2;
            pixels[y * 16 + x] = white ? 0xFFFFFFFF : 0xFF000000;
        }
    }

    if (!SDL_UpdateTexture(texture.texture, NULL, pixels, 16 * sizeof(uint32)))
    {
        LOG_WARNING("Cant update default texture of engine");
    }
    return texture;
}

COLD AssetManager AssetManagerCreate(void)
{
    AssetManager manager = {
        .sound_map = kh_init(SoundMap),
        .texture_map = kh_init(TextureMap),
        .default_texture = CreateDefaultTexture(),
    };
    kv_init(manager.atlas);
    kv_init(manager.sound_list);
    return manager;
}
#ifndef GRNGAME_EMBED_ASSETS
static void CollectSoundCallback(const char *path, void *userdata)
{
    (void)userdata;
    if (!FileIsLoadableAudio(path))
        return;

    uint32 len = strlen(path) + 1;
    kv_push(const char *, g_app.asset_manager.sound_list, memcpy(malloc(len), path, len));
}

static void LoadTextureCallback(const char *path, void *userdata)
{
    if (FileIsLoadableImage(path) && LoadTextureFile(path))
        (*(uint32 *)userdata)++;
}
#endif

bool AssetManagerLoadFolder(const char *folder)
{
#ifndef GRNGAME_EMBED_ASSETS
    // need it for palette on assets
    InitLinearLut();

    DirWalk(folder, CollectSoundCallback, NULL);
    uint32 sound_count = (uint32)kv_size(g_app.asset_manager.sound_list);

    if (!LoadSoundFilesParallel())
        return false;

    uint32 texture_count = 0;
    DirWalk(folder, LoadTextureCallback, &texture_count);

    LoadSoundFilesWait();

    // free every char * because was malloc during callback
    for (uint32 i = 0; i < sound_count; ++i)
        free((void *)kv_A(g_app.asset_manager.sound_list, i));

    kv_size(g_app.asset_manager.sound_list) = 0;

    if (sound_count + texture_count == 0)
        LOG_WARNING("No assets files in asset folder '%s'", folder);
    return true;
#else
    (void)folder;
    return true;
#endif
}

#ifdef GRNGAME_EMBED_ASSETS

// can be long maybe need to profile it
static bool LoadEmbeddedAtlas(void)
{
    char name[32] = "atlas0";
    uint32 count = 0;

    for (const CookerFile *file = CookerFileGet(name); file; file = CookerFileGet(name))
    {
        SDL_Texture *tex =
            IMG_LoadTexture_IO(g_app.renderer.renderer, SDL_IOFromConstMem(file->data, file->size), true);
        if (!tex)
        {
            LOG_ERROR("Failed to load %s texture: %s", name, SDL_GetError());
            return false;
        }

        SetPixelArtFilter(tex);
        Texture t = {.texture = tex, .w = tex->w, .h = tex->h};
        kv_push(Texture, g_app.asset_manager.atlas, t);

        snprintf(name, sizeof(name), "atlas%u", ++count);
    }

    if (count == 0)
    {
        LOG_WARNING("No atlas found in %s", ASSETS_PAK);
        // yes is true because if no textures , no atlas but can be false
        return true;
    }
    LOG_DEBUG("%u atlas have been reads", count);
    return true;
}

static bool LoadEmbeddedAtlasEntries(void)
{
    uint32 count = 0;
    ArchiveAssetData *assets_data = ReadArchiveAssetsData(ASSETS_PAK, &count);
    if (!assets_data)
        return false;

    khash_t(TextureMap) *map = g_app.asset_manager.texture_map;

    for (uint32 i = 0; i < count; ++i)
    {
        TextureMemory entry = {
            .positions = assets_data[i].positions,
            .size = assets_data[i].size,
            .atlas_pos = assets_data[i].atlas_number,
        };

        // same key as the dev path: the file stem
        char *key = FileStem(assets_data[i].name);

        int32 ret = 0;
        khiter_t k = kh_put(TextureMap, map, key, &ret);
        if (UNLIKELY(ret == 0))
        {
            LOG_WARNING("Duplicate atlas entry: %s,overwriting", key);
            // the map keeps its existing key, the new one is not needed
            free(key);
        }

        kh_value(map, k) = entry;
    }

    FreeArchiveAssetsData(assets_data, count);
    return true;
}
#endif

bool AssetManagerLoadFolderFromMemory(const char *folder)
{

    (void)folder;
#ifdef GRNGAME_EMBED_ASSETS
    // first add sounds to an array and load it parrallel
    khash_t(CookerFileHash) *files = g_app.cooker_file_manager.hash;
    for (khiter_t k = kh_begin(files); k != kh_end(files); ++k)
    {
        if (!kh_exist(files, k))
            continue;

        const CookerFile *file = kh_value(files, k);
        if (file && file->kind == ARCHIVE_KIND_AUDIO)
            kv_push(const char *, g_app.asset_manager.sound_list, file->name);
    }

    if (!LoadSoundFilesParallel())
    {
        LoadSoundFilesWait();
        return false;
    }

    if (!LoadEmbeddedAtlas())
        return false;

    if (!LoadEmbeddedAtlasEntries())
        return false;
    LoadSoundFilesWait();
    return true;
#endif
}

void AssetManagerDestroy(AssetManager *manager)
{
    UnloadAllTextureFiles();
    UnloadAllSoundFiles();

    for (uint16 i = 0; i < kv_size(manager->atlas); i++)
    {
        Texture *ptr_tex = &kv_A(manager->atlas, i);
        if (ptr_tex)
        {
            SDL_DestroyTexture(ptr_tex->texture);
        }
    }

    kv_destroy(manager->atlas);
    // dont destroy string
    kv_destroy(g_app.asset_manager.sound_list);

    if (manager->default_texture.texture)
    {
        SDL_DestroyTexture(manager->default_texture.texture);
        manager->default_texture.texture = NULL;
    }

    kh_destroy(TextureMap, manager->texture_map);
    kh_destroy(SoundMap, manager->sound_map);
    manager->texture_map = NULL;
    manager->sound_map = NULL;
}

MIX_Audio *FindAudio(const char *name)
{
    khash_t(SoundMap) *map = g_app.asset_manager.sound_map;
    khiter_t it = kh_get(SoundMap, map, name);
    return it == kh_end(map) ? NULL : kh_value(map, it);
}

#ifndef GRNGAME_EMBED_ASSETS
Texture FindImage(const char *name, bool *found)
{
    khash_t(TextureMap) *map = g_app.asset_manager.texture_map;
    khiter_t it = kh_get(TextureMap, map, name);

    if (it != kh_end(map))
    {
        if (found)
            *found = true;

        return kh_value(map, it);
    }

    if (found)
        *found = false;

    return g_app.asset_manager.default_texture;
}
#else
TextureMemory FindImage(const char *name, bool *found)
{
    khash_t(TextureMap) *map = g_app.asset_manager.texture_map;
    khiter_t it = kh_get(TextureMap, map, name);

    if (it != kh_end(map))
    {
        if (found)
            *found = true;

        return kh_value(map, it);
    }

    if (found)
        *found = false;

    TextureMemory fallback = {
        .positions = {.x = 0.0f, .y = 0.0f},
        .size = {.x = (float)g_app.asset_manager.default_texture.w, .y = (float)g_app.asset_manager.default_texture.h},
    };
    return fallback;
}
#endif