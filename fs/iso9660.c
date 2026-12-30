#include "iso9660.h"
#include "ata.h"
#include "types.h"
#define SECTOR 2048
static u8 sec[SECTOR];
static u32 root_lba, root_size;
int iso_mount(void){
  /* volume descriptor at sector 16 */
  if(ata_read_sector(16, (u8*)sec)) return -1; /* sector size mismatch; ATA 512, ISO 2048 -> 4 sectors */
  /* read 4 sectors */
  u8 buf[SECTOR];
  for(int i=0;i<4;i++) ata_read_sector(16*4+i, buf+i*512);
  /* root directory record at offset 156 */
  root_lba=*(u32*)(buf+158);
  root_size=*(u32*)(buf+166);
  return 0;
}
static int namecmp(const char*a,const char*b){
  while(*a&&*b){ char ca=*a, cb=*b; if(ca>='a'&&ca<='z') ca-=32; if(cb>='a'&&cb<='z') cb-=32; if(ca!=cb) return 1; a++; b++; }
  return *a||*b;
}
int iso_read_file(const char *name,u8 *buf,u32 max){
  u8 dir[SECTOR]; u32 pos=0; u32 lba=root_lba;
  /* read root dir sectors */
  u32 remain=root_size;
  while(remain>0){
    for(int i=0;i<4;i++) ata_read_sector(lba*4+i, dir+i*512);
    u32 off=0;
    while(off < (remain>SECTOR?SECTOR:remain)){
      u8 len=dir[off];
      if(len==0){ off=(off/2048+1)*2048; break; }
      u8 fnlen=dir[off+32];
      char fn[64]; for(int i=0;i<fnlen && i<63;i++) fn[i]=dir[off+33+i]; fn[fnlen]=0;
      /* strip version ;1 */
      for(int i=0;fn[i];i++) if(fn[i]==';'){ fn[i]=0; break; }
      if(!namecmp(fn,name)){
        u32 elba=*(u32*)(dir+off+2);
        u32 esz=*(u32*)(dir+off+10);
        u32 sectors=(esz+2047)/2048;
        u32 p=0;
        for(u32 s=0;s<sectors && p<max && p<esz;s++){
          for(int i=0;i<4;i++) ata_read_sector((elba+s)*4+i, buf+p+i*512);
          p+=2048; if(p>esz) p=esz;
        }
        if(p>max) p=max;
        return p;
      }
      off+=len;
    }
    lba++; remain-=SECTOR; if(remain<0) remain=0;
  }
  return -1;
}
