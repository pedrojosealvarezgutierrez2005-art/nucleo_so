CC=gcc
AS=nasm
CFLAGS=-m32 -std=c11 -ffreestanding -O2 -Wall -Wextra -Iinclude
LDFLAGS=-nostdlib -static -no-pie -T linker.ld
OBJS=boot/boot.o kernel/kernel.o kernel/memory.o kernel/paging.o kernel/sched.o drivers/vga.o drivers/serial.o drivers/timer.o drivers/ata.o drivers/audio.o drivers/vesa.o drivers/rtl8139.o drivers/uhci.o fs/fat.o fs/ext4.o fs/iso9660.o net/net.o gui/gui.o wm/wm.o toolkit/toolkit.o init/init.o pkg/pkg.o apps/shell.o apps/editor.o apps/fileman.o apps/imgview.o apps/browser.o apps/wine_stub.o
all: nucleo.bin
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
nucleo.bin: $(OBJS)
	$(CC) -m32 $(LDFLAGS) $(OBJS) -o nucleo.bin
clean:
	rm -f $(OBJS) nucleo.bin
