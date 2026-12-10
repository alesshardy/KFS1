#include "vga.h"
#include "keyboard.h"
#include "printk.h"

// Rendu
void	kernel_main(void) {
	vga_screens_init();
	vga_clear();
	vga_setcolor(VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
	vga_putstr("42");
	while (1) {
		uint8_t scancode = keyboard_read_scancode();

		if (scancode == 0x3B) {
			vga_switch(0); // F1
			continue;
		}
		if (scancode == 0x3C) {
			vga_switch(1); // F2
			continue;
		}
		if (scancode == 0x3D) {
			vga_switch(2); // F3
			continue;
		}

		char c = keyboard_scancode_to_char(scancode);
		if (c) {
			vga_putchar(c);
		}
	}
}

// Sans bonus
// void	kernel_main(void) {
// 	vga_clear();
// 	vga_putstr("42");
// }

// Test Scrolling
// void	kernel_main(void) {
// 	vga_clear();
// 	vga_putstr("1\n2\n3\n4\n5\n6\n7\n8\n9\n10\n11\n12\n13\n14\n15\n16\n17\n18\n19\n20\n21\n22\n23\n24\n25\n26\n27\n");
// }

// Test de ft_printk avec différents types de formatage
// void	kernel_main(void) {
// 	vga_clear();
// 	ft_printk("a=%d b=%d x=%x s=%s\n", 10, 20, 0xB8000, "hello");
// }