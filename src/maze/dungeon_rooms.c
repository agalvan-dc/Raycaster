/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dungeon_rooms.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+  +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "maze.h"

static int	room_overlap(t_dungeon *d, t_room *r)
{
	int		i;
	t_room	*o;

	i = 0;
	while (i < d->count)
	{
		o = &d->rooms[i];
		if (r->x - 1 <= o->x + o->w && o->x - 1 <= r->x + r->w
			&& r->y - 1 <= o->y + o->h && o->y - 1 <= r->y + r->h)
			return (1);
		i++;
	}
	return (0);
}

static void	room_random(t_dungeon *d, t_room *r)
{
	int	max_w;
	int	max_h;

	max_w = d->map->width / 3;
	if (max_w > 11)
		max_w = 11;
	if (max_w < 4)
		max_w = 4;
	max_h = d->map->height / 3;
	if (max_h > 9)
		max_h = 9;
	if (max_h < 4)
		max_h = 4;
	r->w = 3 + rand() % (max_w - 2);
	r->h = 3 + rand() % (max_h - 2);
	r->x = 1 + rand() % (d->map->width - r->w - 2);
	r->y = 1 + rand() % (d->map->height - r->h - 2);
	r->cx = r->x + r->w / 2;
	r->cy = r->y + r->h / 2;
	r->theme = d->count % DUNGEON_THEMES;
	r->shape = rand() % 3;
	r->hidden = 0;
}

static int	room_inside(t_room *r, int x, int y)
{
	if (r->shape == 0)
		return (1);
	if (r->shape == 1)
		return ((x - r->cx) * (x - r->cx) * r->h * r->h
			+ (y - r->cy) * (y - r->cy) * r->w * r->w
			<= r->w * r->w * r->h * r->h / 4);
	return (abs(x - r->cx) < r->w / 4 || abs(y - r->cy) < r->h / 4);
}

static void	room_carve(t_dungeon *d, t_room *r)
{
	int	x;
	int	y;

	y = r->y;
	while (y < r->y + r->h)
	{
		x = r->x;
		while (x < r->x + r->w)
		{
			if (room_inside(r, x, y))
				d->map->grid[y][x] = EMPTY;
			x++;
		}
		y++;
	}
}

void	dungeon_place_rooms(t_dungeon *d)
{
	int		tries;
	int		total;
	t_room	r;

	total = d->target + d->hidden_target;
	d->count = 0;
	tries = 0;
	while (d->count < total && tries < total * 60)
	{
		room_random(d, &r);
		r.hidden = (d->count >= d->target);
		if (!room_overlap(d, &r))
		{
			room_carve(d, &r);
			d->rooms[d->count] = r;
			d->count++;
		}
		tries++;
	}
	dungeon_apply_themes(d);
	dungeon_store_rooms(d);
}
