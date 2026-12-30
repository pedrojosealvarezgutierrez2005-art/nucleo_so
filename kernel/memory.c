#include "memory.h"
#include "types.h"
#define POOL_SIZE (4*1024*1024)
static u8 pool[POOL_SIZE] __attribute__((aligned(4096)));
typedef struct hdr { u32 size; int free; struct hdr *next; } hdr_t;
static hdr_t *free_list;
void memory_init(void){
  free_list=(hdr_t*)pool;
  free_list->size=POOL_SIZE-sizeof(hdr_t);
  free_list->free=1;
  free_list->next=NULL;
}
void *kmalloc(u32 size){
  if(size==0) return NULL;
  size=(size+7)&~7;
  hdr_t *cur=free_list;
  while(cur){
    if(cur->free && cur->size>=size){
      if(cur->size>=size+sizeof(hdr_t)+8){
        hdr_t *nb=(hdr_t*)((u8*)cur+sizeof(hdr_t)+size);
        nb->size=cur->size-size-sizeof(hdr_t);
        nb->free=1; nb->next=cur->next;
        cur->size=size; cur->free=0; cur->next=nb;
      } else { cur->free=0; }
      return (void*)((u8*)cur+sizeof(hdr_t));
    }
    cur=cur->next;
  }
  return NULL;
}
void kfree(void *p){
  if(!p) return;
  hdr_t *h=(hdr_t*)((u8*)p-sizeof(hdr_t));
  h->free=1;
  /* coalesce */
  hdr_t *cur=free_list;
  while(cur && cur->next){
    if(cur->free && cur->next->free && (u8*)cur+sizeof(hdr_t)+cur->size==(u8*)cur->next){
      cur->size += sizeof(hdr_t)+cur->next->size;
      cur->next=cur->next->next;
    } else cur=cur->next;
  }
}
