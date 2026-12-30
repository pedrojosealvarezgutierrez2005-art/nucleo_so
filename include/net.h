#ifndef NET_H
#define NET_H
#include "types.h"
void net_init(void);
void net_poll(void);
int net_send_udp(u32 dst_ip,u16 dst_port,const u8 *data,u32 len);
int net_tcp_connect(u32 dst_ip,u16 dst_port);
int net_dns_resolve(const char *host,u32 *ip);
int net_dhcp(void);
int net_ping(u32 dst_ip);
#endif
