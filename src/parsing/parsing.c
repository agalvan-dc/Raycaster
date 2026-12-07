/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_init_maze_struct(t_maze *map)
{
	map->grid = NULL;
	map->texmap = NULL;
	map->width = -1;
	map->height = -1;
	map->entry_x = 0.0f;
	map->entry_y = 0.0f;
	map->exit_x = 0.0f;
	map->exit_y = 0.0f;
	map->is_perfect = false;
	map->seed = 0;
	map->has_seed = 0;
	map->room_textures = 0;
	map->complexity = 2;
	map->room_count = 0;
	map->hidden_rooms = 2;
	map->room_total = 0;
}

int	ft_map_config(t_maze *map)
{
	float	w_half;
	float	h_half;

	if (map->width == 0 || map->height == 0)
		return (0);
	if ((map->width > 0 && map->width < 9)
		|| (map->height > 0 && map->height < 9))
		return (0);
	if (map->width < 0 || map->height < 0)
		return (1);
	w_half = map->width / 2.0f;
	h_half = map->height / 2.0f;
	if (map->entry_x < -w_half || map->entry_x > w_half)
		return (0);
	if (map->entry_y < -h_half || map->entry_y > h_half)
		return (0);
	if (map->exit_x < -w_half || map->exit_x > w_half)
		return (0);
	if (map->exit_y < -h_half || map->exit_y > h_half)
		return (0);
	return (1);
}

int	ft_assign_maze_value(t_maze *map, char *str)
{
	char	**split;
	int		valid;

	if (str[0] == '#' || str[0] == '\n')
		return (1);
	split = ft_split(str, ' ');
	if (!split || !split[0] || !split[1])
	{
		if (split)
			ft_free_all(split);
		return (1);
	}
	valid = ft_set_maze_val(map, split);
	ft_free_all(split);
	return (valid);
}

int	ft_parse_map(t_maze *map, int fd)
{
	char	*str;

	ft_init_maze_struct(map);
	str = get_next_line(fd);
	while (str)
	{
		if (!ft_assign_maze_value(map, str))
		{
			free(str);
			return (0);
		}
		free(str);
		str = get_next_line(fd);
	}
	return (1);
}
