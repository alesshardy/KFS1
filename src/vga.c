#include <stdint.h>
#include "vga.h"



/***** Multi SCREEN *****/
#define NB_SCREENS 3

static uint16_t screens[NB_SCREENS][80 * 25];  // le contenu sauvegardé de chaque écran
static int      saved_row[NB_SCREENS];
static int      saved_col[NB_SCREENS];
static uint8_t  saved_color[NB_SCREENS];
static int      current = 0;                     // écran affiché actuellement
/**********************/

static volatile uint16_t *vga = (volatile uint16_t *)0xB8000;
static uint8_t  color  = 0x0F;
static int      row    = 0;
static int      column = 0;

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static void vga_update_cursor(void) {
    uint16_t pos = row * 80 + column;

    outb(0x3D4, 0x0F);            // "je vais écrire le registre 0x0F" (octet bas)
    outb(0x3D5, pos & 0xFF);      // la valeur : les 8 bits bas de pos

    outb(0x3D4, 0x0E);            // "registre 0x0E" (octet haut)
    outb(0x3D5, (pos >> 8) & 0xFF); // les 8 bits hauts de pos
}


static void vga_scroll(void) {
	// remonte les lignes vers le haut
	for (int i = 0; i < 24; i++) {
		for (int j = 0; j < 80; j++) {
			vga[i * 80 + j] = vga[(i + 1) * 80 + j];
		}
	}
	// efface la dernière ligne
	for (int j = 0; j < 80; j++) {
		vga[24 * 80 + j] = ' ' | (color << 8);
	}
	row--;
}


void vga_setcolor(uint8_t fg, uint8_t bg) {
    color = fg | (bg << 4);     // texte dans les 4 bits bas, fond dans les 4 hauts
}


void	vga_clear(void) {
	for (int i = 0; i < 25; i++) {
		for (int j = 0; j < 80; j++) {
			vga[i * 80 + j] = ' ' | (color << 8);
		}
	}
	row = 0;
	column = 0;

	vga_update_cursor();
}

void	vga_putchar(char c) {
	
	if (c == '\n') { // nouvelle ligne
		row++;
		column = 0;
	} else if (c == '\b') { // backspace
		if (column > 0) {
			column--;
		} else if (row > 0) {
			row--;
			column = 79;
		}
		vga[row * 80 + column] = ' ' | (color << 8);
	} else { // caractère normal
		vga[row * 80 + column] = (uint8_t)c | (color << 8);
		column++;
		
		if (column == 80) {
			row++;
			column = 0;
		}
	}
	if (row == 25) { // on a dépassé la dernière ligne → scroll
		vga_scroll();
	}
	vga_update_cursor(); // on met à jour la position du curseur
}

void	vga_putstr(const char *str) {
	while (*str) {
		vga_putchar(*str);
		str++;
	}
}

/***** Multi SCREEN *****/
void vga_screens_init(void) {
    for (int s = 0; s < NB_SCREENS; s++) {
        for (int i = 0; i < 80 * 25; i++)
            screens[s][i] = ' ' | (0x07 << 8);  // écran vide, gris sur noir
        saved_row[s] = 0;
        saved_col[s] = 0;
        saved_color[s] = 0x0F;
    }
}

void vga_switch(int n) {
    if (n < 0 || n >= NB_SCREENS || n == current)
        return;                                  // rien à faire

    // 1) SAUVEGARDER l'écran courant : 0xB8000 → mémoire, + son curseur
    for (int i = 0; i < 80 * 25; i++)
        screens[current][i] = vga[i];
    saved_row[current]   = row;
    saved_col[current]   = column;
    saved_color[current] = color;

    // 2) CHARGER l'écran cible : mémoire → 0xB8000, + son curseur
    for (int i = 0; i < 80 * 25; i++)
        vga[i] = screens[n][i];
    row    = saved_row[n];
    column = saved_col[n];
    color  = saved_color[n];

    current = n;
    vga_update_cursor();                         // replace le curseur matériel
}
