/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall_pool.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static uint32_t	pool_pixel(int x, int y, int seed)
{
	int	n;
	int	tx;
	int	ty;

	n = ft_noise2(x, y, seed);
	tx = x % 8;
	ty = y % 8;
	if (tx < 1 || ty < 1)
		return (ft_rgb(118 + n / 12, 148 + n / 14, 152 + n / 14));
	if (tx < 3 && ty < 3)
		return (ft_rgb(226 + n / 16, 246 + n / 20, 248 + n / 20));
	return (ft_rgb(178 + n / 10, 224 + n / 12, 228 + n / 12));
}

void	ft_gen_pool(t_texture *tex, int seed)
{
	ft_fill_texture(tex, pool_pixel, seed);
}

static uint32_t	garage_pixel(int x, int y, int seed)
{
	int	n;
	int	stain;
	int	v;

	n = ft_noise2(x, y, seed);
	stain = ft_noise2(x / 3, y / 3, seed + 41);
	v = n / 10 - 12;
	if (stain < 40)
		return (ft_rgb(52 + v, 50 + v, 46 + v));
	if ((x + y) % 23 == 0)
		return (ft_rgb(74 + v, 72 + v, 68 + v));
	return (ft_rgb(142 + v + n / 14, 138 + v, 126 + v));
}

void	ft_gen_garage(t_texture *tex, int seed)
{
	ft_fill_texture(tex, garage_pixel, seed);
}
