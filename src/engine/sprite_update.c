/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_update.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static int	ft_enemy_sees(t_engine *engine, t_sprite *s, double dist)
{
	t_seg	seg;

	if (dist > 14.0 || !engine->player.alive)
		return (0);
	seg.x0 = s->x;
	seg.y0 = s->y;
	seg.x1 = engine->player.pos_x;
	seg.y1 = engine->player.pos_y;
	return (ft_line_of_sight(engine->map, seg));
}

static void	ft_enemy_move(t_engine *engine, t_sprite *s, t_chase *c,
		double dt)
{
	const t_enemy_stat	*st;

	st = ft_enemy_info(s->type);
	c->nx = s->x + (c->dx / c->dist) * st->speed * dt;
	c->ny = s->y + (c->dy / c->dist) * st->speed * dt;
	if (ft_can_stand(engine->map, c->nx, s->y, 0.18))
		s->x = c->nx;
	if (ft_can_stand(engine->map, s->x, c->ny, 0.18))
		s->y = c->ny;
}

static void	ft_update_enemy(t_engine *engine, t_sprite *s, double dt)
{
	t_chase				c;
	const t_enemy_stat	*st;

	st = ft_enemy_info(s->type);
	c.dx = engine->player.pos_x - s->x;
	c.dy = engine->player.pos_y - s->y;
	c.dist = sqrt(c.dx * c.dx + c.dy * c.dy);
	if (!ft_enemy_sees(engine, s, c.dist))
		return ;
	if (c.dist > st->reach && (st->range <= 0.0 || c.dist > st->range))
	{
		ft_enemy_move(engine, s, &c, dt);
		return ;
	}
	if (s->attack_cd > 0.0)
		return ;
	if (s->type == SPR_SPITTER)
		ft_fire_projectile(engine, s);
	else
		ft_damage_player(engine, st->damage + rand() % 4);
	s->attack_cd = st->cooldown;
}

static void	ft_update_one(t_engine *engine, t_sprite *s, double dt)
{
	double	d2;

	if (s->attack_cd > 0.0)
		s->attack_cd -= dt;
	if (s->hurt_timer > 0.0)
		s->hurt_timer -= dt;
	if (s->type == SPR_LOOTBOX && s->open_timer > 0.0)
	{
		ft_update_lootbox(engine, s, dt);
		return ;
	}
	d2 = (engine->player.pos_x - s->x) * (engine->player.pos_x - s->x)
		+ (engine->player.pos_y - s->y) * (engine->player.pos_y - s->y);
	if (ft_is_pickup_type(s->type) && d2 < ft_skill_pickup_range(engine))
		ft_apply_pickup(engine, s);
	else if (ft_is_enemy_type(s->type))
		ft_update_enemy(engine, s, dt);
	else if (s->type == SPR_PROJECTILE)
		ft_update_projectile(engine, s, dt);
}

void	ft_update_sprites(t_engine *engine, double dt)
{
	int	i;

	i = 0;
	while (i < engine->sprite_count)
	{
		if (engine->sprite_list[i].active)
			ft_update_one(engine, &engine->sprite_list[i], dt);
		i++;
	}
}
