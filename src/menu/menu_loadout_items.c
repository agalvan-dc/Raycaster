/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu_loadout_items.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/07 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

void	ft_loadout_weapons(t_engine *engine)
{
	char	buf[64];
	t_text	style;
	int		i;

	i = 0;
	while (i < WEAPON_COUNT)
	{
		if (ft_weapon_unlocked(engine, i))
			snprintf(buf, sizeof(buf), "%s  AMMO %d",
				ft_weapon_name(i), engine->player.ammo[i]);
		else
			snprintf(buf, sizeof(buf), "%s  LOCKED", ft_weapon_name(i));
		ft_menu_item(engine, buf, 108 + i * 22, i == engine->menu.cursor);
		i++;
	}
	style.scale = 1;
	style.color = 0xFF9098A0;
	style.x = 96;
	style.y = 310;
	ft_draw_text(engine, "CRATES UNLOCK WEAPONS - ENTER TO EQUIP", style);
}

void	ft_loadout_passives(t_engine *engine)
{
	const t_skill	*st;
	char			buf[64];
	t_text			style;
	int				i;

	i = 0;
	while (i < SKILL_ABILITY_BASE)
	{
		st = ft_skill_info(i);
		if (ft_skill_has(engine, i))
			snprintf(buf, sizeof(buf), "[X] %s", st->name);
		else if (ft_skill_available(engine, i))
			snprintf(buf, sizeof(buf), "[+] %s (%dP)", st->name, st->cost);
		else
			snprintf(buf, sizeof(buf), "[ ] %s", st->name);
		ft_menu_item(engine, buf, 108 + i * 22, i == engine->menu.cursor);
		i++;
	}
	style.scale = 1;
	style.color = 0xFFB8C0C8;
	style.x = 96;
	style.y = 310;
	ft_draw_text(engine, ft_skill_info(engine->menu.cursor)->description,
		style);
}

void	ft_loadout_actives(t_engine *engine)
{
	const t_skill	*st;
	char			buf[64];
	t_text			style;
	int				i;

	i = 0;
	while (i < ABILITY_COUNT)
	{
		st = ft_skill_info(SKILL_ABILITY_BASE + i);
		if (ft_ability_unlocked(engine, i))
			snprintf(buf, sizeof(buf), "[%c] %s READY",
				ft_ability_key(i), ft_ability_name(i));
		else
			snprintf(buf, sizeof(buf), "[ ] %s (%dP)",
				ft_ability_name(i), st->cost);
		ft_menu_item(engine, buf, 120 + i * 30, i == engine->menu.cursor);
		i++;
	}
	style.scale = 1;
	style.color = 0xFFB8C0C8;
	style.x = 96;
	style.y = 310;
	ft_draw_text(engine, "ACTIVE ABILITIES COST SKILL POINTS", style);
}
