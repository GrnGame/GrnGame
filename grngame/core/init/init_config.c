#include "init_config.h"
#include "../app/app.h"
#include "grngame/data/json_read.h"
#include "grngame/data/sqlite.h"
#include "grngame/dev/logging.h"
#include "grngame/data/config.h"

#include <stdlib.h>

static InitResult LoadAppConfig(void)
{
    AppInfo *info = GetJsonConfig();
    if (info == NULL)
    {
        LOG_ERROR("%s", "Failed to parse : somes parameters arent here");
        return INIT_CONFIG_FAILED;
    }
    g_app.info = *info;
    free(info);
    return INIT_OK;
}

static InitResult LoadAppConfigEmbedded(void)
{
    const CookerFile *asset = CookerFileGet(CONFIG_FILE);
    if (!asset)
    {
        LOG_ERROR("Failed to get %s in %s.Did you delete it before package your app ?", CONFIG_FILE, ASSETS_PAK);
        return INIT_CONFIG_FAILED;
    }

    AppInfo *info = GetJsonConfigFromMemory(asset->data, asset->size);
    if (info == NULL)
    {
        LOG_ERROR("Failed to parse %s : somes parameters arent here", CONFIG_FILE);
        return INIT_CONFIG_FAILED;
    }
    g_app.info = *info;
    free(info);
    return INIT_OK;
}

InitResult InitAppConfig(void)
{
#ifdef GRNGAME_COOKED_ASSETS
    return LoadAppConfigEmbedded();
#else
    return LoadAppConfig();
#endif
}