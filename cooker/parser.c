#include "parser.h"
#include "write.h"
#include "grngame/core/app/app.h"
#include "grngame/platform/directories.h"
#include "grngame/platform/paths.h"
#include "grngame/utils/clear.h"
#include "grngame/utils/version.h"
#include "kvec.h"
#include "qoi.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARCHIVE_MAGIC 0x4B504E47u // "GNPK"
#define ATLAS_MIN_SIZE 256u
#define ATLAS_COEFF_UP 2
#define ATLAS_MAX_SIZE 8192u
#define ATLAS_PADDING 1u

typedef struct
{
    SDL_Surface *surface;
    char *path;
    uint32 x;
    uint32 y;
    bool packed;
} PackedImage;

typedef struct
{
    ArchiveNode *node;
    bool is_sdl_alloc;
} CookedNodeEntry;

typedef kvec_t(ArchiveAssetData *) asset_data_vec_t;

typedef struct
{
    kvec_t(CookedNodeEntry) nodes;
    kvec_t(PackedImage) images;
    uint32 audio_files;
    uint32 data_files;
    uint32 script_files;
    bool has_error;
} CookerContext;

static char *CopyPath(const char *path)
{
    uint32 len = (uint32)strlen(path) + 1;
    return memcpy(malloc(len), path, len);
}

static bool IsConfigJson(const char *path)
{
    return strstr(path, CONFIG_FILE_NAME) != NULL;
}

static ArchiveKind ClassifyFile(const char *path)
{
    if (FileIsLoadableScript(path))
        return ARCHIVE_KIND_SCRIPT;
    if (FileIsLoadableAudio(path))
        return ARCHIVE_KIND_AUDIO;
    if (FileIsLoadableImage(path))
        return ARCHIVE_KIND_IMAGE;
    if (FileIsLoadableText(path) || IsConfigJson(path))
        return ARCHIVE_KIND_DATA;
    return ARCHIVE_KIND_NONE;
}

static SDL_Surface *LoadRgbaSurface(const char *path)
{
    SDL_Surface *raw = IMG_Load(path);
    if (!raw)
    {
        fprintf(stderr, "Cooker: failed to load image '%s': %s\n", path, SDL_GetError());
        return NULL;
    }

    SDL_Surface *rgba = SDL_ConvertSurface(raw, SDL_PIXELFORMAT_RGBA32);
    SDL_DestroySurface(raw);
    if (!rgba)
        fprintf(stderr, "Cooker: failed to convert image '%s': %s\n", path, SDL_GetError());
    return rgba;
}

static void CFileCallback(const char *path, void *userdata)
{
    CookerContext *ctx = (CookerContext *)userdata;
    if (ctx->has_error)
        return;

    ArchiveKind kind = ClassifyFile(path);
    if (kind == ARCHIVE_KIND_NONE)
    {
        fprintf(stdout, "Cooker: file %s doesn't added to cooker", path);
        return;
    }

    if (kind == ARCHIVE_KIND_IMAGE)
    {
        SDL_Surface *surf = LoadRgbaSurface(path);
        if (!surf)
        {
            ctx->has_error = true;
            return;
        }

        PackedImage img = {.surface = surf, .path = CopyPath(path)};
        kv_push(PackedImage, ctx->images, img);
        return;
    }

    size_t raw_size = 0;
    void *raw_data = SDL_LoadFile(path, &raw_size);
    if (!raw_data)
    {
        fprintf(stderr, "Cooker: failed to read file '%s': %s\n", path, SDL_GetError());
        ctx->has_error = true;
        return;
    }

    ArchiveNode *node = malloc(sizeof(ArchiveNode));
    node->content = raw_data;
    node->content_size = (uint32)raw_size;
    node->name = CopyPath(path);
    node->kind = kind;

    CookedNodeEntry entry = {.node = node, .is_sdl_alloc = true};
    kv_push(CookedNodeEntry, ctx->nodes, entry);

    if (kind == ARCHIVE_KIND_AUDIO)
        ctx->audio_files++;
    else if (kind == ARCHIVE_KIND_DATA)
        ctx->data_files++;
    else
        ctx->script_files++;
}

#define STB_RECT_PACK_IMPLEMENTATION
// https://github.com/nothings/stb/tree/master
#include "stb_rect_pack.h"

// Packs as many images as possible; sets img->packed / x / y. Returns true if ALL fit.
static bool PackPage(PackedImage **imgs, uint32 count, uint32 w, uint32 h)
{
    stbrp_node *nodes = malloc(sizeof(stbrp_node) * (w + ATLAS_PADDING));
    stbrp_rect *rects = malloc(sizeof(stbrp_rect) * count);

    for (uint32 i = 0; i < count; ++i)
    {
        rects[i].id = (int)i;
        rects[i].w = (stbrp_coord)((uint32)imgs[i]->surface->w + ATLAS_PADDING);
        rects[i].h = (stbrp_coord)((uint32)imgs[i]->surface->h + ATLAS_PADDING);
    }

    // the target is padded too, so an image touching the border still fits
    stbrp_context packer;
    stbrp_init_target(&packer, (int)(w + ATLAS_PADDING), (int)(h + ATLAS_PADDING), nodes, (int)(w + ATLAS_PADDING));
    bool all = stbrp_pack_rects(&packer, rects, (int)count) != 0;

    for (uint32 i = 0; i < count; ++i)
    {
        imgs[i]->packed = rects[i].was_packed != 0;
        imgs[i]->x = (uint32)rects[i].x;
        imgs[i]->y = (uint32)rects[i].y;
    }

    free(nodes);
    free(rects);
    return all;
}

#define LUT565_SIZE (32u * 64u * 32u)

static int32 lut_table[LUT565_SIZE]; // 0 = not computed, otherwise best_idx + 2

static inline uint32 Rgb565Index(uint8 r, uint8 g, uint8 b)
{
    return ((uint32)(r >> 3) << 11) | ((uint32)(g >> 2) << 5) | (uint32)(b >> 3);
}

static int32 LutLookup(PaletteManager *manager, uint32 index)
{
    int32 cached = lut_table[index];
    if (cached != 0)
        return cached - 2;

    uint32 r5 = (index >> 11) & 0x1F;
    uint32 g6 = (index >> 5) & 0x3F;
    uint32 b5 = index & 0x1F;

    // the color is rebuilt from the bucket, so the result does not depend on which pixel came first
    SDL_Color src = {
        .r = (uint8)((r5 << 3) | (r5 >> 2)),
        .g = (uint8)((g6 << 2) | (g6 >> 4)),
        .b = (uint8)((b5 << 3) | (b5 >> 2)),
        .a = 255,
    };

    ColorLAB lab = RgbToLab(&src);
    int32 best_idx = FindBestPaletteColorCIEDE2000(manager, &lab); // may return -1
    lut_table[index] = best_idx + 2;
    return best_idx;
}

static void ApplyPaletteToSurface(SDL_Surface *surface, PaletteManager *manager)
{
    uint32 w = (uint32)surface->w;
    uint32 h = (uint32)surface->h;

    for (uint32 y = 0; y < h; ++y)
    {
        uint8 *row = (uint8 *)surface->pixels + (size_t)y * (size_t)surface->pitch;
        for (uint32 x = 0; x < w; ++x)
        {
            uint8 *px = row + (size_t)x * 4;
            if (px[3] == 0)
                continue;

            int32 best_idx = LutLookup(manager, Rgb565Index(px[0], px[1], px[2]));
            if (best_idx >= 0)
            {
                SDL_Color dst = manager->palette_elements.a[best_idx];
                px[0] = dst.r;
                px[1] = dst.g;
                px[2] = dst.b;
            }
        }
    }
}

// Packs ctx->images into as many atlases as needed. Returns false on error.
static bool BuildAtlases(CookerContext *ctx, PaletteManager *manager, bool enable_palette, asset_data_vec_t *out_assets,
                         uint32 *out_atlas_count)
{
    *out_atlas_count = 0;
    uint32 remaining = (uint32)kv_size(ctx->images);
    if (remaining == 0)
        return true;

    PackedImage **pending = malloc(sizeof(PackedImage *) * remaining);
    for (uint32 i = 0; i < remaining; ++i)
        pending[i] = &kv_A(ctx->images, i);

    bool ok = true;
    uint16 page = 0;

    while (remaining > 0)
    {
        // grow the atlas until everything fits, or until the max size is reached
        uint32 w = ATLAS_MIN_SIZE;
        uint32 h = ATLAS_MIN_SIZE;
        while (!PackPage(pending, remaining, w, h) && (w < ATLAS_MAX_SIZE || h < ATLAS_MAX_SIZE))
        {
            if (w <= h)
                w *= ATLAS_COEFF_UP;
            else
                h *= ATLAS_COEFF_UP;
        }

        SDL_Surface *atlas = SDL_CreateSurface((int)w, (int)h, SDL_PIXELFORMAT_RGBA32);
        uint32 left = 0;

        for (uint32 i = 0; i < remaining; ++i)
        {
            PackedImage *img = pending[i];
            if (!img->packed)
            {
                pending[left++] = img;
                continue;
            }

            SDL_SetSurfaceBlendMode(img->surface, SDL_BLENDMODE_NONE);
            SDL_Rect dst = {(int)img->x, (int)img->y, img->surface->w, img->surface->h};
            SDL_BlitSurface(img->surface, NULL, atlas, &dst);

            ArchiveAssetData *asset = malloc(sizeof(ArchiveAssetData));
            asset->size = (vec2s){.x = (float)img->surface->w, .y = (float)img->surface->h};
            asset->positions = (vec2s){.x = (float)img->x, .y = (float)img->y};
            asset->atlas_number = page;
            asset->name = img->path;
            img->path = NULL;
            kv_push(ArchiveAssetData *, *out_assets, asset);
        }

        if (left == remaining)
        {
            fprintf(stderr, "Cooker: image '%s' (%dx%d) does not fit in a %ux%u atlas\n", pending[0]->path,
                    pending[0]->surface->w, pending[0]->surface->h, ATLAS_MAX_SIZE, ATLAS_MAX_SIZE);
            SDL_DestroySurface(atlas);
            ok = false;
            break;
        }
        remaining = left;

        if (enable_palette && manager)
            ApplyPaletteToSurface(atlas, manager);

        qoi_desc desc = {.width = w, .height = h, .channels = 4, .colorspace = QOI_SRGB};
        int32 qoi_size = 0; // qoi_encode requires an int*
        unsigned char *qoi_buf = qoi_encode(atlas->pixels, &desc, &qoi_size);
        SDL_DestroySurface(atlas);
        if (!qoi_buf)
        {
            fprintf(stderr, "Cooker: failed to encode atlas%u (%ux%u) to QOI\n", page, w, h);
            ok = false;
            break;
        }

        char *name = malloc(32);
        snprintf(name, 32, "atlas%u", page);

        ArchiveNode *node = malloc(sizeof(ArchiveNode));
        node->content = qoi_buf;
        node->content_size = (uint32)qoi_size;
        node->name = name;
        node->kind = ARCHIVE_KIND_IMAGE;

        CookedNodeEntry entry = {.node = node, .is_sdl_alloc = false};
        kv_push(CookedNodeEntry, ctx->nodes, entry);
        page++;
    }

    free(pending);
    *out_atlas_count = page;
    return ok;
}

static void CleanupCooker(CookerContext *ctx, asset_data_vec_t *assets)
{
    for (uint32 i = 0; i < kv_size(ctx->images); ++i)
    {
        PackedImage *img = &kv_A(ctx->images, i);
        SDL_DestroySurface(img->surface);
        free(img->path);
    }
    kv_destroy(ctx->images);

    for (uint32 i = 0; i < kv_size(ctx->nodes); ++i)
    {
        CookedNodeEntry *entry = &kv_A(ctx->nodes, i);
        if (entry->is_sdl_alloc)
            SDL_free(entry->node->content);
        else
            free(entry->node->content);
        free((void *)entry->node->name);
        free(entry->node);
    }
    kv_destroy(ctx->nodes);

    for (uint32 i = 0; i < kv_size(*assets); ++i)
    {
        ArchiveAssetData *asset = kv_A(*assets, i);
        free((void *)asset->name);
        free(asset);
    }
    kv_destroy(*assets);
}

bool Cooker(AppInfo *app_info, uint32 num_dirs, const char **dirs, const char *output_path)
{
    int32 version_num = 0; // ParseVersionToInt takes an int32*
    if (!ParseVersionToInt(app_info->version, &version_num))
    {
        fprintf(stderr, "Cooker: invalid version string '%s'\n", app_info->version ? app_info->version : "(null)");
        return false;
    }

    PaletteManager manager = {0};
    if (app_info->enable_palette)
    {
        InitLinearLut();
        manager = PaletteManagerCreate();
        PaletteParse(&manager, &app_info->palette);
    }

    CookerContext ctx;
    CLEAR(ctx, 0);
    kv_init(ctx.nodes);
    kv_init(ctx.images);

    asset_data_vec_t assets_data;
    kv_init(assets_data);

    for (uint32 i = 0; i < num_dirs && !ctx.has_error; ++i)
        DirWalk(dirs[i], CFileCallback, &ctx);

    uint32 atlas_count = 0;
    bool ok = !ctx.has_error && BuildAtlases(&ctx, &manager, app_info->enable_palette, &assets_data, &atlas_count);

    if (ok)
    {
        ArchiveHeader header;
        CLEAR(header, 0);
        header.magic = ARCHIVE_MAGIC;
        header.version = (uint32)version_num;
        header.assets_files = ctx.audio_files + atlas_count;
        header.data_files = ctx.data_files;
        header.script_files = ctx.script_files;

        uint32 total_nodes = (uint32)kv_size(ctx.nodes);
        ArchiveNode **node_ptrs = malloc(sizeof(ArchiveNode *) * (total_nodes + 1));
        for (uint32 i = 0; i < total_nodes; ++i)
            node_ptrs[i] = kv_A(ctx.nodes, i).node;

        ok = WriteArchive(output_path, &header, node_ptrs, total_nodes, assets_data.a, (uint32)kv_size(assets_data));
        if (!ok)
            fprintf(stderr, "Cooker: WriteArchive failed for '%s'\n", output_path);
        free(node_ptrs);
    }

    CleanupCooker(&ctx, &assets_data);

    if (app_info->enable_palette)
        PaletteManagerDestroy(&manager);

    return ok;
}