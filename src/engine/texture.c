/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

int	ft_texture_new(t_texture *tex, int w, int h)
{
	tex->width = w;
	tex->height = h;
	tex->pixels = (uint32_t *)calloc((size_t)w * (size_t)h,
			sizeof(uint32_t));
	return (tex->pixels != NULL);
}

void	ft_texture_free(t_texture *tex)
{
	if (tex->pixels)
		free(tex->pixels);
	tex->pixels = NULL;
	tex->width = 0;
	tex->height = 0;
}

const char	*ft_theme_name(int theme)
{
	static const char	*names[THEME_COUNT] = {
		"BACKROOMS", "OFFICE", "POOL", "GARAGE", "MALL", "INDUSTRIAL",
		"HOSPITAL", "SUBWAY", "HOTEL"
	};

	if (theme < 0 || theme >= THEME_COUNT)
		return ("UNKNOWN");
	return (names[theme]);
}

void	ft_fill_texture(t_texture *tex, t_pixelfn *fn, int seed)
{
	int	x;
	int	y;

	y = 0;
	while (y < tex->height)
	{
		x = 0;
		while (x < tex->width)
		{
			tex->pixels[y * tex->width + x] = fn(x, y, seed);
			x++;
		}
		y++;
	}
}
