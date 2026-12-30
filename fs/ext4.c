#include "ext4.h"
#include "ata.h"
#include "types.h"
#define BS 1024
static int strcmp_simple(const char*a,const char*b){ while(*a&&*b){ if(*a!=*b) return 1; a++; b++; } return *a||*b; }
static u8 buf[BS];
static u32 block_size=1024;
static u32 inodes_per_group=0, blocks_per_group=0;
static u32 inode_size=128;
static u32 first_data_block=0;

/* read a 1024-byte block (handles 1024-byte fs block) */
static void read_block(u32 b,u8 *out){
  u32 spb=block_size/512;
  for(u32 i=0;i<spb;i++) ata_read_sector(b*spb+i, out+i*512);
}

int ext4_mount(void){
  /* superblock is at byte offset 1024 -> sector 2 */
  if(ata_read_sector(2,(u8*)buf)) return -1;
  /* magic at offset 56 */
  if(*(u16*)(buf+56)!=0xEF53) return -1;
  block_size = 1024 << *(u32*)(buf+24);
  if(block_size<1024) block_size=1024;
  inodes_per_group=*(u32*)(buf+40);
  blocks_per_group=*(u32*)(buf+32);
  first_data_block=*(u32*)(buf+20);
  u16 isz=*(u16*)(buf+88);
  if(isz) inode_size=isz;
  return 0;
}

static void read_inode(u32 ino,u8 *out){
  /* inode table location from group descriptor (block first_data_block+1) */
  u8 gd[BS];
  read_block(first_data_block+1, gd);
  u32 inode_table=*(u32*)(gd+8);
  u32 off=(ino-1)*inode_size;
  u32 blk=inode_table + off/block_size;
  u8 tmp[BS]; read_block(blk,tmp);
  for(u32 i=0;i<inode_size;i++) out[i]=tmp[off%block_size+i];
}

/* extent reading */
static u32 extent_read(u8 *inode, u32 file_block, u8 *out_block){
  /* i_block starts at offset 40 in inode, extent header */
  u8 *eh=(u8*)(inode+40); /* ext4 extent header */
  /* magic */
  if(*(u16*)eh!=0xF30A) return 0;
  u16 entries=*(u16*)(eh+2);
  u16 max=*(u16*)(eh+4);
  u32 depth=*(u16*)(eh+6);
  if(depth==0){
    /* extent entries follow header (12 bytes each) */
    u8 *ee=eh+12;
    for(int i=0;i<entries;i++){
      u32 first_block=*(u32*)(ee);
      u16 len=*(u16*)(ee+4);
      u64 start=*(u32*)(ee+8);
      start |= ((u64)*(u16*)(ee+6))<<32;
      if(file_block>=first_block && file_block<first_block+len){
        u32 phys=(u32)(start + (file_block-first_block));
        read_block(phys,out_block);
        return 1;
      }
      ee+=12;
    }
  } else {
    /* index entries: not implemented fully */
  }
  return 0;
}

int ext4_read_file(const char *name,u8 *bufout,u32 max){
  u8 inode[256]; read_inode(2,inode); /* root dir inode */
  /* root dir size */
  u32 size=*(u32*)(inode+4);
  /* iterate directory entries in root inode using extents */
  u32 pos=0;
  u32 blocks_needed=(size+block_size-1)/block_size;
  for(u32 fb=0;fb<blocks_needed;fb++){
    u8 blk[BS];
    if(!extent_read(inode,fb,blk)) break;
    u32 off=0;
    while(off<block_size){
      u32 ino=*(u32*)(blk+off);
      u16 rec_len=*(u16*)(blk+off+4);
      u8 name_len=blk[off+6];
      u8 file_type=blk[off+7];
      if(rec_len==0) break;
      if(ino && name_len){
        char fn[256]; for(int i=0;i<name_len && i<255;i++) fn[i]=blk[off+8+i]; fn[name_len]=0;
        if(!strcmp_simple(fn,name)){
          /* read file */
          u8 finode[256]; read_inode(ino,finode);
          u32 fsize=*(u32*)(finode+4);
          u32 fpos=0;
          u32 fblocks=(fsize+block_size-1)/block_size;
          for(u32 b=0;b<fblocks && fpos<max && fpos<fsize;b++){
            u8 fbuf[BS];
            if(!extent_read(finode,b,fbuf)) break;
            u32 n=block_size; if(fpos+n>fsize) n=fsize-fpos; if(fpos+n>max) n=max-fpos;
            for(u32 i=0;i<n;i++) bufout[fpos+i]=fbuf[i];
            fpos+=n;
          }
          return fpos;
        }
      }
      off+=rec_len;
    }
  }
  return -1;
}
