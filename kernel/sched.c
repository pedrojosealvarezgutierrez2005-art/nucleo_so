#include "sched.h"
#include "types.h"
#define MAX_TASKS 32
typedef struct { void (*fn)(void); int prio; int state; u8 stack[8192]; } task_t;
static task_t tasks[MAX_TASKS];
static int ntasks=0, current=0;
void sched_init(void){ ntasks=0; current=0; }
int task_create(void (*fn)(void), int prio){
  if(ntasks>=MAX_TASKS) return -1;
  tasks[ntasks].fn=fn; tasks[ntasks].prio=prio; tasks[ntasks].state=1;
  return ntasks++;
}
void task_yield(void){ /* cooperative yield point */ }
void sched_tick(void){ current=(current+1)% (ntasks?ntasks:1); }
void sched_run(void){
  while(1){
    int next=-1, best=-1;
    for(int i=0;i<ntasks;i++){
      if(tasks[i].state==1 && tasks[i].prio>best){ best=tasks[i].prio; next=i; }
    }
    if(next<0){ __asm__ volatile("hlt"); continue; }
    current=next;
    if(tasks[next].fn) tasks[next].fn();
    tasks[next].state=0;
  }
}
EOF