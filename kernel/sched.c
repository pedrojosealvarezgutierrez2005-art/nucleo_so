#include "sched.h"
#include "types.h"
#define MAX_TASKS 16
typedef struct { task_fn fn; int prio; int state; u8 stack[4096]; } task_t;
static task_t tasks[MAX_TASKS];
static int ntasks=0, current=0;
void sched_init(void){ ntasks=0; current=0; }
int task_create(task_fn fn,int prio){
  if(ntasks>=MAX_TASKS) return -1;
  tasks[ntasks].fn=fn; tasks[ntasks].prio=prio; tasks[ntasks].state=1;
  ntasks++; return ntasks-1;
}
void sched_tick(void){ /* placeholder for timer interrupt */ }
void sched_run(void){
  while(1){
    for(int i=0;i<ntasks;i++){
      current=i;
      if(tasks[i].state==1 && tasks[i].fn) tasks[i].fn();
    }
  }
}
