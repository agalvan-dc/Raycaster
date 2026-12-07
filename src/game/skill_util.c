/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   skill_util.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

int	ft_skill_pickup_ammo(t_engine *engine, int base)
{
	if (!ft_skill_has(engine, 7))
		return (base);
	return (base + base / 2);
}

double	ft_skill_pickup_range(t_engine *engine)
{
	if (!ft_skill_has(engine, 8))
		return (0.36);
	return (1.0);
}

int	ft_skill_crit(t_engine *engine, int damage)
{
	if (!ft_skill_has(engine, 5))
		return (damage);
	if (rand() % 100 < 15)
		return (damage * 2);
	return (damage);
}

void	ft_skill_regen(t_engine *engine, double dt)
{
	if (!engine->player.alive || !ft_skill_has(engine, 2))
		return ;
	engine->player.regen_timer += dt;
	if (engine->player.regen_timer < 2.0)
		return ;
	engine->player.regen_timer = 0.0;
	if (engine->player.health < ft_skill_max_health(engine))
		engine->player.health += 1;
}

void	ft_skill_apply(t_engine *engine, int skill)
{
	if (skill != 0)
		return ;
	engine->player.health += 25;
	if (engine->player.health > ft_skill_max_health(engine))
		engine->player.health = ft_skill_max_health(engine);
}
