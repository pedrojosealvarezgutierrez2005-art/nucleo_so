#include "serial.h"
#include "types.h"
#define COM1 0x3F8
static inline void outb(u16 p,u8 v){ __asm__ volatile("outb %0,%1"::"a"(v),"Nd"(p)); }
static inline u8 inb(u16 p){ u8 r; __asm__ volatile("inb %1,%0":"=a"(r):"Nd"(p)); return r;}
void serial_init(void){
  outb(COM1+1,0); outb(COM1+3,0x80); outb(COM1+0,0x03); outb(COM1+1,0x00);
  outb(COM1+3,0x03); outb(COM1+2,0xC7); outb(COM1+4,0x0B);
}
void serial_putc(char c){ while(!(inb(COM1+5)&0x20)); outb(COM1,c); }
void serial_puts(const char*s){ while(*s) serial_putc(*s++); }
