/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu_action.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_menu_main_action(t_engine *engine)
{
	int	cursor;

	cursor = engine->menu.cursor;
	if (cursor == 0)
		ft_menu_close(engine);
	else if (cursor == 1)
		ft_menu_goto(engine, MENU_MAPS, 0);
	else if (cursor == 2)
		ft_menu_goto(engine, MENU_CONFIG, 0);
	else if (cursor == 3)
		ft_menu_goto(engine, MENU_MODES, engine->game_mode);
	else if (cursor == 4)
		ft_menu_goto(engine, MENU_WEAPONS, engine->current_weapon);
	else if (cursor == 5)
		ft_menu_goto(engine, MENU_SKILLS, 0);
	else
		engine->running = 0;
}

static void	ft_menu_map_action(t_engine *engine)
{
	ft_menu_load(engine, engine->menu.cursor);
	engine->menu.screen = MENU_MAIN;
	engine->menu.cursor = 0;
}

static void	ft_menu_config_action(t_engine *engine)
{
	ft_menu_apply_config(engine);
	engine->menu.screen = MENU_MAIN;
	engine->menu.cursor = 0;
}

static void	ft_menu_weapon_action(t_engine *engine)
{
	engine->current_weapon = engine->menu.cursor;
	engine->fire_cd = 0.0;
	engine->menu.screen = MENU_MAIN;
	engine->menu.cursor = 0;
}

void	ft_menu_activate(t_engine *engine)
{
	if (engine->menu.screen == MENU_MAPS)
		ft_menu_map_action(engine);
	else if (engine->menu.screen == MENU_CONFIG)
		ft_menu_config_action(engine);
	else if (engine->menu.screen == MENU_WEAPONS)
		ft_menu_weapon_action(engine);
	else if (engine->menu.screen == MENU_SKILLS)
		ft_menu_skills_action(engine);
	else if (engine->menu.screen == MENU_MODES)
		ft_menu_mode_action(engine);
	else
		ft_menu_main_action(engine);
}
