/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_init.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_find_spawn(t_maze maze, int *gx, int *gy)
{
	int	x;
	int	y;

	*gx = (int)maze.entry_x + maze.width / 2;
	*gy = maze.height / 2 - (int)maze.entry_y;
	if (*gx >= 1 && *gx < maze.width - 1
		&& *gy >= 1 && *gy < maze.height - 1
		&& !ft_is_wall_char(maze.grid[*gy][*gx]))
		return ;
	y = 1;
	while (y < maze.height - 1)
	{
		x = 1;
		while (x < maze.width - 1 && ft_is_wall_char(maze.grid[y][x]))
			x++;
		if (x < maze.width - 1)
		{
			*gx = x;
			*gy = y;
			return ;
		}
		y++;
	}
}

void	ft_init_player(t_player *player, t_maze maze)
{
	int	gx;
	int	gy;

	ft_find_spawn(maze, &gx, &gy);
	player->pos_x = gx + 0.5;
	player->pos_y = gy + 0.5;
	player->dir_x = 0.0;
	player->dir_y = -1.0;
	player->x_plane = FOV_PLANE;
	player->y_plane = 0.0;
	ft_player_stats(player);
	player->alive = 1;
}

void	ft_rotate_player(t_player *player, double angle)
{
	double	old_dir;
	double	old_plane;

	old_dir = player->dir_x;
	old_plane = player->x_plane;
	player->dir_x = player->dir_x * cos(angle) - player->dir_y * sin(angle);
	player->dir_y = old_dir * sin(angle) + player->dir_y * cos(angle);
	player->x_plane = player->x_plane * cos(angle)
		- player->y_plane * sin(angle);
	player->y_plane = old_plane * sin(angle) + player->y_plane * cos(angle);
}

void	ft_validate_exit(t_maze *maze)
{
	int	gx;
	int	gy;
	int	i;

	gx = (int)maze->exit_x + maze->width / 2;
	gy = maze->height / 2 - (int)maze->exit_y;
	if (gx >= 1 && gx < maze->width - 1 && gy >= 1 && gy < maze->height - 1
		&& !ft_is_wall_char(maze->grid[gy][gx]))
	{
		maze->grid[gy][gx] = 'E';
		return ;
	}
	i = 0;
	while (i < 4000)
	{
		gx = rand() % (maze->width - 2) + 1;
		gy = rand() % (maze->height - 2) + 1;
		if (!ft_is_wall_char(maze->grid[gy][gx]))
		{
			maze->grid[gy][gx] = 'E';
			return ;
		}
		i++;
	}
}

void	ft_check_exit(t_engine *engine)
{
	int	cx;
	int	cy;

	cx = (int)engine->player.pos_x;
	cy = (int)engine->player.pos_y;
	if (cx < 0 || cy < 0 || cx >= engine->map->width
		|| cy >= engine->map->height)
		return ;
	if (engine->map->grid[cy][cx] == 'E')
	{
		if (!engine->on_exit && !engine->won && !engine->dead)
			ft_exit_reached(engine);
		engine->on_exit = 1;
	}
	else
		engine->on_exit = 0;
}
