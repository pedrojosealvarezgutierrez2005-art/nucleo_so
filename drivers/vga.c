#include "vga.h"
#include "types.h"
#define VGA_MEM 0xB8000
static u16 *vga = (u16*)VGA_MEM;
static int cx=0, cy=0;
static u8 color=0x07;
void vga_clear(void){
  for(int i=0;i<80*25;i++) vga[i]= (u16)' ' | ((u16)color<<8);
  cx=cy=0;
}
void vga_putc(char c){
  if(c=='\n'){ cx=0; cy++; if(cy>=25) cy=0; return;}
  if(c=='\r'){ cx=0; return;}
  vga[cy*80+cx]=(u16)c | ((u16)color<<8);
  cx++;
  if(cx>=80){ cx=0; cy++; if(cy>=25) cy=0; }
}
void vga_puts(const char*s){ while(*s) vga_putc(*s++); }
void vga_init(void){ vga_clear(); }
