/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   theme.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

int	ft_try_select_theme(t_engine *engine, int key)
{
	int	theme;

	if (key >= SDLK_F1 && key <= SDLK_F6)
		theme = key - SDLK_F1;
	else if (key >= SDLK_F8 && key <= SDLK_F10)
		theme = key - SDLK_F8 + 6;
	else
		return (0);
	engine->theme = theme;
	engine->force_theme = 1;
	snprintf(engine->message, sizeof(engine->message), "THEME %s",
		ft_theme_name(theme));
	engine->message_timer = 1.3;
	return (1);
}
