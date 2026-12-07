/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall_gen.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static int	ft_alloc_walls(t_engine *engine)
{
	int	theme;
	int	variant;

	theme = 0;
	while (theme < THEME_COUNT)
	{
		variant = 0;
		while (variant < WALL_VARIANTS)
		{
			if (!ft_texture_new(&engine->walls[theme * WALL_VARIANTS
						+ variant], TEX_SIZE, TEX_SIZE))
				return (0);
			variant++;
		}
		theme++;
	}
	return (1);
}

static void	ft_tint_walls(t_engine *engine)
{
	int	i;

	i = 0;
	while (i < WALL_TEXTURE_COUNT)
	{
		ft_tint_texture(&engine->walls[i], i / WALL_VARIANTS,
			i % WALL_VARIANTS);
		ft_weather_texture(&engine->walls[i], i * 37 + 5);
		i++;
	}
}

static void	ft_fill_walls_a(t_engine *engine)
{
	ft_gen_backrooms(&engine->walls[0], 11);
	ft_gen_backrooms(&engine->walls[1], 37);
	ft_gen_backrooms(&engine->walls[2], 73);
	ft_gen_office(&engine->walls[3], 17);
	ft_gen_office(&engine->walls[4], 43);
	ft_gen_office(&engine->walls[5], 79);
	ft_gen_pool(&engine->walls[6], 23);
	ft_gen_pool(&engine->walls[7], 53);
	ft_gen_pool(&engine->walls[8], 83);
}

static void	ft_fill_walls_b(t_engine *engine)
{
	ft_gen_garage(&engine->walls[9], 29);
	ft_gen_garage(&engine->walls[10], 59);
	ft_gen_garage(&engine->walls[11], 89);
	ft_gen_mall(&engine->walls[12], 31);
	ft_gen_mall(&engine->walls[13], 61);
	ft_gen_mall(&engine->walls[14], 97);
	ft_gen_industrial(&engine->walls[15], 41);
	ft_gen_industrial(&engine->walls[16], 71);
	ft_gen_industrial(&engine->walls[17], 101);
	ft_gen_hospital(&engine->walls[18], 43);
	ft_gen_hospital(&engine->walls[19], 83);
	ft_gen_hospital(&engine->walls[20], 127);
	ft_gen_subway(&engine->walls[21], 47);
	ft_gen_subway(&engine->walls[22], 89);
	ft_gen_subway(&engine->walls[23], 131);
	ft_gen_hotel(&engine->walls[24], 53);
	ft_gen_hotel(&engine->walls[25], 97);
	ft_gen_hotel(&engine->walls[26], 137);
}

int	ft_generate_walls(t_engine *engine)
{
	if (!ft_alloc_walls(engine))
		return (0);
	ft_fill_walls_a(engine);
	ft_fill_walls_b(engine);
	ft_tint_walls(engine);
	return (1);
}
