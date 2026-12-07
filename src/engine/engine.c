/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

int	ft_init_engine(t_engine *engine)
{
	if (SDL_Init(SDL_INIT_VIDEO) < 0)
		return (0);
	SDL_LogSetPriority(SDL_LOG_CATEGORY_APPLICATION, SDL_LOG_PRIORITY_WARN);
	engine->pwindow = SDL_CreateWindow("Raycaster", SDL_WINDOWPOS_CENTERED,
			SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT,
			SDL_WINDOW_SHOWN);
	if (!engine->pwindow)
		return (0);
	engine->prenderer = SDL_CreateRenderer(engine->pwindow, -1,
			SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
	if (!engine->prenderer)
		return (0);
	engine->screen_texture = SDL_CreateTexture(engine->prenderer,
			SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
			RENDER_WIDTH, RENDER_HEIGHT);
	if (!engine->screen_texture)
		return (0);
	SDL_SetRelativeMouseMode(SDL_TRUE);
	return (1);
}

static void	ft_free_array(t_texture *array, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		ft_texture_free(&array[i]);
		i++;
	}
}

void	ft_free_textures(t_engine *engine)
{
	ft_free_array(engine->walls, WALL_TEXTURE_COUNT);
	ft_free_array(engine->floors, THEME_COUNT);
	ft_free_array(engine->ceilings, THEME_COUNT);
	ft_free_array(engine->sprites, SPR_COUNT);
	ft_free_array(engine->weapon, WEAPON_COUNT * WEAPON_FRAMES);
}

void	ft_destroy_engine(t_engine *engine)
{
	ft_free_textures(engine);
	if (engine->screen_texture)
		SDL_DestroyTexture(engine->screen_texture);
	if (engine->prenderer)
		SDL_DestroyRenderer(engine->prenderer);
	if (engine->pwindow)
		SDL_DestroyWindow(engine->pwindow);
	SDL_Quit();
}
