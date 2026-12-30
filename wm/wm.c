#include "wm.h"
#include "gui.h"
#include "types.h"
#define MAXW 16
static window_t wins[MAXW]; static int nwin=0;
void wm_init(void){ nwin=0; }
int wm_create(const char *title,int x,int y,int w,int h){
  if(nwin>=MAXW) return -1;
  wins[nwin].x=x; wins[nwin].y=y; wins[nwin].w=w; wins[nwin].h=h; wins[nwin].minimized=0;
  int i=0; while(title[i] && i<63){ wins[nwin].title[i]=title[i]; i++; } wins[nwin].title[i]=0;
  return nwin++;
}
void wm_draw(void){
  for(int i=0;i<nwin;i++){
    if(wins[i].minimized) continue;
    gui_draw_rect(wins[i].x,wins[i].y,wins[i].w,20,0x0000AA);
    gui_draw_rect(wins[i].x,wins[i].y+20,wins[i].w,wins[i].h-20,0xDDDDDD);
  }
}
