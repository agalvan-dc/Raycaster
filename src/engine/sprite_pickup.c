/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_pickup.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_pickup_health(t_engine *engine)
{
	engine->player.health += 25;
	if (engine->player.health > ft_skill_max_health(engine))
		engine->player.health = ft_skill_max_health(engine);
	snprintf(engine->message, sizeof(engine->message), "MEDKIT +25 HP");
}

static void	ft_pickup_armor(t_engine *engine)
{
	engine->player.armor += 25;
	if (engine->player.armor > 100)
		engine->player.armor = 100;
	snprintf(engine->message, sizeof(engine->message), "ARMOR +25");
}

static void	ft_pickup_ammo(t_engine *engine, int weapon)
{
	const t_weapon_stat	*w;
	int					amount;

	w = ft_weapon_info(weapon);
	amount = ft_skill_pickup_ammo(engine, w->pickup_ammo);
	engine->player.ammo[weapon] += amount;
	if (engine->player.ammo[weapon] > w->max_ammo)
		engine->player.ammo[weapon] = w->max_ammo;
	snprintf(engine->message, sizeof(engine->message), "%s +%d",
		w->ammo_name, amount);
}

int	ft_is_pickup_type(int type)
{
	if (type == SPR_HEALTH || type == SPR_AMMO
		|| type == SPR_SHELLS || type == SPR_SMG_AMMO
		|| type == SPR_ARMOR)
		return (1);
	return (0);
}

void	ft_apply_pickup(t_engine *engine, t_sprite *s)
{
	int	weapon;

	weapon = -1;
	if (s->type == SPR_HEALTH)
		ft_pickup_health(engine);
	else if (s->type == SPR_ARMOR)
		ft_pickup_armor(engine);
	else
	{
		if (s->type == SPR_AMMO)
			weapon = WEAPON_PISTOL;
		else if (s->type == SPR_SHELLS)
			weapon = WEAPON_SHOTGUN;
		else if (s->type == SPR_SMG_AMMO)
			weapon = WEAPON_SMG;
		if (weapon >= 0)
			ft_pickup_ammo(engine, weapon);
	}
	engine->player.score += 25;
	engine->message_timer = 1.6;
	s->active = 0;
}
