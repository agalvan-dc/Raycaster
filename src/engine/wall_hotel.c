/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall_hotel.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static uint32_t	hotel_pixel(int x, int y, int seed)
{
	int	n;
	int	stripe;
	int	grime;

	n = ft_noise2(x / 2, y / 2, seed);
	stripe = (x / 6) % 2;
	grime = ft_noise2(x / 6, y / 6, seed + 23);
	if (y >= 46)
	{
		if (y % 8 == 0)
			return (ft_rgb(48 + n / 14, 30 + n / 14, 42 + n / 14));
		return (ft_rgb(86 + n / 12, 54 + n / 12, 74 + n / 12));
	}
	if (y == 42 || y == 43 || y == 44)
		return (ft_rgb(178 + n / 14, 138 + n / 14, 62 + n / 14));
	if (grime < 36)
		return (ft_rgb(58 + n / 12, 32 + n / 12, 68 + n / 12));
	if (stripe)
		return (ft_rgb(128 + n / 12, 84 + n / 12, 146 + n / 12));
	return (ft_rgb(108 + n / 12, 70 + n / 12, 126 + n / 12));
}

void	ft_gen_hotel(t_texture *tex, int seed)
{
	ft_fill_texture(tex, hotel_pixel, seed);
}
