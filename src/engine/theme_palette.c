/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   theme_palette.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static const t_palette	g_palette[THEME_COUNT] = {
{{255, 238, 140}, 0xFFFFE070, 0x1AFFE070},
{{170, 205, 235}, 0xFFB8D8FF, 0x162060C0},
{{120, 235, 235}, 0xFF70E8FF, 0x1E30D8F0},
{{150, 170, 190}, 0xFF90B0C0, 0x16A0B0C0},
{{150, 235, 210}, 0xFF80E0B0, 0x1620C090},
{{220, 150, 90}, 0xFFFFA860, 0x1CCC8040},
{{190, 240, 205}, 0xFF70FFB0, 0x1630D080},
{{120, 150, 220}, 0xFF70B4FF, 0x1A3050C0},
{{220, 180, 245}, 0xFFC080FF, 0x1C7030B0}
};

static const int		g_grade[3][3] = {
{255, 238, 214},
{210, 236, 255},
{224, 255, 228}
};

uint32_t	ft_tint_color(int theme, uint32_t color)
{
	int	r;
	int	g;
	int	b;

	if (theme < 0 || theme >= THEME_COUNT)
		return (color);
	r = (int)(((color >> 16) & 255) * g_palette[theme].mul[0] / 255);
	g = (int)(((color >> 8) & 255) * g_palette[theme].mul[1] / 255);
	b = (int)((color & 255) * g_palette[theme].mul[2] / 255);
	return ((color & 0xff000000) | ((uint32_t)r << 16)
		| ((uint32_t)g << 8) | (uint32_t)b);
}

static uint32_t	ft_grade_color(int variant, uint32_t c)
{
	int	r;
	int	g;
	int	b;
	int	v;

	v = variant % 3;
	if (v < 0)
		v = -v;
	r = (int)(((c >> 16) & 255) * g_grade[v][0] / 255);
	g = (int)(((c >> 8) & 255) * g_grade[v][1] / 255);
	b = (int)((c & 255) * g_grade[v][2] / 255);
	return ((c & 0xff000000) | ((uint32_t)r << 16)
		| ((uint32_t)g << 8) | (uint32_t)b);
}

void	ft_tint_texture(t_texture *tex, int theme, int variant)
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
			tex->pixels[i] = ft_grade_color(variant,
					ft_tint_color(theme, tex->pixels[i]));
			x++;
		}
		y++;
	}
}

uint32_t	ft_theme_accent(int theme)
{
	if (theme < 0 || theme >= THEME_COUNT)
		return (0xFFFFFFFF);
	return (g_palette[theme].accent);
}

uint32_t	ft_theme_atmosphere(int theme)
{
	if (theme < 0 || theme >= THEME_COUNT)
		return (0);
	return (g_palette[theme].ambient);
}
