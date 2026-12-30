#ifndef MEMORY_H
#define MEMORY_H
#include "types.h"
void memory_init(void);
void *kmalloc(u32 size);
void kfree(void *p);
#endif
