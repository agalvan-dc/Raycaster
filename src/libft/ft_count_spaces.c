
#include "libft.h"

size_t	ft_count(char *str)
{
    size_t	i;

    i = 0;
    while (str[i] != ' ' && str[i])
	i++;
    return i;
}
