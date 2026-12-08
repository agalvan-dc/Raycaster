/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu_loadout.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_loadout_tab(t_engine *engine, const char *label, int x,
		int active)
{
	t_text	style;

	style.scale = 1;
	style.y = 82;
	style.color = 0xFF707880;
	if (active)
		style.color = ft_theme_accent(engine->theme);
	style.x = x;
	ft_draw_text(engine, label, style);
}

void	ft_menu_loadout_action(t_engine *engine)
{
	int	tab;
	int	cursor;
	int	skill;

	tab = engine->menu.loadout_tab;
	cursor = engine->menu.cursor;
	if (tab == 0)
	{
		ft_weapon_switch(engine, cursor);
		return ;
	}
	if (tab == 1)
		skill = cursor;
	else
		skill = SKILL_ABILITY_BASE + cursor;
	if (!ft_skill_buy(engine, skill))
	{
		snprintf(engine->message, sizeof(engine->message),
			"LOCKED OR NO POINTS");
		engine->message_timer = 1.2;
	}
}

void	ft_loadout_page(t_engine *engine)
{
	t_text	style;
	int		tab;

	tab = engine->menu.loadout_tab;
	ft_menu_title(engine, "LOADOUT");
	ft_run_summary(engine);
	ft_loadout_tab(engine, "1 WEAPONS", 120, tab == 0);
	ft_loadout_tab(engine, "2 PASSIVES", 254, tab == 1);
	ft_loadout_tab(engine, "3 ACTIVES", 396, tab == 2);
	style.scale = 1;
	style.color = 0xFF707880;
	style.x = 96;
	style.y = 326;
	ft_draw_text(engine, "LEFT/RIGHT PAGE   TAB/ESC CLOSE", style);
	if (tab == 0)
		ft_loadout_weapons(engine);
	else if (tab == 1)
		ft_loadout_passives(engine);
	else
		ft_loadout_actives(engine);
}
