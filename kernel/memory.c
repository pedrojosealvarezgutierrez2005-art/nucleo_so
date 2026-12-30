#include "memory.h"
#include "types.h"
#define POOL_SIZE (2*1024*1024)
static u8 pool[POOL_SIZE] __attribute__((aligned(4096)));
#define MIN_BLOCK 32
#define MAX_ORDER 16
typedef struct node { struct node *next; } node_t;
static node_t *free_list[MAX_ORDER+1];
static u8 *base;
static int order_size(int o){ return MIN_BLOCK << o; }
void memory_init(void){
  base=pool;
  for(int i=0;i<=MAX_ORDER;i++) free_list[i]=NULL;
  node_t *n=(node_t*)pool;
  n->next=NULL;
  free_list[MAX_ORDER]=n;
}
static int order_for(u32 size){
  int o=0; u32 s=MIN_BLOCK;
  while(s<size && o<MAX_ORDER){ s<<=1; o++; }
  return o;
}
void *kmalloc(u32 size){
  int o=order_for(size);
  if(o>MAX_ORDER) return NULL;
  for(int i=o;i<=MAX_ORDER;i++){
    if(free_list[i]){
      node_t *b=free_list[i]; free_list[i]=b->next;
      while(i>o){
        i--;
        node_t *buddy=(node_t*)((u8*)b + order_size(i));
        buddy->next=free_list[i];
        free_list[i]=buddy;
      }
      return b;
    }
  }
  return NULL;
}
void kfree(void *p){
  if(!p) return;
  /* simplified: return block to its order without coalescing */
  node_t *n=(node_t*)p;
  n->next=free_list[0];
  free_list[0]=n;
}
