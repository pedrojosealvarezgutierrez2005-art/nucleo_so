#include "ext4.h"
#include "ata.h"
#include "types.h"
#define BS 1024
static int strcmp_simple(const char*a,const char*b){ while(*a&&*b){ if(*a!=*b) return 1; a++; b++; } return *a||*b; }
static u8 buf[BS];
static u32 block_size=1024, inodes_per_group, blocks_per_group;
static u32 superblock_sector=2;
int ext4_mount(void){
  if(ata_read_sector(superblock_sector,buf)) return -1;
  block_size = 1024 << (*(u32*)(buf+24));
  if(block_size<1024) block_size=1024;
  inodes_per_group=*(u32*)(buf+40);
  blocks_per_group=*(u32*)(buf+32);
  return 0;
}
static void read_block(u32 b,u8 *out){
  u32 spb=block_size/512;
  for(u32 i=0;i<spb;i++) ata_read_sector(b*spb+i, out+i*512);
}
static void read_inode(u32 ino,u8 *out){
  u32 inode_size=128;
  u32 off=(ino-1)*inode_size;
  u32 blk=5+off/block_size;
  u8 tmp[BS]; read_block(blk,tmp);
  for(int i=0;i<inode_size;i++) out[i]=tmp[off%block_size+i];
}
int ext4_read_file(const char *name,u8 *bufout,u32 max){
  u8 inode[128]; read_inode(2,inode);
  u32 size=*(u32*)(inode+4);
  u32 *blocks=(u32*)(inode+40);
  u32 pos=0;
  for(int b=0;b<12 && pos<size;b++){
    if(blocks[b]==0) break;
    u8 blkbuf[BS]; read_block(blocks[b],blkbuf);
    u32 off=0;
    while(off<block_size){
      u32 inode_no=*(u16*)(blkbuf+off);
      u8 name_len=blkbuf[off+6];
      if(inode_no && name_len){
        char fn[64]; for(int i=0;i<name_len && i<63;i++) fn[i]=blkbuf[off+8+i]; fn[name_len]=0;
        if(!strcmp_simple(fn,name)){
          u8 finode[128]; read_inode(inode_no,finode);
          u32 fsize=*(u32*)(finode+4);
          u32 *fblocks=(u32*)(finode+40);
          u32 fpos=0;
          for(int fb=0;fb<12 && fpos<fsize && fpos<max;fb++){
            if(fblocks[fb]==0) break;
            u8 fbuf[BS]; read_block(fblocks[fb],fbuf);
            u32 n=block_size; if(fpos+n>fsize) n=fsize-fpos; if(fpos+n>max) n=max-fpos;
            for(u32 i=0;i<n;i++) bufout[fpos+i]=fbuf[i];
            fpos+=n;
          }
          return fpos;
        }
      }
      u16 rec_len=*(u16*)(blkbuf+off+4);
      if(rec_len==0) break;
      off+=rec_len;
    }
    pos+=block_size;
  }
  return -1;
}
