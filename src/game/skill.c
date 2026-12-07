/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   skill.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

int	ft_xp_next(int level)
{
	if (level < 1)
		level = 1;
	return (100 + (level - 1) * 60);
}

int	ft_skill_has(t_engine *engine, int skill)
{
	if (skill < 0 || skill >= SKILL_COUNT)
		return (0);
	return ((engine->player.skills >> skill) & 1);
}

int	ft_skill_available(t_engine *engine, int skill)
{
	const t_skill	*st;

	if (skill < 0 || skill >= SKILL_COUNT)
		return (0);
	if (ft_skill_has(engine, skill))
		return (0);
	st = ft_skill_info(skill);
	if (st->parent >= 0 && !ft_skill_has(engine, st->parent))
		return (0);
	return (engine->player.points >= st->cost);
}

int	ft_skill_buy(t_engine *engine, int skill)
{
	const t_skill	*st;

	if (!ft_skill_available(engine, skill))
		return (0);
	st = ft_skill_info(skill);
	engine->player.points -= st->cost;
	engine->player.skills |= (1 << skill);
	ft_skill_apply(engine, skill);
	snprintf(engine->message, sizeof(engine->message), "%s UNLOCKED",
		st->name);
	engine->message_timer = 1.8;
	return (1);
}

void	ft_gain_xp(t_engine *engine, int amount)
{
	if (amount <= 0)
		return ;
	engine->player.xp += amount;
	while (engine->player.xp >= ft_xp_next(engine->player.level))
	{
		engine->player.xp -= ft_xp_next(engine->player.level);
		engine->player.level++;
		engine->player.points++;
		snprintf(engine->message, sizeof(engine->message),
			"LEVEL %d - +1 SKILL POINT", engine->player.level);
		engine->message_timer = 2.0;
	}
}
