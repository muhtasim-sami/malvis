#include "collision.h"
#include <math.h>

int col_circle_circle(const Entity *a, const Entity *b, CollisionPair *out) {
    float dx = b->pos.x - a->pos.x;
    float dy = b->pos.y - a->pos.y;
    float r  = a->radius + b->radius;
    float d2 = dx*dx + dy*dy;
    if (d2 >= r*r) return 0;

    float d = sqrtf(d2);
    if (out) {
        out->a_id = a->id;
        out->b_id = b->id;
        out->penetration = r - d;
        if (d > 1e-6f) {
            out->contact.x = a->pos.x + dx * (a->radius / d);
            out->contact.y = a->pos.y + dy * (a->radius / d);
        } else {
            out->contact = a->pos;
        }
    }
    return 1;
}

int col_aabb_aabb(const Entity *a, const Entity *b, CollisionPair *out) {
    float ax0 = a->pos.x - a->size.x, ax1 = a->pos.x + a->size.x;
    float ay0 = a->pos.y - a->size.y, ay1 = a->pos.y + a->size.y;
    float bx0 = b->pos.x - b->size.x, bx1 = b->pos.x + b->size.x;
    float by0 = b->pos.y - b->size.y, by1 = b->pos.y + b->size.y;

    if (ax1 < bx0 || bx1 < ax0 || ay1 < by0 || by1 < ay0) return 0;

    if (out) {
        out->a_id = a->id;
        out->b_id = b->id;
        float ox = (ax1 < bx1 ? ax1 : bx1) - (ax0 > bx0 ? ax0 : bx0);
        float oy = (ay1 < by1 ? ay1 : by1) - (ay0 > by0 ? ay0 : by0);
        out->penetration = ox < oy ? ox : oy;
        out->contact.x = (ax0 + ax1 + bx0 + bx1) * 0.25f;
        out->contact.y = (ay0 + ay1 + by0 + by1) * 0.25f;
    }
    return 1;
}

static int col_pair(const Entity *a, const Entity *b, CollisionPair *out) {
    if (a->shape == SHAPE_CIRCLE && b->shape == SHAPE_CIRCLE)
        return col_circle_circle(a, b, out);
    return col_aabb_aabb(a, b, out);
}

int col_detect_all(const World *w, CollisionPair *out, int max_out) {
    int n = 0;
    for (int i = 0; i < w->count; i++) {
        if (!w->entities[i].alive) continue;
        for (int j = i + 1; j < w->count; j++) {
            if (!w->entities[j].alive) continue;
            if (n >= max_out) return n;
            if (col_pair(&w->entities[i], &w->entities[j], &out[n]))
                n++;
        }
    }
    return n;
}
