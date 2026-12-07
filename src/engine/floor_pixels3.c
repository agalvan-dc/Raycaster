/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   floor_pixels3.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

uint32_t	ft_linoleum_pixel(int x, int y, int seed)
{
	int	n;
	int	scuff;
	int	gx;
	int	gy;

	n = ft_noise2(x, y, seed);
	scuff = ft_noise2(x / 4, y / 4, seed + 13);
	gx = x % 16;
	gy = y % 16;
	if (gx < 1 || gy < 1)
		return (ft_rgb(120 + n / 14, 138 + n / 14, 130 + n / 14));
	if (scuff < 30)
		return (ft_rgb(168 + n / 12, 190 + n / 12, 178 + n / 12));
	if ((x + y) % 23 == 0)
		return (ft_rgb(198 + n / 14, 222 + n / 14, 208 + n / 14));
	return (ft_rgb(186 + n / 14, 212 + n / 14, 198 + n / 14));
}

uint32_t	ft_asphalt_pixel(int x, int y, int seed)
{
	int	n;
	int	wet;

	n = ft_noise2(x, y, seed);
	wet = ft_noise2(x / 6, y / 6, seed + 19);
	if ((x * 3 + y * 7) % 37 == 0)
		return (ft_rgb(16 + n / 16, 18 + n / 16, 24 + n / 16));
	if (fabs(sin(x * 0.19 + y * 0.11)) > 0.985)
		return (ft_rgb(20 + n / 14, 22 + n / 14, 28 + n / 14));
	if (wet < 46)
		return (ft_rgb(34 + n / 10, 44 + n / 10, 68 + n / 10));
	return (ft_rgb(46 + n / 10, 48 + n / 10, 54 + n / 10));
}

uint32_t	ft_wood_pixel(int x, int y, int seed)
{
	int	n;
	int	grain;
	int	plank;

	n = ft_noise2(x, y, seed);
	grain = (int)(sin((double)x * 0.24 + (y / 8) * 0.6) * 10.0);
	plank = (x + (y / 8) * 13) % 32;
	if (y % 8 < 1 || plank < 1)
		return (ft_rgb(44 + n / 14, 26 + n / 14, 14 + n / 14));
	if ((x + y) % 21 == 0)
		return (ft_rgb(132 + n / 12 + grain, 86 + n / 12, 48 + n / 12));
	return (ft_rgb(104 + n / 12 + grain, 64 + n / 12, 34 + n / 12));
}
