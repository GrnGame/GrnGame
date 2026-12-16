#include "save.h"
#include "file.h"
#include "grngame/bindings/api/callback.h"
#include "../core/app/app.h"
#include "grngame/dev/logging.h"
#include "grngame/platform/paths.h"
#include "grngame/utils/clear.h"
#include "grngame/utils/string_compat.h"
#include "grngame/utils/time.h"
#include <stdlib.h>
#include <string.h>

#ifndef GRNGAME_WASM

static char *ResolveSavePath(const char *name)
{
#ifdef GRNGAME_COOKED_ASSETS
    return PathFromStorage(name);
#else
    return PathFromExecutableDirectory(name);
#endif
}

static uint32 GetCurrentTimeSec(void)
{
    if (UNLIKELY(g_app.info.fps <= 0.0))
        return 0;

    return g_app.info.frame_count / (uint32)g_app.info.fps;
}

static void SaveFileDestroy(SaveFile *save)
{
    if (!save)
        return;

    if (save->doc != NULL)
    {
        yyjson_mut_doc_free(save->doc);
        save->doc = NULL;
    }

    free(save->name);
    free(save->path);
    free(save);
}

static bool WriteDocToPath(const char *path, yyjson_mut_doc *doc)
{
    size_t len = 0;
    char *text = yyjson_mut_write(doc, YYJSON_WRITE_PRETTY, &len);
    if (UNLIKELY(text == NULL))
    {
        LOG_ERROR("Failed to serialize save document for: %s", path);
        return false;
    }

    bool ok = FileSave(path, text, (uint32)len);
    free(text);

    if (UNLIKELY(!ok))
    {
        LOG_ERROR("Failed to write save file: %s", path);
        return false;
    }

    return true;
}

static void SaveManagerPut(SaveFile *save)
{
    SaveManager manager = g_app.save_manager;
    int32 ret = 0;

    khiter_t it = kh_put(SaveFiles, manager, save->name, &ret);
    if (ret == 0)
    {
        SaveFile *old = kh_value(manager, it);
        kh_key(manager, it) = save->name;
        SaveFileDestroy(old);
    }

    kh_value(manager, it) = save;
}

COLD SaveManager SaveManagerCreate(void)
{
    return kh_init(SaveFiles);
}

COLD void SaveManagerDestroy(SaveManager manager)
{
    if (UNLIKELY(!manager))
        return;

    for (khiter_t it = kh_begin(manager); it != kh_end(manager); ++it)
    {
        if (kh_exist(manager, it))
            SaveFileDestroy(kh_value(manager, it));
    }

    kh_destroy(SaveFiles, manager);
}

bool SaveCreate(const char *name, yyjson_mut_doc *doc)
{
    char *path = ResolveSavePath(name);
    EnsureParentDirectory(path);
    if (!WriteDocToPath(path, doc))
    {
        free(path);
        yyjson_mut_doc_free(doc);
        return false;
    }

    SaveFile *save = malloc(sizeof(SaveFile));
    CLEAR_PTR(save, 0);
    save->name = strdup(name);
    save->path = path;
    save->doc = doc;
    save->last_save_time = GetCurrentTimeSec();

    SaveManagerPut(save);
    return true;
}

bool SaveOpen(const char *name, uint32 min, uint32 max)
{

    char *path = ResolveSavePath(name);

    uint32 size = 0;
    unsigned char *data = FileLoad(path, &size);
    if (UNLIKELY(data == NULL))
    {
        LOG_ERROR("Failed to load save file: %s", path);
        free(path);
        return false;
    }

    yyjson_doc *idoc = yyjson_read((const char *)data, size, 0);
    free(data);

    if (UNLIKELY(idoc == NULL))
    {
        LOG_ERROR("Failed to parse save file: %s", path);
        free(path);
        return false;
    }

    yyjson_mut_doc *doc = yyjson_doc_mut_copy(idoc, NULL);
    yyjson_doc_free(idoc);

    SaveFile *save = malloc(sizeof(SaveFile));
    CLEAR_PTR(save, 0);
    save->name = strdup(name);
    save->path = path;
    save->doc = doc;
    save->min = min;
    save->max = max;
    save->last_save_time = GetCurrentTimeSec();

    SaveManagerPut(save);
    return true;
}

SaveFile *SaveGet(const char *name)
{
    SaveManager manager = g_app.save_manager;
    khiter_t it = kh_get(SaveFiles, manager, name);
    if (it == kh_end(manager))
        return NULL;

    return kh_value(manager, it);
}

bool SaveExists(const char *name)
{
    char *path = ResolveSavePath(name);
    bool exists = FileExists(path);
    free(path);
    return exists;
}

bool SaveWrite(SaveFile *save)
{
    return WriteDocToPath(save->path, save->doc);
}

bool SaveSetDoc(SaveFile *save, yyjson_mut_doc *doc)
{
    if (save->doc != doc)
    {
        yyjson_mut_doc_free(save->doc);
        save->doc = doc;
    }

    return true;
}

void SaveUpdate(float64 budget)
{
    SaveManager manager = g_app.save_manager;
    if (UNLIKELY(manager == NULL))
        return;

    uint32 current_time_sec = GetCurrentTimeSec();
    float64 start_time = TimeNow();
    float64 max_time_sec = budget * 0.8;

    for (khiter_t it = kh_begin(manager); it != kh_end(manager); ++it)
    {
        if (!kh_exist(manager, it))
            continue;

        SaveFile *save = kh_value(manager, it);
        if ((save->min > save->max) || (save->min == 0 && save->max == 0))
            continue;

        uint32 elapsed_sec = current_time_sec - save->last_save_time;
        bool is_mandatory = elapsed_sec >= save->max;
        bool should_save = is_mandatory || elapsed_sec >= save->min;

        if (!should_save)
            continue;

        float64 elapsed_sec_budget = TimeNow() - start_time;
        if (!is_mandatory && elapsed_sec_budget >= max_time_sec)
            continue;

        // callback for set
        CallbackArg args[1] = {{.type = CB_ARG_STRING, .as.string = save->name}};
        CallBack(args, SAVE);

        // save
        save = SaveGet(args[0].as.string);
        if (save != NULL && SaveWrite(save))
            save->last_save_time = current_time_sec;
    }
}

bool SaveClose(const char *name)
{

    SaveManager manager = g_app.save_manager;
    khiter_t it = kh_get(SaveFiles, manager, name);
    if (UNLIKELY(it == kh_end(manager)))
    {
        LOG_ERROR("Cannot close save because it is not open: %s", name);
        return false;
    }

    SaveFile *save = kh_value(manager, it);
    kh_del(SaveFiles, manager, it);
    SaveFileDestroy(save);
    return true;
}

bool SaveDelete(const char *name)
{

    SaveManager manager = g_app.save_manager;
    khiter_t it = kh_get(SaveFiles, manager, name);
    if (it != kh_end(manager))
    {
        SaveFile *save = kh_value(manager, it);
        kh_del(SaveFiles, manager, it);
        SaveFileDestroy(save);
    }

    char *path = ResolveSavePath(name);

    bool removed = FileRemove(path);
    free(path);
    return removed;
}

bool SaveCloseAll(void)
{
    SaveManager manager = g_app.save_manager;
    if (UNLIKELY(manager == NULL))
        return false;

    bool all_ok = true;
    for (khiter_t it = kh_begin(manager); it != kh_end(manager); ++it)
    {
        if (!kh_exist(manager, it))
            continue;

        SaveFile *save = kh_value(manager, it);
        if (!SaveWrite(save))
            all_ok = false;

        kh_del(SaveFiles, manager, it);
        SaveFileDestroy(save);
    }

    return all_ok;
}

#endif