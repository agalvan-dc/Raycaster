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
{{255, 234, 132}, 0xFFFFE070, 0x1AFFE070},
{{198, 216, 234}, 0xFFB8D8FF, 0x16A0C8FF},
{{148, 228, 240}, 0xFF70E8FF, 0x1E50D8F0},
{{174, 168, 152}, 0xFFC8C0A0, 0x18A0A090},
{{246, 214, 178}, 0xFFFFD8A0, 0x18FFD0A0},
{{206, 156, 116}, 0xFFFFA860, 0x1CCC8040}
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

void	ft_tint_texture(t_texture *tex, int theme)
{
	int	x;
	int	y;

	y = 0;
	while (y < tex->height)
	{
		x = 0;
		while (x < tex->width)
		{
			tex->pixels[y * tex->width + x] = ft_tint_color(theme,
					tex->pixels[y * tex->width + x]);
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
