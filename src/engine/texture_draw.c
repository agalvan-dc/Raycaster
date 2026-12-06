/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_draw.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_tex_set(t_texture *tex, int x, int y, uint32_t color)
{
	if (x < 0 || y < 0 || x >= tex->width || y >= tex->height)
		return ;
	tex->pixels[y * tex->width + x] = color;
}

void	ft_tex_rect(t_texture *tex, t_rect r, uint32_t color)
{
	int	x;
	int	y;

	y = 0;
	while (y < r.h)
	{
		x = 0;
		while (x < r.w)
		{
			ft_tex_set(tex, r.x + x, r.y + y, color);
			x++;
		}
		y++;
	}
}

void	ft_tex_disc(t_texture *tex, t_rect box, uint32_t color)
{
	int	x;
	int	y;
	int	dx;
	int	dy;

	y = box.y;
	while (y < box.y + box.h)
	{
		x = box.x;
		while (x < box.x + box.w)
		{
			dx = x - (box.x + box.w / 2);
			dy = y - (box.y + box.h / 2);
			if (dx * dx + dy * dy <= (box.w / 2) * (box.w / 2))
				ft_tex_set(tex, x, y, color);
			x++;
		}
		y++;
	}
}

void	ft_tex_line(t_texture *tex, t_line line)
{
	int	steps;
	int	i;
	int	x;
	int	y;

	steps = abs(line.x1 - line.x0);
	if (abs(line.y1 - line.y0) > steps)
		steps = abs(line.y1 - line.y0);
	if (steps < 1)
		steps = 1;
	i = 0;
	while (i <= steps)
	{
		x = line.x0 + (line.x1 - line.x0) * i / steps;
		y = line.y0 + (line.y1 - line.y0) * i / steps;
		ft_tex_set(tex, x, y, line.color);
		i++;
	}
}
