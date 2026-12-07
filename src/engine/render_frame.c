/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_frame.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static int	ft_horizon(t_engine *engine)
{
	int	h;
	int	bob;
	int	shake;

	bob = (int)(sin(engine->player.bob_phase) * 3.0
			* engine->player.bob_amount);
	shake = 0;
	if (engine->shake_timer > 0.0)
		shake = (int)(sin(engine->time * 90.0) * 3.0);
	h = RENDER_HEIGHT / 2 + (int)engine->player.pitch + bob + shake;
	if (h < 64)
		h = 64;
	if (h > RENDER_HEIGHT - 64)
		h = RENDER_HEIGHT - 64;
	return (h);
}

void	ft_render_map_layer(t_engine *engine)
{
	if (engine->game_mode == MODE_DEBUG)
		ft_render_debug(engine);
	else if (engine->show_minimap)
		ft_render_minimap(engine);
}

static void	ft_present(t_engine *engine)
{
	SDL_UnlockTexture(engine->screen_texture);
	SDL_RenderClear(engine->prenderer);
	SDL_RenderCopy(engine->prenderer, engine->screen_texture, NULL, NULL);
	SDL_RenderPresent(engine->prenderer);
}

void	ft_render_frame(t_engine *engine)
{
	void	*raw;
	int		pitch;

	if (!engine || !engine->screen_texture)
		return ;
	SDL_LockTexture(engine->screen_texture, NULL, &raw, &pitch);
	engine->pixels = (uint32_t *)raw;
	engine->pitch = pitch / 4;
	engine->horizon = ft_horizon(engine);
	ft_render_floor_ceiling(engine);
	ft_render_walls(engine);
	ft_render_sprites(engine);
	ft_render_atmosphere(engine);
	ft_render_weapon(engine);
	ft_render_hud(engine);
	ft_render_map_layer(engine);
	ft_render_overlay(engine);
	if (engine->menu.open)
		ft_menu_render(engine);
	ft_present(engine);
}
