#include "types.h"
__attribute__((section(".multiboot"))) static const unsigned int mb[] = {0x1BADB002,0x00000003, -(0x1BADB002+0x00000003)};
void kernel_main(u32,u32*);
char stack[16384] __attribute__((aligned(16)));
__asm__(".global stack_top\n.equ stack_top, stack + 16384");
__attribute__((naked)) void _start(void){
  __asm__ volatile(
    "cli\n"
    "movl $stack_top, %esp\n"
    "pushl %ebx\n"
    "pushl %eax\n"
    "call kernel_main\n"
    "cli\n"
    "1: hlt\n"
    "jmp 1b\n"
  );
}
