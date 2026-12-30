#include "gui.h"
#include "vesa.h"
#include "types.h"
void gui_init(void){ vesa_init(); }
void gui_draw_rect(int x,int y,int w,int h,u32 color){
  u32 *fb=vesa_fb(); int W=vesa_width();
  for(int yy=0;yy<h;yy++) for(int xx=0;xx<w;xx++){
    int px=x+xx, py=y+yy;
    if(px>=0 && py>=0 && px<W && py<vesa_height()) fb[py*W+px]=color;
  }
}
void gui_flip(void){ /* framebuffer is direct */ }
