/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atof.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

static float	ft_atof_frac(const char **s)
{
	float	frac;
	float	div;

	frac = 0.0f;
	div = 1.0f;
	while (**s >= '0' && **s <= '9')
	{
		frac = frac * 10.0f + (**s - '0');
		div *= 10.0f;
		(*s)++;
	}
	return (frac / div);
}

float	ft_atof(const char *s)
{
	float	sign;
	float	num;

	sign = 1.0f;
	num = 0.0f;
	while (*s == ' ' || *s == '\t' || *s == '\n')
		s++;
	if (*s == '-' || *s == '+')
	{
		if (*s == '-')
			sign = -1.0f;
		s++;
	}
	while (*s >= '0' && *s <= '9')
	{
		num = num * 10.0f + (*s - '0');
		s++;
	}
	if (*s == '.' || *s == ',')
	{
		s++;
		num += ft_atof_frac(&s);
	}
	return (sign * num);
}
