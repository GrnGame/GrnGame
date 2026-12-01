#include "app_loop.h"
#include "app.h"
#include "app_cleanup.h"
#include "grngame/bindings/api/callback.h"
#include "grngame/core/window.h"
#include "grngame/data/save.h"
#include "grngame/dev/hotreload.h"
#include "grngame/dev/logging.h"
#include "grngame/input/poll_events.h"
#include "grngame/math/types.h"
#include "grngame/renderer/texture.h"
#include "grngame/utils/attributes.h"
#include "grngame/utils/clear.h"
#include "grngame/utils/time.h"

#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>
#include <stdbool.h>

#ifdef GRNGAME_WASM
#include "grngame/web/web.h"
#endif

// should never be superior to 1.0 because who create a game with less than 30 fps ???
#define MAX_FIXED_STEPS_PER_FRAME 2.0

static bool s_is_running = false;
static float64 s_fixed_accumulator = 0.0;

static void StopLoopIfRequested(void)
{
    if (UNLIKELY(g_app.request_stop && s_is_running))
    {
        LOG_INFO("Engine stopping");
        s_is_running = false;
        CleanupAppResources();
    }
}

static HOT void UpdateFixedTimestep(void)
{
    const float64 fixed_dt = (float64)FIXED_DT;
    if (UNLIKELY(fixed_dt <= 0.0))
        return;

    float64 frame_dt = (float64)g_app.info.dt;
    const float64 max_frame_dt = fixed_dt * MAX_FIXED_STEPS_PER_FRAME;
    if (UNLIKELY(frame_dt > max_frame_dt))
        frame_dt = max_frame_dt;

    s_fixed_accumulator += frame_dt;

    while (s_fixed_accumulator >= fixed_dt)
    {
        CallOnFixedUpdate(FIXED_DT);
        s_fixed_accumulator -= fixed_dt;
    }
}

static HOT void RenderFrame(void)
{
    if (g_app.info.window_occlusion_culled)
        return;

    RendererClear(&g_app.renderer);
    CallOnRender();
    ApplyBlackStripes();
    RendererPresent(&g_app.renderer);
}

static void UpdateEngineTime(const float64 frame_start_time)
{
    float64 frame_elapsed_time = TimeNow() - frame_start_time;
    const float64 target_frame_time = 1.0 / (float64)g_app.info.fps;
    if (frame_elapsed_time < target_frame_time)
    {
        // no save system on wasm
#ifndef GRNGAME_WASM
        const float64 remaining_time = target_frame_time - frame_elapsed_time;
        SaveUpdate(remaining_time);
        frame_elapsed_time = TimeNow() - frame_start_time;
#endif

        if (frame_elapsed_time < target_frame_time)
        {
            const float64 delay_sec = target_frame_time - frame_elapsed_time;
            SDL_Delay((uint32)(delay_sec * 1000.0));
        }
    }

    g_app.info.dt = (float32)(TimeNow() - frame_start_time);
}

static HOT void MainLoopIteration(void *arg)
{
    (void)arg;

    if (!s_is_running)
        return;

    float64 frame_start_time = TimeNow();

    ProcessHotreloadQueue();
    PollEvents();

    UpdateFixedTimestep();
    CallOnUpdate(g_app.info.dt);

    RenderFrame();
    ClearAll();

    g_app.info.frame_count++;
    UpdateEngineTime(frame_start_time);

    StopLoopIfRequested();
}

static COLD void InitializeLoopState(void)
{
    s_is_running = true;
    s_fixed_accumulator = 0.0;
    g_app.info.frame_count = 0;
}

void MainLoop(void)
{
    InitializeLoopState();
    SDL_ShowWindow(g_app.window);

#ifdef GRNGAME_WASM
    WEB_LOOP(MainLoopIteration);
#else
    while (LIKELY(s_is_running))
    {
        MainLoopIteration(NULL);
    }
#endif
}