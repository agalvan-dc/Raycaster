/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dungeon_corridors.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "maze.h"

static void	carve_h(t_dungeon *d, int x0, int x1, int y)
{
	int	x;
	int	lo;
	int	hi;

	lo = x0;
	hi = x1;
	if (lo > hi)
	{
		lo = x1;
		hi = x0;
	}
	x = lo;
	while (x <= hi)
	{
		if (x > 0 && x < d->map->width - 1
			&& y > 0 && y < d->map->height - 1)
		{
			d->map->grid[y][x] = EMPTY;
			if (d->corridor_width > 1 && y + 1 < d->map->height - 1)
				d->map->grid[y + 1][x] = EMPTY;
		}
		x++;
	}
}

static void	carve_v(t_dungeon *d, int y0, int y1, int x)
{
	int	y;
	int	lo;
	int	hi;

	lo = y0;
	hi = y1;
	if (lo > hi)
	{
		lo = y1;
		hi = y0;
	}
	y = lo;
	while (y <= hi)
	{
		if (y > 0 && y < d->map->height - 1
			&& x > 0 && x < d->map->width - 1)
		{
			d->map->grid[y][x] = EMPTY;
			if (d->corridor_width > 1 && x + 1 < d->map->width - 1)
				d->map->grid[y][x + 1] = EMPTY;
		}
		y++;
	}
}

static void	carve_l(t_dungeon *d, t_room *a, t_room *b)
{
	int	ax;
	int	ay;
	int	bx;
	int	by;

	ax = a->x + a->w / 2;
	ay = a->y + a->h / 2;
	bx = b->x + b->w / 2;
	by = b->y + b->h / 2;
	if (rand() % 2)
	{
		carve_h(d, ax, bx, ay);
		carve_v(d, ay, by, bx);
	}
	else
	{
		carve_v(d, ay, by, ax);
		carve_h(d, ax, bx, by);
	}
}

static void	connect_main(t_dungeon *d)
{
	int	i;

	i = 1;
	while (i < d->count)
	{
		if (d->rooms[i].hidden || d->map->complexity <= 1)
			d->corridor_width = 1;
		else
			d->corridor_width = 2;
		if (d->rooms[i].hidden)
			carve_l(d, &d->rooms[0], &d->rooms[i]);
		else
			carve_l(d, &d->rooms[i - 1], &d->rooms[i]);
		i++;
	}
}

void	dungeon_connect(t_dungeon *d)
{
	int	i;
	int	extra;
	int	a;
	int	b;

	connect_main(d);
	extra = 0;
	if (!d->map->is_perfect)
		extra = d->map->complexity * (d->count / 4);
	d->corridor_width = 1;
	i = 0;
	while (i < extra)
	{
		a = rand() % d->count;
		b = rand() % d->count;
		if (a != b)
			carve_l(d, &d->rooms[a], &d->rooms[b]);
		i++;
	}
}
