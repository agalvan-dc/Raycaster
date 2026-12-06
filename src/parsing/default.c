/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   default.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

int	ft_default_map(t_maze *map)
{
	ft_init_maze_struct(map);
	map->width = -1;
	map->height = -1;
	map->room_count = 14;
	map->complexity = 2;
	map->room_textures = 1;
	map->hidden_rooms = 2;
	return (1);
}
