/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ability.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static t_ability_stat	g_ability[ABILITY_COUNT] = {
{"DASH", 6.0, 10, 0.0},
{"SHOCKWAVE", 10.0, 55, 5.5},
{"MEND", 15.0, 35, 0.0}
};

t_ability_stat	*ft_ability_info(int ability)
{
	if (ability < 0 || ability >= ABILITY_COUNT)
		ability = 0;
	return (&g_ability[ability]);
}

const char	*ft_ability_name(int ability)
{
	if (ability < 0 || ability >= ABILITY_COUNT)
		return ("UNKNOWN");
	return (g_ability[ability].name);
}

double	ft_ability_cooldown(int ability)
{
	if (ability < 0 || ability >= ABILITY_COUNT)
		return (0.0);
	return (g_ability[ability].cooldown);
}

int	ft_ability_ready(t_engine *engine, int ability)
{
	if (ability < 0 || ability >= ABILITY_COUNT)
		return (0);
	return (engine->ability_cd[ability] <= 0.0);
}

void	ft_update_abilities(t_engine *engine, double dt)
{
	int	i;

	i = 0;
	while (i < ABILITY_COUNT)
	{
		if (engine->ability_cd[i] > 0.0)
			engine->ability_cd[i] -= dt;
		i++;
	}
}
