#ifndef TOOLKIT_H
#define TOOLKIT_H
#include "types.h"
void tk_button(int x,int y,int w,int h,const char *label);
void tk_menu(int x,int y);
void tk_icon(int x,int y,const char *label);
void tk_checkbox(int x,int y,int checked,const char *label);
#endif
