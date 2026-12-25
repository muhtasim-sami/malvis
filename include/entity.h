#ifndef ENTITY_H
#define ENTITY_H

typedef struct {
    float x, y;
} Vec2;

typedef enum {
    SHAPE_CIRCLE = 0,
    SHAPE_RECT   = 1
} ShapeKind;

typedef enum {
    TYPE_BENIGN   = 0,
    TYPE_MALICIOUS = 1
} EntityType;

typedef struct {
    int       id;
    Vec2      pos;
    Vec2      vel;
    float     radius;   /* used when shape == SHAPE_CIRCLE */
    Vec2      size;     /* half-extents when shape == SHAPE_RECT */
    ShapeKind shape;
    EntityType type;
    unsigned  color;    /* 0xRRGGBB */
    int       alive;
} Entity;

void entity_init(Entity *e, int id, float x, float y);
void entity_integrate(Entity *e, float dt);

#endif
