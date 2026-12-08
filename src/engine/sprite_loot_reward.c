/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_loot_reward.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/08 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static int	ft_loot_bonus(int rarity)
{
	if (rarity == RARITY_RARE)
		return (50);
	if (rarity == RARITY_EPIC)
		return (100);
	return (0);
}

static void	ft_loot_ammo(t_engine *engine, t_sprite *s)
{
	const t_weapon_stat	*w;
	int					amt;

	w = ft_weapon_info(s->value);
	amt = ft_skill_pickup_ammo(engine, w->pickup_ammo);
	amt += ft_loot_bonus(s->rarity);
	engine->player.ammo[s->value] += amt;
	if (engine->player.ammo[s->value] > w->max_ammo)
		engine->player.ammo[s->value] = w->max_ammo;
	snprintf(engine->message, sizeof(engine->message), "%s CACHE +%d %s",
		ft_loot_rarity_name(s->rarity), amt, w->ammo_name);
}

void	ft_loot_begin(t_engine *engine, t_sprite *s)
{
	if (s->open_timer > 0.0)
		return ;
	s->open_timer = 0.35;
	ft_fx_flash(engine, 0x0040FFD0, 0.08);
	ft_audio_play(engine, SFX_LOOT);
	snprintf(engine->message, sizeof(engine->message), "OPENING %s CRATE",
		ft_loot_rarity_name(s->rarity));
	engine->message_timer = 0.8;
}

void	ft_update_lootbox(t_engine *engine, t_sprite *s, double dt)
{
	s->open_timer -= dt;
	if (s->open_timer <= 0.0)
		ft_loot_open(engine, s);
}

void	ft_loot_open(t_engine *engine, t_sprite *s)
{
	if (s->value < 0 || s->value >= WEAPON_COUNT)
		s->value = ft_first_unlocked(engine);
	if (!ft_weapon_unlocked(engine, s->value))
	{
		ft_unlock_weapon(engine, s->value);
		snprintf(engine->message, sizeof(engine->message), "%s CACHE %s",
			ft_loot_rarity_name(s->rarity), ft_weapon_name(s->value));
	}
	else
		ft_loot_ammo(engine, s);
	engine->player.score += 50 + ft_loot_bonus(s->rarity);
	engine->message_timer = 1.8;
	ft_objective_add(engine, 2);
	s->active = 0;
}
