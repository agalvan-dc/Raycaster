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
