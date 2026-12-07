/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event_game.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_select_weapon(t_engine *engine, int weapon)
{
	ft_weapon_switch(engine, weapon);
}

static int	ft_key_ability(t_engine *engine, int key)
{
	if (key == SDLK_q)
		ft_use_ability(engine, ABILITY_DASH);
	else if (key == SDLK_e)
		ft_use_ability(engine, ABILITY_SHOCK);
	else if (key == SDLK_f)
		ft_use_ability(engine, ABILITY_HEAL);
	else
		return (0);
	return (1);
}

static void	ft_open_loadout(t_engine *engine)
{
	ft_menu_open(engine);
	ft_menu_goto(engine, MENU_LOADOUT, 0);
}

static int	ft_key_save(t_engine *engine, int key)
{
	if (key == SDLK_F11)
	{
		ft_load_game(engine);
		return (1);
	}
	if (key != SDLK_F12)
		return (0);
	ft_save_game(engine);
	snprintf(engine->message, sizeof(engine->message), "CAMPAIGN SAVED");
	engine->message_timer = 1.4;
	return (1);
}

void	ft_game_key(t_engine *engine, int key)
{
	if (ft_try_select_theme(engine, key))
		return ;
	if (key == SDLK_g)
	{
		engine->force_theme = !engine->force_theme;
		snprintf(engine->message, sizeof(engine->message), "WALLS %s",
			"GLOBAL/ROOM");
		engine->message_timer = 1.1;
	}
	else if (key >= SDLK_1 && key <= SDLK_8)
		ft_select_weapon(engine, key - SDLK_1);
	else if (ft_key_ability(engine, key) || ft_key_save(engine, key))
		return ;
	else if (key == SDLK_m)
		engine->show_minimap = !engine->show_minimap;
	else if (key == SDLK_SPACE)
		ft_shoot(engine);
	else if (key == SDLK_r)
		ft_reset_game(engine);
	else if (key == SDLK_TAB)
		ft_open_loadout(engine);
	else if (key == SDLK_v)
		engine->mouse_look = !engine->mouse_look;
}
