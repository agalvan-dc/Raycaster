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

void	ft_render_weapon(t_engine *engine)
{
	t_texture	*tex;
	t_rect		dst;
	int			bob;
	int			lift;

	tex = &engine->weapon[engine->current_weapon * 2];
	if (engine->muzzle_timer > 0.0)
		tex = &engine->weapon[engine->current_weapon * 2 + 1];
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
