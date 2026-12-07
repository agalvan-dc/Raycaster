/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_walls.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static int	ft_wall_tex(t_engine *engine, t_ray *ray)
{
	char	cell;
	int		variant;
	int		theme;

	theme = engine->theme;
	cell = WALL;
	variant = 0;
	if (ray->map_x >= 0 && ray->map_x < engine->map->width
		&& ray->map_y >= 0 && ray->map_y < engine->map->height)
	{
		cell = engine->map->grid[ray->map_y][ray->map_x];
		if (!engine->force_theme && engine->map->room_textures
			&& engine->map->texmap)
			theme = engine->map->texmap[ray->map_y][ray->map_x]
				% THEME_COUNT;
	}
	if (cell == F_TWO)
		variant = 2;
	else
		variant = abs((ray->map_x * 7 + ray->map_y * 13) % WALL_VARIANTS);
	return (theme * WALL_VARIANTS + variant);
}

static double	ft_wall_x(t_engine *engine, t_ray *ray)
{
	double	wall_x;

	if (ray->side == 0)
		wall_x = engine->player.pos_y + ray->perp_wall_dist * ray->ray_dir_y;
	else
		wall_x = engine->player.pos_x + ray->perp_wall_dist * ray->ray_dir_x;
	return (wall_x - floor(wall_x));
}

void	ft_wallcol_init(t_engine *engine, t_ray *ray, t_wallcol *col)
{
	int	tex_id;
	int	line_h;

	tex_id = ft_wall_tex(engine, ray);
	col->tex = &engine->walls[tex_id];
	col->wall_x = ft_wall_x(engine, ray);
	col->tex_x = (int)(col->wall_x * col->tex->width);
	if ((ray->side == 0 && ray->ray_dir_x > 0)
		|| (ray->side == 1 && ray->ray_dir_y < 0))
		col->tex_x = col->tex->width - col->tex_x - 1;
	if (col->tex_x < 0)
		col->tex_x = 0;
	if (col->tex_x >= col->tex->width)
		col->tex_x = col->tex->width - 1;
	line_h = ray->line_height;
	if (line_h < 1)
		line_h = 1;
	col->start = engine->horizon - line_h / 2;
	col->step = (double)col->tex->height / (double)line_h;
	col->tex_pos = (double)(ray->draw_start - col->start) * col->step;
	col->shade = 256 - (int)(ray->perp_wall_dist * 11.0);
	if (ray->side == 1)
		col->shade = col->shade * 3 / 4;
	if (col->shade < 38)
		col->shade = 38;
}

void	ft_draw_wall(t_engine *engine, t_ray *ray, int x)
{
	t_wallcol	col;
	uint32_t	*row;
	int			grad;
	int			shade;
	int			y;

	ft_wallcol_init(engine, ray, &col);
	y = ray->draw_start;
	row = engine->pixels + y * engine->pitch;
	while (y <= ray->draw_end)
	{
		grad = ((int)col.tex_pos & (TEX_SIZE - 1)) - TEX_SIZE / 2;
		if (grad < 0)
			grad = -grad;
		shade = col.shade - grad * col.shade / 512;
		row[x] = ft_shade(col.tex->pixels[(((int)col.tex_pos)
					& (TEX_SIZE - 1)) * col.tex->width + col.tex_x], shade);
		col.tex_pos += col.step;
		row += engine->pitch;
		y++;
	}
}

void	ft_render_walls(t_engine *engine)
{
	t_ray	ray;
	int		x;

	x = 0;
	while (x < RENDER_WIDTH)
	{
		ft_init_ray(&ray, &engine->player, x);
		ft_perform_dda(&ray, engine->map);
		ft_calculate_line(&ray, engine->horizon);
		engine->z_buffer[x] = (float)ray.perp_wall_dist;
		ft_draw_wall(engine, &ray, x);
		x++;
	}
}
