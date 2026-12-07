/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_items2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_gen_rifle_ammo(t_texture *tex)
{
	int	i;

	ft_tex_rect(tex, ft_rect(19, 24, 26, 22), ft_rgb(58, 64, 44));
	ft_tex_rect(tex, ft_rect(19, 24, 26, 3), ft_rgb(104, 112, 78));
	i = 0;
	while (i < 4)
	{
		ft_tex_rect(tex, ft_rect(22 + i * 6, 28, 4, 15),
			ft_rgb(196, 166, 72));
		ft_tex_rect(tex, ft_rect(22 + i * 6, 28, 4, 4),
			ft_rgb(238, 214, 128));
		i++;
	}
}

void	ft_gen_rail_ammo(t_texture *tex)
{
	ft_tex_rect(tex, ft_rect(23, 20, 18, 28), ft_rgb(28, 36, 54));
	ft_tex_rect(tex, ft_rect(25, 24, 14, 20), ft_rgb(40, 60, 88));
	ft_tex_rect(tex, ft_rect(29, 26, 6, 16), ft_rgb(80, 240, 250));
	ft_tex_rect(tex, ft_rect(31, 28, 2, 12), ft_rgb(220, 255, 255));
	ft_tex_rect(tex, ft_rect(25, 44, 14, 3), ft_rgb(70, 90, 120));
}

void	ft_gen_plasma_ammo(t_texture *tex)
{
	ft_tex_rect(tex, ft_rect(22, 22, 20, 26), ft_rgb(38, 30, 54));
	ft_tex_rect(tex, ft_rect(24, 24, 16, 22), ft_rgb(58, 44, 82));
	ft_tex_disc(tex, ft_rect(27, 28, 10, 12), ft_rgb(90, 230, 150));
	ft_tex_disc(tex, ft_rect(29, 30, 6, 8), ft_rgb(220, 255, 230));
	ft_tex_rect(tex, ft_rect(23, 44, 18, 3), ft_rgb(84, 66, 110));
}

void	ft_gen_fuel(t_texture *tex)
{
	ft_tex_rect(tex, ft_rect(21, 20, 22, 28), ft_rgb(150, 44, 34));
	ft_tex_rect(tex, ft_rect(23, 22, 18, 24), ft_rgb(190, 64, 46));
	ft_tex_rect(tex, ft_rect(27, 16, 10, 5), ft_rgb(78, 78, 82));
	ft_tex_rect(tex, ft_rect(30, 14, 4, 3), ft_rgb(226, 196, 70));
	ft_tex_rect(tex, ft_rect(25, 30, 14, 10), ft_rgb(108, 32, 26));
	ft_tex_rect(tex, ft_rect(28, 32, 8, 3), ft_rgb(240, 220, 140));
}

void	ft_gen_double_ammo(t_texture *tex)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		ft_tex_rect(tex, ft_rect(20 + i * 7, 22, 5, 26),
			ft_rgb(166, 40, 34));
		ft_tex_rect(tex, ft_rect(20 + i * 7, 22, 5, 5),
			ft_rgb(224, 96, 72));
		ft_tex_rect(tex, ft_rect(20 + i * 7, 40, 5, 8),
			ft_rgb(204, 168, 74));
		i++;
	}
}
