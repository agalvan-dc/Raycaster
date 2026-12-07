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
