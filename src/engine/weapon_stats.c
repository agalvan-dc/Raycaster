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
{32, 1, 0.006, 0.30, 14.0, 1, "PISTOL", 160, 24, "BULLETS"},
{16, 6, 0.110, 0.85, 8.0, 1, "SHOTGUN", 60, 8, "SHELLS"},
{11, 1, 0.030, 0.09, 11.0, 1, "SMG", 240, 40, "9MM"},
{48, 1, 0.004, 0.55, 20.0, 1, "RIFLE", 120, 18, "5.56"},
{120, 1, 0.000, 1.20, 24.0, 1, "RAILGUN", 60, 6, "CELLS"},
{70, 1, 0.045, 0.45, 16.0, 1, "PLASMA", 100, 15, "PLASMA"},
{10, 4, 0.180, 0.20, 6.0, 1, "FLAMER", 300, 60, "FUEL"},
{22, 10, 0.160, 1.00, 7.0, 1, "DOUBLE", 40, 6, "12GA"}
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
