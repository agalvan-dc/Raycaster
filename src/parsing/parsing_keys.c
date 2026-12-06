/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_keys.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static int	ft_set_geometry(t_maze *map, char **split)
{
	if (!ft_strncmp(split[0], "Width", 6))
		map->width = ft_atoi(split[1]);
	else if (!ft_strncmp(split[0], "Height", 7))
		map->height = ft_atoi(split[1]);
	else if (!ft_strncmp(split[0], "entry_x", 8))
		map->entry_x = ft_atof(split[1]);
	else if (!ft_strncmp(split[0], "entry_y", 8))
		map->entry_y = ft_atof(split[1]);
	else if (!ft_strncmp(split[0], "exit_x", 7))
		map->exit_x = ft_atof(split[1]);
	else if (!ft_strncmp(split[0], "exit_y", 7))
		map->exit_y = ft_atof(split[1]);
	else
		return (0);
	return (1);
}

static int	ft_set_dungeon(t_maze *map, char **split)
{
	if (!ft_strncmp(split[0], "Seed", 5))
	{
		map->seed = (unsigned int)ft_atoi(split[1]);
		map->has_seed = 1;
	}
	else if (!ft_strncmp(split[0], "Rooms", 6))
		map->room_count = ft_atoi(split[1]);
	else if (!ft_strncmp(split[0], "Hidden", 7))
		map->hidden_rooms = ft_atoi(split[1]);
	else if (!ft_strncmp(split[0], "Complexity", 11))
		map->complexity = ft_atoi(split[1]);
	else if (!ft_strncmp(split[0], "RoomTextures", 13))
		map->room_textures = ft_atoi(split[1]);
	else
		return (0);
	return (1);
}

int	ft_set_maze_val(t_maze *map, char **split)
{
	if (ft_set_geometry(map, split))
		return (1);
	return (ft_set_dungeon(map, split));
}
