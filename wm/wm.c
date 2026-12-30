#include "wm.h"
#include "gui.h"
#include "types.h"
#define MAXW 32
static window_t wins[MAXW];
static int nwin=0;
static int focus=0;
void wm_init(void){ nwin=0; focus=0; }
int wm_create(const char *title,int x,int y,int w,int h){
  if(nwin>=MAXW) return -1;
  wins[nwin].x=x; wins[nwin].y=y; wins[nwin].w=w; wins[nwin].h=h; wins[nwin].minimized=0;
  int i=0; while(title[i] && i<63){ wins[nwin].title[i]=title[i]; i++; } wins[nwin].title[i]=0;
  focus=nwin;
  return nwin++;
}
void wm_minimize(int id){ if(id>=0 && id<nwin) wins[id].minimized=1; }
void wm_restore(int id){ if(id>=0 && id<nwin) wins[id].minimized=0; }
void wm_focus(int id){ if(id>=0 && id<nwin) focus=id; }
void wm_draw(void){
  for(int i=0;i<nwin;i++){
    if(wins[i].minimized) continue;
    /* shadow */
    gui_draw_rect(wins[i].x+4,wins[i].y+4,wins[i].w,wins[i].h,0x000000);
    /* title bar */
    u32 bar = (i==focus)?0x0000AA:0x808080;
    gui_draw_rect(wins[i].x,wins[i].y,wins[i].w,24,bar);
    gui_draw_text(wins[i].x+4,wins[i].y+8,wins[i].title,0xFFFFFF,bar);
    /* buttons */
    gui_draw_rect(wins[i].x+wins[i].w-48,wins[i].y+4,14,16,0xFF0000);
    gui_draw_text(wins[i].x+wins[i].w-46,wins[i].y+8,"X",0xFFFFFF,0xFF0000);
    gui_draw_rect(wins[i].x+wins[i].w-30,wins[i].y+4,14,16,0xFFFF00);
    gui_draw_text(wins[i].x+wins[i].w-28,wins[i].y+8,"_",0x000000,0xFFFF00);
    /* body */
    gui_draw_rect(wins[i].x,wins[i].y+24,wins[i].w,wins[i].h-24,0xDDDDDD);
    gui_draw_rect(wins[i].x,wins[i].y,wins[i].w,wins[i].h,0x000000);
  }
}
