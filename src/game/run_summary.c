/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_summary.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/08 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_run_summary(t_engine *engine)
{
	char	buf[64];
	t_text	style;

	style.scale = 1;
	style.color = 0xFFB8C0C8;
	style.x = 410;
	style.y = 60;
	snprintf(buf, sizeof(buf), "LEVEL %d  KILLS %d  SCORE %d",
		engine->level, engine->kills, engine->player.score);
	ft_draw_text(engine, buf, style);
}
