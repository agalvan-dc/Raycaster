/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall_tech.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static uint32_t	tech_pixel(int x, int y, int seed)
{
	int			n;
	int			v;
	int			rivet;
	uint32_t	color;

	n = ft_noise2(x, y, seed);
	v = n / 10;
	if ((x % 16) < 1 || (y % 16) < 1)
		color = ft_rgb(16 + v, 22 + v, 30 + v);
	else
		color = ft_rgb(41 + v, 52 + v, 70 + v);
	if (y >= 7 && y <= 9 && ((x / 8) % 2) == 0)
		color = ft_rgb(40, 230 - seed % 3 * 55, 160);
	rivet = (x % 16) - 3;
	if (y % 16 >= 3 && y % 16 <= 5 && rivet * rivet
		+ (y % 16 - 4) * (y % 16 - 4) <= 2)
		color = ft_rgb(150, 160, 175);
	return (color);
}

void	ft_gen_tech(t_texture *tex, int seed)
{
	ft_fill_texture(tex, tech_pixel, seed);
}

static uint32_t	wood_pixel(int x, int y, int seed)
{
	int			plank;
	int			grain;
	int			n;
	uint32_t	color;

	plank = y / 16;
	n = ft_noise2(x, y, seed + plank * 13);
	grain = (int)(sin((double)y * 0.35
				+ ft_noise2(x / 4, plank, seed) * 0.02) * 18.0);
	if ((y % 16) < 1)
		color = ft_rgb(38, 22, 12);
	else
		color = ft_rgb(118 + n / 12 - 10 + grain, 76 + n / 18 - 8
				+ grain / 2, 40 + n / 25 - 6 + grain / 3);
	if (x == 0 || x == 63)
		color = ft_shade(color, 110);
	return (color);
}

void	ft_gen_wood(t_texture *tex, int seed)
{
	ft_fill_texture(tex, wood_pixel, seed);
}
