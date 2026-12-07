/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu_mode.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_menu_goto(t_engine *engine, int screen, int cursor)
{
	engine->menu.screen = screen;
	engine->menu.cursor = cursor;
}

void	ft_menu_mode_action(t_engine *engine)
{
	engine->game_mode = engine->menu.cursor;
	engine->level = 1;
	engine->level_kills = 0;
	snprintf(engine->message, sizeof(engine->message), "MODE %s",
		ft_mode_name(engine->game_mode));
	engine->message_timer = 1.6;
	engine->menu.screen = MENU_MAIN;
	engine->menu.cursor = 0;
}
