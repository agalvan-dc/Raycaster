/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_damage.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/08 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_damage_player(t_engine *engine, int damage)
{
	int	absorbed;

	absorbed = 0;
	if (engine->player.armor > 0)
	{
		absorbed = damage / 2;
		if (absorbed > engine->player.armor)
			absorbed = engine->player.armor;
		engine->player.armor -= absorbed;
	}
	engine->player.health -= ft_skill_reduce_damage(engine, damage - absorbed);
	engine->player.hurt_timer = 0.35;
	engine->shake_timer = 0.18;
	ft_fx_flash(engine, 0x00FF2020, 0.12);
	ft_audio_play(engine, SFX_HURT);
	if (engine->player.health <= 0)
	{
		engine->player.health = 0;
		engine->player.alive = 0;
		engine->dead = 1;
	}
}
