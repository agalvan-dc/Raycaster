/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud_info.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_hud_info(t_engine *engine)
{
	char	buf[64];
	t_text	style;

	style.scale = 2;
	style.color = 0xFFE8E8E8;
	style.x = RENDER_WIDTH - 200;
	style.y = 8;
	snprintf(buf, sizeof(buf), "%s LV %d P%d",
		ft_mode_name(engine->game_mode), engine->level,
		engine->player.points);
	ft_draw_text(engine, buf, style);
	style.y += 18;
	snprintf(buf, sizeof(buf), "XP %d  HOSTILES %d",
		engine->player.xp, ft_count_enemies(engine));
	ft_draw_text(engine, buf, style);
	style.y += 18;
	if (!engine->force_theme && engine->map->room_textures)
		ft_draw_text(engine, "ROOM THEMES", style);
	else
		ft_draw_text(engine, ft_theme_name(engine->theme), style);
	style.y += 18;
	ft_draw_text(engine, ft_weapon_name(engine->current_weapon), style);
}
