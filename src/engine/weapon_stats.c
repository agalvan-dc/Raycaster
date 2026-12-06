/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   weapon_stats.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static t_weapon_stat	g_weapon[WEAPON_COUNT] = {
{32, 1, 0.006, 0.30, 14.0, 1, "PISTOL"},
{16, 6, 0.110, 0.85, 8.0, 1, "SHOTGUN"},
{11, 1, 0.030, 0.09, 11.0, 1, "SMG"}
};

t_weapon_stat	*ft_weapon_info(int weapon)
{
	if (weapon < 0 || weapon >= WEAPON_COUNT)
		weapon = 0;
	return (&g_weapon[weapon]);
}

const char	*ft_weapon_name(int weapon)
{
	if (weapon < 0 || weapon >= WEAPON_COUNT)
		return ("UNKNOWN");
	return (g_weapon[weapon].name);
}
