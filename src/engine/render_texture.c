/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_texture.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_blit_texture(t_engine *engine, t_texture *tex, t_rect dst, int shade)
{
	int			x;
	int			y;
	int			sx;
	int			sy;
	uint32_t	color;

	y = 0;
	while (y < dst.h)
	{
		sy = y * tex->height / dst.h;
		x = 0;
		while (x < dst.w)
		{
			sx = x * tex->width / dst.w;
			color = tex->pixels[sy * tex->width + sx];
			if ((color >> 24) > 0)
				ft_blend_pixel(engine, dst.x + x, dst.y + y,
					ft_shade(color, shade));
			x++;
		}
		y++;
	}
}
