#ifndef TIAN_MOUSE_H
#define TIAN_MOUSE_H

#include "../../kernel/abi/driver.h"

void mouse_init(void);
void mouse_handler(void);

int mouse_get_x(void);
int mouse_get_y(void);
int mouse_get_buttons(void);

#endif