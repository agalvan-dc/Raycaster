/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_minimap_tile(t_engine *engine, int x, int y)
{
	char		c;
	uint32_t	color;
	t_rect		r;

	c = engine->map->grid[y][x];
	color = 0;
	if (c == WALL || c == F_TWO)
		color = 0xFFB0B0B0;
	else if (c == 'E')
		color = 0xFF40E060;
	if (color == 0)
		return ;
	r = ft_rect(engine->mini_x + x * MINIMAP_SCALE,
			engine->mini_y + y * MINIMAP_SCALE,
			MINIMAP_SCALE, MINIMAP_SCALE);
	ft_fill_rect(engine, r, color);
}

void	ft_render_minimap(t_engine *engine)
{
	int		x;
	int		y;
	t_rect	r;

	engine->mini_x = RENDER_WIDTH - engine->map->width * MINIMAP_SCALE - 8;
	engine->mini_y = 40;
	if (engine->mini_x < 8)
		engine->mini_x = 8;
	y = 0;
	while (y < engine->map->height)
	{
		x = 0;
		while (x < engine->map->width)
		{
			ft_minimap_tile(engine, x, y);
			x++;
		}
		y++;
	}
	r = ft_rect(engine->mini_x + (int)(engine->player.pos_x
				* MINIMAP_SCALE) - 1, engine->mini_y
			+ (int)(engine->player.pos_y * MINIMAP_SCALE) - 1, 3, 3);
	ft_fill_rect(engine, r, 0xFFFFA030);
}

void	ft_render_map_layer(t_engine *engine)
{
	if (engine->game_mode == MODE_DEBUG)
		ft_render_debug(engine);
	else if (engine->show_minimap)
		ft_render_minimap(engine);
}
