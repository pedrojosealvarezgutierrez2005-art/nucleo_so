#include "fat.h"
#include "ata.h"
#include "types.h"
#define SECTOR 512
static int strcmp_simple(const char*a,const char*b){ while(*a&&*b){ if(*a!=*b) return 1; a++; b++; } return *a||*b; }
static u8 sec[SECTOR];
static u32 fat_start, data_start, root_start, root_entries, sectors_per_cluster, fat_type;
int fat_mount(void){
  if(ata_read_sector(0,sec)) return -1;
  sectors_per_cluster=sec[13];
  u32 reserved=sec[14]|(sec[15]<<8);
  u32 nfats=sec[16];
  u32 rootent=sec[17]|(sec[18]<<8);
  u32 tot16=sec[19]|(sec[20]<<8);
  u32 fatsz16=sec[22]|(sec[23]<<8);
  u32 tot32=*(u32*)(sec+32);
  u32 fatsz32=*(u32*)(sec+36);
  u32 fatsz = fatsz16?fatsz16:fatsz32;
  u32 total = tot16?tot16:tot32;
  fat_start = reserved;
  root_start = fat_start + nfats*fatsz;
  root_entries = rootent;
  data_start = root_start + ((root_entries*32)+SECTOR-1)/SECTOR;
  if(fatsz16 && total<65536) fat_type=16; else if(fatsz32) fat_type=32; else fat_type=12;
  return 0;
}
static u32 next_cluster(u32 c){
  if(fat_type==32){
    u32 off=c*4; u32 s=fat_start+off/SECTOR; u32 o=off%SECTOR;
    ata_read_sector(s,sec); u32 v=*(u32*)(sec+o); return v&0x0FFFFFFF;
  }
  if(fat_type==16){
    u32 off=c*2; u32 s=fat_start+off/SECTOR; u32 o=off%SECTOR;
    ata_read_sector(s,sec); return *(u16*)(sec+o);
  }
  u32 off=c+c/2; u32 s=fat_start+off/SECTOR; u32 o=off%SECTOR;
  ata_read_sector(s,sec);
  u16 v=*(u16*)(sec+o);
  if(c&1) v>>=4; else v&=0x0FFF;
  return v;
}
int fat_read_file(const char *name,u8 *buf,u32 max){
  u32 secn=root_start;
  for(u32 i=0;i<root_entries;i++){
    if(i%(SECTOR/32)==0) ata_read_sector(secn+i/(SECTOR/32),sec);
    u8 *e=sec+(i%(SECTOR/32))*32;
    if(e[0]==0) break;
    if(e[0]==0xE5) continue;
    char fn[13]; int k=0;
    for(int j=0;j<8;j++) if(e[j]!=' ') fn[k++]=e[j];
    fn[k++]='.';
    for(int j=8;j<11;j++) if(e[j]!=' ') fn[k++]=e[j];
    fn[k]=0;
    if(!strcmp_simple(fn,name)){
      u32 cluster=e[26]|(e[27]<<8);
      if(fat_type==32) cluster |= (e[20]<<16)|(e[21]<<24);
      u32 sz=e[28]|(e[29]<<8)|(e[30]<<16)|(e[31]<<24);
      u32 pos=0;
      while(cluster<0xFFF8 && pos<sz && pos<max){
        u32 lba=data_start+(cluster-2)*sectors_per_cluster;
        for(u32 s=0;s<sectors_per_cluster;s++){
          ata_read_sector(lba+s,sec);
          u32 n=SECTOR; if(pos+n>sz) n=sz-pos; if(pos+n>max) n=max-pos;
          for(u32 b=0;b<n;b++) buf[pos+b]=sec[b];
          pos+=n;
        }
        cluster=next_cluster(cluster);
      }
      return pos;
    }
  }
  return -1;
}
int fat_write_file(const char *name,const u8 *buf,u32 len){
  (void)name;(void)buf;(void)len;
  return -1;
}
