/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   skill_stats.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static const t_skill	g_skill[SKILL_COUNT] = {
{"TOUGHNESS", -1, 1, SKILL_HP, 25, "+25 MAX HP"},
{"THICK SKIN", 0, 1, SKILL_ARMOR, 10, "10% DAMAGE RESIST"},
{"REGENERATION", 1, 2, SKILL_REGEN, 1, "SLOW HEALTH REGEN"},
{"MARKSMAN", -1, 1, SKILL_DAMAGE, 15, "+15% WEAPON DAMAGE"},
{"QUICK HANDS", 3, 1, SKILL_FIRE_RATE, 15, "+15% FIRE RATE"},
{"EXECUTIONER", 4, 2, SKILL_CRIT, 15, "15% CRIT CHANCE"},
{"LIGHT FEET", -1, 1, SKILL_SPEED, 12, "+12% MOVE SPEED"},
{"SCAVENGER", 6, 1, SKILL_AMMO, 50, "+50% AMMO PICKUP"},
{"MAGNET", 7, 2, SKILL_MAGNET, 1, "LARGER PICKUP RADIUS"},
{"DASH", 6, 1, SKILL_ACTIVE, 0, "UNLOCK Q DASH"},
{"SHOCKWAVE", 3, 1, SKILL_ACTIVE, 1, "UNLOCK E SHOCKWAVE"},
{"MEND", 2, 2, SKILL_ACTIVE, 2, "UNLOCK F MEND"}
};

const t_skill	*ft_skill_info(int skill)
{
	if (skill < 0 || skill >= SKILL_COUNT)
		skill = 0;
	return (&g_skill[skill]);
}

const char	*ft_skill_name(int skill)
{
	if (skill < 0 || skill >= SKILL_COUNT)
		return ("UNKNOWN");
	return (g_skill[skill].name);
}
