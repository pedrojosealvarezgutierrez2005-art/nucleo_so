#include "net.h"
#include "rtl8139.h"
#include "types.h"
static u8 mac[6]={0x52,0x54,0x00,0x12,0x34,0x56};
static u32 ip=0xC0A80002; /* 192.168.0.2 */
static u32 gw=0xC0A80001;
static u32 dns=0x08080808;
/* ARP table */
#define ARP_N 16
static u32 arp_ip[ARP_N]; static u8 arp_mac[ARP_N][6]; static int arp_n=0;
static u16 checksum(const u8 *data,u32 len){
  u32 sum=0; for(u32 i=0;i+1<len;i+=2) sum += (data[i]<<8)|data[i+1];
  if(len&1) sum += data[len-1]<<8;
  while(sum>>16) sum=(sum&0xFFFF)+(sum>>16);
  return ~sum;
}
static void send_frame(const u8 *data,u32 len){ rtl_send(data,len); }
static int arp_lookup(u32 ipaddr,u8 *outmac){
  for(int i=0;i<arp_n;i++) if(arp_ip[i]==ipaddr){ for(int j=0;j<6;j++) outmac[j]=arp_mac[i][j]; return 0; }
  return -1;
}
static void arp_add(u32 ipaddr,const u8 *m){
  for(int i=0;i<arp_n;i++) if(arp_ip[i]==ipaddr){ for(int j=0;j<6;j++) arp_mac[i][j]=m[j]; return; }
  if(arp_n<ARP_N){ arp_ip[arp_n]=ipaddr; for(int j=0;j<6;j++) arp_mac[arp_n][j]=m[j]; arp_n++; }
}
static void arp_request(u32 tip){
  u8 frame[64]; u32 off=0;
  for(int i=0;i<6;i++) frame[off++]=0xFF;
  for(int i=0;i<6;i++) frame[off++]=mac[i];
  frame[off++]=0x08; frame[off++]=0x06;
  /* arp */
  frame[off++]=0x00; frame[off++]=0x01; frame[off++]=0x08; frame[off++]=0x00;
  frame[off++]=6; frame[off++]=4;
  frame[off++]=0x00; frame[off++]=0x01;
  for(int i=0;i<6;i++) frame[off++]=mac[i];
  for(int i=0;i<4;i++) frame[off++]=(ip>>(8*(3-i)))&0xFF;
  for(int i=0;i<6;i++) frame[off++]=0x00;
  for(int i=0;i<4;i++) frame[off++]=(tip>>(8*(3-i)))&0xFF;
  send_frame(frame,off);
}
static void ip_send(u32 dst,u8 proto,const u8 *payload,u32 plen){
  u8 macdst[6];
  if(arp_lookup(dst,macdst)!=0){ arp_request(dst); /* best effort */ for(int i=0;i<6;i++) macdst[i]=0xFF; }
  u8 frame[1536]; u32 off=0;
  for(int i=0;i<6;i++) frame[off++]=macdst[i];
  for(int i=0;i<6;i++) frame[off++]=mac[i];
  frame[off++]=0x08; frame[off++]=0x00;
  u8 *iph=frame+off; off+=20;
  iph[0]=0x45; iph[1]=0;
  *(u16*)(iph+2)=20+plen;
  *(u16*)(iph+4)=0x1234; *(u16*)(iph+6)=0x4000;
  iph[8]=64; iph[9]=proto;
  *(u32*)(iph+12)=ip; *(u32*)(iph+16)=dst;
  *(u16*)(iph+10)=checksum(iph,20);
  for(u32 i=0;i<plen;i++) frame[off++]=payload[i];
  send_frame(frame,off);
}
void net_init(void){ rtl_init(); }
void net_poll(void){
  u8 buf[1536];
  int n=rtl_recv(buf,1536);
  if(n<14) return;
  u16 ethertype=(buf[12]<<8)|buf[13];
  if(ethertype==0x0806){
    /* ARP */
    if(buf[20]==0x00 && buf[21]==0x02){
      u32 sip=(buf[28]<<24)|(buf[29]<<16)|(buf[30]<<8)|buf[31];
      arp_add(sip,&buf[22]);
    }
  } else if(ethertype==0x0800){
    u8 *iph=buf+14;
    u8 proto=iph[9];
    u32 src=(iph[12]<<24)|(iph[13]<<16)|(iph[14]<<8)|iph[15];
    u32 dst=(iph[16]<<24)|(iph[17]<<16)|(iph[18]<<8)|iph[19];
    if(dst!=ip && dst!=0xFFFFFFFF) return;
    u8 *payload=iph+20;
    if(proto==1){
      /* ICMP: if echo request, reply */
      if(payload[0]==8){
        payload[0]=0; /* echo reply */
        /* recompute checksum */
        *(u16*)(payload+2)=0;
        *(u16*)(payload+2)=checksum(payload, n-34);
        ip_send(src,1,payload,n-34);
      }
    } else if(proto==17){
      /* UDP */
      u16 dport=(payload[2]<<8)|payload[3];
      (void)dport;
    } else if(proto==6){
      /* TCP: basic SYN-ACK not implemented */
    }
  }
}
int net_send_udp(u32 dst_ip,u16 dst_port,const u8 *data,u32 len){
  u8 payload[1500];
  /* udp header */
  *(u16*)(payload+0)=1234;
  *(u16*)(payload+2)=dst_port;
  *(u16*)(payload+4)=8+len;
  *(u16*)(payload+6)=0;
  for(u32 i=0;i<len;i++) payload[8+i]=data[i];
  ip_send(dst_ip,17,payload,8+len);
  return 0;
}
int net_tcp_connect(u32 dst_ip,u16 dst_port){
  u8 payload[20];
  /* TCP header: src port 1234, dst, seq, ack, offset/flags SYN */
  *(u16*)(payload+0)=1234; *(u16*)(payload+2)=dst_port;
  *(u32*)(payload+4)=0x00000001; *(u32*)(payload+8)=0;
  payload[12]=0x50; payload[13]=0x02; /* SYN */
  *(u16*)(payload+14)=1024; *(u16*)(payload+16)=0; *(u32*)(payload+17)=0;
  ip_send(dst_ip,6,payload,20);
  return 0;
}
int net_dns_resolve(const char *host,u32 *ip){
  /* send DNS query to dns server */
  u8 q[128]; u32 qn=0;
  /* header */
  *(u16*)(q+0)=0x1234; *(u16*)(q+2)=0x0100; *(u16*)(q+4)=1; *(u16*)(q+6)=0; *(u16*)(q+8)=0; *(u16*)(q+10)=0; qn=12;
  /* encode host */
  const char *p=host;
  while(*p){
    const char *dot=p;
    while(*dot && *dot!='.') dot++;
    int lablen=dot-p;
    q[qn++]=lablen;
    for(int i=0;i<lablen;i++) q[qn++]=p[i];
    p=(*dot=='.')? dot+1 : dot;
    if(*dot=='\0') break;
  }
  q[qn++]=0;
  *(u16*)(q+qn)=1; qn+=2; /* A */
  *(u16*)(q+qn)=1; qn+=2; /* IN */
  net_send_udp(dns,53,q,qn);
  /* cannot receive easily; return failure */
  (void)ip;
  return -1;
}
int net_dhcp(void){
  u8 data[4]={0x01,0x02,0x03,0x04};
  /* broadcast */
  ip_send(0xFFFFFFFF,17,data,4);
  return 0;
}
int net_ping(u32 dst_ip){
  u8 payload[8];
  payload[0]=8; payload[1]=0; *(u16*)(payload+2)=0; *(u16*)(payload+4)=0x0001; *(u16*)(payload+6)=0x0001;
  *(u16*)(payload+2)=checksum(payload,8);
  ip_send(dst_ip,1,payload,8);
  return 0;
}
