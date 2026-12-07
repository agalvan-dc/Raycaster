/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_weapon.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static int	ft_weapon_frame(t_engine *engine)
{
	int	frame;

	frame = 0;
	if (engine->weapon_anim_timer <= 0.0 || engine->weapon_anim_time <= 0.0)
		return (0);
	frame = (int)((1.0 - engine->weapon_anim_timer
				/ engine->weapon_anim_time) * (WEAPON_FRAMES - 1)) + 1;
	if (frame < 1)
		frame = 1;
	if (frame >= WEAPON_FRAMES)
		frame = WEAPON_FRAMES - 1;
	return (frame);
}

void	ft_render_weapon(t_engine *engine)
{
	t_texture	*tex;
	t_rect		dst;
	int			bob;
	int			lift;
	int			frame;

	frame = ft_weapon_frame(engine);
	tex = &engine->weapon[engine->current_weapon * WEAPON_FRAMES + frame];
	bob = (int)(sin(engine->player.bob_phase) * 9.0
			* engine->player.bob_amount);
	lift = 0;
	if (engine->shake_timer > 0.0)
		lift = (int)(sin(engine->time * 90.0) * 4.0);
	dst.w = RENDER_WIDTH / 4;
	dst.h = RENDER_HEIGHT / 2;
	dst.x = RENDER_WIDTH / 2 - dst.w / 2 + bob;
	dst.y = RENDER_HEIGHT - dst.h + 46 + lift;
	ft_blit_texture(engine, tex, dst, 256);
}
