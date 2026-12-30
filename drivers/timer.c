#include "timer.h"
#include "types.h"
static inline void outb(u16 p,u8 v){ __asm__ volatile("outb %0,%1"::"a"(v),"Nd"(p)); }
void timer_init(u32 hz){
  u32 div=1193180/hz;
  outb(0x43,0x36);
  outb(0x40,div&0xFF);
  outb(0x40,(div>>8)&0xFF);
}
