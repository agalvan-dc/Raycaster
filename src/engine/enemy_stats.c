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
{"LURKER", 55, 6, 100, 1.35, 1.10, 1.00, 1.0},
{"SMILER", 90, 9, 160, 0.95, 1.30, 1.05, 1.3},
{"BRUTE", 180, 15, 260, 0.65, 1.55, 1.35, 1.8}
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
	return (type >= SPR_LURKER && type <= SPR_BRUTE);
}

int	ft_pick_enemy(void)
{
	int	roll;

	roll = rand() % 100;
	if (roll < 55)
		return (SPR_LURKER);
	if (roll < 85)
		return (SPR_SMILER);
	return (SPR_BRUTE);
}
