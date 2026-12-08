/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fx.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/08 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_fx_flash(t_engine *engine, uint32_t color, double time)
{
	engine->flash_color = color;
	engine->flash_timer = time;
}

void	ft_audio_play(t_engine *engine, int event)
{
	if (event < 0 || event >= SFX_COUNT)
		return ;
	engine->sfx_last = event;
}
