/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_generate.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_gen_pickups(t_engine *engine)
{
	ft_gen_barrel(&engine->sprites[SPR_BARREL]);
	ft_gen_lamp(&engine->sprites[SPR_LAMP]);
	ft_gen_health(&engine->sprites[SPR_HEALTH]);
	ft_gen_ammo(&engine->sprites[SPR_AMMO]);
	ft_gen_shells(&engine->sprites[SPR_SHELLS]);
	ft_gen_smg_ammo(&engine->sprites[SPR_SMG_AMMO]);
	ft_gen_rifle_ammo(&engine->sprites[SPR_RIFLE_AMMO]);
	ft_gen_rail_ammo(&engine->sprites[SPR_RAIL_AMMO]);
	ft_gen_plasma_ammo(&engine->sprites[SPR_PLASMA_AMMO]);
	ft_gen_fuel(&engine->sprites[SPR_FUEL]);
	ft_gen_double_ammo(&engine->sprites[SPR_DOUBLE_AMMO]);
	ft_gen_armor(&engine->sprites[SPR_ARMOR]);
}

static void	ft_gen_actors(t_engine *engine)
{
	ft_gen_lurker(&engine->sprites[SPR_LURKER]);
	ft_gen_smiler(&engine->sprites[SPR_SMILER]);
	ft_gen_brute(&engine->sprites[SPR_BRUTE]);
	ft_gen_stalker(&engine->sprites[SPR_STALKER]);
	ft_gen_spitter(&engine->sprites[SPR_SPITTER]);
	ft_gen_sentinel(&engine->sprites[SPR_SENTINEL]);
	ft_gen_warden(&engine->sprites[SPR_WARDEN]);
	ft_gen_projectile(&engine->sprites[SPR_PROJECTILE]);
	ft_gen_lootbox(&engine->sprites[SPR_LOOTBOX]);
	ft_gen_exit(&engine->sprites[SPR_EXIT]);
}

int	ft_generate_sprites(t_engine *engine)
{
	int	i;

	i = 0;
	while (i < SPR_COUNT)
	{
		if (!ft_texture_new(&engine->sprites[i], TEX_SIZE, TEX_SIZE))
			return (0);
		i++;
	}
	ft_gen_pickups(engine);
	ft_gen_actors(engine);
	return (1);
}

int	ft_generate_weapon(t_engine *engine)
{
	int	i;
	int	frame;

	i = 0;
	while (i < WEAPON_COUNT * WEAPON_FRAMES)
	{
		if (!ft_texture_new(&engine->weapon[i], TEX_SIZE, TEX_SIZE))
			return (0);
		i++;
	}
	i = 0;
	while (i < WEAPON_COUNT)
	{
		frame = 0;
		while (frame < WEAPON_FRAMES)
		{
			ft_gen_weapon(&engine->weapon[i * WEAPON_FRAMES + frame],
				i, frame);
			frame++;
		}
		i++;
	}
	return (1);
}

int	ft_generate_textures(t_engine *engine)
{
	if (!ft_generate_walls(engine))
		return (0);
	if (!ft_generate_floors(engine))
		return (0);
	if (!ft_generate_sprites(engine))
		return (0);
	if (!ft_generate_weapon(engine))
		return (0);
	return (1);
}
