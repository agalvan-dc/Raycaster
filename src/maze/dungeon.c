/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dungeon.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "maze.h"

void	dungeon_auto_size(t_maze *map)
{
	int	w;
	int	h;

	w = 31 + 2 * (rand() % 16);
	h = 23 + 2 * (rand() % 13);
	if (w == h)
		w += 2;
	if (map->width <= 0)
		map->width = w;
	if (map->height <= 0)
		map->height = h;
}

int	dungeon_generate(t_maze *map)
{
	t_dungeon	d;

	d.map = map;
	d.count = 0;
	d.corridor_width = 1;
	d.target = map->room_count;
	if (d.target <= 0)
		d.target = map->width * map->height / 320;
	if (d.target < 4)
		d.target = 4;
	if (d.target > MAX_ROOMS - 12)
		d.target = MAX_ROOMS - 12;
	d.hidden_target = map->hidden_rooms;
	if (d.hidden_target < 0)
		d.hidden_target = 0;
	if (d.hidden_target > 8)
		d.hidden_target = 8;
	dungeon_place_rooms(&d);
	if (d.count < 1)
		return (0);
	dungeon_connect(&d);
	dungeon_place_exit(&d);
	return (1);
}
