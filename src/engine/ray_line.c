/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_line.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_calculate_line(t_ray *ray, int horizon)
{
	int	center;

	if (ray->side == 0)
		ray->perp_wall_dist = ray->side_dist_x - ray->delta_dist_x;
	else
		ray->perp_wall_dist = ray->side_dist_y - ray->delta_dist_y;
	if (ray->perp_wall_dist < 0.0001)
		ray->perp_wall_dist = 0.0001;
	ray->line_height = (int)(RENDER_HEIGHT / ray->perp_wall_dist);
	if (ray->line_height > 100000)
		ray->line_height = 100000;
	center = ray->line_height / 2;
	ray->draw_start = horizon - center;
	ray->draw_end = horizon + center;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	if (ray->draw_end >= RENDER_HEIGHT)
		ray->draw_end = RENDER_HEIGHT - 1;
}

int	ft_line_of_sight(t_maze *map, t_seg seg)
{
	t_chase	c;
	int		i;
	int		px;
	int		py;

	if (!map || !map->grid)
		return (0);
	c.dx = seg.x1 - seg.x0;
	c.dy = seg.y1 - seg.y0;
	c.dist = fmax(fabs(c.dx), fabs(c.dy)) * 6.0;
	if (c.dist < 2.0)
		return (1);
	c.nx = c.dx / c.dist;
	c.ny = c.dy / c.dist;
	i = 1;
	while (i < (int)c.dist)
	{
		px = (int)(seg.x0 + c.nx * i);
		py = (int)(seg.y0 + c.ny * i);
		if (ft_cell_is_wall(map, px, py))
			return (0);
		i++;
	}
	return (1);
}
