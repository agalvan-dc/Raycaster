/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_reset.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_player_stats(t_player *player)
{
	player->health = 100;
	player->armor = 0;
	player->ammo[WEAPON_PISTOL] = 60;
	player->ammo[WEAPON_SHOTGUN] = 12;
	player->ammo[WEAPON_SMG] = 90;
	player->ammo[WEAPON_RIFLE] = 40;
	player->ammo[WEAPON_RAILGUN] = 15;
	player->ammo[WEAPON_PLASMA] = 30;
	player->ammo[WEAPON_FLAMER] = 100;
	player->ammo[WEAPON_DOUBLE] = 8;
	player->score = 0;
	player->xp = 0;
	player->level = 1;
	player->points = 1;
	player->skills = 0;
	player->weapons = (1 << WEAPON_PISTOL);
	player->regen_timer = 0.0;
	player->pitch = 0.0;
	player->bob_phase = 0.0;
	player->bob_amount = 0.0;
	player->hurt_timer = 0.0;
}

void	ft_reset_game(t_engine *engine)
{
	int	i;

	engine->won = 0;
	engine->dead = 0;
	engine->muzzle_timer = 0.0;
	engine->shake_timer = 0.0;
	engine->message_timer = 0.0;
	engine->fire_cd = 0.0;
	i = 0;
	while (i < ABILITY_COUNT)
	{
		engine->ability_cd[i] = 0.0;
		i++;
	}
	ft_init_player(&engine->player, engine->map_data);
	ft_spawn_sprites(engine);
}
