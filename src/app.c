#include "loader.h"
#include "app.h"
#include "collision.h"
#include "event.h"
#include "animation.h"
#include "render.h"
#include <stdlib.h>
#include <time.h>

static World g_world;

static double rand01(void) {
    return (double)rand() / (double)RAND_MAX;
}

static void spawn_random_entity(void) {
    float x = (float)(rand01() * 1.6 - 0.8);
    float y = (float)(rand01() * 1.6 - 0.8);
    float r = 0.04f + (float)rand01() * 0.03f;
    int id = world_spawn(&g_world, x, y, r);
    if (id < 0) return;

    Entity *e = &g_world.entities[id];
    e->vel.x = (float)(rand01() * 0.6 - 0.3);
    e->vel.y = (float)(rand01() * 0.6 - 0.3);
    e->color = (rand() % 3 == 0) ? 0xFFAA00 : 0x00AAFF;
    e->type  = (rand() % 3 == 0) ? TYPE_MALICIOUS : TYPE_BENIGN;

    evt_push(EVT_SPAWN, id, -1, NULL);
    anim_start_orbit(id, 0.0f, 0.0f, 0.3f + (float)rand01() * 0.4f,
                     3.0 + rand01() * 4.0, 1);
}

static void on_collision(const Event *e) {
    int a = e->entity_a, b = e->entity_b;
    if (a >= 0 && a < g_world.count) {
        g_world.entities[a].color = 0xFF3355;
        anim_start_pulse(a, g_world.entities[a].radius, 0.04f, 0.4, 0);
    }
    if (b >= 0 && b < g_world.count) {
        g_world.entities[b].color = 0xFF3355;
        anim_start_pulse(b, g_world.entities[b].radius, 0.04f, 0.4, 0);
    }
    render_log_event(e);
}

void app_init(void) {
    srand((unsigned)time(NULL));
    world_init(&g_world);
    anim_reset();
    evt_queue_reset();
    evt_reset_handlers();
    evt_register(EVT_COLLISION, on_collision);
    // for (int i = 0; i < 12; i++) spawn_random_entity();
    
    SampleTable table;
    if (loader_read_csv("assets/config/samples.csv", &table) > 0) {
        loader_spawn_world(&table, &g_world);
    } else {
        /* fallback: still show something if CSV missing */
        for (int i = 0; i < 12; i++) spawn_random_entity();
    }
}

World *app_world(void) { return &g_world; }

void app_update(double dt) {
    /* 1. advance animations (may push EVT_ANIM_DONE) */
    anim_update(g_world.entities, g_world.count, dt);

    /* 2. integrate positions */
    world_integrate(&g_world, (float)dt);

    /* 3. wall bounce so entities stay visible */
    for (int i = 0; i < g_world.count; i++) {
        Entity *e = &g_world.entities[i];
        if (e->pos.x < -1.0f + e->radius) { e->pos.x = -1.0f + e->radius; e->vel.x *= -1; }
        if (e->pos.x >  1.0f - e->radius) { e->pos.x =  1.0f - e->radius; e->vel.x *= -1; }
        if (e->pos.y < -1.0f + e->radius) { e->pos.y = -1.0f + e->radius; e->vel.y *= -1; }
        if (e->pos.y >  1.0f - e->radius) { e->pos.y =  1.0f - e->radius; e->vel.y *= -1; }
    }

    /* 4. collision detection → push events */
    CollisionPair pairs[64];
    int np = col_detect_all(&g_world, pairs, 64);
    for (int i = 0; i < np; i++) {
        evt_push(EVT_COLLISION, pairs[i].a_id, pairs[i].b_id, NULL);
    }

    /* 5. dispatch events to handlers */
    evt_dispatch_all();

    /* 6. cull dead */
    world_cull(&g_world);
}

void app_handle_key(unsigned char key) {
    if (key == 'l' || key == 'L')
        render_set_log_visible(!render_log_visible());
    else if (key == 'r' || key == 'R')
        app_init();
    else if (key == 'q' || key == 'Q' || key == 27)
        exit(0);
}
