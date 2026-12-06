/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_pixels.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

uint32_t	ft_shade(uint32_t color, int factor)
{
	int	r;
	int	g;
	int	b;

	if (factor < 0)
		factor = 0;
	if (factor > 256)
		factor = 256;
	r = (((color >> 16) & 255) * factor) >> 8;
	g = (((color >> 8) & 255) * factor) >> 8;
	b = ((color & 255) * factor) >> 8;
	return ((color & 0xff000000) | ((uint32_t)r << 16)
		| ((uint32_t)g << 8) | (uint32_t)b);
}

void	ft_put_pixel(t_engine *engine, int x, int y, uint32_t color)
{
	if (x < 0 || y < 0 || x >= RENDER_WIDTH || y >= RENDER_HEIGHT)
		return ;
	engine->pixels[y * engine->pitch + x] = color;
}

void	ft_blend_pixel(t_engine *engine, int x, int y, uint32_t color)
{
	uint32_t	dst;
	uint32_t	alpha;

	if (x < 0 || y < 0 || x >= RENDER_WIDTH || y >= RENDER_HEIGHT)
		return ;
	alpha = (color >> 24) & 255;
	if (alpha == 0)
		return ;
	if (alpha == 255)
	{
		engine->pixels[y * engine->pitch + x] = color;
		return ;
	}
	dst = engine->pixels[y * engine->pitch + x];
	engine->pixels[y * engine->pitch + x] = 0xff000000
		| ((uint32_t)ft_mix((color >> 16) & 255, (dst >> 16) & 255,
				(int)alpha) << 16)
		| ((uint32_t)ft_mix((color >> 8) & 255, (dst >> 8) & 255,
				(int)alpha) << 8)
		| (uint32_t)ft_mix(color & 255, dst & 255, (int)alpha);
}
