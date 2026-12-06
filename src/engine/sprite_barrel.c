/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_barrel.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_gen_barrel(t_texture *tex)
{
	ft_tex_rect(tex, ft_rect(20, 14, 24, 46), ft_rgb(92, 54, 24));
	ft_tex_rect(tex, ft_rect(23, 16, 18, 42), ft_rgb(142, 86, 40));
	ft_tex_rect(tex, ft_rect(20, 20, 24, 4), ft_rgb(58, 32, 14));
	ft_tex_rect(tex, ft_rect(20, 34, 24, 4), ft_rgb(58, 32, 14));
	ft_tex_rect(tex, ft_rect(20, 48, 24, 4), ft_rgb(58, 32, 14));
	ft_tex_rect(tex, ft_rect(27, 17, 3, 40), ft_rgb(178, 118, 60));
	ft_tex_rect(tex, ft_rect(22, 12, 20, 3), ft_rgb(70, 40, 18));
}

void	ft_gen_lamp(t_texture *tex)
{
	ft_tex_rect(tex, ft_rect(30, 22, 4, 40), ft_rgb(74, 78, 84));
	ft_tex_rect(tex, ft_rect(26, 58, 12, 4), ft_rgb(52, 56, 62));
	ft_tex_disc(tex, ft_rect(18, 4, 28, 28), ft_rgba(255, 236, 150, 255));
	ft_tex_disc(tex, ft_rect(22, 8, 20, 20), ft_rgba(255, 255, 214, 255));
	ft_tex_rect(tex, ft_rect(24, 18, 16, 10), ft_rgb(120, 100, 60));
	ft_tex_disc(tex, ft_rect(26, 30, 12, 12), ft_rgba(255, 210, 120, 180));
}
