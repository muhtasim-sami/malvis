#ifndef RENDER_H
#define RENDER_H

#include "world.h"
#include "event.h"

/* Called once after GLUT context is ready. */
void render_init(void);

/* Draw the whole world + HUD. Call from display callback. */
void render_world(const World *w);

/* Render the event log (toggle with L key). */
void render_set_log_visible(int visible);
int  render_log_visible(void);

/* Optional: push a line into the on-screen event log. */
void render_log_event(const Event *e);

/* Window size for viewport math. Set from reshape callback. */
void render_set_viewport(int w, int h);

#endif
