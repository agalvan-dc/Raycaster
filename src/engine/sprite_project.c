/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_project.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static double	ft_sprite_scale(t_sprite *s)
{
	if (s->type == SPR_BARREL)
		return (0.72);
	if (s->type == SPR_LOOTBOX)
		return (0.55);
	if (s->type == SPR_PROJECTILE)
		return (0.28);
	if (ft_is_pickup_type(s->type))
		return (0.38);
	if (s->type == SPR_EXIT)
		return (1.15);
	if (ft_is_enemy_type(s->type))
		return (ft_enemy_info(s->type)->scale);
	return (1.0);
}

static void	ft_sprite_screen(t_spriteview *view)
{
	view->screen_x = (int)((RENDER_WIDTH / 2.0)
			* (1.0 + view->tx / view->ty));
	view->full_h = (int)(RENDER_HEIGHT / view->ty);
	view->h = (int)(view->full_h * ft_sprite_scale(view->s));
	if (view->h < 1)
		view->h = 1;
	view->w = view->h;
}

static void	ft_sprite_place(t_engine *engine, t_spriteview *view)
{
	int	off;

	view->bottom = engine->horizon + view->full_h / 2;
	off = (int)(sin(engine->time * 3.0 + view->s->phase)
			* view->full_h * 0.03);
	if (view->s->type == SPR_EXIT)
		off = -view->full_h / 4;
	else if (view->s->type == SPR_PROJECTILE)
		off = -view->full_h / 5;
	else if (view->s->type == SPR_LOOTBOX && view->s->open_timer > 0.0)
		off = (int)(sin(engine->time * 60.0) * view->full_h * 0.04);
	else if (view->s->type == SPR_BARREL || view->s->type == SPR_LAMP)
		off = 0;
	view->bottom += off;
	view->top = view->bottom - view->h;
	view->left = view->screen_x - view->w / 2;
	view->shade = 256 - (int)(view->ty * 10.0);
	if (view->shade < 36)
		view->shade = 36;
}

void	ft_sprite_project(t_engine *engine, t_spriteview *view)
{
	double	inv_det;
	double	rx;
	double	ry;

	inv_det = 1.0 / (engine->player.x_plane * engine->player.dir_y
			- engine->player.dir_x * engine->player.y_plane);
	rx = view->s->x - engine->player.pos_x;
	ry = view->s->y - engine->player.pos_y;
	view->tx = inv_det * (engine->player.dir_y * rx
			- engine->player.dir_x * ry);
	view->ty = inv_det * (-engine->player.y_plane * rx
			+ engine->player.x_plane * ry);
	if (view->ty < 0.15)
	{
		view->h = 0;
		return ;
	}
	ft_sprite_screen(view);
	ft_sprite_place(engine, view);
}
