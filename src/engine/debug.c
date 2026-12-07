/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_dbg_outline(t_engine *e, t_rect b, uint32_t c)
{
	ft_fill_rect(e, ft_rect(b.x, b.y, b.w, 1), c);
	ft_fill_rect(e, ft_rect(b.x, b.y + b.h - 1, b.w, 1), c);
	ft_fill_rect(e, ft_rect(b.x, b.y, 1, b.h), c);
	ft_fill_rect(e, ft_rect(b.x + b.w - 1, b.y, 1, b.h), c);
}

static void	ft_dbg_rooms(t_engine *e, int ox, int oy, int s)
{
	t_room	*r;
	t_rect	box;
	int		i;

	i = 0;
	while (i < e->map->room_total)
	{
		r = &e->map->rooms[i];
		box = ft_rect(ox + r->x * s, oy + r->y * s, r->w * s, r->h * s);
		if (r->hidden)
		{
			ft_fill_rect_alpha(e, box, 0xFF40E0, 110);
			ft_dbg_outline(e, box, 0xFFFF40FF);
		}
		else
			ft_fill_rect_alpha(e, box, ft_theme_accent(r->theme % THEME_COUNT),
				55);
		i++;
	}
}

static void	ft_dbg_entities(t_engine *e, int ox, int oy, int s)
{
	t_sprite	*sp;
	t_rect		r;
	int			i;

	i = 0;
	while (i < e->sprite_count)
	{
		sp = &e->sprite_list[i];
		r = ft_rect(ox + (int)(sp->x * s) - 1, oy + (int)(sp->y * s) - 1,
				2, 2);
		if (sp->active && ft_is_enemy_type(sp->type))
			ft_fill_rect(e, r, 0xFFFF4030);
		else if (sp->active && sp->type == SPR_EXIT)
			ft_fill_rect(e, r, 0xFF40FF80);
		i++;
	}
	ft_fill_rect(e, ft_rect(ox + (int)(e->player.pos_x * s) - 1,
			oy + (int)(e->player.pos_y * s) - 1, 3, 3), 0xFFFFB030);
}

static void	ft_dbg_text(t_engine *e)
{
	t_text	style;
	char	buf[64];

	style.scale = 1;
	style.color = 0xFFB8FFC0;
	style.x = 12;
	style.y = 150;
	snprintf(buf, sizeof(buf), "DBG %dx%d ROOM %d HID %d",
		e->map->width, e->map->height, e->map->room_total,
		e->map->hidden_rooms);
	ft_draw_text(e, buf, style);
	style.y += 12;
	snprintf(buf, sizeof(buf), "HOSTILES %d KILLS %d",
		ft_count_enemies(e), e->kills);
	ft_draw_text(e, buf, style);
	style.y += 12;
	snprintf(buf, sizeof(buf), "MODE %s LV %d", ft_mode_name(e->game_mode),
		e->level);
	ft_draw_text(e, buf, style);
	style.y += 12;
	snprintf(buf, sizeof(buf), "THEME %s", ft_theme_name(e->theme));
	ft_draw_text(e, buf, style);
}

void	ft_render_debug(t_engine *engine)
{
	int	s;
	int	ox;
	int	oy;

	s = 3;
	if (engine->map->height * s > 240)
		s = 2;
	ox = RENDER_WIDTH - engine->map->width * s - 8;
	if (ox < 8)
		ox = 8;
	oy = 96;
	ft_fill_rect_alpha(engine, ft_rect(ox - 2, oy - 2,
			engine->map->width * s + 4, engine->map->height * s + 4),
		0x00000000, 150);
	ft_dbg_rooms(engine, ox, oy, s);
	ft_dbg_entities(engine, ox, oy, s);
	ft_fill_rect_alpha(engine, ft_rect(8, 144, 260, 76), 0x00000000, 140);
	ft_dbg_text(engine);
}
