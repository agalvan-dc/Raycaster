/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_boss_tex.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/08 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_gen_warden(t_texture *tex)
{
	uint32_t	armor;
	uint32_t	glow;

	armor = ft_rgb(74, 54, 58);
	glow = ft_rgb(255, 90, 70);
	ft_tex_rect(tex, ft_rect(24, 6, 16, 14), armor);
	ft_tex_rect(tex, ft_rect(27, 10, 10, 4), glow);
	ft_tex_rect(tex, ft_rect(18, 20, 28, 28), ft_rgb(48, 36, 42));
	ft_tex_rect(tex, ft_rect(24, 24, 16, 16), armor);
	ft_tex_disc(tex, ft_rect(28, 27, 8, 8), glow);
	ft_tex_rect(tex, ft_rect(12, 24, 6, 26), armor);
	ft_tex_rect(tex, ft_rect(46, 24, 6, 26), armor);
	ft_tex_rect(tex, ft_rect(22, 48, 8, 14), armor);
	ft_tex_rect(tex, ft_rect(34, 48, 8, 14), armor);
	ft_tex_rect(tex, ft_rect(20, 60, 10, 4), ft_rgb(24, 20, 24));
	ft_tex_rect(tex, ft_rect(34, 60, 10, 4), ft_rgb(24, 20, 24));
}

void	ft_gen_projectile(t_texture *tex)
{
	ft_tex_disc(tex, ft_rect(26, 26, 12, 12), ft_rgba(140, 255, 120, 220));
	ft_tex_disc(tex, ft_rect(28, 28, 8, 8), ft_rgba(220, 255, 180, 255));
	ft_tex_disc(tex, ft_rect(30, 30, 4, 4), ft_rgba(255, 255, 255, 255));
}
