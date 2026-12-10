#ifndef PRINTK_H
# define PRINTK_H

/*
 * ft_printf porté pour le kernel (depuis ton ft_printf de libft, 2023).
 * Changements par rapport à l'original :
 *   - sortie : write(1,...) remplacé par vga_putchar / vga_putstr
 *   - va_list passé par POINTEUR aux helpers (obligatoire en 32 bits)
 *   - headers libc (unistd/stdlib/stdio) remplacés par stdarg/stddef + vga.h
 *   - %x/%u/%p passent par une conversion NON signée (ft_digit_u)
 */

# include <stdarg.h>   /* va_list, va_start, va_arg : fournis par gcc (freestanding) */
# include <stddef.h>   /* size_t, NULL : fournis par gcc (freestanding) */
# include "vga.h"      /* vga_putchar / vga_putstr */

int		ft_printk(const char *str, ...);
size_t	ft_format(char c, va_list *args);

size_t	ft_putchar(int c);
size_t	ft_putstr(const char *str);
size_t	ft_digit(long nbr, int base);
size_t	ft_digit_u(unsigned long nbr, unsigned long base, int uppercase);
size_t	ft_format_ptr(va_list *args, size_t len);
size_t	ft_format_str(va_list *args, size_t len);

#endif
