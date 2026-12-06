/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall_stone.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static uint32_t	stone_pixel(int x, int y, int seed)
{
	int	row;
	int	off;
	int	bx;
	int	n;
	int	v;

	row = y / 16;
	off = (row % 2) * 16;
	bx = (x + off) % 32;
	n = ft_noise2(x / 2, y / 2, seed);
	if ((y % 16) < 2 || bx < 2)
	{
		v = 28 + ft_noise2(x, y, seed + 5) / 6;
		return (ft_rgb(v, v, v + 4));
	}
	if (seed % 3 == 1 && ft_noise2(x, y, seed + 77) > 232)
		return (ft_rgb(45 + n / 4, 85 + n / 3, 40 + n / 5));
	v = n / 5 - 12;
	if (seed % 3 == 2)
		return (ft_rgb(118 + v, 100 + v, 80 + v));
	return (ft_rgb(105 + v + n / 10, 102 + v, 96 + v + n / 14));
}

void	ft_gen_stone(t_texture *tex, int seed)
{
	if (seed == 3 && ft_load_stone(tex))
		return ;
	ft_fill_texture(tex, stone_pixel, seed);
}

static uint32_t	brick_pixel(int x, int y, int seed)
{
	int	row;
	int	bx;
	int	n;
	int	v;

	row = y / 15;
	bx = (x + (row % 2) * 12) % 24;
	n = ft_noise2(x, y, seed);
	if ((y % 15) < 2 || bx < 2)
	{
		v = 46 + n / 8;
		return (ft_rgb(v, v - 2, v - 6));
	}
	v = ft_noise2(x / 2, y / 2, seed + 31) / 9;
	return (ft_rgb(145 + v + n / 18 - seed % 3 * 12, 46 + v / 2,
			34 + v / 3));
}

void	ft_gen_brick(t_texture *tex, int seed)
{
	ft_fill_texture(tex, brick_pixel, seed);
}
