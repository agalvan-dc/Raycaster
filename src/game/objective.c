/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   objective.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static int	ft_objective_target(t_engine *engine, int objective)
{
	int	target;

	if (objective == OBJ_HUNT)
	{
		target = 3 + engine->level * 2;
		if (target > engine->enemies_total)
			target = engine->enemies_total;
		return (target);
	}
	if (objective == OBJ_SCAVENGE)
		return (2 + engine->level / 2);
	if (objective == OBJ_BOSS)
		return (1);
	return (0);
}

static int	ft_boss_exists(t_engine *engine)
{
	int	i;

	i = 0;
	while (i < engine->sprite_count)
	{
		if (engine->sprite_list[i].active
			&& engine->sprite_list[i].type == SPR_WARDEN)
			return (1);
		i++;
	}
	return (0);
}

void	ft_objective_init(t_engine *engine)
{
	if (engine->game_mode == MODE_EXPLORE
		|| engine->game_mode == MODE_DEBUG)
		engine->objective = OBJ_NONE;
	else if (engine->level % BOSS_LEVEL_STEP == 0)
		engine->objective = OBJ_BOSS;
	else if (engine->game_mode == MODE_KILL_ALL)
		engine->objective = OBJ_HUNT;
	else if (engine->level % 3 == 1)
		engine->objective = OBJ_HUNT;
	else if (engine->level % 3 == 2)
		engine->objective = OBJ_SCAVENGE;
	else
		engine->objective = OBJ_NONE;
	engine->obj_target = ft_objective_target(engine, engine->objective);
	engine->obj_progress = 0;
	engine->obj_done = engine->obj_target <= 0;
	ft_objective_boss_gate(engine);
}

void	ft_objective_boss_gate(t_engine *engine)
{
	if (engine->objective != OBJ_BOSS || engine->obj_target <= 0
		|| engine->obj_done)
		return ;
	if (!ft_boss_exists(engine))
		engine->obj_done = 1;
}

void	ft_objective_add(t_engine *engine, int amount)
{
	if (engine->obj_done || amount <= 0)
		return ;
	if (engine->objective == OBJ_BOSS && amount < 10)
		return ;
	if (engine->objective == OBJ_HUNT && amount != 1)
		return ;
	if (engine->objective == OBJ_SCAVENGE && amount != 2)
		return ;
	if (engine->objective != OBJ_HUNT && engine->objective != OBJ_SCAVENGE
		&& engine->objective != OBJ_BOSS)
		return ;
	engine->obj_progress++;
	if (engine->obj_progress < engine->obj_target)
		return ;
	engine->obj_progress = engine->obj_target;
	engine->obj_done = 1;
	snprintf(engine->message, sizeof(engine->message), "OBJECTIVE COMPLETE");
	engine->message_timer = 2.0;
}
