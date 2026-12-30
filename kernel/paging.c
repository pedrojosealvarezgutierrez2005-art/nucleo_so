#include "paging.h"
#include "types.h"
static u32 page_dir[1024] __attribute__((aligned(4096)));
static u32 page_table[1024] __attribute__((aligned(4096)));
void paging_init(void){
  for(int i=0;i<1024;i++){ page_dir[i]=0x00000002; page_table[i]=0; }
  for(int i=0;i<1024;i++) page_table[i]=(i*4096)|0x003;
  page_dir[0]=(u32)page_table | 0x003;
  u32 cr3=(u32)page_dir;
  __asm__ volatile("mov %0,%%cr3"::"r"(cr3));
  u32 cr0; __asm__ volatile("mov %%cr0,%0":"=r"(cr0));
  cr0 |= 0x80000000; __asm__ volatile("mov %0,%%cr0"::"r"(cr0));
}
