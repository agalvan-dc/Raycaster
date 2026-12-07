/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud_ability.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static uint32_t	ft_ability_line(t_engine *engine, int ability,
		char *buf, int size)
{
	const t_ability_stat	*a;

	a = ft_ability_info(ability);
	if (!ft_ability_unlocked(engine, ability))
	{
		snprintf(buf, size, "%c %s LOCKED",
			ft_ability_key(ability), a->name);
		return (0xFF606870);
	}
	if (ft_ability_ready(engine, ability))
	{
		snprintf(buf, size, "%c %s READY",
			ft_ability_key(ability), a->name);
		return (0xFF60E080);
	}
	snprintf(buf, size, "%c %s %.1fS",
		ft_ability_key(ability), a->name, engine->ability_cd[ability]);
	return (0xFFE0A040);
}

void	ft_hud_abilities(t_engine *engine)
{
	char	buf[48];
	t_text	style;
	int		i;

	style.scale = 1;
	style.x = 10;
	style.y = RENDER_HEIGHT - 68;
	i = 0;
	while (i < ABILITY_COUNT)
	{
		style.color = ft_ability_line(engine, i, buf, sizeof(buf));
		ft_draw_text(engine, buf, style);
		style.y += 13;
		i++;
	}
}
