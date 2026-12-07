/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_weapon.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

int	ft_weapon_kick(int frame)
{
	if (frame == 1)
		return (8);
	if (frame == 2)
		return (5);
	if (frame == 3)
		return (3);
	if (frame == 4)
		return (2);
	if (frame == 5)
		return (1);
	return (0);
}

static void	ft_gen_pistol(t_texture *tex, int frame)
{
	int	kick;
	int	flash;

	kick = ft_weapon_kick(frame);
	flash = 0;
	if (frame == 1)
		flash = 16;
	else if (frame == 2)
		flash = 10;
	ft_tex_rect(tex, ft_rect(26, 18 + kick, 12, 40), ft_rgb(44, 48, 56));
	ft_tex_rect(tex, ft_rect(22, 26 + kick, 20, 12), ft_rgb(66, 72, 82));
	ft_tex_rect(tex, ft_rect(24, 38 + kick, 16, 20), ft_rgb(88, 60, 38));
	ft_tex_rect(tex, ft_rect(30, 10 + kick, 4, 12), ft_rgb(30, 34, 40));
	ft_tex_rect(tex, ft_rect(27, 24 + kick, 10, 3), ft_rgb(110, 118, 130));
	if (flash > 0)
	{
		ft_tex_disc(tex, ft_rect(24, 0, flash, flash),
			ft_rgba(255, 240, 150, 255));
		ft_tex_disc(tex, ft_rect(26, 2, flash - 6, flash - 6),
			ft_rgba(255, 255, 230, 255));
	}
}

static void	ft_gen_shotgun(t_texture *tex, int frame)
{
	int	kick;
	int	flash;

	kick = ft_weapon_kick(frame);
	flash = 0;
	if (frame == 1)
		flash = 18;
	else if (frame == 2)
		flash = 12;
	ft_tex_rect(tex, ft_rect(22, 14 + kick, 20, 34), ft_rgb(48, 50, 54));
	ft_tex_rect(tex, ft_rect(26, 10 + kick, 12, 30), ft_rgb(30, 32, 36));
	ft_tex_rect(tex, ft_rect(18, 30 + kick, 28, 16), ft_rgb(96, 64, 36));
	ft_tex_rect(tex, ft_rect(24, 44 + kick, 16, 18), ft_rgb(72, 48, 28));
	ft_tex_rect(tex, ft_rect(29, 14 + kick, 3, 26), ft_rgb(122, 128, 138));
	ft_tex_rect(tex, ft_rect(36, 14 + kick, 3, 26), ft_rgb(122, 128, 138));
	if (flash > 0)
	{
		ft_tex_disc(tex, ft_rect(16, 0, flash, flash),
			ft_rgba(255, 220, 120, 255));
		ft_tex_disc(tex, ft_rect(20, 2, flash - 6, flash - 6),
			ft_rgba(255, 255, 220, 255));
	}
}

static void	ft_gen_smg(t_texture *tex, int frame)
{
	int	kick;
	int	flash;

	kick = ft_weapon_kick(frame);
	flash = 0;
	if (frame == 1)
		flash = 12;
	else if (frame == 2)
		flash = 8;
	ft_tex_rect(tex, ft_rect(24, 22 + kick, 16, 30), ft_rgb(38, 42, 48));
	ft_tex_rect(tex, ft_rect(20, 28 + kick, 24, 12), ft_rgb(58, 64, 74));
	ft_tex_rect(tex, ft_rect(28, 8 + kick, 8, 18), ft_rgb(26, 28, 34));
	ft_tex_rect(tex, ft_rect(30, 46 + kick, 8, 16), ft_rgb(44, 46, 52));
	ft_tex_rect(tex, ft_rect(40, 32 + kick, 6, 14), ft_rgb(70, 76, 86));
	ft_tex_rect(tex, ft_rect(26, 34 + kick, 10, 3), ft_rgb(120, 130, 144));
	if (flash > 0)
	{
		ft_tex_disc(tex, ft_rect(27, 0, flash, flash),
			ft_rgba(230, 240, 255, 255));
		ft_tex_disc(tex, ft_rect(29, 2, flash - 4, flash - 4),
			ft_rgba(255, 255, 255, 255));
	}
}

void	ft_gen_weapon(t_texture *tex, int weapon, int frame)
{
	if (weapon == WEAPON_SHOTGUN)
		ft_gen_shotgun(tex, frame);
	else if (weapon == WEAPON_SMG)
		ft_gen_smg(tex, frame);
	else if (weapon == WEAPON_RIFLE)
		ft_gen_rifle(tex, frame);
	else if (weapon == WEAPON_RAILGUN)
		ft_gen_railgun(tex, frame);
	else if (weapon == WEAPON_PLASMA)
		ft_gen_plasma(tex, frame);
	else if (weapon == WEAPON_FLAMER)
		ft_gen_flamer(tex, frame);
	else if (weapon == WEAPON_DOUBLE)
		ft_gen_double(tex, frame);
	else
		ft_gen_pistol(tex, frame);
}
