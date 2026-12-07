/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dungeon_theme.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "maze.h"

static void	theme_room(t_dungeon *d, t_room *r)
{
	int	x;
	int	y;

	y = r->y - 1;
	while (y <= r->y + r->h)
	{
		x = r->x - 1;
		while (x <= r->x + r->w)
		{
			if (x >= 0 && x < d->map->width
				&& y >= 0 && y < d->map->height)
				d->map->texmap[y][x] = r->theme;
			x++;
		}
		y++;
	}
}

void	dungeon_apply_themes(t_dungeon *d)
{
	t_room	*r;
	int		i;

	if (!d->map->texmap)
		return ;
	i = 0;
	while (i < d->count)
	{
		r = &d->rooms[i];
		theme_room(d, r);
		i++;
	}
}

void	dungeon_store_rooms(t_dungeon *d)
{
	int	i;

	d->map->room_total = d->count;
	i = 0;
	while (i < d->count)
	{
		d->map->rooms[i] = d->rooms[i];
		i++;
	}
}
