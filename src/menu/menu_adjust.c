/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu_adjust.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_adjust_int(int *value, int dir, int lo, int hi)
{
	*value += dir;
	if (*value < lo)
		*value = lo;
	if (*value > hi)
		*value = hi;
}

static void	ft_menu_adjust_config(t_engine *engine, int dir)
{
	t_menu	*m;

	m = &engine->menu;
	if (m->cursor == 0)
		ft_adjust_int(&m->width, dir, 9, 79);
	else if (m->cursor == 1)
		ft_adjust_int(&m->height, dir, 9, 79);
	else if (m->cursor == 2)
		ft_adjust_int(&m->rooms, dir, 4, 80);
	else if (m->cursor == 3)
		ft_adjust_int(&m->hidden, dir, 0, 8);
	else if (m->cursor == 4)
		ft_adjust_int(&m->complexity, dir, 1, 4);
	else if (m->cursor == 5)
		ft_adjust_int(&m->theme, dir, 0, THEME_COUNT - 1);
	else if (m->cursor == 6)
		ft_adjust_int(&m->room_tex, dir, 0, 1);
	else
	{
		m->seed_set = 1;
		ft_adjust_int(&m->seed, dir * 101, 0, 999999);
	}
}

void	ft_menu_adjust(t_engine *engine, int dir)
{
	if (engine->menu.screen == MENU_LOADOUT)
	{
		engine->menu.loadout_tab += dir;
		if (engine->menu.loadout_tab < 0)
			engine->menu.loadout_tab = 2;
		if (engine->menu.loadout_tab > 2)
			engine->menu.loadout_tab = 0;
		engine->menu.cursor = 0;
		return ;
	}
	if (engine->menu.screen != MENU_CONFIG)
	{
		ft_menu_nav(engine, dir);
		return ;
	}
	ft_menu_adjust_config(engine, dir);
}
