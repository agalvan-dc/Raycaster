/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_loot.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static int	ft_loot_candidate(t_engine *e, int *cx, int *cy)
{
	int	tries;
	int	x;
	int	y;
	int	dx;
	int	dy;

	tries = 0;
	while (tries < 160)
	{
		x = rand() % (e->map->width - 2) + 1;
		y = rand() % (e->map->height - 2) + 1;
		dx = x - (int)e->player.pos_x;
		dy = y - (int)e->player.pos_y;
		if (dx * dx + dy * dy > 16 && !ft_is_wall_char(e->map->grid[y][x])
			&& e->map->grid[y][x] != 'E'
			&& ft_spot_free(e, x + 0.5, y + 0.5))
		{
			*cx = x;
			*cy = y;
			return (1);
		}
		tries++;
	}
	return (0);
}

static int	ft_loot_pick(t_engine *e, int *taken)
{
	int	list[WEAPON_COUNT];
	int	n;
	int	i;

	n = 0;
	i = 1;
	while (i < WEAPON_COUNT)
	{
		if (!ft_weapon_unlocked(e, i) && !((*taken >> i) & 1))
		{
			list[n] = i;
			n++;
		}
		i++;
	}
	if (n == 0)
		return (-1);
	i = rand() % n;
	*taken |= 1 << list[i];
	return (list[i]);
}

static void	ft_add_loot(t_engine *e, int x, int y, int weapon)
{
	t_sprite	*s;
	int			rarity;

	ft_add_sprite(e, SPR_LOOTBOX, x, y);
	s = &e->sprite_list[e->sprite_count - 1];
	rarity = ft_loot_rarity_roll(e);
	s->value = weapon;
	s->rarity = rarity;
	s->health = 1;
}

void	ft_spawn_lootboxes(t_engine *e)
{
	int	i;
	int	x;
	int	y;
	int	weapon;
	int	taken;

	i = 0;
	taken = 0;
	while (i < LOOT_BOXES)
	{
		if (!ft_loot_candidate(e, &x, &y))
			break ;
		weapon = ft_loot_pick(e, &taken);
		if (weapon < 0)
			weapon = rand() % WEAPON_COUNT;
		ft_add_loot(e, x, y, weapon);
		i++;
	}
}

/* loot open/reward moved to sprite_loot_reward.c */
