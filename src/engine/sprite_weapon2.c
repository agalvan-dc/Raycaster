/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_weapon2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_gen_rifle(t_texture *tex, int frame)
{
	int	kick;
	int	flash;

	kick = ft_weapon_kick(frame);
	flash = 0;
	if (frame == 1)
		flash = 14;
	else if (frame == 2)
		flash = 9;
	ft_tex_rect(tex, ft_rect(29, 6 + kick, 6, 28), ft_rgb(38, 42, 48));
	ft_tex_rect(tex, ft_rect(23, 24 + kick, 18, 22), ft_rgb(96, 62, 34));
	ft_tex_rect(tex, ft_rect(27, 30 + kick, 10, 12), ft_rgb(122, 80, 44));
	ft_tex_rect(tex, ft_rect(21, 44 + kick, 22, 16), ft_rgb(70, 46, 26));
	ft_tex_rect(tex, ft_rect(30, 12 + kick, 2, 14), ft_rgb(156, 162, 172));
	if (flash > 0)
		ft_tex_disc(tex, ft_rect(27, 0, flash, flash),
			ft_rgba(255, 236, 140, 255));
}

void	ft_gen_railgun(t_texture *tex, int frame)
{
	int	kick;
	int	flash;
	int	i;

	kick = ft_weapon_kick(frame);
	flash = 0;
	if (frame == 1)
		flash = 20;
	else if (frame == 2)
		flash = 13;
	ft_tex_rect(tex, ft_rect(28, 2 + kick, 8, 32), ft_rgb(30, 36, 46));
	ft_tex_rect(tex, ft_rect(24, 26 + kick, 16, 20), ft_rgb(46, 58, 72));
	ft_tex_rect(tex, ft_rect(22, 44 + kick, 20, 16), ft_rgb(32, 40, 52));
	i = 0;
	while (i < 4)
	{
		ft_tex_rect(tex, ft_rect(26, 6 + kick + i * 7, 12, 3),
			ft_rgb(70, 220, 230));
		i++;
	}
	ft_tex_rect(tex, ft_rect(31, 12 + kick, 2, 24), ft_rgb(140, 250, 255));
	if (flash > 0)
		ft_tex_disc(tex, ft_rect(24, 0, flash, flash),
			ft_rgba(120, 245, 255, 255));
}

void	ft_gen_plasma(t_texture *tex, int frame)
{
	int	kick;
	int	flash;

	kick = ft_weapon_kick(frame);
	flash = 0;
	if (frame == 1)
		flash = 17;
	else if (frame == 2)
		flash = 11;
	ft_tex_rect(tex, ft_rect(25, 24 + kick, 14, 26), ft_rgb(42, 52, 48));
	ft_tex_rect(tex, ft_rect(22, 30 + kick, 20, 12), ft_rgb(56, 70, 62));
	ft_tex_rect(tex, ft_rect(23, 46 + kick, 18, 14), ft_rgb(34, 42, 40));
	ft_tex_disc(tex, ft_rect(27, 10 + kick, 10, 10), ft_rgb(64, 220, 140));
	ft_tex_disc(tex, ft_rect(29, 12 + kick, 6, 6), ft_rgb(210, 255, 220));
	ft_tex_rect(tex, ft_rect(31, 18 + kick, 2, 8), ft_rgb(80, 200, 130));
	if (flash > 0)
		ft_tex_disc(tex, ft_rect(23, 0, flash, flash),
			ft_rgba(140, 255, 180, 255));
}

void	ft_gen_flamer(t_texture *tex, int frame)
{
	int	kick;
	int	flash;

	kick = ft_weapon_kick(frame);
	flash = 0;
	if (frame == 1)
		flash = 19;
	else if (frame == 2)
		flash = 12;
	ft_tex_rect(tex, ft_rect(23, 20 + kick, 18, 26), ft_rgb(92, 44, 30));
	ft_tex_rect(tex, ft_rect(25, 24 + kick, 14, 10), ft_rgb(150, 70, 40));
	ft_tex_rect(tex, ft_rect(27, 8 + kick, 4, 14), ft_rgb(50, 52, 56));
	ft_tex_rect(tex, ft_rect(35, 8 + kick, 4, 14), ft_rgb(50, 52, 56));
	ft_tex_rect(tex, ft_rect(21, 44 + kick, 22, 16), ft_rgb(64, 34, 24));
	ft_tex_rect(tex, ft_rect(30, 36 + kick, 4, 8), ft_rgb(190, 110, 50));
	if (flash > 0)
	{
		ft_tex_disc(tex, ft_rect(24, 0, flash, flash),
			ft_rgba(255, 150, 40, 255));
		ft_tex_disc(tex, ft_rect(27, 3, flash - 7, flash - 7),
			ft_rgba(255, 240, 120, 255));
	}
}

void	ft_gen_double(t_texture *tex, int frame)
{
	int	kick;
	int	flash;

	kick = ft_weapon_kick(frame);
	flash = 0;
	if (frame == 1)
		flash = 20;
	else if (frame == 2)
		flash = 14;
	ft_tex_rect(tex, ft_rect(21, 8 + kick, 7, 34), ft_rgb(34, 36, 40));
	ft_tex_rect(tex, ft_rect(36, 8 + kick, 7, 34), ft_rgb(34, 36, 40));
	ft_tex_rect(tex, ft_rect(23, 8 + kick, 3, 32), ft_rgb(110, 116, 126));
	ft_tex_rect(tex, ft_rect(38, 8 + kick, 3, 32), ft_rgb(110, 116, 126));
	ft_tex_rect(tex, ft_rect(20, 38 + kick, 24, 18), ft_rgb(88, 58, 32));
	ft_tex_rect(tex, ft_rect(24, 44 + kick, 16, 18), ft_rgb(64, 42, 24));
	if (flash > 0)
	{
		ft_tex_disc(tex, ft_rect(15, 0, flash, flash),
			ft_rgba(255, 220, 120, 255));
		ft_tex_disc(tex, ft_rect(32, 0, flash, flash),
			ft_rgba(255, 220, 120, 255));
	}
}
