#include "collision.h"
#include <stdio.h>
#include <assert.h>

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { printf("FAIL: %s\n", msg); failures++; } \
    else         { printf("ok  : %s\n", msg); } \
} while (0)

static Entity mk(int id, float x, float y, float r) {
    Entity e; entity_init(&e, id, x, y);
    e.radius = r; e.size.x = r; e.size.y = r;
    return e;
}

int main(void) {
    CollisionPair p;

    Entity a = mk(0, 0.0f, 0.0f, 0.1f);
    Entity b = mk(1, 0.15f, 0.0f, 0.1f);
    CHECK(col_circle_circle(&a, &b, &p) == 1, "circles overlap");
    CHECK(p.a_id == 0 && p.b_id == 1, "ids recorded");
    CHECK(p.penetration > 0.0f && p.penetration < 0.06f, "penetration sane");

    Entity c = mk(2, 1.0f, 0.0f, 0.1f);
    CHECK(col_circle_circle(&a, &c, &p) == 0, "circles far apart");

    Entity d = mk(3, 0.2f, 0.0f, 0.1f);
    CHECK(col_circle_circle(&a, &d, &p) == 0, "circles touching exactly (no overlap)");

    Entity r1 = mk(4, 0.0f, 0.0f, 0.1f); r1.shape = SHAPE_RECT;
    Entity r2 = mk(5, 0.1f, 0.0f, 0.1f); r2.shape = SHAPE_RECT;
    CHECK(col_aabb_aabb(&r1, &r2, &p) == 1, "AABBs overlap");

    Entity r3 = mk(6, 0.5f, 0.0f, 0.1f); r3.shape = SHAPE_RECT;
    CHECK(col_aabb_aabb(&r1, &r3, &p) == 0, "AABBs far apart");

    World w; world_init(&w);
    world_spawn(&w, 0.0f, 0.0f, 0.1f);
    world_spawn(&w, 0.1f, 0.0f, 0.1f);
    world_spawn(&w, 1.0f, 1.0f, 0.1f);
    CollisionPair out[8];
    int n = col_detect_all(&w, out, 8);
    CHECK(n == 1, "detect_all finds exactly one pair");
    CHECK(out[0].a_id == 0 && out[0].b_id == 1, "correct pair reported");

    if (failures) { printf("\n%d failures\n", failures); return 1; }
    printf("\nall collision tests passed\n");
    return 0;
}
