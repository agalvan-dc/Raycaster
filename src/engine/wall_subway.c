/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall_subway.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static uint32_t	subway_pixel(int x, int y, int seed)
{
	int	n;
	int	grime;

	n = ft_noise2(x / 2, y / 2, seed);
	grime = ft_noise2(x / 5, y / 6, seed + 17);
	if (y >= 30 && y <= 32)
		return (ft_rgb(90 + n / 10, 196 + n / 12, 232 + n / 12));
	if (y > 54)
		return (ft_rgb(30 + n / 12, 32 + n / 12, 38 + n / 12));
	if (x % 10 == 0 || y % 10 == 0)
		return (ft_rgb(40 + n / 12, 42 + n / 12, 54 + n / 12));
	if (grime < 40)
		return (ft_rgb(44 + n / 10, 46 + n / 10, 62 + n / 10));
	return (ft_rgb(62 + n / 10, 70 + n / 10, 96 + n / 10));
}

void	ft_gen_subway(t_texture *tex, int seed)
{
	ft_fill_texture(tex, subway_pixel, seed);
}
