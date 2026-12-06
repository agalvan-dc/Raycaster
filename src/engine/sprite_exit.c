/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_exit.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_gen_exit(t_texture *tex)
{
	ft_tex_rect(tex, ft_rect(14, 12, 36, 50), ft_rgba(40, 200, 120, 90));
	ft_tex_disc(tex, ft_rect(8, 6, 48, 48), ft_rgba(60, 240, 150, 70));
	ft_tex_rect(tex, ft_rect(20, 16, 24, 44), ft_rgba(170, 255, 210, 255));
	ft_tex_rect(tex, ft_rect(24, 20, 16, 40), ft_rgba(40, 220, 130, 255));
	ft_tex_rect(tex, ft_rect(29, 20, 6, 40), ft_rgba(220, 255, 235, 255));
	ft_tex_disc(tex, ft_rect(22, 2, 20, 20), ft_rgba(120, 255, 180, 180));
}

void	ft_spawn_exit(t_engine *engine)
{
	int	x;
	int	y;

	y = 0;
	while (y < engine->map->height)
	{
		x = 0;
		while (x < engine->map->width)
		{
			if (engine->map->grid[y][x] == 'E')
				ft_add_sprite(engine, SPR_EXIT, x, y);
			x++;
		}
		y++;
	}
}
