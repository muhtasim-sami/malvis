#include "world.h"

void world_init(World *w) {
    w->count = 0;
}

int world_spawn(World *w, float x, float y, float radius) {
    if (w->count >= WORLD_MAX) return -1;
    int id = w->count;
    Entity *e = &w->entities[id];
    entity_init(e, id, x, y);
    e->radius = radius;
    e->size.x = radius;
    e->size.y = radius;
    w->count++;
    return id;
}

void world_cull(World *w) {
    int write = 0;
    for (int i = 0; i < w->count; i++) {
        if (w->entities[i].alive) {
            if (write != i) {
                w->entities[write] = w->entities[i];
                w->entities[write].id = write;
            }
            write++;
        }
    }
    w->count = write;
}

void world_integrate(World *w, float dt) {
    for (int i = 0; i < w->count; i++)
        entity_integrate(&w->entities[i], dt);
}
