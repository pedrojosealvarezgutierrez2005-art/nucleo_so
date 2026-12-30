#include "vga.h"
#include "serial.h"
#include "memory.h"
#include "paging.h"
#include "timer.h"
#include "sched.h"
#include "ata.h"
#include "types.h"

void kernel_main(u32 magic, u32 *mbi){
  (void)magic; (void)mbi;
  vga_init(); serial_init();
  vga_puts("Nucleo SO arrancado\n"); serial_puts("Nucleo SO arrancado\n");
  paging_init();
  memory_init();
  timer_init(100);
  sched_init();
  vga_puts("Memoria y paging OK\n");
  u8 buf[512];
  if(ata_read_sector(0,buf)==0){ vga_puts("ATA OK\n"); }
  while(1) __asm__ volatile("hlt");
}
