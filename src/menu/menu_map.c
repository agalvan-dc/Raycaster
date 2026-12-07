/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"
#include "presets.h"

static const t_preset	g_presets[PRESET_COUNT] = {
{"BACKROOMS", 33, 25, 12, 2, 2, 0, 0, 4201},
{"OFFICE", 41, 29, 16, 2, 2, 1, 0, 4211},
{"POOLROOMS", 37, 27, 13, 3, 1, 2, 0, 4229},
{"PARKING", 49, 31, 18, 2, 2, 3, 0, 4243},
{"MALL", 45, 31, 20, 3, 2, 4, 0, 4259},
{"INDUSTRIAL", 51, 33, 18, 3, 3, 5, 1, 4271},
{"HOSPITAL", 39, 29, 15, 2, 2, 6, 0, 4283},
{"SUBWAY", 47, 31, 17, 2, 3, 7, 1, 4297},
{"HOTEL", 43, 33, 16, 3, 2, 8, 1, 4311},
{"RANDOM", 0, 0, 0, 2, 2, 0, 0, 0}
};

static void	ft_free_map(t_engine *engine)
{
	if (engine->map->grid)
		free_grid(engine->map->grid, engine->map->height);
	if (engine->map->texmap)
		free_texmap(engine->map->texmap, engine->map->height);
	engine->map->grid = NULL;
	engine->map->texmap = NULL;
}

const char	*ft_preset_name(int preset)
{
	if (preset < 0 || preset >= PRESET_COUNT)
		return ("RANDOM");
	return (g_presets[preset].name);
}

int	ft_rebuild_map(t_engine *engine)
{
	ft_free_map(engine);
	engine->map->width = engine->menu.width;
	engine->map->height = engine->menu.height;
	engine->map->room_count = engine->menu.rooms;
	engine->map->hidden_rooms = engine->menu.hidden;
	engine->map->complexity = engine->menu.complexity;
	engine->map->room_textures = engine->menu.room_tex;
	engine->map->has_seed = engine->menu.seed_set;
	engine->map->seed = (unsigned int)engine->menu.seed;
	if (engine->menu.seed_set)
		srand((unsigned int)engine->menu.seed);
	else
		srand(ft_menu_seed());
	if (!maze_generator(engine->map))
		return (0);
	ft_validate_exit(engine->map);
	ft_reset_game(engine);
	engine->theme = engine->menu.theme;
	engine->force_theme = 1;
	return (1);
}

void	ft_menu_apply_config(t_engine *engine)
{
	if (!ft_rebuild_map(engine))
		return ;
	engine->menu.width = engine->map->width;
	engine->menu.height = engine->map->height;
	engine->menu.rooms = engine->map->room_count;
}

void	ft_menu_load(t_engine *engine, int preset)
{
	const t_preset	*p;

	if (preset < 0 || preset >= PRESET_COUNT)
	{
		engine->menu.seed_set = 0;
		ft_menu_apply_config(engine);
		return ;
	}
	p = &g_presets[preset];
	engine->menu.width = p->width;
	engine->menu.height = p->height;
	engine->menu.rooms = p->rooms;
	engine->menu.hidden = p->hidden;
	engine->menu.complexity = p->complexity;
	engine->menu.theme = p->theme;
	engine->menu.room_tex = p->room_tex;
	engine->menu.seed = (int)p->seed;
	engine->menu.seed_set = p->seed != 0;
	ft_menu_apply_config(engine);
}
