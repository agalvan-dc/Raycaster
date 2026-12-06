/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_shoot.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static double	ft_target_dist(t_engine *engine, int i, double dot)
{
	t_aim	a;
	t_seg	seg;

	a.dx = engine->sprite_list[i].x - engine->player.pos_x;
	a.dy = engine->sprite_list[i].y - engine->player.pos_y;
	a.dist = sqrt(a.dx * a.dx + a.dy * a.dy);
	a.dot = (a.dx * engine->player.dir_x
			+ a.dy * engine->player.dir_y) / a.dist;
	seg.x0 = engine->player.pos_x;
	seg.y0 = engine->player.pos_y;
	seg.x1 = engine->sprite_list[i].x;
	seg.y1 = engine->sprite_list[i].y;
	if (a.dist < 20.0 && a.dot > dot && ft_line_of_sight(engine->map, seg))
		return (a.dist);
	return (0.0);
}

static t_sprite	*ft_find_target(t_engine *engine, double range, double dot)
{
	double		best;
	double		d;
	t_sprite	*hit;
	int			i;

	hit = NULL;
	best = range;
	i = 0;
	while (i < engine->sprite_count)
	{
		if (engine->sprite_list[i].active
			&& ft_is_enemy_type(engine->sprite_list[i].type))
		{
			d = ft_target_dist(engine, i, dot);
			if (d > 0.0 && d < best)
			{
				best = d;
				hit = &engine->sprite_list[i];
			}
		}
		i++;
	}
	return (hit);
}

static void	ft_hit_enemy(t_engine *engine, t_sprite *s, int damage)
{
	const t_enemy_stat	*st;

	s->health -= damage;
	s->hurt_timer = 0.16;
	if (s->health > 0)
		return ;
	s->active = 0;
	st = ft_enemy_info(s->type);
	engine->player.score += st->score;
	snprintf(engine->message, sizeof(engine->message), "%s DOWN +%d",
		ft_enemy_name(s->type), st->score);
	engine->message_timer = 1.8;
}

void	ft_shoot(t_engine *engine)
{
	const t_weapon_stat	*w;
	t_sprite			*target;
	int					i;

	if (engine->won || engine->dead || engine->fire_cd > 0.0)
		return ;
	w = ft_weapon_info(engine->current_weapon);
	if (engine->player.ammo < w->ammo_cost)
		return ;
	engine->player.ammo -= w->ammo_cost;
	engine->fire_cd = w->cooldown;
	engine->muzzle_timer = 0.09;
	engine->shake_timer = 0.12;
	i = 0;
	while (i < w->pellets)
	{
		target = ft_find_target(engine, w->range, 1.0 - w->spread);
		if (target)
			ft_hit_enemy(engine, target, w->damage);
		i++;
	}
}
