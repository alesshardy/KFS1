#include "vga.h"
#include "printk.h"
#include "kstring.h"

static size_t	ft_count_unsigned(unsigned int n)
{
	size_t	count;
	unsigned int	nb;

	count = 0;
	nb = n;
	if (nb == 0)
		return (1);
	while (nb > 0)
	{
		nb /= 10;
		count++;
	}
	return (count);
}

static void	ft_unsigned_nbr(unsigned int nb)
{
	if (nb >= 10)
	{
		ft_unsigned_nbr(nb / 10);
		ft_unsigned_nbr(nb % 10);
	}
	else
		vga_putchar(nb + '0');
}

static int	ft_unsigned(va_list *arg)
{
	unsigned int	u;

	u = (unsigned int)va_arg(*arg, unsigned int);
	ft_unsigned_nbr(u);
	return (ft_count_unsigned(u));
}


static int	ft_count_putnbr_base(unsigned int nbr)
{
	int		count;

	count = 0;
	if (nbr == 0)
		return (1);
	while (nbr > 0)
	{
		nbr = nbr / 16;
		count++;
	}
	return (count);
}

static void	ft_putnbr_base(unsigned int nbr, char *base)
{
	if (nbr >= 16)
	{
		ft_putnbr_base(nbr / 16, base);
		ft_putnbr_base(nbr % 16, base);
	}
	else
		vga_putchar(base[nbr]);
}

static int	ft_hexa_min(va_list *arg)
{
	unsigned int	x;

	x = (unsigned int)va_arg(*arg, unsigned int);
	ft_putnbr_base(x, "0123456789abcdef");
	return (ft_count_putnbr_base(x));
}

static int	ft_hexa_maj(va_list *arg)
{
	unsigned int	xx;

	xx = (unsigned int)va_arg(*arg, unsigned int);
	ft_putnbr_base(xx, "0123456789ABCDEF");
	return (ft_count_putnbr_base(xx));
}

static int	ft_pointeur(va_list *arg)
{
	unsigned int	n;

	n = (unsigned int)va_arg(*arg, void *);
	if (n == 0) {
		vga_putstr("(nil)");
		return (k_strlen("(nil)"));
	}
	vga_putstr("0x");
	ft_putnbr_base(n, "0123456789abcdef");
	return (ft_count_putnbr_base(n) + 2);
}

static size_t	ft_count_sign(int n)
{
	size_t	count;
	unsigned int	nb;

	count = 0;
	if (n < 0) {
		count++;
		nb = -(unsigned int)n;
	}
	else
		nb = n;
	if (nb == 0)
		return (1);
	while (nb > 0)
	{
		nb /= 10;
		count++;
	}
	return (count);
}

static void	ft_putnbr(int n)
{
	unsigned int	nb;

	if (n < 0)
	{
		vga_putchar('-');
		nb = -(unsigned int)n;
	}
	else
		nb = n;
	if (nb >= 10)
	{
		ft_putnbr(nb / 10);
		ft_putnbr(nb % 10);
	}
	else
		vga_putchar(nb + '0');
}

static int	ft_int(va_list *arg)
{
	int	d;

	d = va_arg(*arg, int);
	ft_putnbr(d);
	return (ft_count_sign(d));
}

static int	ft_search_arg(va_list *arg, char c)
{
	if (c == 'c') {
		vga_putchar(va_arg(*arg, int));
		return (1);
	}
	if (c == 's') {
		const char *str = va_arg(*arg, const char *);
		if (!str)
			str = "(null)";
		vga_putstr(str);
		return (k_strlen(str));
	}
	if (c == 'p')
		return (ft_pointeur(arg));
	if (c == 'd' || c == 'i')
		return (ft_int(arg));
	if (c == 'u')
		return (ft_unsigned(arg));
	if (c == 'x')
		return (ft_hexa_min(arg));
	if (c == 'X')
		return (ft_hexa_maj(arg));
	if (c == '%') {
		vga_putchar('%');
		return (1);
	}
	return (0);
}

int	printk(const char *format, ...)
{
	va_list	arg;
	int		i;
	int		count;

	va_start(arg, format);
	i = 0;
	count = 0;
	while (format[i])
	{
		if (format[i] == '%')
		{
			if (format[i + 1] == '\0') break;
			count += ft_search_arg(&arg, format[i + 1]);
			i++;
		}
		else
		{
			vga_putchar(format[i]);
			count++;
		}
		i++;
	}
	va_end(arg);
	return (count);
}