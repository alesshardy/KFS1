#include "printk.h"

size_t	ft_putchar(int c)
{
	vga_putchar((char)c);
	return (1);
}

size_t	ft_putstr(const char *str)
{
	size_t	len;

	len = 0;
	while (*str)
	{
		vga_putchar(*str);
		++len;
		++str;
	}
	return (len);
}

/* -- conversions de nombres ------------------------------------------------- */

/* signé, base 10 : pour %d / %i */
size_t	ft_digit(long nbr, int base)
{
	size_t	len;

	if (nbr < 0)
	{
		ft_putchar('-');    /* avant : write(1, "-", 1) */
		return (ft_digit(-nbr, base) + 1);
	}
	else if (nbr < base)
		return (ft_putchar("0123456789abcdef"[nbr]));
	else
	{
		len = ft_digit(nbr / base, base);
		return (len + ft_digit(nbr % base, base));
	}
}

/* NON signé, base + majuscule au choix : pour %x %X %u %p
 * (remplace l'ancien (long)va_arg(unsigned int) qui cassait en 32 bits) */
size_t	ft_digit_u(unsigned long nbr, unsigned long base, int uppercase)
{
	const char	*symbols;
	size_t		len;

	if (uppercase)
		symbols = "0123456789ABCDEF";
	else
		symbols = "0123456789abcdef";
	if (nbr < base)
		return (ft_putchar(symbols[nbr]));
	len = ft_digit_u(nbr / base, base, uppercase);
	return (len + ft_digit_u(nbr % base, base, uppercase));
}

/* -- formats %p et %s (va_list par POINTEUR) -------------------------------- */

size_t	ft_format_ptr(va_list *args, size_t len)
{
	unsigned long	ptr;

	ptr = (unsigned long)va_arg(*args, void *);
	if (ptr == 0)
		len += ft_putstr("(nil)");
	else
	{
		len += ft_putstr("0x");
		len += ft_digit_u(ptr, 16, 0);
	}
	return (len);
}

size_t	ft_format_str(va_list *args, size_t len)
{
	char	*str;

	str = va_arg(*args, char *);
	if (str == NULL)
		len += ft_putstr("(null)");
	else
		len += ft_putstr(str);
	return (len);
}

/* -- aiguillage d'un spécificateur (va_list par POINTEUR) ------------------- */

size_t	ft_format(char c, va_list *args)
{
	size_t	len;

	len = 0;
	if (c == 'c')
		len += ft_putchar(va_arg(*args, int));
	else if (c == 's')
		len += ft_format_str(args, len);
	else if (c == 'd' || c == 'i')
		len += ft_digit((long)va_arg(*args, int), 10);
	else if (c == 'x')
		len += ft_digit_u((unsigned int)va_arg(*args, unsigned int), 16, 0);
	else if (c == 'X')
		len += ft_digit_u((unsigned int)va_arg(*args, unsigned int), 16, 1);
	else if (c == 'u')
		len += ft_digit_u((unsigned int)va_arg(*args, unsigned int), 10, 0);
	else if (c == 'p')
		len += ft_format_ptr(args, len);
	else if (c == '%')
		len += ft_putchar('%');             
	return (len);
}

/* -- point d'entrée --------------------------------------------------------- */

int	ft_printk(const char *str, ...)
{
	va_list	args;
	size_t	len;

	if (!str)
		return (-1);
	va_start(args, str);
	len = 0;
	while (*str)
	{
		if (*str == '%')
			len += ft_format(*(++str), &args);
		else
			len += ft_putchar(*str);
		++str;
	}
	va_end(args);
	return ((int)len);
}
