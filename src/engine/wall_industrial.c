/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall_industrial.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static uint32_t	mall_pixel(int x, int y, int seed)
{
	int	n;
	int	seam;
	int	shine;
	int	v;

	n = ft_noise2(x / 2, y / 2, seed);
	seam = (x % 16 == 0 || y % 16 == 0);
	shine = (x + y) % 16 < 3;
	v = n / 12 - 6;
	if (seam)
		return (ft_rgb(128 + v, 120 + v, 108 + v));
	if (shine)
		return (ft_rgb(236 + v, 224 + v, 206 + v));
	return (ft_rgb(206 + v, 194 + v, 176 + v));
}

void	ft_gen_mall(t_texture *tex, int seed)
{
	ft_fill_texture(tex, mall_pixel, seed);
}

static uint32_t	industrial_pixel(int x, int y, int seed)
{
	int	n;
	int	rust;
	int	v;

	n = ft_noise2(x, y, seed);
	rust = ft_noise2(x / 2, y / 3, seed + 67);
	v = n / 9 - 10;
	if (x % 16 < 1 || y % 16 < 1)
		return (ft_rgb(44 + v, 42 + v, 40 + v));
	if (rust > 214)
		return (ft_rgb(168 + v, 88 + v / 2, 38 + v / 3));
	if (x % 16 >= 3 && x % 16 <= 4 && y % 16 >= 3 && y % 16 <= 4)
		return (ft_rgb(176 + v, 170 + v, 160 + v));
	return (ft_rgb(110 + v, 104 + v, 96 + v));
}

void	ft_gen_industrial(t_texture *tex, int seed)
{
	ft_fill_texture(tex, industrial_pixel, seed);
}
