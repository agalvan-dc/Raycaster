/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_floor.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_row_draw(t_engine *engine, t_floorrow *r, int y)
{
	uint32_t	*row;
	t_texture	*tex;
	int			x;

	tex = r->tex;
	row = engine->pixels + y * engine->pitch;
	x = 0;
	while (x < RENDER_WIDTH)
	{
		row[x] = ft_shade(tex->pixels[(((int)(r->fy * TEX_SIZE))
					& (TEX_SIZE - 1)) * TEX_SIZE
				+ (((int)(r->fx * TEX_SIZE)) & (TEX_SIZE - 1))], r->shade);
		r->fx += r->step_x;
		r->fy += r->step_y;
		x++;
	}
}

static void	ft_row_init(t_floorctx *c, t_floorrow *r, int p)
{
	r->row_dist = c->pos_z / (double)p;
	r->step_x = r->row_dist * (c->ray_x1 - c->ray_x0) / RENDER_WIDTH;
	r->step_y = r->row_dist * (c->ray_y1 - c->ray_y0) / RENDER_WIDTH;
	r->fx = 0.0;
	r->fy = 0.0;
	r->row = NULL;
	r->tex = c->tex;
	r->shade = c->base_shade - (int)(r->row_dist * 8.0);
	if (r->shade < 24)
		r->shade = 24;
}

static void	ft_paint_half(t_engine *engine, t_floorctx *c, t_floorrow *r)
{
	int	y;
	int	p;

	y = c->start;
	while (y != c->end)
	{
		if (c->step > 0)
			p = y - c->horizon;
		else
			p = c->horizon - y;
		ft_row_init(c, r, p);
		r->tex = c->tex;
		r->fx = engine->player.pos_x + r->row_dist * c->ray_x0;
		r->fy = engine->player.pos_y + r->row_dist * c->ray_y0;
		ft_row_draw(engine, r, y);
		y += c->step;
	}
}

void	ft_render_floor_ceiling(t_engine *engine)
{
	t_floorctx	c;
	t_floorrow	r;

	c.ray_x0 = engine->player.dir_x - engine->player.x_plane;
	c.ray_y0 = engine->player.dir_y - engine->player.y_plane;
	c.ray_x1 = engine->player.dir_x + engine->player.x_plane;
	c.ray_y1 = engine->player.dir_y + engine->player.y_plane;
	c.pos_z = 0.5 * RENDER_HEIGHT;
	c.horizon = engine->horizon;
	c.base_shade = 256;
	c.start = engine->horizon + 1;
	c.end = RENDER_HEIGHT;
	c.step = 1;
	c.tex = &engine->floors[engine->theme];
	ft_paint_half(engine, &c, &r);
	c.base_shade = 224;
	c.start = engine->horizon - 1;
	c.end = -1;
	c.step = -1;
	c.tex = &engine->ceilings[engine->theme];
	ft_paint_half(engine, &c, &r);
}
