/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pickup_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static const int	g_ammo_weapon[8] = {
	WEAPON_PISTOL, WEAPON_SHOTGUN, WEAPON_SMG, WEAPON_RIFLE,
	WEAPON_RAILGUN, WEAPON_PLASMA, WEAPON_FLAMER, WEAPON_DOUBLE
};

static const int	g_ammo_sprite[8] = {
	SPR_AMMO, SPR_SHELLS, SPR_SMG_AMMO, SPR_RIFLE_AMMO,
	SPR_RAIL_AMMO, SPR_PLASMA_AMMO, SPR_FUEL, SPR_DOUBLE_AMMO
};

int	ft_pickup_weapon(int type)
{
	int	i;

	i = 0;
	while (i < 8)
	{
		if (g_ammo_sprite[i] == type)
			return (g_ammo_weapon[i]);
		i++;
	}
	return (-1);
}

int	ft_is_ammo_pickup(int type)
{
	return (ft_pickup_weapon(type) >= 0);
}

int	ft_ammo_pick(void)
{
	int	roll;

	roll = rand() % 100;
	if (roll < 40)
		return (SPR_AMMO);
	if (roll < 65)
		return (SPR_SHELLS);
	if (roll < 80)
		return (SPR_SMG_AMMO);
	if (roll < 87)
		return (SPR_RIFLE_AMMO);
	if (roll < 92)
		return (SPR_RAIL_AMMO);
	if (roll < 96)
		return (SPR_PLASMA_AMMO);
	if (roll < 99)
		return (SPR_FUEL);
	return (SPR_DOUBLE_AMMO);
}
