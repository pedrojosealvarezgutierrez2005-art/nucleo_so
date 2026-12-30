#include "vesa.h"
#include "types.h"
static u32 *fb=(u32*)0xFD000000;
static int w=800,h=600;
void vesa_init(void){ /* assume mode set by bootloader */ }
u32 *vesa_fb(void){ return fb; }
int vesa_width(void){ return w; }
int vesa_height(void){ return h; }
