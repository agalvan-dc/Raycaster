/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_update.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_try_move(t_engine *engine, double nx, double ny)
{
	if (ft_can_stand(engine->map, nx, engine->player.pos_y, PLAYER_RADIUS))
		engine->player.pos_x = nx;
	if (ft_can_stand(engine->map, engine->player.pos_x, ny, PLAYER_RADIUS))
		engine->player.pos_y = ny;
}

static void	ft_walk(t_engine *engine, double speed)
{
	double	nx;
	double	ny;

	nx = engine->player.pos_x + engine->player.dir_x * speed;
	ny = engine->player.pos_y + engine->player.dir_y * speed;
	ft_try_move(engine, nx, ny);
}

static void	ft_strafe(t_engine *engine, double speed)
{
	double	nx;
	double	ny;

	nx = engine->player.pos_x - engine->player.dir_y * speed;
	ny = engine->player.pos_y + engine->player.dir_x * speed;
	ft_try_move(engine, nx, ny);
}

static void	ft_move_keys(t_engine *engine, const Uint8 *keys, double speed)
{
	if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP])
		ft_walk(engine, speed);
	if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN])
		ft_walk(engine, -speed);
	if (keys[SDL_SCANCODE_D])
		ft_strafe(engine, speed);
	if (keys[SDL_SCANCODE_A])
		ft_strafe(engine, -speed);
	if (keys[SDL_SCANCODE_LEFT])
		ft_rotate_player(&engine->player, -ROT_SPEED * engine->dt);
	if (keys[SDL_SCANCODE_RIGHT])
		ft_rotate_player(&engine->player, ROT_SPEED * engine->dt);
}

void	ft_update_player(t_engine *engine)
{
	const Uint8	*keys;
	double		speed;

	keys = SDL_GetKeyboardState(NULL);
	speed = WALK_SPEED * engine->dt;
	if (keys[SDL_SCANCODE_LSHIFT])
		speed = RUN_SPEED * engine->dt;
	speed *= ft_skill_speed(engine);
	ft_move_keys(engine, keys, speed);
	engine->player.bob_phase += speed * 10.0;
	engine->player.bob_amount = 0.0;
	if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_S]
		|| keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_D])
		engine->player.bob_amount = 1.0;
	if (engine->player.hurt_timer > 0.0)
		engine->player.hurt_timer -= engine->dt;
	ft_skill_regen(engine, engine->dt);
	ft_check_exit(engine);
}
