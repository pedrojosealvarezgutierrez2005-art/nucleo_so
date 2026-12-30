#ifndef FAT_H
#define FAT_H
#include "types.h"
int fat_mount(void);
int fat_read_file(const char *name, u8 *buf, u32 max);
int fat_write_file(const char *name, const u8 *buf, u32 len);
#endif
