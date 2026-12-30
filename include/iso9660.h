#ifndef ISO9660_H
#define ISO9660_H
#include "types.h"
int iso_mount(void);
int iso_read_file(const char *name, u8 *buf, u32 max);
#endif
