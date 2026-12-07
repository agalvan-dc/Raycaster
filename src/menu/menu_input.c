/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu_input.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static int	ft_menu_count(t_engine *engine)
{
	if (engine->menu.screen == MENU_MAPS)
		return (PRESET_COUNT);
	if (engine->menu.screen == MENU_CONFIG)
		return (8);
	if (engine->menu.screen == MENU_WEAPONS)
		return (WEAPON_COUNT);
	if (engine->menu.screen == MENU_SKILLS)
		return (SKILL_COUNT);
	if (engine->menu.screen == MENU_LOADOUT)
	{
		if (engine->menu.loadout_tab == 0)
			return (WEAPON_COUNT);
		if (engine->menu.loadout_tab == 1)
			return (SKILL_ABILITY_BASE);
		return (ABILITY_COUNT);
	}
	if (engine->menu.screen == MENU_MODES)
		return (MODE_COUNT);
	return (6);
}

void	ft_menu_nav(t_engine *engine, int dir)
{
	int	count;

	count = ft_menu_count(engine);
	engine->menu.cursor += dir;
	if (engine->menu.cursor < 0)
		engine->menu.cursor = count - 1;
	if (engine->menu.cursor >= count)
		engine->menu.cursor = 0;
}

void	ft_menu_key(t_engine *engine, int key)
{
	if (key == SDLK_UP || key == SDLK_w)
		ft_menu_nav(engine, -1);
	else if (key == SDLK_DOWN || key == SDLK_s)
		ft_menu_nav(engine, 1);
	else if (key == SDLK_LEFT || key == SDLK_a)
		ft_menu_adjust(engine, -1);
	else if (key == SDLK_RIGHT || key == SDLK_d)
		ft_menu_adjust(engine, 1);
	else if (key == SDLK_RETURN || key == SDLK_KP_ENTER
		|| key == SDLK_SPACE)
		ft_menu_activate(engine);
	else if (key == SDLK_ESCAPE || key == SDLK_BACKSPACE
		|| key == SDLK_TAB)
	{
		if (engine->menu.screen == MENU_MAIN
			|| engine->menu.screen == MENU_LOADOUT)
			ft_menu_close(engine);
		else
		{
			engine->menu.screen = MENU_MAIN;
			engine->menu.cursor = 0;
		}
	}
}
