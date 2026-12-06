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

void	ft_render_atmosphere(t_engine *engine)
{
	uint32_t	color;
	int			alpha;

	color = ft_theme_atmosphere(engine->theme);
	alpha = (int)((color >> 24) & 255);
	if (alpha <= 0)
		return ;
	ft_fill_rect_alpha(engine, ft_rect(0, 0, RENDER_WIDTH, RENDER_HEIGHT),
		color, alpha);
}
