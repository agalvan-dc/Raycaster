/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_enemy.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_gen_lurker(t_texture *tex)
{
	uint32_t	skin;
	uint32_t	dark;

	skin = ft_rgb(116, 124, 110);
	dark = ft_rgb(26, 30, 28);
	ft_tex_rect(tex, ft_rect(27, 12, 10, 14), skin);
	ft_tex_rect(tex, ft_rect(28, 17, 3, 2), ft_rgb(235, 225, 90));
	ft_tex_rect(tex, ft_rect(34, 17, 3, 2), ft_rgb(235, 225, 90));
	ft_tex_rect(tex, ft_rect(25, 26, 14, 22), dark);
	ft_tex_rect(tex, ft_rect(22, 28, 3, 26), skin);
	ft_tex_rect(tex, ft_rect(39, 28, 3, 26), skin);
	ft_tex_rect(tex, ft_rect(27, 48, 4, 14), dark);
	ft_tex_rect(tex, ft_rect(34, 48, 4, 14), dark);
	ft_tex_rect(tex, ft_rect(25, 54, 2, 12), skin);
	ft_tex_rect(tex, ft_rect(38, 54, 2, 12), skin);
}

void	ft_gen_smiler(t_texture *tex)
{
	uint32_t	black;

	black = ft_rgb(8, 8, 10);
	ft_tex_disc(tex, ft_rect(22, 8, 20, 22), black);
	ft_tex_rect(tex, ft_rect(24, 28, 16, 26), black);
	ft_tex_rect(tex, ft_rect(20, 32, 4, 22), black);
	ft_tex_rect(tex, ft_rect(40, 32, 4, 22), black);
	ft_tex_rect(tex, ft_rect(26, 52, 4, 10), black);
	ft_tex_rect(tex, ft_rect(34, 52, 4, 10), black);
	ft_tex_disc(tex, ft_rect(27, 14, 4, 4), ft_rgb(245, 240, 150));
	ft_tex_disc(tex, ft_rect(35, 14, 4, 4), ft_rgb(245, 240, 150));
	ft_tex_rect(tex, ft_rect(27, 20, 12, 3), ft_rgb(238, 238, 220));
	ft_tex_rect(tex, ft_rect(27, 23, 2, 2), black);
	ft_tex_rect(tex, ft_rect(31, 23, 2, 2), black);
	ft_tex_rect(tex, ft_rect(35, 23, 2, 2), black);
}

void	ft_gen_brute(t_texture *tex)
{
	uint32_t	skin;
	uint32_t	armor;

	skin = ft_rgb(148, 84, 66);
	armor = ft_rgb(64, 66, 72);
	ft_tex_rect(tex, ft_rect(25, 14, 14, 12), skin);
	ft_tex_rect(tex, ft_rect(27, 19, 3, 2), ft_rgb(255, 140, 40));
	ft_tex_rect(tex, ft_rect(34, 19, 3, 2), ft_rgb(255, 140, 40));
	ft_tex_rect(tex, ft_rect(21, 26, 22, 20), armor);
	ft_tex_rect(tex, ft_rect(25, 28, 14, 12), ft_rgb(92, 96, 104));
	ft_tex_rect(tex, ft_rect(17, 28, 5, 22), skin);
	ft_tex_rect(tex, ft_rect(42, 28, 5, 22), skin);
	ft_tex_rect(tex, ft_rect(23, 44, 8, 12), armor);
	ft_tex_rect(tex, ft_rect(34, 44, 8, 12), armor);
	ft_tex_rect(tex, ft_rect(22, 54, 9, 5), ft_rgb(32, 30, 30));
	ft_tex_rect(tex, ft_rect(34, 54, 9, 5), ft_rgb(32, 30, 30));
}
