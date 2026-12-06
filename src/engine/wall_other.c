/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall_other.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static uint32_t	marble_pixel(int x, int y, int seed)
{
	double		vein;
	int			n;
	uint32_t	color;

	n = ft_noise2(x / 3, y / 3, seed);
	vein = sin(x * 0.34 + y * 0.19
			+ ft_noise2(x / 5, y / 5, seed) * 0.035);
	color = ft_rgb(185 + n / 12 + seed % 3 * 8, 185 + n / 14,
			195 + n / 12);
	if (fabs(vein) > 0.955)
		color = ft_rgb(85 + n / 8, 95 + n / 8, 115 + n / 10);
	else if (fabs(vein) > 0.88)
		color = ft_shade(color, 205);
	return (color);
}

void	ft_gen_marble(t_texture *tex, int seed)
{
	ft_fill_texture(tex, marble_pixel, seed);
}

static uint32_t	hell_pixel(int x, int y, int seed)
{
	int			n;
	int			cr;
	uint32_t	color;

	n = ft_noise2(x / 2, y / 2, seed);
	cr = ft_noise2(x / 4, y / 4, seed + 19);
	color = ft_rgb(38 + n / 8, 15 + n / 12, 13 + n / 14);
	if (cr > 238 || fabs(sin(x * 0.21 + y * 0.17 + n * 0.01)) > 0.985)
		color = ft_rgb(255, 80 + seed % 3 * 30 + n / 8, 10 + n / 20);
	else if (cr > 225)
		color = ft_rgb(120 + n / 6, 38, 12);
	return (color);
}

void	ft_gen_hell(t_texture *tex, int seed)
{
	ft_fill_texture(tex, hell_pixel, seed);
}
