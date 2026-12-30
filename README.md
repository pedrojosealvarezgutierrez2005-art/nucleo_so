# Nucleo SO

Sistema operativo educativo en C y ensamblador x86 de 32 bits.

## Compilación
```bash
make
```

## Prueba en QEMU
```bash
qemu-system-i386 -kernel nucleo.bin
```

## Estructura
- boot/: arranque Multiboot
- kernel/: memoria, paging, scheduler
- drivers/: VGA, serial, ATA, audio, red, USB, VESA
- fs/: FAT, ext4 (lectura), ISO9660
- net/: pila de red
- gui/wm/toolkit/: servidor gráfico
- init/: init y servicios
- pkg/: gestor de paquetes
- apps/: aplicaciones

## Notas
Algunos componentes son versiones educativas o stubs documentados.
EOF