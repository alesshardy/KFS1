#ifndef VGA_H
# define VGA_H

# include "types.h"

enum vga_color {
	VGA_BLACK = 0,
	VGA_BLUE = 1,
	VGA_GREEN = 2,
	VGA_CYAN = 3,
	VGA_RED = 4,
	VGA_MAGENTA = 5,
	VGA_BROWN = 6,
	VGA_LIGHT_GREY = 7,
	VGA_DARK_GREY = 8,
	VGA_LIGHT_BLUE = 9,
	VGA_LIGHT_GREEN = 10,
	VGA_LIGHT_CYAN = 11,
	VGA_LIGHT_RED = 12,
	VGA_LIGHT_MAGENTA = 13,
	VGA_YELLOW = 14,
	VGA_WHITE = 15,
};

typedef struct s_screen {
	uint16_t	buffer[80 * 25];
	uint8_t	color;
	int	row;
	int	column;
} t_screen; 

void	vga_set_color(enum vga_color fg, enum vga_color bg);
void	vga_set_cursor(void);
void	keyboard_delete_char(void);
void	vga_clear(void);
void	vga_init(void);
void	vga_switch_screen(int n);
void	vga_putchar(char c);
void	vga_putstr(const char *str);

#endif