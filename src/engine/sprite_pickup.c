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

void	ft_apply_pickup(t_engine *engine, t_sprite *s)
{
	if (s->type == SPR_HEALTH)
	{
		engine->player.health += 25;
		if (engine->player.health > 100)
			engine->player.health = 100;
		snprintf(engine->message, sizeof(engine->message), "MEDKIT +25 HP");
	}
	else if (s->type == SPR_AMMO)
	{
		engine->player.ammo += 16;
		if (engine->player.ammo > 200)
			engine->player.ammo = 200;
		snprintf(engine->message, sizeof(engine->message), "AMMO +16");
	}
	else
	{
		engine->player.armor += 25;
		if (engine->player.armor > 100)
			engine->player.armor = 100;
		snprintf(engine->message, sizeof(engine->message), "ARMOR +25");
	}
	engine->player.score += 25;
	engine->message_timer = 1.6;
	s->active = 0;
}
