/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_generate.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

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
	ft_gen_barrel(&engine->sprites[SPR_BARREL]);
	ft_gen_lamp(&engine->sprites[SPR_LAMP]);
	ft_gen_health(&engine->sprites[SPR_HEALTH]);
	ft_gen_ammo(&engine->sprites[SPR_AMMO]);
	ft_gen_armor(&engine->sprites[SPR_ARMOR]);
	ft_gen_lurker(&engine->sprites[SPR_LURKER]);
	ft_gen_smiler(&engine->sprites[SPR_SMILER]);
	ft_gen_brute(&engine->sprites[SPR_BRUTE]);
	ft_gen_exit(&engine->sprites[SPR_EXIT]);
	return (1);
}

int	ft_generate_weapon(t_engine *engine)
{
	int	i;

	i = 0;
	while (i < WEAPON_COUNT * 2)
	{
		if (!ft_texture_new(&engine->weapon[i], TEX_SIZE, TEX_SIZE))
			return (0);
		i++;
	}
	ft_gen_weapon(&engine->weapon[0], WEAPON_PISTOL, 0);
	ft_gen_weapon(&engine->weapon[1], WEAPON_PISTOL, 1);
	ft_gen_weapon(&engine->weapon[2], WEAPON_SHOTGUN, 0);
	ft_gen_weapon(&engine->weapon[3], WEAPON_SHOTGUN, 1);
	ft_gen_weapon(&engine->weapon[4], WEAPON_SMG, 0);
	ft_gen_weapon(&engine->weapon[5], WEAPON_SMG, 1);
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
