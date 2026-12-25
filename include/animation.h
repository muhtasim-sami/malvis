#ifndef ANIMATION_H
#define ANIMATION_H

#include "entity.h"

#define ANIM_MAX 256

typedef enum {
    ANIM_TWEEN = 0,   /* linear from->to over duration */
    ANIM_ORBIT,       /* circular path around center */
    ANIM_PULSE        /* 0→1→0 radius pulse over duration */
} AnimKind;

typedef struct {
    int      entity_id;
    AnimKind kind;
    double   t;         /* 0..1 progress */
    double   duration;  /* seconds */
    float    from_x, from_y;
    float    to_x, to_y;
    float    center_x, center_y;
    float    radius;
    float    base_radius;   /* original radius for PULSE */
    float    amplitude;     /* pulse amplitude */
    int      loop;
    int      active;
} Animation;

void anim_reset(void);
int  anim_start_tween(int entity_id, float from_x, float from_y,
                      float to_x, float to_y, double duration, int loop);
int  anim_start_orbit(int entity_id, float center_x, float center_y,
                      float radius, double duration, int loop);
int  anim_start_pulse(int entity_id, float base_radius, float amplitude,
                      double duration, int loop);

/* advance all active animations; pushes EVT_ANIM_DONE on completion
   for non-looping ones. Call once per frame with dt in seconds. */
void anim_update(Entity *entities, int entity_count, double dt);

int  anim_active_count(void);

#endif
