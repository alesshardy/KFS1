MBALIGN  equ 1 << 0              ; demande à GRUB d'aligner les modules sur 4 Ko
MEMINFO  equ 1 << 1              ; demande à GRUB de fournir la carte mémoire
FLAGS    equ MBALIGN | MEMINFO
MAGIC    equ 0x1BADB002          ; la signature que GRUB cherche
CHECKSUM equ -(MAGIC + FLAGS)    ; MAGIC + FLAGS + CHECKSUM doit faire 0

section .multiboot
align 4                          ; le header doit être aligné sur 4 octets
    dd MAGIC
    dd FLAGS
    dd CHECKSUM

section .bss
align 16
stack_bottom:
    resb 16384                   ; réserve 16 Ko, sans les écrire dans le binaire
stack_top:

section .text
global _start                    ; rend _start visible pour le linker
extern kernel_main               ; fonction définie dans ton fichier C

_start:
    mov esp, stack_top           ; on a enfin une stack
    call kernel_main             ; on passe au C

    cli                          ; si kernel_main retourne : désactive les interruptions
.hang:
    hlt                          ; met le CPU en pause
    jmp .hang                    ; au cas où il serait réveillé quand même