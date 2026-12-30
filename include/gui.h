#ifndef GUI_H
#define GUI_H
#include "types.h"
void gui_init(void);
void gui_draw_rect(int x,int y,int w,int h,u32 color);
void gui_flip(void);
#endif
