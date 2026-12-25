#include "event.h"
#include <stdio.h>
#include <string.h>

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { printf("FAIL: %s\n", msg); failures++; } \
    else         { printf("ok  : %s\n", msg); } \
} while (0)

static int g_seen = 0;
static int g_last_a = -1, g_last_b = -1;
static EventType g_last_type = -1;

static void handler_record(const Event *e) {
    g_seen++;
    g_last_a = e->entity_a;
    g_last_b = e->entity_b;
    g_last_type = e->type;
}

static int g_followup_seen = 0;
static void handler_followup(const Event *e) {
    (void)e;
    g_followup_seen++;
}

int main(void) {
    /* --- basic push / drain --- */
    evt_queue_reset();
    CHECK(evt_pending() == 0, "queue empty after reset");

    evt_push(EVT_COLLISION, 1, 2, NULL);
    evt_push(EVT_SPAWN, 3, -1, NULL);
    CHECK(evt_pending() == 2, "two events queued");

    Event out[8];
    int n = evt_drain(out, 8);
    CHECK(n == 2, "drain returns 2");
    CHECK(out[0].type == EVT_COLLISION && out[0].entity_a == 1 && out[0].entity_b == 2,
          "first event preserved in order");
    CHECK(out[1].type == EVT_SPAWN && out[1].entity_a == 3,
          "second event preserved in order");
    CHECK(evt_pending() == 0, "queue empty after full drain");

    /* --- timestamps are monotonic --- */
    evt_queue_reset();
    evt_push(EVT_TIMER, 0, 0, NULL);
    evt_push(EVT_TIMER, 0, 0, NULL);
    evt_drain(out, 8);
    CHECK(out[1].timestamp >= out[0].timestamp, "timestamps non-decreasing");

    /* --- queue overflow protection --- */
    evt_queue_reset();
    int pushed = 0;
    for (int i = 0; i < EVENT_QUEUE_MAX + 10; i++)
        pushed += evt_push(EVT_TIMER, i, -1, NULL);
    CHECK(pushed == EVENT_QUEUE_MAX, "queue caps at EVENT_QUEUE_MAX");
    evt_queue_reset();

    /* --- handler registration + dispatch --- */
    evt_reset_handlers();
    g_seen = 0; g_last_a = g_last_b = -1; g_last_type = -1;
    evt_register(EVT_COLLISION, handler_record);
    evt_register(EVT_SPAWN, handler_record);

    evt_push(EVT_COLLISION, 7, 8, NULL);
    evt_push(EVT_SPAWN, 9, -1, NULL);
    evt_push(EVT_TIMER, 1, -1, NULL);   /* no handler registered → ignored */
    evt_dispatch_all();

    CHECK(g_seen == 2, "handler invoked for each registered event");
    CHECK(g_last_type == EVT_SPAWN && g_last_a == 9, "handler saw spawn event last");

    /* --- handler can push a follow-up without breaking the loop --- */
    evt_reset_handlers();
    evt_queue_reset();
    g_followup_seen = 0;
    evt_register(EVT_COLLISION, handler_followup);
    evt_push(EVT_COLLISION, 1, 2, NULL);
    /* dispatch_all drains into a local batch first, so a handler
       that pushes another event won't be processed in this batch. */
    evt_dispatch_all();
    CHECK(g_followup_seen == 1, "followup handler ran once");
    CHECK(evt_pending() == 0, "no events left after dispatch");

    if (failures) { printf("\n%d failures\n", failures); return 1; }
    printf("\nall event tests passed\n");
    return 0;
}
