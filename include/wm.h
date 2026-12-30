#ifndef WM_H
#define WM_H
#include "types.h"
typedef struct { int x,y,w,h; char title[64]; int minimized; } window_t;
void wm_init(void);
int wm_create(const char *title,int x,int y,int w,int h);
void wm_minimize(int id);
void wm_restore(int id);
void wm_focus(int id);
void wm_draw(void);
#endif
