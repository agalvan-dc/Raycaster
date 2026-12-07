/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_dots.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static uint32_t	ft_mini_color(t_sprite *s)
{
	if (!s->active)
		return (0);
	if (ft_is_enemy_type(s->type))
		return (0xFFFF4030);
	if (s->type == SPR_LOOTBOX)
		return (0xFFF0C030);
	if (s->type == SPR_EXIT)
		return (0xFF40FF80);
	return (0);
}

void	ft_mini_entities(t_engine *e, t_rect box)
{
	t_sprite	*s;
	uint32_t	c;
	int			i;
	int			x;
	int			y;

	i = 0;
	while (i < e->sprite_count)
	{
		s = &e->sprite_list[i];
		x = box.x + (int)((s->x - e->player.pos_x + MINI_VIEW / 2)
				* MINIMAP_SCALE);
		y = box.y + (int)((s->y - e->player.pos_y + MINI_VIEW / 2)
				* MINIMAP_SCALE);
		c = ft_mini_color(s);
		if (c != 0 && x >= box.x && x < box.x + MINI_SIZE
			&& y >= box.y && y < box.y + MINI_SIZE)
			ft_fill_rect(e, ft_rect(x, y, 2, 2), c);
		i++;
	}
}
