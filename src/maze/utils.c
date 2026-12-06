/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "maze.h"

void	shuffle_dirs(int *dirs)
{
	int	i;
	int	j;
	int	tmp;

	i = 0;
	while (i < 4)
	{
		j = rand() % 4;
		tmp = dirs[i];
		dirs[i] = dirs[j];
		dirs[j] = tmp;
		i++;
	}
}

void	init_dirs(int *dirs)
{
	dirs[0] = NORTH;
	dirs[1] = SOUTH;
	dirs[2] = WEST;
	dirs[3] = EAST;
	shuffle_dirs(dirs);
}
