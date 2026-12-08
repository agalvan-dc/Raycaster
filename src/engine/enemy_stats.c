/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_stats.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static t_enemy_stat	g_enemy[ENEMY_TYPE_COUNT] = {
{"LURKER", 55, 6, 100, 1.35, 1.10, 1.00, 1.0, 0.0},
{"SMILER", 90, 9, 160, 0.95, 1.30, 1.05, 1.3, 0.0},
{"BRUTE", 180, 15, 260, 0.65, 1.55, 1.35, 1.8, 0.0},
{"STALKER", 35, 5, 120, 2.10, 0.90, 0.85, 0.7, 0.0},
{"SPITTER", 70, 8, 180, 0.90, 1.00, 1.05, 1.6, 9.0},
{"SENTINEL", 240, 18, 340, 0.55, 1.60, 1.45, 2.0, 0.0},
{"WARDEN", 900, 26, 1200, 0.80, 1.85, 1.90, 1.1, 0.0}
};

t_enemy_stat	*ft_enemy_info(int type)
{
	int	index;

	index = type - SPR_LURKER;
	if (index < 0 || index >= ENEMY_TYPE_COUNT)
		index = 0;
	return (&g_enemy[index]);
}

const char	*ft_enemy_name(int type)
{
	int	index;

	index = type - SPR_LURKER;
	if (index < 0 || index >= ENEMY_TYPE_COUNT)
		return ("UNKNOWN");
	return (g_enemy[index].name);
}

int	ft_is_enemy_type(int type)
{
	return (type >= SPR_LURKER && type <= SPR_WARDEN);
}

int	ft_is_boss_type(int type)
{
	return (type == SPR_WARDEN);
}

int	ft_pick_enemy(void)
{
	int	roll;

	roll = rand() % 100;
	if (roll < 30)
		return (SPR_LURKER);
	if (roll < 50)
		return (SPR_STALKER);
	if (roll < 70)
		return (SPR_SMILER);
	if (roll < 84)
		return (SPR_SPITTER);
	if (roll < 94)
		return (SPR_BRUTE);
	return (SPR_SENTINEL);
}
