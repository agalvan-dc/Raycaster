/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu_render.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_menu_panel(t_engine *engine)
{
	uint32_t	accent;
	t_rect		box;

	accent = ft_theme_accent(engine->theme);
	ft_fill_rect_alpha(engine, ft_rect(0, 0, RENDER_WIDTH, RENDER_HEIGHT),
		0x00000000, 176);
	ft_fill_rect(engine, ft_rect(78, 16, 484, 328), 0xFF07090C);
	ft_fill_rect(engine, ft_rect(82, 20, 476, 320), 0xFF161A20);
	ft_fill_rect(engine, ft_rect(82, 20, 476, 3), accent);
	box = ft_rect(82, 337, 476, 3);
	ft_fill_rect(engine, box, accent);
}

void	ft_menu_item(t_engine *engine, const char *text, int y, int selected)
{
	t_text	style;

	style.scale = 2;
	style.x = (RENDER_WIDTH - ft_text_width(text, 2)) / 2;
	style.y = y;
	style.color = 0xFFB8C0C8;
	if (selected)
	{
		style.color = ft_theme_accent(engine->theme);
		style.x = 108;
		ft_draw_text(engine, "+", style);
		style.x = (RENDER_WIDTH - ft_text_width(text, 2)) / 2;
	}
	ft_draw_text(engine, text, style);
}

void	ft_menu_render(t_engine *engine)
{
	if (!engine->menu.open)
		return ;
	ft_menu_panel(engine);
	ft_menu_pages(engine);
}
