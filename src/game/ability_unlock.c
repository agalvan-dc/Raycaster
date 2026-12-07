/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ability_unlock.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

int	ft_ability_unlocked(t_engine *engine, int ability)
{
	if (ability < 0 || ability >= ABILITY_COUNT)
		return (0);
	return (ft_skill_has(engine, SKILL_ABILITY_BASE + ability));
}

char	ft_ability_key(int ability)
{
	if (ability == ABILITY_DASH)
		return ('Q');
	if (ability == ABILITY_SHOCK)
		return ('E');
	return ('F');
}

int	ft_ability_can_use(t_engine *engine, int ability)
{
	const t_ability_stat	*a;

	a = ft_ability_info(ability);
	if (!ft_ability_unlocked(engine, ability))
	{
		snprintf(engine->message, sizeof(engine->message),
			"%s LOCKED - BUY IN LOADOUT", a->name);
		engine->message_timer = 1.2;
		return (0);
	}
	if (!ft_ability_ready(engine, ability))
	{
		snprintf(engine->message, sizeof(engine->message), "%s %.1fS",
			a->name, engine->ability_cd[ability]);
		engine->message_timer = 0.9;
		return (0);
	}
	return (1);
}
