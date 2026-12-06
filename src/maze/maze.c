/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   maze.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "maze.h"

void	free_grid(char **grid, int height)
{
	int	i;

	if (!grid)
		return ;
	i = 0;
	while (i < height)
	{
		if (grid[i])
			free(grid[i]);
		i++;
	}
	free(grid);
}

void	free_texmap(int **texmap, int height)
{
	int	i;

	if (!texmap)
		return ;
	i = 0;
	while (i < height)
	{
		if (texmap[i])
			free(texmap[i]);
		i++;
	}
	free(texmap);
}

char	**alloc_grid(int width, int height)
{
	char	**grid;
	int		i;

	grid = malloc(sizeof(char *) * height);
	if (!grid)
		return (NULL);
	i = 0;
	while (i < height)
	{
		grid[i] = malloc(sizeof(char) * width);
		if (!grid[i])
		{
			free_grid(grid, i);
			return (NULL);
		}
		i++;
	}
	return (grid);
}

int	**alloc_texmap(int width, int height)
{
	int	**map;
	int	i;
	int	j;

	map = malloc(sizeof(int *) * height);
	if (!map)
		return (NULL);
	i = 0;
	while (i < height)
	{
		map[i] = malloc(sizeof(int) * width);
		if (!map[i])
		{
			free_texmap(map, i);
			return (NULL);
		}
		j = 0;
		while (j < width)
		{
			map[i][j] = 0;
			j++;
		}
		i++;
	}
	return (map);
}

int	maze_generator(t_maze *map)
{
	if (map->width <= 0 || map->height <= 0)
		dungeon_auto_size(map);
	if (map->width % 2 == 0)
		map->width += 1;
	if (map->height % 2 == 0)
		map->height += 1;
	map->grid = alloc_grid(map->width, map->height);
	if (!map->grid)
		return (0);
	init_grid(map);
	if (map->room_textures)
	{
		map->texmap = alloc_texmap(map->width, map->height);
		if (!map->texmap)
			return (0);
	}
	return (dungeon_generate(map));
}
