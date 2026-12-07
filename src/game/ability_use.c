/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ability_use.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static int	ft_dash(t_engine *engine)
{
	double	dx;
	double	dy;
	int		i;
	int		moved;

	dx = engine->player.dir_x * 0.35;
	dy = engine->player.dir_y * 0.35;
	i = 0;
	moved = 0;
	while (i < 10)
	{
		if (!ft_can_stand(engine->map, engine->player.pos_x + dx,
				engine->player.pos_y + dy, PLAYER_RADIUS))
			break ;
		engine->player.pos_x += dx;
		engine->player.pos_y += dy;
		moved = 1;
		i++;
	}
	snprintf(engine->message, sizeof(engine->message), "DASH");
	engine->message_timer = 1.0;
	return (moved);
}

static int	ft_shock_hit(t_engine *engine, t_sprite *s, t_ability_stat *a)
{
	t_seg	seg;

	if (!s->active || !ft_is_enemy_type(s->type))
		return (0);
	seg.x0 = engine->player.pos_x;
	seg.y0 = engine->player.pos_y;
	seg.x1 = s->x;
	seg.y1 = s->y;
	if (!ft_line_of_sight(engine->map, seg))
		return (0);
	if ((s->x - seg.x0) * (s->x - seg.x0)
		+ (s->y - seg.y0) * (s->y - seg.y0) > a->radius * a->radius)
		return (0);
	ft_damage_enemy(engine, s, a->value);
	return (1);
}

static void	ft_shock(t_engine *engine)
{
	const t_ability_stat	*a;
	int						i;
	int						hits;

	a = ft_ability_info(ABILITY_SHOCK);
	i = 0;
	hits = 0;
	while (i < engine->sprite_count)
	{
		hits += ft_shock_hit(engine, &engine->sprite_list[i], a);
		i++;
	}
	snprintf(engine->message, sizeof(engine->message), "SHOCKWAVE %d HITS",
		hits);
	engine->message_timer = 1.2;
}

static int	ft_heal(t_engine *engine)
{
	int	max;
	int	before;

	max = ft_skill_max_health(engine);
	if (engine->player.health >= max)
	{
		snprintf(engine->message, sizeof(engine->message), "HEALTH FULL");
		engine->message_timer = 1.0;
		return (0);
	}
	before = engine->player.health;
	engine->player.health += ft_ability_info(ABILITY_HEAL)->value;
	if (engine->player.health > max)
		engine->player.health = max;
	snprintf(engine->message, sizeof(engine->message), "MEND +%d HP",
		engine->player.health - before);
	engine->message_timer = 1.2;
	return (1);
}

void	ft_use_ability(t_engine *engine, int ability)
{
	const t_ability_stat	*a;
	int						used;

	if (engine->won || engine->dead)
		return ;
	a = ft_ability_info(ability);
	if (!ft_ability_ready(engine, ability))
	{
		snprintf(engine->message, sizeof(engine->message), "%s %.1fS",
			a->name, engine->ability_cd[ability]);
		engine->message_timer = 0.9;
		return ;
	}
	used = 1;
	if (ability == ABILITY_DASH)
		used = ft_dash(engine);
	else if (ability == ABILITY_SHOCK)
		ft_shock(engine);
	else
		used = ft_heal(engine);
	if (used)
		engine->ability_cd[ability] = a->cooldown;
}
