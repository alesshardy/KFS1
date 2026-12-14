#include "vga.h"
#include "io.h"

static volatile uint16_t *vga = (volatile uint16_t *)0xB8000;
static t_screen	screens[4] = {
	{ .color = 0x0F, .row = 0, .column = 0 },
	{ .color = 0x0F, .row = 0, .column = 0 },
	{ .color = 0x0F, .row = 0, .column = 0 },
	{ .color = 0x0F, .row = 0, .column = 0 },
};
static int		current = 0;

static void	vga_scroll(void) {
	for (int i = 0; i < 24; i++) {
		for (int j = 0; j < 80; j++) {
			vga[i * 80 + j] = vga[(i + 1) * 80 + j];
		}
	}

	for (int k = 0; k < 80; k++)
		vga[24 * 80 + k] = ' ' | (0x0F << 8);

	screens[current].row = 24;
}

static void	vga_newline(void) {
	screens[current].column = 0;
	screens[current].row++;
	if (screens[current].row == 25)
		vga_scroll();
}

void	vga_set_color(enum vga_color fg, enum vga_color bg) {
	screens[current].color = fg | (bg << 4);
}

void	vga_set_cursor(void) {
	uint16_t	pos = screens[current].row * 80 + screens[current].column;
	outb(0x3D4, 0x0F);
	outb(0x3D5, pos);
	outb(0x3D4, 0x0E);
	outb(0x3D5, (pos >> 8) & 0xFF);
}

void	keyboard_delete_char(void) {
	if (screens[current].row == 0 && screens[current].column == 0) return;
	if (screens[current].column == 0) {
		screens[current].row--;
		for (int i = 79; i >= 0; i--) {
			if ((uint8_t)vga[screens[current].row * 80 + i] != ' ') {
				screens[current].column = i + 1;
				break;
			}
		}
	}
	if (screens[current].column > 0)
		screens[current].column--;
	vga[screens[current].row * 80 + screens[current].column] = ' ' | (screens[current].color << 8);
	vga_set_cursor();
}

void	vga_clear(void) {
	for (int i = 0; i < 25; i++) {
		for (int j = 0; j < 80; j++) {
			vga[i * 80 + j] = ' ' | (screens[current].color << 8);
		}
	}
	screens[current].row = 0;
	screens[current].column = 0;

	vga_set_cursor();
}

void	vga_init(void) {
	for (int s = 0; s < 4; s++)
		for (int i = 0; i < 80 * 25; i++)
			screens[s].buffer[i] = ' ' | (screens[s].color << 8);
}

void	vga_switch_screen(int n) {
	if (n < 0 || n > 3) return;

	for (int i = 0; i < 25; i++) {
		for (int j = 0; j < 80; j++) {
			screens[current].buffer[i * 80 + j] = vga[i * 80 + j];
			vga[i * 80 + j] = screens[n].buffer[i * 80 + j];
		}
	}

	current = n;
	vga_set_cursor();
}

void	vga_putchar(char c) {
	if (screens[current].row == 25)
		vga_scroll();

	if (c == '\n') {
		vga_newline();
		vga_set_cursor();
		return;
	}

	vga[screens[current].row * 80 + screens[current].column] = (uint8_t)c | (screens[current].color << 8);
	screens[current].column++;

	if (screens[current].column == 80)
		vga_newline();

	vga_set_cursor();
}

void	vga_putstr(const char *str) {
	while (*str) {
		vga_putchar(*str);
		str++;
	}
}