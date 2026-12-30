#ifndef RTL8139_H
#define RTL8139_H
#include "types.h"
void rtl_init(void);
int rtl_send(const u8 *data,u32 len);
int rtl_recv(u8 *buf,u32 max);
#endif
