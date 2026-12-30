#include "audio.h"
#include "types.h"
static inline void outb(u16 p,u8 v){ __asm__ volatile("outb %0,%1"::"a"(v),"Nd"(p)); }
static inline u8 inb_port(u16 p){ u8 r; __asm__ volatile("inb %1,%0":"=a"(r):"Nd"(p)); return r; }
void audio_init(void){}
void audio_beep(u32 freq,u32 ms){
  u32 div=1193180/freq;
  outb(0x43,0xB6);
  outb(0x42,div&0xFF);
  outb(0x42,(div>>8)&0xFF);
  u8 v=inb_port(0x61); outb(0x61,v|3);
  (void)ms;
}
void audio_play_pcm(const i16 *data,u32 len,u32 rate){ (void)data;(void)len;(void)rate; }
