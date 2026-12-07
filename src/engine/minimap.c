/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static uint32_t	ft_mini_cell(t_engine *engine, int x, int y)
{
	char	c;

	if (x < 0 || y < 0 || x >= engine->map->width
		|| y >= engine->map->height)
		return (0);
	c = engine->map->grid[y][x];
	if (c == WALL || c == F_TWO)
		return (0xFFB0B0B0);
	if (c == 'E')
		return (0xFF40E060);
	return (0);
}

static void	ft_mini_tiles(t_engine *e, t_rect box)
{
	uint32_t	c;
	int			tx;
	int			ty;
	int			mx;
	int			my;

	ty = 0;
	while (ty < MINI_VIEW)
	{
		tx = 0;
		while (tx < MINI_VIEW)
		{
			mx = (int)e->player.pos_x - MINI_VIEW / 2 + tx;
			my = (int)e->player.pos_y - MINI_VIEW / 2 + ty;
			c = ft_mini_cell(e, mx, my);
			if (c != 0)
				ft_fill_rect(e, ft_rect(box.x + tx * MINIMAP_SCALE,
						box.y + ty * MINIMAP_SCALE, MINIMAP_SCALE,
						MINIMAP_SCALE), c);
			tx++;
		}
		ty++;
	}
}

static void	ft_mini_frame(t_engine *e, t_rect box)
{
	ft_fill_rect_alpha(e, ft_rect(box.x, box.y, MINI_SIZE, MINI_SIZE),
		0x00000000, 160);
	ft_fill_rect(e, ft_rect(box.x, box.y, MINI_SIZE, 1), 0xFF606870);
	ft_fill_rect(e, ft_rect(box.x, box.y + MINI_SIZE - 1, MINI_SIZE, 1),
		0xFF606870);
	ft_fill_rect(e, ft_rect(box.x, box.y, 1, MINI_SIZE), 0xFF606870);
	ft_fill_rect(e, ft_rect(box.x + MINI_SIZE - 1, box.y, 1, MINI_SIZE),
		0xFF606870);
}

void	ft_render_minimap(t_engine *engine)
{
	t_rect	box;
	t_rect	dot;

	box.x = RENDER_WIDTH - MINI_SIZE - 8;
	if (box.x < 8)
		box.x = 8;
	box.y = 96;
	box.w = MINI_SIZE;
	box.h = MINI_SIZE;
	ft_mini_frame(engine, box);
	ft_mini_tiles(engine, ft_rect(box.x + 4, box.y + 4, 0, 0));
	ft_mini_entities(engine, ft_rect(box.x + 4, box.y + 4, 0, 0));
	dot = ft_rect(box.x + 4 + (MINI_VIEW / 2) * MINIMAP_SCALE - 1,
			box.y + 4 + (MINI_VIEW / 2) * MINIMAP_SCALE - 1, 3, 3);
	ft_fill_rect(engine, dot, 0xFFFFA030);
}
