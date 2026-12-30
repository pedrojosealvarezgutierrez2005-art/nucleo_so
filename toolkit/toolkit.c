#include "toolkit.h"
#include "gui.h"
#include "types.h"
void tk_button(int x,int y,int w,int h,const char *label){
  (void)label;
  gui_draw_rect(x,y,w,h,0xCCCCCC);
}
void tk_menu(int x,int y){ gui_draw_rect(x,y,120,200,0xEEEEEE); }
