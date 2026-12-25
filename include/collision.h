#ifndef COLLISION_H
#define COLLISION_H

#include "world.h"

typedef struct {
    int  a_id;
    int  b_id;
    Vec2 contact;
    float penetration;
} CollisionPair;

/* narrowphase: 1 if colliding, 0 otherwise */
int col_circle_circle(const Entity *a, const Entity *b, CollisionPair *out);
int col_aabb_aabb(const Entity *a, const Entity *b, CollisionPair *out);

/* broadphase+narrowphase: fills out[] up to max_out, returns number found */
int col_detect_all(const World *w, CollisionPair *out, int max_out);

#endif

