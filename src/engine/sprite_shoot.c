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

void	ft_damage_enemy(t_engine *engine, t_sprite *s, int damage)
{
	const t_enemy_stat	*st;

	s->health -= damage;
	s->hurt_timer = 0.16;
	ft_fx_flash(engine, 0x00FFD060, 0.03);
	ft_audio_play(engine, SFX_HIT);
	if (s->health > 0)
		return ;
	s->active = 0;
	st = ft_enemy_info(s->type);
	engine->player.score += st->score;
	engine->kills++;
	engine->level_kills++;
	snprintf(engine->message, sizeof(engine->message), "%s DOWN +%d",
		ft_enemy_name(s->type), st->score);
	engine->message_timer = 1.8;
	ft_gain_xp(engine, st->score);
	ft_objective_add(engine, 1);
	if (ft_is_boss_type(s->type))
		ft_objective_add(engine, 99);
}

static int	ft_ready_shot(t_engine *engine, const t_weapon_stat *w)
{
	int	weapon;

	weapon = engine->current_weapon;
	if (engine->player.ammo[weapon] < w->ammo_cost)
	{
		snprintf(engine->message, sizeof(engine->message), "OUT OF %s",
			w->ammo_name);
		engine->message_timer = 0.8;
		return (0);
	}
	engine->player.ammo[weapon] -= w->ammo_cost;
	engine->fire_cd = ft_skill_cooldown(engine, w->cooldown);
	engine->muzzle_timer = 0.09;
	engine->weapon_anim_time = 0.10 + engine->fire_cd * 0.4;
	if (engine->weapon_anim_time > 0.22)
		engine->weapon_anim_time = 0.22;
	engine->weapon_anim_timer = engine->weapon_anim_time;
	engine->shake_timer = 0.12;
	ft_fx_flash(engine, 0x00FFF0A0, 0.04);
	ft_audio_play(engine, SFX_SHOT);
	return (1);
}

void	ft_shoot(t_engine *engine)
{
	const t_weapon_stat	*w;
	t_sprite			*target;
	int					i;
	int					damage;

	if (engine->won || engine->dead || engine->fire_cd > 0.0)
		return ;
	if (!ft_weapon_unlocked(engine, engine->current_weapon))
		return ;
	w = ft_weapon_info(engine->current_weapon);
	if (!ft_ready_shot(engine, w))
		return ;
	damage = ft_skill_damage(engine, w->damage);
	i = 0;
	while (i < w->pellets)
	{
		target = ft_find_target(engine, w->range, 1.0 - w->spread);
		if (target)
			ft_damage_enemy(engine, target, ft_skill_crit(engine, damage));
		i++;
	}
}
