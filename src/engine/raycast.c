/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

int	ft_is_wall_char(char c)
{
	if (c == WALL || c == F_TWO)
		return (1);
	return (0);
}

int	ft_cell_is_wall(t_maze *map, int x, int y)
{
	if (!map || !map->grid)
		return (1);
	if (x < 0 || y < 0 || x >= map->width || y >= map->height)
		return (1);
	return (ft_is_wall_char(map->grid[y][x]));
}

int	ft_can_stand(t_maze *map, double x, double y, double radius)
{
	if (ft_cell_is_wall(map, (int)(x - radius), (int)(y - radius)))
		return (0);
	if (ft_cell_is_wall(map, (int)(x + radius), (int)(y - radius)))
		return (0);
	if (ft_cell_is_wall(map, (int)(x - radius), (int)(y + radius)))
		return (0);
	if (ft_cell_is_wall(map, (int)(x + radius), (int)(y + radius)))
		return (0);
	return (1);
}
