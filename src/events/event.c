/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_select_weapon(t_engine *engine, int weapon)
{
	engine->current_weapon = weapon;
	engine->fire_cd = 0.0;
	snprintf(engine->message, sizeof(engine->message), "WEAPON %s",
		ft_weapon_name(weapon));
	engine->message_timer = 1.3;
}

static void	ft_game_key(t_engine *engine, int key)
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
	else if (key == SDLK_q)
		ft_use_ability(engine, ABILITY_DASH);
	else if (key == SDLK_e)
		ft_use_ability(engine, ABILITY_SHOCK);
	else if (key == SDLK_f)
		ft_use_ability(engine, ABILITY_HEAL);
	else if (key == SDLK_F5)
		ft_save_game(engine);
	else if (key == SDLK_m)
		engine->show_minimap = !engine->show_minimap;
	else if (key == SDLK_SPACE)
		ft_shoot(engine);
	else if (key == SDLK_r)
		ft_reset_game(engine);
	else if (key == SDLK_TAB)
		engine->mouse_look = !engine->mouse_look;
}

static void	ft_handle_key(t_engine *engine, int key)
{
	if (key == SDLK_ESCAPE)
	{
		if (engine->menu.open)
			ft_menu_close(engine);
		else
			ft_menu_open(engine);
		return ;
	}
	if (key == SDLK_F7)
	{
		ft_cycle_mode(engine);
		return ;
	}
	if (engine->menu.open)
		ft_menu_key(engine, key);
	else
		ft_game_key(engine, key);
}

static void	ft_handle_mouse(t_engine *engine, int dx)
{
	double	rot;

	if (!engine->mouse_look || engine->menu.open)
		return ;
	rot = dx * 0.003;
	ft_rotate_player(&engine->player, rot);
}

void	ft_handle_events(t_engine *engine)
{
	SDL_Event	ev;

	while (SDL_PollEvent(&ev))
	{
		if (ev.type == SDL_QUIT)
			engine->running = 0;
		else if (ev.type == SDL_KEYDOWN)
			ft_handle_key(engine, ev.key.keysym.sym);
		else if (ev.type == SDL_MOUSEMOTION)
			ft_handle_mouse(engine, ev.motion.xrel);
	}
}
