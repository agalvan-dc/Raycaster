/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   floor_pixels2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

uint32_t	ft_carpet_pixel(int x, int y, int seed)
{
	int	n;
	int	fiber;
	int	v;

	n = ft_noise2(x, y, seed);
	fiber = ft_noise2(x * 3, y, seed + 13);
	v = n / 10 - 10;
	if (fiber > 200)
		return (ft_rgb(140 + v, 126 + v, 82 + v));
	return (ft_rgb(118 + v, 104 + v, 68 + v));
}

uint32_t	ft_pool_pixel(int x, int y, int seed)
{
	int	n;
	int	gx;
	int	gy;

	n = ft_noise2(x, y, seed);
	gx = x % 16;
	gy = y % 16;
	if (gx < 1 || gy < 1)
		return (ft_rgb(96 + n / 14, 132 + n / 16, 140 + n / 16));
	if ((gx + gy) % 10 < 2)
		return (ft_rgb(206 + n / 18, 242 + n / 22, 244 + n / 22));
	return (ft_rgb(152 + n / 12, 214 + n / 14, 220 + n / 14));
}

uint32_t	ft_concrete_pixel(int x, int y, int seed)
{
	int	n;
	int	spot;
	int	v;

	n = ft_noise2(x, y, seed);
	spot = ft_noise2(x / 4, y / 4, seed + 29);
	v = n / 9 - 10;
	if (spot < 32)
		return (ft_rgb(70 + v, 68 + v, 64 + v));
	if ((x * 3 + y * 5) % 31 == 0)
		return (ft_rgb(96 + v, 94 + v, 90 + v));
	return (ft_rgb(146 + v, 142 + v, 134 + v));
}

uint32_t	ft_checker_pixel(int x, int y, int seed)
{
	int	n;
	int	c;

	n = ft_noise2(x, y, seed);
	c = ((x / 8) + (y / 8)) % 2;
	if (x % 8 == 0 || y % 8 == 0)
		return (ft_rgb(92 + n / 14, 86 + n / 14, 78 + n / 14));
	if (c)
		return (ft_rgb(226 + n / 12, 214 + n / 12, 198 + n / 12));
	return (ft_rgb(178 + n / 12, 166 + n / 12, 152 + n / 12));
}

uint32_t	ft_metal_pixel(int x, int y, int seed)
{
	int	n;
	int	plate;
	int	v;

	n = ft_noise2(x, y, seed);
	plate = (x / 8 + y / 8) % 2;
	v = n / 11 - 9;
	if (x % 8 < 1 || y % 8 < 1)
		return (ft_rgb(58 + v, 56 + v, 54 + v));
	if (plate)
		return (ft_rgb(112 + v, 108 + v, 104 + v));
	return (ft_rgb(92 + v, 90 + v, 88 + v));
}
