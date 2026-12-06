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
	if (key >= SDLK_F1 && key <= SDLK_F6)
	{
		engine->theme = key - SDLK_F1;
		engine->force_theme = 1;
		snprintf(engine->message, sizeof(engine->message), "THEME %s",
			ft_theme_name(engine->theme));
		engine->message_timer = 1.3;
	}
	else if (key == SDLK_g)
	{
		engine->force_theme = !engine->force_theme;
		snprintf(engine->message, sizeof(engine->message), "WALLS %s",
			"GLOBAL/ROOM");
		engine->message_timer = 1.1;
	}
	else if (key >= SDLK_1 && key <= SDLK_3)
		ft_select_weapon(engine, key - SDLK_1);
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
