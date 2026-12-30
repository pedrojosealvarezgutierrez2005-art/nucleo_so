#ifndef VESA_H
#define VESA_H
#include "types.h"
void vesa_init(void);
u32 *vesa_fb(void);
int vesa_width(void);
int vesa_height(void);
#endif
