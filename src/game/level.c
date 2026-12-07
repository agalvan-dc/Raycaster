/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   level.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_level_save(t_engine *engine, t_progress *p)
{
	int	i;

	p->health = engine->player.health;
	p->armor = engine->player.armor;
	p->score = engine->player.score;
	p->xp = engine->player.xp;
	p->level = engine->player.level;
	p->points = engine->player.points;
	p->skills = engine->player.skills;
	i = 0;
	while (i < WEAPON_COUNT)
	{
		p->ammo[i] = engine->player.ammo[i];
		i++;
	}
}

static void	ft_level_restore(t_engine *engine, t_progress *p)
{
	int	i;

	engine->player.health = p->health;
	engine->player.armor = p->armor;
	engine->player.score = p->score;
	engine->player.xp = p->xp;
	engine->player.level = p->level;
	engine->player.points = p->points;
	engine->player.skills = p->skills;
	i = 0;
	while (i < WEAPON_COUNT)
	{
		engine->player.ammo[i] = p->ammo[i];
		i++;
	}
	engine->player.alive = 1;
	engine->dead = 0;
	engine->won = 0;
}

static int	ft_regen_level(t_engine *engine)
{
	unsigned int	seed;

	if (engine->map->grid)
		free_grid(engine->map->grid, engine->map->height);
	if (engine->map->texmap)
		free_texmap(engine->map->texmap, engine->map->height);
	engine->map->grid = NULL;
	engine->map->texmap = NULL;
	engine->level++;
	seed = (unsigned int)(engine->campaign_seed + engine->level * 7919);
	engine->map->seed = seed;
	engine->map->has_seed = 1;
	srand(seed);
	if (!maze_generator(engine->map))
		return (0);
	ft_validate_exit(engine->map);
	return (1);
}

void	ft_next_level(t_engine *engine)
{
	t_progress	progress;

	ft_level_save(engine, &progress);
	if (!ft_regen_level(engine))
	{
		engine->won = 1;
		return ;
	}
	ft_init_player(&engine->player, *engine->map);
	ft_level_restore(engine, &progress);
	ft_spawn_sprites(engine);
	engine->level_kills = 0;
	engine->enemies_total = ft_count_enemies(engine);
	engine->theme = (engine->theme + 1) % THEME_COUNT;
	snprintf(engine->message, sizeof(engine->message), "LEVEL %d",
		engine->level);
	engine->message_timer = 2.2;
}

void	ft_exit_reached(t_engine *engine)
{
	int	left;

	left = ft_count_enemies(engine);
	if (engine->game_mode == MODE_KILL_ALL && left > 0)
	{
		snprintf(engine->message, sizeof(engine->message),
			"SEALED - %d HOSTILES LEFT", left);
		engine->message_timer = 1.2;
		return ;
	}
	if (engine->game_mode == MODE_CAMPAIGN)
	{
		ft_next_level(engine);
		return ;
	}
	engine->won = 1;
}
