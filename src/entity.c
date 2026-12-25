#include "entity.h"

void entity_init(Entity *e, int id, float x, float y) {
    e->id     = id;
    e->pos.x  = x;
    e->pos.y  = y;
    e->vel.x  = 0.0f;
    e->vel.y  = 0.0f;
    e->radius = 0.05f;
    e->size.x = 0.05f;
    e->size.y = 0.05f;
    e->shape  = SHAPE_CIRCLE;
    e->type   = TYPE_BENIGN;
    e->color  = 0x00AAFF;
    e->alive  = 1;
}

void entity_integrate(Entity *e, float dt) {
    e->pos.x += e->vel.x * dt;
    e->pos.y += e->vel.y * dt;
}
