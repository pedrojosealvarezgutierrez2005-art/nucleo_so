#include "init.h"
#include "serial.h"
#include "types.h"
static void start_service(const char *name){ serial_puts("starting "); serial_puts(name); serial_puts("\n"); }
void init_main(void){
  serial_puts("init: runlevel 3\n");
  start_service("network");
  start_service("gui");
  while(1) __asm__ volatile("hlt");
}
