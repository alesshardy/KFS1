#include "io.h"
#include "vga.h"
#include "keyboard.h"

static const char	keymap[128] = {
	0,    0,    '1',  '2',  '3',  '4',  '5',  '6',	/* 0x00 - 0x07 */
	'7',  '8',  '9',  '0',  '-',  '=',  '\b', ' ',	/* 0x08 - 0x0F */
	'q',  'w',  'e',  'r',  't',  'y',  'u',  'i',	/* 0x10 - 0x17 */
	'o',  'p',  '[',  ']',  '\n', 0,    'a',  's',	/* 0x18 - 0x1F */
	'd',  'f',  'g',  'h',  'j',  'k',  'l',  ';',	/* 0x20 - 0x27 */
	'\'', '`',  0,    '\\', 'z',  'x',  'c',  'v',	/* 0x28 - 0x2F */
	'b',  'n',  'm',  ',',  '.',  '/',  0,    '*',	/* 0x30 - 0x37 */
	0,    ' ',								/* 0x38 - 0x39 */
};

static uint8_t	keyboard_read_scancode(void) {
	while (!(inb(0x64) & 1))
		;
	return (inb(0x60));
}

char	keyboard_getchar(void) {
	while (1) {
		uint8_t scancode = keyboard_read_scancode();
		if (scancode >= 128)
			continue;
		if (keymap[scancode] == '\b') {
			keyboard_delete_char();
			continue;
		}
		if (scancode >= 0x3B && scancode <= 0x3E) {    // F1 à F4
			vga_switch_screen(scancode - 0x3B);        // 0x3B → écran 0, 0x3C → écran 1...
			continue;
		}
		if (keymap[scancode])
			return (keymap[scancode]);
	}
}