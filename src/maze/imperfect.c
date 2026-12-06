/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   imperfect.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "maze.h"

int	count_walls(t_maze *m, int x, int y, int *walls)
{
	int	count;

	count = 0;
	if (m->grid[y - 1][x] == WALL || m->grid[y - 1][x] == F_TWO)
		walls[count++] = NORTH;
	if (m->grid[y + 1][x] == WALL || m->grid[y + 1][x] == F_TWO)
		walls[count++] = SOUTH;
	if (m->grid[y][x - 1] == WALL || m->grid[y][x - 1] == F_TWO)
		walls[count++] = WEST;
	if (m->grid[y][x + 1] == WALL || m->grid[y][x + 1] == F_TWO)
		walls[count++] = EAST;
	return (count);
}

void	break_wall(t_maze *m, int x, int y, int dir)
{
	if (dir == NORTH && y > 1 && m->grid[y - 1][x] == WALL)
		m->grid[y - 1][x] = EMPTY;
	else if (dir == SOUTH && y < m->height - 2 && m->grid[y + 1][x] == WALL)
		m->grid[y + 1][x] = EMPTY;
	else if (dir == WEST && x > 1 && m->grid[y][x - 1] == WALL)
		m->grid[y][x - 1] = EMPTY;
	else if (dir == EAST && x < m->width - 2 && m->grid[y][x + 1] == WALL)
		m->grid[y][x + 1] = EMPTY;
}

void	process_cell(t_maze *m, int x, int y)
{
	int	walls[4];
	int	count;
	int	rand_idx;

	if (m->grid[y][x] != EMPTY)
		return ;
	count = count_walls(m, x, y, walls);
	if (count == 3)
	{
		rand_idx = rand() % count;
		break_wall(m, x, y, walls[rand_idx]);
	}
}

void	make_imperfect(t_maze *m)
{
	int	x;
	int	y;

	if (m->is_perfect)
		return ;
	y = 1;
	while (y < m->height - 1)
	{
		x = 1;
		while (x < m->width - 1)
		{
			process_cell(m, x, y);
			x += 2;
		}
		y += 2;
	}
}
