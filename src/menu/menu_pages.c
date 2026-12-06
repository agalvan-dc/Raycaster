/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu_pages.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_menu_title(t_engine *engine, const char *text)
{
	t_text	style;

	style.scale = 3;
	style.color = ft_theme_accent(engine->theme);
	style.x = (RENDER_WIDTH - ft_text_width(text, 3)) / 2;
	style.y = 42;
	ft_draw_text(engine, text, style);
}

static void	ft_menu_main(t_engine *engine)
{
	static const char	*items[5] = {
		"RESUME", "MAP SELECT", "CONFIGURE", "WEAPONS", "QUIT"
	};
	int					i;

	ft_menu_title(engine, "MAIN MENU");
	i = 0;
	while (i < 5)
	{
		ft_menu_item(engine, items[i], 104 + i * 32,
			i == engine->menu.cursor);
		i++;
	}
}

static void	ft_menu_maps(t_engine *engine)
{
	int	i;

	ft_menu_title(engine, "MAP SELECT");
	i = 0;
	while (i < PRESET_COUNT)
	{
		ft_menu_item(engine, ft_preset_name(i), 82 + i * 28,
			i == engine->menu.cursor);
		i++;
	}
}

static void	ft_menu_weapons(t_engine *engine)
{
	const t_weapon_stat	*st;
	char				buf[64];
	int					i;

	ft_menu_title(engine, "WEAPONS");
	i = 0;
	while (i < WEAPON_COUNT)
	{
		st = ft_weapon_info(i);
		snprintf(buf, sizeof(buf), "%s %dDMG %dPELLET",
			ft_weapon_name(i), st->damage, st->pellets);
		ft_menu_item(engine, buf, 110 + i * 38,
			i == engine->menu.cursor);
		i++;
	}
}

void	ft_menu_pages(t_engine *engine)
{
	if (engine->menu.screen == MENU_MAPS)
		ft_menu_maps(engine);
	else if (engine->menu.screen == MENU_CONFIG)
		ft_menu_config(engine);
	else if (engine->menu.screen == MENU_WEAPONS)
		ft_menu_weapons(engine);
	else
		ft_menu_main(engine);
}
