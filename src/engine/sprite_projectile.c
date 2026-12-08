/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_projectile.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/08 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_fire_projectile(t_engine *engine, t_sprite *from)
{
	t_sprite	*s;
	double		dx;
	double		dy;
	double		dist;

	if (engine->sprite_count >= MAX_SPRITES)
		return ;
	dx = engine->player.pos_x - from->x;
	dy = engine->player.pos_y - from->y;
	dist = sqrt(dx * dx + dy * dy);
	if (dist < 0.001)
		return ;
	s = &engine->sprite_list[engine->sprite_count];
	ft_memset(s, 0, sizeof(*s));
	s->x = from->x;
	s->y = from->y;
	s->type = SPR_PROJECTILE;
	s->texture = SPR_PROJECTILE;
	s->active = 1;
	s->value = ft_enemy_info(from->type)->damage;
	s->vel_x = (dx / dist) * PROJECTILE_SPEED;
	s->vel_y = (dy / dist) * PROJECTILE_SPEED;
	s->life = PROJECTILE_LIFE;
	engine->sprite_count++;
}

static void	ft_projectile_hit(t_engine *engine, t_sprite *s)
{
	s->active = 0;
	ft_damage_player(engine, s->value + rand() % 4);
}

void	ft_update_projectile(t_engine *engine, t_sprite *s, double dt)
{
	double	nx;
	double	ny;
	double	dx;
	double	dy;

	s->life -= dt;
	if (s->life <= 0.0)
	{
		s->active = 0;
		return ;
	}
	nx = s->x + s->vel_x * dt;
	ny = s->y + s->vel_y * dt;
	if (!ft_can_stand(engine->map, nx, ny, 0.05))
	{
		s->active = 0;
		return ;
	}
	s->x = nx;
	s->y = ny;
	dx = engine->player.pos_x - s->x;
	dy = engine->player.pos_y - s->y;
	if (dx * dx + dy * dy < 0.16)
		ft_projectile_hit(engine, s);
}
