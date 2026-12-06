/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_hud_bar(t_engine *engine, t_rect box, int value, uint32_t color)
{
	t_rect	fill;

	fill = box;
	ft_fill_rect_alpha(engine, box, 0x00000000, 150);
	fill.w = box.w * value / 100;
	if (fill.w < 0)
		fill.w = 0;
	if (fill.w > box.w)
		fill.w = box.w;
	ft_fill_rect(engine, fill, color);
}

static void	ft_hud_stats(t_engine *engine)
{
	char	buf[64];
	t_text	style;

	style.scale = 2;
	style.color = 0xFFE8E8E8;
	style.x = 12;
	style.y = 8;
	snprintf(buf, sizeof(buf), "HP %d", engine->player.health);
	ft_draw_text(engine, buf, style);
	style.y += 18;
	snprintf(buf, sizeof(buf), "ARMOR %d", engine->player.armor);
	ft_draw_text(engine, buf, style);
	style.y += 18;
	snprintf(buf, sizeof(buf), "AMMO %d", engine->player.ammo);
	ft_draw_text(engine, buf, style);
	style.y += 18;
	snprintf(buf, sizeof(buf), "SCORE %d", engine->player.score);
	ft_draw_text(engine, buf, style);
	style.x = RENDER_WIDTH - 200;
	style.y = 8;
	ft_draw_text(engine, ft_theme_name(engine->theme), style);
	style.y += 18;
	ft_draw_text(engine, ft_weapon_name(engine->current_weapon), style);
}

static void	ft_hud_message(t_engine *engine)
{
	t_text	style;

	if (engine->message_timer <= 0.0)
		return ;
	style.scale = 2;
	style.color = 0xFFFFD060;
	style.y = RENDER_HEIGHT / 2 + 44;
	style.x = (RENDER_WIDTH - ft_text_width(engine->message, 2)) / 2;
	ft_draw_text(engine, engine->message, style);
}

int	ft_text_width(const char *text, int scale)
{
	int	n;

	n = 0;
	while (text[n])
		n++;
	if (n == 0)
		return (0);
	return (n * 6 * scale - scale);
}

void	ft_render_hud(t_engine *engine)
{
	ft_hud_stats(engine);
	ft_hud_bar(engine, ft_rect(12, 100, 140, 8),
		engine->player.health, 0xFF40E060);
	ft_hud_bar(engine, ft_rect(12, 112, 140, 8),
		engine->player.armor, 0xFF4080E0);
	ft_hud_bar(engine, ft_rect(12, 124, 140, 8),
		engine->player.ammo * 100 / 200, 0xFFE0C040);
	ft_fill_rect(engine, ft_rect(RENDER_WIDTH / 2 - 6,
			RENDER_HEIGHT / 2 - 1, 12, 2), 0xFFFFFFFF);
	ft_fill_rect(engine, ft_rect(RENDER_WIDTH / 2 - 1,
			RENDER_HEIGHT / 2 - 6, 2, 12), 0xFFFFFFFF);
	ft_hud_message(engine);
}
