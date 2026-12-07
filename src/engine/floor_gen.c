/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   floor_gen.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static int	ft_alloc_floors(t_engine *engine)
{
	int	i;

	i = 0;
	while (i < THEME_COUNT)
	{
		if (!ft_texture_new(&engine->floors[i], TEX_SIZE, TEX_SIZE))
			return (0);
		if (!ft_texture_new(&engine->ceilings[i], TEX_SIZE, TEX_SIZE))
			return (0);
		i++;
	}
	return (1);
}

static void	ft_tint_floors(t_engine *engine)
{
	int	i;

	i = 0;
	while (i < THEME_COUNT)
	{
		ft_tint_texture(&engine->floors[i], i, 0);
		ft_tint_texture(&engine->ceilings[i], i, 1);
		ft_weather_texture(&engine->floors[i], i * 53 + 7);
		ft_weather_texture(&engine->ceilings[i], i * 59 + 11);
		i++;
	}
}

static void	ft_fill_floors_a(t_engine *engine)
{
	ft_fill_texture(&engine->floors[0], ft_carpet_pixel, 5);
	ft_fill_texture(&engine->floors[1], ft_tile_pixel, 23);
	ft_fill_texture(&engine->floors[2], ft_pool_pixel, 47);
	ft_fill_texture(&engine->ceilings[0], ft_tile_pixel, 131);
	ft_fill_texture(&engine->ceilings[1], ft_tile_pixel, 151);
	ft_fill_texture(&engine->ceilings[2], ft_pool_pixel, 173);
}

static void	ft_fill_floors_b(t_engine *engine)
{
	ft_fill_texture(&engine->floors[3], ft_concrete_pixel, 61);
	ft_fill_texture(&engine->floors[4], ft_checker_pixel, 83);
	ft_fill_texture(&engine->floors[5], ft_metal_pixel, 107);
	ft_fill_texture(&engine->ceilings[3], ft_grate_pixel, 191);
	ft_fill_texture(&engine->ceilings[4], ft_tile_pixel, 211);
	ft_fill_texture(&engine->ceilings[5], ft_metal_pixel, 233);
	ft_fill_texture(&engine->floors[6], ft_linoleum_pixel, 71);
	ft_fill_texture(&engine->floors[7], ft_asphalt_pixel, 89);
	ft_fill_texture(&engine->floors[8], ft_wood_pixel, 113);
	ft_fill_texture(&engine->ceilings[6], ft_tile_pixel, 251);
	ft_fill_texture(&engine->ceilings[7], ft_concrete_pixel, 269);
	ft_fill_texture(&engine->ceilings[8], ft_wood_pixel, 283);
}

int	ft_generate_floors(t_engine *engine)
{
	if (!ft_alloc_floors(engine))
		return (0);
	ft_fill_floors_a(engine);
	ft_fill_floors_b(engine);
	ft_tint_floors(engine);
	return (1);
}
