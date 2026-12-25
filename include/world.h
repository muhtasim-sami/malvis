#ifndef WORLD_H
#define WORLD_H

#include "entity.h"

#define WORLD_MAX 256

typedef struct {
    Entity entities[WORLD_MAX];
    int    count;
} World;

void  world_init(World *w);
int   world_spawn(World *w, float x, float y, float radius);
void  world_cull(World *w);
void  world_integrate(World *w, float dt);

#endif
