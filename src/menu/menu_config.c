/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu_config.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static void	ft_menu_config_text(t_engine *engine, int row, char *buf, int size)
{
	t_menu	*m;

	m = &engine->menu;
	if (row == 0)
		snprintf(buf, size, "WIDTH %d", m->width);
	else if (row == 1)
		snprintf(buf, size, "HEIGHT %d", m->height);
	else if (row == 2)
		snprintf(buf, size, "ROOMS %d", m->rooms);
	else if (row == 3)
		snprintf(buf, size, "HIDDEN %d", m->hidden);
	else if (row == 4)
		snprintf(buf, size, "COMPLEXITY %d", m->complexity);
	else if (row == 5)
		snprintf(buf, size, "THEME %s", ft_theme_name(m->theme));
	else if (row == 6)
		snprintf(buf, size, "ROOM WALLS %d", m->room_tex);
	else if (m->seed_set)
		snprintf(buf, size, "SEED %d", m->seed);
	else
		snprintf(buf, size, "SEED RANDOM");
}

void	ft_menu_config(t_engine *engine)
{
	char	buf[64];
	int		i;

	ft_menu_title(engine, "CONFIGURE");
	i = 0;
	while (i < 8)
	{
		ft_menu_config_text(engine, i, buf, (int) sizeof(buf));
		ft_menu_item(engine, buf, 84 + i * 26,
			i == engine->menu.cursor);
		i++;
	}
}
