#include "vga.h"
#include "printk.h"
#include "keyboard.h"

void	kernel_main(void) {
	char	*s = "42";

	vga_clear();
	vga_init();
	vga_set_color(VGA_YELLOW, VGA_BROWN);
	printk("%s\n", s);
	while (1)
		vga_putchar(keyboard_getchar());
}