/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud_objective.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_hud_objective(t_engine *engine)
{
	char	buf[48];
	t_text	style;

	if (engine->objective == OBJ_NONE)
		return ;
	ft_objective_text(engine, buf, (int) sizeof(buf));
	style.scale = 2;
	style.y = 8;
	style.color = 0xFFE0C040;
	if (engine->obj_done)
		style.color = 0xFF60E080;
	style.x = (RENDER_WIDTH - ft_text_width(buf, 2)) / 2;
	ft_draw_text(engine, buf, style);
}

void	ft_hud_boss(t_engine *engine)
{
	t_sprite	*b;
	t_rect		box;
	t_text		style;
	char		buf[48];
	int			pct;

	b = ft_boss_sprite(engine);
	if (!b)
		return ;
	pct = b->health * 100 / (ft_enemy_info(SPR_WARDEN)->health
			+ engine->level * 60);
	if (pct < 0)
		pct = 0;
	if (pct > 100)
		pct = 100;
	box = ft_rect(RENDER_WIDTH / 2 - 110, 30, 220, 8);
	ft_fill_rect_alpha(engine, box, 0x00000000, 160);
	ft_fill_rect(engine, ft_rect(box.x, box.y, box.w * pct / 100, box.h),
		0xFFE03040);
	style.scale = 1;
	style.color = 0xFFFFB0B0;
	style.x = box.x;
	style.y = box.y + 10;
	snprintf(buf, sizeof(buf), "WARDEN %d", b->health);
	ft_draw_text(engine, buf, style);
}
