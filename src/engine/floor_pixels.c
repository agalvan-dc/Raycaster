/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   floor_pixels.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

uint32_t	ft_tile_pixel(int x, int y, int seed)
{
	int	n;
	int	g;

	n = ft_noise2(x, y, seed);
	g = ((x / 8) + (y / 8)) % 2;
	if (g)
		return (ft_rgb(96 + n / 8, 92 + n / 8, 84 + n / 10));
	return (ft_rgb(64 + n / 10, 60 + n / 10, 56 + n / 12));
}

uint32_t	ft_cobble_pixel(int x, int y, int seed)
{
	int	n;
	int	cx;
	int	cy;

	n = ft_noise2(x / 2, y / 2, seed);
	cx = (x + (y / 6) * 5) % 12;
	cy = y % 6;
	if (cx < 1 || cy < 1)
		return (ft_rgb(32 + n / 8, 26 + n / 8, 22 + n / 8));
	return (ft_rgb(92 + n / 6, 70 + n / 8, 54 + n / 10));
}

uint32_t	ft_grate_pixel(int x, int y, int seed)
{
	int	n;

	n = ft_noise2(x, y, seed);
	if (x % 8 < 2)
		return (ft_rgb(70 + n / 6, 78 + n / 6, 92 + n / 6));
	if ((x + y) % 16 < 2)
		return (ft_rgb(40 + n / 8, 46 + n / 8, 58 + n / 8));
	return (ft_rgb(18 + n / 10, 22 + n / 10, 30 + n / 10));
}

uint32_t	ft_planks_pixel(int x, int y, int seed)
{
	int	n;
	int	grain;

	n = ft_noise2(x, y, seed);
	grain = (int)(sin((double)x * 0.35 + (y / 6) * 0.2) * 14.0);
	if (y % 6 < 1)
		return (ft_rgb(38, 24, 12));
	return (ft_rgb(96 + n / 8 + grain, 62 + n / 10 + grain / 2,
			34 + n / 14));
}

uint32_t	ft_lava_pixel(int x, int y, int seed)
{
	int		n;
	double	w;

	n = ft_noise2(x / 2, y / 2, seed);
	w = sin(x * 0.18 + y * 0.23 + n * 0.02);
	if (w > 0.72)
		return (ft_rgb(210 + n / 6, 120 + n / 5, 24 + n / 10));
	if (w > 0.2)
		return (ft_rgb(150 + n / 6, 52 + n / 6, 14 + n / 8));
	return (ft_rgb(60 + n / 8, 18 + n / 10, 10 + n / 12));
}
