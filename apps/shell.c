#include "types.h"
#include "serial.h"
void shell_main(void){
  serial_puts("Nucleo shell> ");
  while(1) __asm__ volatile("hlt");
}
