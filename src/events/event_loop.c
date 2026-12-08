/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event_loop.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_update_timers(t_engine *engine)
{
	if (engine->muzzle_timer > 0.0)
		engine->muzzle_timer -= engine->dt;
	if (engine->weapon_anim_timer > 0.0)
		engine->weapon_anim_timer -= engine->dt;
	if (engine->switch_timer > 0.0)
		engine->switch_timer -= engine->dt;
	if (engine->shake_timer > 0.0)
		engine->shake_timer -= engine->dt;
	if (engine->message_timer > 0.0)
		engine->message_timer -= engine->dt;
	if (engine->flash_timer > 0.0)
		engine->flash_timer -= engine->dt;
	if (engine->boss_alert > 0.0)
		engine->boss_alert -= engine->dt;
	if (engine->fire_cd > 0.0)
		engine->fire_cd -= engine->dt;
	ft_update_abilities(engine, engine->dt);
	if (engine->dt > 0.0001)
		engine->fps = engine->fps * 0.9 + (1.0 / engine->dt) * 0.1;
}

static void	ft_tick(t_engine *engine)
{
	if (engine->menu.open)
	{
		ft_render_frame(engine);
		return ;
	}
	ft_update_player(engine);
	ft_update_sprites(engine, engine->dt);
	ft_update_timers(engine);
	ft_render_frame(engine);
}

void	ft_game_loop(t_engine *engine)
{
	Uint32	prev;
	Uint32	now;
	Uint32	frame;

	prev = SDL_GetTicks();
	while (engine->running)
	{
		now = SDL_GetTicks();
		engine->dt = (now - prev) / 1000.0;
		if (engine->dt > 0.05)
			engine->dt = 0.05;
		prev = now;
		engine->time += engine->dt;
		ft_handle_events(engine);
		if (engine->running)
			ft_tick(engine);
		frame = SDL_GetTicks() - now;
		if (frame < 16)
			SDL_Delay(16 - frame);
	}
}
