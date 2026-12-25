#include "animation.h"
#include "event.h"
#include <stdio.h>
#include <math.h>
#include <string.h>

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { printf("FAIL: %s\n", msg); failures++; } \
    else         { printf("ok  : %s\n", msg); } \
} while (0)

#define EPS 1e-3f

static Entity g_entities[4];
static int g_count = 0;

static void reset_entities(void) {
    g_count = 0;
    entity_init(&g_entities[g_count], g_count, 0.0f, 0.0f); g_count++;
    entity_init(&g_entities[g_count], g_count, 1.0f, 0.0f); g_count++;
    entity_init(&g_entities[g_count], g_count, 0.0f, 1.0f); g_count++;
}

static int g_anim_done = 0;
static int g_anim_done_entity = -1;
static void on_anim_done(const Event *e) {
    g_anim_done++;
    g_anim_done_entity = e->entity_a;
}

int main(void) {
    /* --- tween: linear interpolation over time --- */
    anim_reset();
    evt_reset_handlers();
    evt_queue_reset();
    reset_entities();

    anim_start_tween(0, 0.0f, 0.0f, 10.0f, 0.0f, 1.0, 0);
    CHECK(anim_active_count() == 1, "one animation active after start");

    anim_update(g_entities, g_count, 0.5);
    CHECK(fabsf(g_entities[0].pos.x - 5.0f) < EPS, "tween midpoint x==5");

    anim_update(g_entities, g_count, 0.5);
    CHECK(fabsf(g_entities[0].pos.x - 10.0f) < EPS, "tween end x==10");
    CHECK(anim_active_count() == 0, "non-looping tween deactivated");

    /* --- tween completion pushes EVT_ANIM_DONE --- */
    evt_register(EVT_ANIM_DONE, on_anim_done);
    evt_dispatch_all();
    CHECK(g_anim_done == 1, "EVT_ANIM_DONE fired once");
    CHECK(g_anim_done_entity == 0, "EVT_ANIM_DONE carries entity id");

    /* --- orbit: position traces circle of given radius --- */
    anim_reset();
    evt_reset_handlers();
    evt_queue_reset();
    reset_entities();

    anim_start_orbit(1, 0.0f, 0.0f, 5.0f, 2.0, 1);
    anim_update(g_entities, g_count, 0.5);   /* t=0.25 → angle=π/2 */
    CHECK(fabsf(g_entities[1].pos.x) < EPS, "orbit at t=0.25 x≈0");
    CHECK(fabsf(g_entities[1].pos.y - 5.0f) < EPS, "orbit at t=0.25 y≈5");

    anim_update(g_entities, g_count, 0.5);   /* t=0.5 → angle=π */
    CHECK(fabsf(g_entities[1].pos.x + 5.0f) < EPS, "orbit at t=0.5 x≈-5");
    CHECK(fabsf(g_entities[1].pos.y) < EPS, "orbit at t=0.5 y≈0");
    CHECK(anim_active_count() == 1, "looping orbit stays active");

    /* --- pulse: radius rises and falls, returns to base at end --- */
    anim_reset();
    evt_reset_handlers();
    evt_queue_reset();
    reset_entities();

    float base = 1.0f, amp = 0.5f;
    anim_start_pulse(2, base, amp, 1.0, 0);
    anim_update(g_entities, g_count, 0.5);   /* t=0.5 → sin(π/2)=1 → peak */
    CHECK(fabsf(g_entities[2].radius - (base + amp)) < EPS,
          "pulse peak radius = base + amp");
    anim_update(g_entities, g_count, 0.5);   /* t=1.0 → sin(π)=0 → base */
    CHECK(fabsf(g_entities[2].radius - base) < EPS,
          "pulse ends at base radius");
    CHECK(anim_active_count() == 0, "non-looping pulse deactivated");

    /* --- missing entity id is safe (no crash, no write) --- */
    anim_reset();
    anim_start_tween(999, 0.0f, 0.0f, 5.0f, 0.0f, 1.0, 0);
    anim_update(g_entities, g_count, 0.5);
    CHECK(1, "missing entity id does not crash");

    /* --- capacity guard --- */
    anim_reset();
    int started = 0;
    for (int i = 0; i < ANIM_MAX + 10; i++)
        started += (anim_start_tween(0, 0, 0, 1, 1, 1.0, 0) >= 0);
    CHECK(started == ANIM_MAX, "animation slots cap at ANIM_MAX");

    if (failures) { printf("\n%d failures\n", failures); return 1; }
    printf("\nall animation tests passed\n");
    return 0;
}


