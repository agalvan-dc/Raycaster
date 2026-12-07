/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   save_fill.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_save_fill(t_engine *engine, t_save *s)
{
	ft_memset(s, 0, sizeof(*s));
	s->magic = SAVE_MAGIC;
	s->version = SAVE_VERSION;
	s->seed = engine->map->seed;
	if (s->seed == 0)
		s->seed = (unsigned int)engine->campaign_seed;
	s->campaign_seed = engine->campaign_seed;
	s->engine_level = engine->level;
	s->mode = engine->game_mode;
	s->weapon = engine->current_weapon;
	s->theme = engine->theme;
	s->width = engine->map->width;
	s->height = engine->map->height;
	s->rooms = engine->map->room_count;
	s->hidden = engine->map->hidden_rooms;
	s->complexity = engine->map->complexity;
	s->room_textures = engine->map->room_textures;
	s->is_perfect = engine->map->is_perfect;
	ft_progress_capture(engine, &s->progress);
}
