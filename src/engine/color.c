/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static int	ft_clamp(int value, int min, int max)
{
	if (value < min)
		return (min);
	if (value > max)
		return (max);
	return (value);
}

uint32_t	ft_rgba(int r, int g, int b, int a)
{
	r = ft_clamp(r, 0, 255);
	g = ft_clamp(g, 0, 255);
	b = ft_clamp(b, 0, 255);
	a = ft_clamp(a, 0, 255);
	return (((uint32_t)a << 24) | ((uint32_t)r << 16)
		| ((uint32_t)g << 8) | (uint32_t)b);
}

uint32_t	ft_rgb(int r, int g, int b)
{
	return (ft_rgba(r, g, b, 255));
}

int	ft_mix(int src, int dst, int alpha)
{
	return ((src * alpha + dst * (255 - alpha)) / 255);
}
