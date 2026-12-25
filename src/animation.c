#include "animation.h"
#include "event.h"
#include <string.h>
#include <math.h>

static Animation g_anims[ANIM_MAX];
static int       g_count = 0;

void anim_reset(void) { g_count = 0; }

static int alloc_slot(void) {
    if (g_count >= ANIM_MAX) return -1;
    return g_count++;
}

int anim_start_tween(int entity_id, float from_x, float from_y,
                     float to_x, float to_y, double duration, int loop) {
    if (duration <= 0.0) return -1;
    int s = alloc_slot();
    if (s < 0) return -1;
    Animation *a = &g_anims[s];
    memset(a, 0, sizeof(*a));
    a->entity_id = entity_id;
    a->kind      = ANIM_TWEEN;
    a->from_x    = from_x;
    a->from_y    = from_y;
    a->to_x      = to_x;
    a->to_y      = to_y;
    a->duration  = duration;
    a->loop      = loop;
    a->active    = 1;
    return s;
}

int anim_start_orbit(int entity_id, float center_x, float center_y,
                     float radius, double duration, int loop) {
    if (duration <= 0.0) return -1;
    int s = alloc_slot();
    if (s < 0) return -1;
    Animation *a = &g_anims[s];
    memset(a, 0, sizeof(*a));
    a->entity_id = entity_id;
    a->kind      = ANIM_ORBIT;
    a->center_x  = center_x;
    a->center_y  = center_y;
    a->radius    = radius;
    a->duration  = duration;
    a->loop      = loop;
    a->active    = 1;
    return s;
}

int anim_start_pulse(int entity_id, float base_radius, float amplitude,
                     double duration, int loop) {
    if (duration <= 0.0) return -1;
    int s = alloc_slot();
    if (s < 0) return -1;
    Animation *a = &g_anims[s];
    memset(a, 0, sizeof(*a));
    a->entity_id  = entity_id;
    a->kind       = ANIM_PULSE;
    a->base_radius = base_radius;
    a->amplitude  = amplitude;
    a->duration   = duration;
    a->loop       = loop;
    a->active     = 1;
    return s;
}

static Entity *find_entity(Entity *entities, int n, int id) {
    for (int i = 0; i < n; i++)
        if (entities[i].id == id) return &entities[i];
    return NULL;
}

static void apply(const Animation *a, Entity *e) {
    double t = a->t;
    switch (a->kind) {
    case ANIM_TWEEN:
        e->pos.x = a->from_x + (float)((a->to_x - a->from_x) * t);
        e->pos.y = a->from_y + (float)((a->to_y - a->from_y) * t);
        break;
    case ANIM_ORBIT: {
        double angle = t * 2.0 * 3.14159265358979323846;
        e->pos.x = a->center_x + (float)(cos(angle) * a->radius);
        e->pos.y = a->center_y + (float)(sin(angle) * a->radius);
        break;
    }
    case ANIM_PULSE: {
        /* smooth 0→1→0 using sine */
        double s = sin(t * 3.14159265358979323846);
        e->radius = a->base_radius + (float)(a->amplitude * s);
        e->size.x = e->radius;
        e->size.y = e->radius;
        break;
    }
    }
}

void anim_update(Entity *entities, int entity_count, double dt) {
    for (int i = 0; i < g_count; i++) {
        Animation *a = &g_anims[i];
        if (!a->active) continue;

        a->t += dt / a->duration;
        if (a->t >= 1.0) {
            if (a->loop) {
                a->t -= 1.0;
            } else {
                a->t = 1.0;
                a->active = 0;
                evt_push(EVT_ANIM_DONE, a->entity_id, -1, NULL);
            }
        }

        Entity *e = find_entity(entities, entity_count, a->entity_id);
        if (e) apply(a, e);
    }

    /* compact inactive slots */
    int write = 0;
    for (int i = 0; i < g_count; i++) {
        if (g_anims[i].active) {
            if (write != i) g_anims[write] = g_anims[i];
            write++;
        }
    }
    g_count = write;
}

int anim_active_count(void) { return g_count; }
