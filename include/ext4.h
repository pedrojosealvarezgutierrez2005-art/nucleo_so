#ifndef EXT4_H
#define EXT4_H
#include "types.h"
int ext4_mount(void);
int ext4_read_file(const char *name, u8 *buf, u32 max);
#endif
