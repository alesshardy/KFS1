#include <stdint.h>
#include "keyboard.h"

static const char keymap[128] = {
    0,   27,  '1', '2', '3', '4', '5', '6', '7', '8',   // 0x00-0x09
    '9', '0', '-', '=', '\b','\t','q', 'w', 'e', 'r',    // 0x0A-0x13
    't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n', 0,     // 0x14-0x1D  (0x1D = Ctrl)
    'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';',    // 0x1E-0x27
    '\'','`', 0,  '\\','z', 'x', 'c', 'v', 'b', 'n',     // 0x28-0x31  (0x2A = Shift gauche)
    'm', ',', '.', '/', 0,   '*', 0,   ' ',              // 0x32-0x39  (0x36 Shift, 0x38 Alt, 0x39 Espace)
    // le reste (jusqu'à 127) reste à 0 automatiquement
};

static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

uint8_t keyboard_read_scancode(void) {
    while (!(inb(0x64) & 1))     // tant que le bit 0 du statut est à 0 → rien de prêt, on boucle
        ;                         // attente active (polling)
    return inb(0x60);             // une touche est prête → on lit le scancode
}

char keyboard_scancode_to_char(uint8_t scancode) {
    if (scancode >= 128)        // bit 7 allumé = RELÂCHEMENT (ou hors table) → rien
        return 0;
    return keymap[scancode];    // 0 si touche non imprimable
}
