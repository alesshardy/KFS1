ISO       = kernel.iso
BUILD     = build
ISO_DIR   = $(BUILD)/iso
KERNEL    = $(BUILD)/kernel.bin

CC        = gcc
AS        = nasm
LD        = ld

# -m32                 : compile en 32 bits (architecture i386 imposée par le sujet)
# -ffreestanding       : pas d'OS ni de libc en dessous, le code doit se suffire à lui-même
# -fno-builtin         : gcc ne remplace pas nos fonctions (strlen...) par ses versions internes
# -fno-stack-protector : désactive la protection de stack, qui dépend de la libc
# -fno-pie             : code à adresse fixe (le kernel est chargé à 1 Mo), pas relocalisable
# -nostdlib            : ne relie pas la bibliothèque standard ni les fichiers de démarrage du système
# -nodefaultlibs       : ne relie aucune bibliothèque par défaut du système
# -Wall -Wextra -Werror: warnings activés et traités comme des erreurs
# -Iinclude            : cherche les headers (.h) dans le dossier include/
CFLAGS    = -m32 -ffreestanding -fno-builtin -fno-stack-protector -fno-pie \
            -nostdlib -nodefaultlibs -Wall -Wextra -Werror -Iinclude

# -f elf32 : produit un fichier objet ELF 32 bits, compatible avec ld en mode i386
ASFLAGS   = -f elf32

# -m elf_i386   : produit un binaire ELF 32 bits pour i386
# -T linker.ld  : utilise notre propre linker script, pas celui du système
# -nostdlib     : ne relie aucune bibliothèque du système
LDFLAGS   = -m elf_i386 -T linker.ld -nostdlib

ASM_SRCS  = src/boot.asm
C_SRCS    = src/kernel.c src/vga.c src/kstring.c src/printk.c src/keyboard.c

# transforme src/xxx.asm et src/xxx.c en build/xxx.o
OBJS      = $(ASM_SRCS:src/%.asm=$(BUILD)/%.o) $(C_SRCS:src/%.c=$(BUILD)/%.o)

all: $(ISO)

# 3. prépare le dossier de l'ISO, puis fabrique l'image bootable avec GRUB dedans
#    (options : compression, sans traductions/polices/thèmes, modules minimum → ISO légère)
$(ISO): $(KERNEL) grub.cfg
	mkdir -p $(ISO_DIR)/boot/grub
	cp $(KERNEL) $(ISO_DIR)/boot/kernel.bin
	cp grub.cfg $(ISO_DIR)/boot/grub/grub.cfg
	grub2-mkrescue -o $(ISO) $(ISO_DIR) --compress=xz --locales="" --fonts="" \
		--themes="" --install-modules="normal multiboot"

# 2. link : relie tous les .o en un seul kernel.bin, selon linker.ld
$(KERNEL): $(OBJS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

# 1a. assemble chaque fichier .asm en .o
$(BUILD)/%.o: src/%.asm
	mkdir -p $(BUILD)
	$(AS) $(ASFLAGS) $< -o $@

# 1b. compile chaque fichier .c en .o
$(BUILD)/%.o: src/%.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

# lance le kernel dans QEMU (recompile si besoin)
run: $(ISO)
	qemu-system-i386 -cdrom $(ISO)

clean:
	rm -rf $(BUILD)

fclean: clean
	rm -f $(ISO)

re: fclean all

.PHONY: all run clean fclean re