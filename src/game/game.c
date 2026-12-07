/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

int	ft_run(int argc, char **argv)
{
	t_engine	engine;

	ft_memset(&engine, 0, sizeof(t_engine));
	if (!ft_init_game(&engine, argc, argv))
	{
		ft_cleanup_game(&engine);
		return (1);
	}
	ft_game_loop(&engine);
	ft_cleanup_game(&engine);
	return (0);
}

int	ft_init_game(t_engine *engine, int argc, char **argv)
{
	ft_memset(engine, 0, sizeof(t_engine));
	if (!ft_load_map(engine, argc, argv))
		return (0);
	ft_init_player(&engine->player, engine->map_data);
	ft_validate_exit(engine->map);
	if (!ft_init_engine(engine))
		return (0);
	if (!ft_generate_textures(engine))
		return (0);
	ft_spawn_sprites(engine);
	ft_init_mode(engine);
	ft_menu_init(engine);
	engine->theme = 0;
	engine->force_theme = 0;
	engine->current_weapon = WEAPON_PISTOL;
	engine->show_minimap = 1;
	engine->mouse_look = 1;
	engine->running = 1;
	ft_try_load_campaign(engine, argc, argv);
	return (1);
}

int	ft_load_map(t_engine *engine, int argc, char **argv)
{
	int	fd;
	int	ok;

	if (argc > 3)
		return (0);
	engine->map = &engine->map_data;
	if (argc < 2 || !ft_strncmp(argv[1], "--continue", 11))
		ok = ft_default_map(engine->map);
	else
	{
		fd = open(argv[1], O_RDONLY);
		if (fd < 0)
			return (0);
		ok = ft_parse_map(engine->map, fd);
		close(fd);
	}
	if (!ok || !ft_map_config(engine->map))
		return (0);
	ft_apply_mode(engine->map, argc, argv);
	if (engine->map->has_seed)
		srand((unsigned int)engine->map->seed);
	else
		srand((unsigned int)(time(NULL) ^ getpid()));
	return (maze_generator(engine->map));
}

void	ft_apply_mode(t_maze *map, int argc, char **argv)
{
	map->is_perfect = true;
	if (argc == 3 && !ft_strncmp(argv[2], "--imperfect", 12))
		map->is_perfect = false;
}

void	ft_cleanup_game(t_engine *engine)
{
	ft_destroy_engine(engine);
	if (engine->map && engine->map->grid)
		free_grid(engine->map->grid, engine->map->height);
	if (engine->map && engine->map->texmap)
		free_texmap(engine->map->texmap, engine->map->height);
}
