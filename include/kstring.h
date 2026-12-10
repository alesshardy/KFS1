#ifndef KSTRING_H
# define KSTRING_H

# include <stddef.h>

size_t	k_strlen(const char *s);
int		k_strcmp(const char *s1, const char *s2);
void	*k_memset(void *s, int c, size_t n);
void	*k_memcpy(void *dest, const void *src, size_t n);

#endif