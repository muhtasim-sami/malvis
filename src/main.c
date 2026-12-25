#include <GL/glut.h>
#include "app.h"
#include "render.h"

static double g_last_time = 0.0;

static void display_cb(void) {
    render_world(app_world());
    glutSwapBuffers();
}

static void timer_cb(int value) {
    (void)value;
    double now = (double)glutGet(GLUT_ELAPSED_TIME) / 1000.0;
    double dt = now - g_last_time;
    if (dt > 0.1) dt = 0.1;   /* clamp big hitches */
    g_last_time = now;

    app_update(dt);
    glutPostRedisplay();
    glutTimerFunc(16, timer_cb, 0);
}

static void reshape_cb(int w, int h) {
    render_set_viewport(w, h);
    glViewport(0, 0, w, h);
}

static void keyboard_cb(unsigned char key, int x, int y) {
    (void)x; (void)y;
    app_handle_key(key);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(800, 600);
    glutCreateWindow("MalVis — Collision-Driven Malware Visualizer");

    render_init();
    app_init();

    g_last_time = (double)glutGet(GLUT_ELAPSED_TIME) / 1000.0;

    glutDisplayFunc(display_cb);
    glutReshapeFunc(reshape_cb);
    glutKeyboardFunc(keyboard_cb);
    glutTimerFunc(16, timer_cb, 0);

    glutMainLoop();
    return 0;
}

