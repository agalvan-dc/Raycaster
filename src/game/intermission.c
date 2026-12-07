/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intermission.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_intermission_start(t_engine *engine)
{
	if (engine->intermission)
		return ;
	engine->intermission = 1;
	engine->on_exit = 0;
	ft_save_game(engine);
	ft_menu_open(engine);
	engine->menu.loadout_tab = 0;
	ft_menu_goto(engine, MENU_LOADOUT, 0);
	snprintf(engine->message, sizeof(engine->message),
		"LEVEL CLEAR - SPEND POINTS");
	engine->message_timer = 2.4;
}

void	ft_intermission_finish(t_engine *engine)
{
	if (!engine->intermission)
		return ;
	engine->intermission = 0;
	engine->on_exit = 0;
	ft_next_level(engine);
}
