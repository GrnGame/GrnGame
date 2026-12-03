#include "vec2_module.h"
#include "../../../core/app/app.h"
#include "wren.h"
#include "grngame/bindings/wren/api/register.h"
#include "grngame/renderer/particule.h"

ParticleEmitter *wrenGetSlotParticleEmitter(WrenVM *vm, int32 slot)
{
    return (ParticleEmitter *)wrenGetSlotForeign(vm, slot);
}

void ParticleEmitter_Allocate(WrenVM *vm)
{
    int32 count = wrenGetSlotCount(vm);
    int32 capacity = 0;

    if (count >= 2)
    {
        capacity = (int32)wrenGetSlotDouble(vm, 1);
    }

    ParticleEmitter *e = (ParticleEmitter *)wrenSetSlotNewForeign(vm, 0, 0, sizeof(ParticleEmitter));
    *e = ParticleEmitterCreate(capacity);
}

void ParticleEmitter_Finalize(void *data)
{
    ParticleEmitterDestroy((ParticleEmitter *)data);
}

static void Emitter_GetPosition(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    SetSlotVec2(vm, e->position);
}

static void Emitter_SetPosition(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    vec2s *v = wrenGetSlotVec2(vm, 1);
    e->position = *v;
    SetSlotVec2(vm, e->position);
}

static void Emitter_GetLifetime(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->lifetime);
}

static void Emitter_SetLifetime(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->lifetime = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->lifetime);
}

static void Emitter_GetLifetimeVariation(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->lifetime_variation);
}

static void Emitter_SetLifetimeVariation(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->lifetime_variation = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->lifetime_variation);
}

static void Emitter_GetDirection(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->direction);
}

static void Emitter_SetDirection(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->direction = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->direction);
}

static void Emitter_GetSpread(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->spread);
}

static void Emitter_SetSpread(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->spread = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->spread);
}

static void Emitter_GetInitialVelocity(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->initial_velocity);
}

static void Emitter_SetInitialVelocity(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->initial_velocity = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->initial_velocity);
}

static void Emitter_GetVelocityVariation(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->velocity_variation);
}

static void Emitter_SetVelocityVariation(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->velocity_variation = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->velocity_variation);
}

static void Emitter_GetGravity(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->gravity);
}

static void Emitter_SetGravity(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->gravity = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->gravity);
}

static void Emitter_GetDamping(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->damping);
}

static void Emitter_SetDamping(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->damping = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->damping);
}

static void Emitter_GetTurbulence(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->turbulence);
}

static void Emitter_SetTurbulence(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->turbulence = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->turbulence);
}

static void Emitter_GetTurbulenceFreq(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->turbulence_freq);
}

static void Emitter_SetTurbulenceFreq(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->turbulence_freq = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->turbulence_freq);
}

static void Emitter_GetScaleStart(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->scale_start);
}

static void Emitter_SetScaleStart(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->scale_start = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->scale_start);
}

static void Emitter_GetScaleEnd(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->scale_end);
}

static void Emitter_SetScaleEnd(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->scale_end = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->scale_end);
}

static void Emitter_GetScaleAmountCurve(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->scale_amount_curve);
}

static void Emitter_SetScaleAmountCurve(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->scale_amount_curve = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->scale_amount_curve);
}

static void Emitter_GetColorStart(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->color_start);
}

static void Emitter_SetColorStart(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->color_start = (int32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->color_start);
}

static void Emitter_GetColorEnd(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->color_end);
}

static void Emitter_SetColorEnd(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->color_end = (int32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->color_end);
}

static void Emitter_GetAlphaStart(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->alpha_start);
}

static void Emitter_SetAlphaStart(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->alpha_start = (int32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->alpha_start);
}

static void Emitter_GetAlphaEnd(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->alpha_end);
}

static void Emitter_SetAlphaEnd(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->alpha_end = (int32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->alpha_end);
}

static void Emitter_GetSpawnRadius(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->spawn_radius);
}

static void Emitter_SetSpawnRadius(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->spawn_radius = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->spawn_radius);
}

static void Emitter_GetSpawnRectW(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->spawn_rect_w);
}

static void Emitter_SetSpawnRectW(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->spawn_rect_w = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->spawn_rect_w);
}

static void Emitter_GetSpawnRectH(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->spawn_rect_h);
}

static void Emitter_SetSpawnRectH(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->spawn_rect_h = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->spawn_rect_h);
}

static void Emitter_GetExplosiveness(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->explosiveness);
}

static void Emitter_SetExplosiveness(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->explosiveness = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->explosiveness);
}

static void Emitter_GetEmitCycleTime(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->emit_cycle_time);
}

static void Emitter_SetEmitCycleTime(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->emit_cycle_time = (float32)wrenGetSlotDouble(vm, 1);
    wrenSetSlotDouble(vm, 0, (float64)e->emit_cycle_time);
}

static void Emitter_GetLocalCoords(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotBool(vm, 0, e->local_coords);
}

static void Emitter_SetLocalCoords(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->local_coords = wrenGetSlotBool(vm, 1);
    wrenSetSlotBool(vm, 0, e->local_coords);
}

static void Emitter_GetOneShot(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotBool(vm, 0, e->one_shot);
}

static void Emitter_SetOneShot(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    e->one_shot = wrenGetSlotBool(vm, 1);
    wrenSetSlotBool(vm, 0, e->one_shot);
}

static void Emitter_GetAliveCount(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->alive_count);
}

static void Emitter_GetCapacity(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotDouble(vm, 0, (float64)e->capacity);
}

static void Emitter_GetOneShotDone(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    wrenSetSlotBool(vm, 0, e->one_shot_done);
}

static void Emitter_Clear(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    for (int32 i = 0; i < e->capacity; i++)
    {
        e->particles[i].lifetime = 0.0f;
    }
    e->alive_count = 0;
    e->emit_accumulator = 0.0f;
}

static void Emitter_Restart(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    for (int32 i = 0; i < e->capacity; i++)
    {
        e->particles[i].lifetime = 0.0f;
    }
    e->alive_count = 0;
    e->emit_accumulator = 0.0f;
    e->one_shot_done = false;
}

static void Emitter_Update(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    UpdateEmitter(e, (float32)wrenGetSlotDouble(vm, 1));
}

static void Emitter_Render(WrenVM *vm)
{
    ParticleEmitter *e = wrenGetSlotParticleEmitter(vm, 0);
    RenderEmitter(e);
}

void RegisterEmitterModule()
{
    const char *mod = "std/wren/renderer/emitter";
    const char *cls = "Emitter";

    RegisterClass_(mod, cls, ParticleEmitter_Allocate, ParticleEmitter_Finalize);

    RegisterMethod(mod, cls, false, "position", Emitter_GetPosition);
    RegisterMethod(mod, cls, false, "position=(_)", Emitter_SetPosition);
    RegisterMethod(mod, cls, false, "lifetime", Emitter_GetLifetime);
    RegisterMethod(mod, cls, false, "lifetime=(_)", Emitter_SetLifetime);
    RegisterMethod(mod, cls, false, "lifetime_variation", Emitter_GetLifetimeVariation);
    RegisterMethod(mod, cls, false, "lifetime_variation=(_)", Emitter_SetLifetimeVariation);
    RegisterMethod(mod, cls, false, "direction", Emitter_GetDirection);
    RegisterMethod(mod, cls, false, "direction=(_)", Emitter_SetDirection);
    RegisterMethod(mod, cls, false, "spread", Emitter_GetSpread);
    RegisterMethod(mod, cls, false, "spread=(_)", Emitter_SetSpread);
    RegisterMethod(mod, cls, false, "initial_velocity", Emitter_GetInitialVelocity);
    RegisterMethod(mod, cls, false, "initial_velocity=(_)", Emitter_SetInitialVelocity);
    RegisterMethod(mod, cls, false, "velocity_variation", Emitter_GetVelocityVariation);
    RegisterMethod(mod, cls, false, "velocity_variation=(_)", Emitter_SetVelocityVariation);
    RegisterMethod(mod, cls, false, "gravity", Emitter_GetGravity);
    RegisterMethod(mod, cls, false, "gravity=(_)", Emitter_SetGravity);
    RegisterMethod(mod, cls, false, "damping", Emitter_GetDamping);
    RegisterMethod(mod, cls, false, "damping=(_)", Emitter_SetDamping);
    RegisterMethod(mod, cls, false, "turbulence", Emitter_GetTurbulence);
    RegisterMethod(mod, cls, false, "turbulence=(_)", Emitter_SetTurbulence);
    RegisterMethod(mod, cls, false, "turbulence_freq", Emitter_GetTurbulenceFreq);
    RegisterMethod(mod, cls, false, "turbulence_freq=(_)", Emitter_SetTurbulenceFreq);
    RegisterMethod(mod, cls, false, "scale_start", Emitter_GetScaleStart);
    RegisterMethod(mod, cls, false, "scale_start=(_)", Emitter_SetScaleStart);
    RegisterMethod(mod, cls, false, "scale_end", Emitter_GetScaleEnd);
    RegisterMethod(mod, cls, false, "scale_end=(_)", Emitter_SetScaleEnd);
    RegisterMethod(mod, cls, false, "scale_amount_curve", Emitter_GetScaleAmountCurve);
    RegisterMethod(mod, cls, false, "scale_amount_curve=(_)", Emitter_SetScaleAmountCurve);
    RegisterMethod(mod, cls, false, "color_start", Emitter_GetColorStart);
    RegisterMethod(mod, cls, false, "color_start=(_)", Emitter_SetColorStart);
    RegisterMethod(mod, cls, false, "color_end", Emitter_GetColorEnd);
    RegisterMethod(mod, cls, false, "color_end=(_)", Emitter_SetColorEnd);
    RegisterMethod(mod, cls, false, "alpha_start", Emitter_GetAlphaStart);
    RegisterMethod(mod, cls, false, "alpha_start=(_)", Emitter_SetAlphaStart);
    RegisterMethod(mod, cls, false, "alpha_end", Emitter_GetAlphaEnd);
    RegisterMethod(mod, cls, false, "alpha_end=(_)", Emitter_SetAlphaEnd);
    RegisterMethod(mod, cls, false, "spawn_radius", Emitter_GetSpawnRadius);
    RegisterMethod(mod, cls, false, "spawn_radius=(_)", Emitter_SetSpawnRadius);
    RegisterMethod(mod, cls, false, "spawn_rect_w", Emitter_GetSpawnRectW);
    RegisterMethod(mod, cls, false, "spawn_rect_w=(_)", Emitter_SetSpawnRectW);
    RegisterMethod(mod, cls, false, "spawn_rect_h", Emitter_GetSpawnRectH);
    RegisterMethod(mod, cls, false, "spawn_rect_h=(_)", Emitter_SetSpawnRectH);
    RegisterMethod(mod, cls, false, "explosiveness", Emitter_GetExplosiveness);
    RegisterMethod(mod, cls, false, "explosiveness=(_)", Emitter_SetExplosiveness);
    RegisterMethod(mod, cls, false, "emit_cycle_time", Emitter_GetEmitCycleTime);
    RegisterMethod(mod, cls, false, "emit_cycle_time=(_)", Emitter_SetEmitCycleTime);
    RegisterMethod(mod, cls, false, "local_coords", Emitter_GetLocalCoords);
    RegisterMethod(mod, cls, false, "local_coords=(_)", Emitter_SetLocalCoords);
    RegisterMethod(mod, cls, false, "one_shot", Emitter_GetOneShot);
    RegisterMethod(mod, cls, false, "one_shot=(_)", Emitter_SetOneShot);

    RegisterMethod(mod, cls, false, "alive_count", Emitter_GetAliveCount);
    RegisterMethod(mod, cls, false, "capacity", Emitter_GetCapacity);
    RegisterMethod(mod, cls, false, "one_shot_done", Emitter_GetOneShotDone);

    RegisterMethod(mod, cls, false, "clear()", Emitter_Clear);
    RegisterMethod(mod, cls, false, "restart()", Emitter_Restart);
    RegisterMethod(mod, cls, false, "update(_)", Emitter_Update);
    RegisterMethod(mod, cls, false, "render()", Emitter_Render);
}