#ifndef GUI_H
#define GUI_H
#include "types.h"
void gui_init(void);
void gui_draw_rect(int x,int y,int w,int h,u32 color);
void gui_draw_char(int x,int y,char ch,u32 fg,u32 bg);
void gui_draw_text(int x,int y,const char *s,u32 fg,u32 bg);
void gui_flip(void);
#endif
