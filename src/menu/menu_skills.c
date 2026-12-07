/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu_skills.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_skill_line(t_engine *engine, int skill, char *buf, int size)
{
	const t_skill	*st;

	st = ft_skill_info(skill);
	if (ft_skill_has(engine, skill))
		snprintf(buf, size, "[X] %s", st->name);
	else if (ft_skill_available(engine, skill))
		snprintf(buf, size, "[+] %s (%dP)", st->name, st->cost);
	else
		snprintf(buf, size, "[ ] %s (%dP)", st->name, st->cost);
}

void	ft_menu_skills(t_engine *engine)
{
	char	buf[64];
	int		i;

	ft_menu_title(engine, "SKILLS");
	snprintf(buf, sizeof(buf), "POINTS %d   LEVEL %d   XP %d",
		engine->player.points, engine->player.level, engine->player.xp);
	ft_menu_item(engine, buf, 78, 0);
	i = 0;
	while (i < SKILL_COUNT)
	{
		ft_skill_line(engine, i, buf, sizeof(buf));
		ft_menu_item(engine, buf, 100 + i * 24, i == engine->menu.cursor);
		i++;
	}
}

void	ft_menu_skills_action(t_engine *engine)
{
	if (ft_skill_buy(engine, engine->menu.cursor))
		return ;
	snprintf(engine->message, sizeof(engine->message),
		"LOCKED OR NO POINTS");
	engine->message_timer = 1.2;
}
