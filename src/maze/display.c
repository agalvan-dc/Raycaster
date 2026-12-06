/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "maze.h"

void	print_cell(char c)
{
	if (c == WALL)
		printf("%s", C_WALL);
	else if (c == EMPTY)
		printf("%s", C_EMPTY);
	else if (c == F_TWO)
		printf("%s", C_FTWO);
	else if (c == BLUE)
		printf("%s", C_BLUE);
	else if (c == RED)
		printf("%s", C_RED);
}

void	print_maze(t_maze *m)
{
	int	x;
	int	y;

	y = 0;
	while (y < m->height)
	{
		x = 0;
		while (x < m->width)
		{
			print_cell(m->grid[y][x]);
			x++;
		}
		printf("\n");
		y++;
	}
}
