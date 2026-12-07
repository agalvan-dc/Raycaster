/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   weapon_unlock.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

int	ft_weapon_unlocked(t_engine *engine, int weapon)
{
	if (weapon < 0 || weapon >= WEAPON_COUNT)
		return (0);
	return ((engine->player.weapons >> weapon) & 1);
}

int	ft_first_unlocked(t_engine *engine)
{
	int	i;

	i = 0;
	while (i < WEAPON_COUNT)
	{
		if (ft_weapon_unlocked(engine, i))
			return (i);
		i++;
	}
	return (0);
}

void	ft_unlock_weapon(t_engine *engine, int weapon)
{
	const t_weapon_stat	*w;

	if (weapon < 0 || weapon >= WEAPON_COUNT)
		return ;
	engine->player.weapons |= (1 << weapon);
	w = ft_weapon_info(weapon);
	if (engine->player.ammo[weapon] < w->pickup_ammo)
		engine->player.ammo[weapon] = w->pickup_ammo;
	snprintf(engine->message, sizeof(engine->message),
		"WEAPON UNLOCKED: %s", w->name);
	engine->message_timer = 2.0;
}

int	ft_weapon_switch(t_engine *engine, int weapon)
{
	if (weapon < 0 || weapon >= WEAPON_COUNT)
		return (0);
	if (!ft_weapon_unlocked(engine, weapon))
	{
		snprintf(engine->message, sizeof(engine->message),
			"%s LOCKED - FIND A CRATE", ft_weapon_name(weapon));
		engine->message_timer = 1.4;
		return (0);
	}
	if (weapon == engine->current_weapon)
		return (1);
	engine->prev_weapon = engine->current_weapon;
	engine->current_weapon = weapon;
	engine->switch_time = 0.30;
	engine->switch_timer = 0.30;
	engine->fire_cd = 0.30;
	snprintf(engine->message, sizeof(engine->message), "WEAPON %s",
		ft_weapon_name(weapon));
	engine->message_timer = 1.2;
	return (1);
}
