/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_weather.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static int	weather_delta(int x, int y, int seed)
{
	int	coarse;
	int	fine;

	coarse = ft_noise2(x / 9, y / 9, seed) - 128;
	fine = ft_noise2(x * 2, y * 2, seed + 41) - 128;
	return (coarse / 5 + fine / 18);
}

static uint32_t	weather_color(uint32_t c, int d)
{
	int	r;
	int	g;
	int	b;

	r = (int)((c >> 16) & 255) + d;
	g = (int)((c >> 8) & 255) + d;
	b = (int)(c & 255) + d + d / 3;
	if (r < 0)
		r = 0;
	if (r > 255)
		r = 255;
	if (g < 0)
		g = 0;
	if (g > 255)
		g = 255;
	if (b < 0)
		b = 0;
	if (b > 255)
		b = 255;
	return ((c & 0xff000000) | ((uint32_t)r << 16)
		| ((uint32_t)g << 8) | (uint32_t)b);
}

void	ft_weather_texture(t_texture *tex, int seed)
{
	int	x;
	int	y;
	int	i;

	y = 0;
	while (y < tex->height)
	{
		x = 0;
		while (x < tex->width)
		{
			i = y * tex->width + x;
			tex->pixels[i] = weather_color(tex->pixels[i],
					weather_delta(x, y, seed));
			x++;
		}
		y++;
	}
}
