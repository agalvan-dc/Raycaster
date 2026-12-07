/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_menu_init(t_engine *engine)
{
	ft_memset(&engine->menu, 0, sizeof(t_menu));
	engine->menu.screen = MENU_MAIN;
	engine->menu.width = engine->map->width;
	engine->menu.height = engine->map->height;
	engine->menu.rooms = engine->map->room_count;
	engine->menu.hidden = engine->map->hidden_rooms;
	engine->menu.complexity = engine->map->complexity;
	engine->menu.theme = engine->theme;
	engine->menu.room_tex = engine->map->room_textures;
	engine->menu.seed = (int)engine->map->seed;
	engine->menu.seed_set = engine->map->has_seed;
	engine->menu.mode = engine->game_mode;
}

void	ft_menu_open(t_engine *engine)
{
	engine->menu.open = 1;
	engine->menu.screen = MENU_MAIN;
	engine->menu.cursor = 0;
	engine->menu.loadout_tab = 0;
	SDL_SetRelativeMouseMode(SDL_FALSE);
}

void	ft_menu_close(t_engine *engine)
{
	engine->menu.open = 0;
	engine->menu.screen = MENU_CLOSED;
	SDL_SetRelativeMouseMode(SDL_TRUE);
	if (engine->intermission)
		ft_intermission_finish(engine);
}

void	ft_menu_toggle(t_engine *engine)
{
	if (engine->menu.open)
		ft_menu_close(engine);
	else
		ft_menu_open(engine);
}
