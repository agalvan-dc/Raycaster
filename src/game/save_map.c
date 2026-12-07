/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   save_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

int	ft_apply_save_map(t_engine *engine, t_save *s)
{
	if (engine->map->grid)
		free_grid(engine->map->grid, engine->map->height);
	if (engine->map->texmap)
		free_texmap(engine->map->texmap, engine->map->height);
	engine->map->grid = NULL;
	engine->map->texmap = NULL;
	engine->map->width = s->width;
	engine->map->height = s->height;
	engine->map->room_count = s->rooms;
	engine->map->hidden_rooms = s->hidden;
	engine->map->complexity = s->complexity;
	engine->map->room_textures = s->room_textures;
	engine->map->is_perfect = s->is_perfect;
	engine->map->has_seed = 1;
	engine->map->seed = s->seed;
	srand(s->seed);
	if (!maze_generator(engine->map))
		return (0);
	ft_validate_exit(engine->map);
	ft_init_player(&engine->player, *engine->map);
	return (1);
}

static void	ft_save_clamp_state(t_engine *engine)
{
	engine->player.weapons &= (1 << WEAPON_COUNT) - 1;
	if (!(engine->player.weapons & (1 << WEAPON_PISTOL)))
		engine->player.weapons |= (1 << WEAPON_PISTOL);
	if (engine->theme < 0 || engine->theme >= THEME_COUNT)
		engine->theme = 0;
	if (engine->game_mode < 0 || engine->game_mode >= MODE_COUNT)
		engine->game_mode = MODE_EXPLORE;
	if (engine->objective < 0 || engine->objective >= OBJ_COUNT)
		engine->objective = OBJ_NONE;
	if (engine->obj_target < 0)
		engine->obj_target = 0;
	if (engine->obj_progress < 0)
		engine->obj_progress = 0;
	if (engine->obj_progress > engine->obj_target)
		engine->obj_progress = engine->obj_target;
	engine->obj_done = engine->obj_target <= 0
		|| engine->obj_progress >= engine->obj_target;
}

void	ft_apply_save_state(t_engine *engine, t_save *s)
{
	ft_progress_restore(engine, &s->progress);
	engine->campaign_seed = s->campaign_seed;
	engine->level = s->engine_level;
	engine->game_mode = s->mode;
	engine->current_weapon = s->weapon;
	engine->theme = s->theme;
	ft_save_clamp_state(engine);
	engine->force_theme = 1;
	snprintf(engine->message, sizeof(engine->message),
		"CAMPAIGN LOADED - LEVEL %d", engine->level);
	engine->message_timer = 2.2;
}
