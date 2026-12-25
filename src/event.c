#include "event.h"
#include <string.h>
#include <time.h>

static Event       g_queue[EVENT_QUEUE_MAX];
static int         g_q_head = 0;
static int         g_q_tail = 0;
static int         g_q_count = 0;

static EventHandler g_handlers[EVT_TYPE_COUNT][EVENT_HANDLER_MAX];
static int          g_handler_count[EVT_TYPE_COUNT];

double evt_now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

void evt_queue_reset(void) {
    g_q_head = g_q_tail = g_q_count = 0;
}

int evt_push(EventType type, int a, int b, void *payload) {
    if (g_q_count >= EVENT_QUEUE_MAX) return 0;
    Event *e = &g_queue[g_q_tail];
    e->type      = type;
    e->entity_a  = a;
    e->entity_b  = b;
    e->timestamp = evt_now();
    e->payload   = payload;
    g_q_tail = (g_q_tail + 1) % EVENT_QUEUE_MAX;
    g_q_count++;
    return 1;
}

int evt_drain(Event *out, int max_out) {
    int n = 0;
    while (g_q_count > 0 && n < max_out) {
        out[n++] = g_queue[g_q_head];
        g_q_head = (g_q_head + 1) % EVENT_QUEUE_MAX;
        g_q_count--;
    }
    return n;
}

int evt_pending(void) { return g_q_count; }

void evt_register(EventType type, EventHandler fn) {
    if (type < 0 || type >= EVT_TYPE_COUNT) return;
    if (g_handler_count[type] >= EVENT_HANDLER_MAX) return;
    g_handlers[type][g_handler_count[type]++] = fn;
}

void evt_reset_handlers(void) {
    memset(g_handler_count, 0, sizeof(g_handler_count));
}

void evt_dispatch_all(void) {
    Event batch[EVENT_QUEUE_MAX];
    int n = evt_drain(batch, EVENT_QUEUE_MAX);
    for (int i = 0; i < n; i++) {
        EventType t = batch[i].type;
        if (t < 0 || t >= EVT_TYPE_COUNT) continue;
        for (int h = 0; h < g_handler_count[t]; h++)
            g_handlers[t][h](&batch[i]);
    }
}
