/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_render.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static t_texture	*ft_sprite_texture(t_engine *engine, t_sprite *s)
{
	return (&engine->sprites[s->texture]);
}

static int	ft_sprite_pixel(t_spriteview *v, int x, int y)
{
	int	sx;
	int	sy;

	sx = (x - v->left) * v->tex->width / v->w;
	if (sx >= v->tex->width)
		sx = v->tex->width - 1;
	sy = (y - v->top) * v->tex->height / v->h;
	return (v->tex->pixels[sy * v->tex->width + sx]);
}

static void	ft_sprite_column(t_engine *engine, t_spriteview *v, int x)
{
	int			y;
	uint32_t	color;

	y = v->top;
	while (y < v->bottom)
	{
		if (y >= 0 && y < RENDER_HEIGHT)
		{
			color = ft_sprite_pixel(v, x, y);
			if ((color >> 24) > 30)
			{
				if (v->s->hurt_timer > 0.0)
					color = (color & 0xff000000) | 0x00ffffff;
				else
					color = ft_shade(color, v->shade);
				ft_blend_pixel(engine, x, y, color);
			}
		}
		y++;
	}
}

static void	ft_draw_sprite(t_engine *engine, t_spriteview *v)
{
	int	x;

	x = v->left;
	while (x < v->left + v->w)
	{
		if (x >= 0 && x < RENDER_WIDTH && v->ty < engine->z_buffer[x])
			ft_sprite_column(engine, v, x);
		x++;
	}
}

void	ft_render_sprites(t_engine *engine)
{
	t_spriteview	v;
	int				k;

	ft_sort_sprites(engine);
	k = 0;
	while (k < engine->sprite_order_count)
	{
		v.s = &engine->sprite_list[engine->sprite_order[k]];
		v.tex = ft_sprite_texture(engine, v.s);
		ft_sprite_project(engine, &v);
		if (v.h > 0 && v.ty > 0.15)
			ft_draw_sprite(engine, &v);
		k++;
	}
}
