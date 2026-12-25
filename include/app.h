#ifndef APP_H
#define APP_H

#include "world.h"

void app_init(void);
void app_update(double dt);
World *app_world(void);
void app_handle_key(unsigned char key);

#endif
