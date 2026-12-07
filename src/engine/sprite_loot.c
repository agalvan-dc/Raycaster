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

	ft_add_sprite(e, SPR_LOOTBOX, x, y);
	s = &e->sprite_list[e->sprite_count - 1];
	s->value = weapon;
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

void	ft_loot_open(t_engine *e, t_sprite *s)
{
	const t_weapon_stat	*w;
	int					amt;

	if (s->value < 0 || s->value >= WEAPON_COUNT)
		s->value = ft_first_unlocked(e);
	if (!ft_weapon_unlocked(e, s->value))
		ft_unlock_weapon(e, s->value);
	else
	{
		w = ft_weapon_info(s->value);
		amt = ft_skill_pickup_ammo(e, w->pickup_ammo);
		e->player.ammo[s->value] += amt;
		if (e->player.ammo[s->value] > w->max_ammo)
			e->player.ammo[s->value] = w->max_ammo;
		snprintf(e->message, sizeof(e->message), "CACHE +%d %s",
			amt, w->ammo_name);
	}
	e->player.score += 50;
	e->message_timer = 1.8;
	s->active = 0;
}
