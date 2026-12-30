#include "rtl8139.h"
#include "types.h"
static inline void outb(u16 p,u8 v){ __asm__ volatile("outb %0,%1"::"a"(v),"Nd"(p)); }
static inline u8 inb(u16 p){ u8 r; __asm__ volatile("inb %1,%0":"=a"(r):"Nd"(p)); return r; }
static inline void outw(u16 p,u16 v){ __asm__ volatile("outw %0,%1"::"a"(v),"Nd"(p)); }
static inline void outl(u16 p,u32 v){ __asm__ volatile("outl %0,%1"::"a"(v),"Nd"(p)); }
static inline u32 inl(u16 p){ u32 r; __asm__ volatile("inl %1,%0":"=a"(r):"Nd"(p)); return r; }
#define PCI_CONFIG 0xCF8
#define PCI_DATA 0xCFC
static u32 pci_read(u8 bus,u8 dev,u8 fn,u8 off){
  outl(PCI_CONFIG, (1u<<31)|((u32)bus<<16)|((u32)dev<<11)|((u32)fn<<8)|(off&0xFC));
  return inl(PCI_DATA);
}
static void pci_write(u8 bus,u8 dev,u8 fn,u8 off,u32 v){
  outl(PCI_CONFIG, (1u<<31)|((u32)bus<<16)|((u32)dev<<11)|((u32)fn<<8)|(off&0xFC));
  outl(PCI_DATA,v);
}
static u16 io_base=0;
static u8 rx_buf[8192+16] __attribute__((aligned(4)));
static u32 rx_offset=0;
static u8 tx_buf[1536];
void rtl_init(void){
  for(u8 b=0;b<256;b++) for(u8 d=0;d<32;d++){
    u32 id=pci_read(b,d,0,0);
    if((id&0xFFFF)==0x10EC && (id>>16)==0x8139){
      u32 bar=pci_read(b,d,0,0x10)&0xFFFFFFFC;
      io_base=bar;
      pci_write(b,d,0,0x04, pci_read(b,d,0,0x04)|0x05);
      outb(io_base+0x37,0x10); while(inb(io_base+0x37)&0x10);
      outl(io_base+0x30,(u32)rx_buf);
      outw(io_base+0x3C,0x0005);
      outb(io_base+0x37,0x0C);
      return;
    }
  }
}
int rtl_send(const u8 *data,u32 len){
  if(!io_base) return -1;
  for(u32 i=0;i<len && i<1536;i++) tx_buf[i]=data[i];
  outl(io_base+0x20,(u32)tx_buf);
  outw(io_base+0x24,len>60?len:60);
  while(!(inb(io_base+0x37)&0x04));
  return 0;
}
int rtl_recv(u8 *buf,u32 max){
  if(!io_base) return -1;
  u8 cmd=inb(io_base+0x37);
  if(!(cmd&0x01)) return -1;
  u16 len=*(u16*)(rx_buf+rx_offset+2);
  if(len>max) len=max;
  for(u16 i=0;i<len;i++) buf[i]=rx_buf[rx_offset+4+i];
  rx_offset=(rx_offset+4+len+3)&~3;
  if(rx_offset>=8192) rx_offset=0;
  outw(io_base+0x38,rx_offset);
  return len;
}
EOF
make 2>&1 | tail -3