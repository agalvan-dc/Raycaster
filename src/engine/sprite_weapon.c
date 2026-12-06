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

static void	ft_gen_pistol(t_texture *tex, int firing)
{
	ft_tex_rect(tex, ft_rect(26, 18, 12, 40), ft_rgb(44, 48, 56));
	ft_tex_rect(tex, ft_rect(22, 26, 20, 12), ft_rgb(66, 72, 82));
	ft_tex_rect(tex, ft_rect(24, 38, 16, 20), ft_rgb(88, 60, 38));
	ft_tex_rect(tex, ft_rect(30, 10, 4, 12), ft_rgb(30, 34, 40));
	ft_tex_rect(tex, ft_rect(27, 24, 10, 3), ft_rgb(110, 118, 130));
	if (firing)
	{
		ft_tex_disc(tex, ft_rect(24, 0, 16, 16), ft_rgba(255, 240, 150, 255));
		ft_tex_disc(tex, ft_rect(27, 3, 10, 10), ft_rgba(255, 255, 230, 255));
	}
}

static void	ft_gen_shotgun(t_texture *tex, int firing)
{
	ft_tex_rect(tex, ft_rect(22, 14, 20, 34), ft_rgb(48, 50, 54));
	ft_tex_rect(tex, ft_rect(26, 10, 12, 30), ft_rgb(30, 32, 36));
	ft_tex_rect(tex, ft_rect(18, 30, 28, 16), ft_rgb(96, 64, 36));
	ft_tex_rect(tex, ft_rect(24, 44, 16, 18), ft_rgb(72, 48, 28));
	ft_tex_rect(tex, ft_rect(29, 14, 3, 26), ft_rgb(122, 128, 138));
	ft_tex_rect(tex, ft_rect(36, 14, 3, 26), ft_rgb(122, 128, 138));
	if (firing)
	{
		ft_tex_disc(tex, ft_rect(16, 0, 32, 16), ft_rgba(255, 220, 120, 255));
		ft_tex_disc(tex, ft_rect(22, 2, 20, 12), ft_rgba(255, 255, 220, 255));
	}
}

static void	ft_gen_smg(t_texture *tex, int firing)
{
	ft_tex_rect(tex, ft_rect(24, 22, 16, 30), ft_rgb(38, 42, 48));
	ft_tex_rect(tex, ft_rect(20, 28, 24, 12), ft_rgb(58, 64, 74));
	ft_tex_rect(tex, ft_rect(28, 8, 8, 18), ft_rgb(26, 28, 34));
	ft_tex_rect(tex, ft_rect(30, 46, 8, 16), ft_rgb(44, 46, 52));
	ft_tex_rect(tex, ft_rect(40, 32, 6, 14), ft_rgb(70, 76, 86));
	ft_tex_rect(tex, ft_rect(26, 34, 10, 3), ft_rgb(120, 130, 144));
	if (firing)
	{
		ft_tex_disc(tex, ft_rect(27, 0, 10, 12), ft_rgba(230, 240, 255, 255));
		ft_tex_disc(tex, ft_rect(29, 2, 6, 8), ft_rgba(255, 255, 255, 255));
	}
}

void	ft_gen_weapon(t_texture *tex, int weapon, int firing)
{
	if (weapon == WEAPON_SHOTGUN)
		ft_gen_shotgun(tex, firing);
	else if (weapon == WEAPON_SMG)
		ft_gen_smg(tex, firing);
	else
		ft_gen_pistol(tex, firing);
}
