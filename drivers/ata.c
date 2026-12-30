#include "ata.h"
#include "types.h"
static inline void outb(u16 p,u8 v){ __asm__ volatile("outb %0,%1"::"a"(v),"Nd"(p)); }
static inline u8 inb(u16 p){ u8 r; __asm__ volatile("inb %1,%0":"=a"(r):"Nd"(p)); return r; }
static void wait_ready(void){ while(inb(0x1F7)&0x80); }
int ata_read_sector(u32 lba,u8 *buf){
  wait_ready();
  outb(0x1F6,0xE0 | ((lba>>24)&0x0F));
  outb(0x1F2,1);
  outb(0x1F3,lba&0xFF);
  outb(0x1F4,(lba>>8)&0xFF);
  outb(0x1F5,(lba>>16)&0xFF);
  outb(0x1F7,0x20);
  while(!(inb(0x1F7)&0x08));
  for(int i=0;i<256;i++){ u16 w=inb(0x1F0)|(inb(0x1F0)<<8); ((u16*)buf)[i]=w; }
  return 0;
}
int ata_write_sector(u32 lba,const u8 *buf){
  wait_ready();
  outb(0x1F6,0xE0 | ((lba>>24)&0x0F));
  outb(0x1F2,1);
  outb(0x1F3,lba&0xFF);
  outb(0x1F4,(lba>>8)&0xFF);
  outb(0x1F5,(lba>>16)&0xFF);
  outb(0x1F7,0x30);
  while(!(inb(0x1F7)&0x08));
  for(int i=0;i<256;i++){ outb(0x1F0,buf[i*2]); outb(0x1F0,buf[i*2+1]); }
  outb(0x1F7,0xE7);
  wait_ready();
  return 0;
}
