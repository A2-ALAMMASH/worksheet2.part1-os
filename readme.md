# Worksheet 2 – Part 1  
Simple 32-bit Kernel with Framebuffer Output

## 1. Overview
This project implements a minimal 32-bit x86 kernel that boots using **GRUB** (Multiboot v1).  
After boot, the kernel prints text to the screen using a custom **framebuffer driver**, and evaluates a few simple C functions.

This completes all required tasks for **Worksheet 2 – Part 1**.

---

## 2. Project Structure

![alt text](<Screenshot 2025-12-10 103815.png>)


**Main components:**
- `loader.asm` — Multiboot header + stack setup + jump to C
- `kernel.c` — main kernel code and math functions
- `framebuffer.c/h` — simple VGA text-mode driver
- `link.ld` — linker script mapping kernel to 1MB
- `Makefile` — builds kernel.elf and creates bootable ISO
- `menu.lst` — GRUB configuration

---

## 3. How to Build

Requires:
- `gcc` (32-bit)
- `nasm`
- `ld`
- `genisoimage`
- `qemu-system-i386`
- `make`

Build the OS:


make
This produces:
iso/boot/kernel.elf
os.iso

Clean build files:
make clean
## 4. How to Run (SSH-friendly)
The provided Makefile uses QEMU in curses mode, which works without GUI:
make run

Typical output:

Tiny OS kernel is running.
Framebuffer driver test:

sum_of_three(1, 2, 3) = 6
max_of_three(10, 20, 5) = 20
min_of_three(-3, 7, 2) = -3

Done. Halting CPU...

## 5. What the Kernel Does

1. Initializes the framebuffer

Clears screen → sets color → positions cursor.

2. Runs 3 simple C functions

sum_of_three

max_of_three

min_of_three

3. Prints results to the screen using VGA memory

4. Halts the CPU in a safe loop


## 6. GRUB Boot Setup

menu.lst:

default=0
timeout=0

title os
kernel /boot/kernel.elf

stage2_eltorito: is the GRUB bootloader used by genisoimage.


## 7. Screenshoots
![alt text](<Screenshot 2025-12-10 105258.png>)

![alt text](<Screenshot 2025-12-10 105347.png>)

![alt text](<Screenshot 2025-12-10 091935.png>)


## 8. Conclusion

This project provides a clean and minimal Multiboot-compatible kernel with:

custom framebuffer output

simple arithmetic functions

clean GRUB boot process

fully automated build system

It successfully satisfies all requirements for Worksheet 2 – Part1