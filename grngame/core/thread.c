#include "thread.h"
#include "grngame/core/app.h"
#include "grngame/dev/logging.h"
#include <SDL3/SDL.h>
#include <stdlib.h>

#ifndef NO_THREADS_WASM
static int32 ThreadPoolWorker(void *user_data)
{
#ifdef GRNGAME_DESKTOP
    haclog_thread_context_init();
#endif
    ThreadManager *manager = (ThreadManager *)user_data;
    while (1)
    {
        LOCK_MUTEX(manager->mutex);
        while (manager->job_queue_head == NULL && !manager->shutdown)
        {
            SDL_WaitCondition(manager->queue_cond, manager->mutex);
        }
        if (manager->shutdown && manager->job_queue_head == NULL)
        {
            UNLOCK_MUTEX(manager->mutex);
            break;
        }

        ThreadJobNode *job = manager->job_queue_head;
        if (job != NULL)
        {
            manager->job_queue_head = job->next;
            if (manager->job_queue_head == NULL)
            {
                manager->job_queue_tail = NULL;
            }
        }

        UNLOCK_MUTEX(manager->mutex);
        if (job != NULL)
        {
            job->func(job->data);
            free(job);
            LOCK_MUTEX(manager->mutex);
            manager->pending_jobs--;
            if (manager->pending_jobs == 0)
            {
                SDL_BroadcastCondition(manager->wait_cond);
            }

            UNLOCK_MUTEX(manager->mutex);
        }
    }
#ifdef GRNGAME_DESKTOP
    haclog_thread_context_cleanup();
#endif

    return 0;
}
#endif

COLD void ThreadManagerCreate(void)
{
#ifdef NO_THREADS_WASM
    g_app.thread_manager = (ThreadManager){0};
    LOG_DEBUG("Thread pool disabled");
    return;
#else
    int32 num_threads = SDL_GetNumLogicalCPUCores();

    if (num_threads < 1)
        num_threads = 1;

    ThreadManager manager = {0};

    manager.mutex = SDL_CreateMutex();
    manager.queue_cond = SDL_CreateCondition();
    manager.wait_cond = SDL_CreateCondition();
    manager.shutdown = false;
    manager.num_workers = num_threads;

    manager.workers = malloc(sizeof(SDL_Thread *) * num_threads);

    g_app.thread_manager = manager;

    for (int32 i = 0; i < num_threads; i++)
    {

        g_app.thread_manager.workers[i] = SDL_CreateThread(ThreadPoolWorker, "", &g_app.thread_manager);

        if (!g_app.thread_manager.workers[i])
        {
            LOG_ERROR("Failed to create thread %d: %s", i, SDL_GetError());
        }
    }

    LOG_DEBUG("Pool created with %d threads", num_threads);
#endif
}

COLD void ThreadManagerDestroy(ThreadManager *manager)
{
#ifdef NO_THREADS_WASM
    (void)manager;
    return;
#else
    if (!manager || !manager->workers)
        return;

    LOCK_MUTEX(manager->mutex);
    manager->shutdown = true;
    SDL_BroadcastCondition(manager->queue_cond);
    UNLOCK_MUTEX(manager->mutex);

    for (int32 i = 0; i < manager->num_workers; i++)
    {
        if (manager->workers[i])
        {
            SDL_WaitThread(manager->workers[i], NULL);
        }
    }

    free(manager->workers);
    manager->workers = NULL;

    ThreadJobNode *current = manager->job_queue_head;
    while (current != NULL)
    {
        ThreadJobNode *next = current->next;
        free(current);
        current = next;
    }

    manager->job_queue_head = NULL;
    manager->job_queue_tail = NULL;

    SDL_DestroyCondition(manager->wait_cond);
    SDL_DestroyCondition(manager->queue_cond);
    SDL_DestroyMutex(manager->mutex);
#endif
}

void ThreadManagerPush(ThreadJobFunc func, void *data)
{
#ifdef NO_THREADS_WASM
    func(data);
#else
    ThreadManager *manager = &g_app.thread_manager;

    ThreadJobNode *job = malloc(sizeof(ThreadJobNode));

    job->func = func;
    job->data = data;
    job->next = NULL;

    LOCK_MUTEX(manager->mutex);

    manager->pending_jobs++;

    if (manager->job_queue_tail == NULL)
    {
        manager->job_queue_head = job;
        manager->job_queue_tail = job;
    }
    else
    {
        manager->job_queue_tail->next = job;
        manager->job_queue_tail = job;
    }

    SDL_SignalCondition(manager->queue_cond);

    UNLOCK_MUTEX(manager->mutex);
#endif
}

void ThreadManagerWait(void)
{
#ifdef NO_THREADS_WASM
    return;
#else
    ThreadManager *manager = &g_app.thread_manager;

    LOCK_MUTEX(manager->mutex);

    while (manager->pending_jobs > 0)
    {
        SDL_WaitCondition(manager->wait_cond, manager->mutex);
    }

    UNLOCK_MUTEX(manager->mutex);
#endif
}

Mutex *MutexCreate(void)
{
#ifdef NO_THREADS_WASM
    (void)m;
#else
    Mutex *m = SDL_CreateMutex();
    if (UNLIKELY(m == NULL))
        LOG_ERROR("Failed to create mutex: %s", SDL_GetError());
    return m;
#endif
}

void MutexDestroy(Mutex *m)
{
#ifdef NO_THREADS_WASM
    (void)m;
#else
    SDL_DestroyMutex(m);
#endif
}
