/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_items.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_gen_health(t_texture *tex)
{
	ft_tex_rect(tex, ft_rect(18, 20, 28, 24), ft_rgb(170, 32, 32));
	ft_tex_rect(tex, ft_rect(18, 20, 28, 3), ft_rgb(220, 70, 70));
	ft_tex_rect(tex, ft_rect(28, 23, 8, 18), ft_rgb(245, 245, 245));
	ft_tex_rect(tex, ft_rect(23, 28, 18, 8), ft_rgb(245, 245, 245));
}

void	ft_gen_ammo(t_texture *tex)
{
	int	i;

	ft_tex_rect(tex, ft_rect(18, 24, 28, 22), ft_rgb(62, 66, 52));
	ft_tex_rect(tex, ft_rect(18, 24, 28, 3), ft_rgb(110, 116, 92));
	i = 0;
	while (i < 4)
	{
		ft_tex_rect(tex, ft_rect(21 + i * 6, 30, 4, 12),
			ft_rgb(220, 190, 70));
		ft_tex_rect(tex, ft_rect(21 + i * 6, 30, 4, 3),
			ft_rgb(255, 240, 160));
		i++;
	}
}

void	ft_gen_shells(t_texture *tex)
{
	int	i;

	i = 0;
	while (i < 3)
	{
		ft_tex_rect(tex, ft_rect(20 + i * 8, 22, 6, 24),
			ft_rgb(168, 44, 38));
		ft_tex_rect(tex, ft_rect(20 + i * 8, 22, 6, 4),
			ft_rgb(220, 90, 70));
		ft_tex_rect(tex, ft_rect(20 + i * 8, 40, 6, 6),
			ft_rgb(196, 160, 70));
		i++;
	}
}

void	ft_gen_smg_ammo(t_texture *tex)
{
	int	i;

	ft_tex_rect(tex, ft_rect(20, 22, 24, 24), ft_rgb(56, 62, 48));
	ft_tex_rect(tex, ft_rect(20, 22, 24, 3), ft_rgb(98, 108, 84));
	i = 0;
	while (i < 5)
	{
		ft_tex_rect(tex, ft_rect(23 + i * 4, 27, 3, 14),
			ft_rgb(210, 180, 70));
		i++;
	}
}

void	ft_gen_armor(t_texture *tex)
{
	ft_tex_rect(tex, ft_rect(20, 18, 24, 22), ft_rgb(52, 96, 180));
	ft_tex_rect(tex, ft_rect(24, 22, 16, 14), ft_rgb(96, 160, 236));
	ft_tex_rect(tex, ft_rect(28, 16, 8, 4), ft_rgb(52, 96, 180));
	ft_tex_rect(tex, ft_rect(26, 40, 12, 4), ft_rgb(52, 96, 180));
	ft_tex_rect(tex, ft_rect(28, 44, 8, 4), ft_rgb(52, 96, 180));
	ft_tex_rect(tex, ft_rect(30, 48, 4, 3), ft_rgb(52, 96, 180));
	ft_tex_rect(tex, ft_rect(31, 24, 2, 12), ft_rgb(220, 235, 255));
}
