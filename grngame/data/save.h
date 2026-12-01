#pragma once

#include "grngame/math/types.h"
#include "grngame/utils/attributes.h"
#include "grngame/utils/macro.h"
#include <khash.h>
#include <stdbool.h>
#include <yyjson.h>

#ifndef GRNGAME_WASM

#define SAVE_PATH_MAX_LEN 1024

typedef struct
{
    char *name; // key
    char *path; // real path
    yyjson_mut_doc *doc;
    uint32 min;
    uint32 max;
    uint32 last_save_time;
} SaveFile;

KHASH_MAP_INIT_STR(SaveFiles, SaveFile *)

typedef khash_t(SaveFiles) * SaveManager;

BEGIN_DECLARATIONS

COLD SaveManager SaveManagerCreate(void);
COLD void SaveManagerDestroy(SaveManager manager);

// Create and overwrite a save file
bool SaveCreate(const char *name, yyjson_mut_doc *doc);

bool SaveOpen(const char *name, uint32 min, uint32 max);
SaveFile *SaveGet(const char *name);
bool SaveExists(const char *name);
bool SaveWrite(SaveFile *save);
bool SaveSetDoc(SaveFile *save, yyjson_mut_doc *doc);
void SaveUpdate(float64 budget);
bool SaveClose(const char *name);
bool SaveDelete(const char *name);
bool SaveCloseAll(void);

END_DECLARATIONS

#endif