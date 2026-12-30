ASM = nasm
CC = gcc
LD = ld

CFLAGS = -m32 -ffreestanding -fno-stack-protector -fno-pie -nostdlib -O2 -Wall -Wextra
LDFLAGS = -m elf_i386 -T linker.ld

all: mios.iso

boot.o: boot.asm
	$(ASM) -f elf32 boot.asm -o boot.o

kernel.o: kernel.c
	$(CC) $(CFLAGS) -c kernel.c -o kernel.o

kernel.bin: boot.o kernel.o linker.ld
	$(LD) $(LDFLAGS) -o kernel.bin boot.o kernel.o

mios.iso: kernel.bin grub.cfg
	mkdir -p isodir/boot/grub
	cp kernel.bin isodir/boot/kernel.bin
	cp grub.cfg isodir/boot/grub/grub.cfg
	grub-mkrescue -o mios.iso isodir

clean:
	rm -rf boot.o kernel.o kernel.bin isodir mios.iso
