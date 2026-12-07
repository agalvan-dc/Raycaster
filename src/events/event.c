/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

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
