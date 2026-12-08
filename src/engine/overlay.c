/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   overlay.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_overlay_title(t_engine *engine, t_text style)
{
	if (engine->won)
	{
		style.color = 0xFF60FF90;
		style.x = (RENDER_WIDTH - ft_text_width("YOU ESCAPED", 4)) / 2;
		ft_draw_text(engine, "YOU ESCAPED", style);
	}
	else
	{
		style.color = 0xFFFF5050;
		style.x = (RENDER_WIDTH - ft_text_width("YOU DIED", 4)) / 2;
		ft_draw_text(engine, "YOU DIED", style);
	}
}

static void	ft_overlay_flash(t_engine *engine)
{
	int	alpha;

	if (engine->flash_timer <= 0.0)
		return ;
	alpha = (int)(engine->flash_timer * 900.0);
	if (alpha > 150)
		alpha = 150;
	ft_fill_rect_alpha(engine, ft_rect(0, 0, RENDER_WIDTH, RENDER_HEIGHT),
		engine->flash_color, alpha);
}

void	ft_render_overlay(t_engine *engine)
{
	t_text	style;

	ft_overlay_flash(engine);
	if (engine->player.hurt_timer > 0.0)
		ft_fill_rect_alpha(engine, ft_rect(0, 0, RENDER_WIDTH,
				RENDER_HEIGHT), 0x00FF0000, 70);
	if (!engine->won && !engine->dead)
		return ;
	ft_fill_rect_alpha(engine, ft_rect(0, 0, RENDER_WIDTH, RENDER_HEIGHT),
		0x00000000, 190);
	style.scale = 4;
	style.y = RENDER_HEIGHT / 2 - 60;
	ft_overlay_title(engine, style);
	style.scale = 2;
	style.color = 0xFFE0E0E0;
	style.y = RENDER_HEIGHT / 2 + 20;
	style.x = (RENDER_WIDTH - ft_text_width("PRESS R TO RESTART", 2)) / 2;
	ft_draw_text(engine, "PRESS R TO RESTART", style);
}
