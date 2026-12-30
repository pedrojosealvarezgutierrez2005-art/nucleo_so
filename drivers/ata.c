#include "ata.h"
#include "types.h"
static inline void outb(u16 p,u8 v){ __asm__ volatile("outb %0,%1"::"a"(v),"Nd"(p)); }
static inline u8 inb(u16 p){ u8 r; __asm__ volatile("inb %1,%0":"=a"(r):"Nd"(p)); return r; }
static int wait_ready(void){
  for(int t=0;t<100000;t++){ if(!(inb(0x1F7)&0x80)) return 0; }
  return -1;
}
static int wait_drq(void){
  for(int t=0;t<100000;t++){ u8 s=inb(0x1F7); if(s&0x01) return -1; if(s&0x08) return 0; }
  return -1;
}
int ata_read_sector(u32 lba,u8 *buf){
  if(wait_ready()) return -1;
  outb(0x1F6,0xE0 | ((lba>>24)&0x0F));
  outb(0x1F2,1);
  outb(0x1F3,lba&0xFF);
  outb(0x1F4,(lba>>8)&0xFF);
  outb(0x1F5,(lba>>16)&0xFF);
  outb(0x1F7,0x20);
  if(wait_drq()) return -1;
  for(int i=0;i<256;i++){ u16 w=inb(0x1F0)|(inb(0x1F0)<<8); ((u16*)buf)[i]=w; }
  return 0;
}
int ata_write_sector(u32 lba,const u8 *buf){
  if(wait_ready()) return -1;
  outb(0x1F6,0xE0 | ((lba>>24)&0x0F));
  outb(0x1F2,1);
  outb(0x1F3,lba&0xFF);
  outb(0x1F4,(lba>>8)&0xFF);
  outb(0x1F5,(lba>>16)&0xFF);
  outb(0x1F7,0x30);
  if(wait_drq()) return -1;
  for(int i=0;i<256;i++){ outb(0x1F0,buf[i*2]); outb(0x1F0,buf[i*2+1]); }
  outb(0x1F7,0xE7);
  return wait_ready();
}
EOF
make 2>&1 | tail -5