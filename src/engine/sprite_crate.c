/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_crate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_gen_lootbox(t_texture *tex)
{
	int	i;

	ft_tex_rect(tex, ft_rect(16, 22, 32, 28), ft_rgb(44, 48, 58));
	ft_tex_rect(tex, ft_rect(18, 24, 28, 24), ft_rgb(72, 80, 94));
	ft_tex_rect(tex, ft_rect(16, 22, 32, 3), ft_rgb(120, 132, 150));
	ft_tex_rect(tex, ft_rect(16, 47, 32, 3), ft_rgb(26, 30, 38));
	ft_tex_rect(tex, ft_rect(29, 22, 6, 28), ft_rgb(36, 40, 50));
	ft_tex_rect(tex, ft_rect(30, 30, 4, 10), ft_rgb(240, 200, 70));
	i = 0;
	while (i < 4)
	{
		ft_tex_rect(tex, ft_rect(20 + i * 7, 34, 4, 4),
			ft_rgb(90, 220, 240));
		i++;
	}
}
