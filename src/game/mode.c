/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mode.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

const char	*ft_mode_name(int mode)
{
	static const char	*names[MODE_COUNT] = {
		"EXPLORE", "CAMPAIGN", "KILL ALL", "DEBUG"
	};

	if (mode < 0 || mode >= MODE_COUNT)
		return ("EXPLORE");
	return (names[mode]);
}

int	ft_count_enemies(t_engine *engine)
{
	int	i;
	int	count;

	count = 0;
	i = 0;
	while (i < engine->sprite_count)
	{
		if (engine->sprite_list[i].active
			&& ft_is_enemy_type(engine->sprite_list[i].type))
			count++;
		i++;
	}
	return (count);
}

void	ft_init_mode(t_engine *engine)
{
	engine->game_mode = MODE_EXPLORE;
	engine->level = 1;
	engine->kills = 0;
	engine->level_kills = 0;
	engine->on_exit = 0;
	engine->campaign_seed = (int)engine->map->seed;
	if (!engine->map->has_seed)
		engine->campaign_seed = (int)(time(NULL) ^ getpid());
	engine->enemies_total = ft_count_enemies(engine);
	ft_objective_init(engine);
}

void	ft_cycle_mode(t_engine *engine)
{
	int	mode;

	mode = (engine->game_mode + 1) % MODE_COUNT;
	engine->game_mode = mode;
	engine->level = 1;
	engine->level_kills = 0;
	engine->enemies_total = ft_count_enemies(engine);
	ft_objective_init(engine);
	snprintf(engine->message, sizeof(engine->message), "MODE %s",
		ft_mode_name(mode));
	engine->message_timer = 1.6;
}
