#if defined(GRNGAME_HOT_RELOAD_ENABLE)
#include "grngame/dev/hotreload.h"
#include "grngame/assets/load.h"
#include "grngame/bindings/api/interpretor.h"
#include "grngame/core/app/app.h"
#include "grngame/dev/logging.h"
#include "grngame/platform/paths.h"
#include "grngame/utils/string_compat.h"
#include <SDL3/SDL.h>
#include <stdlib.h>
#include <string.h>

#define DMON_IMPL
#include "dmon.h"

static Mutex *g_queue_mutex = NULL;

static void HotReloadInitQueue(void)
{
    kv_init(g_app.queue);
}

static void HotReloadDestroyQueue(void)
{
    for (size_t i = 0; i < kv_size(g_app.queue); ++i)
    {
        HotreloadQueueElement elem = kv_A(g_app.queue, i);
        free((void *)elem.new_file);
        free((void *)elem.old_file);
    }
    kv_destroy(g_app.queue);
}

static void ReloadMainScript(const char *changed_file)
{
    const char *main_file = GetMainFile();
    if (!ScriptReload(main_file))
        LOG_WARNING("Failed to reload script '%s' after change of '%s'", main_file, changed_file);
}

static void watch_callback(dmon_watch_id watch_id, dmon_action action, const char *rootdir, const char *filepath,
                           const char *oldfilepath, void *user)
{
    (void)watch_id;
    (void)rootdir;
    (void)user;

    if (!filepath)
        return;

    HotreloadQueueElement elem = {0};
    switch (action)
    {
    case DMON_ACTION_CREATE:
        elem.action = ADD;
        break;
    case DMON_ACTION_DELETE:
        elem.action = DELETE_;
        break;
    case DMON_ACTION_MODIFY:
        elem.action = MODIFIED;
        break;
    case DMON_ACTION_MOVE:
        elem.action = MOVED;
        break;
    }

    elem.new_file = strdup(filepath);
    elem.old_file = oldfilepath ? strdup(oldfilepath) : NULL;

    if (g_queue_mutex)
        LOCK_MUTEX(g_queue_mutex);

    kv_push(HotreloadQueueElement, g_app.queue, elem);

    if (g_queue_mutex)
        UNLOCK_MUTEX(g_queue_mutex);
}

void HotReloadInit(const char *folder)
{
    g_queue_mutex = SDL_CreateMutex();
    HotReloadInitQueue();
    dmon_init();
    dmon_watch(folder, watch_callback, DMON_WATCHFLAGS_RECURSIVE, NULL);
}

void HotReloadDestroy(void)
{
    dmon_deinit();

    if (g_queue_mutex)
        LOCK_MUTEX(g_queue_mutex);

    HotReloadDestroyQueue();

    if (g_queue_mutex)
    {
        UNLOCK_MUTEX(g_queue_mutex);
        SDL_DestroyMutex(g_queue_mutex);
        g_queue_mutex = NULL;
    }
}

void ProcessHotreloadQueue(void)
{
    if (g_queue_mutex)
        LOCK_MUTEX(g_queue_mutex);

    uint32 count = (uint32)kv_size(g_app.queue);

    for (uint32 i = 0; i < count; ++i)
    {
        HotreloadQueueElement elem = kv_A(g_app.queue, i);
        const char *cpath = elem.new_file;
        const char *oldCPath = elem.old_file;

        switch (elem.action)
        {
        case ADD: {
            LOG_DEBUG("File added '%s'", cpath);

            if (FileIsLoadableScript(cpath))
            {
                LOG_INFO("Detected new script '%s'", cpath);
                ReloadMainScript(cpath);
            }

            if (FileIsLoadableAudio(cpath))
            {
                LOG_INFO("Detected new audio '%s'", cpath);
                if (!LoadSoundFile(cpath))
                    LOG_WARNING("Failed to load audio file '%s'", cpath);
                else
                    LOG_DEBUG("Loaded audio file '%s'", cpath);
            }

            if (FileIsLoadableImage(cpath))
            {
                LOG_INFO("Detected new image '%s'", cpath);
                if (!LoadTextureFile(cpath))
                    LOG_WARNING("Failed to load texture file '%s'", cpath);
                else
                    LOG_DEBUG("Loaded texture file '%s'", cpath);
            }
            break;
        }

        case DELETE_: {
            LOG_DEBUG("Asset deleted '%s'", cpath);

            if (FileIsLoadableScript(cpath))
            {
                LOG_INFO("Detected deleted script '%s'", cpath);
                ReloadMainScript(cpath);
            }

            if (FileIsLoadableAudio(cpath))
            {
                LOG_INFO("Detected deleted audio '%s'", cpath);
                if (!UnloadSoundFile(cpath))
                    LOG_WARNING("Failed to unload audio file '%s'", cpath);
                else
                    LOG_DEBUG("Unloaded audio file '%s'", cpath);
            }

            if (FileIsLoadableImage(cpath))
            {
                LOG_INFO("Detected deleted image '%s'", cpath);
                if (!UnloadTextureFile(cpath))
                    LOG_WARNING("Failed to unload texture file '%s'", cpath);
                else
                    LOG_DEBUG("Unloaded texture file '%s'", cpath);
            }
            break;
        }

        case MODIFIED: {
            // Ignore log file updates (break instead of continue so strings are freed)
            if (strstr(cpath, "grngame.log") != NULL)
                break;

            LOG_DEBUG("File modified '%s'", cpath);

            if (FileIsLoadableScript(cpath))
            {
                LOG_INFO("Detected modified script '%s'", cpath);
                ReloadMainScript(cpath);
            }

            if (strstr(cpath, "config.json") != NULL)
            {
                ReloadConfig();
            }

            if (FileIsLoadableAudio(cpath))
            {
                LOG_INFO("Detected modified audio '%s'", cpath);
                if (!UnloadSoundFile(cpath))
                    LOG_WARNING("Failed to unload audio file '%s'", cpath);

                if (!LoadSoundFile(cpath))
                    LOG_WARNING("Failed to reload audio file '%s'", cpath);
                else
                    LOG_DEBUG("Reloaded audio file '%s'", cpath);
            }

            if (FileIsLoadableImage(cpath))
            {
                LOG_INFO("Detected modified image '%s'", cpath);
                if (!UnloadTextureFile(cpath))
                    LOG_WARNING("Failed to unload texture file '%s'", cpath);

                if (!LoadTextureFile(cpath))
                    LOG_WARNING("Failed to reload texture file '%s'", cpath);
                else
                    LOG_DEBUG("Reloaded texture file '%s'", cpath);
            }
            break;
        }

        case MOVED: {
            LOG_DEBUG("Asset moved '%s' -> '%s'", oldCPath, cpath);

            if (strstr(cpath, "config.json") != NULL)
            {
                ReloadConfig();
            }

            if (FileIsLoadableAudio(oldCPath))
            {
                LOG_INFO("Detected moved audio '%s'", cpath);
                if (!UnloadSoundFile(oldCPath))
                    LOG_WARNING("Failed to unload moved audio file '%s'", oldCPath);
            }

            if (FileIsLoadableImage(oldCPath))
            {
                LOG_INFO("Detected moved image '%s'", cpath);
                if (!UnloadTextureFile(oldCPath))
                    LOG_WARNING("Failed to unload moved texture file '%s'", oldCPath);
            }

            if (FileIsLoadableScript(cpath))
            {
                LOG_INFO("Detected moved script '%s'", cpath);
                ReloadMainScript(cpath);
            }

            if (FileIsLoadableAudio(cpath))
            {
                if (!LoadSoundFile(cpath))
                    LOG_WARNING("Failed to load moved audio file '%s'", cpath);
                else
                    LOG_DEBUG("Loaded moved audio file '%s'", cpath);
            }

            if (FileIsLoadableImage(cpath))
            {
                if (!LoadTextureFile(cpath))
                    LOG_WARNING("Failed to load moved texture file '%s'", cpath);
                else
                    LOG_DEBUG("Loaded moved texture file '%s'", cpath);
            }
            break;
        }
        }

        free((void *)elem.new_file);
        free((void *)elem.old_file);
    }

    kv_size(g_app.queue) = 0;

    if (g_queue_mutex)
        UNLOCK_MUTEX(g_queue_mutex);
}

#else

void HotReloadInit(const char *folder)
{
    (void)folder;
}

void HotReloadDestroy(void)
{
}

void ProcessHotreloadQueue(void)
{
}

#endif