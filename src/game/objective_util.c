/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   objective_util.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

int	ft_objective_ready(t_engine *engine)
{
	return (engine->obj_done || engine->obj_target <= 0);
}

void	ft_objective_text(t_engine *engine, char *buf, int size)
{
	if (engine->objective == OBJ_HUNT)
		snprintf(buf, size, "HUNT %d/%d", engine->obj_progress,
			engine->obj_target);
	else if (engine->objective == OBJ_SCAVENGE)
		snprintf(buf, size, "SCAVENGE %d/%d", engine->obj_progress,
			engine->obj_target);
	else if (engine->objective == OBJ_BOSS)
		snprintf(buf, size, "SLAY WARDEN");
	else
		snprintf(buf, size, "ESCAPE");
}
