/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall_hospital.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static uint32_t	hospital_pixel(int x, int y, int seed)
{
	int			n;
	int			stain;
	uint32_t	color;

	n = ft_noise2(x / 2, y / 2, seed);
	stain = ft_noise2(x / 7, y / 5, seed + 31);
	if (y >= 40)
	{
		if (x % 8 == 0 || (y - 40) % 8 == 0)
			return (ft_rgb(118 + n / 14, 138 + n / 14, 130 + n / 14));
		color = ft_rgb(188 + n / 12, 214 + n / 12, 202 + n / 12);
		if (stain < 48)
			color = ft_rgb(150 + n / 12, 172 + n / 12, 160 + n / 12);
		return (color);
	}
	if (y == 38 || y == 39)
		return (ft_rgb(92 + n / 12, 116 + n / 12, 108 + n / 12));
	if (stain < 40)
		return (ft_rgb(170 + n / 12, 196 + n / 12, 180 + n / 12));
	return (ft_rgb(216 + n / 14, 234 + n / 14, 222 + n / 14));
}

void	ft_gen_hospital(t_texture *tex, int seed)
{
	ft_fill_texture(tex, hospital_pixel, seed);
}
