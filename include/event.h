#ifndef EVENT_H
#define EVENT_H

#define EVENT_QUEUE_MAX   256
#define EVENT_HANDLER_MAX 16

typedef enum {
    EVT_COLLISION = 0,
    EVT_SPAWN,
    EVT_DESPAWN,
    EVT_ANIM_DONE,
    EVT_TIMER,
    EVT_TYPE_COUNT
} EventType;

typedef struct {
    EventType type;
    int       entity_a;
    int       entity_b;
    double    timestamp;
    void     *payload;
} Event;

typedef void (*EventHandler)(const Event *e);

/* queue */
void evt_queue_reset(void);
int  evt_push(EventType type, int a, int b, void *payload);
int  evt_drain(Event *out, int max_out);   /* returns number drained */
int  evt_pending(void);

/* dispatch */
void evt_register(EventType type, EventHandler fn);
void evt_reset_handlers(void);
void evt_dispatch_all(void);   /* drain + call handlers */

/* clock helper */
double evt_now(void);

#endif
