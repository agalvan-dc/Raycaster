/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   save.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_progress_capture(t_engine *engine, t_progress *p)
{
	int	i;

	p->health = engine->player.health;
	p->armor = engine->player.armor;
	p->score = engine->player.score;
	p->xp = engine->player.xp;
	p->level = engine->player.level;
	p->points = engine->player.points;
	p->skills = engine->player.skills;
	p->weapons = engine->player.weapons;
	p->weapon = engine->current_weapon;
	p->mode = engine->game_mode;
	p->engine_level = engine->level;
	p->campaign_seed = engine->campaign_seed;
	p->objective = engine->objective;
	p->obj_target = engine->obj_target;
	p->obj_progress = engine->obj_progress;
	p->obj_done = engine->obj_done;
	i = 0;
	while (i < WEAPON_COUNT)
	{
		p->ammo[i] = engine->player.ammo[i];
		i++;
	}
}

void	ft_progress_restore(t_engine *engine, t_progress *p)
{
	int	i;

	engine->player.health = p->health;
	engine->player.armor = p->armor;
	engine->player.score = p->score;
	engine->player.xp = p->xp;
	engine->player.level = p->level;
	engine->player.points = p->points;
	engine->player.skills = p->skills;
	engine->player.weapons = p->weapons;
	engine->objective = p->objective;
	engine->obj_target = p->obj_target;
	engine->obj_progress = p->obj_progress;
	engine->obj_done = p->obj_done;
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

void	ft_save_game(t_engine *engine)
{
	t_save	s;
	int		fd;

	if (!engine || !engine->map)
		return ;
	ft_save_fill(engine, &s);
	fd = open(SAVE_PATH, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
		return ;
	write(fd, &s, sizeof(s));
	close(fd);
}

int	ft_load_game(t_engine *engine)
{
	t_save	s;
	int		fd;

	fd = open(SAVE_PATH, O_RDONLY);
	if (fd < 0)
		return (0);
	if (read(fd, &s, sizeof(s)) != (ssize_t) sizeof(s))
	{
		close(fd);
		return (0);
	}
	close(fd);
	if (s.magic != SAVE_MAGIC || s.version != SAVE_VERSION)
		return (0);
	if (!ft_apply_save_map(engine, &s))
		return (0);
	ft_apply_save_state(engine, &s);
	ft_spawn_sprites(engine);
	ft_objective_boss_gate(engine);
	engine->enemies_total = ft_count_enemies(engine);
	if (!ft_weapon_unlocked(engine, engine->current_weapon))
		engine->current_weapon = ft_first_unlocked(engine);
	ft_menu_init(engine);
	return (1);
}

int	ft_try_load_campaign(t_engine *engine, int argc, char **argv)
{
	if (argc < 2)
		return (0);
	if (ft_strncmp(argv[1], "--continue", 11) != 0)
		return (0);
	if (ft_load_game(engine))
		return (1);
	snprintf(engine->message, sizeof(engine->message), "NO CAMPAIGN SAVE");
	engine->message_timer = 1.6;
	return (0);
}
