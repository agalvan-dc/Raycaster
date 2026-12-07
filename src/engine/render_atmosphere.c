/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_atmosphere.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_vignette(t_engine *engine)
{
	int	y;
	int	alpha;

	y = 0;
	while (y < RENDER_HEIGHT)
	{
		alpha = 0;
		if (y < 48)
			alpha = (48 - y) * 3 / 2;
		else if (y > RENDER_HEIGHT - 48)
			alpha = (y - (RENDER_HEIGHT - 48)) * 3 / 2;
		if (alpha > 0)
			ft_fill_rect_alpha(engine, ft_rect(0, y, RENDER_WIDTH, 1),
				0x00000000, alpha);
		y++;
	}
}

void	ft_render_atmosphere(t_engine *engine)
{
	uint32_t	color;
	int			alpha;

	color = ft_theme_atmosphere(engine->theme);
	alpha = (int)((color >> 24) & 255);
	if (alpha > 0)
		ft_fill_rect_alpha(engine, ft_rect(0, 0, RENDER_WIDTH, RENDER_HEIGHT),
			color, alpha);
	ft_vignette(engine);
}
