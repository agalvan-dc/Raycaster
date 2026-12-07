/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_enemy2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_gen_stalker(t_texture *tex)
{
	uint32_t	body;

	body = ft_rgb(38, 52, 42);
	ft_tex_rect(tex, ft_rect(29, 14, 7, 8), body);
	ft_tex_rect(tex, ft_rect(30, 16, 2, 2), ft_rgb(255, 60, 60));
	ft_tex_rect(tex, ft_rect(34, 16, 2, 2), ft_rgb(255, 60, 60));
	ft_tex_rect(tex, ft_rect(27, 22, 11, 20), body);
	ft_tex_rect(tex, ft_rect(23, 24, 4, 18), body);
	ft_tex_rect(tex, ft_rect(38, 24, 4, 18), body);
	ft_tex_rect(tex, ft_rect(21, 38, 3, 16), body);
	ft_tex_rect(tex, ft_rect(41, 38, 3, 16), body);
	ft_tex_rect(tex, ft_rect(28, 42, 3, 14), body);
	ft_tex_rect(tex, ft_rect(34, 42, 3, 14), body);
	ft_tex_rect(tex, ft_rect(27, 56, 5, 4), ft_rgb(90, 120, 70));
	ft_tex_rect(tex, ft_rect(34, 56, 5, 4), ft_rgb(90, 120, 70));
}

void	ft_gen_spitter(t_texture *tex)
{
	uint32_t	skin;
	uint32_t	wet;

	skin = ft_rgb(92, 54, 108);
	wet = ft_rgb(150, 220, 120);
	ft_tex_disc(tex, ft_rect(22, 10, 20, 22), skin);
	ft_tex_disc(tex, ft_rect(18, 26, 28, 30), ft_rgb(74, 42, 86));
	ft_tex_rect(tex, ft_rect(27, 17, 4, 4), ft_rgb(255, 230, 100));
	ft_tex_rect(tex, ft_rect(35, 17, 4, 4), ft_rgb(255, 230, 100));
	ft_tex_disc(tex, ft_rect(26, 27, 13, 12), ft_rgb(30, 16, 26));
	ft_tex_disc(tex, ft_rect(29, 30, 7, 6), wet);
	ft_tex_rect(tex, ft_rect(21, 42, 5, 10), skin);
	ft_tex_rect(tex, ft_rect(38, 42, 5, 10), skin);
	ft_tex_rect(tex, ft_rect(26, 50, 5, 8), skin);
	ft_tex_rect(tex, ft_rect(34, 50, 5, 8), skin);
	ft_tex_rect(tex, ft_rect(24, 34, 16, 2), ft_rgb(190, 120, 200));
}

void	ft_gen_sentinel(t_texture *tex)
{
	uint32_t	armor;
	uint32_t	glow;

	armor = ft_rgb(58, 72, 96);
	glow = ft_rgb(90, 220, 255);
	ft_tex_rect(tex, ft_rect(26, 8, 12, 12), armor);
	ft_tex_rect(tex, ft_rect(28, 12, 8, 3), glow);
	ft_tex_rect(tex, ft_rect(21, 20, 22, 26), armor);
	ft_tex_rect(tex, ft_rect(27, 24, 10, 12), ft_rgb(30, 40, 56));
	ft_tex_disc(tex, ft_rect(29, 27, 6, 6), glow);
	ft_tex_rect(tex, ft_rect(16, 22, 5, 24), armor);
	ft_tex_rect(tex, ft_rect(43, 22, 5, 24), armor);
	ft_tex_rect(tex, ft_rect(23, 46, 8, 14), armor);
	ft_tex_rect(tex, ft_rect(33, 46, 8, 14), armor);
	ft_tex_rect(tex, ft_rect(22, 58, 10, 4), ft_rgb(26, 30, 40));
	ft_tex_rect(tex, ft_rect(32, 58, 10, 4), ft_rgb(26, 30, 40));
}
