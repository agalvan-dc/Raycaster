/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dungeon_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "maze.h"

static double	room_dist(t_dungeon *d, int i, int ex, int ey)
{
	double	dx;
	double	dy;

	dx = (double)(d->rooms[i].cx - ex);
	dy = (double)(d->rooms[i].cy - ey);
	return (dx * dx + dy * dy);
}

static int	farthest_room(t_dungeon *d, int ex, int ey)
{
	int		best;
	int		i;
	double	dist;

	best = 0;
	dist = -1.0;
	i = 0;
	while (i < d->count)
	{
		if (room_dist(d, i, ex, ey) > dist)
		{
			dist = room_dist(d, i, ex, ey);
			best = i;
		}
		i++;
	}
	return (best);
}

void	dungeon_place_exit(t_dungeon *d)
{
	int	ex;
	int	ey;
	int	best;

	ex = d->rooms[0].cx;
	ey = d->rooms[0].cy;
	d->map->entry_x = ex - d->map->width / 2;
	d->map->entry_y = d->map->height / 2 - ey;
	if (d->count < 2)
	{
		d->map->exit_x = d->map->entry_x;
		d->map->exit_y = d->map->entry_y;
		return ;
	}
	best = farthest_room(d, ex, ey);
	ex = d->rooms[best].cx;
	ey = d->rooms[best].cy;
	d->map->exit_x = ex - d->map->width / 2;
	d->map->exit_y = d->map->height / 2 - ey;
}
