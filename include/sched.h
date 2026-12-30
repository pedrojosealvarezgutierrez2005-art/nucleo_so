#ifndef SCHED_H
#define SCHED_H
#include "types.h"
typedef void (*task_fn)(void);
void sched_init(void);
int task_create(task_fn fn, int prio);
void sched_tick(void);
void sched_run(void);
#endif
