/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_boss.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/08 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

t_sprite	*ft_boss_sprite(t_engine *engine)
{
	int	i;

	i = 0;
	while (i < engine->sprite_count)
	{
		if (engine->sprite_list[i].active
			&& ft_is_boss_type(engine->sprite_list[i].type))
			return (&engine->sprite_list[i]);
		i++;
	}
	return (NULL);
}

static int	ft_boss_valid(t_engine *e, int x, int y)
{
	int	dx;
	int	dy;

	dx = x - (int)e->player.pos_x;
	dy = y - (int)e->player.pos_y;
	if (dx * dx + dy * dy < 36)
		return (0);
	if (ft_is_wall_char(e->map->grid[y][x]) || e->map->grid[y][x] == 'E')
		return (0);
	return (ft_spot_free(e, x + 0.5, y + 0.5));
}

static int	ft_boss_spot(t_engine *e, int *cx, int *cy)
{
	int	tries;
	int	x;
	int	y;

	tries = 0;
	while (tries < 300)
	{
		x = rand() % (e->map->width - 2) + 1;
		y = rand() % (e->map->height - 2) + 1;
		if (ft_boss_valid(e, x, y))
		{
			*cx = x;
			*cy = y;
			return (1);
		}
		tries++;
	}
	return (0);
}

void	ft_spawn_boss(t_engine *engine)
{
	int			x;
	int			y;
	t_sprite	*s;

	if (engine->game_mode != MODE_CAMPAIGN
		&& engine->game_mode != MODE_KILL_ALL)
		return ;
	if (engine->level % BOSS_LEVEL_STEP != 0)
		return ;
	if (!ft_boss_spot(engine, &x, &y))
		return ;
	ft_add_sprite(engine, SPR_WARDEN, x, y);
	s = &engine->sprite_list[engine->sprite_count - 1];
	s->health = ft_enemy_info(SPR_WARDEN)->health + engine->level * 60;
	s->value = engine->level;
	snprintf(engine->message, sizeof(engine->message), "WARDEN DETECTED");
	engine->message_timer = 2.4;
	engine->boss_alert = 2.4;
	ft_audio_play(engine, SFX_BOSS);
}
