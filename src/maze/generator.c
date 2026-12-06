/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   generator.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "maze.h"

void	get_step(int dir, int *dx, int *dy)
{
	*dx = 0;
	*dy = 0;
	if (dir == NORTH)
		*dy = -1;
	else if (dir == SOUTH)
		*dy = 1;
	else if (dir == WEST)
		*dx = -1;
	else if (dir == EAST)
		*dx = 1;
}

int	check_valid(t_maze *m, int nx, int ny, int dir)
{
	int	dx;
	int	dy;
	int	inter_x;
	int	inter_y;

	if (nx < 1 || nx >= m->width - 1 || ny < 1 || ny >= m->height - 1)
		return (0);
	if (m->grid[ny][nx] == EMPTY || m->grid[ny][nx] == F_TWO)
		return (0);
	get_step(dir, &dx, &dy);
	inter_x = nx - dx;
	inter_y = ny - dy;
	if (m->grid[inter_y][inter_x] == F_TWO)
		return (0);
	return (1);
}

void	visit(t_maze *m, int x, int y)
{
	int	dirs[4];
	int	i;
	int	dx;
	int	dy;

	if (m->grid[y][x] != F_TWO)
		m->grid[y][x] = EMPTY;
	init_dirs(dirs);
	i = 0;
	while (i < 4)
	{
		get_step(dirs[i], &dx, &dy);
		if (check_valid(m, x + dx * 2, y + dy * 2, dirs[i]))
		{
			m->grid[y + dy][x + dx] = EMPTY;
			visit(m, x + dx * 2, y + dy * 2);
		}
		i++;
	}
}
