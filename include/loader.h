#ifndef LOADER_H
#define LOADER_H

#include "world.h"

#define LOADER_MAX_ROWS 128

typedef struct {
    char  name[64];
    char  family[32];
    float score;        /* 0..1 */
} SampleMeta;

typedef struct {
    SampleMeta rows[LOADER_MAX_ROWS];
    int        count;
} SampleTable;

/* Parse CSV into table. Returns number of rows loaded, or -1 on error. */
int  loader_read_csv(const char *path, SampleTable *out);

/* Return 0xRRGGBB color for a family name. Deterministic per family. */
unsigned loader_family_color(const char *family);

/* Spawn one entity per row into world, at random positions within [-0.8,0.8].
   Returns number of entities spawned. */
int  loader_spawn_world(const SampleTable *t, World *w);

#endif
