/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   skill_apply.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

int	ft_skill_max_health(t_engine *engine)
{
	int	max;

	max = 100;
	if (ft_skill_has(engine, 0))
		max += 25;
	return (max);
}

int	ft_skill_reduce_damage(t_engine *engine, int damage)
{
	if (!ft_skill_has(engine, 1))
		return (damage);
	return (damage - damage * 10 / 100);
}

int	ft_skill_damage(t_engine *engine, int base)
{
	if (!ft_skill_has(engine, 3))
		return (base);
	return (base + base * 15 / 100);
}

double	ft_skill_cooldown(t_engine *engine, double base)
{
	if (!ft_skill_has(engine, 4))
		return (base);
	return (base * 0.85);
}

double	ft_skill_speed(t_engine *engine)
{
	if (!ft_skill_has(engine, 6))
		return (1.0);
	return (1.12);
}
