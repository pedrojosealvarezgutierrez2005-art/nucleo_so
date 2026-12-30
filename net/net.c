#include "net.h"
#include "rtl8139.h"
#include "types.h"
static u8 mac[6]={0x52,0x54,0x00,0x12,0x34,0x56};
static u32 ip=0xC0A80002; /* 192.168.0.2 */
static u16 checksum(const u8 *data,u32 len){
  u32 sum=0; for(u32 i=0;i+1<len;i+=2) sum += (data[i]<<8)|data[i+1];
  if(len&1) sum += data[len-1]<<8;
  while(sum>>16) sum=(sum&0xFFFF)+(sum>>16);
  return ~sum;
}
void net_init(void){ rtl_init(); }
int net_send_udp(u32 dst_ip,u16 dst_port,const u8 *data,u32 len){
  u8 frame[1536]; u32 off=0;
  /* ethernet */
  for(int i=0;i<6;i++) frame[off++]=0xFF; /* broadcast */
  for(int i=0;i<6;i++) frame[off++]=mac[i];
  frame[off++]=0x08; frame[off++]=0x00;
  /* ip */
  u8 *ip_hdr=frame+off; off+=20;
  ip_hdr[0]=0x45; ip_hdr[1]=0; *(u16*)(ip_hdr+2)= (20+8+len);
  *(u16*)(ip_hdr+4)=0x1234; *(u16*)(ip_hdr+6)=0x4000;
  ip_hdr[8]=64; ip_hdr[9]=17;
  *(u32*)(ip_hdr+12)=ip; *(u32*)(ip_hdr+16)=dst_ip;
  *(u16*)(ip_hdr+10)=checksum(ip_hdr,20);
  /* udp */
  u8 *udp=frame+off; off+=8;
  *(u16*)(udp+0)=1234; *(u16*)(udp+2)=dst_port;
  *(u16*)(udp+4)=8+len; *(u16*)(udp+6)=0;
  for(u32 i=0;i<len;i++) frame[off++]=data[i];
  return rtl_send(frame,off);
}
int net_tcp_connect(u32 dst_ip,u16 dst_port){
  u8 frame[1536]; (void)dst_ip;(void)dst_port;
  /* minimal SYN not fully implemented */
  return rtl_send(frame,60);
}
int net_dns_resolve(const char *host,u32 *ip){
  (void)host;(void)ip;
  return -1;
}
int net_dhcp(void){
  u8 data[4]={0x01,0x02,0x03,0x04};
  return net_send_udp(0xFFFFFFFF,67,data,4);
}
