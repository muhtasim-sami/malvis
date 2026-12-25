#include "loader.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

/* strip trailing \r\n and whitespace */
static void trim(char *s) {
    int n = (int)strlen(s);
    while (n > 0 && (s[n-1] == '\n' || s[n-1] == '\r' ||
                     s[n-1] == ' '  || s[n-1] == '\t')) s[--n] = '\0';
}

int loader_read_csv(const char *path, SampleTable *out) {
    out->count = 0;
    FILE *fp = fopen(path, "r");
    if (!fp) return -1;

    char line[256];
    /* skip header */
    if (!fgets(line, sizeof(line), fp)) { fclose(fp); return -1; }

    while (fgets(line, sizeof(line), fp)) {
        if (out->count >= LOADER_MAX_ROWS) break;
        trim(line);
        if (line[0] == '\0') continue;

        /* split on commas: name,family,score */
        char *p1 = strchr(line, ',');
        if (!p1) continue;
        char *p2 = strchr(p1 + 1, ',');
        if (!p2) continue;

        *p1 = '\0';
        *p2 = '\0';

        SampleMeta *m = &out->rows[out->count];
        strncpy(m->name,   line,        sizeof(m->name)   - 1);
        strncpy(m->family, p1 + 1,      sizeof(m->family) - 1);
        m->name[sizeof(m->name) - 1]     = '\0';
        m->family[sizeof(m->family) - 1] = '\0';
        m->score = (float)atof(p2 + 1);

        out->count++;
    }

    fclose(fp);
    return out->count;
}

/* Deterministic family → color.
   Hash the family string, take lower 24 bits, mix toward brighter range
   so circles remain visible on the dark background. */
unsigned loader_family_color(const char *family) {
    unsigned h = 2166136261u;               /* FNV-1a offset */
    for (const char *p = family; *p; p++) {
        h ^= (unsigned char)*p;
        h *= 16777619u;
    }
    /* keep it readable on dark bg: push each channel into 0x50..0xFF */
    unsigned r = 0x50 + ((h >> 16) & 0xAF);
    unsigned g = 0x50 + ((h >>  8) & 0xAF);
    unsigned b = 0x50 + ( h        & 0xAF);
    return (r << 16) | (g << 8) | b;
}

int loader_spawn_world(const SampleTable *t, World *w) {
    int spawned = 0;
    for (int i = 0; i < t->count; i++) {
        /* deterministic scatter so demo is repeatable */
        float angle = (float)i * 2.399963f;  /* golden angle */
        float dist  = 0.2f + 0.05f * i;
        float x = (float)(cos(angle) * dist);
        float y = (float)(sin(angle) * dist);
        if (x < -0.8f) x = -0.8f; if (x > 0.8f) x = 0.8f;
        if (y < -0.8f) y = -0.8f; if (y > 0.8f) y =  0.8f;

        const SampleMeta *m = &t->rows[i];
        float radius = 0.04f + m->score * 0.06f;   /* 0.04..0.10 */

        int id = world_spawn(w, x, y, radius);
        if (id < 0) break;

        Entity *e = &w->entities[id];
        e->color = loader_family_color(m->family);
        e->type  = (m->score >= 0.7f) ? TYPE_MALICIOUS : TYPE_BENIGN;
        e->vel.x = (float)((rand() % 200) - 100) / 500.0f;
        e->vel.y = (float)((rand() % 200) - 100) / 500.0f;

        spawned++;
    }
    return spawned;
}
