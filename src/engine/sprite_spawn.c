/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_spawn.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static int	ft_spot_free(t_engine *engine, double x, double y)
{
	int			i;
	t_sprite	*s;

	i = 0;
	while (i < engine->sprite_count)
	{
		s = &engine->sprite_list[i];
		if (s->active && (s->x - x) * (s->x - x)
			+ (s->y - y) * (s->y - y) < 0.36)
			return (0);
		i++;
	}
	return (1);
}

void	ft_add_sprite(t_engine *engine, int type, int cx, int cy)
{
	t_sprite	*s;

	if (engine->sprite_count >= MAX_SPRITES)
		return ;
	s = &engine->sprite_list[engine->sprite_count];
	s->x = cx + 0.5;
	s->y = cy + 0.5;
	s->type = type;
	s->texture = type;
	s->health = 100;
	s->value = 0;
	if (ft_is_enemy_type(type))
		s->health = ft_enemy_info(type)->health;
	s->active = 1;
	s->phase = (rand() % 628) / 100.0;
	s->attack_cd = 0.0;
	s->hurt_timer = 0.0;
	if (ft_is_pickup_type(type))
		s->value = 25;
	engine->sprite_count++;
}

static void	ft_spawn_pick(t_engine *e, int x, int y, int *enemies)
{
	int	roll;

	roll = rand() % 100;
	if (roll < 5 && *enemies < 20)
	{
		ft_add_sprite(e, ft_pick_enemy(), x, y);
		(*enemies)++;
	}
	else if (roll < 9)
		ft_add_sprite(e, SPR_BARREL, x, y);
	else if (roll < 12)
		ft_add_sprite(e, SPR_LAMP, x, y);
	else if (roll < 14)
		ft_add_sprite(e, SPR_HEALTH, x, y);
	else if (roll < 16)
		ft_add_sprite(e, SPR_AMMO, x, y);
	else if (roll < 18)
		ft_add_sprite(e, SPR_SHELLS, x, y);
	else if (roll < 20)
		ft_add_sprite(e, SPR_SMG_AMMO, x, y);
	else if (roll < 22)
		ft_add_sprite(e, SPR_ARMOR, x, y);
}

static void	ft_try_spawn(t_engine *e, int x, int y, int *enemies)
{
	double	dx;
	double	dy;

	dx = x + 0.5 - e->player.pos_x;
	dy = y + 0.5 - e->player.pos_y;
	if (dx * dx + dy * dy <= 6.25)
		return ;
	if (!ft_spot_free(e, x + 0.5, y + 0.5))
		return ;
	ft_spawn_pick(e, x, y, enemies);
}

void	ft_spawn_sprites(t_engine *engine)
{
	int	x;
	int	y;
	int	enemies;

	engine->sprite_count = 0;
	enemies = 0;
	y = 1;
	while (y < engine->map->height - 1)
	{
		x = 1;
		while (x < engine->map->width - 1)
		{
			if (!ft_is_wall_char(engine->map->grid[y][x])
				&& engine->map->grid[y][x] != 'E')
				ft_try_spawn(engine, x, y, &enemies);
			x++;
		}
		y++;
	}
	ft_spawn_exit(engine);
}
