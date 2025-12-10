NASM    = nasm
LD      = ld
CC      = gcc
GENISO  = genisoimage

CFLAGS  = -m32 -ffreestanding -fno-stack-protector -fno-builtin

SRC_DIR  = source
DRV_DIR  = drivers
ISO_DIR  = iso
BOOT_DIR = $(ISO_DIR)/boot
GRUB_DIR = $(BOOT_DIR)/grub

KERNEL_ELF = $(BOOT_DIR)/kernel.elf
ISO_IMAGE  = os.iso

OBJS = $(SRC_DIR)/loader.o $(SRC_DIR)/kernel.o $(DRV_DIR)/framebuffer.o

# -----------------------
# default target
# -----------------------
all: $(ISO_IMAGE)

# -----------------------
# assemble loader.asm
# -----------------------
$(SRC_DIR)/loader.o: $(SRC_DIR)/loader.asm
	$(NASM) -f elf $< -o $@

# -----------------------
# compile kernel.c
# -----------------------
$(SRC_DIR)/kernel.o: $(SRC_DIR)/kernel.c
	$(CC) $(CFLAGS) -c $< -o $@

# -----------------------
# compile framebuffer.c
# -----------------------
$(DRV_DIR)/framebuffer.o: $(DRV_DIR)/framebuffer.c $(DRV_DIR)/framebuffer.h
	$(CC) $(CFLAGS) -c $< -o $@

# -----------------------
# link kernel.elf
# -----------------------
$(KERNEL_ELF): $(OBJS) $(SRC_DIR)/link.ld
	$(LD) -T $(SRC_DIR)/link.ld -melf_i386 $(OBJS) -o $@

# -----------------------
# build ISO using GRUB
# -----------------------
$(ISO_IMAGE): $(KERNEL_ELF)
	$(GENISO) -R \
	  -b boot/grub/stage2_eltorito \
	  -no-emul-boot \
	  -boot-load-size 4 \
	  -A os \
	  -input-charset utf8 \
	  -quiet \
	  -boot-info-table \
	  -o $(ISO_IMAGE) \
	  $(ISO_DIR)

# -----------------------
# run OS using QEMU (curses mode — works on SSH)
# -----------------------
run: $(ISO_IMAGE)
	qemu-system-i386 \
	  -display curses \
	  -monitor telnet::45450,server,nowait \
	  -serial mon:stdio \
	  -boot d -cdrom $(ISO_IMAGE) \
	  -m 32 -d cpu -D logQ.txt

# -----------------------
# clean all generated files
# -----------------------
clean:
	rm -f $(SRC_DIR)/*.o $(DRV_DIR)/*.o $(KERNEL_ELF) $(ISO_IMAGE) logQ.txt