#include "render.h"
#include "world.h"
#include <GL/glut.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static int g_view_w = 800;
static int g_view_h = 600;
static int g_log_visible = 0;

#define LOG_MAX 8
static char g_log[LOG_MAX][128];
static int  g_log_count = 0;
static int  g_log_head = 0;

void render_init(void) {
    glClearColor(0.05f, 0.06f, 0.08f, 1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void render_set_viewport(int w, int h) {
    g_view_w = w > 0 ? w : 800;
    g_view_h = h > 0 ? h : 600;
}

void render_set_log_visible(int v) { g_log_visible = v; }
int  render_log_visible(void)      { return g_log_visible; }

void render_log_event(const Event *e) {
    int slot = g_log_head;
    snprintf(g_log[slot], sizeof(g_log[slot]),
             "[%.3f] type=%d a=%d b=%d",
             e->timestamp, (int)e->type, e->entity_a, e->entity_b);
    g_log_head = (g_log_head + 1) % LOG_MAX;
    if (g_log_count < LOG_MAX) g_log_count++;
}

static void set_color_rgb(unsigned rgb) {
    float r = ((rgb >> 16) & 0xFF) / 255.0f;
    float g = ((rgb >>  8) & 0xFF) / 255.0f;
    float b = ( rgb        & 0xFF) / 255.0f;
    glColor4f(r, g, b, 1.0f);
}

static void draw_filled_circle(float cx, float cy, float r, int segments) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segments; i++) {
        float a = (float)i / (float)segments * 2.0f * 3.14159265f;
        glVertex2f(cx + cosf(a) * r, cy + sinf(a) * r);
    }
    glEnd();
}

static void draw_entity(const Entity *e) {
    set_color_rgb(e->color);
    if (e->shape == SHAPE_CIRCLE) {
        draw_filled_circle(e->pos.x, e->pos.y, e->radius, 20);
    } else {
        glBegin(GL_QUADS);
        glVertex2f(e->pos.x - e->size.x, e->pos.y - e->size.y);
        glVertex2f(e->pos.x + e->size.x, e->pos.y - e->size.y);
        glVertex2f(e->pos.x + e->size.x, e->pos.y + e->size.y);
        glVertex2f(e->pos.x - e->size.x, e->pos.y + e->size.y);
        glEnd();
    }
}

static void draw_hud(void) {
    /* switch to pixel coordinates for text */
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, g_view_w, 0, g_view_h);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glColor4f(0.85f, 0.9f, 1.0f, 1.0f);
    char buf[128];
    snprintf(buf, sizeof(buf),
             "MalVis — L: toggle log (%s)   R: reset   Q: quit",
             g_log_visible ? "on" : "off");
    glRasterPos2i(10, g_view_h - 18);
    const char *s = buf;
    while (*s) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *s++);

    if (g_log_visible) {
        int start = (g_log_head - g_log_count + LOG_MAX) % LOG_MAX;
        for (int i = 0; i < g_log_count; i++) {
            int slot = (start + i) % LOG_MAX;
            glRasterPos2i(10, g_view_h - 40 - i * 16);
            const char *line = g_log[slot];
            while (*line) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *line);
        }
    }

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void render_world(const World *w) {
    glClear(GL_COLOR_BUFFER_BIT);

    /* world coordinates: (-1..1) in both axes */
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    /* faint grid */
    glColor4f(0.15f, 0.18f, 0.22f, 1.0f);
    glBegin(GL_LINES);
    for (int i = -4; i <= 4; i++) {
        float v = i * 0.25f;
        glVertex2f(v, -1.0f); glVertex2f(v, 1.0f);
        glVertex2f(-1.0f, v); glVertex2f(1.0f, v);
    }
    glEnd();

    for (int i = 0; i < w->count; i++) {
        if (w->entities[i].alive)
            draw_entity(&w->entities[i]);
    }

    draw_hud();
}
