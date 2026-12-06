/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static double	ft_dist2(t_engine *engine, int i)
{
	double	dx;
	double	dy;

	dx = engine->sprite_list[i].x - engine->player.pos_x;
	dy = engine->sprite_list[i].y - engine->player.pos_y;
	return (dx * dx + dy * dy);
}

static void	ft_insert_sort(t_engine *engine)
{
	int	i;
	int	j;
	int	tmp;

	i = 1;
	while (i < engine->sprite_order_count)
	{
		j = i;
		while (j > 0
			&& engine->sprite_list[engine->sprite_order[j - 1]].dist
			< engine->sprite_list[engine->sprite_order[j]].dist)
		{
			tmp = engine->sprite_order[j - 1];
			engine->sprite_order[j - 1] = engine->sprite_order[j];
			engine->sprite_order[j] = tmp;
			j--;
		}
		i++;
	}
}

void	ft_sort_sprites(t_engine *engine)
{
	int	i;

	engine->sprite_order_count = 0;
	i = 0;
	while (i < engine->sprite_count)
	{
		if (engine->sprite_list[i].active)
		{
			engine->sprite_list[i].dist = ft_dist2(engine, i);
			engine->sprite_order[engine->sprite_order_count] = i;
			engine->sprite_order_count++;
		}
		i++;
	}
	ft_insert_sort(engine);
}
