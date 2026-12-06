/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall_backrooms.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static uint32_t	backrooms_pixel(int x, int y, int seed)
{
	int	n;
	int	stripe;
	int	v;

	n = ft_noise2(x / 2, y / 2, seed);
	stripe = (x / 5) % 2;
	v = n / 11 - 7;
	if (y < 3)
		return (ft_rgb(62 + v, 56 + v, 40 + v));
	if (stripe)
		return (ft_rgb(208 + v, 196 + v, 126 + v));
	return (ft_rgb(190 + v, 178 + v, 110 + v));
}

void	ft_gen_backrooms(t_texture *tex, int seed)
{
	ft_fill_texture(tex, backrooms_pixel, seed);
}

static uint32_t	office_pixel(int x, int y, int seed)
{
	int	n;
	int	v;

	n = ft_noise2(x, y, seed);
	v = n / 12 - 8;
	if (x % 16 == 0 || y % 16 == 0)
		return (ft_rgb(148 + v, 154 + v, 164 + v));
	if ((x / 8 + y / 8) % 5 == 0)
		return (ft_rgb(196 + v, 202 + v, 212 + v));
	return (ft_rgb(216 + v - n / 7, 221 + v - n / 8, 228 + v - n / 9));
}

void	ft_gen_office(t_texture *tex, int seed)
{
	ft_fill_texture(tex, office_pixel, seed);
}
