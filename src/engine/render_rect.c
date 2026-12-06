/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_rect.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

t_rect	ft_rect(int x, int y, int w, int h)
{
	t_rect	rect;

	rect.x = x;
	rect.y = y;
	rect.w = w;
	rect.h = h;
	return (rect);
}

void	ft_fill_rect(t_engine *engine, t_rect rect, uint32_t color)
{
	int	x;
	int	y;

	y = 0;
	while (y < rect.h)
	{
		x = 0;
		while (x < rect.w)
		{
			ft_put_pixel(engine, rect.x + x, rect.y + y, color);
			x++;
		}
		y++;
	}
}

void	ft_fill_rect_alpha(t_engine *engine, t_rect rect, uint32_t color,
		int alpha)
{
	int	x;
	int	y;
	int	a;

	a = alpha << 24;
	y = 0;
	while (y < rect.h)
	{
		x = 0;
		while (x < rect.w)
		{
			ft_blend_pixel(engine, rect.x + x, rect.y + y,
				(color & 0x00ffffff) | (uint32_t)a);
			x++;
		}
		y++;
	}
}
