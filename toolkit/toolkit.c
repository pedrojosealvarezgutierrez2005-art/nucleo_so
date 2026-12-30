#include "toolkit.h"
#include "gui.h"
#include "types.h"
void tk_button(int x,int y,int w,int h,const char *label){
  gui_draw_rect(x,y,w,h,0xCCCCCC);
  gui_draw_rect(x,y,w,2,0xFFFFFF);
  gui_draw_rect(x,y,2,h,0xFFFFFF);
  gui_draw_rect(x+w-2,y,2,h,0x808080);
  gui_draw_rect(x,y+h-2,w,2,0x808080);
  gui_draw_text(x+4,y+h/2-4,label,0x000000,0xCCCCCC);
}
void tk_menu(int x,int y){
  gui_draw_rect(x,y,160,200,0xF0F0F0);
  gui_draw_rect(x,y,160,2,0xFFFFFF);
  gui_draw_text(x+4,y+4,"Archivo",0x000000,0xF0F0F0);
  gui_draw_text(x+4,y+24,"Editar",0x000000,0xF0F0F0);
  gui_draw_text(x+4,y+44,"Ver",0x000000,0xF0F0F0);
}
void tk_icon(int x,int y,const char *label){
  gui_draw_rect(x,y,48,48,0x87CEEB);
  gui_draw_rect(x+4,y+4,40,32,0xFFFFFF);
  gui_draw_text(x,y+52,label,0x000000,0xDDDDDD);
}
void tk_checkbox(int x,int y,int checked,const char *label){
  gui_draw_rect(x,y,16,16,0xFFFFFF);
  if(checked) gui_draw_text(x+2,y+2,"X",0x000000,0xFFFFFF);
  gui_draw_text(x+24,y+2,label,0x000000,0xDDDDDD);
}
